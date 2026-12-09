"""Manufacture four anonymous original sheets and render both client input forms."""
import argparse
import html
import importlib.util
import json
from pathlib import Path

from openpyxl import Workbook


def make(repo, output, parser):
    path = output / "four-originals.xlsx"
    book = Workbook()
    book.remove(book.active)
    names = ["资产负债表", "利润表", "进项原表", "销项原表"]
    markers = []
    for index, name in enumerate(names):
        sheet = book.create_sheet(name)
        sheet.append([name, "合成回归样本"])
        sheet.append(["项目", "合成标记", "数值"])
        tokens = []
        for row in range(6):
            token = f"原表{index + 1}-示例行{row + 1}-X{index}{row}"
            sheet.append(["原始列", token, row - 3])
            tokens.append(token)
        markers.append(tokens)
    book.save(path)
    spec = importlib.util.spec_from_file_location("appendix_gate", repo / "app/report-center-appendix.py")
    appendix = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(appendix)
    item = appendix.run(dict(parser=str(parser), requestId="synthetic", path=str(path), includeNative=True))
    if item.get("status") != "ok" or item.get("sheets") != len(names):
        raise AssertionError("Original worksheet extraction failed")
    tables = item["nativeBlocks"]
    if len([table for table in tables if table.get("kind") == "table"]) != len(names):
        raise AssertionError("Expected four native appendix tables")
    for tokens in markers:
        if any(token not in item["html"] for token in tokens):
            raise AssertionError("Original sheet cells lost in HTML appendix")
    (output / "native.json").write_text(json.dumps(tables, ensure_ascii=False), encoding="utf-8")

    renderer = (repo / "app/report-assets/echarts.min.js").read_text(encoding="utf-8")
    child = ("<html><head></head><body><p>报告正文合成标记</p>"
             "<div id='gate-chart' style='width:500px;height:220px'></div><script>" + renderer +
             "</script><script>const a=echarts.init(document.querySelector('#gate-chart'));"
             "a.setOption({animation:false,xAxis:{type:'category',data:['甲','乙']},"
             "yAxis:{},series:[{type:'bar',data:[2,5]}]});</script></body></html>")
    def chapter(key, title, content):
        return (f"<section class='chapter' data-report-key='{key}' data-status='ready'>"
                f"<div class='chapter-head'><h2>{title}</h2></div><p class='context'>合成数据</p>"
                f'<iframe srcdoc="{html.escape(content, quote=True)}"></iframe></section>')
    wrapped = ("<html><head></head><body><header class='cover'><h1>报告回归</h1>"
               "<p class='company'>匿名样件</p><p class='cover-foot'>开发验收</p></header><main>"
               + chapter("health", "一、财务分析", child)
               + chapter("appendix", "二、原始资料", item["html"]) + "</main><script>"
               + (repo / "app/report-center-outline.js").read_text(encoding="utf-8")
               + "</script></body></html>")
    (output / "report.html").write_text(wrapped, encoding="utf-8")
    (output / "expected.json").write_text(json.dumps(markers, ensure_ascii=False), encoding="utf-8")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    for key in ("repo", "output", "parser"):
        parser.add_argument("--" + key, required=True, type=Path)
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    make(args.repo, args.output, args.parser)
