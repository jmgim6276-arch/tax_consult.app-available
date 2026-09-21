"""Control only the test copy of SWTJ_ZB's wording RNG; leave rules unchanged."""
from pathlib import Path
import sys
root=Path(__file__).resolve().parents[1]
text=(root/'swtjzb.cpp').read_text(encoding='utf8')
start=text.index('int SWTJ_ZB::GetRandomInt(int nMax)\n{')
end=text.index('\n}',start)+2
assert 'std::uniform_int_distribution' in text[start:end]
text=text[:start]+'extern int TaxRateOracleRandom(int);\nint SWTJ_ZB::GetRandomInt(int nMax)\n{ return TaxRateOracleRandom(nMax); }'+text[end:]
out=Path(sys.argv[1]);out.mkdir(parents=True,exist_ok=True)
(out/'oracle-swtjzb.cpp').write_text(text,encoding='utf8')
print('Prepared controlled tax wording source; production rules unchanged')
