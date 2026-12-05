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


class WindowsActionGate(unittest.TestCase):
    def setUp(self):
        from managed_release import ACTION_GATE_CASES, ACTION_GATE_BUTTONS
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.path = Path(folder.name) / "gate.json"
        self.manifest = {"sequence":1207,"source_commit": "a"*40, "files": [{"path":"program/caishui-ui-shell.exe","sha256":"b"*64}]}
        self.record = {"source":"a"*40,"programSha256":"b"*64,"cases":{}}
        for case in ACTION_GATE_CASES:
            rows = []
            for page, actions in ACTION_GATE_BUTTONS.items():
                for action in actions:
                    for state in ("initial","maximized","restored","narrow","short"):
                        rows.append(dict(action=action,scenario=page,state=state,passed=True,enabled=True,
                                         effect=True,mousePressed=True,glyphPixels=10,referenceGlyphPixels=10,
                                         desktopWindowHit=True,visible=True,physicalX=80,physicalY=30,
                                         clickCount=1,releaseX=80,releaseY=30))
            self.record["cases"][case] = dict(dpi=int(case.split("-")[0]), controlled4KWorkArea=case.endswith("-4k"),
                                              passed=True, observations=rows)
            frame = {"viewportWidth":282,"buttonWidths":[278,100,278,100]}
            self.record["cases"][case]["vatResize"] = [
                dict(scenario=page,state=state,first=dict(frame),next=dict(frame),settled=dict(frame),fullRectAndGlyph=True)
                for page in ("vat-sales","vat-credit") for state in ("wide","small","back")
            ]

    def test_earlier_release_dpi_receipts_remain_valid(self):
        self.manifest["sequence"] = 1206
        for case in self.record["cases"].values():
            del case["vatResize"]
        self.check()

    def test_vat_first_frame_or_outer_edge_clipping_is_rejected(self):
        transition = self.record["cases"]["288-host"]["vatResize"][1]
        for which in ("first", "next", "settled"):
            transition[which]["buttonWidths"] = [284, 100, 284, 100]
            with self.assertRaisesRegex(ValueError, "exceeded"):
                self.check()
            transition[which]["buttonWidths"] = [278, 100, 278, 100]
        transition["fullRectAndGlyph"] = False
        with self.assertRaisesRegex(ValueError, "clipped"):
            self.check()

    def check(self):
        from managed_release import check_action_visibility
        self.path.write_text(json.dumps(self.record), encoding="utf-8")
        check_action_visibility(self.path,self.manifest)
    def test_bound_matrix_passes(self):
        self.check()
    def test_previous_binary_is_rejected(self):
        self.record["programSha256"]="c"*64
        with self.assertRaises(ValueError):self.check()
    def test_missing_window_state_is_rejected(self):
        rows=self.record["cases"]["288-4k"]["observations"]
        rows[:]=[r for r in rows if not (r["scenario"]=="allocation" and r["state"]=="restored")]
        with self.assertRaises(ValueError):self.check()
    def test_glyph_and_capital_click_are_required(self):
        rows=self.record["cases"]["144-host"]["observations"]
        button=next(r for r in rows if r["action"]=="capitalAssessmentClear")
        button["glyphPixels"]=0
        with self.assertRaises(ValueError):self.check()
        button.update(glyphPixels=10,effect=False)
        with self.assertRaises(ValueError):self.check()

    def test_non_capital_press_alone_is_rejected(self):
        button = next(r for r in self.record["cases"]["288-host"]["observations"] if r["scenario"] == "internet-labor")
        for count in (0, 2, None):
            with self.subTest(clickCount=count):
                button["clickCount"] = count
                with self.assertRaises(ValueError):
                    self.check()
        del button["clickCount"]
        with self.assertRaises(ValueError):
            self.check()
        button.update(clickCount=1, releaseX=81)
        with self.assertRaises(ValueError):
            self.check()

    def test_disabled_action_must_receive_zero_clicks(self):
        button = next(r for r in self.record["cases"]["144-host"]["observations"] if r["scenario"] == "bonus")
        button.update(enabled=False, mousePressed=False, releaseX=None, releaseY=None)
        with self.assertRaises(ValueError):
            self.check()
        button["clickCount"] = 0
        self.check()

    def test_single_missing_or_duplicate_button_is_rejected(self):
        rows = self.record["cases"]["288-4k"]["observations"]
        index = next(i for i, row in enumerate(rows) if row["action"] == "internetLaborExport")
        original = rows.pop(index)
        with self.assertRaises(ValueError):
            self.check()
        rows.extend((original, original))
        with self.assertRaises(ValueError):
            self.check()
