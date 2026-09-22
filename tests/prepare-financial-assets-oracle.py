"""Control financial wording RNGs in generated test copies only."""
from pathlib import Path
import subprocess
import sys
root=Path(__file__).resolve().parents[1]
out=Path(sys.argv[1])
subprocess.run([sys.executable,str(root/'tests/prepare-ppt-narrative-oracle.py'),str(out)],check=True)
s=(root/'cwtjzb.cpp').read_text(encoding='utf-8')
a=s.index('int CWTJ_ZB::GetRandomInt(int nMax)\n{');b=s.index('\n}',a)+2
assert 'std::uniform_int_distribution' in s[a:b]
s=s[:a]+'extern int NarrativeOracleRandom(int);\nint CWTJ_ZB::GetRandomInt(int nMax)\n{ return NarrativeOracleRandom(nMax); }'+s[b:]
(out/'oracle-cwtjzb.cpp').write_text(s,encoding='utf-8')
print('Prepared controlled CWTJ_ZB and CWTJ_MS test sources')
