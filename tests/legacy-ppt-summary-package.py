"""Compare visible original slide identities after empty-summary generation.

Usage: python tests/legacy-ppt-summary-package.py MATRIX_ROOT TEMPLATE_DIRECTORY
Generate MATRIX_ROOT/{6..10}/{regular,empty-summary}/financial.pptx using
legacy-ppt-reuse.exe first. No customer data or python-pptx needed by this check.
"""
import importlib.util
from pathlib import Path
import sys

spec = importlib.util.spec_from_file_location("package", Path(__file__).with_name("legacy-ppt-package.py"))
package = importlib.util.module_from_spec(spec)
spec.loader.exec_module(package)

root, templates = map(Path, sys.argv[1:3])
for theme, name in enumerate(("commercial", "dark", "red", "green", "white"), 6):
    template = templates / f"cw_{name}.pptx"
    _, original, _, _ = package.read_deck(template)
    summary_ids = {original[35][0], original[36][0]}
    _, regular, _, _ = package.read_deck(root / str(theme) / "regular/financial.pptx")
    path = root / str(theme) / "empty-summary/financial.pptx"
    _, empty, _, _ = package.read_deck(path)
    expected = [slide[0] for slide in regular if slide[0] not in summary_ids]
    actual = [slide[0] for slide in empty]
    assert len(regular) - len(expected) == 1, "Regular fixture must select one summary"
    assert actual == expected, f"{name}: empty summary removed non-summary pages or retained summary pages"
    assert not summary_ids.intersection(actual), "Unfilled summary template remains visible"
    package.check(path, template)
    print(f"PASS {name}: all {len(actual)} non-summary pages retained in order")
