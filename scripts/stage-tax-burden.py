"""Issue79: stage an isolated complete candidate, preserving both original packages."""
import argparse
import hashlib
import json
import re
import shutil
from pathlib import Path

BASE_MANIFEST = "c5ed92849db9e32d554f69345d4d152de554a7cdde1dbab530af7b58563de0c5"
KNOWN_DRIFT = {
    "program/library/templates/费用报销明细单（横版，3行）.xls": "48ed66c92f716dc2a00bc37f49583793f407e715e373a6264384083f8be90736",
    "program/library/templates/费用报销明细单（竖版，6行）.xls": "dbfe5e4be106223c2a42c4b1d55c3b6b31d1692c118c7a6ea961f646a5729b73",
}


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def stage(args):
    base, rollback, output = args.base.resolve(), args.rollback.resolve(), args.output.resolve()
    if output.exists():
        raise ValueError("Candidate output must not exist")
    if not re.fullmatch(r"[0-9a-f]{40}", args.source_commit):
        raise ValueError("A frozen source commit is required")
    if digest(base / "manifest.json") != BASE_MANIFEST:
        raise ValueError("Unexpected base manifest")
    manifest = json.loads((base / "manifest.json").read_text(encoding="utf-8-sig"))
    sources, recovered = {}, []
    for entry in manifest["files"]:
        name = entry["path"]
        relative = Path(name)
        if relative.is_absolute() or ".." in relative.parts or ":" in name or "\\" in name:
            raise ValueError("Unsafe manifest path: " + name)
        path = base / relative
        if path.is_symlink() or not path.resolve().is_relative_to(base):
            raise ValueError("Unexpected external resource: " + name)
        actual = digest(path)
        if actual != entry["sha256"]:
            if KNOWN_DRIFT.get(name) != actual:
                raise ValueError("Unrecorded base drift: " + name)
            replacement = rollback / relative
            if digest(replacement) != entry["sha256"]:
                raise ValueError("Rollback does not restore original declared resource: " + name)
            recovered.append({"path": name, "baseActualSha256": actual,
                              "originalDeclaredSha256": entry["sha256"],
                              "candidateSource": "verified rollback package; original base left unchanged"})
            path = replacement
        if path.stat().st_size != entry["bytes"]:
            raise ValueError("Unexpected length: " + name)
        sources[name] = path
    sources["program/caishui-ui-shell.exe"] = args.application.resolve()
    for name in ("zzssfl.gif", "zzssflyc.gif", "provenance.json"):
        sources["program/tax-burden-help/" + name] = args.help_directory.resolve() / name
    # Build flags are evidence, not inherited from the old binary.
    makefile = args.makefile.read_text()
    flags = next(line.strip() for line in makefile.splitlines() if line.startswith("CXXFLAGS"))
    defines = next(line.strip() for line in makefile.splitlines() if line.startswith("DEFINES"))
    if "-O2" not in flags or "-ffloat-store" in flags or "CAISHUI_BUSINESS_ENGINE" not in defines:
        raise ValueError("Wrong full business-engine build profile")
    output.mkdir(parents=True)
    marker = output / "STAGING_INCOMPLETE.txt"
    marker.write_text("Candidate staging is incomplete.\n", encoding="utf-8")
    files = []
    for name, source in sources.items():
        target = output / name
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target)
        if digest(target) != digest(source):
            raise ValueError("Copy verification failed: " + name)
        files.append({"path": name, "bytes": target.stat().st_size, "sha256": digest(target)})
    candidate = {
        "schemaVersion": 1, "scope": "Issue79 internal candidate; industry values are historical references, not current official thresholds",
        "industryReference": {
            "sourceIssue": 84, "sourceImageSha256": "15dae44ba0a014371eadb37ac0fe92fcd50718d7aefae51e386a0be66d4f3263",
            "valuesCount": 20, "referenceType": "historical VAT burden reference; not current official threshold",
            "interactionReferenceCommit": "120e170d1b8c8e05eff2f534ad575f9e65a2f289",
            "interactionReferencePath": "app/invoiceupliftpanel.h",
            "interactionReferenceSha256": "bbfd9b9ac1d6c3d384d485a4a72267f56e1846d96b3822285eeaa939806c7033",
            "grossMarginDataReused": False,
        },
        "sourceCommit": args.source_commit, "sourceCheckpoint": args.checkpoint,
        "fixedModuleBase": "11d49319e2e39cd6be86ecff55def5d5366aa50e",
        "baseRuntimeSource": manifest["sourceCommit"], "baseManifestSha256": BASE_MANIFEST,
        "baseResourceManifestSha256": manifest["baseResourceManifestSha256"],
        "graphicsProfile": manifest["graphicsProfile"],
        "build": {"compiler": "Qt5.9 / MinGW5.3 i686", "configuration": "Release business_engine", "flags": flags, "defines": defines},
        "moduleUserAccepted": False, "userIntegrationAccepted": False, "cleanWindowsTested": False,
        "runtimeVerification": "pending; test executable checks do not establish package runtime",
        "baseTemplateDrift": recovered, "files": files, "auxiliaryFiles": [],
    }
    (output / "manifest.json").write_text(json.dumps(candidate, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    marker.unlink()


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    for option in ("base", "rollback", "output", "application", "help-directory", "makefile"):
        parser.add_argument("--" + option, required=True, type=Path)
    parser.add_argument("--source-commit", required=True)
    parser.add_argument("--checkpoint", required=True)
    stage(parser.parse_args())
