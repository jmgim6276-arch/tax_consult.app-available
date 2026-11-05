"""Pinned parent identity must not be inferred from the package under test."""
import importlib.util,json,tempfile,unittest
from pathlib import Path
from unittest.mock import patch

spec=importlib.util.spec_from_file_location('packager',Path(__file__).resolve().parents[1]/'scripts/invoicebatch-package.py')
packager=importlib.util.module_from_spec(spec);spec.loader.exec_module(packager)

class PackageTest(unittest.TestCase):
    def test_both_fixed_baselines_and_identity_rejection(self):
        self.assertEqual(packager.BASELINES['p0'][2],5583)
        self.assertEqual(packager.BASELINES['complete02'][2],6190)
        for baseline,(source,digest,count) in packager.BASELINES.items():
            with tempfile.TemporaryDirectory() as tmp:
                root=Path(tmp);manifest={'sourceCommit':source,'files':[{}]*count}
                def write(): (root/'manifest.json').write_text(json.dumps(manifest),encoding='utf8')
                write()
                with patch.object(packager,'sha',return_value=digest):
                    self.assertEqual(len(packager.read_parent(root,baseline)['files']),count)
                    manifest['sourceCommit']='wrong';write()
                    with self.assertRaisesRegex(ValueError,'source/count'):packager.read_parent(root,baseline)
                    manifest['sourceCommit']=source;manifest['files'].pop();write()
                    with self.assertRaisesRegex(ValueError,'source/count'):packager.read_parent(root,baseline)
                with patch.object(packager,'sha',return_value='wrong'):
                    with self.assertRaisesRegex(ValueError,'manifest'):packager.read_parent(root,baseline)

if __name__=='__main__':unittest.main()
