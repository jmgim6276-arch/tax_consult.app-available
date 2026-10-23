"""Keep legacy body/page oracles while grades have their own real-deck matrix.

Only the explicitly authorized heading values are excluded from fake-run maps.
The 770-deck check-report-risk-labels.py matrix checks those grades and styles.
Real reference decks execute the production heading writer as well.
"""
from pathlib import Path
import runpy

_helper = runpy.run_path(str(Path(__file__).resolve().parents[1]/'app/legacy-ppt/riskcontinuations.py'))


def body_only(value):
    if isinstance(value, list):
        return [body_only(item) for item in value]
    if not isinstance(value, dict):
        return value
    result = {key: body_only(item) for key, item in value.items()}
    if 'values' in result and isinstance(result['values'], dict):
        for key, allowed in {'健康': {'无风险', '低风险', '高风险'}, '中风险': {'低风险'}}.items():
            if key in result['values']:
                assert result['values'][key]['text'] in allowed
                assert result['values'][key]['fontSize'] == 0
                del result['values'][key]
    return result


def execute(code, namespace):
    def heading(slide, level):
        # Fake runs intentionally model only the body/placeholders, not OOXML.
        if hasattr(slide, '_element'):
            _helper['set_tax_risk_level'](slide, level)
    namespace.setdefault('set_tax_risk_level', heading)
    exec(code, namespace)
