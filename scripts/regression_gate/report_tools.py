"""Helpers for the native financial/PDF and Word gates. All inputs are synthetic."""
import json
import os
from pathlib import Path
import subprocess


class MissingTool(Exception):
    """A required local tool or fixture is not configured."""


def windows_tool(folder, executable):
    if not folder or not (path := Path(folder, executable)).is_file():
        raise MissingTool(f"Configure the directory containing {executable}")
    return path.resolve()


class Runner:
    def __init__(self, ctx):
        self.repo = Path(ctx.repo).resolve()
        self.out = Path(ctx.out).resolve()
        self.config = ctx.config.get("reports", {})
        self.work = Path(self.config.get("work", self.out / "report-work")).resolve()
        self.work.mkdir(parents=True, exist_ok=True)
        self.out.mkdir(parents=True, exist_ok=True)
        self.env = os.environ.copy()
        for key, name in (("TEMP", "t"), ("TMP", "t"), ("LOCALAPPDATA", "profile/local"),
                          ("APPDATA", "profile/roaming"), ("USERPROFILE", "profile")):
            value = self.work / name
            value.mkdir(parents=True, exist_ok=True)
            self.env[key] = str(value)
        for name in ("Desktop", "Documents", "local/Microsoft/Windows/INetCache/Content.Word",
                     "roaming/Microsoft/Templates"):
            (self.work / "profile" / name).mkdir(parents=True, exist_ok=True)
        self.env.update(PYTHONDONTWRITEBYTECODE="1", PYTHONUTF8="1", QML_DISABLE_DISK_CACHE="1")
        if self.config.get("edge"):
            self.env["SYY_WORD_BROWSER_PATH"] = self.config["edge"]
        self.env["QT_QPA_PLATFORM"] = "offscreen"
        if self.config.get("python"):
            self.env["PATH"] = str(Path(self.config["python"]).parent) + os.pathsep + self.env["PATH"]
        runtime = self.config.get("runtime")
        if runtime:
            self.env["SYY_REPORT_RUNTIME_ROOT"] = runtime
            self.env["SYY_EXCEL_PARSER_PATH"] = str(Path(runtime) / "excel-parser.exe")
            self.env["PYTHONPATH"] = str(Path(runtime) / "payslip-deps")

    def environment(self, bits):
        config = self.config
        qmake = windows_tool(config.get(f"qt{bits}"), "qmake.exe")
        make = windows_tool(config.get(f"mingw{bits}"), "mingw32-make.exe")
        env = self.env.copy()
        env["PATH"] = os.pathsep.join((str(qmake.parent), str(make.parent), env["PATH"]))
        plugin_root = qmake.parent.parent / "plugins"
        if plugin_root.is_dir():
            env["QT_PLUGIN_PATH"] = str(plugin_root)
        return env, qmake, make

    def execute(self, args, cwd=None, env=None, timeout=180):
        try:
            proc = subprocess.run([str(arg) for arg in args], cwd=cwd or self.work,
                                  env=env or self.env, capture_output=True, timeout=timeout,
                                  creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
        except FileNotFoundError as error:
            raise MissingTool(f"Missing executable {Path(args[0]).name}") from error
        output = (proc.stdout + proc.stderr).decode("utf-8", "replace")
        if proc.returncode:
            raise RuntimeError(f"{Path(args[0]).name} exited {proc.returncode}\n{output[-4000:]}")
        return output

    def build(self, project, bits=32):
        project = self.repo / project
        env, qmake, make = self.environment(bits)
        folder = self.work / "builds" / project.stem
        folder.mkdir(parents=True, exist_ok=True)
        self.execute([qmake, project, "CONFIG+=release", "CONFIG-=debug"], cwd=folder, env=env)
        with (folder / "build.log").open("w", encoding="utf-8") as output:
            try:
                output.write(self.execute([make, "-j" + str(self.config.get("jobs", 3))],
                                          cwd=folder, env=env, timeout=1200))
            except Exception as error:
                output.write(str(error)); raise
        target = "word-export-worker" if project.stem == "word-worker" else project.stem
        exe = folder / "release" / (target + ".exe")
        if not exe.is_file():
            raise RuntimeError(f"{target} did not build")
        return exe

    def record(self, name, detail):
        path = self.out / ("report-" + name + ".json")
        path.write_text(json.dumps(detail, indent=2, ensure_ascii=False), encoding="utf-8")
        return path.name
