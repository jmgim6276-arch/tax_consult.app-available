"""Read-only comparison of supplied report sources and a manifest-bound package.

No report contents, company names, account identifiers, or local paths are emitted.
Source differences are evidence to review, not an assertion of semantic parity.
Requires Python 3.8+ and Git; uses only the standard library.
"""

import argparse
import configparser
import difflib
import hashlib
import io
import json
import re
import subprocess
import zipfile
import xml.etree.ElementTree as ET
from pathlib import Path


REPOSITORY = Path(__file__).resolve().parents[1]
RUNTIME = "33b6de3b8532541433c8d59cef46ad1b3ce77f72"
BASE = "ba1eb06f586c8e43546ca87f3655d2017514dc4c"
MANIFEST_SHA256 = "bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03"
EXE_SHA256 = "d27197de1ac9ebdb7aa6e9ef4cbbb11dabfbd95cf9b65f3a8a4901014e142d7a"
PAIRS = {
    "cwtjdccw": "app/historicalfinancialsource",
    "cwtjdcsw": "app/historicaltaxsource",
    "cwtjdccwppt": "app/legacy-ppt/cwtjdccwppt",
    "cwtjdcswppt": "app/legacy-ppt/cwtjdcswppt",
    "cwtjbaseppt": "app/legacy-ppt/cwtjbaseppt",
    "cwtjbase": "cwtjbase",
    "cwtjms": "cwtjms",
    "cwtjzb": "cwtjzb",
}


def digest(data):
    return hashlib.sha256(data).hexdigest()


def git(*args):
    return subprocess.check_output(["git", "-C", str(REPOSITORY), *args])


def compare_sources(archive):
    rows = []
    for stem, target in PAIRS.items():
        for extension in (".cpp", ".h"):
            name = stem + extension
            original = archive.read(name)
            current = git("show", RUNTIME + ":" + target + extension)
            original_text = original.decode("utf-8-sig")
            current_text = current.decode("utf-8-sig")
            # Record class renaming separately from actual source changes.
            if stem == "cwtjdccw":
                original_text = original_text.replace("CWTJ_DC_CW", "HistoricalFinancialSource")
            elif stem == "cwtjdcsw":
                original_text = original_text.replace("CWTJ_DC_SW", "HistoricalTaxSource")
            old_lines = original_text.splitlines()
            new_lines = current_text.splitlines()
            matcher = difflib.SequenceMatcher(None, old_lines, new_lines, autojunk=False)
            changes = []
            for tag, old_start, old_end, new_start, new_end in matcher.get_opcodes():
                if tag == "equal":
                    continue
                changes.append({
                    "operation": tag,
                    "original_start": old_start + 1,
                    "original_count": old_end - old_start,
                    "runtime_start": new_start + 1,
                    "runtime_count": new_end - new_start,
                })
            rows.append({
                "original": name,
                "runtime": target + extension,
                "original_sha256": digest(original),
                "runtime_sha256": digest(current),
                "byte_identical": original == current,
                "original_lines": len(old_lines),
                "runtime_lines": len(new_lines),
                "class_rename_and_newline_normalized_changes": changes,
            })
    return rows


def inspect_package(archive):
    manifests = [name for name in archive.namelist() if name.count("/") == 1 and name.endswith("/manifest.json")]
    if len(manifests) != 1:
        raise ValueError("Expected exactly one top-level package manifest")
    manifest_name = manifests[0]
    prefix = manifest_name[:-len("manifest.json")]
    manifest_bytes = archive.read(manifest_name)
    manifest = json.loads(manifest_bytes)
    identity = json.loads(archive.read(prefix + "CANDIDATE_IDENTITY.json"))
    failures = []
    if digest(manifest_bytes) != MANIFEST_SHA256:
        failures.append("Package manifest differs from the supplied 20261018 identity")
    if manifest["sourceCommit"] != RUNTIME or identity["sourceCommit"] != RUNTIME:
        failures.append("Runtime source identity differs")
    if identity["manifestSha256"] != digest(manifest_bytes):
        failures.append("Candidate identity does not bind the manifest")
    if identity["exeSha256"] != EXE_SHA256:
        failures.append("Candidate executable identity differs")
    if len(archive.namelist()) != len(set(archive.namelist())):
        failures.append("Duplicate ZIP entry names")
    declared = manifest["files"]
    if len({item["path"] for item in declared}) != len(declared):
        failures.append("Duplicate manifest paths")
    verified = 0
    for item in declared:
        try:
            data = archive.read(prefix + item["path"])
        except KeyError:
            failures.append("Missing declared file: " + item["path"])
            continue
        if len(data) != item["bytes"] or digest(data) != item["sha256"]:
            failures.append("Declared length/hash mismatch: " + item["path"])
        else:
            verified += 1
    executable_sha = digest(archive.read(prefix + "program/caishui-ui-shell.exe"))
    if executable_sha != EXE_SHA256:
        failures.append("Executable differs from the supplied 20261018 identity")
    templates = []
    for name in sorted(archive.namelist()):
        if name.startswith(prefix + "program/templates/ppt/") and name.endswith(".pptx"):
            data = archive.read(name)
            with zipfile.ZipFile(io.BytesIO(data)) as presentation:
                slides = [p for p in presentation.namelist() if re.fullmatch(r"ppt/slides/slide\d+\.xml", p)]
                labels = {"低风险": 0, "中风险": 0}
                ns = {"a": "http://schemas.openxmlformats.org/drawingml/2006/main"}
                for slide in slides:
                    text = "".join(node.text or "" for node in ET.fromstring(presentation.read(slide)).findall(".//a:t", ns))
                    for label in labels:
                        labels[label] += int(label in text)
                templates.append({"name": Path(name).name, "sha256": digest(data), "stored_slide_parts": len(slides),
                                  "slide_parts_containing_risk_labels": labels})
    expected = {kind + "_" + theme + ".pptx" for kind in ("cw", "sw")
                for theme in ("commercial", "dark", "red", "green", "white")}
    if {item["name"] for item in templates} != expected:
        failures.append("Expected the ten original fixed PPT templates")
    config = configparser.ConfigParser()
    config.read_string(archive.read(prefix + "program/legacy-ppt.ini").decode("utf-8-sig"))
    ppt_config = {section: dict(config[section]) for section in config.sections()}
    for key in ("pythonpath", "templatedirectory"):
        path = config["runtime"][key].replace("\\", "/").strip("/")
        resolved = prefix + "program/" + path
        present = resolved in archive.namelist() if key == "pythonpath" else any(
            name.startswith(resolved + "/") for name in archive.namelist())
        if not present:
            failures.append("Configured PPT dependency missing: " + key)
    return {
        "source_commit": manifest["sourceCommit"],
        "checkpoint": manifest["sourceCheckpoint"],
        "manifest_sha256": digest(manifest_bytes),
        "exe_sha256": executable_sha,
        "declared_files": len(declared),
        "verified_files": verified,
        "build": manifest["build"],
        "user_integration_accepted": manifest["userIntegrationAccepted"],
        "clean_windows_tested": manifest["cleanWindowsTested"],
        "legacy_ppt_config": ppt_config,
        "templates": templates,
        "failures": failures,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--original", required=True, type=Path, help="Supplied original report source ZIP")
    parser.add_argument("--release", required=True, type=Path, help="Supplied 20261018 release ZIP")
    parser.add_argument("--output", required=True, type=Path)
    args = parser.parse_args()
    with zipfile.ZipFile(args.original) as original, zipfile.ZipFile(args.release) as package:
        report = {
            "scope": "Static source differences and package identity; not report content/visual equivalence",
            "source_base": BASE,
            "runtime_source": RUNTIME,
            "base_runtime_app_tree_equal": git("rev-parse", BASE + ":app").strip()
                == git("rev-parse", RUNTIME + ":app").strip(),
            "original_zip_sha256": digest(args.original.read_bytes()),
            "release_zip_sha256": digest(args.release.read_bytes()),
            "sources": compare_sources(original),
            "package": inspect_package(package),
        }
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    changes = sum(len(row["class_rename_and_newline_normalized_changes"]) for row in report["sources"])
    print("Compared %d source files; %d changed ranges (not a parity verdict)" % (len(report["sources"]), changes))
    info = report["package"]
    print("Package declared files verified: %d/%d; fixed PPT templates: %d" % (
        info["verified_files"], info["declared_files"], len(info["templates"])))
    for failure in info["failures"]:
        print("FAIL: " + failure)
    return 1 if info["failures"] or not report["base_runtime_app_tree_equal"] else 0


if __name__ == "__main__":
    raise SystemExit(main())
