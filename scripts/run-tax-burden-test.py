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
        expected_sha256: str, qt_bin: Optional[Path], mingw_bin: Optional[Path],
        capture_dir: Optional[Path], visual_round: Optional[int],
        help_dir: Optional[Path]) -> int:
    executable = executable.resolve(strict=True)
    output.parent.mkdir(parents=True, exist_ok=True)
    if output.exists():
        raise FileExistsError("Refusing to overwrite existing test evidence: " + str(output))
    if capture_dir:
        capture_dir = capture_dir.resolve()
        if not native or slot != "private-all" or visual_round not in {1, 2}:
            raise ValueError("Visual capture requires native private-all and an explicitly approved round 1 or 2")
        if capture_dir.exists():
            raise FileExistsError("Refusing to reuse a visual round directory: " + str(capture_dir))
        capture_dir.mkdir(parents=True)
    elif visual_round is not None:
        raise ValueError("--visual-round requires --capture-dir")
    if slot == "private-all":
        if not help_dir:
            raise ValueError("private-all requires an explicit original help resource directory")
        help_dir = help_dir.resolve(strict=True)
        if not all((help_dir / name).is_file() for name in ("zzssfl.gif", "zzssflyc.gif")):
            raise FileNotFoundError("Original tax burden help GIFs missing under " + str(help_dir))
    actual_sha256 = sha256(executable)
    if actual_sha256.lower() != expected_sha256.lower():
        raise ValueError("Executable SHA256 mismatch; refusing to launch")
    env = os.environ.copy()
    runtime_paths = [str(path.resolve()) for path in (qt_bin, mingw_bin) if path]
    if runtime_paths:
        env["PATH"] = os.pathsep.join(runtime_paths + [env.get("PATH", "")])
    env["SYY_SKIP_CAPTURE"] = "1"
    env.pop("SYY_TAX_BURDEN_CAPTURE", None)
    if capture_dir:
        env["SYY_TAX_BURDEN_CAPTURE"] = str(capture_dir)
    if help_dir:
        env["SYY_TAX_BURDEN_HELP_PATH"] = str(help_dir)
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
    if native and slot != "uiLifecycleAndCapture" and not (capture_dir and slot == "private-all"):
        raise ValueError("Native mode permits one uiLifecycleAndCapture slot or an explicitly approved private visual round")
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
    captures = sorted(capture_dir.glob("*.png")) if capture_dir else []
    capture_mismatch = bool(capture_dir and len(captures) != 15)
    if capture_mismatch and runner_status == "completed" and code == 0:
        runner_status = "capture_count_mismatch"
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
        "tax_burden_help_path=" + (str(help_dir) if help_dir else "unset"),
        "SYY_SKIP_CAPTURE=1",
        "SYY_TAX_BURDEN_CAPTURE=unset",
    ]
    if capture_dir:
        metadata[metadata.index("SYY_TAX_BURDEN_CAPTURE=unset")] = "SYY_TAX_BURDEN_CAPTURE=" + str(capture_dir)
        metadata.extend(["visual_round=" + str(visual_round), "captured_png_count=" + str(len(captures)),
                         "expected_png_count=15"])
        metadata.extend("capture_png=" + path.name + " sha256=" + sha256(path) for path in captures)
    output.write_text("\n".join(metadata) + "\n\n--- test output ---\n" + output_text,
                      encoding="utf-8")
    print("\n".join(metadata))
    print("log=" + str(output.resolve()))
    if timed_out:
        return 124
    if launch_error or code is None:
        return 2
    if capture_mismatch:
        return 1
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
    parser.add_argument("--capture-dir", type=Path)
    parser.add_argument("--visual-round", type=int, choices=(1, 2))
    parser.add_argument("--help-dir", type=Path)
    args = parser.parse_args()
    return run(args.exe, args.slot, args.output, args.native, args.timeout,
               args.expected_exe_sha256, args.qt_bin, args.mingw_bin,
               args.capture_dir, args.visual_round, args.help_dir)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except Exception as exc:
        print("runner_error=" + str(exc), file=sys.stderr)
        sys.exit(2)
