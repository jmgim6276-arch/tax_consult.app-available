"""Control the four base-class wording choices as well as SWTJ_ZB's RNG.

Only the generated test copy changes; production rules and random behavior stay intact.
"""
from pathlib import Path
import subprocess
import sys

root = Path(__file__).resolve().parents[1]
out = Path(sys.argv[1])
subprocess.run([sys.executable, str(root / 'tests/prepare-tax-rate-oracle.py'), str(out)], check=True)
path = out / 'oracle-swtjzb.cpp'
text = path.read_text(encoding='utf8')
assert text.count('CWTJ_Base::GetRandomInt(') == 4
text = text.replace('CWTJ_Base::GetRandomInt(', 'GetRandomInt(')
path.write_text(text, encoding='utf8')
print('Controlled four additional wording branches in the test copy')
