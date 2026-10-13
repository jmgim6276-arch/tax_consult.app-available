"""Exercise package-only without HTML and ensure broken relationships still fail."""
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED
import subprocess
import sys
import tempfile
import xml.etree.ElementTree as ET

source=Path(sys.argv[1])
checker=Path(__file__).with_name('pptx-package-contract.py')
with tempfile.TemporaryDirectory() as directory:
    root=Path(directory)
    candidate=root/'chapter.pptx'
    candidate.write_bytes(source.read_bytes())
    command=[sys.executable,str(checker),str(root)]
    result=subprocess.run(command+['--package-only'],capture_output=True,text=True)
    assert result.returncode==0,result.stderr
    assert subprocess.run(command,capture_output=True).returncode!=0,'Strict checks were accidentally bypassed'
    with ZipFile(source) as archive:
        entries={name:archive.read(name) for name in archive.namelist()}
    name='ppt/_rels/presentation.xml.rels'
    tree=ET.fromstring(entries[name])
    next(iter(tree)).set('Target','missing-package-part.xml')
    entries[name]=ET.tostring(tree)
    with ZipFile(candidate,'w',ZIP_DEFLATED) as archive:
        for name,data in entries.items():archive.writestr(name,data)
    assert subprocess.run(command+['--package-only'],capture_output=True).returncode!=0,'Broken package accepted'
print('PASS: package-only needs no HTML, strict mode remains strict, broken relationships rejected')
