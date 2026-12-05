"""Read-only presentation of every source sheet; never evaluates formulas."""
import html
import json
import re
import subprocess
import sys
import zipfile
import posixpath
import xml.etree.ElementTree as ET

NS = {"s": "http://schemas.openxmlformats.org/spreadsheetml/2006/main"}
BUILTIN_FORMATS = {"0":"General", "1":"0", "2":"0.00", "3":"#,##0", "4":"#,##0.00",
    "9":"0%", "10":"0.00%", "11":"0.00E+00", "12":"# ?/?", "13":"# ??/??",
    "14":"mm-dd-yy", "15":"d-mmm-yy", "16":"d-mmm", "17":"mmm-yy",
    "18":"h:mm AM/PM", "19":"h:mm:ss AM/PM", "20":"h:mm", "21":"h:mm:ss",
    "22":"m/d/yy h:mm", "45":"mm:ss", "46":"[h]:mm:ss", "47":"mmss.0", "49":"@"}
REL = "{http://schemas.openxmlformats.org/officeDocument/2006/relationships}id"
MAX_OUTPUT = 80 * 1024 * 1024
INVOICE_COLUMNS = ("序号", "发票代码", "发票号码", "数电发票号码", "购方识别号", "购买方名称", "开票日期", "金额", "税额", "价税合计", "发票风险等级")


def invoice_columns(cells):
    """Select presentation columns only; never modify the analysis workbook."""
    aliases = {"购方名称": "购买方名称", "购买方纳税人识别号": "购方识别号"}
    candidates = {}
    for (row, col), cell in cells.items():
        if row > 30:
            continue
        label = str(cell.get("text", "")).strip()
        label = aliases.get(label, label)
        if label in INVOICE_COLUMNS:
            candidates.setdefault(row, {}).setdefault(label, col)
    candidates = {row: mapping for row, mapping in candidates.items()
                  if len(mapping) >= 2 and any(label in mapping for label in ("发票代码", "发票号码", "数电发票号码"))}
    header = max(candidates, key=lambda row: len(candidates[row]), default=0)
    mapping = candidates.get(header, {})
    return header, [mapping.get(label) for label in INVOICE_COLUMNS]


def xlsx_metadata(path):
    # The existing worker performs bounded ZIP/XML preflight before this read.
    with zipfile.ZipFile(path) as archive:
        workbook = ET.fromstring(archive.read("xl/workbook.xml"))
        relationships = ET.fromstring(archive.read("xl/_rels/workbook.xml.rels"))
        targets = {r.attrib["Id"]: r.attrib["Target"] for r in relationships}
        formats, styles = {}, []
        if "xl/styles.xml" in archive.namelist():
            style = ET.fromstring(archive.read("xl/styles.xml"))
            formats = {n.attrib["numFmtId"]: n.attrib.get("formatCode", "") for n in style.findall("s:numFmts/s:numFmt", NS)}
            styles = [n.attrib.get("numFmtId", "0") for n in style.findall("s:cellXfs/s:xf", NS)]
        result = {}
        for sheet in workbook.findall("s:sheets/s:sheet", NS):
            target = targets.get(sheet.attrib.get(REL), "")
            target = target.lstrip("/") if target.startswith("/") else posixpath.normpath("xl/" + target)
            if not target.startswith("xl/"):
                raise ValueError("工作表路径无效")
            root = ET.fromstring(archive.read(target))
            cells = {}
            for cell in root.findall("s:sheetData/s:row/s:c", NS):
                formula, value = cell.find("s:f", NS), cell.find("s:v", NS)
                fmt_index = int(cell.attrib.get("s", "0"))
                fmt_id = styles[fmt_index] if fmt_index < len(styles) else "0"
                cells[cell.attrib["r"]] = dict(formula=None if formula is None else (formula.text or "共享/数组公式"),
                    cached=formula is None or value is not None and (value.text is not None or cell.attrib.get("t") == "str"),
                    raw=None if value is None else value.text, format=formats.get(fmt_id, BUILTIN_FORMATS.get(fmt_id, "内置格式 " + fmt_id)), formatId=fmt_id)
            result[sheet.attrib["name"]] = dict(state=sheet.attrib.get("state", "visible"), cells=cells,
                hiddenRows={int(r.attrib["r"]) for r in root.findall("s:sheetData/s:row", NS) if r.attrib.get("hidden") in ("1", "true")},
                hiddenColumns=[(int(c.attrib["min"]), int(c.attrib["max"])) for c in root.findall("s:cols/s:col", NS) if c.attrib.get("hidden") in ("1", "true")],
                merges=[m.attrib["ref"] for m in root.findall("s:mergeCells/s:mergeCell", NS)])
        return result


def column_name(number):
    result = ""
    while number:
        number, digit = divmod(number - 1, 26)
        result = chr(65 + digit) + result
    return result


def coordinate(reference):
    match = re.fullmatch(r"([A-Z]+)([0-9]+)", reference)
    if not match:
        raise ValueError("单元格坐标无效")
    column = 0
    for letter in match[1]:
        column = column * 26 + ord(letter) - 64
    return int(match[2]), column


def business_headers(cells, columns, merges=()):
    known = set('科目编码 科目代码 科目名称 科目 期初余额 期末余额 本期发生额 本年累计发生额 借方 贷方 借方金额 贷方金额 项目 行次 年初余额 年末余额 本期金额 上期金额 本年累计金额 本月金额 期末数 年初数 本年累计数 本月数'.split())
    headers = {}
    for row in range(1, 13):
        values = [str(cells.get((row, col), {}).get('text', '')).strip() for col in range(1, columns + 1)]
        if sum(re.sub(r'\s+', '', value) in known for value in values) >= 2:
            headers[row] = values
    original = {row: values[:] for row, values in headers.items()}
    # Only explicit source merge ranges establish a parent's column coverage.
    for merge in merges:
        if not re.fullmatch(r'[A-Z]+[0-9]+:[A-Z]+[0-9]+', merge):
            continue
        first, last = map(coordinate, merge.split(':'))
        top, left = first; bottom, right = last
        if top not in headers or not (1 <= left <= right <= columns) or bottom < top:
            continue
        value = original[top][left-1]
        if not value or any(str(cells.get((r, c), {}).get('text', '')).strip()
                            for r in range(top, min(bottom, 12)+1) for c in range(left, right+1)
                            if (r, c) != first):
            continue
        for r in headers:
            if top <= r <= bottom:
                for c in range(left-1, right):
                    headers[r][c] = value
    ordered = list(headers.values())
    directions = {'借方', '贷方', '借方金额', '贷方金额'}
    ambiguous = any(value in directions and not all(parent[col] for parent in ordered[:index])
                    for index, row in enumerate(ordered) if index for col, value in enumerate(row))
    if ambiguous:
        # Missing merge evidence: repeat the original multirow header, without
        # filling blank parent cells or changing the source grid.
        return [['序号'] + [column_name(c) for c in range(1, columns+1)]] + [[''] + row for row in original.values()]
    labels = [column_name(col) for col in range(1, columns + 1)]
    for col in range(columns):
        values = [row[col] for row in ordered if row[col]]
        if values:
            labels[col] += '\n' + '\n'.join(dict.fromkeys(values))
    return [['序号'] + labels]


def render(workbook, metadata, company="", hide=False, native=None, invoice=False):
    def plain(value):
        value = str(value)
        if hide and company:
            value = value.replace(company, "****公司")
        return value
    def clean(value):
        return html.escape(plain(value), quote=True)
    parts, length = [], 0
    def add(value):
        nonlocal length
        length += len(value.encode("utf-8"))
        if length > MAX_OUTPUT:
            raise ValueError("附件超过80MB支持范围，请缩小明细范围；本文件未截断展示")
        parts.append(value)
    count = 0
    for index, sheet in enumerate(workbook["sheets"]):
        meta = metadata.get(sheet["name"], {})
        presentation = sheet.get("presentation", {})
        cells = {(cell["row"], cell["column"]): cell for cell in sheet["cells"]}
        formula_cells = {(c["row"], c["column"]): c for c in presentation.get("formulas", [])}
        extra = {coordinate(ref): value for ref, value in meta.get("cells", {}).items()}
        rows, columns = sheet["lastRow"], sheet["lastColumn"]
        for row, col in set(formula_cells) | set(extra):
            rows, columns = max(rows, row), max(columns, col)
        if rows > 200000 or columns > 512 or rows * columns > 2000000:
            raise ValueError("工作表行列范围超过支持上限，本文件未截断展示")
        count += len(cells)
        add("<section class='source-sheet'><h2>" + clean(sheet["name"]) + "</h2>")
        header, selected = invoice_columns(cells) if invoice else (0, [])
        sheet_invoice = invoice and header > 0
        if not sheet_invoice:
            selected = list(range(1, columns + 1))
        header_rows = [list(INVOICE_COLUMNS)] if sheet_invoice else business_headers(cells, columns, meta.get('merges', []))
        native_rows = [] if native is not None else None
        if native is not None:
            native.append(dict(kind="heading", level=3, text=plain(sheet["name"]), anchor=""))
            native_rows.extend([[dict(text=plain(label), header=True) for label in labels] for labels in header_rows])
        add("<div class='source-table' tabindex='0' aria-label='工作表数据，可横向滚动'><table data-business-header='true'><thead>")
        for labels in header_rows:
            add('<tr>')
            for label in labels:
                add("<th scope='col'>" + clean(label) + "</th>")
            add('</tr>')
        add("</thead><tbody>")
        dates = {(c["row"], c["column"]): c["display"] for c in presentation.get("dates", [])}
        times = {(c["row"], c["column"]): c.get("time") for c in presentation.get("dates", [])}
        for row in range(1, rows + 1):
            if sheet_invoice and row == header:
                continue
            add("<tr>" + ("" if sheet_invoice else "<th scope='row'>" + str(row) + "</th>"))
            native_row = ([] if sheet_invoice else [dict(text=str(row), header=True)]) if native is not None else None
            for col in selected:
                key = row, col
                cell, details, formula = cells.get(key, {}), extra.get(key, {}), formula_cells.get(key, {})
                value = cell.get("text", cell.get("number", cell.get("boolean", "")))
                if isinstance(value, bool):
                    value = "TRUE" if value else "FALSE"
                # Exact OOXML numeric text avoids a second float conversion.
                if cell.get("type") == "number" and details.get("raw") is not None:
                    value = details["raw"]
                fmt = details.get("format", "")
                if key in dates:
                    value = dates[key]
                    # A pure-time format does not carry a calendar date.
                    if re.search(r"[hs]", fmt, re.I) and not re.search(r"[yd]", fmt, re.I) and not fmt.startswith("["):
                        if times.get(key):
                            value = times[key].removesuffix(".000")
                        elif " " in value:
                            value = value.split(" ", 1)[1].removesuffix(".000")
                if cell.get("type") == "number" and re.fullmatch(r"0{2,}", fmt) and str(value).isdigit():
                    value = str(value).zfill(len(fmt))
                expression = details.get("formula", formula.get("formula"))
                cached = details.get("cached", formula.get("cached", True))
                if expression is not None and not cached:
                    value = "公式无缓存值（未重算）"
                if native is not None:
                    native_cell = dict(text=plain(value))
                    # A cached empty formula is not an empty source cell. Keep
                    # this presentation guard without exposing its expression.
                    if expression is not None:
                        native_cell["mergeProtected"] = True
                    native_row.append(native_cell)
                add("<td" + (" data-cell='" + column_name(col) + str(row) + "'" if col is not None else "") + ">" + clean(value))
                add("</td>")
            if native is not None:
                native_rows.append(native_row)
            add("</tr>")
        add("</tbody></table></div></section>")
        if native is not None:
            native.append(dict(kind="table", rows=native_rows, sourceAppendix=True, repeatHeaderRows=len(header_rows)))
    return "".join(parts), count


class AppendixComponentError(Exception):
    pass


def run(request):
    parser_request = dict(schemaVersion=1, requestId=request["requestId"], path=request["path"], includePresentation=True)
    process = subprocess.run([request["parser"]], input=json.dumps(parser_request).encode("utf-8"), stdout=subprocess.PIPE,
                             stderr=subprocess.PIPE, timeout=90, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    if process.returncode or len(process.stdout) > 100 * 1024 * 1024:
        raise AppendixComponentError("附件读取组件失败或结果超过支持范围")
    try:
        response = json.loads(process.stdout)
    except (ValueError, UnicodeError) as error:
        raise AppendixComponentError("附件读取响应无效") from error
    if response.get("requestId") != request["requestId"] or response.get("status") not in ("ok", "error"):
        raise AppendixComponentError("附件读取响应无效")
    if response["status"] == "error":
        raise ValueError(response.get("error", {}).get("message", "附件读取响应无效"))
    metadata = xlsx_metadata(request["path"]) if request["path"].lower().endswith(".xlsx") else {}
    native = [] if request.get("includeNative", False) else None
    body, cells = render(response["workbook"], metadata, request.get("company", ""), request.get("hideCompany", False), native, request.get("invoiceProjection", False))
    result = dict(status="ok", html=body, sheets=len(response["workbook"]["sheets"]), cells=cells)
    if native is not None:
        result["nativeBlocks"] = native
    return result


if __name__ == "__main__":
    request = {}
    try:
        request = json.loads(sys.stdin.buffer.readline(1024 * 1024).decode("utf-8"))
        result = run(request)
    except Exception as error:
        source_error = isinstance(error, (ValueError, zipfile.BadZipFile))
        result = dict(status="error", failureKind="source" if source_error else "component",
                      message=str(error) if isinstance(error, (ValueError, AppendixComponentError)) else "附件无法完整读取，请检查文件或组件")
    result["requestId"] = request.get("requestId", "")
    sys.stdout.buffer.write((json.dumps(result, ensure_ascii=False) + "\n").encode("utf-8"))
    sys.exit(0 if result["status"] == "ok" else 1)
