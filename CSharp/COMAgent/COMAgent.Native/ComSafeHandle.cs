using System;
using System.Collections.Generic;
using System.Text;
using Microsoft.Win32.SafeHandles;

namespace COMAgent.Native
{
    internal class ComSafeHandle : SafeHandleZeroOrMinusOneIsInvalid
    {
        public ComSafeHandle() : base(ownsHandle: true) { }

        protected override bool ReleaseHandle()
        {
            ComNative.comtool_destroy(handle);
            return true;
        }
    }
}
