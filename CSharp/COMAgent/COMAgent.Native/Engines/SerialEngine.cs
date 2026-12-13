using System;
using System.Collections.Generic;
using System.Text;
using System.Runtime.InteropServices;

namespace COMAgent.Native.Engines
{
    public sealed class SerialEngine: ComEngineBase
    {
        public SerialEngine(string port, uint baudRate, uint timeout)
            : base(ComNative.comtool_create_serial(port, baudRate, timeout))
        {
        }

        public override bool Send(byte[] data)
        {
            return ComNative.comtool_send(_handle, data, (nuint)data.Length) == 0;
        }
            
        public override bool Receive(byte[] buffer, out nuint bytesRead)
        {
            return ComNative.comtool_receive(_handle, buffer, (nuint)buffer.Length, out bytesRead) == 0;
        }
    }
}
