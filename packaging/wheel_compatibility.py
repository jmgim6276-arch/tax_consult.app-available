"""Keep wheel notices and namespace initialization compatible with frozen 1210 updates."""
import base64
import csv
import hashlib
import io

# Include the complete original text at the wheel's PEP 639 location. A package
# heading also distinguishes notices with equal content but different release paths.
HEADINGS = {
    "fonttools-4.57.0.dist-info/licenses/LICENSE": b"FontTools 4.57.0 - upstream license, reproduced below.\n\n",
    "lxml-6.0.1.dist-info/licenses/LICENSE.txt": b"lxml 6.0.1 - upstream license, reproduced below.\n\n",
    "lxml-6.0.1.dist-info/licenses/LICENSES.txt": b"lxml 6.0.1 - upstream third-party notices, reproduced below.\n\n",
    "matplotlib-3.7.5-py3.11-nspkg.pth": b"# Matplotlib 3.7.5 namespace initialization for embedded CPython 3.11.\n",
}


def member_overrides(wheel):
    updates = {name: prefix + wheel.read(name) for name, prefix in HEADINGS.items() if name in wheel.namelist()}
    if not updates:
        return {}
    record, = (name for name in wheel.namelist() if name.endswith(".dist-info/RECORD"))
    rows = list(csv.reader(io.StringIO(wheel.read(record).decode("utf-8"))))
    seen = set()
    for row in rows:
        if row[0] in updates:
            content = updates[row[0]]
            value = base64.urlsafe_b64encode(hashlib.sha256(content).digest()).rstrip(b"=").decode()
            row[1:] = ["sha256=" + value, str(len(content))]
            seen.add(row[0])
    if seen != set(updates):
        raise ValueError("Original wheel RECORD omits redistributed member")
    out = io.StringIO(newline="")
    csv.writer(out, lineterminator="\n").writerows(rows)
    updates[record] = out.getvalue().encode("utf-8")
    return updates
