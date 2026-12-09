"""Exercise a signed QA launcher normally on a caller-owned private Windows desktop."""
import ctypes as C
from ctypes import wintypes as W
from http.server import BaseHTTPRequestHandler,ThreadingHTTPServer
import json
import os
from pathlib import Path
import subprocess
import sys
import threading
import time


def run(root):
    assert os.name=="nt" and Path(os.environ["LOCALAPPDATA"]).drive.upper()=="D:"
    observations=[]
    class Account(BaseHTTPRequestHandler):
        def do_GET(self):
            observations.append(self.path)
            body=b'{"schemaVersion":1,"entries":[]}'
            self.send_response(200);self.send_header("Content-Length",str(len(body)));self.end_headers();self.wfile.write(body)
        def log_message(self,*args):pass
    api=ThreadingHTTPServer(("127.0.0.1",19481),Account)
    threading.Thread(target=api.serve_forever,daemon=True).start()
    k=C.WinDLL("kernel32",use_last_error=True);u=C.WinDLL("user32",use_last_error=True)
    cb=C.WINFUNCTYPE(W.BOOL,W.HWND,W.LPARAM)
    u.EnumDesktopWindows.argtypes=[W.HANDLE,cb,W.LPARAM]
    u.GetThreadDesktop.argtypes=[W.DWORD];u.GetThreadDesktop.restype=W.HANDLE
    u.IsWindowVisible.argtypes=[W.HWND];u.GetWindowThreadProcessId.argtypes=[W.HWND,C.POINTER(W.DWORD)]
    u.SendMessageTimeoutW.argtypes=[W.HWND,W.UINT,W.WPARAM,W.LPARAM,W.UINT,W.UINT,C.POINTER(C.c_size_t)]
    u.GetWindowTextW.argtypes=[W.HWND,W.LPWSTR,C.c_int];u.PostMessageW.argtypes=[W.HWND,W.UINT,W.WPARAM,W.LPARAM]
    class Entry(C.Structure):
        _fields_=[("size",W.DWORD),("usage",W.DWORD),("pid",W.DWORD),("heap",C.c_size_t),("module",W.DWORD),("threads",W.DWORD),("parent",W.DWORD),("priority",W.LONG),("flags",W.DWORD),("exe",W.WCHAR*260)]
    k.CreateToolhelp32Snapshot.argtypes=[W.DWORD,W.DWORD];k.CreateToolhelp32Snapshot.restype=W.HANDLE
    k.Process32FirstW.argtypes=k.Process32NextW.argtypes=[W.HANDLE,C.POINTER(Entry)];k.CloseHandle.argtypes=[W.HANDLE]
    def children(pid):
        handle=k.CreateToolhelp32Snapshot(2,0)
        e=Entry();e.size=C.sizeof(e);result=set()
        try:
            ok=k.Process32FirstW(handle,C.byref(e))
            while ok:
                if e.parent==pid and e.exe.lower()=="caishui-ui-shell.exe":result.add(e.pid)
                ok=k.Process32NextW(handle,C.byref(e))
        finally:k.CloseHandle(handle)
        return result
    p=None
    try:
        start=time.monotonic()
        p=subprocess.Popen([root/"税参谋2.0.exe"],cwd=root,stdin=subprocess.DEVNULL)
        hit=[]
        while time.monotonic()-start<35 and p.poll() is None and not hit:
            valid=children(p.pid)
            def find(hwnd,_):
                pid=W.DWORD();u.GetWindowThreadProcessId(hwnd,C.byref(pid))
                if pid.value in valid and u.IsWindowVisible(hwnd):
                    title=C.create_unicode_buffer(180);u.GetWindowTextW(hwnd,title,180)
                    if title.value.startswith("税参谋2.0 · 登录"):hit.append((hwnd,pid.value,title.value))
                return True
            if valid:u.EnumDesktopWindows(u.GetThreadDesktop(k.GetCurrentThreadId()),cb(find),0)
            time.sleep(.04)
        if not hit:raise RuntimeError("No visible login belonging to the launcher's child")
        hwnd,pid,caption=hit[0]
        reply=C.c_size_t();assert u.SendMessageTimeoutW(hwnd,0,0,0,2,1200,C.byref(reply))
        duration=round((time.monotonic()-start)*1000)
        until=time.monotonic()+2.3
        while not observations and time.monotonic()<until:time.sleep(.08)
        assert u.PostMessageW(hwnd,0x10,0,0) and p.wait(15)==0
        assert observations==["/api/v2/content/public"],observations
        print(json.dumps(dict(noArguments=True,login=caption,elapsedMs=duration,childOfLauncher=True,closedNormally=True,requests=observations),ensure_ascii=False))
    finally:
        if p and p.poll() is None:
            subprocess.run(["taskkill.exe","/T","/F","/PID",str(p.pid)],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
            p.wait(8)
        api.shutdown();api.server_close()


if __name__=="__main__":run(Path(sys.argv[1]).resolve())
