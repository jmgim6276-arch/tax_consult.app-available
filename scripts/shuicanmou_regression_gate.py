"""Run desktop regression suites on Windows. A partial run never authorizes packaging."""
import argparse
import base64
from contextlib import contextmanager
from dataclasses import dataclass
from datetime import datetime, timezone
import hashlib
import importlib
import json
import os
from pathlib import Path, PurePosixPath
import re
import subprocess
import sys
import uuid

sys.dont_write_bytecode = True
REPO = Path(__file__).resolve().parents[1]
CATALOG = Path(__file__).with_name("regression_gate") / "catalog.json"
STATES = {"passed", "failed", "blocked"}


def load(path):
    return json.loads(Path(path).read_text(encoding="utf-8-sig"))


def save(path, value):
    with path.open("x", encoding="utf-8", newline="\n") as stream:
        json.dump(value, stream, ensure_ascii=False, indent=2)
        stream.write("\n")


def digest(path):
    with Path(path).open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def inventory_hash(entries):
    result = hashlib.sha256()
    for name, signature in sorted(entries):
        result.update(name.encode("utf-8") + b"\0" + signature.encode("ascii") + b"\n")
    return result.hexdigest()


def program_hash(program):
    return inventory_hash((f.relative_to(program).as_posix(), digest(f))
                          for f in program.rglob("*") if f.is_file())


def manifest_program_hash(files):
    return inventory_hash((f["path"][len("program/"):], f["sha256"])
                          for f in files if f["path"].startswith("program/"))


def git(*args):
    return subprocess.check_output(["git", "-C", str(REPO), *args])


def identity():
    head = git("rev-parse", "HEAD").decode().strip()
    status = git("status", "--porcelain=v1", "-z", "--untracked-files=all")
    return {"head": head, "clean": not status}


def on_d(path):
    path = Path(path).resolve()
    if path.drive.upper() != "D:":
        raise ValueError("Select a D-drive location")
    return path


def validate_config(config):
    writable_keys = {"work","build","cargo_home","target_dir","evidence_root"}
    for group in (config, *(v for v in config.values() if isinstance(v,dict))):
        for key in writable_keys.intersection(group):
            on_d(group[key])


@contextmanager
def profile_lock(config):
    # A second gate must not fight an active Word instance or re-link live Qt tests.
    import msvcrt
    root = on_d(config["evidence_root"])
    root.mkdir(parents=True,exist_ok=True)
    with (root / ".active-run").open("a+b") as guard:
        if not guard.tell():
            guard.write(b"0")
            guard.flush()
        guard.seek(0)
        try:
            msvcrt.locking(guard.fileno(),msvcrt.LK_NBLCK,1)
        except OSError as error:
            raise ValueError("A regression run already owns this Windows lab") from error
        try:
            yield
        finally:
            guard.seek(0)
            msvcrt.locking(guard.fileno(),msvcrt.LK_UNLCK,1)


def safe_member(root, name):
    if not isinstance(name, str) or not name or "\\" in name or ":" in name:
        raise ValueError("Invalid relative evidence or payload path")
    rel = PurePosixPath(name)
    if rel.is_absolute() or any(p in ("", ".", "..") for p in name.split("/")):
        raise ValueError("Unsafe relative path")
    target = (root / rel).resolve()
    if not target.is_relative_to(root.resolve()) or not target.is_file():
        raise ValueError("Evidence or payload file missing")
    return target


@dataclass(frozen=True)
class Context:
    repo: Path
    out: Path
    config: dict


def expected(catalog):
    keys = [k for suite in catalog.values() for k in suite]
    if len(keys) != len(set(keys)):
        raise ValueError("Duplicate check identifier")
    return set(keys)


def isolated_env(root):
    for var, rel in {"TEMP":"temp", "TMP":"temp", "TMPDIR":"temp",
                     "USERPROFILE":"user", "HOME":"user", "LOCALAPPDATA":"user/local",
                     "APPDATA":"user/roaming", "XDG_CACHE_HOME":"cache",
                     "MPLCONFIGDIR":"mpl", "CARGO_TARGET_DIR":"cargo-target"}.items():
        dest = root / rel
        dest.mkdir(parents=True, exist_ok=True)
        os.environ[var] = str(dest)
    os.environ["PYTHONDONTWRITEBYTECODE"] = "1"


def run_suite(ctx, group, cases):
    result = importlib.import_module("regression_gate." + group).run(ctx)
    if set(result) != set(cases):
        raise ValueError("Missing or unexpected test IDs")
    for name, row in result.items():
        if row["status"] not in STATES or not isinstance(row["detail"], str):
            raise ValueError("Invalid test outcome")
        files = {}
        for entry in row["evidence"]:
            key = Path(entry).as_posix()
            files[key] = digest(safe_member(ctx.out, key))
        if row["status"] == "passed" and not files:
            raise ValueError("Passing test without current evidence")
        row["evidence"] = files
    return result


def aggregate(outcomes, group):
    return {key:{"status":row["status"], "detail":row["detail"],
                 **({"reasonCode":row["reasonCode"]} if "reasonCode" in row else {}),
                 "evidence":{group + "/" + k:v for k,v in row["evidence"].items()}}
            for key,row in outcomes.items()}


def run(args):
    out = on_d(args.out)
    if out == REPO or out.is_relative_to(REPO):
        raise ValueError("Evidence must be outside the checkout")
    out.mkdir(parents=True, exist_ok=False)
    config = load(args.config)
    validate_config(config)
    program = on_d(args.program)
    # The visual suite inspects the same assembly used for the shell identity.
    if on_d(config["visual"]["program"]) != program:
        raise ValueError("Configuration and command select different program directories")
    shell = program / "caishui-ui-shell.exe"
    started = datetime.now(timezone.utc).isoformat()
    start = identity()
    shell_sha = digest(shell)
    tree = program_hash(program)
    catalog = load(CATALOG)
    checks = {}
    for group, cases in catalog.items():
        work = out / group
        work.mkdir()
        command = [sys.executable, "-B", __file__, "_suite", group, str(work), str(args.config.resolve())]
        print("Running " + group, flush=True)
        subprocess.run(command, cwd=REPO, check=False)
        summary = work / "outcomes.json"
        if summary.is_file():
            result = aggregate(load(summary), group)
        else:
            result = {key:{"status":"blocked","detail":"Suite produced no receipt","evidence":{}} for key in cases}
        checks.update(result)
    target = config["desktop"].get("candidate")
    candidate_sha = digest(Path(target["installer"])) if target else None
    receipt = {"schema":1, "run":uuid.uuid4().hex, "source":start, "startedUtc":started,
               "candidateInstallerSha256":candidate_sha,
               "finishedUtc":datetime.now(timezone.utc).isoformat(),
               "endSource":identity(), "programSha256":shell_sha, "endProgramSha256":digest(shell),
               "programTreeSha256":tree, "endProgramTreeSha256":program_hash(program),
               "catalogSha256":digest(CATALOG), "checks":checks}
    path = out / "regression.json"
    save(path, receipt)
    counts = {s:sum(r["status"] == s for r in checks.values()) for s in sorted(STATES)}
    print(json.dumps(counts), path)
    verify(path, start["head"], shell_sha, tree)
    return 0


def verify(path, source, shell_sha, tree, *, preseal=False):
    if not path:
        raise ValueError("Historical regression receipt required")
    path = on_d(path)
    data = load(path)
    if (not re.fullmatch("[0-9a-f]{40}", source) or not re.fullmatch("[0-9a-f]{64}", shell_sha)
            or not re.fullmatch("[0-9a-f]{64}", tree)):
        raise ValueError("Invalid source or shell identity")
    clean = {"head":source,"clean":True}
    if (data.get("schema") != 1 or data["source"] != clean or data["endSource"] != clean
            or identity() != clean or data["programSha256"] != shell_sha
            or data["endProgramSha256"] != shell_sha or data["catalogSha256"] != digest(CATALOG)
            or data["programTreeSha256"] != tree or data["endProgramTreeSha256"] != tree):
        raise ValueError("Checkout, runtime or catalogue does not match a clean gate run")
    checks = data["checks"]
    catalog = load(CATALOG)
    if set(checks) != expected(catalog):
        raise ValueError("Incomplete historical coverage")
    def awaiting_artifact(key, row):
        return (preseal and data.get("candidateInstallerSha256") is None
                and key in {"update-chain","antivirus-install"} and row["status"] == "blocked"
                and row.get("reasonCode") == "awaiting-candidate")
    missing = [k for k,r in checks.items() if not awaiting_artifact(k,r)
               and (r["status"] != "passed" or not r["evidence"])]
    if missing:
        raise ValueError("Not cleared: " + ", ".join(missing))
    for group, keys in catalog.items():
        observed = aggregate(load(safe_member(path.parent, group + "/outcomes.json")), group)
        if observed != {k:checks[k] for k in keys}:
            raise ValueError("Summary disagrees with the test runner: " + group)
    for row in checks.values():
        for name, sha in row["evidence"].items():
            if digest(safe_member(path.parent, name)) != sha:
                raise ValueError("Regression evidence changed")


def release(args):
    # Public key identity is pinned by managed_release as for the ordinary sealing path.
    sys.path.insert(0, str(REPO / "packaging"))
    from managed_release import APP, STABLE_1201_KEY_ID, check_stable_1201
    for kind, envelope in (("manifest",args.manifest),("receipt",args.signed_receipt)):
        subprocess.run([args.publisher,"verify",kind,envelope,args.update_config],check=True)
        if load(envelope)["key_id"] != STABLE_1201_KEY_ID:
            raise ValueError("Expected the production update signer")
    def payload(path):
        return json.loads(base64.b64decode(load(path)["payload"], validate=True))
    m, r = payload(args.manifest), payload(args.signed_receipt)
    boot = digest(args.bootstrap)
    check_stable_1201(args.update_config, STABLE_1201_KEY_ID, m, boot)
    if (m["channel"] != "stable" or any(r[k] != m[k] for k in
            ("source_commit","version","sequence","release_id","product","platform","channel"))
            or r["manifest_sha256"] != digest(args.manifest) or r["installer_sha256"] != digest(args.installer)
            or r["installer_bytes"] != args.installer.stat().st_size or r["bootstrap_sha256"] != boot):
        raise ValueError("Release artifacts are not the signed set")
    seen = set()
    shell_sha = None
    for entry in m["files"]:
        sha = entry["sha256"]
        if not re.fullmatch("[0-9a-f]{64}", sha) or entry["path"].casefold() in seen:
            raise ValueError("Invalid content inventory")
        seen.add(entry["path"].casefold())
        for file in (safe_member(args.installed_payload, entry["path"]),safe_member(args.blobs,sha)):
            if file.stat().st_size != entry["size"] or digest(file) != sha:
                raise ValueError("Installed payload or distribution blob differs")
        if entry["path"] == APP:
            shell_sha = sha
    tree = manifest_program_hash(m["files"])
    if program_hash(args.installed_payload / "program") != tree:
        raise ValueError("Installed program contains missing or unexpected files")
    if load(args.receipt).get("candidateInstallerSha256") != r["installer_sha256"]:
        raise ValueError("This exact installer has not completed the installed upgrade and antivirus matrix")
    verify(args.receipt, m["source_commit"], shell_sha or "", tree)
    print("PASS offline release check", m["version"], r["installer_sha256"])


def main():
    if not __debug__:
        raise ValueError("Run the regression suites with Python assertions enabled")
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="cmd", required=True)
    cmd = sub.add_parser("run")
    for k in ("config","out","program"):
        cmd.add_argument("--"+k, required=True, type=Path)
    cmd = sub.add_parser("verify")
    cmd.add_argument("--receipt",type=Path,required=True)
    cmd.add_argument("--source",required=True)
    cmd.add_argument("--program-sha",required=True)
    cmd.add_argument("--program-tree-sha",required=True)
    cmd = sub.add_parser("release-check")
    for k in ("receipt","manifest","signed-receipt","installer","update-config","bootstrap","blobs","publisher","installed-payload"):
        cmd.add_argument("--"+k,required=True,type=Path)
    cmd = sub.add_parser("_suite", help=argparse.SUPPRESS)
    cmd.add_argument("group",choices=load(CATALOG))
    cmd.add_argument("out",type=Path)
    cmd.add_argument("config",type=Path)
    args = parser.parse_args()
    if args.cmd == "_suite":
        out = on_d(args.out)
        isolated_env(out / "sandbox")
        try:
            config = load(args.config)
            validate_config(config)
            result = run_suite(Context(REPO,out,config), args.group,load(CATALOG)[args.group])
        except Exception as exc:
            # Do not forward raw child output, paths or financial input to the console.
            result = {k:{"status":"blocked","detail":"Suite setup/contract error (" + type(exc).__name__ + ")",
                         "evidence":{}} for k in load(CATALOG)[args.group]}
        save(out/"outcomes.json", result)
    elif args.cmd == "run":
        with profile_lock(load(args.config)):
            return run(args)
    elif args.cmd == "release-check":
        release(args)
    else:
        verify(args.receipt, args.source, args.program_sha, args.program_tree_sha)
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (ValueError, OSError, KeyError, subprocess.SubprocessError) as err:
        print(str(err), file=sys.stderr)
        sys.exit(1)
