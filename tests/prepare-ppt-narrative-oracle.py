"""Create a test-only wording source with controlled random choices."""
from pathlib import Path
import sys

source = Path(__file__).resolve().parents[1] / "cwtjms.cpp"
text = source.read_text(encoding="utf-8")
start = text.index("int CWTJ_MS::GetRandomInt(int nMax)\n{")
end = text.index("\nQString CWTJ_MS::GetSlogon()", start)
assert "std::uniform_int_distribution" in text[start:end]
text = text[:start] + "extern int NarrativeOracleRandom(int);\nint CWTJ_MS::GetRandomInt(int nMax)\n{ return NarrativeOracleRandom(nMax); }\n" + text[end:]
output = Path(sys.argv[1]).resolve()
output.mkdir(parents=True, exist_ok=True)
(output / "oracle-cwtjms.cpp").write_text(text, encoding="utf-8")
print("Prepared test-only RNG seam; production wording source unchanged")
