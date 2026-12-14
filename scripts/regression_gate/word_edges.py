"""Render synthetic overflow markers through the real desktop Word worker."""
import argparse
import hashlib
import html
import io
import json
import os
from pathlib import Path
import re
import runpy
import secrets
import subprocess
import zipfile
from xml.etree import ElementTree as ET

from PIL import Image


def check(worker, fixture, scratch):
    scratch.mkdir(parents=True, exist_ok=False)
    env = dict(os.environ, __COMPAT_LAYER="DetectorsAppHealth")
    for key, relative in {"USERPROFILE": "user", "TEMP": "temp", "TMP": "temp",
                          "APPDATA": "user/roaming", "LOCALAPPDATA": "user/local"}.items():
        path = scratch / relative
        path.mkdir(parents=True, exist_ok=True)
        env[key] = str(path)
    token = "caishui-export-" + secrets.token_hex(16) + "-" + secrets.token_hex(3)
    job = scratch / "temp" / token
    job.mkdir()
    source = (fixture / "report.html").read_text(encoding="utf8")
    bars = """<div style="position:relative;width:200px;height:60px;background:white">
        <div><div><h4>回归</h4></div></div><div class="progress-bar"></div>
        <div style="position:absolute;left:-15px;top:-7px;background:#f00;width:15px;height:7px"></div>
        <div style="position:absolute;right:-40px;bottom:-14px;background:#00f;width:40px;height:14px"></div>
        <span style="display:none;position:absolute;left:10000px">hidden</span></div>"""
    label = "graphic:[{type:'text',x:475,y:28,style:{text:'WWWWWWWW',font:'bold 20px Arial',fill:'#008000'}}],"
    if source.count("a.setOption({animation:false,") != 1:
        raise AssertionError("Update the synthetic chart fixture")
    source = source.replace("a.setOption({animation:false,", "a.setOption({animation:false," + html.escape(label), 1)
    source = source.replace("报告正文合成标记", "报告正文合成标记" + html.escape(bars), 1)
    # A valid, full-size image with a title can still have an empty plot.
    # Give each synthetic word its own color and check the actual embedded pixels.
    plugin = Path(__file__).resolve().parents[2] / "app/report-assets/echarts-wordcloud.min.js"
    palette = ["#804020", "#208040", "#402080", "#c02080", "#2080c0",
               "#8020c0", "#20a0a0", "#a0a020", "#2040a0"]
    words = [dict(name="标记" + str(i), value=i + 1, textStyle=dict(color=color))
             for i, color in enumerate(palette)]
    cloud = dict(title=dict(text="词云测试"), series=[dict(type="wordCloud", data=words,
                 sizeRange=[24, 32], rotationRange=[0, 0], gridSize=8)])
    element = "<div id='gate-cloud' style='width:1100px;height:600px'></div>"
    script = ("<script>" + plugin.read_text(encoding="utf8") + "\n</script>"
              "<script>echarts.init(document.getElementById('gate-cloud')).setOption("
              + json.dumps(cloud) + ");</script>")
    anchor = html.escape("<p>报告正文合成标记")
    end = html.escape("</script></body></html>")
    if source.count(anchor) != 1 or source.count(end) < 1:
        raise AssertionError("Update the cloud fixture anchors")
    source = source.replace(anchor, html.escape(element) + anchor, 1)
    source = source.replace(end, html.escape("</script>" + script + "</body></html>"), 1)
    (job / "input.u16").write_bytes(source.encode("utf-16le"))
    pack = runpy.run_path(str(Path(__file__).resolve().parents[1] / "check-word-session.py"))["appendix_bytes"]
    (job / "appendix.dat").write_bytes(pack(json.loads((fixture / "native.json").read_bytes())))
    result = subprocess.run([str(worker), "--word-export-worker"], input=(token + "\n").encode(),
                            cwd=worker.parent, env=env, capture_output=True, timeout=165,
                            creationflags=subprocess.CREATE_NO_WINDOW)
    if result.returncode:
        raise AssertionError("Compatibility-layer Word export failed with code " + str(result.returncode))
    raw = (job / "ready.docx").read_bytes()
    if not re.fullmatch(rb"RP!" + str(len(raw)).encode() + b":" + hashlib.sha256(raw).hexdigest().encode(), result.stdout.strip()):
        raise AssertionError("Incomplete export proof")
    with zipfile.ZipFile(io.BytesIO(raw)) as z:
        if z.testzip() is not None:
            raise AssertionError("Damaged Word file")
        rels = {r.get("Id"): r.get("Target") for r in ET.fromstring(z.read("word/_rels/document.xml.rels"))
                if not r.get("TargetMode")}
        doc = ET.fromstring(z.read("word/document.xml"))
        embed = "{http://schemas.openxmlformats.org/officeDocument/2006/relationships}embed"
        images = ["word/" + rels[b.get(embed)] for b in doc.findall(".//{*}drawing//{*}blip")]
        if len(images) != 3 or set(images) != {n for n in z.namelist() if n.startswith("word/media/")}:
            raise AssertionError("Expected a cloud, a composite and a plot")
        cloud_img = Image.open(io.BytesIO(z.read(images[0]))).convert("RGBA")
        media = [Image.open(io.BytesIO(z.read(name))).convert("RGB") for name in images[1:]]
    if cloud_img.size != (2200, 1200):
        raise AssertionError("First image must be the full word cloud")
    body = cloud_img.crop((0, 200, cloud_img.width, cloud_img.height))
    pixels_by_color = {rgb: n for n, rgb in body.getcolors(body.width * body.height)}
    found = sum(pixels_by_color.get((*bytes.fromhex(c[1:]), 255), 0) >= 16 for c in palette)
    if found != len(words):
        raise AssertionError(f"Word cloud visible markers {found}/{len(words)}")
    card, chart = sorted(media, key=lambda image: image.width)
    colors = dict((rgb, n) for n, rgb in card.getcolors(card.width * card.height))
    band = chart.crop((0, 0, chart.width, min(chart.height, 130)))
    pixels = [i % chart.width for i, (r, g, b) in enumerate(band.get_flattened_data() if hasattr(band, "get_flattened_data") else band.getdata()) if g > r + 45 and g > b + 45]
    data = dict(cloudMarkers=found, red=colors.get((255, 0, 0), 0), blue=colors.get((0, 0, 255), 0),
                rightmostGreen=max(pixels, default=-1), chart=chart.size, card=card.size)
    if (data["red"] < 410 or data["blue"] < 2200 or card.width > 560 or
            not 1190 < data["rightmostGreen"] < chart.width - 1):
        raise AssertionError("Clipped chart or composite " + str(data))
    return data


if __name__ == "__main__":
    cli = argparse.ArgumentParser()
    for key in ("worker", "fixture", "scratch"):
        cli.add_argument("--" + key, type=Path, required=True)
    args = cli.parse_args()
    print(json.dumps(check(args.worker.resolve(), args.fixture.resolve(), args.scratch.resolve())))
