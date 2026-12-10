"""Verify real Word exporters with the same frozen synthetic report on Windows."""
import argparse
import ctypes
from ctypes import wintypes
import hashlib
import json
import os
from pathlib import Path
import re
import secrets
import struct
import subprocess
import threading
import time
import xml.etree.ElementTree as ET
import zipfile


class ProcessEntry(ctypes.Structure):
    _fields_ = [("dwSize", wintypes.DWORD), ("cntUsage", wintypes.DWORD), ("pid", wintypes.DWORD),
                ("heap", ctypes.c_size_t), ("module", wintypes.DWORD), ("threads", wintypes.DWORD),
                ("parent", wintypes.DWORD), ("priority", wintypes.LONG), ("flags", wintypes.DWORD),
                ("exe", wintypes.WCHAR * 260)]


def edge_children(pid):
    api = ctypes.windll.kernel32
    api.CreateToolhelp32Snapshot.restype = wintypes.HANDLE
    snapshot = api.CreateToolhelp32Snapshot(2, 0)
    if not snapshot or snapshot == ctypes.c_void_p(-1).value:
        raise ctypes.WinError()
    entry = ProcessEntry()
    entry.dwSize = ctypes.sizeof(entry)
    result = set()
    try:
        more = api.Process32FirstW(wintypes.HANDLE(snapshot), ctypes.byref(entry))
        while more:
            if entry.parent == pid and entry.exe.lower() == "msedge.exe":
                result.add(entry.pid)
            more = api.Process32NextW(wintypes.HANDLE(snapshot), ctypes.byref(entry))
    finally:
        api.CloseHandle(wintypes.HANDLE(snapshot))
    return result


def appendix_bytes(appendix):
    def item(data):
        raw = json.dumps(data, ensure_ascii=False, separators=(",", ":")).encode()
        return struct.pack(">I", len(raw)) + raw
    out = bytearray(struct.pack(">I", len(appendix)))
    for table in appendix:
        out.extend(item({k: v for k, v in table.items() if k != "rows"}))
        rows = table.get("rows", [])
        out.extend(struct.pack(">BI", "rows" in table, len(rows)))
        for row in rows:
            out.extend(item(row))
    return out


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ("worker", "html", "appendix", "empty-root"):
        cli.add_argument("--" + name, required=True, type=Path)
    mode = cli.add_mutually_exclusive_group()
    mode.add_argument("--test-idle-exit", action="store_true")
    mode.add_argument("--one-shot", action="store_true", help="Use the desktop's per-report worker")
    cli.add_argument("--redirected-profile", action="store_true",
                     help="Exercise the first export with fresh, redirected local and roaming app data")
    args = cli.parse_args()
    root = args.empty_root.resolve()
    root.mkdir(parents=True, exist_ok=False)
    env = os.environ.copy()
    app_data = "redirected" if args.redirected_profile else "user/AppData"
    for key, relative in {"TEMP": "temp", "TMP": "temp", "TMPDIR": "temp", "USERPROFILE": "user",
                          "LOCALAPPDATA": app_data + "/Local", "APPDATA": app_data + "/Roaming"}.items():
        dest = root / relative
        dest.mkdir(parents=True, exist_ok=True)
        env[key] = str(dest)
    worker = args.worker.resolve()
    process = None
    html = args.html.read_text(encoding="utf-8").encode("utf-16le")
    appendix = appendix_bytes(json.loads(args.appendix.read_bytes()))
    timings = []
    edge = None
    signature = None
    try:
        if not args.one_shot:
            process = subprocess.Popen([str(worker), "--word-export-session"], cwd=worker.parent,
                stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL,
                env=env, creationflags=subprocess.CREATE_NO_WINDOW)
        for good in (True, True, False, True, True):
            token = "caishui-export-" + secrets.token_hex(16) + "-" + secrets.token_hex(3)
            job = Path(env["TEMP"]) / token
            job.mkdir()
            (job / "input.u16").write_bytes(html if good else "invalid".encode("utf-16le"))
            (job / "appendix.dat").write_bytes(appendix)
            started = time.monotonic()
            request = (token + "\n").encode()
            if args.one_shot:
                result = subprocess.run([str(worker), "--word-export-worker"], input=request,
                    cwd=worker.parent, env=env, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL,
                    creationflags=subprocess.CREATE_NO_WINDOW, timeout=165)
                line = result.stdout.strip()
                if good != (result.returncode == 0):
                    raise AssertionError("One-shot exit status did not match the expected result")
            else:
                process.stdin.write(request)
                process.stdin.flush()
                timeout = threading.Timer(165, process.kill)
                timeout.start()
                try:
                    line = process.stdout.readline(130).strip()
                finally:
                    timeout.cancel()
            seconds = round(time.monotonic() - started, 3)
            document = job / "ready.docx"
            if not good:
                if not re.fullmatch(rb"(R?E)[1-9][0-9]?", line) or document.exists():
                    raise AssertionError("Invalid input yielded an unexpected result")
                continue
            proof = re.fullmatch(rb"RP!(\d+):([0-9a-f]{64})", line)
            if not proof or int(proof[1]) != document.stat().st_size or hashlib.sha256(document.read_bytes()).hexdigest() != proof[2].decode():
                raise AssertionError("Incomplete worker receipt or mismatched package")
            with zipfile.ZipFile(document) as z:
                if z.testzip() is not None:
                    raise AssertionError("Invalid ZIP")
                xml = ET.fromstring(z.read("word/document.xml"))
                ns = "{http://schemas.openxmlformats.org/wordprocessingml/2006/main}"
                result = (len(list(xml.iter(ns + "tbl"))), len(list(xml.iter(ns + "tc"))),
                          len([name for name in z.namelist() if name.startswith("word/media/")]))
                if min(result) <= 0 or signature is not None and result != signature:
                    raise AssertionError("Report structure changed")
                signature = result
            if process is not None:
                children = edge_children(process.pid)
                if len(children) != 1 or edge is not None and children != edge:
                    raise AssertionError("Consecutive exports did not retain the same browser")
                edge = children
            timings.append(seconds)
        idle = None
        if args.test_idle_exit:
            started = time.monotonic()
            code = process.wait(timeout=325)
            idle = round(time.monotonic() - started, 3)
            if not 295 <= idle <= 315 or edge_children(process.pid):
                raise AssertionError("Worker or browser did not expire after five minutes")
        elif process is not None:
            process.stdin.close()
            code = process.wait(timeout=12)
        if process is not None and code:
            raise AssertionError("Worker did not exit normally")
        (root / "accepted.json").write_text(json.dumps({"workerSha256": hashlib.sha256(worker.read_bytes()).hexdigest(),
            "tablesCellsImages": signature, "seconds": timings, "browserPID": next(iter(edge)) if edge else None,
            "mode": "one-shot" if args.one_shot else "session", "idleSeconds": idle},
            indent=2), encoding="utf-8")
    finally:
        if process is not None and process.poll() is None:
            process.kill()
            process.wait(timeout=5)


if __name__ == "__main__":
    main()
