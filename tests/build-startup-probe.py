"""Link a startup timing probe against an existing Qt 5.9 MinGW release build.

Run in a separate build/runtime directory. Supply the two production object trees
in separate runs. The 1210 probe requires --before. The runtime must contain the
matching Qt DLLs, platforms plugin and product assets. Use run-startup-lifecycle.py
with the resulting probe binaries to compare the same actions against loopback.
"""
import argparse
import os
from pathlib import Path
import re
import subprocess


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build", type=Path, required=True)
    parser.add_argument("--qt", type=Path, required=True)
    parser.add_argument("--compiler", type=Path, required=True)
    parser.add_argument("--runtime", type=Path, required=True)
    parser.add_argument("--before", action="store_true")
    args = parser.parse_args()
    build = args.build.resolve(strict=True)
    runtime = args.runtime.resolve(strict=True)
    compiler = args.compiler.resolve(strict=True)
    qt = args.qt.resolve(strict=True)
    driver = Path(__file__).with_name("startup-lifecycle-probe.cpp").resolve()
    source = (build / "Makefile.Release").read_text(encoding="utf8")
    variables = {}
    for name in ("CXXFLAGS", "INCPATH", "DEFINES", "LFLAGS", "LIBS"):
        variables[name] = re.search(r"^" + name + r"\s*=\s*(.*)$", source, re.M)[1]
    env = dict(os.environ, PATH=os.pathsep.join([str(compiler.parent), str(qt / "bin"), os.environ["PATH"]]))
    flags = variables["CXXFLAGS"].replace("$(DEFINES)", variables["DEFINES"]).split()
    flags += variables["INCPATH"].split() + ["-I" + str(qt / "include/QtTest"), "-DQT_TESTLIB_LIB"]
    if args.before:
        flags.append("-DSTARTUP_BEFORE")
    obj = runtime / "probe.o"
    subprocess.run([compiler, *flags, "-c", driver, "-o", obj], cwd=build, env=env, check=True)
    objects = (build / "object_script.caishui-ui-shell.Release").read_text(encoding="utf8")
    entries, count = re.subn(r"(?mi)^.*[/\\]main\.o\s*$", lambda _: obj.as_posix(), objects)
    if count != 1:
        raise ValueError("Expected exactly one application entry point")
    listing = runtime / "probe.objects"
    listing.write_text(entries, encoding="utf8")
    subprocess.run([compiler, *variables["LFLAGS"].split(), "-mconsole", "-o", runtime / "probe.exe",
                    listing, *variables["LIBS"].split(), "-lQt5Test"], cwd=build, env=env, check=True)


if __name__ == "__main__":
    main()
