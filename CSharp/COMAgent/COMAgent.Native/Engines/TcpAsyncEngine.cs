using System;
using System.Collections.Generic;
using System.Text;

namespace COMAgent.Native.Engines
{
    public sealed class TcpAsyncEngine : ComEngineBase
    {
        public TcpAsyncEngine(string ip, uint port, uint timeout)
            : base(ComNative.comtool_create_tcp_async(ip, port, timeout))
        {
        }

        public override bool Send(byte[] data)
        {
            return ComNative.comtool_send_async(_handle, data, (nuint)data.Length) == 0;
        }

        public override bool Receive(byte[] buffer, out nuint bytesRead)
        {
            return ComNative.comtool_receive_nonblocking(_handle, buffer, (nuint)buffer.Length, out bytesRead) == 0;
        }
    }
}
