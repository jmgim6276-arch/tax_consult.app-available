"""Export only the fixed baseline workspace for the Issue79 differential test."""
from pathlib import Path
import hashlib
import subprocess

root = Path(__file__).resolve().parents[1]
base = "11d49319e2e39cd6be86ecff55def5d5366aa50e"
data = subprocess.check_output(["git", "show", base + ":app/smarttaxworkspace.cpp"], cwd=root)
expected = "b394574fb1f0b5494b6f7c7a7b4ee448a91fe92f911a7de232f03e9ab3ebbe30"
if hashlib.sha256(data).hexdigest() != expected:
    raise ValueError("Unexpected baseline workspace blob")
target = root / "build/tax-burden-baseline/baseline-smarttaxworkspace.cpp"
if target.exists() and target.read_bytes() != data:
    raise ValueError("Existing diagnostic source differs; preserve and inspect it")
target.parent.mkdir(parents=True, exist_ok=True)
target.write_bytes(data)
print("Prepared fixed baseline workspace: " + expected)
