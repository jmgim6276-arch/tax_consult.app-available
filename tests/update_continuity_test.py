import copy
"""Guard the public 1201 update contract without loading a signing secret."""
import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "packaging"))
from managed_release import check_stable_1201
from frozen_launcher_compat import check_paths, collect_component_licenses
from zipfile import ZipFile


class CustomerPayloadTests(unittest.TestCase):
    """These tests run in the desktop update-protocol gate before every release."""

    def test_do_not_ship_qa_or_third_party_samples(self):
        from customer_payload import reviewed_exclusion, require_customer_files
        site = "program/runtime/python/Lib/site-packages/"
        for name in (
            "匿名测试资料/工资条.xlsx", "匿名测试资料/财报.xlsx", "匿名测试资料/财报.pdf",
            "匿名测试资料/进项.xlsx", "匿名测试资料/销项.xlsx",
            "program/invoicebatch-deps/reportlab/graphics/samples/runall.py",
            "program/invoicebatch-deps/reportlab/graphics/barcode/test.py",
            site + "matplotlib/mpl-data/sample_data/Stocks.csv",
            site + "matplotlib/testing/conftest.py", site + "numpy/conftest.py",
            site + "numpy/random/_examples/cython/setup.py",
        ):
            with self.subTest(name=name):
                self.assertTrue(reviewed_exclusion(name))
                with self.assertRaisesRegex(ValueError, "Non-customer"):
                    require_customer_files([{"path": name.upper()}])
        with self.assertRaisesRegex(ValueError, "Non-customer"):
            require_customer_files([{"path": "测试资料/新增样本.xlsx"}])

    def test_preserve_real_templates_notices_and_runtime_apis(self):
        from customer_payload import reviewed_exclusion, require_customer_files
        site = "program/runtime/python/Lib/site-packages/"
        files = [
            "使用说明.txt", "program/library/contracts/工作风格测试.docx",
            "program/library/contracts/培训检查表（示例）.docx",
            "program/invoice-turnover-template.xlsx", "program/third-party/demo/LICENSE.txt",
            "program/runtime/native64/word-export-worker.exe",
            site + "matplotlib/mpl-data/fonts/ttf/DejaVuSerif-Italic.ttf",
            site + "matplotlib/mpl-data/sample_data/LICENSE.txt",
            site + "numpy/testing/__init__.py", site + "numpy/_pytesttester.py",
            site + "numpy/core/_multiarray_tests.cp311-win_amd64.pyd",
            site + "pyparsing/testing.py",
        ]
        for name in files:
            self.assertFalse(reviewed_exclusion(name), name)
        require_customer_files([{"path": name} for name in files])

    def test_block_samples_before_sealing_new_stable_preserve_archive(self):
        from customer_payload import require_clean_manifest
        m = dict(version="2.0.0.1218", channel="stable", sequence=1218,
                 files=[{"path": "匿名测试资料/财报.xlsx"}])
        require_clean_manifest(m)
        with self.assertRaisesRegex(ValueError, "Non-customer"):
            require_clean_manifest(dict(m, version="2.0.0.1219", sequence=1219))
        require_clean_manifest(dict(m, version="2.0.0.1219", sequence=1219, channel="test"))

    def test_deleting_sample_path_preserves_real_asset_with_identical_hash(self):
        from customer_payload import reviewed_exclusion
        old = [{"path": name, "sha256": "a" * 64} for name in
               ("匿名测试资料/工资条.xlsx", "program/templates/工资条.xlsx")]
        kept = [row for row in old if not reviewed_exclusion(row["path"])]
        self.assertEqual(kept, old[1:])
        check_paths(old, kept)

    def test_wheel_collection_excludes_examples_before_writing(self):
        from prepare_native_runtime import dependency_wheel
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            with ZipFile(root / "components.whl", "w") as wheel:
                wheel.writestr("dist.data/purelib/numpy/random/_examples/cffi/extending.py", b"demo")
                wheel.writestr("matplotlib/mpl-data/sample_data/goog.npz", b"demo")
                wheel.writestr("numpy/conftest.py", b"test")
                wheel.writestr("numpy/testing/__init__.py", b"runtime")
                wheel.writestr("numpy.dist-info/LICENSE.txt", b"notice")
            site = root / "site"
            dependency_wheel(root / "components.whl", site)
            self.assertEqual({p.relative_to(site).as_posix(): p.read_bytes()
                              for p in site.rglob("*") if p.is_file()},
                             {"numpy/testing/__init__.py": b"runtime", "numpy.dist-info/LICENSE.txt": b"notice"})

    def test_seal_does_not_silently_rewrite_a_signed_inventory(self):
        import base64
        from types import SimpleNamespace
        from unittest.mock import patch
        from managed_release import seal
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            envelope, config = root / "envelope", root / "config"
            config.write_text(json.dumps(dict(feed="https://example.invalid", public_keys={})))
            manifest = dict(schema=2, version="2.0.0.1219", channel="stable", sequence=1219,
                            files=[{"path": "匿名测试资料/财报.pdf"}])
            raw = json.dumps(dict(key_id="fixture",
                                  payload=base64.b64encode(json.dumps(manifest).encode()).decode())).encode()
            envelope.write_bytes(raw)
            args = SimpleNamespace(envelope=envelope, output=root / "out", config=config,
                                   publisher="fixture-publisher", bootstrap_sha="a" * 64)
            with patch("managed_release.subprocess.run") as verify:
                with self.assertRaisesRegex(ValueError, "Non-customer"):
                    seal(args)
                verify.assert_called_once()
            self.assertEqual(envelope.read_bytes(), raw)
            self.assertFalse(args.output.exists())


SIGNER = "scm-prod-stable-20261130-01"
BOOT = "ec881d158034d5d20b59aee6af10334d8fae9d7407bd2512685bebe05037ec76"
FEED = "https://scm.uf-tree.com/api/v3/updates/stable/latest.json"
PUBLIC = "bpTOLl1QnvluGg/7HmRx5CpSCkrdaxDPyriDrpvXtME="


class ContinuityTests(unittest.TestCase):
    def test_frozen_1210_reads_existing_content_only_at_its_signed_path(self):
        previous = [{"path":"program/old","sha256":"a"},{"path":"program/keep","sha256":"b"}]
        check_paths(previous, [previous[1], {"path":"program/old","sha256":"c"}])
        for target in ([{"path":"program/new","sha256":"a"}],
                       [previous[1], {"path":"program/another","sha256":"b"}],
                       [{"path":"program/Old","sha256":"a"}]):
            with self.assertRaisesRegex(ValueError, "read-only"):
                check_paths(previous,target)

    def test_component_licenses_round_trip_including_crlf(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            source = root/"original"
            source.write_bytes(b"copyright\r\n")
            groups = ("qt","mingw","pdfium")
            rows = {"program/third-party/native64/"+group+"/LICENSE":source for group in groups}
            result = collect_component_licenses(rows,root)
            self.assertEqual(set(result),{"program/third-party/native64/component-licenses.zip"})
            with ZipFile(next(iter(result.values()))) as archive:
                self.assertEqual(set(archive.namelist()),{group+"/LICENSE" for group in groups})
                for name in archive.namelist():
                    self.assertEqual(archive.read(name),source.read_bytes())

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

    def test_change_bootstrap_only_at_full_1210_transition(self):
        from unittest.mock import patch
        approved = "a" * 64
        pin = self.config.with_name("bootstrap.sha256")
        with patch("managed_release.STABLE_1210_PIN", pin):
            future = dict(version="2.0.0.1210", sequence=1210)
            with self.assertRaises(ValueError):
                self.check(boot=approved, **future)
            pin.write_text(approved, encoding="ascii")
            self.check(boot=approved, **future)
            self.check(boot=approved, version="2.0.0.1211", sequence=1211)
            self.check(version="2.0.0.1209", sequence=1209)
            for unexpected in (BOOT, "0" * 64):
                with self.assertRaises(ValueError):
                    self.check(boot=unexpected, **future)
            with self.assertRaises(ValueError):
                self.check(boot=approved, version="2.0.0.1209", sequence=1209)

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
            states = ["open", "wide", "small", "back"] + [
                f"viewport-{w}-font-{f}" for w in (260,282,302,320,360) for f in (0,26)]
            self.record["cases"][case]["vatResize"] = items = []
            for page in ("vat-sales", "vat-credit"):
                for state in states:
                    target, font = map(int,state.split("-")[1::2]) if state.startswith("viewport-") else (360 if state=="back" else 282,0)
                    controls = [dict(id=action,left=0,right=w-1,originX=0,glyphPixels=30,referenceGlyphPixels=30,
                                     visibleAreaHit=True,fontHeight=max(16,font)) for w,action in
                                zip([target-4,100,target-4,100],ACTION_GATE_BUTTONS[page])]
                    frame = dict(viewportWidth=target,buttonWidths=[c["right"]+1 for c in controls],controls=controls)
                    items.append(dict(scenario=page,state=state,width=900 if state in ("wide","back") else 565,
                                      first=copy.deepcopy(frame),next=copy.deepcopy(frame),
                                      settled=copy.deepcopy(frame),fullRectAndGlyph=True))

    def configure_1208(self):
        self.manifest["sequence"] = 1208
        cases = self.record["cases"]
        cases["96-host"] = copy.deepcopy(cases["144-host"])
        cases["96-host"]["dpi"] = 96
        for case in cases.values():
            for item in case["vatResize"]:
                pixels = 26 if item["state"].endswith("font-26") else 13
                for stage in ("first", "next", "settled"):
                    for control in item[stage]["controls"]:
                        control["resolvedFontPixels"] = pixels
            case["quickApply"] = [dict(r, action="internetLaborQuickApply") for r in case["observations"]
                                  if r["action"] == "internetLaborClearIncome"]
            case["actionFonts"] = [dict(scenario=r["scenario"], state=r["state"], action=r["action"],
                                        text=r["action"], custom=False, inkHeight=0, font=13,
                                        intended96=13, glyphs=200)
                                   for r in case["observations"] + case["quickApply"]]
            from managed_release import ACTION_LABEL_MINIMUMS
            for page, minimum in ACTION_LABEL_MINIMUMS.items():
                for state in ("initial","maximized","restored","narrow","short"):
                    rows = [r for r in case["actionFonts"] if r["scenario"] == page and r["state"] == state]
                    extra = {"business-income":"smartTaxParameters","corporate-income":"smartTaxParameters",
                             "company-closure":"closureImportBalances","equity-structure":"smartTaxEquityTargetChoice"}.get(page)
                    for index in range(minimum-len(rows)):
                        name = extra if extra and index==0 else "aux-"+str(index)
                        case["actionFonts"].append(dict(rows[0],action=name,text=name))
        return cases

    def test_when_both_glyph_reference_and_text_shrink_gate_still_rejects(self):
        cases = self.configure_1208()
        self.check()
        rows = next(r for r in cases["288-host"]["vatResize"] if r["state"] == "open")
        clear = next(c for c in rows["settled"]["controls"] if c["id"]=="smartTaxDualClear")
        clear.update(resolvedFontPixels=4, fontHeight=5, glyphPixels=5, referenceGlyphPixels=5)
        with self.assertRaisesRegex(ValueError, "too small"):self.check()
        clear.update(resolvedFontPixels=13,fontHeight=16)
        with self.assertRaisesRegex(ValueError, "across DPI"):self.check()

    def test_auxiliary_font_shrink_and_missing_or_dead_quick_apply_are_rejected(self):
        case = self.configure_1208()["288-host"]
        action = next(r for r in case["actionFonts"] if r["action"] == "internetLaborClearIncome")
        action.update(font=4,glyphs=32)
        with self.assertRaisesRegex(ValueError,"font differs"): self.check()
        action.update(font=13)
        with self.assertRaisesRegex(ValueError,"ink changed"): self.check()
        action.update(glyphs=200)
        case["quickApply"][0]["clickCount"] = 0
        with self.assertRaisesRegex(ValueError,"quick-apply"): self.check()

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

    def test_navigating_before_layout_or_clipping_large_text_is_rejected(self):
        items = self.record["cases"]["288-host"]["vatResize"]
        first = next(i for i in items if i["state"] == "open")["first"]["controls"][0]
        first.update(left=8,right=285)
        with self.assertRaisesRegex(ValueError,"position"):
            self.check()
        first.update(left=0,right=277)
        large = next(i for i in items if i["state"] == "viewport-260-font-26")["next"]["controls"][-1]
        large["glyphPixels"] -= 1
        with self.assertRaisesRegex(ValueError,"glyph"):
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
