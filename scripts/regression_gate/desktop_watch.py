from pathlib import Path
import ctypes as C, threading, struct, time, collections
from ctypes import wintypes as W
k=C.WinDLL('kernel32',use_last_error=True)
k.CreateFileW.argtypes=[W.LPCWSTR,W.DWORD,W.DWORD,W.LPVOID,W.DWORD,W.DWORD,W.HANDLE];k.CreateFileW.restype=W.HANDLE
k.ReadDirectoryChangesW.argtypes=[W.HANDLE,W.LPVOID,W.DWORD,W.BOOL,W.DWORD,C.POINTER(W.DWORD),W.LPVOID,W.LPVOID]
k.CloseHandle.argtypes=[W.HANDLE]
class Watch:
 def __init__(self,root,filter):
  self.root=Path(root);self.mask=filter;self.events=collections.Counter();self.ready=threading.Event();self.end=threading.Event();self.errors=[];self.t=threading.Thread(target=self.work,daemon=True)
 def work(self):
  f=k.CreateFileW(str(self.root),1,7,None,3,0x02000000,None)
  if f==C.c_void_p(-1).value:
   self.errors.append(('open',C.get_last_error()));self.ready.set();return
  buf=C.create_string_buffer(64*1024)
  try:
   while not self.end.is_set():
    n=W.DWORD();self.ready.set()
    if not k.ReadDirectoryChangesW(f,buf,len(buf),True,self.mask,C.byref(n),None,None):
     self.errors.append(('read',C.get_last_error()));break
    if not n.value:self.errors.append(('overflow',0));continue
    pos=0
    while True:
     jump,op,length=struct.unpack_from('<III',buf,pos);name=buf.raw[pos+12:pos+12+length].decode('utf-16-le')
     if not name.startswith('.watch-'):self.events[(op,name.replace('\\','/'))]+=1
     if not jump: break
     pos+=jump
  except BaseException as exc:self.errors.append(('exception',str(exc)))
  finally:k.CloseHandle(f)
 def start(self):
  self.t.start();assert self.ready.wait(5);time.sleep(.02)
 def stop(self):
  self.end.set()
  p=self.root/'.watch-stop';p.write_bytes(b'1');attrs=p.stat().st_file_attributes
  setattrs=k.SetFileAttributesW;setattrs.argtypes=[W.LPCWSTR,W.DWORD]
  setattrs(str(p),attrs|1);setattrs(str(p),attrs & ~1);p.unlink()
  self.t.join(3)
  if self.t.is_alive():self.errors.append(('stop_timeout',0))
 def report(self):
  dll=[(op,p,count) for (op,p),count in sorted(self.events.items()) if p.lower().endswith('.dll')]
  return dict(error=self.errors,dllEvents=dll,
   changedFiles=len({p for op,p in self.events}),
   bySuffix=dict(collections.Counter(Path(p).suffix.lower() for _,p in self.events)),samples=[p for _,p in self.events if not p.lower().endswith('.dll')][:30])
