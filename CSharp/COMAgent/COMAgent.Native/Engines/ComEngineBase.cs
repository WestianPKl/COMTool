using System;
using System.Collections.Generic;
using System.Text;
using System.Runtime.InteropServices;

public interface ICommunicator : IDisposable
{
    bool Connect();
    bool Disconnect();
    bool Send(byte[] data);
    bool Receive(byte[] buffer, out nuint bytesRead);
    bool IsConnected();
    uint GetLastError();
}

namespace COMAgent.Native.Engines
{
    public abstract class ComEngineBase : ICommunicator
    {
        private protected readonly ComSafeHandle _handle;

        private protected ComEngineBase(ComSafeHandle handle)
        {
            _handle = handle;

            if (_handle.IsInvalid)
            {
                throw new InvalidOperationException(
                    "Cannot create communication context"
                );
            }
        }

        public virtual void Dispose()
        {
            _handle.Dispose();
        }
        public virtual bool Connect()
        {
            return ComNative.comtool_connect(_handle) == 0;
        }
        public virtual bool Disconnect()
        {
            return ComNative.comtool_disconnect(_handle) == 0;
        }
        public abstract bool Send(byte[] data);
        public abstract bool Receive(byte[] buffer, out nuint bytesRead);
        public virtual bool IsConnected()
        {
            return ComNative.comtool_is_connected(_handle) == 1;
        }
        public virtual uint GetLastError()
        {
            return ComNative.comtool_get_last_error(_handle);
        }
    }
}
