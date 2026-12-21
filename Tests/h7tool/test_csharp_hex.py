"""Compile real desktop HEX sources and test them against zlib protocol vectors."""
from pathlib import Path
import json, subprocess, zlib
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'Tests/h7tool/results/csharp_hex'
OUT.mkdir(parents=True,exist_ok=True)
APP=ROOT/'STM32_LUA_CAR/C#自制串口助手'
files=[APP/'Protocol'/n for n in ['HexFrame.cs','HexProtocolParser.cs','Crc32.cs']]+[APP/'Sender/HexSender.cs']
(OUT/'Check.csproj').write_text('<Project Sdk="Microsoft.NET.Sdk"><PropertyGroup><OutputType>Exe</OutputType><TargetFramework>net9.0</TargetFramework><ImplicitUsings>enable</ImplicitUsings><Nullable>enable</Nullable></PropertyGroup><ItemGroup>'+''.join('<Compile Include="'+str(p)+'" />' for p in files)+'</ItemGroup></Project>',encoding='utf-8')
def frame(cmd,stamp,payload):
    """帧"""
    b=bytes([cmd,0])+len(payload).to_bytes(2,'big')+stamp.to_bytes(8,'big')+payload
    return (b'\x55\xaa'+b+zlib.crc32(b).to_bytes(4,'big')+b'\xff\xfe').hex()
stamp=0xfedcba9876543210
data=frame(0,stamp,b'\x00\x55\xaa\xff')
empty=frame(2,stamp,b'')
(OUT/'Program.cs').write_text('''using SerialControlApp.Protocol;
using SerialControlApp.Sender;
int checks=0;
void Check(bool value) { if(!value) throw new Exception("check "+checks); checks++; }
byte[] packet=Convert.FromHexString("DATA");
byte[] empty=Convert.FromHexString("EMPTY");
for(int split=0;split<=packet.Length;split++) {
 var parser=new HexProtocolParser(); var frames=new List<HexFrame>(); int errors=0;
 parser.FrameReceived+=frames.Add; parser.ErrorOccurred+=s=>errors++;
 parser.Parse(packet[..split]);parser.Parse(packet[split..]);parser.Parse(empty);
 Check(errors==0 && frames.Count==2);
 Check(frames[0].TimestampMs==0xfedcba9876543210UL && frames[0].Data.SequenceEqual(new byte[]{0,85,170,255}));
 Check(frames[1].Data.Length==0 && frames[1].TimestampMs==0xfedcba9876543210UL);
}
var corrupt=(byte[])packet.Clone();corrupt[6]^=1;
var reject=new HexProtocolParser();int accepted=0;reject.FrameReceived+=f=>accepted++;reject.Parse(corrupt);Check(accepted==0);
var sender=new HexSender();sender.Send(2,0,Array.Empty<byte>(),0xfedcba9876543210UL);
Check(SerialControlApp.Serial.Sink.Last.SequenceEqual(empty));
sender.Send(0,0,new byte[]{0,85,170,255});
Check(SerialControlApp.Serial.Sink.Last.SequenceEqual(Convert.FromHexString("NORMAL")));
Console.WriteLine("C# HEX checks passed: "+checks);
namespace SerialControlApp.Serial {
 public class Sink { public static byte[] Last=Array.Empty<byte>(); public void Write(byte[] b,int start,int length){Last=b.Skip(start).Take(length).ToArray();} }
 public abstract class SerialSender { protected Sink SerialPort=new(); public bool IsConnected=>true; protected void OnError(string error){throw new Exception(error);} public abstract void Send(byte[] b);public abstract void Send(string s); }
}
'''.replace('DATA',data).replace('EMPTY',empty).replace('NORMAL',frame(0,0,b'\x00\x55\xaa\xff')))
result=subprocess.run(['dotnet','run','--project',str(OUT/'Check.csproj'),'-v','quiet'],capture_output=True)
(OUT/'console.txt').write_bytes(result.stdout+result.stderr)
print(result.stdout.decode('utf-8','replace'))
assert result.returncode==0,result.stderr
