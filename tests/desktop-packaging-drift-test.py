"""Fail if the native launcher drifts while an immutable package is being sealed."""
import argparse
import contextlib
import importlib.util
import io
import json
from pathlib import Path
import shutil
from types import SimpleNamespace
import unittest
from unittest.mock import patch

parser=argparse.ArgumentParser()
parser.add_argument('--executable',type=Path,required=True)
parser.add_argument('--launcher',type=Path,required=True)
parser.add_argument('--evidence',type=Path,required=True)
parser.add_argument('--source',required=True)
parser.add_argument('--checkpoint',required=True)
options,remaining=parser.parse_known_args()
ROOT=Path(__file__).resolve().parents[1]
options.evidence=options.evidence.resolve()
if options.evidence.exists():raise ValueError('Use a new evidence path; failing candidates are retained')
options.evidence.mkdir(parents=True)
spec=importlib.util.spec_from_file_location('packager',ROOT/'scripts/package-unified-tester.py')
package=importlib.util.module_from_spec(spec);spec.loader.exec_module(package)

class LauncherDriftTest(unittest.TestCase):
    def setUp(self):
        self.root=options.evidence/self._testMethodName;self.root.mkdir()
        base=self.root/'base';(base/'program').mkdir(parents=True)
        placeholder=base/'program/caishui-ui-shell.exe';placeholder.write_bytes(b'Pinned synthetic base')
        manifest=base/'manifest.json';manifest.write_text(json.dumps(dict(files=[package.entry(base,placeholder)])),encoding='utf-8')
        self.destination=self.root/'candidate'
        self.arguments=SimpleNamespace(base=base,destination=self.destination,executable=options.executable.resolve(),
            expected_exe=package.sha(options.executable),launcher=options.launcher.resolve(),expected_launcher=package.sha(options.launcher),
            base_manifest=package.sha(manifest),source=options.source,
            checkpoint=options.checkpoint,samples=None,update_feed='',external_test=False)

    def change_target(self,target):
        data=bytearray(target.read_bytes());data[-1]^=1;target.write_bytes(data)

    def assert_rejected(self):
        with self.assertRaisesRegex(ValueError,'Native launcher (changed during copy|drift before manifest)'),contextlib.redirect_stdout(io.StringIO()):package.stage(self.arguments,ROOT)
        self.assertFalse((self.destination/'manifest.json').exists(),'Do not publish a manifest for a failed candidate')

    def test_drift_during_launcher_copy(self):
        copy=shutil.copyfile
        def drift(source,target,*args,**kwargs):
            result=copy(source,target,*args,**kwargs)
            if Path(source)==self.arguments.launcher:self.change_target(Path(target))
            return result
        with patch.object(package.shutil,'copyfile',side_effect=drift):self.assert_rejected()

    def test_drift_after_inventory_before_seal(self):
        entry=package.entry
        def drift(root,path):
            result=entry(root,path)
            if path.name=='税参谋2.0.exe':self.change_target(path)
            return result
        with patch.object(package,'entry',side_effect=drift):self.assert_rejected()

    def test_pinned_launcher_can_be_sealed(self):
        with contextlib.redirect_stdout(io.StringIO()):package.stage(self.arguments,ROOT)
        manifest=json.loads((self.destination/'manifest.json').read_text(encoding='utf-8'))
        root_entry=next(row for row in manifest['files'] if row['path']=='税参谋2.0.exe')
        self.assertEqual(self.arguments.expected_launcher,manifest['launcherSha256'])
        self.assertEqual(self.arguments.expected_launcher,root_entry['sha256'])
        self.assertEqual(self.arguments.expected_launcher,package.sha(self.destination/'税参谋2.0.exe'))

if __name__=='__main__':unittest.main(argv=['desktop-packaging-drift-test',*remaining])
