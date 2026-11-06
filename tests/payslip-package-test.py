import hashlib
import importlib.util
import tempfile
import unittest
from pathlib import Path

spec = importlib.util.spec_from_file_location('pack', Path(__file__).resolve().parents[1] / 'scripts/payslip-package.py')
pack = importlib.util.module_from_spec(spec)
spec.loader.exec_module(pack)


class PackageTest(unittest.TestCase):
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
