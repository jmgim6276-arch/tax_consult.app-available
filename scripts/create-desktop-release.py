"""Generate immutable public release metadata; does not upload or publish it."""
import argparse
import importlib.util
import json
from pathlib import Path
import re
import sys
from urllib.parse import urlsplit

sys.path.insert(0,str(Path(__file__).resolve().parent))
spec=importlib.util.spec_from_file_location('package_release',Path(__file__).with_name('package-unified-tester.py'))
package=importlib.util.module_from_spec(spec);spec.loader.exec_module(package)

def main():
    parser=argparse.ArgumentParser()
    for name in ('installer','package','notes','output'):parser.add_argument('--'+name,type=Path,required=True)
    parser.add_argument('--expected-manifest',required=True)
    parser.add_argument('--expected-installer',required=True)
    parser.add_argument('--feed-url',required=True)
    parser.add_argument('--download-url',required=True)
    args=parser.parse_args()
    if args.output.exists():raise ValueError('Never overwrite a released identity')
    if not package.https_url(args.feed_url) or not package.https_url(args.download_url) or urlsplit(args.feed_url).hostname!=urlsplit(args.download_url).hostname:
        raise ValueError('Feed and installer must use the same approved HTTPS origin')
    manifest=args.package/'manifest.json'
    if package.sha(manifest)!=args.expected_manifest:raise ValueError('Unexpected package identity')
    if not re.fullmatch('[0-9a-f]{64}',args.expected_installer) or package.sha(args.installer)!=args.expected_installer:
        raise ValueError('Use the independently verified installer SHA256')
    data=json.loads(manifest.read_text(encoding='utf-8'))
    if data['version']!=package.VERSION or package.executable_version(args.installer.resolve())!=package.VERSION or not re.fullmatch('[0-9a-f]{40}',data['sourceCommit']):
        raise ValueError('Release identity/version mismatch')
    notes=args.notes.read_text(encoding='utf-8-sig').strip()
    if not notes or len(notes)>4000:raise ValueError('Use 1–4000 characters of public release notes')
    output=dict(schemaVersion=1,product='caishui-expert',channel=package.CHANNEL,version=package.VERSION,
        notes=notes,downloadUrl=args.download_url,bytes=args.installer.stat().st_size,
        sha256=package.sha(args.installer),sourceCommit=data['sourceCommit'])
    args.output.parent.mkdir(parents=True,exist_ok=True)
    with args.output.open('x',encoding='utf-8',newline='\n') as stream:json.dump(output,stream,ensure_ascii=False,indent=2)
    print(json.dumps(dict(version=output['version'],bytes=output['bytes'],sha256=output['sha256'],published=False)))

if __name__=='__main__':main()
