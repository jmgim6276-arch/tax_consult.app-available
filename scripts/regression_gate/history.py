"""Index reachable fixes and PRs offline, emitting only commit IDs, PR numbers and test groups."""
import argparse
import json
from pathlib import Path
import re
import subprocess

MATCH = {
    "pdf-layout|pdf-selection":r"pdf|financialworkbook|parsecwtj|workbookreader|reportcenterbatch",
    "word-process|word-paths|word-originals|word-errors|word-privacy|word-readback":r"word|docx|reportappendix",
    "report-motion|footer-type|social-dialog|dpi-actions":r"financialreview|social|footer|visibility|layout|smarttaxworkspace|analysisworkspace|styles.qss",
    "gif-playback|gif-hotspots|gif-originals":r"gif|originalhelp|original-help|contract",
    "brand-icons|desktop-ownership|startup-io|install-logging|pe-mitigations":r"installer|launcher|\.nsi|\.nsh|workers\.rs|bootstrap|\.rc$",
    "update-chain|update-focus|update-deferred":r"updater|continuity|release|progresswindow",
    "account-copy|account-retry":r"account|login|session|support",
    "tax-upper-bounds|tax-sentinels":r"taxcalculator|smarttax|taxsearchgrid",
    "report-period|input-pipeline":r"financial|invoice|period|excel|parser|report|payroll",
}


def review(repo, ref):
    header = subprocess.check_output(["git","rev-parse","--verify",ref+"^{commit}"], cwd=repo).decode().strip()
    raw = subprocess.check_output(["git","-c","core.quotepath=false","log","--format=%x1e%H%x00%s",
                                   "--name-only",header], cwd=repo).decode("utf-8",errors="replace")
    rows=[]
    for block in raw.split("\x1e"):
        if "\x00" not in block:
            continue
        head,*files=block.strip().splitlines()
        commit,subject=head.split("\x00",1)
        tags=sorted({k for k,p in MATCH.items() if any(re.search(p,f,re.I) for f in files)})
        rows.append(dict(commit=commit,pr=sorted(set(re.findall(r"#(\d+)",subject))),
                         fixLike=bool(re.search(r"\b(fix|fixes|repair|recover|correct|regression|preserve|guard|restore|avoid|prevent)\b|修[正复订]|恢复|防止|回归|保护|校正",subject,re.I)),
                         candidateGroups=tags))
    return dict(head=header,commits=len(rows),history=rows)


if __name__ == "__main__":
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--ref",default="HEAD")
    parser.add_argument("--out",required=True,type=Path)
    args=parser.parse_args()
    target=args.out.resolve()
    if target.drive.upper()!="D:":
        parser.error("Select a new D-drive evidence file")
    with target.open("x",encoding="utf-8") as f:
        json.dump(review(Path(__file__).resolve().parents[2],args.ref),f,indent=2)
