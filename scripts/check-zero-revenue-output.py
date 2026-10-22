"""Check explicit HTML/PPT expense rows for a zero-revenue fixture (no customer data output)."""
import argparse
import html
import posixpath
import re
import xml.etree.ElementTree as ET
import zipfile
from pathlib import Path

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("root", type=Path)
parser.add_argument("--management-wan", required=True)
parser.add_argument("--finance-wan", required=True)
args = parser.parse_args()
amounts = {"管理费用": args.management_wan, "财务费用": args.finance_wan}
reports = {}
for extension in ("html", "pptx"):
    matches = list(args.root.rglob("财务状况分析报告." + extension))
    assert len(matches) == 1, "expected one financial " + extension
    reports[extension] = matches[0]
text = reports["html"].read_text(encoding="utf-8")
tables = [table for table in re.findall(r"<table\b.*?</table>", text, re.S)
          if "成本项目变动情况说明" in table]
assert len(tables) == 1, "HTML expenses omitted"
rows = [[html.unescape(re.sub(r"<[^>]+>", "", cell)).strip()
         for cell in re.findall(r"<t[dh][^>]*>(.*?)</t[dh]>", row, re.S)]
        for row in re.findall(r"<tr\b.*?</tr>", tables[0], re.S)]
for name, amount in amounts.items():
    assert any(row[0] == name and amount in row[1:] for row in rows if row), "HTML expense amount missing"
assert "本期收入合计为零，收入占比不适用" in text
with zipfile.ZipFile(reports["pptx"]) as archive:
    assert archive.testzip() is None
    for name in archive.namelist():
        if name.endswith((".xml", ".rels")): ET.fromstring(archive.read(name))
    rels = {n.attrib["Id"]: posixpath.normpath("ppt/" + n.attrib["Target"])
            for n in ET.fromstring(archive.read("ppt/_rels/presentation.xml.rels"))}
    ns = {"p": "http://schemas.openxmlformats.org/presentationml/2006/main",
          "a": "http://schemas.openxmlformats.org/drawingml/2006/main"}
    presentation = ET.fromstring(archive.read("ppt/presentation.xml"))
    pages = []
    for node in presentation.findall("p:sldIdLst/p:sldId", ns):
        name = rels[node.attrib["{http://schemas.openxmlformats.org/officeDocument/2006/relationships}id"]]
        pages.append("".join(n.text or "" for n in ET.fromstring(archive.read(name)).findall(".//a:t", ns)))
    assert any(all(name in page and amount in page for name, amount in amounts.items())
               for page in pages), "active PPT expense page omitted"
print("PASS: zero-revenue HTML expense table, notice and active PPT expense page; CRC/XML valid")
