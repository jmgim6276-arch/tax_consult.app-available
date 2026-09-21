"""Execute trusted synthetic original chart programs with the existing oracle.

Usage: existing-oracle-python -I -X utf8 SCRIPT OUTPUT_ROOT
Matplotlib is only an independent reference dependency, never a native backend.
"""
import json
from pathlib import Path
import runpy
import sys
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.colors import to_hex

root = Path(sys.argv[1]).resolve()
original_close = plt.close
count = 0
for case in sorted(root.glob("case-*")):
    for kind in range(3):
        model = json.loads((case / f"native-{kind}.json").read_text(encoding="utf-8"))
        captured = []

        def capture(figure=None):
            if plt.get_fignums():
                fig = plt.gcf()
                if fig.axes:
                    ax = fig.axes[0]
                    series = []
                    if kind == 2:
                        for line in ax.lines:
                            series.append({"name": line.get_label(), "values": list(line.get_ydata()),
                                           "colors": [to_hex(line.get_color())] * len(line.get_ydata())})
                    else:
                        for group in ax.containers:
                            series.append({"values": list(group.datavalues), "colors": [to_hex(bar.get_facecolor()) for bar in group.patches]})
                    record = {"categories": [tick.get_text() for tick in ax.get_xticklabels()], "title": ax.get_title(),
                              "size": [round(x * 100) for x in fig.get_size_inches()], "series": series,
                              "labels": [text.get_text() for text in ax.texts], "ylabel": ax.get_ylabel(),
                              "ylim": list(ax.get_ylim()), "xlim": list(ax.get_xlim()),
                              "axesBounds": list(ax.get_position().bounds)}
                    # Offset annotations are in points for bars; line labels
                    # are ordinary Text objects positioned in data coordinates.
                    record["positions"] = [list(text.get_position()) for text in ax.texts]
                    captured.append(record)
            original_close(figure)

        plt.close = capture
        try:
            runpy.run_path(str(case / f"chart-{kind+1}.py"), run_name="__main__")
        finally:
            plt.close = original_close
        assert len(captured) == 1, (case.name, kind, len(captured))
        actual = captured[0]
        (case / f"original-{kind}.json").write_text(json.dumps(actual,ensure_ascii=False,indent=2),encoding="utf-8")
        assert actual["categories"] == model["categories"], (case.name,kind,"categories")
        assert actual["title"] == model["title"] and actual["ylabel"] == "金额（万元）", (case.name,kind,"title/unit")
        assert actual["size"] == [model["width"],model["height"]], (case.name,kind,"figure size")
        assert len(actual["series"]) == len(model["series"]) == 2
        for a,b in zip(actual["series"],model["series"]):
            assert a["values"] == b["values"] and a["colors"] == b["colors"], (case.name,kind,"data/colors")
            if kind == 2:
                assert a["name"] == b["name"], (case.name,kind,"legend")
        assert actual["labels"] == [text for series in model["series"] for text in series["labels"]], (case.name,kind,"labels")
        n = len(model["categories"])
        for i,position in enumerate(actual["positions"]):
            group,index = divmod(i,n)
            if kind == 2:
                expected = [index+(-0.2 if group == 0 else 0.2), model["series"][group]["values"][index]+model["labelOffsetsData"][group]]
            else:
                expected = [model["labelOffsetPoints"] * (-1 if group == 0 else 1),0]
            assert position == expected, (case.name,kind,"annotation offset",position,expected)
        count += 1
    print("PASS actual Matplotlib data/labels/palette/offsets:",case.name,flush=True)
assert count == 90,count
print("PASS 90 actual original/native overview chart models; PNG visual comparison is separate")
