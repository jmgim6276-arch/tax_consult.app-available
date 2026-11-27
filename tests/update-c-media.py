"""Relink the media probe with real product objects and run from a separate runtime."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    for name in ("build","program","qt","mingw","evidence"):
        ap.add_argument("--"+name, type=Path, required=True)
    args = ap.parse_args()
    build, program, qt, mingw, output = (p.resolve() for p in (
        args.build,args.program,args.qt,args.mingw,args.evidence))
    output.mkdir(parents=True, exist_ok=False)
    qa = output/"program"
    qa.mkdir()
    for folder in ("assets","platforms","imageformats","styles","iconengines"):
        if (program/folder).is_dir():
            shutil.copytree(program/folder,qa/folder)
    for dll in program.glob("*.dll"):
        shutil.copyfile(dll,qa/dll.name)
    shutil.copyfile(qt/"bin/Qt5Test.dll",qa/"Qt5Test.dll")
    objects=(build/"object_script.caishui-ui-shell.Release").read_text().splitlines()
    inputs=[x for x in objects if not x.strip().strip('"').replace(chr(92),"/").endswith("/main.o")]
    if len(inputs)+1 != len(objects):
        raise ValueError("Expected one product main.o")
    (build/"update-c.objects").write_text("\n".join(inputs)+"\n")
    source=Path(__file__).resolve().with_suffix(".cpp")
    rules = ["include Makefile.Release", "update-c-probe.o: FORCE",
             f'\t$(CXX) -c $(CXXFLAGS) $(INCPATH) -I"{qt.as_posix()}/include/QtTest" -o $@ "{source.as_posix()}"',
             "update-c-probe.exe: update-c-probe.o",
             f'\t$(LINKER) -mconsole -mthreads -o $@ $< update-c.objects -L"{qt.as_posix()}/lib" -lQt5Test $(LIBS)']
    (build/"update-c.make").write_text("\n".join(rules)+"\n")
    env=dict(os.environ,PATH=str(mingw)+";"+str(qt/"bin")+";"+os.environ["PATH"])
    subprocess.run([mingw/"mingw32-make.exe","-f","update-c.make","update-c-probe.exe"],
                   cwd=build,env=env,check=True)
    shutil.copyfile(build/"update-c-probe.exe",qa/"probe.exe")
    for scale in ("1.5","3"):
        env={k:v for k,v in os.environ.items() if not k.startswith(("QT_","SYY_"))}
        env.update(QT_SCALE_FACTOR=scale,QT_FONT_DPI="96",QT_AUTO_SCREEN_SCALE_FACTOR="0",
                   QT_QPA_PLATFORM="windows",QT_PLUGIN_PATH=str(qa),PATH=str(qa)+";"+os.environ["SystemRoot"]+"/System32")
        for key in ("APPDATA","LOCALAPPDATA"):
            env[key]=str(output/("profile-"+scale)/key)
        with (output/("media-"+scale+".log")).open("wb") as log:
            subprocess.run([qa/"probe.exe",output/("screens-"+scale)],cwd=qa,env=env,
                           stdout=log,stderr=subprocess.STDOUT,check=True,timeout=90)


if __name__ == "__main__":
    main()
