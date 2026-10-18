"""Issue92: fill the original resale workbook; isolated Python, standard library only."""
import copy
import io
import json
import math
import os
import re
import subprocess
import sys
import uuid
import zipfile
from collections import Counter
from pathlib import Path
from xml.etree import ElementTree as ET

NS = "http://schemas.openxmlformats.org/spreadsheetml/2006/main"
Q = "{" + NS + "}"
FIELDS = {
    "number": ["发票号码", "数电发票号码", "全面数字化电子发票号码"],
    "date": ["开票日期", "发票日期"],
    "sellerId": ["销方识别号", "销售方纳税人识别号"],
    "seller": ["销方名称", "销售方名称"],
    "buyerId": ["购方识别号", "购买方纳税人识别号"],
    "buyer": ["购方名称", "购买方名称"],
    "name": ["货物或应税劳务名称", "商品名称", "项目名称"],
    "spec": ["规格型号"], "unit": ["单位"], "price": ["单价"],
    "quantity": ["数量"], "amount": ["金额", "不含税金额"],
    "total": ["价税合计", "含税金额"],
}
KEYS = ("name", "spec", "unit", "price")


def normal(text):
    return re.sub(r"[\s:：()（）_-]", "", text).lower()


def cell_text(cell):
    kind = cell.get("type")
    if kind == "number":
        return format(cell["number"], ".15g")
    if kind == "boolean":
        return "TRUE" if cell["boolean"] else "FALSE"
    return cell.get("text", "")


def read_invoices(path, parser):
    if not path:
        return []
    identity = str(uuid.uuid4())
    request = dict(schemaVersion=1, requestId=identity, path=str(Path(path).resolve()))
    result = subprocess.run([parser], input=(json.dumps(request) + "\n").encode(),
                            stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=30,
                            creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    response = json.loads(result.stdout.decode("utf-8-sig"))
    if (result.returncode or response.get("schemaVersion") != 1
            or response.get("requestId") != identity or response.get("status") != "ok"):
        raise ValueError("Excel 读取失败，请检查文件格式或重新导出")
    aliases = {normal(alias): field for field, names in FIELDS.items() for alias in names}
    best = None
    for sheet in response["workbook"]["sheets"]:
        if sheet["lastRow"] > 200031 or sheet["lastColumn"] > 16384:
            raise ValueError("发票明细超过处理上限")
        cells = {(c["row"], c["column"]): cell_text(c).strip() for c in sheet["cells"]}
        for row in range(1, min(sheet["lastRow"], 30) + 1):
            columns = {}
            for col in range(1, sheet["lastColumn"] + 1):
                field = aliases.get(normal(cells.get((row, col), "")))
                if field and field not in columns:
                    columns[field] = col
            score = len(columns) + (3 if "信息汇总" in sheet["name"] else 0)
            if {"number", "date", "amount", "name"} <= columns.keys() and score >= 8:
                if best is None or score > best[0]:
                    best = score, sheet, cells, row, columns
    if best is None:
        raise ValueError("未找到发票明细表，请使用全量发票查询导出文件")
    _, sheet, cells, header, columns = best
    records = []
    for row in range(header + 1, sheet["lastRow"] + 1):
        record = {field: cells.get((row, col), "") for field, col in columns.items()}
        if not any(record.get(f) for f in ("number", "name", "buyer", "seller")):
            continue
        if any(record.get(f) == "合计" for f in ("name", "buyer", "seller")):
            continue
        records.append(record)
    if not records:
        raise ValueError("未读取到有效发票明细")
    if len(records) > 200000:
        raise ValueError("发票明细超过 20 万行处理上限")
    return records


def number(text):
    text = text.strip()
    negative = text.startswith(("(", "（")) and text.endswith((")", "）"))
    if negative:
        text = text[1:-1]
    try:
        value = float(text.replace(",", "").replace("，", "").replace("%", ""))
    except ValueError:
        value = 0.0
    if not math.isfinite(value):
        raise ValueError("明细包含无效数值")
    return -abs(value) if negative else value


def company(records, field):
    values = Counter(re.sub(r"[\s()（）]", "", r.get(field, "")).lower() for r in records)
    values.pop("", None)
    return min(values, key=lambda x: (-values[x], x)) if values else ""


def grouped_rows(purchases, sales, dimensions, purchase_only, sales_only):
    if len(dimensions) != 4 or not all(type(x) is bool for x in dimensions) or not any(dimensions):
        raise ValueError("请至少选择一个商品区分条件")
    if purchases and sales:
        for pfield, sfield in (("buyerId", "sellerId"), ("buyer", "seller")):
            p, s = company(purchases, pfield), company(sales, sfield)
            if p and s:
                if p != s:
                    raise ValueError("进销项文件所属企业不一致")
                break
    def group(records):
        groups = {}
        for r in records:
            key = tuple(r.get(f, "") if enabled else "" for f, enabled in zip(KEYS, dimensions))
            values = groups.setdefault(key, [0.0, 0.0, 0.0])
            for i, field in enumerate(("quantity", "amount", "total")):
                values[i] += number(r.get(field, ""))
        return groups
    incoming, outgoing = group(purchases), group(sales)
    keys = [key for key in sorted(incoming) if purchase_only or key in outgoing]
    if sales_only:
        keys += sorted(outgoing.keys() - incoming.keys())
    def formatted(values):
        # The supplied original workbook stores these aggregates as text.
        return [("%.2f" % value).rstrip("0").rstrip(".") for value in values]
    return [list(key) + [None] * 3
            + (formatted(incoming[key]) if key in incoming else [None] * 3)
            + (formatted(outgoing[key]) if key in outgoing else [None] * 3)
            + [None] * 3 for key in keys]


def fill_template(template, output, rows):
    member = "xl/worksheets/sheet1.xml"
    with zipfile.ZipFile(template) as archive:
        original = archive.read(member)
        # iterparse returns (event, (prefix, uri)); keep all original declarations,
        # including the compatibility prefixes mentioned only in Ignorable.
        namespaces = dict(pair for _, pair in ET.iterparse(io.BytesIO(original), events=["start-ns"]))
        for prefix, uri in namespaces.items():
            ET.register_namespace(prefix, uri)
        root = ET.fromstring(original)
        data = root.find(Q + "sheetData")
        existing = {int(row.attrib["r"]): row for row in data}
        prototype = existing[5]
        for index, values in enumerate(rows, 5):
            row = existing.get(index)
            if row is None:
                row = copy.deepcopy(prototype)
                row.set("r", str(index))
                data.append(row)
            cells = {re.sub(r"\d", "", c.attrib["r"]): c for c in row}
            for col, value in enumerate(values):
                letter = chr(65 + col)
                cell = cells.get(letter)
                if cell is None:
                    cell = ET.SubElement(row, Q + "c")
                cell.set("r", letter + str(index))
                if value is None:
                    continue
                for child in list(cell):
                    cell.remove(child)
                cell.set("t", "inlineStr")
                text = ET.SubElement(ET.SubElement(cell, Q + "is"), Q + "t")
                text.set("{http://www.w3.org/XML/1998/namespace}space", "preserve")
                text.text = value
        if len(rows) + 4 > max(existing):
            root.find(Q + "dimension").set("ref", "A1:P%d" % (len(rows) + 4))
        xml = ET.tostring(root, encoding="utf-8", xml_declaration=True)
        opening = xml.index(b">") + 1  # skip XML declaration first
        opening = xml.index(b">", opening)
        for prefix, uri in namespaces.items():
            attribute = ("xmlns" + (":" + prefix if prefix else "") + '="' + uri + '"').encode()
            if attribute not in xml[:opening]:
                xml = xml[:opening] + b" " + attribute + xml[opening:]
                opening += len(attribute) + 1
        created = False
        try:
            with open(output, "xb") as stream:
                created = True
                with zipfile.ZipFile(stream, "w") as target:
                    for info in archive.infolist():
                        target.writestr(info, xml if info.filename == member else archive.read(info.filename))
        except BaseException:
            if created:
                Path(output).unlink(missing_ok=True)
            raise
    return [member]


def run(request):
    files = request["files"]
    if len(files) != 2 or not any(files):
        raise ValueError("请至少选择一侧进销项文件")
    purchases, sales = [read_invoices(path, request["parser"]) for path in files]
    rows = grouped_rows(purchases, sales, request["dimensions"],
                        request["purchaseOnly"], request["salesOnly"])
    changed = fill_template(request["template"], request["output"], rows)
    return dict(status="ok", rows=len(rows), changedMembers=changed)


if __name__ == "__main__":
    request = {}
    try:
        request = json.loads(sys.stdin.buffer.readline(1024 * 1024).decode("utf-8"))
        result = run(request)
    except Exception as error:
        # Parser output and paths may contain customer data; never echo them.
        result = dict(status="error", message=str(error) if isinstance(error, ValueError)
                      and not isinstance(error, json.JSONDecodeError) else "商品周转导出失败，请检查文件或重试")
    result["requestId"] = request.get("requestId", "")
    sys.stdout.buffer.write((json.dumps(result, ensure_ascii=False) + "\n").encode("utf-8"))
    sys.exit(0 if result["status"] == "ok" else 1)
