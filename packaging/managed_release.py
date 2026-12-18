"""Assemble P0.1 from a pinned clean runtime and explicitly identified Qt build outputs."""
import argparse
import base64
import hashlib
import json
import re
import shutil
import stat
import subprocess
import sys
import tempfile
from pathlib import Path
from urllib.parse import urlsplit
from contextlib import contextmanager

BASE_SHA = "f6f3b725f482b17313d224feaa1b7779ef702d84dd964a6c13e1fb4f457106c5"
# Installed 1201 launchers pin the configuration bytes and require their own
# binary hash in each delta receipt. Preserve these two shipped byte streams.
STABLE_1201_CONFIG_SHA = "0914a52a7c7a22aa85b15141a9bc87c71fc56f01af0bc6325ff7da59f22345b1"
STABLE_1201_BOOT_SHA = "ec881d158034d5d20b59aee6af10334d8fae9d7407bd2512685bebe05037ec76"
STABLE_1210_PIN = Path(__file__).with_name("stable-1210-bootstrap.sha256")
STABLE_1201_KEY_ID = "scm-prod-stable-20261130-01"
BOOT = "税参谋2.0.exe"
APP = "program/caishui-ui-shell.exe"
GUIDE = "使用说明.txt"
LEGACY_GUIDE = "测试说明.txt"
# The stable bootstrap owns managed updates. These files implement the old
# whole-installer exit workflow if the program is launched outside that layout.
LEGACY_INSTALLER_FILES = {BOOT, "program/desktop-update.json", "program/automatic-update.exe"}
MANAGED_GUIDE = """税参谋2.0 使用说明

双击安装目录中的“税参谋2.0.exe”启动。软件包含报告、客户管理、工资条、发票/OFD 及离线运行组件。
在智能算税业务页可直接填写合同和收据，并选择 Word 文档的保存位置。同一客户的单位、个人资料确认保存后，可在其他合同和收据中复用，退出后仍可使用。租车、房屋出租和开票加点等依赖测算结果的入口，请先完成本次测算。修改相关参数后请重新测算。
年薪规划和个税测算的收入组成问号可以播放动图。社保、公积金等纸笔图标用于编辑。采购方选项及借款页的备注紧邻对应文字。
同一台电脑可以打开多个工作窗口，同一账号分别登录后共用一个设备名额。首次登录或重新登录需要联网。

新版下载并通过校验后，可点击“检查更新”查看选项。选择“立即重启”时，请按各个工作窗口的提示保存工作。选择“稍后”可继续使用当前版本，下次从安装入口打开软件时处理更新。
要核实当前运行的构建号，请点击状态栏的“复制版本信息”。
""".replace("\n", "\r\n").encode("utf-8-sig")


def digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def member(root, name):
    parts = name.split("/")
    if "\\" in name or any(part in ("", ".", "..") or part.endswith((".", " ")) or
           re.search(r'[\\:<>"|?*\x00-\x1f]', part) for part in parts):
        raise ValueError(f"Invalid relative path: {name}")
    path = root.absolute().joinpath(*parts)
    for item in (*reversed(path.parents), path):
        if item.exists() or item.is_symlink():
            meta = item.lstat()
            if item.is_symlink() or getattr(meta, "st_file_attributes", 0) & stat.FILE_ATTRIBUTE_REPARSE_POINT:
                raise ValueError(f"Reparse point: {item}")
    return path


def copy_verified(src, dst, size, sha):
    dst.parent.mkdir(parents=True, exist_ok=True)
    if dst.exists():
        raise ValueError(f"Duplicate member: {dst}")
    shutil.copyfile(src, dst)
    if dst.stat().st_size != size or digest(dst) != sha:
        raise ValueError(f"Payload identity changed: {src}")


def dump(path, obj):
    path.write_bytes(json.dumps(obj, ensure_ascii=False, separators=(",", ":")).encode())


@contextmanager
def new_tree(out):
    if out.exists():
        raise FileExistsError(out)
    with tempfile.TemporaryDirectory(dir=out.parent) as tmp:
        work = Path(tmp) / "new"
        work.mkdir()
        yield work
        work.rename(out)


def stage(args):
    if not re.fullmatch(r"[0-9a-f]{40}", args.source) or not re.fullmatch(r"[A-Za-z0-9_-]{1,48}", args.release_id):
        raise ValueError("Invalid release identity")
    base_manifest = member(args.base, "manifest.json")
    if digest(base_manifest) != BASE_SHA or digest(args.inventory) != args.inventory_sha:
        raise ValueError("Unpinned runtime or media inventory")
    base = json.loads(base_manifest.read_bytes())
    media = json.loads(args.inventory.read_bytes())
    from customer_payload import customer_build, require_clean_manifest, reviewed_exclusion
    from library_template import DOCUMENT, ORIGINAL, repair_document
    from stage_help_assets import mappings

    app = Path(__file__).resolve().parents[1] / "app"
    subprocess.run([sys.executable, "-B", str(app.parent / "scripts/sign_pe.py"), "--verify-only",
                    "business", str(member(args.program, "caishui-ui-shell.exe"))], check=True)
    expected = {"program/" + alias.as_posix(): digest(src) for alias, src in mappings(app)}
    if len(media) != len(expected) or {row["path"]: row["sha256"] for row in media} != expected:
        raise ValueError("Qt resource inventory differs from the source QRC collections")

    doc_name = "program/library/" + DOCUMENT
    updated_doc = repair_document(member(args.base, doc_name).read_bytes())
    index_name = "program/library/index.json"
    index_data = member(args.base, index_name).read_bytes()
    expected_hash = ORIGINAL.encode("ascii")
    if (json.loads(index_data)["files"][DOCUMENT] != ORIGINAL or index_data.count(expected_hash) != 1):
        raise ValueError("Unexpected salary template index")
    overrides = {
        doc_name: updated_doc,
        index_name: index_data.replace(expected_hash, hashlib.sha256(updated_doc).hexdigest().encode("ascii")),
        "program/deduction-items/rules.json": (app / "deduction-items/rules.json").read_bytes(),
    }
    rows = []
    customer = customer_build(args.channel, args.version)
    with new_tree(args.output) as out:
        (out / "payload").mkdir()
        for old in base["files"]:
            name = old["path"]
            if name in LEGACY_INSTALLER_FILES or (customer and reviewed_exclusion(name)):
                continue
            source = member(args.base, name)
            size, sha = old["bytes"], old["sha256"]
            if name == LEGACY_GUIDE or name in overrides:
                if source.stat().st_size != size or digest(source) != sha:
                    raise ValueError(f"Original input changed: {name}")
                if name == LEGACY_GUIDE:
                    name, data = GUIDE, MANAGED_GUIDE
                else:
                    data = overrides.pop(name)
                target = member(out / "payload", name)
                target.parent.mkdir(parents=True, exist_ok=True)
                with target.open("xb") as dest:
                    dest.write(data)
                rows.append(dict(path=name, size=len(data), sha256=hashlib.sha256(data).hexdigest()))
                continue
            if name == APP:
                source = member(args.program, "caishui-ui-shell.exe")
                size, sha = source.stat().st_size, args.exe_sha
            copy_verified(source, member(out / "payload", name), size, sha)
            rows.append(dict(path=name, size=size, sha256=sha))
        if overrides:
            raise ValueError(f"Overrides absent from original inventory: {sorted(overrides)}")
        for item in media:
            name = item["path"]
            copy_verified(member(args.program, name.removeprefix("program/")),
                          member(out / "payload", name), item["size"], item["sha256"])
            rows.append(item)
        rows.sort(key=lambda r: r["path"].encode())
        manifest = dict(schema=2, product="caishui-expert", channel=args.channel, platform="windows-x64",
                        sequence=args.sequence, release_id=args.release_id, version=args.version, min_updater=2,
                        source_commit=args.source, expires_at=args.expires_at, files=rows)
        require_clean_manifest(manifest)
        dump(out / "candidate.json", manifest)


def check_stable_1201(config, signer, manifest, bootstrap_sha):
    # Both seal-managed and release-check validate externally staged signed
    # manifests here. Never silently remove a row after the manifest is signed.
    from customer_payload import require_clean_manifest
    require_clean_manifest(manifest)
    settings = json.loads(config.read_bytes())
    host = urlsplit(settings["feed"]).hostname
    production_key = signer == STABLE_1201_KEY_ID or STABLE_1201_KEY_ID in settings["public_keys"]
    production_stable = manifest["channel"] == "stable" and host == "scm.uf-tree.com"
    if not (production_key or production_stable):
        return
    version = tuple(int(part) for part in manifest["version"].split("."))
    if version < (2, 0, 0, 1201):
        return  # Retain the original packaging path for archived releases.
    if signer != STABLE_1201_KEY_ID or digest(config) != STABLE_1201_CONFIG_SHA:
        raise ValueError("Production updates must retain the signing key and configuration trusted by 1201")
    if version < (2, 0, 0, 1210):
        if bootstrap_sha != STABLE_1201_BOOT_SHA:
            raise ValueError("Reuse the released 1201 launcher through the 1209 bridge")
    else:
        if not STABLE_1210_PIN.is_file():
            raise ValueError("Record the independently verified 1210 bootstrap before sealing")
        expected = STABLE_1210_PIN.read_text(encoding="ascii").strip()
        if not re.fullmatch("[0-9a-f]{64}", expected) or expected == STABLE_1201_BOOT_SHA or bootstrap_sha != expected:
            raise ValueError("Reuse the exact frozen 1210 launcher after the B1 transition")
        if manifest["sequence"] < 1210:
            raise ValueError("The release sequence predates the 1210 bridge transition")
    if manifest["schema"] != 2 or not 1 <= manifest["min_updater"] <= 2:
        raise ValueError("Update format exceeds the capabilities of the 1201 launcher")
    if version > (2, 0, 0, 1201) and manifest["sequence"] <= 1201:
        raise ValueError("The release sequence must advance beyond the 1201 baseline")


ACTION_GATE_CASES = ("144-host", "288-host", "144-4k", "288-4k")
ACTION_GATE_BUTTONS = dict.fromkeys(
    ("allocation", "bonus", "business-income", "company-closure", "corporate-income", "equity-structure", "salary-bonus"),
    ("primaryButton", "smartTaxClearResult"),
)
for vat_page in ("vat-credit", "vat-sales"):
    ACTION_GATE_BUTTONS[vat_page] = ("primaryButton", "smartTaxClearResult", "smartTaxDualCalculate", "smartTaxDualClear")
ACTION_GATE_BUTTONS["capital-assessment"] = ("capitalAssessmentCalculate", "capitalAssessmentClear")
ACTION_GATE_BUTTONS["internet-labor"] = (
    "internetLaborClearIncome", "internetLaborCalculateMonthly", "internetLaborClearMonthly",
    "internetLaborExport", "internetLaborCalculateAnnual", "internetLaborClearAnnual",
)


VAT_THRESHOLDS = (260, 282, 302, 320, 360)
VAT_CONTROLS = {"primaryButton", "smartTaxClearResult", "smartTaxDualCalculate", "smartTaxDualClear"}


def check_vat_resize(case, name):
    items = case.get("vatResize", [])
    required = set()
    for page in ("vat-sales", "vat-credit"):
        required.update((page, state) for state in ("open", "wide", "small", "back"))
        widest = next((item["settled"]["viewportWidth"] for item in items
                       if item["scenario"] == page and item["state"] == "back"), 0)
        for width in VAT_THRESHOLDS:
            if name != "288-host" or width <= widest:
                required.update((page, f"viewport-{width}-font-{font}") for font in (0, 26))
    if len(items) != len(required) or {(item["scenario"], item["state"]) for item in items} != required:
        raise ValueError("Missing VAT resize coverage: " + name)
    for item in items:
        if item.get("fullRectAndGlyph") is not True:
            raise ValueError("VAT button rectangle or text was clipped: " + name)
        for stage in ("first", "next", "settled"):
            frame = item[stage]
            widths, controls = frame["buttonWidths"], frame["controls"]
            if (len(widths) != 4 or len(controls) != 4 or {c["id"] for c in controls} != VAT_CONTROLS
                    or not all(0 < w <= frame["viewportWidth"] for w in widths)):
                raise ValueError("VAT button exceeded the painted viewport: " + name)
            for width, control in zip(widths, controls):
                left, right, origin = control["left"], control["right"], control["originX"]
                if (right-left+1 != width or left+origin < 0 or right+origin >= frame["viewportWidth"]
                        or control["visibleAreaHit"] is not True or control["glyphPixels"] <= 0
                        or control["glyphPixels"] != control["referenceGlyphPixels"]):
                    raise ValueError("VAT first-paint position, hit or glyph was clipped: " + name)
        if item["state"].startswith("viewport-"):
            target, font = map(int, item["state"].split("-")[1::2])
            last = item["settled"]
            if last["viewportWidth"] != target or any(c["fontHeight"] < font for c in last["controls"]):
                raise ValueError("VAT threshold or large font was not exercised: " + name)
    for page in ("vat-sales", "vat-credit"):
        actual = {v["state"]: v["width"] for v in items if v["scenario"] == page}
        if name != "288-host" and min(actual["wide"], actual["back"]) <= actual["small"]:
            raise ValueError("VAT window width transition was not exercised: " + name)


def check_vat_readability(cases):
    baseline = {}
    for name in ("96-host", *ACTION_GATE_CASES):
        if name not in cases:
            raise ValueError("Missing VAT font DPI baseline: " + name)
        for item in cases[name]["vatResize"]:
            for frame in (*item.get("paintFrames", ()), item["first"], item["next"], item["settled"]):
                for control in frame["controls"]:
                    if control.get("resolvedFontPixels", 0) < 13 or control["fontHeight"] < 13:
                        raise ValueError("VAT action text is too small: " + name + "/" + control["id"])
            # Compare the same labels, viewport and requested text size across
            # DPRs; settled text can resize legitimately in other window states.
            if item["state"] not in ("open", "viewport-260-font-26"):
                continue
            controls = {c["id"]: c for c in item["settled"]["controls"]}
            clear = controls["smartTaxClearResult"]
            other = controls["smartTaxDualClear"]
            if clear["resolvedFontPixels"] != other["resolvedFontPixels"]:
                raise ValueError("VAT clear labels use different sizes: " + name)
            for action, control in controls.items():
                key = item["scenario"], item["state"], action
                metrics = control["fontHeight"], control["glyphPixels"]
                if name == "96-host":
                    baseline[key] = metrics
                elif key not in baseline or not all(0.75*a <= b <= 1.25*a for a, b in zip(baseline[key], metrics)):
                    raise ValueError("VAT action text changed across DPI: " + name + "/" + action)


# Number of visible, text-bearing buttons at each supported layout in the
# audited scenarios. New roles are allowed and compared once discovered.
ACTION_LABEL_MINIMUMS = {
    "capital-assessment": 2, "allocation": 5, "bonus": 5, "salary-bonus": 5,
    "business-income": 8, "company-closure": 7, "corporate-income": 8,
    "equity-structure": 16, "internet-labor": 7, "vat-credit": 6, "vat-sales": 6,
}


def check_action_readability(cases):
    """Compare role-specific ink across DPI while allowing responsive font sizes."""
    scales = ("96-host", *ACTION_GATE_CASES)
    windows = {"initial", "maximized", "restored", "narrow", "short"}
    baseline = {}
    same_role_density = {}
    for name in scales:
        case = cases[name]
        quick = case["quickApply"]
        if ({row["state"] for row in quick} != windows or len(quick) != len(windows)
                or any(row["action"] != "internetLaborQuickApply" or not row["passed"]
                       or not row["desktopWindowHit"] or not row["visible"] or not row["mousePressed"]
                       or row["clickCount"] != 1 or row["glyphPixels"] <= 0
                       or row["glyphPixels"] != row["referenceGlyphPixels"]
                       or (row["releaseX"], row["releaseY"]) != (row["physicalX"], row["physicalY"]) for row in quick)):
            raise ValueError("Incomplete Internet Labor quick-apply click: " + name)
        seen = set()
        for row in case["actionFonts"]:
            # Buttons may introduce newlines on narrower layouts. Some object
            # names are shared by several labels (ten shareholder positions).
            key = row["scenario"], row["state"], row["action"], "".join(row["text"].split())
            if key in seen:
                raise ValueError("Duplicate action label: " + str(key))
            seen.add(key)
            ink = row["glyphs"]
            if ink <= 0 or (row["custom"] and row["inkHeight"] <= 0):
                raise ValueError("Empty action label: " + str(key))
            if not row["custom"] and row["font"] != row["intended96"]:
                raise ValueError("Action font differs from 96-logical-DPI size: " + str(key))
            # Slot numbers inherit the responsive font; the custom target
            # paints its own fixed 18px title at every window density.
            density = 18 if row["action"] == "smartTaxEquityTargetChoice" else row["intended96"]
            role = key[0], key[2], key[3], density
            if name == "96-host":
                baseline[key] = row
                same_role_density[role] = row
                continue
            ref = same_role_density.get(role, baseline.get(key))
            if ref is None or ref["custom"] != row["custom"]:
                raise ValueError("Action label has no comparable normal-DPI reference: " + str(key))
            # A maximized 4K workspace may deliberately select a larger type
            # size. Compare ink adjusted for the actual declared size at each
            # density. Custom paint reports normalized, measured raster height.
            factor = 1 if row["action"] == "smartTaxEquityTargetChoice" else density / ref["intended96"]
            if row["custom"] and row["inkHeight"] < 0.75 * factor * ref["inkHeight"]:
                raise ValueError("Custom action title shrank across DPI: " + str(key))
            ratio = ink / (ref["glyphs"] * factor ** 2)
            if not 0.55 <= ratio <= 1.75:
                raise ValueError("Action label ink changed across DPI: " + str(key))
        if name == "96-host":
            required = {(page, state, action) for page, actions in ACTION_GATE_BUTTONS.items()
                        for state in windows for action in actions}
            required.update(("internet-labor", state, "internetLaborQuickApply") for state in windows)
            for page, action in (("business-income","smartTaxParameters"),("corporate-income","smartTaxParameters"),
                                 ("company-closure","closureImportBalances"),("equity-structure","smartTaxEquityTargetChoice")):
                required.update((page, state, action) for state in windows)
            for page, minimum in ACTION_LABEL_MINIMUMS.items():
                for state in windows:
                    if sum(key[:2] == (page, state) for key in seen) < minimum:
                        raise ValueError("Missing normal-DPI action roles: " + page + "/" + state)
            if not required <= {key[:3] for key in seen}:
                raise ValueError("Missing normal-DPI action label")
        elif seen != baseline.keys():
            raise ValueError("Incomplete action label sweep: " + name)


def check_action_visibility(receipt, manifest):
    """Bind the desktop observations to the exact tested binary and source."""
    if receipt is None:
        raise ValueError("A stable desktop release requires its Windows action-visibility receipt")
    data = json.loads(receipt.read_bytes())
    shell = next(f for f in manifest["files"] if f["path"] == "program/caishui-ui-shell.exe")
    if data["source"] != manifest["source_commit"] or data["programSha256"] != shell["sha256"]:
        raise ValueError("DPI gate was run against a different desktop build")
    states = {"initial", "maximized", "restored", "narrow", "short"}
    required = {(page, state, button) for page, buttons in ACTION_GATE_BUTTONS.items() for state in states for button in buttons}
    cases = ACTION_GATE_CASES
    if manifest["sequence"] >= 1208:
        check_vat_readability(data["cases"])
        check_action_readability(data["cases"])
        cases = ("96-host", *cases)
    for name in cases:
        case = data["cases"][name]
        observations = case["observations"]
        if (case["passed"] is not True or case["controlled4KWorkArea"] != name.endswith("-4k")
                or case["dpi"] != int(name.split("-")[0])):
            raise ValueError("DPI gate failed: " + name)
        if manifest["sequence"] >= 1207:
            check_vat_resize(case, name)
        observed = {(x["scenario"], x["state"], x["action"]) for x in observations}
        if observed != required or len(observations) != len(required):
            raise ValueError("Incomplete or duplicate page/state/action matrix: " + name)
        capital = {(x["action"], x["state"]) for x in observations if x["scenario"] == "capital-assessment"
                   and x["enabled"] and x["effect"] and x["mousePressed"]}
        if not {(a, s) for a in ("capitalAssessmentCalculate", "capitalAssessmentClear") for s in states} <= capital:
            raise ValueError("Capital assessment did not complete a compute/clear cycle: " + name)
        for item in observations:
            if item["enabled"]:
                if (item.get("clickCount") != 1 or item.get("releaseX") is None or item.get("releaseY") is None
                        or (item["releaseX"], item["releaseY"]) != (item["physicalX"], item["physicalY"])):
                    raise ValueError("An enabled action did not receive exactly one in-place click: " + name)
            elif item.get("clickCount") != 0:
                raise ValueError("Unexpected activation for a disabled action: " + name)
            if (not item["passed"] or not item["visible"] or not item["desktopWindowHit"]
                    or item["glyphPixels"] <= 0 or item["glyphPixels"] != item["referenceGlyphPixels"]
                    or (item["enabled"] and not item["mousePressed"])):
                raise ValueError("A visible action failed hit or glyph testing: " + name)


def seal(args):
    # Verify the exact bytes we consume. No rediscovery of files from a checkout,
    # user profile, installation root or file pool is used to build the installer.
    with new_tree(args.output) as out:
        manifest_path = out / ".envelope"
        shutil.copyfile(args.envelope, manifest_path)
        config = out / "update-config.json"
        shutil.copyfile(args.config, config)
        subprocess.run([args.publisher, "verify", "manifest", manifest_path, config], check=True)
        env = json.loads(manifest_path.read_bytes())
        m = json.loads(base64.b64decode(env["payload"], validate=True))
        if m["schema"] != 2:
            raise ValueError("Expected managed manifest")
        check_stable_1201(config, env["key_id"], m, args.bootstrap_sha)
        if env["key_id"] == STABLE_1201_KEY_ID and tuple(map(int, m["version"].split("."))) >= (2, 0, 0, 1211):
            sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
            from shuicanmou_regression_gate import manifest_program_hash, verify
            shell = next(f for f in m["files"] if f["path"] == APP)
            verify(args.regression_receipt, m["source_commit"], shell["sha256"], manifest_program_hash(m["files"]), preseal=True)
        if env["key_id"] == STABLE_1201_KEY_ID and m["sequence"] == 1211:
            from frozen_launcher_compat import check_paths
            prior = getattr(args,"prior_envelope",None)
            if not prior or digest(prior) != "742086140e89fdc3a2e659be9240188982e6b236d15ef2a68254072ed6ea7ff7":
                raise ValueError("Require the original signed 1210 manifest for the 1211 upgrade layout")
            subprocess.run([args.publisher,"verify","manifest",prior,config],check=True)
            previous = json.loads(base64.b64decode(json.loads(prior.read_bytes())["payload"],validate=True))
            check_paths(previous["files"],m["files"])
        if env["key_id"] == STABLE_1201_KEY_ID and tuple(map(int, m["version"].split("."))) >= (2, 0, 0, 1205):
            check_action_visibility(args.dpi_receipt, m)
        rid = m["release_id"]
        entries = []
        for asset in m["files"]:
            name = asset["path"]
            full = f"versions/{rid}/{name}"
            copy_verified(member(args.payload, name), member(out, full), asset["size"], asset["sha256"])
            entries.append(dict(path=full, bytes=asset["size"], sha256=asset["sha256"]))
        signed = f"manifests/{rid}.json"
        (out / "manifests").mkdir()
        manifest_path.rename(out / signed)
        copy_verified(args.bootstrap, out / BOOT, args.bootstrap.stat().st_size, args.bootstrap_sha)
        for name in (signed, "update-config.json", BOOT):
            path = out / name
            entries.append(dict(path=name, bytes=path.stat().st_size, sha256=digest(path)))
        dump(out / "manifest.json", dict(version=m["version"], channel=m["channel"], sourceCommit=m["source_commit"],
             managedReleaseId=rid, launcherPath=BOOT, files=sorted(entries, key=lambda r:r["path"].encode())))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="cmd", required=True)
    a = commands.add_parser("stage-managed")
    for n in ("base", "program", "inventory", "output"):
        a.add_argument("--"+n, type=Path, required=True)
    for n in ("inventory-sha", "exe-sha", "source", "release-id", "version"):
        a.add_argument("--"+n, required=True)
    for n in ("sequence", "expires-at"):
        a.add_argument("--"+n, type=int, required=True)
    a.add_argument("--channel", choices=("test","stable"), required=True)
    b = commands.add_parser("seal-managed")
    for n in ("payload","envelope","config","bootstrap","publisher","output"):
        b.add_argument("--"+n, type=Path, required=True)
    b.add_argument("--dpi-receipt", type=Path, help="Windows action-visibility acceptance for this stable desktop")
    b.add_argument("--regression-receipt", type=Path, help="Historical regression suite receipt for this exact build")
    b.add_argument("--bootstrap-sha", required=True)
    b.add_argument("--prior-envelope", type=Path, help="Pinned source release for the 1210 to 1211 compatibility gate")
    args = parser.parse_args()
    (stage if args.cmd == "stage-managed" else seal)(args)
