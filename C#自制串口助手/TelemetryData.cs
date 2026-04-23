using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace SerialControlApp
{
    public class TelemetryData
    {
        // IMU
        public float GyroX { get; set; }
        public float GyroY { get; set; }
        public float GyroZ { get; set; }

        public float AccelX { get; set; }
        public float AccelY { get; set; }
        public float AccelZ { get; set; }

        public float Q0 { get; set; }
        public float Q1 { get; set; }
        public float Q2 { get; set; }
        public float Q3 { get; set; }

        // Car
        public float SpeedX { get; set; }
        public float SpeedY { get; set; }
        public float SpeedT { get; set; }

        public float LocationX { get; set; }
        public float LocationY { get; set; }
        public float LocationZ { get; set; }

        public float Pitch { get; set; }
        public float Roll { get; set; }
        public float Yaw { get; set; }

        public float BatteryVoltage { get; set; }
        public float BeepVoltage { get; set; }
        public byte VoltageBeepFlag { get; set; }
        public byte CarState { get; set; }

        public DateTime RtcTime { get; set; }
        public byte[] CustomData { get; set; } = Array.Empty<byte>();
    }
}
