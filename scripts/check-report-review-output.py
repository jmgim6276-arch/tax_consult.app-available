"""Check synthetic report outputs without treating unused PPT parts as pages.

Usage: python scripts/check-report-review-output.py OUTPUT_ROOT --output evidence.json
This checks type/title, fixture amounts, required HTML chapters and PPT structure.
It does not compare against independently generated original reports or Office pixels.
"""

import argparse
import hashlib
import json
import posixpath
import re
import xml.etree.ElementTree as ET
import zipfile
from html.parser import HTMLParser
from pathlib import Path


class RiskHeadings(HTMLParser):
    def __init__(self):
        super().__init__()
        self.tag, self.buffer, self.section, self.tax_rate_label = None, [], "", None

    def handle_starttag(self, tag, attrs):
        if tag in ("h1", "h2"):
            self.tag, self.buffer = tag, []

    def handle_data(self, data):
        if self.tag:
            self.buffer.append(data)

    def handle_endtag(self, tag):
        if tag == self.tag:
            text = "".join(self.buffer).strip()
            if tag == "h1":
                self.section = text
            elif self.section == "税负率相关指标分析" and "税务风险等级：" in text:
                self.tax_rate_label = text.split("税务风险等级：", 1)[1].strip()
            self.tag = None


def inspect_html(path, financial):
    text = path.read_text(encoding="utf-8")
    title_match = re.search(r"<title>(.*?)</title>", text, re.S)
    title = title_match.group(1) if title_match else ""
    headings = RiskHeadings()
    headings.feed(text)
    required = (["资产负债表分析", "利润表分析", "关键财务指标分析", "总结"] if financial else
                ["税负率相关指标分析", "企业往来款项税务风险分析", "收入、成本、费用相关税务风险分析",
                 "所有者权益相关税务风险分析", "资产类科目税务风险分析", "应交税费税务风险分析", "税务健康度得分"])
    return {
        "title": title,
        "correct_report_type": title.endswith("财务状况分析报告" if financial else "税务风险评估报告"),
        "required_chapters_present": all(heading in text for heading in required),
        "fixture_amounts_present": all(amount in text for amount in (">120.00</td>", ">72.00</td>")),
        "historical_renderer_used": "data-report-fallback=" not in text,
        "tables": text.count("<table"),
        "chart_containers": text.count('class="chart-container"'),
        "tax_rate_risk_label": headings.tax_rate_label,
    }


def inspect_pptx(path, financial):
    with zipfile.ZipFile(path) as archive:
        crc_ok = archive.testzip() is None
        all_parts = [name for name in archive.namelist() if re.fullmatch(r"ppt/slides/slide\d+\.xml", name)]
        for name in archive.namelist():
            if name.endswith((".xml", ".rels")):
                ET.fromstring(archive.read(name))
        relationships = {
            node.attrib["Id"]: posixpath.normpath("ppt/" + node.attrib["Target"])
            for node in ET.fromstring(archive.read("ppt/_rels/presentation.xml.rels"))
        }
        ns = {"p": "http://schemas.openxmlformats.org/presentationml/2006/main"}
        relationship_id = "{http://schemas.openxmlformats.org/officeDocument/2006/relationships}id"
        presentation = ET.fromstring(archive.read("ppt/presentation.xml"))
        active = [relationships[node.attrib[relationship_id]] for node in presentation.findall("p:sldIdLst/p:sldId", ns)]
        text_ns = {"a": "http://schemas.openxmlformats.org/drawingml/2006/main"}
        page_xml = [ET.fromstring(archive.read(name)) for name in active]
        page_shapes = [["".join(node.text or "" for node in shape.findall(".//a:t", text_ns))
                        for shape in ET.fromstring(archive.read(name)).findall(".//p:sp", ns)] for name in active]
        pages = ["".join(node.text or "" for node in xml.findall(".//a:t", text_ns)) for xml in page_xml]
        text = " ".join(pages)
        tax_rate_labels = []
        for shapes in page_shapes:
            # Some source templates retain a copied tax-rate decoration on
            # other sections. Identify the actual conclusion heading exactly.
            if "税负率相关指标税务风险状态评估" in shapes:
                for shape in shapes:
                    match = re.fullmatch(r"税务风险等级\s*[—－|\-]+\s*(无风险|低风险|中风险|高风险)", shape)
                    if match:
                        tax_rate_labels.append(match.group(1))
        return {
            "crc_ok": crc_ok,
            "all_xml_well_formed": True,
            "active_slides": len(active),
            "stored_slide_parts": len(all_parts),
            "correct_report_type": ("财务状况分析报告" if financial else "税务风险评估报告") in pages[0],
            "fixture_amounts_present": "120.00" in text and "72.00" in text,
            "tax_rate_risk_labels": tax_rate_labels,
        }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("root", type=Path)
    parser.add_argument("--output", required=True, type=Path)
    parser.add_argument("--require-risk-label-parity", action="store_true",
                        help="Fail on the known same-input low/medium tax-rate label discrepancy")
    args = parser.parse_args()
    rows, failures = [], []
    for financial, name in ((True, "财务状况分析报告"), (False, "税务风险评估报告")):
        for extension in ("html", "pptx"):
            filename = name + "." + extension
            matches = list(args.root.rglob(filename))
            if len(matches) != 1:
                failures.append("Expected exactly one synthetic report: " + filename)
                continue
            path = matches[0]
            checks = inspect_html(path, financial) if extension == "html" else inspect_pptx(path, financial)
            failures.extend(filename + ": " + key for key, value in checks.items() if value is False)
            rows.append({"name": filename, "bytes": path.stat().st_size,
                         "sha256": hashlib.sha256(path.read_bytes()).hexdigest(), **checks})
    html_labels = [row["tax_rate_risk_label"] for row in rows if row["name"] == "税务风险评估报告.html"]
    ppt_labels = [row["tax_rate_risk_labels"] for row in rows if row["name"] == "税务风险评估报告.pptx"]
    consistent = bool(html_labels and html_labels[0] and ppt_labels and ppt_labels[0]) and all(
        label == html_labels[0] for label in ppt_labels[0])
    if args.require_risk_label_parity and not consistent:
        failures.append("Tax-rate risk label differs: HTML %s; PPTX %s" % (html_labels, ppt_labels))
    evidence = {"scope": "Synthetic current-renderer smoke; not independent original parity or Office visual QA",
                "reports": rows, "tax_rate_risk_labels_consistent": consistent,
                "risk_label_parity_required": args.require_risk_label_parity, "failures": failures}
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(evidence, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    print("Synthetic reports checked: %d/4; failures: %d" % (len(rows), len(failures)))
    for failure in failures:
        print("FAIL: " + failure)
    return 1 if failures else 0


if __name__ == "__main__":
    raise SystemExit(main())
