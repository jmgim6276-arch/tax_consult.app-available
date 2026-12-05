"""Link the display probe against a specified, independently built account product."""
import argparse
from pathlib import Path
import re
import subprocess
import shutil
import os

p = argparse.ArgumentParser()
p.add_argument('--build', type=Path, required=True)
p.add_argument('--qt', type=Path, required=True)
p.add_argument('--mingw', type=Path, required=True)
p.add_argument('--rebuild-ui', action='store_true', help='Recompile changed UI against the pinned product dependencies')
p.add_argument('--qt-test', action='store_true', help='Link Qt Test for window-coordinate mouse events')
p.add_argument('--source', type=Path, help='Alternative probe source; no product main is linked')
p.add_argument('--output', type=Path, help='Separate output directory for a new probe')
a = p.parse_args()
repo = Path(__file__).resolve().parents[1]
out = a.output.resolve() if a.output else repo / 'build' / 'desktop-display-probe'
out.mkdir(parents=True, exist_ok=True)
source_objects = (a.build / 'object_script.caishui-ui-shell.Release').read_text()
objects = [str((a.build / name).resolve()) for name in source_objects.splitlines()
           if name.strip().endswith('.o') and not name.replace('\\', '/').endswith('/main.o')]
make = (a.build / 'Makefile.Release').read_text()
libs = re.search(r'^LIBS\s*=\s*(.*)$', make, re.M)[1]
libs = libs.replace('release\\caishui-ui-shell_resource_res.o', str(a.build / 'release/caishui-ui-shell_resource_res.o'))
libs = libs.replace('\\', '/')
obj = out / 'probe.o'
compiler = a.mingw / 'bin/g++.exe'
flags = ['-O2', '-std=gnu++11', '-DUNICODE', '-D_UNICODE', '-DCAISHUI_ACCOUNT_CLIENT', '-DCAISHUI_BUSINESS_ENGINE',
         '-finput-charset=UTF-8', '-fexec-charset=UTF-8', '-I' + str(repo / 'app'), '-I' + str(a.build)]
flags.append('-I' + str(repo))
for module in ('', 'QtCore', 'QtGui', 'QtWidgets', 'QtPrintSupport', 'QtXml'):
    flags.append('-I' + str(a.qt / 'include' / module))
if a.qt_test:
    os.environ['PATH'] = os.pathsep.join([str(a.qt.resolve() / 'bin'), str(a.mingw.resolve() / 'bin'), os.environ['PATH']])
    # The product hides help footers if their external assets are missing.
    shutil.copytree(a.build / 'release/assets', out / 'assets')
    flags += ['-DQT_TESTLIB_LIB', '-I' + str(a.qt / 'include/QtTest')]
    libs = '"' + (a.qt / 'lib/libQt5Test.a').resolve().as_posix() + '" ' + libs
subprocess.run([str(compiler), *flags, '-c', str(a.source.resolve() if a.source else repo / 'tests/desktop-display-probe.cpp'), '-o', str(obj)], check=True)
if a.rebuild_ui:
    for name in ('mainwindow', 'accountlogindialog', 'smarttaxworkspace', 'libraryworkspace'):
        replacement=out/(name+'.o')
        subprocess.run([str(compiler),*flags,'-c',str(repo/'app'/(name+'.cpp')),'-o',str(replacement)],check=True)
        objects=[str(replacement) if Path(old).name==name+'.o' else old for old in objects]
response = out / 'link.rsp'
response.write_text(' '.join('"' + value.replace('\\', '/') + '"' for value in [str(obj), *objects]) + '\n' + libs, encoding='utf-8')
subprocess.run([str(compiler), '-mwindows', '-o', str(out / 'desktop-display-probe.exe'), '@' + str(response)], check=True)
print(out / 'desktop-display-probe.exe')
