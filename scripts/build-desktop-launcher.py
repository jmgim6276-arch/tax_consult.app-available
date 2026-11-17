"""Build a Unicode GUI launcher; customers do not run a script or need Qt on PATH."""
import argparse
import importlib.util
from pathlib import Path
import subprocess

parser=argparse.ArgumentParser()
parser.add_argument('--mingw',type=Path,required=True)
parser.add_argument('--output',type=Path,required=True)
args=parser.parse_args()
repo=Path(__file__).resolve().parents[1]
spec=importlib.util.spec_from_file_location('release_version',repo/'scripts/release-version.py')
module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
version,_=module.release_version(repo)
args.output.mkdir(parents=True,exist_ok=True)
header=args.output/'launcher-version.h'
header.write_text('#define CAISHUI_LAUNCHER_VERSION L"'+version+'"\n',encoding='utf-8')
resource=args.output/'launcher.rc'
manifest=args.output/'launcher.manifest'
manifest.write_text('<?xml version="1.0" encoding="UTF-8" standalone="yes"?><assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0"><trustInfo xmlns="urn:schemas-microsoft-com:asm.v3"><security><requestedPrivileges><requestedExecutionLevel level="asInvoker" uiAccess="false"/></requestedPrivileges></security></trustInfo></assembly>',encoding='utf-8')
resource.write_text('#include <windows.h>\nVS_VERSION_INFO VERSIONINFO\n FILEVERSION '+version.replace('.',',')+'\n PRODUCTVERSION '+version.replace('.',',')+'\n FILEOS VOS_NT_WINDOWS32\n FILETYPE VFT_APP\n BEGIN\n BLOCK "StringFileInfo" BEGIN BLOCK "080404b0" BEGIN\n VALUE "ProductName", "ShuiCanMou 2.0"\n VALUE "FileVersion", "'+version+'"\n END END\n BLOCK "VarFileInfo" BEGIN VALUE "Translation", 0x0804, 1200 END\n END\n',encoding='utf-8')
with resource.open('a',encoding='utf-8') as stream:stream.write('\n1 RT_MANIFEST "'+str(manifest.resolve()).replace('\\','/')+'"\n')
with resource.open('a',encoding='utf-8') as stream:stream.write('\n1 ICON "'+str(repo/'app/assets/caishui.ico').replace('\\','/')+'"\n')
subprocess.run([str(args.mingw/'bin/windres.exe'),str(resource),'-O','coff','-o',str(args.output/'launcher-res.o')],check=True)
target=args.output/'Caishui.exe'
subprocess.run([str(args.mingw/'bin/g++.exe'),'-O2','-std=gnu++11','-municode','-mwindows','-static',
                '-finput-charset=UTF-8','-fexec-charset=UTF-8','-I'+str(args.output),
                str(repo/'packaging/desktop-launcher.cpp'),str(args.output/'launcher-res.o'),'-o',str(target)],check=True)
print(target)
