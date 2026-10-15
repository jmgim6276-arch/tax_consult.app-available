"""Run bounded Issue79 Qt tests without capturing the screen."""
import argparse
import hashlib
import os
from pathlib import Path
import subprocess
import sys
from datetime import datetime, timezone
from typing import Optional


def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def run(executable: Path, slot: str, output: Path, native: bool, timeout: int,
        expected_sha256: str, qt_bin: Optional[Path], mingw_bin: Optional[Path]) -> int:
    executable = executable.resolve(strict=True)
    output.parent.mkdir(parents=True, exist_ok=True)
    if output.exists():
        raise FileExistsError("Refusing to overwrite existing test evidence: " + str(output))
    actual_sha256 = sha256(executable)
    if actual_sha256.lower() != expected_sha256.lower():
        raise ValueError("Executable SHA256 mismatch; refusing to launch")
    env = os.environ.copy()
    runtime_paths = [str(path.resolve()) for path in (qt_bin, mingw_bin) if path]
    if runtime_paths:
        env["PATH"] = os.pathsep.join(runtime_paths + [env.get("PATH", "")])
    env["SYY_SKIP_CAPTURE"] = "1"
    env.pop("SYY_TAX_BURDEN_CAPTURE", None)
    qpa = env.get("QT_QPA_PLATFORM", "")
    plugin_path = ""
    if native:
        if os.name != "nt":
            raise ValueError("Native GUI mode requires Windows")
        if not qt_bin or not mingw_bin:
            raise ValueError("Native mode requires explicit Qt and MinGW bin paths")
        qt_root = qt_bin.resolve().parent
        plugin_dir = qt_root / "plugins" / "platforms"
        if not (plugin_dir / "qwindows.dll").is_file():
            raise FileNotFoundError("Official Qt Windows platform plugin is missing: " + str(plugin_dir / "qwindows.dll"))
        plugin_path = str(plugin_dir.resolve())
        env["QT_QPA_PLATFORM"] = "windows"
        env["QT_QPA_PLATFORM_PLUGIN_PATH"] = plugin_path
        env["QT_PLUGIN_PATH"] = str((qt_root / "plugins").resolve())
        env["QT_AUTO_SCREEN_SCALE_FACTOR"] = "0"
        qpa = "windows"
    elif qpa.lower() in {"windows", ""}:
        qpa = qpa or "unset/native-default"
    if slot not in {"uiLifecycleAndCapture", "recordingTaxBurdenDual", "private-all"}:
        raise ValueError("Unsupported Issue79 test slot: " + slot)
    if native and slot != "uiLifecycleAndCapture":
        raise ValueError("Native mode is restricted to one uiLifecycleAndCapture slot")
    args = [str(executable)]
    if slot != "private-all":
        args.append(slot)
    start = datetime.now(timezone.utc).astimezone().isoformat(timespec="milliseconds")
    proc = None
    output_text = ""
    timed_out = False
    launch_error = ""
    try:
        proc = subprocess.Popen(args, cwd=str(Path.cwd()), env=env,
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                text=True, encoding="utf-8", errors="replace")
        output_text, _ = proc.communicate(timeout=timeout)
    except subprocess.TimeoutExpired:
        timed_out = True
        try:
            proc.terminate()
        except OSError as exc:
            launch_error = "terminate_error=" + str(exc)
        try:
            output_text, _ = proc.communicate(timeout=5)
        except subprocess.TimeoutExpired:
            try:
                proc.kill()
            except OSError as exc:
                launch_error = (launch_error + " " if launch_error else "") + "kill_error=" + str(exc)
            try:
                output_text, _ = proc.communicate(timeout=5)
            except subprocess.TimeoutExpired:
                launch_error = (launch_error + " " if launch_error else "") + "pipe_drain_timeout_after_kill"
                if proc.stdout:
                    proc.stdout.close()
    except Exception as exc:
        launch_error = "launch_error=" + repr(exc)
        if proc and proc.poll() is None:
            try:
                proc.terminate()
            except OSError as stop_exc:
                launch_error += " terminate_error=" + repr(stop_exc)
            try:
                output_text, _ = proc.communicate(timeout=5)
            except subprocess.TimeoutExpired:
                try:
                    proc.kill()
                except OSError as kill_exc:
                    launch_error += " kill_error=" + repr(kill_exc)
                try:
                    output_text, _ = proc.communicate(timeout=5)
                except subprocess.TimeoutExpired:
                    launch_error += " pipe_drain_timeout_after_kill"
                    if proc.stdout:
                        proc.stdout.close()
    end = datetime.now(timezone.utc).astimezone().isoformat(timespec="milliseconds")
    actual_exit = proc.poll() if proc else None
    runner_status = "timeout" if timed_out else "launch_error" if launch_error else "completed"
    code = actual_exit
    metadata = [
        "runner=" + str(Path(__file__).resolve()),
        "runner_sha256=" + sha256(Path(__file__).resolve()),
        "executable=" + str(executable),
        "executable_sha256=" + actual_sha256,
        "expected_executable_sha256=" + expected_sha256.lower(),
        "slot=" + slot,
        "native=" + str(native).lower(),
        "pid=" + (str(proc.pid) if proc else "null_not_started"),
        "started=" + start,
        "ended=" + end,
        "child_exit_code=" + (str(code) if code is not None else "null_not_started_or_unavailable"),
        "runner_status=" + runner_status,
        "process_released=" + str(proc is None or proc.poll() is not None).lower(),
        "launch_or_termination_detail=" + (launch_error or "none"),
        "timeout_seconds=" + str(timeout),
        "qt_qpa_platform=" + (qpa or "unset/native-default"),
        "qt_platform_plugin_path=" + (plugin_path or env.get("QT_QPA_PLATFORM_PLUGIN_PATH", "unset")),
        "qt_auto_screen_scale_factor=" + env.get("QT_AUTO_SCREEN_SCALE_FACTOR", "unset"),
        "SYY_SKIP_CAPTURE=1",
        "SYY_TAX_BURDEN_CAPTURE=unset",
    ]
    output.write_text("\n".join(metadata) + "\n\n--- test output ---\n" + output_text,
                      encoding="utf-8")
    print("\n".join(metadata))
    print("log=" + str(output.resolve()))
    if timed_out:
        return 124
    if launch_error or code is None:
        return 2
    return code


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--exe", required=True, type=Path)
    parser.add_argument("--slot", required=True)
    parser.add_argument("--output", required=True, type=Path)
    parser.add_argument("--expected-exe-sha256", required=True)
    parser.add_argument("--native", action="store_true")
    parser.add_argument("--timeout", type=int, default=90)
    parser.add_argument("--qt-bin", type=Path)
    parser.add_argument("--mingw-bin", type=Path)
    args = parser.parse_args()
    return run(args.exe, args.slot, args.output, args.native, args.timeout,
               args.expected_exe_sha256, args.qt_bin, args.mingw_bin)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except Exception as exc:
        print("runner_error=" + str(exc), file=sys.stderr)
        sys.exit(2)
