"""Negative controls for historical gate release acceptance; only synthetic evidence."""
import hashlib
import json
import os
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.dont_write_bytecode=True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]/"scripts"))
import shuicanmou_regression_gate as gate
from regression_gate_push import delivery_ref


class ReleaseGate(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.receipt = self.root/"regression.json"
        self.file = self.root/"anonymous.json"
        self.file.write_text("{}",encoding="utf-8")
        self.source = "1"*40
        self.shell = "2"*64
        self.tree = "3"*64
        self.state = {"head":self.source,"clean":True}
        self.row = {"status":"passed","detail":"synthetic","evidence":{"anonymous.json":gate.digest(self.file)}}
        self.rows = {}
        for group, keys in gate.load(gate.CATALOG).items():
            directory=self.root/group
            directory.mkdir()
            (directory/"anonymous.json").write_bytes(self.file.read_bytes())
            native={k:dict(self.row) for k in keys}
            (directory/"outcomes.json").write_text(json.dumps(native),encoding="utf-8")
            self.rows.update(gate.aggregate(native,group))
        self.file=self.root/"reports/anonymous.json"
        self.data = dict(schema=1,run="fixture",source=self.state,endSource=self.state,
                         catalogSha256=gate.digest(gate.CATALOG),programSha256=self.shell,endProgramSha256=self.shell,
                         programTreeSha256=self.tree,endProgramTreeSha256=self.tree,checks=self.rows)
        for name, effect in (("on_d", lambda p:Path(p)),("identity",lambda:self.state)):
            mock = patch.object(gate,name,side_effect=effect)
            mock.start()
            self.addCleanup(mock.stop)

    def verify(self):
        self.receipt.write_text(json.dumps(self.data),encoding="utf-8")
        gate.verify(self.receipt,self.source,self.shell,self.tree)

    def test_complete_fixture(self):
        self.verify()

    def test_failed_native_run_cannot_be_promoted_in_summary(self):
        native=self.root/"reports/outcomes.json"
        rows=gate.load(native)
        rows["pdf-layout"]["status"]="failed"
        native.write_text(json.dumps(rows))
        with self.assertRaises(ValueError): self.verify()

    def test_only_post_build_checks_can_wait_for_artifact(self):
        for group, key in (("desktop","update-chain"),("field","antivirus-install")):
            native=self.root/group/"outcomes.json"
            rows=gate.load(native)
            rows[key].update(status="blocked",reasonCode="awaiting-candidate",evidence={})
            native.write_text(json.dumps(rows),encoding="utf-8")
            self.rows.update(gate.aggregate(rows,group))
        with self.assertRaises(ValueError): self.verify()
        gate.verify(self.receipt,self.source,self.shell,self.tree,preseal=True)
        self.rows["word-process"].update(status="blocked",reasonCode="awaiting-candidate")
        self.receipt.write_text(json.dumps(self.data))
        with self.assertRaises(ValueError):
            gate.verify(self.receipt,self.source,self.shell,self.tree,preseal=True)

    def test_missing_case(self):
        self.rows.pop("pdf-layout")
        with self.assertRaises(ValueError): self.verify()

    def test_untested_and_failure_cannot_ship(self):
        for status in ("blocked","failed"):
            self.rows["word-privacy"]["status"] = status
            with self.assertRaises(ValueError): self.verify()

    def test_changed_source_and_runtime(self):
        for k in ("source","endSource","programSha256","endProgramSha256",
                  "programTreeSha256","endProgramTreeSha256","catalogSha256"):
            with self.subTest(k=k),patch.dict(self.data,{k:"old"}),self.assertRaises(ValueError):
                self.verify()

    def test_missing_or_changed_evidence(self):
        self.file.write_text("edited")
        with self.assertRaises(ValueError): self.verify()
        self.file.unlink()
        with self.assertRaises(ValueError): self.verify()

    def test_path_escape_and_empty_evidence(self):
        for files in ({},{"../outside":self.shell},{"D:/outside":self.shell}):
            self.rows["pdf-layout"]["evidence"]=files
            with self.assertRaises(ValueError): self.verify()

    def test_packaged_asset_changes_hash(self):
        tree=self.root/"program"
        tree.mkdir()
        (tree/"x.gif").write_bytes(b"x")
        entries=[{"path":"program/x.gif","sha256":hashlib.sha256(b"x").hexdigest()}]
        self.assertEqual(gate.program_hash(tree),gate.manifest_program_hash(entries))
        (tree/"x.gif").write_bytes(b"y")
        self.assertNotEqual(gate.program_hash(tree),gate.manifest_program_hash(entries))

    def test_delivery_refs(self):
        for ref in ("refs/heads/main","refs/heads/integrate/test","refs/heads/release/next","refs/tags/v1"):
            self.assertTrue(delivery_ref(ref))
        for ref in ("refs/heads/fix/pdf","refs/tags/checkpoint/example"):
            self.assertFalse(delivery_ref(ref))

    def test_delivery_entrypoints(self):
        self.assertIn("verify(args.regression_receipt", (gate.REPO/"packaging/managed_release.py").read_text(encoding="utf-8"))
        for name in ("AGENTS.md","GEMINI.md"):
            self.assertIn("shuicanmou-regression-gate",(gate.REPO/name).read_text(encoding="utf-8"))


if __name__ == "__main__":
    unittest.main()
