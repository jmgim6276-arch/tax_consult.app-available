"""Fresh-process original-entry comparison over all six existing HTML themes."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess

cli=argparse.ArgumentParser();cli.add_argument('--exe',type=Path,required=True);cli.add_argument('--output',type=Path,required=True)
cli.add_argument('--phase1-default',type=Path,required=True);cli.add_argument('--themes',nargs='+',default=['simple','lively','dark','official','retro','random']);args=cli.parse_args()
args.output.mkdir(parents=True,exist_ok=False)
evidence=[]
for theme in args.themes:
    environment=os.environ.copy();environment['INTEGRATED_THEME']=theme
    # Qt randomizes QSet iteration per process, including theme dependency tags.
    # Pin only the test processes; production selection/order remains untouched.
    environment['QT_HASH_SEED']='0'
    environment.pop('INTEGRATED_ORACLE_ROLE',None);environment.pop('INTEGRATED_BLOCK_MODE',None)
    generated=args.output/theme;environment['INTEGRATED_OUTPUT']=str(generated.resolve())
    log=args.output/(theme+'-combined.log')
    process=subprocess.run([str(args.exe.resolve()),'fullEightChaptersAndIndependentOriginals','-o',str(log.resolve())+',txt'],env=environment,timeout=90)
    assert process.returncode==0,log
    default=args.output/(theme+'-default');environment['INTEGRATED_OUTPUT']=str(default.resolve())
    environment['INTEGRATED_ORACLE_ROLE']='independent';environment['INTEGRATED_BLOCK_MODE']='off'
    log=args.output/(theme+'-default.log')
    process=subprocess.run([str(args.exe.resolve()),'fullEightChaptersAndIndependentOriginals','-o',str(log.resolve())+',txt'],env=environment,timeout=90)
    assert process.returncode==0,log
    for kind in ('financial','tax','invoices','closure','equity'):
        original=(default/('original-'+kind+'.html')).read_bytes()
        marked=(generated/'independent'/('original-'+kind+'.html')).read_bytes()
        stripped=re.sub(rb'<!--report-block:[a-z-]+:(?:begin|end)-->\r?\n',b'',marked)
        stripped=re.sub(rb'/\*report-chart:[A-Za-z0-9_]+:(?:begin|end)\*/',b'',stripped)
        assert original==stripped,(theme,kind,'marker stripping changed the original document')
        if theme=='simple':
            assert original==(args.phase1_default/('original-'+kind+'.html')).read_bytes(),(kind,'default output differs from phase-one binary')
        evidence.append(dict(theme=theme,kind=kind,defaultSha256=hashlib.sha256(original).hexdigest(),
            markersOnly=True,phase1BinaryComparison=theme=='simple'))
    (args.output/'result.json').write_text(json.dumps(evidence,indent=2),encoding='utf8')
print(json.dumps({'passed':True,'themes':len(args.themes),'originalDocuments':len(evidence),'phase1BinaryComparisons':sum(e['phase1BinaryComparison'] for e in evidence)}))
