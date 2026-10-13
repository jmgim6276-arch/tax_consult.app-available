Add-Type -TypeDefinition @'
using System;
using System.Text;
using System.Collections.Generic;
using System.Runtime.InteropServices;
public static class CaishuiWindowProbe {
    [StructLayout(LayoutKind.Sequential, CharSet=CharSet.Unicode)] private struct ModuleEntry {
        public uint size, moduleId, processId, globalUsage, processUsage;
        public IntPtr baseAddress; public uint baseSize; public IntPtr module;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst=256)] public string name;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst=260)] public string path;
    }
    [DllImport("kernel32.dll", SetLastError=true)] private static extern IntPtr CreateToolhelp32Snapshot(uint flags, uint processId);
    [DllImport("kernel32.dll", CharSet=CharSet.Unicode)] private static extern bool Module32FirstW(IntPtr snapshot, ref ModuleEntry entry);
    [DllImport("kernel32.dll", CharSet=CharSet.Unicode)] private static extern bool Module32NextW(IntPtr snapshot, ref ModuleEntry entry);
    [DllImport("kernel32.dll")] private static extern bool CloseHandle(IntPtr handle);
    private delegate bool EnumProc(IntPtr hwnd, IntPtr data);
    [DllImport("user32.dll")] private static extern bool EnumWindows(EnumProc callback, IntPtr data);
    [DllImport("user32.dll")] private static extern uint GetWindowThreadProcessId(IntPtr hwnd, out uint processId);
    [DllImport("user32.dll", CharSet=CharSet.Unicode)] private static extern int GetWindowText(IntPtr hwnd, StringBuilder text, int length);
    [DllImport("user32.dll", CharSet=CharSet.Unicode)] private static extern int GetClassName(IntPtr hwnd, StringBuilder text, int length);
    [DllImport("user32.dll")] private static extern IntPtr SendMessageTimeout(IntPtr hwnd, uint msg, UIntPtr wparam, IntPtr lparam, uint flags, uint timeout, out UIntPtr result);
    [DllImport("user32.dll")] private static extern bool PostMessage(IntPtr hwnd, uint msg, UIntPtr wparam, IntPtr lparam);
    public static int Check(int processId, bool close) {
        int responsive = 0;
        EnumWindows(delegate(IntPtr hwnd, IntPtr data) {
            uint owner; GetWindowThreadProcessId(hwnd, out owner);
            if (owner != processId) return true;
            StringBuilder name = new StringBuilder(256), title = new StringBuilder(256);
            GetClassName(hwnd, name, name.Capacity); GetWindowText(hwnd, title, title.Capacity);
            if (!name.ToString().StartsWith("Qt5QWindow") || title.Length == 0) return true;
            UIntPtr result;
            if (SendMessageTimeout(hwnd, 0, UIntPtr.Zero, IntPtr.Zero, 3, 2000, out result) != IntPtr.Zero) {
                responsive++;
                if (close) PostMessage(hwnd, 0x0010, UIntPtr.Zero, IntPtr.Zero);
            }
            return true;
        }, IntPtr.Zero);
        return responsive;
    }
    public static string[] ModulePaths(int processId) {
        IntPtr snapshot = CreateToolhelp32Snapshot(0x18, (uint)processId);
        if (snapshot == new IntPtr(-1)) throw new System.ComponentModel.Win32Exception(Marshal.GetLastWin32Error());
        try {
            List<string> paths = new List<string>();
            ModuleEntry entry = new ModuleEntry(); entry.size = (uint)Marshal.SizeOf(typeof(ModuleEntry));
            if (Module32FirstW(snapshot, ref entry)) {
                do { paths.Add(entry.path); } while (Module32NextW(snapshot, ref entry));
            }
            return paths.ToArray();
        } finally { CloseHandle(snapshot); }
    }
}
'@
