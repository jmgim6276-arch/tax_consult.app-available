"""Attest a local release and exercise frozen readers; optionally drive an isolated installed upgrade matrix."""
import base64
import hashlib
import json
import re
import shutil
import sys
import uuid
from pathlib import Path


def sha(path):
    with path.open("rb") as stream:return hashlib.file_digest(stream,"sha256").hexdigest()


def save(path,value):
    path.write_text(json.dumps(value,ensure_ascii=False,indent=2),encoding="utf8")


def read_signed(path):
    from cryptography.hazmat.primitives.asymmetric.ed25519 import Ed25519PublicKey
    # Public release trust anchor, identical to packaging/managed_release.py; never access a private key.
    key=Ed25519PublicKey.from_public_bytes(base64.b64decode("bpTOLl1QnvluGg/7HmRx5CpSCkrdaxDPyriDrpvXtME=",validate=True))
    envelope=json.loads(path.read_bytes());assert envelope["key_id"]=="scm-prod-stable-20261130-01"
    body=base64.b64decode(envelope["payload"],validate=True)
    key.verify(base64.b64decode(envelope["signature"],validate=True),body)
    return json.loads(body)


def release_files(config):
    installer,manifest,receipt=(Path(config[k]).resolve() for k in ("installer","manifest","receipt"))
    r=read_signed(receipt);m=read_signed(manifest)
    assert sha(manifest)==r["manifest_sha256"] and sha(installer)==r["installer_sha256"]==config["installer_sha256"]
    assert installer.stat().st_size==r["installer_bytes"]
    assert r["bootstrap_sha256"]==config["bootstrap_sha256"]
    for k in ("version","release_id","source_commit"):
        assert m[k]==r[k]==config["source" if k=="source_commit" else k],k
    assert r["channel"]==m["channel"]=="stable" and r["product"]==m["product"]=="caishui-expert"
    return installer,manifest,receipt,m,r


def stable_history():
    """Offline pins refreshed from the stable release audit after publication."""
    rows = json.loads(Path(__file__).with_name("stable_history.json").read_bytes())
    if not {"1208", "1209", "1216", "1217", "1218"} <= rows.keys():
        raise ValueError("A supported published version is missing")
    for n, pins in rows.items():
        if not re.fullmatch(r"[1-9][0-9]+", n) or int(n) < 1208 or 1210 <= int(n) <= 1215:
            raise ValueError("Unsupported release in the stable history")
        if not re.fullmatch(r"[0-9a-f]{40}", pins["source"]):
            raise ValueError("Invalid release source")
        for k in ("entry_sha256", "installer_sha256", "manifest_sha256"):
            if not re.fullmatch(r"[0-9a-f]{64}", pins[k]):
                raise ValueError("Invalid published hash")
    return rows


def supported_baselines(sequence, baselines):
    history = stable_history()
    if sequence <= max(map(int, history)):
        raise ValueError("Candidate must be newer than every published baseline")
    if set(history) != set(baselines):
        raise ValueError("Upgrade inputs must exactly match published stable versions from 1208")
    for n, pins in history.items():
        for k in ("entry_sha256", "installer_sha256", "manifest_sha256"):
            if baselines[n][k] != pins[k]:
                raise ValueError(f"{n} does not match the published {k}")
    return sorted(history, key=int)


def readers(field, key, cfg, label):
    # 1208 clients are routed through the signed 1209 bridge.
    installer, manifest, receipt, m, r = release_files(cfg)
    history = stable_history()
    if label == "control":
        current = max(history, key=int)
        if (m["sequence"] != int(current) or r["installer_sha256"] != history[current]["installer_sha256"]
                or sha(manifest) != history[current]["manifest_sha256"]):
            raise ValueError("Use the latest published stable release as the control")
    work = field.work / ("read-" + label)
    work.mkdir()
    root = Path(field.config["historic_roots"]["1209"])
    reader = field.config["legacy_readers"]["1209"]
    exe = Path(reader["path"])
    assert sha(exe) == reader["sha256"] and reader["source"] == history["1209"]["source"]
    assert sha(root / "update-config.json") == "0914a52a7c7a22aa85b15141a9bc87c71fc56f01af0bc6325ff7da59f22345b1"
    shutil.copyfile(manifest, work / "manifest.json")
    shutil.copyfile(receipt, work / "receipt.json")
    save(work / "offer.json", dict(schemaVersion=3, product=m["product"], channel="stable",
         version=m["version"], releaseId=m["release_id"], manifestUrl="https://scm.uf-tree.com/qa/manifest.json",
         receiptUrl="https://scm.uf-tree.com/qa/receipt.json",
         fullInstallerUrl="https://scm.uf-tree.com/api/v2/updates/releases/00000000-0000-4000-8000-000000001209/setup.exe"))
    bad = work / "invalid-fixture.exe"
    bad.write_bytes(b"invalid QA installer")
    args = [exe, root, work]
    output = field.command(key, label+"-reader-1209", [*args, installer], cwd=work).read_text("utf8",errors="replace").strip()
    field.command(key, label+"-corrupt-1209", [*args, bad], cwd=work, expected=20)
    result = dict(readerSource=reader["source"], readerSha256=sha(exe), accepted=output, corruptRejected=True)
    rec = dict(label=label, target=m["version"], source=m["source_commit"], installerSha256=sha(installer),
               manifestSha256=sha(manifest), readers={"1209":result},
               boundary="Signed bridge reader with offline feed. Installed tests run separately.")
    save(field.log / f"{key}-{label}-readers.json", rec)
    return rec


def materialized(root,manifest):
    """Hash every signed pathname in the selected installed tree, without trusting adapter output."""
    release=manifest["release_id"]
    tree=(root/"versions"/release).resolve()
    assert tree.is_relative_to(root),root
    for row in manifest["files"]:
        p=(tree/row["path"]).resolve()
        assert p.is_relative_to(tree) and p.stat().st_size==row["size"] and sha(p)==row["sha256"],row["path"]
    return len(manifest["files"])


def matrix(field,key,release,adapter):
    """The driver provisions a disposable profile/hive or VM. A fresh root and process nonce are passed to each phase.
    Never read a driver-supplied pass result. Independently interrogate the active launcher and signed installed files.
    Driver contract: executable seed|upgrade|rollback --baseline N --root DIR --release FILE --nonce UUID.
    Receipts, manifests and launchers may be transferred by the isolated host only into DIR.
    """
    path=Path(adapter["path"]).resolve()
    assert path.drive.upper()=="D:" and sha(path)==adapter["sha256"]
    if not adapter.get("isolated_profile") or not adapter.get("production_network_disabled"):
        raise ValueError("Matrix transport requires an explicitly approved isolated Windows profile and production networking disabled")
    setup,manifest,receipt,m,r=release_files(release)
    cfg=field.work/"candidate-local.json"
    save(cfg,dict(release,installer=str(setup),manifest=str(manifest),receipt=str(receipt)))
    outcomes={}
    baseline_rules=adapter["baselines"]
    versions = supported_baselines(m["sequence"], baseline_rules)
    for n in versions:
        source = Path(baseline_rules[n]["installer"]).resolve(strict=True)
        assert source.drive.upper() == "D:" and sha(source) == baseline_rules[n]["installer_sha256"], n
    for n in versions:
        root=(field.work/"matrix"/n).resolve();root.mkdir(parents=True)
        spec=baseline_rules[n];nonce=uuid.uuid4().hex
        flags=["--baseline",n,"--root",root,"--release",cfg,"--nonce",nonce]
        def drive(step):
            command=[sys.executable,"-B",path] if path.suffix.lower()==".py" else [path]
            field.command(key,n+"-"+step,[*command,step,*flags],private=True,timeout=1100)
        def verify_old():
            entry=(root/spec["entry"]).resolve()
            assert entry.is_relative_to(root) and sha(entry)==spec["entry_sha256"]
            old_manifest=(root/"manifests"/(spec["release_id"]+".json")).resolve()
            assert old_manifest.is_relative_to(root) and sha(old_manifest)==spec["manifest_sha256"]
            old=read_signed(old_manifest)
            assert old["version"] == "2.0.0."+n and old["channel"] == "stable"
            assert old["source_commit"] == stable_history()[n]["source"]
            identifier=field.command(key,n+"-old-id-"+uuid.uuid4().hex[:8],[entry,"installed-identity"],cwd=root,private=True).read_text("utf8").strip()
            assert identifier==old["version"]+"|"+old["release_id"],identifier
            materialized(root,old)
            return old["version"]
        drive("seed");original=verify_old()
        drive("upgrade")
        # Side-by-side NSIS may register a new managed root. The configured relative destination is explicitly bounded.
        new_root=(root/spec.get("upgraded_root",".")).resolve();assert new_root.is_relative_to(root)
        launcher=new_root/"税参谋2.0.exe";assert sha(launcher)==r["bootstrap_sha256"]
        identifier=field.command(key,n+"-target-id",[launcher,"installed-identity"],cwd=new_root,private=True).read_text("utf8").strip()
        assert identifier==m["version"]+"|"+m["release_id"]
        active=json.loads((new_root/"state/current.json").read_bytes())["active"];assert active["id"]==m["release_id"] and active["version"]==m["version"]
        assert sha(new_root/"manifests"/(active["id"]+".json"))==sha(manifest)
        count=materialized(new_root,m)
        drive("rollback")
        if new_root != root:
            assert not (new_root/"state/current.json").exists(), "sidecar candidate remains selected"
        restored=verify_old();assert restored==original
        outcomes[n]=dict(source=original,activated=identifier,verifiedFiles=count,rolledBack=restored)
        save(field.log/f"{key}-matrix.json",outcomes)
    return outcomes
