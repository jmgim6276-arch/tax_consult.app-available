import hashlib
import importlib.util
import tempfile
import unittest
import json
from unittest.mock import patch
from pathlib import Path

spec = importlib.util.spec_from_file_location('pack', Path(__file__).resolve().parents[1] / 'scripts/payslip-package.py')
pack = importlib.util.module_from_spec(spec)
spec.loader.exec_module(pack)


class PackageTest(unittest.TestCase):
    def test_drift_after_component_copy_before_manifest_is_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp);parent=root/'parent';target=root/'target';components=root/'components'
            (parent/'program').mkdir(parents=True);components.mkdir()
            (parent/'program/caishui-ui-shell.exe').write_bytes(b'old')
            (parent/'program/invoice-processing-pdf-worker.exe').write_bytes(b'worker')
            (components/'library.py').write_bytes(b'expected')
            exe=root/'new.exe';exe.write_bytes(b'new')
            original_sha=pack.sha
            entries=[dict(path=str(f.relative_to(parent)).replace('\\','/'),bytes=f.stat().st_size,sha256=original_sha(f)) for f in parent.rglob('*') if f.is_file()]
            class PinnedFiles(list):
                def __len__(self):return 6190
            parent_manifest=dict(sourceCommit=pack.PARENT_SOURCE,files=PinnedFiles(entries))
            (parent/'manifest.json').write_text('{}')
            cm=root/'components.json';cm.write_text(json.dumps(dict(files=[dict(path='library.py',bytes=8,sha256=original_sha(components/'library.py'))])))
            original_loads=pack.json.loads;original_glob=Path.rglob
            def load(text,*args,**kwargs):return parent_manifest if text=='{}' else original_loads(text,*args,**kwargs)
            def sha(path):return pack.PARENT_MANIFEST if Path(path)==parent/'manifest.json' else original_sha(path)
            def scan(path,pattern):
                if path==target:(target/'program/payslip-deps/library.py').write_bytes(b'modified')
                return original_glob(path,pattern)
            args=['pack','--parent',str(parent),'--destination',str(target),'--source','test','--checkpoint','test','--exe',str(exe),'--exe-sha',original_sha(exe),'--components',str(components),'--component-manifest',str(cm),'--component-manifest-sha',original_sha(cm)]
            def git(args,**kwargs):return '' if 'status' in args else 'test'
            with patch('sys.argv',args),patch.object(pack,'sha',side_effect=sha),patch.object(pack,'WORKER_SHA',original_sha(parent/'program/invoice-processing-pdf-worker.exe')),patch.object(pack.json,'loads',side_effect=load),patch.object(pack.subprocess,'check_output',side_effect=git),patch.object(Path,'rglob',scan):
                with self.assertRaisesRegex(ValueError,'identity'):
                    pack.main()

    def test_modified_component_cannot_pass(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / 'dependency.py').write_bytes(b'expected')
            entries = [dict(path='dependency.py', bytes=8, sha256=hashlib.sha256(b'expected').hexdigest())]
            pack.verify(root, entries)
            (root / 'dependency.py').write_bytes(b'modified')
            with self.assertRaisesRegex(ValueError, 'identity'):
                pack.verify(root, entries)

    def test_component_cannot_escape_or_alias(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for name in ['../outside', '/outside', 'C:/outside', 'a/../b', 'a\\b']:
                with self.assertRaises(ValueError):
                    pack.inside(root, name)


if __name__ == '__main__':
    unittest.main(verbosity=2)
