"""Run generated legacy radar programs and verify visible score geometry.

QA only: requires the existing Matplotlib oracle environment. Never executes
customer scripts. Input is the synthetic native-ppt-tax-charts output directory.
"""
import json
import math
from pathlib import Path
import runpy
import sys
import warnings

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from PIL import Image

root = Path(sys.argv[1]).resolve()
original_close = plt.close
records = []
for case in sorted(root.glob("case-*")):
    if not case.is_dir():continue
    expected = json.loads((case / "native.json").read_text(encoding="utf-8"))
    captured = []

    def capture(figure=None):
        if plt.get_fignums():
            fig = plt.gcf()
            ax = fig.axes[0]
            fig.canvas.draw()
            renderer = fig.canvas.get_renderer()
            boxes = [t.get_window_extent(renderer) for t in ax.texts]
            values = expected["radarValues"]
            assert list(ax.get_ylim()) == [0, 10.5], (case.name, "unstable score scale", ax.get_ylim())
            assert list(ax.lines[0].get_ydata()) == values + [values[0]], (case.name, "changed scores")
            assert [t.get_text() for t in ax.get_xticklabels()] == expected["radarLabels"]
            assert len(boxes) == len(values)
            for i, (value, label, box) in enumerate(zip(values, ax.texts, boxes)):
                assert float(label.get_text()) == value, (case.name, "changed annotation")
                assert math.isclose(label.get_position()[1], max(2, value + .3))
                assert fig.bbox.contains(box.x0, box.y0) and fig.bbox.contains(box.x1, box.y1), (case.name, "annotation outside canvas")
                for other in boxes[i + 1:]:
                    assert not box.overlaps(other), (case.name, "overlapping annotations")
            captured.append({"case": case.name, "limits": list(ax.get_ylim()),
                             "axesBounds": list(ax.get_position().bounds),
                             "annotationBounds": [list(b.bounds) for b in boxes]})
        original_close(figure)

    plt.close = capture
    try:
        with warnings.catch_warnings(record=True) as caught:
            warnings.simplefilter("always")
            runpy.run_path(str(case / "chart-2.py"), run_name="__main__")
        layout_warnings = [str(w.message) for w in caught if "layout" in str(w.message).lower()]
        assert not layout_warnings, (case.name, layout_warnings)
    finally:
        plt.close = original_close
        original_close("all")
    assert len(captured) == 1
    with Image.open(case / "report/pic/radar.png") as png:
        assert png.width <= 650 and png.height <= 550, (case.name, "expanded output", png.size)
        captured[0]["pngSize"] = list(png.size)
    records.extend(captured)
    print("PASS radar layout:", case.name, flush=True)
assert len(records) == 60, len(records)
(root / "radar-layout-evidence.json").write_text(json.dumps(records, indent=2), encoding="utf-8")
print("PASS 60 radar layouts: fixed scale, unchanged scores, no clipped/overlapping value labels or layout warnings")
