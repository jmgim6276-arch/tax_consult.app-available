"""Stage an isolated, source-bound invoice candidate without modifying the base."""
import argparse
import copy
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
from concurrent.futures import ThreadPoolExecutor

def digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()

def inside(root, relative):
    path = (root / relative).resolve()
    if root not in path.parents:
        raise ValueError("Package path escapes root: %s -> %s (root %s)" % (relative, path, root))
    return path

parser = argparse.ArgumentParser()
parser.add_argument("--base", type=Path, required=True)
parser.add_argument("--destination", type=Path, required=True)
parser.add_argument("--checkpoint", required=True)
args = parser.parse_args()
source = Path(__file__).resolve().parents[1]
base, destination = args.base.resolve(), args.destination.resolve()
base_hash = digest(base / "manifest.json")
assert base_hash == "5801454aa3667a36549bbcc6e32027b78488c2d8968d09e0a712272c5594fcf3"
assert not destination.exists() and destination != base and base not in destination.parents
status = subprocess.check_output(["git", "status", "--porcelain", "--untracked-files=all"], cwd=source, text=True)
if status.strip():
    raise RuntimeError("Commit scoped sources before packaging: " + status)
commit = subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=source, text=True).strip()
exe = source / "build/business-engine/release/caishui-ui-shell.exe"
worker = source / "build/invoice-processing-pdf-worker/release/invoice-processing-pdf-worker.exe"
makefile = (source / "build/business-engine/Makefile.Release").read_text(encoding="utf-8")
flags = next(line for line in makefile.splitlines() if line.startswith("CXXFLAGS "))
assert "-O2" in flags and "-ffloat-store" not in flags and "CAISHUI_BUSINESS_ENGINE" in makefile
inherited = json.loads((base / "manifest.json").read_text(encoding="utf-8-sig"))
manifest = copy.deepcopy(inherited)
manifest.update(sourceCommit=commit, sourceCheckpoint=args.checkpoint,
                baseRuntimeSource=inherited["sourceCommit"], baseManifestSha256=base_hash,
                userIntegrationAccepted=False, cleanWindowsTested=False,
                runtimeVerification="Pending exact-package checks; see separate evidence",
                scope="Issue92 invoice stage1; missing original capabilities remain documented")
manifest["build"]["flags"] = flags
manifest["invoicePdfWorker"] = {"source": "app/invoiceprocessingpdfworker.cpp", "sourceCommit": commit,
    "project": "tests/invoice-processing-pdf-worker.pro", "sha256": digest(worker)}
destination.mkdir(parents=True)
destination = destination.resolve()
# Resolve paths and create directories serially; Windows path resolution can
# observe partially created parent directories during concurrent copies.
jobs = []
for entry in manifest["files"]:
    original = inside(base, entry["path"])
    target = inside(destination, entry["path"])
    target.parent.mkdir(parents=True, exist_ok=True)
    jobs.append((entry, original, target))

def transfer(job):
    entry, original, target = job
    if original.stat().st_size != entry["bytes"] or digest(original) != entry["sha256"]:
        raise RuntimeError("Base drift: " + entry["path"])
    current = exe if entry["path"] == "program/caishui-ui-shell.exe" else original
    shutil.copy2(current, target)
    entry["bytes"], entry["sha256"] = target.stat().st_size, digest(target)
    assert entry["sha256"] == digest(current)

with ThreadPoolExecutor(max_workers=8) as pool:
    list(pool.map(transfer, jobs))
worker_target = destination / "program/invoice-processing-pdf-worker.exe"
shutil.copy2(worker, worker_target)
manifest["files"].append({"path": "program/invoice-processing-pdf-worker.exe", "bytes": worker_target.stat().st_size, "sha256": digest(worker_target)})
manifest["invoiceTurnover"] = {"sourceCommit": commit, "files": []}
for relative, filename in [("app/invoice-turnover-worker.py", "invoice-turnover-worker.py"),
                           ("app/report-center-batch.py", "report-center-batch.py"),
                           ("app/assets/invoice/spzsbg.xlsx", "invoice-turnover-template.xlsx")]:
    original = source / relative
    target = destination / "program" / filename
    shutil.copy2(original, target)
    entry = {"path": "program/" + filename, "bytes": target.stat().st_size, "sha256": digest(target)}
    manifest["files"].append(entry)
    manifest["invoiceTurnover"]["files"].append(dict(entry, source=relative))
(destination / "manifest.json").write_text(json.dumps(manifest, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
manifest_hash = digest(destination / "manifest.json")
shutil.copy2(base / "START_ABSOLUTE.cmd", destination / "START_ABSOLUTE.cmd")
(destination / "CHECK_COPY.cmd").write_bytes((base / "CHECK_COPY.cmd").read_bytes().replace(base_hash.encode(), manifest_hash.encode()))
record = {"package": str(destination), "sourceCommit": commit, "checkpoint": args.checkpoint,
          "manifestSha256": manifest_hash, "exeSha256": digest(destination / "program/caishui-ui-shell.exe"),
          "workerSha256": digest(worker_target), "files": len(manifest["files"]), "baseManifestSha256": base_hash}
(destination / "CANDIDATE_IDENTITY.json").write_text(json.dumps(record, indent=2) + "\n", encoding="utf-8")
print(json.dumps(record))
