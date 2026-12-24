"""Read-only presentation of every source sheet; never evaluates formulas."""
import html
import json
import re
import subprocess
import sys
import zipfile
import posixpath
import xml.etree.ElementTree as ET

class AppendixInputError(ValueError):
    """Only messages authored here may be shown to the user."""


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
    aliases = {"购方名称": "购买方名称", "购买方纳税人识别号": "购方识别号",
               "全面数字化电子发票号码": "数电发票号码", "发票日期": "开票日期",
               "不含税金额": "金额", "含税金额": "价税合计", "风险等级": "发票风险等级"}
    candidates = {}
    for (row, col), cell in cells.items():
        if row > 30:
            continue
        label = re.sub(r"[\s:：()（）_-]", "", str(cell.get("text", "")))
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
                raise AppendixInputError("工作表路径无效")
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
        raise AppendixInputError("单元格坐标无效")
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
        return visible(value, company, hide)
    def clean(value):
        return html.escape(plain(value), quote=True)
    parts, length = [], 0
    def add(value):
        nonlocal length
        length += len(value.encode("utf-8"))
        if length > MAX_OUTPUT:
            raise AppendixInputError("附件超过80MB支持范围，请缩小明细范围；本文件未截断展示")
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
            raise AppendixInputError("工作表行列范围超过支持上限，本文件未截断展示")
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


def visible(value, company, hide):
    """Use the same display rule for HTML, native Word and spreadsheet text."""
    value = str(value)
    if hide and company:
        value = value.replace(company, "****公司")
        def normalized(text):
            return re.sub(r'[\s()（）]', '', text).casefold()
        if normalized(value) and normalized(value) == normalized(company):
            return "****公司"
    return value


def invoice_preview(request):
    """Stream only the report's invoice columns. Never copy a user's workbook."""
    import hashlib
    import importlib.util
    from itertools import islice, chain
    from pathlib import Path
    # The executable is supplied by the installed application, not the workbook.
    module = Path(sys.executable).resolve().parents[2] / 'report-center-batch.py'
    spec = importlib.util.spec_from_file_location("checked_batch_reader", module)
    batch = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(batch)
    source = Path(request["path"])
    output = Path(request["detailPath"])
    if output.suffix.lower() != ".xlsx" or not output.is_absolute() or output.exists():
        raise AppendixComponentError("明细保存位置不可用，请重新生成。")
    # Only a bounded preview crosses Qt's JSON boundary.
    company = request.get("company", "")
    hide = request.get("hideCompany", False)
    native = [] if request.get("includeNative") else None
    fragments, counts = [], []
    ordinary_cells = 0
    limit = min(10, max(0, int(request.get("previewRows", 10))))
    created = False
    try:
        with batch.checked_invoice_rows(source, presentation=True) as sheets:
            from openpyxl import Workbook
            from openpyxl.cell import WriteOnlyCell
            book = Workbook(write_only=True)
            for index, (sheet_name, rows) in enumerate(sheets, 1):
                reader = rows()
                head = list(islice(reader, 30))
                cells = {(r, c): {"text": text} for r, row in enumerate(head, 1)
                         for c, text in enumerate(row, 1) if text}
                start, columns = invoice_columns(cells)
                if not start:
                    # Keep all non-invoice sheets in the report, including a
                    # financial sheet which happens to be in the same workbook.
                    plain = []
                    width = height = 0
                    for row_no, row in enumerate(chain(head, reader), 1):
                        if not any(row):
                            continue
                        height, width = row_no, max(width, len(row))
                        if ordinary_cells + (width+1)*(height+1) > 30000:
                            raise AppendixInputError("同一文件中的其他工作表过大，请将发票与财务资料分别导出后再添加。")
                        plain.extend(dict(row=row_no, column=n, text=v)
                                     for n, v in enumerate(row, 1) if v)
                    ordinary_cells += (width+1)*(height+1)
                    sheet = dict(name=sheet_name, lastRow=height, lastColumn=width, cells=plain)
                    fragments.append(render(dict(sheets=[sheet]), {}, company, hide, native)[0])
                    continue
                target = book.create_sheet("发票明细" + str(index))
                target.freeze_panes = "A2"
                for col in range(1, len(INVOICE_COLUMNS)+1):
                    target.column_dimensions[column_name(col)].width = 26 if col in (3, 4, 5, 6) else 15
                target.append(INVOICE_COLUMNS)
                sample = []
                count = 0
                for row in chain(head[start:], reader):
                    if not any(row):
                        continue
                    values = []
                    for pos in columns:
                        val = row[pos-1] if pos and pos <= len(row) else ""
                        val = visible(val, company, hide)
                        if len(val) > 32767:
                            raise AppendixInputError("发票单元格内容过长，请核对后再生成。")
                        values.append(val)
                    if not any(values):
                        continue
                    count += 1
                    if count >= 1048576:
                        raise AppendixInputError("单张发票表超过 Excel 容量，请分表后再导入。")
                    if len(sample) < limit:
                        sample.append(values)
                    # Explicit string cells preserve leading zeroes and ensure
                    # text such as '=...' cannot be interpreted as a formula.
                    data = []
                    for column, value in enumerate(values):
                        # Excel supports 15 significant decimal digits. Only safe
                        # monetary values are numeric. Other cells stay literal.
                        if (column in (7,8,9) and re.fullmatch(r'-?\d+(?:\.\d+)?', value)
                                and len(value.replace('-', '').replace('.', '')) <= 15):
                            cell = WriteOnlyCell(target, value=float(value))
                        else:
                            cell = WriteOnlyCell(target, value=value)
                            cell.data_type = "s"
                        data.append(cell)
                    target.append(data)
                    if count % 5000 == 0 and request.get("progress"):
                        print(json.dumps({"progress":count, "requestId":request["requestId"]}), flush=True)
                counts.append(count)
                limit -= len(sample)
                label = "发票明细%d，共 %d 行，预览 %d 行" % (index, count, len(sample))
                fragments.append("<h2>" + label + "</h2>")
                if native is not None:
                    native.append(dict(kind="heading", level=3, text=label, anchor=""))
                if sample:
                    table = [list(INVOICE_COLUMNS)] + sample
                    fragments.append("<div class='source-table'><table data-business-header='true'><thead><tr>"
                                    + "".join("<th>"+html.escape(t)+"</th>" for t in INVOICE_COLUMNS)
                                    + "</tr></thead><tbody>")
                    for record in sample:
                        fragments.append("<tr>" + "".join("<td>"+html.escape(t)+"</td>" for t in record)+"</tr>")
                    fragments.append("</tbody></table></div>")
                    if native is not None:
                        native.append(dict(kind="table", sourceAppendix=True, repeatHeaderRows=1,
                                           rows=[[dict(text=v, header=(r==0)) for v in row]
                                                 for r, row in enumerate(table)]))
            if not sum(counts):
                raise AppendixInputError("未找到可展示的发票明细，请核对表头和内容。")
            with output.open("xb") as dest:
                created = True
                book.save(dest)
            book.close()
        with zipfile.ZipFile(output) as check:
            if check.testzip() or len([p for p in check.namelist() if p.startswith("xl/worksheets/sheet")]) != len(counts):
                raise AppendixComponentError("明细文件校验失败，请重新生成。")
        digest = hashlib.sha256()
        with output.open("rb") as stream:
            for piece in iter(lambda: stream.read(1024*1024), b""):
                digest.update(piece)
        result = dict(status="ok", html="".join(fragments), detailRows=sum(counts),
                      detailSha256=digest.hexdigest(), sheets=len(counts), cells=ordinary_cells)
        if native is not None:
            result["nativeBlocks"] = native
        return result
    except BaseException as exc:
        if created:
            output.unlink(missing_ok=True)
        if isinstance(exc, batch.ImportFailure):
            raise AppendixInputError(str(exc)) from None
        if isinstance(exc, AppendixInputError):
            raise
        raise AppendixComponentError("发票明细生成失败，请检查资料和可用磁盘空间。") from None


def run(request):
    if request.get("invoiceProjection") and request.get("largeInvoice"):
        return invoice_preview(request)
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
        raise AppendixInputError("附件无法读取，请在 Excel 或 WPS 中检查并另存后再导入。")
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
                      message=str(error) if isinstance(error, (AppendixInputError, AppendixComponentError)) else "附件无法完整读取，请检查文件后重试。")
    result["requestId"] = request.get("requestId", "")
    sys.stdout.buffer.write((json.dumps(result, ensure_ascii=False) + "\n").encode("utf-8"))
    sys.exit(0 if result["status"] == "ok" else 1)
