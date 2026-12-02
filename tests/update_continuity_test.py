"""Guard the public 1201 update contract without loading a signing secret."""
import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "packaging"))
from managed_release import check_stable_1201

SIGNER = "scm-prod-stable-20261130-01"
BOOT = "ec881d158034d5d20b59aee6af10334d8fae9d7407bd2512685bebe05037ec76"
FEED = "https://scm.uf-tree.com/api/v3/updates/stable/latest.json"
PUBLIC = "bpTOLl1QnvluGg/7HmRx5CpSCkrdaxDPyriDrpvXtME="


class ContinuityTests(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.config = Path(folder.name) / "update-config.json"
        self.write_config(FEED, SIGNER)
        self.manifest = dict(schema=2, min_updater=2, channel="stable", version="2.0.0.1203", sequence=1203)

    def write_config(self, feed, signer):
        settings = dict(channel="stable", feed=feed, product="caishui-expert", public_keys={signer: PUBLIC})
        self.config.write_bytes(json.dumps(settings, separators=(",", ":")).encode() + b"\n")

    def check(self, signer=SIGNER, boot=BOOT, **fields):
        check_stable_1201(self.config, signer, {**self.manifest, **fields}, boot)

    def test_later_release_can_skip_versions(self):
        self.check()

    def test_installer_rejects_changed_launcher_and_unsupported_metadata(self):
        for change in [dict(boot="a" * 64), dict(schema=3), dict(min_updater=3), dict(sequence=1201)]:
            with self.subTest(change=change), self.assertRaises(ValueError):
                self.check(**change)

    def test_existing_clients_must_trust_the_signer_and_exact_config(self):
        with self.assertRaises(ValueError):
            self.check(signer="new-signer")
        self.config.write_bytes(self.config.read_bytes() + b"\n")
        with self.assertRaises(ValueError):
            self.check()
        self.write_config(FEED.replace("scm.", "other."), SIGNER)
        with self.assertRaises(ValueError):
            self.check()
        self.write_config(FEED, "new-signer")
        with self.assertRaises(ValueError):
            self.check(signer="new-signer")

    def test_archive_and_isolated_stable_builds_keep_their_own_launcher(self):
        self.check(boot="a" * 64, version="2.0.0.1134", sequence=1134)
        self.write_config("https://localhost/api/v3/updates/stable/latest.json", "qa-stable")
        self.check(boot="b" * 64, signer="qa-stable")
