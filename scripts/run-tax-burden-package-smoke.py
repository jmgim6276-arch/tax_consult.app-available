#!/usr/bin/env python3
"""No-input, no-screenshot launch/close probe for the Issue79 full candidate."""

from __future__ import annotations

import argparse
import ctypes
import hashlib
import json
import os
import subprocess
import sys
import time
from dataclasses import dataclass
from datetime import datetime, timezone
from pathlib import Path

if os.name != "nt":
    raise SystemExit("This candidate package probe requires Windows.")

kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
user32 = ctypes.WinDLL("user32", use_last_error=True)

TH32CS_SNAPPROCESS = 0x00000002
PROCESS_TERMINATE = 0x0001
PROCESS_QUERY_LIMITED_INFORMATION = 0x1000
SYNCHRONIZE = 0x00100000
WAIT_OBJECT_0 = 0
WAIT_TIMEOUT = 258
STILL_ACTIVE = 259
WM_NULL = 0x0000
WM_CLOSE = 0x0010
SMTO_ABORTIFHUNG = 0x0002


class PROCESSENTRY32W(ctypes.Structure):
    _fields_ = [
        ("dwSize", ctypes.c_uint32),
        ("cntUsage", ctypes.c_uint32),
        ("th32ProcessID", ctypes.c_uint32),
        ("th32DefaultHeapID", ctypes.c_size_t),
        ("th32ModuleID", ctypes.c_uint32),
        ("cntThreads", ctypes.c_uint32),
        ("th32ParentProcessID", ctypes.c_uint32),
        ("pcPriClassBase", ctypes.c_long),
        ("dwFlags", ctypes.c_uint32),
        ("szExeFile", ctypes.c_wchar * 260),
    ]


class FILETIME(ctypes.Structure):
    _fields_ = [("low", ctypes.c_uint32), ("high", ctypes.c_uint32)]


kernel32.CreateToolhelp32Snapshot.argtypes = [ctypes.c_uint32, ctypes.c_uint32]
kernel32.CreateToolhelp32Snapshot.restype = ctypes.c_void_p
kernel32.Process32FirstW.argtypes = [ctypes.c_void_p, ctypes.POINTER(PROCESSENTRY32W)]
kernel32.Process32FirstW.restype = ctypes.c_int
kernel32.Process32NextW.argtypes = [ctypes.c_void_p, ctypes.POINTER(PROCESSENTRY32W)]
kernel32.Process32NextW.restype = ctypes.c_int
kernel32.OpenProcess.argtypes = [ctypes.c_uint32, ctypes.c_int, ctypes.c_uint32]
kernel32.OpenProcess.restype = ctypes.c_void_p
kernel32.QueryFullProcessImageNameW.argtypes = [
    ctypes.c_void_p, ctypes.c_uint32, ctypes.c_wchar_p, ctypes.POINTER(ctypes.c_uint32)
]
kernel32.QueryFullProcessImageNameW.restype = ctypes.c_int
kernel32.GetProcessTimes.argtypes = [
    ctypes.c_void_p, ctypes.POINTER(FILETIME), ctypes.POINTER(FILETIME),
    ctypes.POINTER(FILETIME), ctypes.POINTER(FILETIME)
]
kernel32.GetProcessTimes.restype = ctypes.c_int
kernel32.GetExitCodeProcess.argtypes = [ctypes.c_void_p, ctypes.POINTER(ctypes.c_uint32)]
kernel32.GetExitCodeProcess.restype = ctypes.c_int
kernel32.TerminateProcess.argtypes = [ctypes.c_void_p, ctypes.c_uint32]
kernel32.TerminateProcess.restype = ctypes.c_int
kernel32.WaitForSingleObject.argtypes = [ctypes.c_void_p, ctypes.c_uint32]
kernel32.WaitForSingleObject.restype = ctypes.c_uint32
kernel32.CloseHandle.argtypes = [ctypes.c_void_p]
kernel32.CloseHandle.restype = ctypes.c_int
user32.GetWindowThreadProcessId.argtypes = [ctypes.c_void_p, ctypes.POINTER(ctypes.c_uint32)]
user32.GetWindowThreadProcessId.restype = ctypes.c_uint32
user32.IsWindowVisible.argtypes = [ctypes.c_void_p]
user32.IsWindowVisible.restype = ctypes.c_int
user32.GetClassNameW.argtypes = [ctypes.c_void_p, ctypes.c_wchar_p, ctypes.c_int]
user32.GetClassNameW.restype = ctypes.c_int
user32.GetWindowTextLengthW.argtypes = [ctypes.c_void_p]
user32.GetWindowTextLengthW.restype = ctypes.c_int
user32.GetWindowTextW.argtypes = [ctypes.c_void_p, ctypes.c_wchar_p, ctypes.c_int]
user32.GetWindowTextW.restype = ctypes.c_int
user32.EnumWindows.argtypes = [ctypes.c_void_p, ctypes.c_ssize_t]
user32.EnumWindows.restype = ctypes.c_int
user32.SendMessageTimeoutW.argtypes = [
    ctypes.c_void_p, ctypes.c_uint32, ctypes.c_size_t, ctypes.c_ssize_t,
    ctypes.c_uint32, ctypes.c_uint32, ctypes.POINTER(ctypes.c_size_t)
]
user32.SendMessageTimeoutW.restype = ctypes.c_size_t
user32.PostMessageW.argtypes = [ctypes.c_void_p, ctypes.c_uint32, ctypes.c_size_t, ctypes.c_ssize_t]
user32.PostMessageW.restype = ctypes.c_int


@dataclass(frozen=True)
class ProcessRow:
    pid: int
    parent_pid: int
    image_name: str


def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(block)
    return digest.hexdigest()


def process_rows() -> dict[int, ProcessRow]:
    snapshot = kernel32.CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0)
    if snapshot == ctypes.c_void_p(-1).value:
        raise ctypes.WinError(ctypes.get_last_error())
    rows: dict[int, ProcessRow] = {}
    try:
        entry = PROCESSENTRY32W()
        entry.dwSize = ctypes.sizeof(entry)
        more = kernel32.Process32FirstW(snapshot, ctypes.byref(entry))
        while more:
            pid = int(entry.th32ProcessID)
            if pid:
                rows[pid] = ProcessRow(pid, int(entry.th32ParentProcessID), entry.szExeFile)
            more = kernel32.Process32NextW(snapshot, ctypes.byref(entry))
        return rows
    finally:
        kernel32.CloseHandle(snapshot)


def open_process(pid: int, *, terminate: bool = True) -> tuple[int, str, float] | None:
    rights = PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE
    if terminate:
        rights |= PROCESS_TERMINATE
    handle = kernel32.OpenProcess(rights, False, pid)
    if not handle:
        return None
    image_buffer = ctypes.create_unicode_buffer(32768)
    length = ctypes.c_uint32(len(image_buffer))
    creation = FILETIME()
    exit_time, kernel_time, user_time = FILETIME(), FILETIME(), FILETIME()
    if not kernel32.QueryFullProcessImageNameW(handle, 0, image_buffer, ctypes.byref(length)):
        kernel32.CloseHandle(handle)
        return None
    if not kernel32.GetProcessTimes(handle, ctypes.byref(creation), ctypes.byref(exit_time),
                                    ctypes.byref(kernel_time), ctypes.byref(user_time)):
        kernel32.CloseHandle(handle)
        return None
    ticks = (creation.high << 32) | creation.low
    created_unix = (ticks - 116444736000000000) / 10_000_000
    return handle, str(Path(image_buffer.value).resolve()), created_unix


def exit_code(handle: int) -> int | None:
    value = ctypes.c_uint32()
    if not kernel32.GetExitCodeProcess(handle, ctypes.byref(value)):
        raise ctypes.WinError(ctypes.get_last_error())
    return None if value.value == STILL_ACTIVE else int(value.value)


def candidate_processes(executable: Path, launcher_pid: int, launched_unix: float):
    rows = process_rows()
    matches = []
    wanted = str(executable.resolve()).casefold()
    for row in rows.values():
        if row.image_name.casefold() != executable.name.casefold():
            continue
        if row.parent_pid != launcher_pid:
            continue
        opened = open_process(row.pid)
        if not opened:
            continue
        handle, image, created_unix = opened
        if image.casefold() == wanted and created_unix >= launched_unix - 1.0:
            matches.append((row, handle, created_unix))
        else:
            kernel32.CloseHandle(handle)
    return matches, rows


def process_windows(pid: int) -> list[tuple[int, str, str, bool]]:
    found: list[tuple[int, str, str, bool]] = []
    callback_type = ctypes.WINFUNCTYPE(ctypes.c_int, ctypes.c_void_p, ctypes.c_ssize_t)

    @callback_type
    def visit(hwnd: int, _lparam: int) -> int:
        owner = ctypes.c_uint32()
        user32.GetWindowThreadProcessId(hwnd, ctypes.byref(owner))
        if owner.value != pid:
            return 1
        class_name = ctypes.create_unicode_buffer(256)
        user32.GetClassNameW(hwnd, class_name, len(class_name))
        length = user32.GetWindowTextLengthW(hwnd)
        title = ctypes.create_unicode_buffer(max(2, length + 2))
        user32.GetWindowTextW(hwnd, title, len(title))
        found.append((int(hwnd), class_name.value, title.value, bool(user32.IsWindowVisible(hwnd))))
        return 1

    user32.EnumWindows(ctypes.cast(visit, ctypes.c_void_p), 0)
    return found


def responsive_main_window(pid: int) -> tuple[int, str] | None:
    expected_title = "凯旋创智财税专家v3."
    for hwnd, class_name, title, visible in process_windows(pid):
        if not visible or not class_name.startswith("Qt5QWindow") or not title.startswith(expected_title):
            continue
        result = ctypes.c_size_t()
        sent = user32.SendMessageTimeoutW(
            hwnd, WM_NULL, 0, 0, SMTO_ABORTIFHUNG, 2000, ctypes.byref(result)
        )
        if sent:
            return hwnd, title
    return None


def release_launcher(launcher: subprocess.Popen, started_unix: float,
                     deadline: float) -> tuple[bool, list[int], list[int]]:
    rows = process_rows()
    leftovers = [row for row in rows.values() if row.parent_pid == launcher.pid]
    reaped: list[int] = []
    unresolved: list[int] = []
    for row in leftovers:
        opened = open_process(row.pid)
        if not opened:
            unresolved.append(row.pid)
            continue
        handle, image, created = opened
        if created >= started_unix - 1.0:
            remaining_ms = max(0, int((deadline - time.monotonic()) * 1000))
            if remaining_ms and kernel32.TerminateProcess(handle, 125):
                kernel32.WaitForSingleObject(handle, remaining_ms)
            if kernel32.WaitForSingleObject(handle, 0) == WAIT_OBJECT_0:
                reaped.append(row.pid)
            else:
                unresolved.append(row.pid)
        kernel32.CloseHandle(handle)
    if launcher.poll() is None and time.monotonic() < deadline:
        launcher.terminate()
        try:
            launcher.wait(timeout=max(0.0, deadline - time.monotonic()))
        except subprocess.TimeoutExpired:
            pass
    return launcher.poll() is not None, reaped, unresolved


def emit(path: Path, fields: dict[str, object]) -> None:
    with path.open("x", encoding="utf-8", newline="\n") as stream:
        for key, value in fields.items():
            stream.write(f"{key}={json.dumps(value, ensure_ascii=False)}\n")


def run(args: argparse.Namespace) -> int:
    root = args.package_root.resolve(strict=True)
    start_cmd = root / "START.cmd"
    executable = (root / "program" / "caishui-ui-shell.exe").resolve(strict=True)
    manifest_path = root / "manifest.json"
    output = args.output.resolve()
    if not start_cmd.is_file() or not manifest_path.is_file() or not executable.is_file():
        raise ValueError("Candidate requires START.cmd, manifest.json, and program/caishui-ui-shell.exe")
    if output.exists() or not output.parent.is_dir():
        raise ValueError("Output must be a new file in an existing directory")
    hashes = {
        "manifest": sha256(manifest_path),
        "executable": sha256(executable),
        "start_cmd": sha256(start_cmd),
    }
    expected = {
        "manifest": args.expected_manifest_sha256.lower(),
        "executable": args.expected_exe_sha256.lower(),
        "start_cmd": args.expected_start_sha256.lower(),
    }
    if hashes != expected:
        raise ValueError(f"Candidate identity mismatch: actual={hashes}")
    manifest = json.loads(manifest_path.read_text(encoding="utf-8-sig"))
    if manifest.get("sourceCommit") != args.expected_source_commit:
        raise ValueError("Candidate source commit differs from the frozen source")
    exe_entries = [item for item in manifest.get("files", []) if item.get("path") == "program/caishui-ui-shell.exe"]
    if len(exe_entries) != 1 or exe_entries[0].get("sha256", "").lower() != hashes["executable"]:
        raise ValueError("Candidate manifest does not bind the executable hash")

    excluded_same_basename: list[dict[str, object]] = []
    for row in process_rows().values():
        if row.image_name.casefold() != executable.name.casefold():
            continue
        opened = open_process(row.pid, terminate=False)
        if not opened:
            raise ValueError(f"Cannot establish executable path for same-basename PID {row.pid}; refusing uncertain launch")
        handle, image, created_unix = opened
        kernel32.CloseHandle(handle)
        if image.casefold() == str(executable).casefold():
            raise ValueError(f"Candidate executable is already running: PID {row.pid}")
        excluded_same_basename.append({
            "pid": row.pid,
            "executable_path": image,
            "created_utc": datetime.fromtimestamp(created_unix, timezone.utc).isoformat(),
        })

    started_unix = time.time()
    started = datetime.now(timezone.utc).astimezone().isoformat(timespec="milliseconds")
    fields: dict[str, object] = {
        "runner": str(Path(__file__).resolve()),
        "runner_sha256": sha256(Path(__file__).resolve()),
        "candidate_root": str(root),
        "candidate_manifest_sha256": hashes["manifest"],
        "candidate_exe_sha256": hashes["executable"],
        "candidate_start_sha256": hashes["start_cmd"],
        "source_commit": args.expected_source_commit,
        "excluded_same_basename_processes": excluded_same_basename,
        "launcher_command": f'cmd.exe /d /c call "{start_cmd}"',
        "screenshots": 0,
        "user_input_sent": False,
        "files_saved": False,
        "timeout_seconds": args.timeout,
        "started": started,
    }
    launcher: subprocess.Popen | None = None
    app_handle: int | None = None
    app_pid: int | None = None
    status = "failed"
    success = False
    start_deadline = started_unix + min(60.0, args.timeout - 20.0)
    try:
        command = f'call "{start_cmd}" & timeout /t 60 /nobreak >nul'
        launcher = subprocess.Popen(
            ["cmd.exe", "/d", "/c", "call", str(start_cmd)], cwd=str(root),
            stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
            creationflags=subprocess.CREATE_NEW_PROCESS_GROUP | subprocess.CREATE_NO_WINDOW,
        )
        fields["launcher_pid"] = launcher.pid
        selected: tuple[ProcessRow, int, float] | None = None
        while time.time() < start_deadline:
            matches, rows = candidate_processes(executable, launcher.pid, started_unix)
            if len(matches) > 1:
                for _row, handle, _created in matches:
                    kernel32.CloseHandle(handle)
                raise RuntimeError(f"Multiple candidate descendants found: {[item[0].pid for item in matches]}")
            if matches:
                selected = matches[0]
                break
            time.sleep(0.2)
        if not selected:
            raise TimeoutError("No exact candidate EXE descendant of START launcher was found")
        row, app_handle, created_unix = selected
        app_pid = row.pid
        fields.update({"app_pid": app_pid, "app_parent_pid": row.parent_pid,
                       "app_created_utc": datetime.fromtimestamp(created_unix, timezone.utc).isoformat()})
        fields["direct_parent_proven"] = row.parent_pid == launcher.pid
        if not fields["direct_parent_proven"]:
            raise RuntimeError("Candidate process is not a direct child of this START launcher")

        window_deadline = min(start_deadline, time.time() + 20.0)
        window: tuple[int, str] | None = None
        while time.time() < window_deadline:
            window = responsive_main_window(app_pid)
            if window:
                break
            time.sleep(0.2)
        if not window:
            raise TimeoutError("No responsive visible Qt5QWindow with the product title was found")
        hwnd, title = window
        fields.update({"window_handle": hex(hwnd), "window_title": title, "wm_null_responsive": True})
        if not user32.PostMessageW(hwnd, WM_CLOSE, 0, 0):
            raise OSError("PostMessage(WM_CLOSE) failed")
        fields["wm_close_sent"] = True
        remaining = max(1, int((started_unix + args.timeout - time.time()) * 1000))
        wait_result = kernel32.WaitForSingleObject(app_handle, min(15000, remaining))
        fields["app_wait_result"] = "exited" if wait_result == WAIT_OBJECT_0 else "timeout"
        code = exit_code(app_handle)
        fields["app_exit_code"] = code
        if wait_result == WAIT_OBJECT_0 and code == 0:
            status = "completed"
            success = True
        else:
            raise TimeoutError("Candidate did not close normally with exit code 0")
    except Exception as error:
        fields["error"] = f"{type(error).__name__}: {error}"
    finally:
        cleanup_deadline = time.monotonic() + 5.0
        cleanup_errors: list[str] = []
        launcher_released = True
        reaped_helpers: list[int] = []
        unresolved_helpers: list[int] = []
        try:
            if app_handle:
                try:
                    running = exit_code(app_handle) is None
                    fields["forced_reap"] = running
                    if running:
                        if not kernel32.TerminateProcess(app_handle, 125):
                            raise ctypes.WinError(ctypes.get_last_error())
                        remaining_ms = max(0, int((cleanup_deadline - time.monotonic()) * 1000))
                        if remaining_ms:
                            kernel32.WaitForSingleObject(app_handle, remaining_ms)
                        fields["app_exit_code_after_reap"] = exit_code(app_handle)
                        success = False
                        status = "forced_reap_after_failure"
                    fields["process_released"] = kernel32.WaitForSingleObject(app_handle, 0) == WAIT_OBJECT_0
                except Exception as error:
                    cleanup_errors.append(f"app cleanup: {type(error).__name__}: {error}")
                    fields["process_released"] = False
                finally:
                    kernel32.CloseHandle(app_handle)
            else:
                fields["process_released"] = app_pid is None
            if launcher:
                try:
                    launcher_released, reaped_helpers, unresolved_helpers = release_launcher(
                        launcher, started_unix, cleanup_deadline
                    )
                    fields["launcher_exit_code"] = launcher.poll()
                    fields["launcher_released"] = launcher_released
                except Exception as error:
                    cleanup_errors.append(f"launcher cleanup: {type(error).__name__}: {error}")
                    launcher_released = False
                    fields["launcher_released"] = False
            fields["helper_pids_reaped"] = reaped_helpers
            fields["unresolved_launcher_children"] = unresolved_helpers
        except Exception as error:
            cleanup_errors.append(f"cleanup: {type(error).__name__}: {error}")
            success = False
        finally:
            if cleanup_errors:
                fields["cleanup_errors"] = cleanup_errors
                success = False
            fields["runner_status"] = status
            fields["overall_released"] = bool(fields.get("process_released", False) and launcher_released
                                               and not unresolved_helpers)
            fields["ended"] = datetime.now(timezone.utc).astimezone().isoformat(timespec="milliseconds")
            fields["elapsed_seconds"] = round(time.time() - started_unix, 3)
            try:
                emit(output, fields)
            except Exception as error:
                print(f"could not write probe log: {type(error).__name__}: {error}", file=sys.stderr)
                success = False
    return 0 if success and fields.get("overall_released") else 1


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--package-root", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--expected-manifest-sha256", required=True)
    parser.add_argument("--expected-exe-sha256", required=True)
    parser.add_argument("--expected-start-sha256", required=True)
    parser.add_argument("--expected-source-commit", required=True)
    parser.add_argument("--timeout", type=int, default=90)
    args = parser.parse_args()
    if not 60 <= args.timeout <= 90:
        parser.error("--timeout must be between 60 and 90 seconds")
    return args


if __name__ == "__main__":
    try:
        raise SystemExit(run(parse_args()))
    except Exception as error:
        print(f"package smoke preflight error: {error}", file=sys.stderr)
        raise SystemExit(2)
