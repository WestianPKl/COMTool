using System.Drawing;
using System.Runtime.InteropServices;

namespace COMAgent.Native
{
    internal static class ComNative
    {
        private const string DllName = "COMTool.dll";

        [DllImport(DllName,
            CallingConvention = CallingConvention.Cdecl,
            ExactSpelling = true)]
        internal static extern ComSafeHandle comtool_create_serial([MarshalAs(UnmanagedType.LPUTF8Str)] string port, uint baudRate, uint timeout);

        [DllImport(DllName,
            CallingConvention = CallingConvention.Cdecl,
            ExactSpelling = true)]
        internal static extern ComSafeHandle comtool_create_tcp([MarshalAs(UnmanagedType.LPUTF8Str)] string ip, uint port, uint timeout);

        [DllImport(DllName,
            CallingConvention = CallingConvention.Cdecl,
            ExactSpelling = true)]
        internal static extern ComSafeHandle comtool_create_serial_async([MarshalAs(UnmanagedType.LPUTF8Str)] string port, uint baudRate, uint timeout);

        [DllImport(DllName,
            CallingConvention = CallingConvention.Cdecl,
            ExactSpelling = true)]
        internal static extern ComSafeHandle comtool_create_tcp_async([MarshalAs(UnmanagedType.LPUTF8Str)] string ip, uint port, uint timeout);

        [DllImport(DllName,
            CallingConvention = CallingConvention.Cdecl,
            ExactSpelling = true)]
        internal static extern void comtool_destroy(IntPtr handle);

        [DllImport(DllName,
            CallingConvention = CallingConvention.Cdecl,
            ExactSpelling = true)]
        internal static extern int comtool_connect(ComSafeHandle handle);

        [DllImport(DllName,
            CallingConvention = CallingConvention.Cdecl,
            ExactSpelling = true)]
        internal static extern int comtool_disconnect(ComSafeHandle handle);

        [DllImport(DllName,
            CallingConvention = CallingConvention.Cdecl,
            ExactSpelling = true)]
        internal static extern int comtool_send(ComSafeHandle handle, [In] byte[] data, nuint length);

        [DllImport(DllName,
            CallingConvention = CallingConvention.Cdecl,
            ExactSpelling = true)]
        internal static extern int comtool_receive(ComSafeHandle handle, [Out] byte[] buffer, nuint length, out nuint bytesRead);

        [DllImport(DllName,
            CallingConvention = CallingConvention.Cdecl,
            ExactSpelling = true)]
        internal static extern int comtool_send_async(ComSafeHandle handle, [In] byte[] data, nuint length);

        [DllImport(DllName,
            CallingConvention = CallingConvention.Cdecl,
            ExactSpelling = true)]
        internal static extern int comtool_receive_nonblocking(ComSafeHandle handle, [Out] byte[] buffer, nuint length, out nuint bytesRead);

        [DllImport(DllName,
            CallingConvention = CallingConvention.Cdecl,
            ExactSpelling = true)]
        internal static extern int comtool_is_connected(ComSafeHandle handle);

        [DllImport(DllName,
            CallingConvention = CallingConvention.Cdecl,
            ExactSpelling = true)]
        internal static extern UInt32 comtool_get_last_error(ComSafeHandle handle);

        [DllImport(DllName,
            CallingConvention = CallingConvention.Cdecl,
            ExactSpelling = true)]
        internal static extern byte comtool_crc8_atm([In] byte[] data, nuint length);

        [DllImport(DllName,
            CallingConvention = CallingConvention.Cdecl,
            ExactSpelling = true)]
        internal static extern UInt16 comtool_crc16_ccitt([In] byte[] data, nuint length);

        [DllImport(DllName,
            CallingConvention = CallingConvention.Cdecl,
            ExactSpelling = true)]
        internal static extern UInt32 comtool_crc32([In] byte[] data, nuint length);
    }
}
