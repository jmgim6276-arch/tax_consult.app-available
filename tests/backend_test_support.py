"""Protect new, ignored verification directories before writing test secrets."""
import csv
import os
import re
import subprocess


def protect_directory(path):
    if os.name == "nt":
        result = subprocess.run(["whoami", "/user", "/fo", "csv", "/nh"], capture_output=True, text=True, check=True)
        sid = next(value for row in csv.reader(result.stdout.splitlines()) for value in row
                   if re.fullmatch(r"S-1-[0-9-]+", value))
        subprocess.run(["icacls", str(path), "/inheritance:r", "/grant:r", f"*{sid}:(OI)(CI)F"],
                       capture_output=True, check=True)
    else:
        path.chmod(0o700)
