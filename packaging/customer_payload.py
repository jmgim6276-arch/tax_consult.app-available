"""Filter reviewed QA material at staging time, never in a signed installation.

To start the post-1218 overlay from an immutable release:
    python -B packaging/customer_payload.py --base <1218-stage> --output <new-directory>
The output is unsigned input for a new build. Replace changed assets and regenerate
the candidate inventory before signing. Never reuse the previous envelope.
"""
import argparse
import base64
import hashlib
import json
from pathlib import Path


BASE_1218_SHA256 = "d5db3d45e725b32b8bc7c247b847a8713da0d379d4e09a9f910de5f4fa28074f"
SITE = "program/runtime/python/Lib/site-packages/"
GRAPHICS = "program/invoicebatch-deps/reportlab/graphics/"
# Exact trees and file types only. The contract library has real documents with
# “测试” and “示例” in their names. NumPy and pyparsing import testing modules at
# runtime. Do not glob for "test", "example", docs, PYDs or generic extensions.
_EXAMPLES = {
    GRAPHICS + "samples/": (".py",),
    SITE + "numpy/random/_examples/": (".py", ".pyx"),
    SITE + "matplotlib/testing/": (".py",),
    SITE + "matplotlib/mpl-data/sample_data/": (
        ".csv", ".dat", ".gz", ".jpg", ".npy", ".npz", ".png", ".xrc"),
}
_TEST_FILES = {
    GRAPHICS + "barcode/test.py", GRAPHICS + "testdrawings.py", GRAPHICS + "testshapes.py",
    "program/invoicebatch-deps/reportlab/lib/testutils.py",
    SITE + "numpy/conftest.py", SITE + "numpy/_pyinstaller/test_pyinstaller.py",
    SITE + "matplotlib/mpl-data/sample_data/README.txt",
}
_TEST_FILES = {name.casefold() for name in _TEST_FILES}


def reviewed_exclusion(name):
    path = name.casefold()
    if path.startswith(("匿名测试资料/", "program/匿名测试资料/")):
        return "qa"
    if path in _TEST_FILES:
        return "upstream-test"
    for root, suffixes in _EXAMPLES.items():
        if path.startswith(root.casefold()) and path.endswith(suffixes):
            return "upstream-example"
    return None


def require_customer_files(rows):
    for row in rows:
        name = row["path"]
        if reviewed_exclusion(name) or (name != "使用说明.txt" and not name.startswith("program/")):
            raise ValueError("Non-customer file in release inventory: " + name)


def customer_build(channel, version):
    return channel == "stable" and tuple(map(int, version.split("."))) > (2, 0, 0, 1218)


def require_clean_manifest(manifest):
    if customer_build(manifest["channel"], manifest["version"]):
        require_customer_files(manifest["files"])


def stage(base, output):
    from frozen_launcher_compat import check_paths
    from managed_release import copy_verified, digest, dump, member, new_tree

    base = base.resolve(strict=True)
    output = output.resolve()
    if output == base or output in base.parents or base in output.parents:
        raise ValueError("Use an output directory outside the release input")
    raw = member(base, "pool/manifest.json").read_bytes()
    if hashlib.sha256(raw).hexdigest() != BASE_1218_SHA256:
        raise ValueError("Expected the reviewed signed 1218 envelope")
    previous = json.loads(base64.b64decode(json.loads(raw)["payload"], validate=True))
    files = previous["files"]
    if (previous["channel"] != "stable" or previous["version"] != "2.0.0.1218"
            or len(files) != 5946 or len({row["path"].casefold() for row in files}) != len(files)):
        raise ValueError("Unexpected 1218 baseline")
    kept, excluded = [], []
    output.parent.mkdir(parents=True, exist_ok=True)
    with new_tree(output) as work:
        for row in files:
            name = row["path"]
            source = member(base / "payload", name)
            reason = reviewed_exclusion(name)
            if reason:
                if source.stat().st_size != row["size"] or digest(source) != row["sha256"]:
                    raise ValueError("Excluded input drift: " + name)
                excluded.append(dict(row, reason=reason))
                continue
            copy_verified(source, member(work / "payload", name), row["size"], row["sha256"])
            kept.append(row)
        require_customer_files(kept)
        check_paths(files, kept)
        report = dict(sourceManifestSha256=BASE_1218_SHA256, sourceMembers=len(files),
                      outputMembers=len(kept), excludedFiles=len(excluded),
                      excludedBytes=sum(row["size"] for row in excluded))
        dump(work / "files.json", kept)
        dump(work / "excluded.json", excluded)
        dump(work / "review.json", report)
    return report


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--base", type=Path, required=True)
    cli.add_argument("--output", type=Path, required=True)
    print(json.dumps(stage(**vars(cli.parse_args()))))
