"""Issue86: create a new local full candidate, retaining known baseline drift evidence."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import subprocess

BASE_MANIFEST = 'c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5'
KNOWN_DRIFT = {
    'program/library/templates/费用报销明细单（横版，3行）.xls':
        ('d019f6897cf511cadd74cd91cf71abb8e72109050b8ca2bb7a11227db58842ac', '48ed66c92f716dc2a00bc37f49583793f407e715e373a6264384083f8be90736'),
    'program/library/templates/费用报销明细单（竖版，6行）.xls':
        ('eb0c7e7bc1bb267d702f057a6b1c707d1cca330f08f3aefe50a82a55ac8a5b0d', 'dbfe5e4be106223c2a42c4b1d55c3b6b31d1692c118c7a6ea961f646a5729b73'),
}

def digest(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()

def main(args):
    repo = Path(__file__).resolve().parents[1]
    head = subprocess.check_output(['git','rev-parse','HEAD'],cwd=repo,text=True).strip()
    if args.source != head:
        raise ValueError('Source must be the actual committed HEAD')
    if subprocess.check_output(['git','status','--porcelain','--untracked-files=no'],cwd=repo,text=True).strip():
        raise ValueError('Commit scoped work before staging a source-identified candidate')
    untracked = subprocess.check_output(['git','ls-files','--others','--exclude-standard'],cwd=repo,text=True).splitlines()
    for name in untracked:
        if not name.startswith(('capture/','report-oracle-output/')) and name not in ('sample-contracts.json','scenario-registry.json'):
            raise ValueError('Uncommitted source or unknown artifact: '+name)
    base, target, application = args.base.resolve(), args.output.resolve(), args.application.resolve()
    if target.exists() or target == base or target.is_relative_to(base):
        raise ValueError('Output must be a separate new directory')
    if digest(base/'manifest.json') != BASE_MANIFEST:
        raise ValueError('Unexpected base manifest')
    original = json.loads((base/'manifest.json').read_text(encoding='utf-8-sig'))
    inputs, drift = [], []
    for entry in original['files']:
        name = entry['path']; relative = Path(name)
        if relative.is_absolute() or '..' in relative.parts or ':' in name or '\\' in name:
            raise ValueError('Unsafe path: '+name)
        source = base/relative
        if not source.is_file() or source.is_symlink() or not source.resolve().is_relative_to(base):
            raise ValueError('Invalid source file: '+name)
        actual = digest(source)
        if actual != entry['sha256'] or source.stat().st_size != entry['bytes']:
            if KNOWN_DRIFT.get(name) != (entry['sha256'], actual) or source.stat().st_size != entry['bytes']:
                raise ValueError('Unexpected baseline drift: '+name)
            drift.append({'path':name,'baseExpectedSha256':entry['sha256'],'actualPreservedSha256':actual,
                          'status':'historical mismatch; template acceptance remains unverified'})
        inputs.append((name, application if name == 'program/caishui-ui-shell.exe' else source))
    if len(drift) != 2:
        raise ValueError('Reconcile changed baseline drift before staging')
    target.mkdir(parents=True)
    marker = target/'STAGING_INCOMPLETE.txt'
    marker.write_text('Staging incomplete; do not use this directory.\n', encoding='utf-8')
    entries = []
    for name, source in inputs:
        destination = target/name; destination.parent.mkdir(parents=True,exist_ok=True)
        shutil.copy2(source,destination)
        entries.append({'path':name,'bytes':destination.stat().st_size,'sha256':digest(destination)})
    notes = target/'买车卖车试用说明.txt'
    notes.write_text('Issue86 买车、卖车算税内部候选，用户尚未验收。\n'
        '双击本目录START.cmd，进入买车、卖车算税；金额固定元，买卖上下同屏。\n'
        '底部两注意事项原动画素材仍缺，入口待接；发票为匿名金额示意。\n'
        '继承两份费用报销模板的历史hash差异，详情见manifest knownBaselineDrift；未修旧包或旧清单。\n'
        '旧统一包、旧回退目录和输入保持原状。干净Windows、生产账号、全部原报告等价未验。\n'
        '回退使用财税工资_统一整合_20261010_02整目录。\n',encoding='utf-8')
    manifest = {
        'schemaVersion':1,'scope':'Issue86 internal module candidate only; not customer distribution',
        'issue':'https://github.com/jmgim6276-arch/caishui-suiyue/issues/86',
        'sourceCommit':head,'sourceCheckpoint':args.checkpoint,
        'fixedModuleBase':'11d49319e2e39cd6be86ecff55def5d5366aa50e',
        'baseRuntimeSource':original['sourceCommit'],'baseManifestSha256':BASE_MANIFEST,
        'build':original['build'],'moduleUserAccepted':False,'userIntegrationAccepted':False,
        'cleanWindowsTested':False,'runtimeVerification':'pending candidate verification',
        'knownBaselineDrift':drift,'files':entries,
        'auxiliaryFiles':[{'path':notes.name,'bytes':notes.stat().st_size,'sha256':digest(notes)}],
    }
    for entry in entries:
        path=target/entry['path']
        if path.stat().st_size != entry['bytes'] or digest(path) != entry['sha256']:
            raise ValueError('Candidate copy verification failed: '+entry['path'])
    (target/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2),encoding='utf-8')
    marker.unlink()
    print(json.dumps({'path':str(target),'filesVerified':len(entries),
        'manifestSha256':digest(target/'manifest.json'),'exeSha256':digest(target/'program/caishui-ui-shell.exe'),
        'sourceCommit':head,'knownBaselineDrift':len(drift)},ensure_ascii=False))

if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('base','output','application'):parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--source',required=True);parser.add_argument('--checkpoint',required=True)
    main(parser.parse_args())
