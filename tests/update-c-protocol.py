"""Cross-check P0.1 vectors and exercise the real two-phase offline publisher."""
import argparse
import base64
import copy
import hashlib
import json
import subprocess
import tempfile
from pathlib import Path
from cryptography.hazmat.primitives.asymmetric.ed25519 import Ed25519PrivateKey


def enc(b):
    return base64.b64encode(b).decode()


def raw(obj):
    return json.dumps(obj, ensure_ascii=False, separators=(",", ":")).encode()


def sha(data):
    return hashlib.sha256(data).hexdigest()


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("publisher", type=Path)
    p.add_argument("vectors", type=Path)
    p.add_argument("pe", type=Path)
    a = p.parse_args()
    results = []
    def run(case, ok, *args):
        result = subprocess.run([a.publisher, *args], capture_output=True)
        assert (result.returncode == 0) == ok, (case, result.stderr)
        results.append(case)
    with tempfile.TemporaryDirectory() as td:
        lab = Path(td)
        vector = json.loads((a.vectors/"inputs.json").read_bytes())
        original = (a.vectors/"manifest.json").read_bytes()
        m = json.loads(base64.b64decode(json.loads(original)["payload"]))
        cfg = dict(product=m["product"],channel=m["channel"],feed="https://example.invalid/api/v3/updates/test/latest.json",
                   public_keys={json.loads(original)["key_id"]:vector["public_key"]})
        config = lab/"config.json"
        config.write_bytes(raw(cfg))
        for kind in ("manifest","receipt"):
            run("vector-"+kind, True,"verify",kind,a.vectors/(kind+".json"),config)
        private = Ed25519PrivateKey.generate()
        seed = lab/"test.seed"
        seed.write_text(enc(private.private_bytes_raw()))
        cfg["public_keys"] = {"test":enc(private.public_key().public_bytes_raw())}
        config.write_bytes(raw(cfg))
        def signed_bytes(payload):
            return raw(dict(key_id="test",payload=enc(payload),signature=enc(private.sign(payload))))
        def rejection(case, payload=None, envelope=None):
            path = lab/"bad.json"
            path.write_bytes(envelope if envelope is not None else signed_bytes(raw(payload)))
            run(case,False,"verify","manifest",path,config)
        for case,path in (("traversal","../a"),("reserved","program/con.txt"),("ads","program/x:y"),
                          ("backslash","program\\test"),("trailing-space","program/f ")):
            bad=copy.deepcopy(m); bad["files"][0]["path"]=path; rejection(case,bad)
        for case,k,v in (("version","version","2.0.0.65536"),("source","source_commit","g"*40),("channel","channel","stable"),
                         ("expiry","expires_at",1),("schema","schema",4),("sequence","sequence",0),("release","release_id","bad/id")):
            bad=dict(m);bad[k]=v;rejection(case,bad)
        for case,path in (("case-collision","program/CAISHUI-UI-SHELL.exe"),
                          ("ancestor-collision","program/caishui-ui-shell.exe/x")):
            bad=copy.deepcopy(m);bad["files"].append(dict(bad["files"][-1],path=path));bad["files"].sort(key=lambda f:f["path"]);rejection(case,bad)
        bad=copy.deepcopy(m);bad["files"].reverse();rejection("unsorted",bad)
        rejection("duplicate-payload-key",envelope=signed_bytes(b'{"schema":2,'+raw(m)[1:]))
        good=signed_bytes(raw(m))
        rejection("duplicate-envelope-key",envelope=b'{"key_id":"test",'+good[1:])
        bad=json.loads(good);bad["payload"]=enc(raw(dict(m,sequence=999)));rejection("wrong-signature",envelope=raw(bad))
        root=lab/"发行 负载";root.mkdir()
        for name,data in vector["files"].items():
            f=root/name;f.parent.mkdir(parents=True,exist_ok=True);f.write_bytes(base64.b64decode(data))
        candidate=lab/"candidate.json";candidate.write_bytes(raw(m))
        def publish(case, ok, name):
            run(case,ok,"manifest",root,candidate,lab/name,config,"test","--test-seed",seed)
        publish("publish",True,"pool")
        publish("reproduce",True,"pool2")
        feed=lab/"pool/manifest.json"
        assert feed.read_bytes()==(lab/"pool2/manifest.json").read_bytes()
        assert len(list((lab/"pool/blobs").iterdir()))==3
        extra=root/"extra";extra.touch();publish("extra-file",False,"bad-pool");extra.unlink()
        (root/m["files"][-1]["path"]).write_bytes(b"tamper")
        publish("hash-mismatch",False,"bad-pool")
        assert not (lab/"bad-pool").exists()
        receipt=lab/"receipt.json"
        run("real-pe-receipt",True,"receipt",feed,a.pe,a.pe,receipt,config,"test","--test-seed",seed)
        run("verify-real-receipt",True,"verify","receipt",receipt,config)
        r=json.loads(base64.b64decode(json.loads(receipt.read_bytes())["payload"]))
        assert r["manifest_sha256"]==sha(feed.read_bytes()) and r["installer_sha256"]==sha(a.pe.read_bytes()) and r["installer_bytes"]==a.pe.stat().st_size
        run("reject-fake-pe",False,"receipt",feed,candidate,a.pe,lab/"fake",config,"test","--test-seed",seed)
        cfg["channel"]="stable";config.write_bytes(raw(cfg));m["channel"]="stable";candidate.write_bytes(raw(m))
        publish("deny-file-seed-for-stable",False,"bad-stable")
    print(json.dumps(dict(passed=len(results),cases=results),ensure_ascii=False))


if __name__ == "__main__":
    main()
