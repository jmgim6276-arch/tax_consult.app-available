"""Regression cases for production baselines. No applications or network."""
import copy
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
from regression_gate import desktop_chain as gate


class PublishedBaselines(unittest.TestCase):
    def setUp(self):
        self.pins = gate.stable_history()
        self.sequence = max(map(int, self.pins)) + 1

    def test_supported_versions_are_exact(self):
        self.assertEqual(gate.supported_baselines(self.sequence, self.pins)[:5],
                         ["1208", "1209", "1216", "1217", "1218"])

    def test_unpublished_or_retired_inputs_are_not_accepted(self):
        for extra in ["1125", "1126", "1201", "1204", "1207", *map(str, range(1210, 1216))]:
            with self.subTest(extra=extra), self.assertRaises(ValueError):
                gate.supported_baselines(self.sequence, dict(self.pins, **{extra:self.pins["1216"]}))

    def test_no_missing_published_release_or_bridge(self):
        for missing in self.pins:
            rows = self.pins.copy()
            del rows[missing]
            with self.subTest(missing=missing), self.assertRaises(ValueError):
                gate.supported_baselines(self.sequence, rows)

    def test_current_build_cannot_be_its_own_upgrade_source(self):
        with self.assertRaises(ValueError):
            gate.supported_baselines(self.sequence - 1, self.pins)

    def test_wrong_archive_or_manifest_is_rejected(self):
        for k in ("entry_sha256", "manifest_sha256", "installer_sha256"):
            rows = copy.deepcopy(self.pins)
            rows["1208"][k] = "0" * 64
            with self.subTest(field=k), self.assertRaises(ValueError):
                gate.supported_baselines(self.sequence, rows)


if __name__ == "__main__":
    unittest.main()
