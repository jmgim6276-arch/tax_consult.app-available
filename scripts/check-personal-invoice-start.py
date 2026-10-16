"""Bounded native startup check; only closes the process started by this check."""
import argparse
import ctypes as C
from ctypes import wintypes as W
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import time


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("package", type=Path)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--version", default="0.2.0.1015")
    args = parser.parse_args()
    package = args.package.resolve()
    exe = package / "program/caishui-ui-shell.exe"
    plugin = package / "program/platforms/qwindows.dll"
    if not exe.is_file() or not plugin.is_file():
        raise ValueError("Incomplete package")
    kernel, user = C.WinDLL("kernel32", use_last_error=True), C.WinDLL("user32", use_last_error=True)

    class Module(C.Structure):
        _fields_ = [("dwSize", W.DWORD), ("th32ModuleID", W.DWORD), ("th32ProcessID", W.DWORD),
                    ("GlblcntUsage", W.DWORD), ("ProccntUsage", W.DWORD), ("modBaseAddr", C.c_void_p),
                    ("modBaseSize", W.DWORD), ("hModule", W.HMODULE),
                    ("szModule", W.WCHAR * 256), ("szExePath", W.WCHAR * 260)]

    kernel.CreateToolhelp32Snapshot.argtypes = [W.DWORD, W.DWORD]
    kernel.CreateToolhelp32Snapshot.restype = W.HANDLE
    kernel.Module32FirstW.argtypes = [W.HANDLE, C.POINTER(Module)]
    kernel.Module32NextW.argtypes = [W.HANDLE, C.POINTER(Module)]
    kernel.CloseHandle.argtypes = [W.HANDLE]
    user.GetWindowThreadProcessId.argtypes = [W.HWND, C.POINTER(W.DWORD)]
    user.GetWindowTextW.argtypes = [W.HWND, W.LPWSTR, C.c_int]
    user.IsWindowVisible.argtypes = [W.HWND]
    user.PostMessageW.argtypes = [W.HWND, W.UINT, W.WPARAM, W.LPARAM]
    user.SendMessageTimeoutW.argtypes = [W.HWND, W.UINT, W.WPARAM, W.LPARAM, W.UINT, W.UINT, C.POINTER(C.c_size_t)]
    callback_type = C.WINFUNCTYPE(W.BOOL, W.HWND, W.LPARAM)
    user.EnumWindows.argtypes = [callback_type, W.LPARAM]

    def modules(pid):
        snapshot = kernel.CreateToolhelp32Snapshot(0x18, pid)  # Includes 32-bit modules from a 64-bit checker.
        if snapshot == C.c_void_p(-1).value:
            return []
        try:
            entry = Module()
            entry.dwSize = C.sizeof(entry)
            paths = []
            valid = kernel.Module32FirstW(snapshot, C.byref(entry))
            while valid:
                paths.append(entry.szExePath)
                valid = kernel.Module32NextW(snapshot, C.byref(entry))
            return paths
        finally:
            kernel.CloseHandle(snapshot)

    def windows(pid):
        found = []

        @callback_type
        def collect(hwnd, _):
            owner = W.DWORD()
            user.GetWindowThreadProcessId(hwnd, C.byref(owner))
            if owner.value == pid:
                title = C.create_unicode_buffer(1024)
                user.GetWindowTextW(hwnd, title, len(title))
                found.append((hwnd, title.value, bool(user.IsWindowVisible(hwnd))))
            return True

        user.EnumWindows(collect, 0)
        return found

    # Compile/setup is outside the application startup budget; cleanup is inside it.
    start = time.monotonic()
    deadline = start + 30
    environment = os.environ.copy()
    environment.pop("QT_QPA_PLATFORM", None)
    environment.pop("SYY_LIBRARY_PATH", None)
    process = subprocess.Popen([str(exe)], cwd=exe.parent, env=environment)
    result = {"pid": process.pid, "exe": str(exe), "captureCount": 0, "passed": False}
    try:
        pattern = re.compile(r"^凯旋创智财税专家v3\.\s+v" + re.escape(args.version) + r"$")
        while time.monotonic() < deadline - 5 and process.poll() is None:
            for hwnd, title, visible in windows(process.pid):
                if not visible or not pattern.fullmatch(title):
                    continue
                response = C.c_size_t()
                responsive = bool(user.SendMessageTimeoutW(hwnd, 0, 0, 0, 2, 200, C.byref(response)))
                loaded = [p for p in modules(process.pid) if Path(p).name.lower() == "qwindows.dll"]
                result.update(title=title, responsive=responsive, loadedPlugins=loaded)
                if responsive and len(loaded) == 1 and Path(loaded[0]).resolve() == plugin.resolve():
                    result["pluginSha256"] = hashlib.sha256(plugin.read_bytes()).hexdigest()
                    result["startupVerified"] = True
                    break
            if result.get("startupVerified"):
                break
            time.sleep(0.05)
    finally:
        if process.poll() is None:
            for hwnd, _, _ in windows(process.pid):
                user.PostMessageW(hwnd, 0x10, 0, 0)  # WM_CLOSE, only this child PID.
            try:
                process.wait(timeout=max(0.01, deadline - time.monotonic() - 0.5))
            except subprocess.TimeoutExpired:
                result["forcedStop"] = True
                process.kill()
                process.wait(timeout=0.5)
        result.update(exit=process.returncode, elapsedSeconds=time.monotonic() - start)
        result["passed"] = bool(result.get("startupVerified") and not result.get("forcedStop")
                                and result["exit"] == 0 and result["elapsedSeconds"] <= 30)
        args.output.write_text(json.dumps(result, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(result, ensure_ascii=False))
    raise SystemExit(0 if result["passed"] else 1)


if __name__ == "__main__":
    main()
