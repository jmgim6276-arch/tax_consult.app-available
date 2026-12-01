"""Compare staged aliases to their original Qt bytes and measure a one-GIF fixture delta."""
import argparse
import base64
import hashlib
import json
import sys
from pathlib import Path

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"packaging"))
from stage_help_assets import mappings
from managed_release import GUIDE, LEGACY_INSTALLER_FILES, MANAGED_GUIDE


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("app",type=Path)
    parser.add_argument("payload",type=Path)
    parser.add_argument("manifest",type=Path)
    args=parser.parse_args()
    envelope=json.loads(args.manifest.read_bytes())
    manifest=json.loads(base64.b64decode(envelope["payload"],validate=True))
    entries={f["path"]:f for f in manifest["files"]}
    assert not LEGACY_INSTALLER_FILES.intersection(entries)
    assert all(not (args.payload/path).exists() for path in LEGACY_INSTALLER_FILES)
    guide=(args.payload/GUIDE).read_bytes()
    assert guide == MANAGED_GUIDE and entries[GUIDE]["sha256"] == hashlib.sha256(guide).hexdigest()
    assert "稍后" in guide.decode("utf-8-sig") and b"2.0.0.1126" not in guide
    aliases=list(mappings(args.app))
    expected_aliases={"program/"+alias.as_posix() for alias,_ in aliases}
    actual_aliases={name for name in entries if name.startswith(("program/assets/smart-tax/", "program/assets/original-help/"))}
    assert expected_aliases==actual_aliases and "program/assets/original-help/company-car-notes.gif" in actual_aliases
    for alias,source in aliases:
        name="program/"+alias.as_posix()
        data=(args.payload/name).read_bytes()
        assert data==source.read_bytes()
        assert entries[name]["size"]==len(data) and entries[name]["sha256"]==hashlib.sha256(data).hexdigest()
    # A GIF comment extension changes the object identity while preserving its artwork and delays.
    path="program/assets/smart-tax/info/gzzc.gif"
    data=(args.payload/path).read_bytes()
    assert data[:3]==b"GIF" and data[-1:]==b";"
    comment=b"C isolated update measurement"
    changed=data[:-1]+b"!\xfe"+bytes([len(comment)])+comment+b"\x00;"
    before={r["path"]:r["sha256"] for r in entries.values()}
    after=dict(before)
    after[path]=hashlib.sha256(changed).hexdigest()
    assert [p for p in before if before[p]!=after[p]]==[path]
    assert set(after.values())-set(before.values())=={after[path]}
    print(json.dumps(dict(aliases=len(aliases),members=len(entries),fixturePath=path,
        oldBytes=len(data),newBlobBytes=len(changed),newSha256=after[path],changedFiles=1,
        applicationSha256=before["program/caishui-ui-shell.exe"]),ensure_ascii=False))


if __name__=="__main__":
    main()
