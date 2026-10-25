"""Freeze only historical random inputs in generated test copies, never product code."""
import hashlib
import json
import re
import sys
from pathlib import Path

root = Path(__file__).resolve().parents[1]
output = Path(sys.argv[1]).resolve()
output.mkdir(parents=True, exist_ok=True)
evidence = []
for name in ("cwtjbase.cpp", "cwtjms.cpp", "cwtjzb.cpp", "swtjzb.cpp", "app/historicalfinancialsource.cpp", "app/historicaltaxsource.cpp", "app/historicalchartcompiler.cpp"):
    original = (root / name).read_text(encoding="utf-8-sig")
    controlled, generators = re.subn(r"static\s+(?:thread_local\s+)?std::mt19937\s+(gen(?:erator)?)\([^;]+\);",
                                    r"std::mt19937& \1 = IntegratedOracleRandom();", original)
    controlled, seeds = re.subn(r"unsigned\s+seed\s*=\s*std::chrono::system_clock::now\(\).time_since_epoch\(\).count\(\);",
                                "unsigned seed = IntegratedOracleSeed();", controlled)
    controlled = "#include <random>\nextern std::mt19937& IntegratedOracleRandom();\nextern unsigned IntegratedOracleSeed();\n" + controlled
    target = output / ("oracle-" + Path(name).name)
    target.write_text(controlled, encoding="utf-8")
    evidence.append(dict(source=name, sourceSha256=hashlib.sha256((root / name).read_bytes()).hexdigest(),
                         normalizedTextSha256=hashlib.sha256(original.encode()).hexdigest(),
                         generatedSha256=hashlib.sha256(target.read_bytes()).hexdigest(),
                         normalizedGeneratedTextSha256=hashlib.sha256(controlled.encode()).hexdigest(), generators=generators, seeds=seeds))
(output / "manifest.json").write_text(json.dumps(evidence, indent=2), encoding="utf-8")
print(json.dumps(evidence))
