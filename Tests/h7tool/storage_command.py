from pathlib import Path
import subprocess,json,re,sys
root=Path(__file__).resolve().parents[2]
out=root/'Tests/h7tool/results/w25q64';out.mkdir(exist_ok=True)
config=json.loads((root/'cpp/build/config.json').read_text(encoding='utf-8-sig'))
config['adapter']['timeout_ms']=60000
config_path=out/'h7tool_config.json';config_path.write_text(json.dumps(config))
def command(text,name='command',seconds=1.2):
 """命令"""
 script='print("H7_TEST_BEGIN")\nuart_cfg(1,115200,0,8,1)\nuart_send(1,'+json.dumps(text+'\r\n')+')\nlocal s="" for j=1,12 do local n,c=uart_recive(1,1024,100) s=s..c end\nlocal h="" for i=1,#s do h=h..string.format("%02X",string.byte(s,i)) end\nprint("rx_hex="..h)\nprint("H7_TEST_END")\n'
 script=script.replace('for j=1,12 do','for j=1,'+str(int(seconds*10))+' do')
 p=out/(name+'.lua');p.write_text(script)
 r=subprocess.run([str(root/'cpp/build/h7tool_mcp.exe'),'--config',str(config_path),'--lua-file',str(p)],capture_output=True,timeout=seconds+15)
 (out/(name+'.json')).write_bytes(r.stdout)
 assert r.returncode==0,r.stderr
 raw=json.loads(r.stdout)['raw'];m=re.search('rx_hex=([0-9A-F]*)',raw);assert m,raw
 data=bytes.fromhex(m[1]);print(data.decode('gbk',errors='replace'),flush=True);return data
if __name__=='__main__':command(sys.argv[1],sys.argv[2] if len(sys.argv)>2 else 'command')
