"""Read Windows PE resources as data, without loading program code."""
import ctypes


def pe_resources(path, kind):
    from ctypes import wintypes as w
    kernel=ctypes.WinDLL("kernel32",use_last_error=True)
    pointer=ctypes.c_void_p
    callback=ctypes.WINFUNCTYPE(w.BOOL,w.HMODULE,pointer,pointer,w.LPARAM)
    kernel.LoadLibraryExW.argtypes=[w.LPCWSTR,w.HANDLE,w.DWORD];kernel.LoadLibraryExW.restype=w.HMODULE
    kernel.EnumResourceNamesW.argtypes=[w.HMODULE,pointer,callback,w.LPARAM]
    kernel.FindResourceW.argtypes=[w.HMODULE,pointer,pointer];kernel.FindResourceW.restype=w.HANDLE
    kernel.SizeofResource.argtypes=[w.HMODULE,w.HANDLE]
    kernel.LoadResource.argtypes=[w.HMODULE,w.HANDLE];kernel.LoadResource.restype=w.HANDLE
    kernel.LockResource.argtypes=[w.HANDLE];kernel.LockResource.restype=pointer
    kernel.FreeLibrary.argtypes=[w.HMODULE]
    h=kernel.LoadLibraryExW(str(path),None,2)
    if not h: raise ctypes.WinError(ctypes.get_last_error())
    result={}
    def read_name(module,typ,name,_):
        handle=kernel.FindResourceW(module,name,typ)
        n=kernel.SizeofResource(module,handle)
        address=kernel.LockResource(kernel.LoadResource(module,handle))
        if address and n:
            result[name if name<65536 else ctypes.wstring_at(name)]=ctypes.string_at(address,n)
        return True
    try:kernel.EnumResourceNamesW(h,kind,callback(read_name),0)
    finally:kernel.FreeLibrary(h)
    return result
