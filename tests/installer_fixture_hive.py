"""Route only compiled test fixtures and their Python observer to a file-backed HKCU."""
import atexit
import ctypes
from ctypes import wintypes
import json
from pathlib import Path
import re


def configure_process(hive_path):
    hive = Path(hive_path).resolve()
    api = ctypes.WinDLL('advapi32')
    api.RegLoadAppKeyW.argtypes = [wintypes.LPCWSTR, ctypes.POINTER(wintypes.HANDLE),
                                   wintypes.DWORD, wintypes.DWORD, wintypes.DWORD]
    api.RegOverridePredefKey.argtypes = [wintypes.HANDLE, wintypes.HANDLE]
    api.RegCloseKey.argtypes = [wintypes.HANDLE]
    current_user = wintypes.HANDLE(-2147483647)
    handle = wintypes.HANDLE()
    code = api.RegLoadAppKeyW(str(hive), ctypes.byref(handle), 0xF003F, 0, 0)
    if code:
        raise ctypes.WinError(code)
    code = api.RegOverridePredefKey(current_user, handle)
    if code:
        api.RegCloseKey(handle)
        raise ctypes.WinError(code)

    def close():
        api.RegOverridePredefKey(current_user, None)
        api.RegCloseKey(handle)

    atexit.register(close)


def inject_nsis(text, hive_path):
    text = text.replace('\r\n', '\n')
    hive = Path(hive_path).resolve()
    if any(c in str(hive) for c in '"$\r\n'):
        raise ValueError('Unsupported fixture hive path')
    for fn, role in (('.onInit', 'install'), ('un.onInit', 'uninstall')):
        before = 'Function ' + fn + '\n'
        if text.count(before) != 1:
            raise ValueError(f'Expected one fixture entry point {fn}')
        body = f'''  Push $0
  Push $1
  System::Call 'advapi32::RegLoadAppKeyW(w "{hive}", *p .r1, i 0xF003F, i 0, i 0) i.r0'
  StrCmp $0 0 +3
  SetErrorLevel 93
  Quit
  System::Call 'advapi32::RegOverridePredefKey(p 0x80000001, p r1) i.r0'
  StrCmp $0 0 +3
  SetErrorLevel 93
  Quit
  System::Call 'kernel32::GetCurrentProcessId() i.r0'
  FileOpen $1 "{hive}.{role}.$0.ok" w
  FileWrite $1 "{hive}"
  FileClose $1
  Pop $1
  Pop $0
'''
        text = text.replace(before, before + body)
    return text


def inject_verifier(text, hive_path):
    text = '#ifndef _WIN32_WINNT\n#define _WIN32_WINNT 0x0601\n#endif\n' + text
    hive = json.dumps(str(Path(hive_path).resolve()), ensure_ascii=True)
    entry = re.compile(r'\bint\s+wmain\s*\([^)]*\)\s*\{')
    matches = list(entry.finditer(text))
    if len(matches) != 1:
        raise ValueError('Expected one fixture verifier entry point')
    pos = matches[0].end()
    body = f'''
    HKEY fixture = nullptr;
    if (RegLoadAppKeyW(L{hive}, &fixture, KEY_ALL_ACCESS, 0, 0) != ERROR_SUCCESS ||
        RegOverridePredefKey(HKEY_CURRENT_USER, fixture) != ERROR_SUCCESS) return 93;
'''
    return text[:pos] + body + text[pos:]
