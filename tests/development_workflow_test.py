"""Failure-oriented checks for reusable workflow gates; synthetic files only."""
import importlib.util
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


def load(name):
    spec = importlib.util.spec_from_file_location(name, ROOT / "scripts" / (name + ".py"))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


documents = load("check-development-workflow")
packages = load("verify-runtime-package")


class WorkflowTest(unittest.TestCase):
    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory()
        self.addCleanup(self.temporary.cleanup)
        self.root = Path(self.temporary.name)

    def write(self, path, text):
        p = self.root / path
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(text, encoding="utf-8")

    def test_chinese_and_duplicate_heading_links(self):
        self.write("README.md", "[一](docs/guide.md#新-agent-入口) [二](docs/guide.md#重复-1)")
        self.write("docs/guide.md", "# 新 Agent 入口\n## 重复\n## 重复\n")
        result = documents.check_documents(self.root, ["README.md"])
        self.assertTrue(result["passed"], result)
        self.assertEqual(2, result["anchors"])

    def test_missing_file_and_anchor_fail(self):
        self.write("README.md", "[丢失](missing.md) [旧标题](guide.md#旧标题)")
        self.write("guide.md", "# 新标题\n")
        result = documents.check_documents(self.root, ["README.md"])
        self.assertFalse(result["passed"])
        self.assertEqual({"missing-target", "missing-anchor"}, {e["error"] for e in result["errors"]})

    def test_agent_rule_pointer_and_check_command_fail_when_missing(self):
        self.write("AGENTS.md", "Read `docs/missing.md` and run `python scripts/missing.py`.")
        result = documents.check_documents(self.root, ["AGENTS.md"])
        self.assertFalse(result["passed"])
        self.assertEqual(2, len(result["errors"]))

    def test_examples_and_machine_paths_are_not_verified(self):
        self.write("README.md", "```text\n[示例](missing.md)\n```\n[外部](C:/old-machine/report.md)")
        result = documents.check_documents(self.root, ["README.md"])
        self.assertTrue(result["passed"], result)
        self.assertEqual(1, len(result["externalMachinePaths"]))
        self.assertEqual(0, result["localLinks"])

    def test_invalid_encoding_and_repository_escape_fail(self):
        (self.root / "README.md").write_bytes(b"\xff")
        self.assertFalse(documents.check_documents(self.root, ["README.md"])["passed"])
        self.write("README.md", "[外部](../outside.md)")
        self.assertFalse(documents.check_documents(self.root, ["README.md"])["passed"])

    def fixture(self, extra=None):
        self.write("program/caishui-ui-shell.exe", "synthetic-executable")
        self.write("program/runtime/cache.pyc", "cache-a")
        entries = []
        for name in ["program/caishui-ui-shell.exe", "program/runtime/cache.pyc"]:
            p = self.root / name
            entries.append({"path": name, "bytes": p.stat().st_size, "sha256": packages.sha(p)})
        entries.extend(extra or [])
        manifest = {"sourceCommit": "1" * 40, "files": entries}
        self.write("manifest.json", json.dumps(manifest))
        return ("1" * 40, packages.sha(self.root / "manifest.json"), packages.sha(self.root / "program/caishui-ui-shell.exe"))

    def test_complete_package_and_same_size_cache_drift(self):
        expected = self.fixture()
        self.assertTrue(packages.verify_package(self.root, *expected)["passed"])
        self.write("program/runtime/cache.pyc", "cache-b")
        result = packages.verify_package(self.root, *expected)
        self.assertFalse(result["passed"])
        self.assertIn("hash-mismatch", {e["error"] for e in result["errors"]})

    def test_missing_file_fails(self):
        expected = self.fixture()
        (self.root / "program/runtime/cache.pyc").unlink()
        result = packages.verify_package(self.root, *expected)
        self.assertFalse(result["passed"])
        self.assertIn("missing-file", {e["error"] for e in result["errors"]})

    def test_all_three_pinned_identities_are_checked(self):
        expected = self.fixture()
        for index, length in [(0, 40), (1, 64), (2, 64)]:
            with self.subTest(identity=index):
                wrong = list(expected)
                wrong[index] = "0" * length
                self.assertFalse(packages.verify_package(self.root, *wrong)["passed"])

    def test_unsafe_or_duplicate_manifest_entry_fails(self):
        for name in ["../outside", "/absolute", "C:/drive", "program/file:stream", "program\\file", "program/../file", "PROGRAM/CAISHUI-UI-SHELL.EXE"]:
            with self.subTest(path=name):
                expected = self.fixture([{"path": name, "bytes": 0, "sha256": "0" * 64}])
                result = packages.verify_package(self.root, *expected)
                self.assertFalse(result["passed"])
                self.assertIn("invalid-or-duplicate-file-entry", {e["error"] for e in result["errors"]})

    def test_malformed_manifest_fails_without_traceback(self):
        self.write("manifest.json", "[]")
        result = packages.verify_package(self.root, "1" * 40, packages.sha(self.root / "manifest.json"), "0" * 64)
        self.assertFalse(result["passed"])

    def test_cli_exit_and_receipt_preservation(self):
        expected = self.fixture()
        command = [sys.executable, str(ROOT / "scripts/verify-runtime-package.py"), "--package", str(self.root),
                   "--expected-source", expected[0], "--expected-manifest", expected[1], "--expected-exe", expected[2]]
        first = subprocess.run(command, capture_output=True, timeout=15)
        self.assertEqual(0, first.returncode, first.stderr)
        self.assertTrue(json.loads(first.stdout)["passed"])
        self.write("program/runtime/cache.pyc", "cache-b")
        failed = subprocess.run(command, capture_output=True, timeout=15)
        self.assertEqual(1, failed.returncode)
        for output in [self.root / "manifest.json", self.root / "receipt.json"]:
            before = (self.root / "manifest.json").read_bytes()
            rejected = subprocess.run(command + ["--output", str(output)], capture_output=True, timeout=15)
            self.assertEqual(2, rejected.returncode)
            self.assertEqual(before, (self.root / "manifest.json").read_bytes())
        with tempfile.TemporaryDirectory() as evidence:
            receipt = Path(evidence) / "result.json"
            receipt.write_text("keep", encoding="utf-8")
            rejected = subprocess.run(command + ["--output", str(receipt)], capture_output=True, timeout=15)
            self.assertEqual(2, rejected.returncode)
            self.assertEqual("keep", receipt.read_text(encoding="utf-8"))


if __name__ == "__main__":
    unittest.main()
