"""Isolated invoice turnover export. Only the final workbook leaves staging."""
from contextlib import closing, contextmanager
from itertools import islice
import importlib.util
import json
import math
from pathlib import Path
import re
import sqlite3
import subprocess
import sys
import uuid
from xml.etree import ElementTree as ET
from xml.sax.saxutils import escape
import zipfile


class ExportError(ValueError):
    """Only controlled messages may cross the worker boundary."""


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
SUMMARY_LABELS = {"合计", "小计", "总计", "本页合计", "本页小计", "本月合计", "价税合计"}


def normal(text):
    return re.sub(r"[\s:：()（）_-]", "", text).lower()


def cell_text(cell):
    kind = cell.get("type")
    if kind == "number":
        return format(cell["number"], ".15g")
    if kind == "boolean":
        return "TRUE" if cell["boolean"] else "FALSE"
    return cell.get("text", "")



ALIASES = {normal(alias): field for field, names in FIELDS.items() for alias in names}
MAX_GROUPS = 1048576 - 4  # Four rows of headings in one Excel worksheet.


def header(title, rows):
    best = None
    for index, row in enumerate(islice(rows, 30), 1):
        columns = {}
        for pos, text in enumerate(row):
            key = ALIASES.get(normal(text))
            if key:
                columns.setdefault(key, pos)
        score = len(columns) + (3 if "信息汇总" in title else 0)
        if {"number", "date", "amount", "name"} <= columns.keys() and score >= 8:
            if best is None or score > best[0]:
                best = score, index, columns
    return best


def summary_label(value):
    return "计" in value and "".join(value.split()).rstrip(":：") in SUMMARY_LABELS


def details(choice, progress):
    _, start, columns, source = choice
    with closing(source()) as rows:
        for index, cells in enumerate(islice(rows, start, None), 1):
            if index % 2000 == 0:
                progress("read", index)
            record = {key: cells[pos].strip() if pos < len(cells) else "" for key, pos in columns.items()}
            if any(summary_label(record.get(k, "")) for k in ("name", "buyer", "seller")):
                continue
            if not record.get("name"):
                # A merged subtotal may start in the sequence or invoice column.
                first = next((cell for cell in cells if cell.strip()), "")
                if summary_label(first) or summary_label(record.get("number", "")):
                    continue
                if not any(record.get(k) for k in ("number", "buyer", "seller")):
                    if any(number(record.get(k, "")) for k in ("quantity", "amount", "total")):
                        raise ExportError(f"第 {start + index} 行有数量或金额，找不到对应商品。请核对并补全商品名称后再生成。")
                    continue
            record["_source_row"] = start + index
            yield record


def records(sheets, progress):
    # One upload slot represents one detail table. Never silently discard a
    # second populated month or add a duplicate summary to the same amounts.
    candidates = []
    for title, source in sheets:
        with closing(source()) as rows:
            choice = header(title, rows)
        if choice:
            candidates.append((*choice, source))
    if not candidates:
        raise ExportError("未找到发票明细表。请使用全量发票查询导出的明细，检查前 30 行内是否有发票号码、开票日期、商品名称及金额等表头。")
    if len(candidates) > 1:
        populated = []
        for choice in candidates:
            with closing(details(choice, progress)) as stream:
                if next(stream, None) is not None:
                    populated.append(choice)
                    if len(populated) > 1:
                        raise ExportError("发现多张有数据的商品明细表。请核对是否重复，将需要分析的明细整理到同一工作表后再生成。")
        candidates = populated
    if candidates:
        with closing(details(candidates[0], progress)) as stream:
            first = next(stream, None)
            if first is not None:
                yield first
                yield from stream
                return
    raise ExportError("未读取到有效发票明细，请检查明细工作表是否只有表头或合计行。")


def native_rows(sheet):
    # Native cell arrays need not be ordered. Keep the old sparse semantics.
    by_row = {}
    for cell in sheet["cells"]:
        by_row.setdefault(cell["row"], {})[cell["column"]] = cell_text(cell)
    for row in range(1, sheet["lastRow"] + 1):
        cells = by_row.get(row, {})
        yield [cells.get(i, "") for i in range(1, max(cells, default=0) + 1)]


def native_workbook(path, parser):
    identity = str(uuid.uuid4())
    request = dict(schemaVersion=1, requestId=identity, path=str(path))
    try:
        proc = subprocess.run([parser], input=(json.dumps(request) + "\n").encode(),
                              stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, timeout=30,
                              creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    except subprocess.TimeoutExpired:
        return None  # Retry with the row reader, never discard part of a table.
    except OSError:
        raise ExportError("Excel 读取组件无法启动，请检查软件安装是否完整。") from None
    try:
        result = json.loads(proc.stdout.decode("utf-8-sig"))
    except (UnicodeError, json.JSONDecodeError):
        raise ExportError("Excel 读取组件未正常返回结果，请重新导出发票明细后重试。") from None
    if result.get("schemaVersion") != 1 or result.get("requestId") != identity:
        raise ExportError("Excel 读取结果不匹配，请重新选择文件。")
    if result.get("status") == "error" and result.get("error", {}).get("code") == "RESOURCE_LIMIT":
        return None
    if proc.returncode or result.get("status") != "ok":
        raise ExportError("Excel 读取失败。请确认文件完整、未加密，并使用导出的 XLS 或 XLSX 明细表。")
    return result["workbook"]


def quiet(stage, count):
    pass


def read_invoices(path, parser, progress=quiet):
    if not path:
        return
    path = Path(path).resolve()
    if not path.is_file():
        raise ExportError("找不到所选发票文件，请重新选择。")
    progress("read", 0)
    workbook = native_workbook(path, parser)
    if workbook is not None:
        yield from records([(s["name"], lambda s=s: native_rows(s)) for s in workbook["sheets"]], progress)
        return
    # Only load a packaged sibling, never code from the invoice directory.
    reader = Path(__file__).resolve().with_name("report-center-batch.py")
    if not reader.is_file():
        raise ExportError("缺少大表读取组件，请使用完整安装包。")
    spec = importlib.util.spec_from_file_location("invoice_reader", reader)
    batch = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(batch)
    progress("read", 0)
    try:
        with batch.checked_invoice_rows(path) as sheets:
            yield from records(sheets, progress)
    except batch.ImportFailure as exc:
        # checked_invoice_rows uses fixed messages without workbook content.
        raise ExportError(str(exc)) from None
    except (zipfile.BadZipFile, ET.ParseError):
        raise ExportError("发票文件不完整，请重新导出后重试。") from None


def number(text):
    text = text.strip()
    if not text:
        return 0.0
    negative = text.startswith(("(", "（")) and text.endswith((")", "）"))
    if negative:
        text = text[1:-1]
    try:
        text = text.strip().replace("，", ",")
        if "," in text and not re.fullmatch(r"[+-]?\d{1,3}(?:,\d{3})+(?:\.\d+)?", text):
            raise ValueError
        if "_" in text:
            raise ValueError
        value = float(text.replace(",", ""))
    except ValueError:
        raise ExportError("发票数量或金额含有无法识别的内容，请检查明细中的数量、金额和价税合计。") from None
    if not math.isfinite(value):
        raise ExportError("明细包含无效数值，请检查数量、金额和价税合计。")
    return -abs(value) if negative else value


class Subject:
    """Use the same identity rule as InvoiceImportController::SubjectProblem."""
    def __init__(self):
        self.tax_id = ""
        self.identified = set()
        self.unidentified = set()

    def add(self, record, party):
        def normalized(field):
            return re.sub(r"[\s()（）]", "", record.get(field, "")).lower()
        tax_id = normalized(party + "Id")
        name = normalized(party)
        if tax_id:
            if self.tax_id and self.tax_id != tax_id:
                raise ExportError("进销项文件所属企业不一致，请核对进项购方与销项销方，每次只导入一家企业的资料。")
            self.tax_id = tax_id
            if name:
                self.identified.add(name)
        elif name:
            self.unidentified.add(name)

    def verify(self):
        if (self.unidentified - self.identified if self.tax_id else len(self.unidentified) > 1):
            raise ExportError("部分税号缺失且企业名称不一致，请核对进项购方与销项销方。")


def aggregate(db, rows, side, dimensions, progress, subject):
    party = "buyer" if side == "p" else "seller"
    qty, amount, total, missing = (side + suffix for suffix in ("q", "a", "t", "missing"))
    # The only identifiers here are fixed internal column names.
    # Keep the first missing source row separately from the sum of known
    # totals. An explicit zero is a known amount, not a missing value.
    sql = (f"INSERT INTO goods(name,spec,unit,price,{qty},{amount},{total},{missing}) VALUES(?,?,?,?,?,?,?,?) "
           "ON CONFLICT(name,spec,unit,price) DO UPDATE SET "
           f"{qty}=coalesce({qty},0)+excluded.{qty}, "
           f"{amount}=coalesce({amount},0)+excluded.{amount}, "
           f"{total}=coalesce({total}+excluded.{total},{total},excluded.{total}), "
           f"{missing}=coalesce({missing},excluded.{missing})")
    def bindings():
        for index, record in enumerate(rows, 1):
            subject.add(record, party)
            if "amount" in record and not record["amount"].strip():
                raise ExportError("发票明细中金额为空，请补全金额后重试。")
            key = tuple(record.get(f, "") if enabled else "" for f, enabled in zip(KEYS, dimensions))
            value = record.get("total", "").strip()
            yield key + (number(record.get("quantity", "")), number(record.get("amount", "")),
                         number(value) if value else None, None if value else record.get("_source_row", index))
            if index % 10000 == 0:
                progress("group", index)
    db.executemany(sql, bindings())
    incomplete = db.execute(f"SELECT min({missing}) FROM goods WHERE {total} IS NOT NULL").fetchone()[0]
    if incomplete is not None:
        label = "进项" if side == "p" else "销项"
        raise ExportError(f"{label}明细第 {incomplete} 行缺少价税合计，同一商品的其他行已填写。请核对并补齐后再生成。")


def formatted(values):
    if values[0] is None:
        return [None] * 3
    if not all(math.isfinite(v) for v in values if v is not None):
        raise ExportError("商品分组的合计数值超出范围，请核对数量和金额。")
    return [None if value is None else ("%.2f" % value).rstrip("0").rstrip(".") for value in values]


@contextmanager
def grouped(purchases, sales, dimensions, purchase_only, sales_only, progress=quiet):
    if len(dimensions) != 4 or not all(type(x) is bool for x in dimensions) or not any(dimensions):
        raise ExportError("请至少选择一个商品区分条件")
    # An unnamed private SQLite file is deleted on close. Keep memory proportional
    # to the page cache, not the total number of invoice rows or distinct goods.
    with closing(sqlite3.connect("")) as db:
        db.execute("PRAGMA cache_size=-16384")
        db.execute("""CREATE TABLE goods(name TEXT,spec TEXT,unit TEXT,price TEXT,
                    pq REAL,pa REAL,pt REAL,sq REAL,sa REAL,st REAL,
                    pmissing INTEGER,smissing INTEGER,
                    PRIMARY KEY(name,spec,unit,price)) WITHOUT ROWID""")
        subject = Subject()
        aggregate(db, purchases, "p", dimensions, progress, subject)
        aggregate(db, sales, "s", dimensions, progress, subject)
        subject.verify()
        filters = ["pq IS NOT NULL" + ("" if purchase_only else " AND sq IS NOT NULL")]
        if sales_only:
            filters.append("pq IS NULL")
        total = sum(db.execute("SELECT count(*) FROM goods WHERE " + clause).fetchone()[0] for clause in filters)
        def output():
            for clause in filters:
                query = "SELECT * FROM goods WHERE " + clause + " ORDER BY name,spec,unit,price"
                for row in db.execute(query):
                    yield (list(row[:4]) + [None] * 3 + formatted(row[4:7])
                           + formatted(row[7:10]) + [None] * 3)
        yield total, output()


def grouped_rows(purchases, sales, dimensions, purchase_only, sales_only):
    # Compatibility for report-center HTML callers and equality tests.
    with grouped(purchases, sales, dimensions, purchase_only, sales_only) as (_, rows):
        return list(rows)


def write_sheet(stream, original, rows, count, progress):
    # Keep the supplied header, merged cells and footer byte for byte. Read styles
    # from the untouched template only. No output row is a source for another.
    before, body = original.split(b"<sheetData>", 1)
    body, after = body.split(b"</sheetData>", 1)
    raw = re.findall(rb"<row\b[^>]*>.*?</row>", body, re.S)
    if len(raw) < 5 or b'<dimension ref="A1:P' not in before:
        raise ExportError("商品周转模板结构异常，请检查安装文件。")
    end = max(len(raw), 4 + count)
    before = re.sub(rb'(<dimension ref="A1:P)\d+"', lambda m: m[1] + str(end).encode() + b'"', before)
    stream.write(before + b"<sheetData>" + b"".join(raw[:4]))
    layouts = {}
    written = 0
    for i, values in enumerate(rows, 5):
        src = i if i <= len(raw) else 5
        if src not in layouts:
            prototype = ET.fromstring(raw[src-1])
            styles = tuple(cell.get("s", "0") for cell in prototype)
            if (int(prototype.get("r")) != src or len(styles) != 16 or
                    not all(s.isdigit() for s in styles) or
                    any(cell.get("r") != chr(65+j)+str(src) for j,cell in enumerate(prototype))):
                raise ExportError("商品周转模板单元格异常，请检查安装文件。")
            opening = raw[src-1].split(b">", 1)[0].decode("utf-8") + ">"
            layouts[src] = opening, styles
        opening, styles = layouts[src]
        parts = [opening.replace('r="%d"' % src, 'r="%d"' % i, 1)]
        for j, value in enumerate(values):
            cell = f'<c r="{chr(65+j)}{i}" s="{styles[j]}"'
            if value is None:
                parts.append(cell + "/>")
            else:
                parts.append(cell + ' t="inlineStr"><is><t xml:space="preserve">' +
                             escape(value) + "</t></is></c>")
        parts.append("</row>")
        stream.write("".join(parts).encode("utf-8"))
        written += 1
        if written % 2000 == 0:
            progress("write", written)
    if written != count:
        raise ExportError("商品汇总行数核对失败，未保存文件。")
    stream.write(b"".join(raw[4+count:]) + b"</sheetData>" + after)


def fill_template(template, output, rows, count=None, progress=quiet):
    if count is None:
        count = len(rows)
    if count > MAX_GROUPS:
        raise ExportError("商品分组超过 Excel 单表容量，请按商品或期间拆分后生成。")
    member = "xl/worksheets/sheet1.xml"
    created = False
    progress("write", 0)
    try:
        with zipfile.ZipFile(template) as archive, open(output, "xb") as stream:
            created = True
            with zipfile.ZipFile(stream, "w") as target:
                for info in archive.infolist():
                    content = archive.read(info)
                    if info.filename == member:
                        with target.open(info, "w", force_zip64=True) as sheet:
                            write_sheet(sheet, content, rows, count, progress)
                    else:
                        target.writestr(info, content)
        with zipfile.ZipFile(output) as published:
            if member not in published.namelist() or published.testzip():
                raise ExportError("商品周转文件校验失败，请检查可用磁盘空间后重试。")
    except BaseException:
        if created:
            Path(output).unlink(missing_ok=True)
        raise
    return [member]


def emit(data):
    sys.stdout.buffer.write((json.dumps(data, ensure_ascii=False) + "\n").encode("utf-8"))
    sys.stdout.buffer.flush()


def run(request):
    files = request["files"]
    if len(files) != 2 or not any(files):
        raise ExportError("请至少选择一侧进销项文件")

    def progress(stage, rows):
        if request.get("progress") is True:
            emit(dict(requestId=request["requestId"], status="progress", stage=stage, rows=rows))

    def side(index):
        try:
            yield from read_invoices(files[index], request["parser"], progress)
        except ExportError as error:
            raise ExportError(("进项文件" if index == 0 else "销项文件") + "：" + str(error)) from None

    with grouped(side(0), side(1), request["dimensions"], request["purchaseOnly"],
                 request["salesOnly"], progress) as (count, rows):
        if not count:
            raise ExportError("当前条件下没有可展示的商品。请检查单价、规格等区分条件，或勾选展示仅有进项或销项的商品。")
        changed = fill_template(request["template"], request["output"], rows, count, progress)
    return dict(status="ok", rows=count, changedMembers=changed)


if __name__ == "__main__":
    request = {}
    try:
        request = json.loads(sys.stdin.buffer.readline(1024 * 1024).decode("utf-8"))
        result = run(request)
    except Exception as error:
        # Never echo raw parser errors, customer data, paths or SQL.
        message = "商品周转导出失败，请检查文件或重试。"
        if isinstance(error, ExportError):
            message = str(error)
        elif isinstance(error, PermissionError):
            message = "文件无法访问，请关闭占用程序并检查读写权限。"
        elif isinstance(error, FileExistsError):
            message = "目标文件已存在，请使用新文件名。"
        elif isinstance(error, (sqlite3.OperationalError, OSError, MemoryError)):
            message = "无法完成商品周转处理，请检查可用磁盘空间、临时目录和内存后重试。"
        elif isinstance(error, ImportError):
            message = "缺少大表读取组件，请检查安装是否完整。"
        result = dict(status="error", message=message)
    result["requestId"] = request.get("requestId", "")
    emit(result)
    sys.exit(0 if result["status"] == "ok" else 1)
