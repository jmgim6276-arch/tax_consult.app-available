"""Exercise exact archived private recipe guards; never create a real package."""
import ast
import concurrent.futures
import hashlib
import importlib.util
import re
import tempfile
import unittest
from pathlib import Path, PurePosixPath

REPO = Path(__file__).resolve().parents[1]
ARCHIVE = REPO / 'packaging/payslip-v2-candidate-1109.recipe.txt'
ARCHIVE_SHA = '7ae20a868ed0292854cb61800eb2eb5f7f25f101494658a9416b0a4b5f046711'
spec = importlib.util.spec_from_file_location('package_helpers', REPO / 'scripts/package-unified-tester.py')
helpers = importlib.util.module_from_spec(spec)
spec.loader.exec_module(helpers)

# The archival script pins local source/build/package locations, so importing
# its top-level stage would be inappropriate. Execute its two unchanged pure
# validation functions only, under their original dependencies.
parsed = ast.parse(ARCHIVE.read_text(encoding='utf8'))
guards = ast.Module(body=[node for node in parsed.body if isinstance(node, ast.FunctionDef)
                         and node.name in ('inside', 'check')], type_ignores=[])
scope = dict(Path=Path, PurePosixPath=PurePosixPath, re=re, concurrent=concurrent, sha=helpers.sha)
exec(compile(guards, str(ARCHIVE), 'exec'), scope)
inside, check = scope['inside'], scope['check']


class RecipeGuards(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.root = Path(self.temp.name)
        self.path = self.root / 'program/匿名文件.bin'
        self.path.parent.mkdir()
        self.path.write_bytes(b'fixed-input')
        self.entry = dict(path='program/匿名文件.bin', bytes=11, sha256=helpers.sha(self.path))

    def tearDown(self):
        self.temp.cleanup()

    def test_archive_exactly_matches_sealed_recipe(self):
        self.assertEqual(hashlib.sha256(ARCHIVE.read_bytes()).hexdigest(), ARCHIVE_SHA)

    def test_1110_archive_keeps_the_same_verified_file_guards(self):
        next_archive = REPO / 'packaging/payslip-v2-candidate-1110.recipe.txt'
        self.assertEqual(hashlib.sha256(next_archive.read_bytes()).hexdigest(),
                         '65f851855105aa6c30e1b0c12ca7201a335b99a4e4ac4861988ba64fb84c9156')
        next_tree = ast.parse(next_archive.read_text(encoding='utf8'))
        next_guards = ast.Module(body=[node for node in next_tree.body if isinstance(node, ast.FunctionDef)
                                      and node.name in ('inside', 'check')], type_ignores=[])
        self.assertEqual(ast.dump(next_guards), ast.dump(guards))

    def test_valid_expected_file_passes(self):
        check(self.root, [self.entry])

    def test_same_length_content_drift_is_rejected(self):
        self.path.write_bytes(b'other-input')
        with self.assertRaises(AssertionError):
            check(self.root, [self.entry])

    def test_size_missing_and_invalid_expected_values_are_rejected(self):
        for changes in [dict(bytes=12), dict(bytes=-1), dict(bytes=True), dict(sha256='x'*64)]:
            with self.subTest(changes=changes), self.assertRaises(AssertionError):
                check(self.root, [dict(self.entry, **changes)])
        self.path.unlink()
        with self.assertRaises(AssertionError):
            check(self.root, [self.entry])

    def test_duplicate_case_insensitive_path_is_rejected(self):
        with self.assertRaises(AssertionError):
            check(self.root, [self.entry, dict(self.entry, path='PROGRAM/匿名文件.bin')])

    def test_unsafe_paths_are_rejected(self):
        for name in ('../outside', 'program/../outside', '/absolute', 'C:/absolute',
                     'program\\outside', 'program//outside', 'program/./outside'):
            with self.subTest(name=name), self.assertRaises((AssertionError, ValueError)):
                inside(self.root, name)


if __name__ == '__main__':
    unittest.main()
