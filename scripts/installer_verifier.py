"""Build a dependency-free, read-only verifier with pinned expected file hashes."""
import sys
import hashlib
import json
from pathlib import Path
import subprocess
import shutil


def build_verifier(repo, root, paths, output, compiler='g++.exe'):
    rows=[]
    for path in paths:
        relative=path.relative_to(root).as_posix()
        with path.open('rb') as stream:
            digest=hashlib.file_digest(stream,'sha256').hexdigest()
        # UTF-8 source + wide literal handles Chinese names without a code-page dependency.
        name=json.dumps(relative,ensure_ascii=False)
        rows.append('{L'+name+','+str(path.stat().st_size)+'ULL,"'+digest+'"}')
    (output/'installer-files.h').write_text('static const Entry entries[]={\n'+',\n'.join(rows)+'\n};\n',encoding='utf-8')
    target=output/'installer-verify.exe'
    manifest=output/'verifier.manifest'
    manifest.write_text('<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0"><trustInfo xmlns="urn:schemas-microsoft-com:asm.v3"><security><requestedPrivileges><requestedExecutionLevel level="asInvoker" uiAccess="false"/></requestedPrivileges></security></trustInfo></assembly>',encoding='utf-8')
    resource=output/'verifier.rc'
    resource.write_text('1 24 "'+manifest.resolve().as_posix()+'"',encoding='utf-8')
    windres=Path(shutil.which(str(compiler)) or compiler).resolve().parent/'windres.exe'
    resource_object=output/'verifier-resource.o'
    subprocess.run([str(windres),str(resource),'-O','coff','-o',str(resource_object)],check=True)
    command=[str(compiler),'-O2','-std=gnu++11','-municode','-static','-finput-charset=UTF-8','-fexec-charset=UTF-8','-I'+str(output),str(repo/'packaging/installer-verifier.cpp'),str(resource_object),'-ladvapi32','-lole32','-luuid','-o',str(target)]
    with (output/'verifier-build.log').open('wb') as log:
        subprocess.run(command,stdout=log,stderr=subprocess.STDOUT,check=True)
    subprocess.run([sys.executable, "-B", str(repo / "scripts/sign_pe.py"), "verifier", str(target)], check=True)
    return target
