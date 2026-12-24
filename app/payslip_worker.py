"""Private, offline payslip workbook adapter. No network or payroll calculation."""
import base64
import datetime as dt
import hashlib
import io
import json
import math
import re
import sys
import subprocess
import zipfile
from pathlib import Path
from xml.etree import ElementTree as ET

class PayslipInputError(ValueError):
    """Only this worker's own validation messages are safe to show."""


MAX_FILE = 20 * 1024 * 1024
MAX_ROWS = 1000
MAX_COLS = 200


def digest(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def display(value, fmt='General'):
    if value is None:
        return ''
    if isinstance(value, (dt.datetime, dt.date)):
        return value.strftime('%Y-%m-%d %H:%M:%S' if isinstance(value, dt.datetime) and value.time() != dt.time() else '%Y-%m-%d')
    if isinstance(value, bool):
        return 'TRUE' if value else 'FALSE'
    if isinstance(value, (float, int)):
        if not math.isfinite(value):
            raise PayslipInputError('单元格含非有限数值。')
        if ';' in fmt:
            raise PayslipInputError('存在分段数字格式，请先转为普通数字格式或文本后导入。')
        if re.fullmatch(r'0+', fmt):
            if value == int(value):
                return ('-' if value < 0 else '') + str(abs(int(value))).zfill(len(fmt))
            return str(value)
        m = re.fullmatch(r'(?:#,##)?0(?:\.(0+))?(%)?', fmt)
        if m:
            n = value * (100 if m[2] else 1)
            return format(n, (',' if ',' in fmt else '') + '.' + str(len(m[1] or '')) + 'f') + ('%' if m[2] else '')
        if fmt not in ('General', '@'):
            raise PayslipInputError('存在不支持的数字显示格式，请将该列转换为文本或普通数字格式后重试。')
        return str(int(value)) if value == int(value) else str(value)
    return str(value)


def simple_xlsx_extent(archive):
    """Classify before using the frozen Rust parser, which omits Excel display metadata."""
    ns = '{http://schemas.openxmlformats.org/spreadsheetml/2006/main}'
    names = archive.namelist()
    sheets = [n for n in names if re.fullmatch(r'xl/worksheets/[^/]+\.xml', n)]
    if len(sheets) != 1 or 'xl/styles.xml' not in names:
        return None
    workbook = ET.fromstring(archive.read('xl/workbook.xml'))
    workbook_sheets = workbook.findall(ns+'sheets/'+ns+'sheet')
    if len(workbook_sheets) != 1 or workbook_sheets[0].get('state','visible') != 'visible':
        return None
    default_style = ET.fromstring(archive.read('xl/styles.xml')).find(ns+'cellXfs/'+ns+'xf')
    if default_style is None or default_style.get('numFmtId', '0') != '0':
        return None
    xml = archive.read(sheets[0])
    # Keep the reference reader for formats, formulas, errors, hidden rows,
    # merges, large integers that cannot round-trip through f64, rich strings,
    # non-UTF8 or namespace-qualified producer dialects.
    complex_tokens = (b'\0', b'xmlns:', b'<!', b'<?', b'\n', b'\r', b'\t',
                      b' =', b'= ', b' s=', b' hidden=', b'<mergeCell', b'<f>', b'<f ', b'<f/',
                      b'<r>', b'<r ', b't="e"', b't="d"', b"t='", b'_x')
    if any(token in xml for token in complex_tokens):
        return None
    if 'xl/sharedStrings.xml' in names:
        text = archive.read('xl/sharedStrings.xml')
        if b'<r>' in text or b'xmlns:' in text or b'_x' in text:
            return None
    extent = re.search(rb'<dimension\s+ref="(?:A1:)?([A-Z]+)([1-9][0-9]*)"\s*/>', xml)
    if not extent:
        return None
    column = 0
    for letter in extent[1]:
        column = column*26 + letter-64
    return int(extent[2]), column


def simple_xlsx(path, parser, archive):
    if not parser or not Path(parser).is_file():
        return None
    request = json.dumps({'schemaVersion':1, 'requestId':'payslip', 'path':str(path.resolve()),
                          'payslipRows':True}).encode()
    try:
        # Let the native parser read while checking independent display metadata.
        # A complex document is sent to the original reader without waiting for
        # irrelevant native work to finish.
        with subprocess.Popen([str(parser)], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                stderr=subprocess.DEVNULL, creationflags=subprocess.CREATE_NO_WINDOW if sys.platform=='win32' else 0) as child:
            try:
                child.stdin.write(request)
                child.stdin.close()
                child.stdin = None
                extent = simple_xlsx_extent(archive)
                if not extent or extent[0] > MAX_ROWS+1 or extent[1] > MAX_COLS:
                    return None
                output, _ = child.communicate(timeout=30)
                if child.returncode:
                    return None
            finally:
                if child.poll() is None:
                    child.kill()
                    child.communicate()
        answer = json.loads(output)
        if answer.get('status')!='ok':
            return None
        sheets = answer['workbook']['sheets']
        if len(sheets)!=1 or (sheets[0]['lastRow'], sheets[0]['lastColumn']) != extent:
            return None
        sheet = sheets[0]
        rows = sheet.get('payslipRows')
        if rows is None:
            rows = [[None]*extent[1] for _ in range(extent[0])]
            for cell in sheet['cells']:
                kind = cell['type']
                ri, ci = cell['row'], cell['column']
                if (kind not in ('text', 'number', 'boolean') or type(ri) is not int or type(ci) is not int
                        or not (1 <= ri <= extent[0] and 1 <= ci <= extent[1])):
                    return None
                rows[ri-1][ci-1] = cell[kind]
        if not isinstance(rows, list) or len(rows) != extent[0] or any(
                not isinstance(row, list) or len(row) != extent[1] for row in rows):
            return None
        for row in rows:
            for column, value in enumerate(row):
                if value is None:
                    row[column] = ''
                elif isinstance(value, str):
                    if len(value) > 4096:
                        raise PayslipInputError('单元格文字超过4096字，请缩短后导入。')
                elif isinstance(value, bool):
                    row[column] = 'TRUE' if value else 'FALSE'
                elif isinstance(value, (float, int)) and -1e15 < value < 1e15:
                    integer = int(value)
                    row[column] = str(integer) if value == integer else str(value)
                else:
                    return None
    except (OSError, subprocess.TimeoutExpired, KeyError, IndexError, json.JSONDecodeError):
        return None
    if not any(any(row) for row in rows):
        raise PayslipInputError('没有包含工资数据的工作表。')
    headers = [text.strip() for text in rows[0]]
    if not all(headers):
        raise PayslipInputError('首行含空标题或错误，请先补齐标题。')
    return [{'name':sheet['name'], 'headers':headers, 'rows':[
        {'sourceRow':i, 'values':row, 'error':''} for i,row in enumerate(rows[1:],2) if any(row)]}]


def read_book(path, parser=None):
    path = Path(path)
    if path.suffix.lower() not in ('.xls', '.xlsx') or not path.is_file() or path.stat().st_size > MAX_FILE:
        raise PayslipInputError('请选择 20 MB 以内的 Excel 工资表（XLS 或 XLSX）。')
    original_digest = digest(path)
    sheets = []
    if path.suffix.lower() == '.xlsx':
        with zipfile.ZipFile(path) as z:
            if sum(i.file_size for i in z.infolist()) > 100 * 1024 * 1024 or len(z.infolist()) > 5000:
                raise PayslipInputError('工作簿解压尺寸超过上限。')
            if any(n.startswith('xl/externalLinks/') or 'vbaProject' in n for n in z.namelist()):
                raise PayslipInputError('请先移除工作簿外部链接或宏，再导入工资表。')
            simple = simple_xlsx(path, parser, z)
        if simple is not None:
            if digest(path) != original_digest:
                raise PayslipInputError('读取期间来源工资表已变化，请重新导入。')
            return {'path': str(path.resolve()), 'sha256': original_digest, 'sheets': simple}
        import openpyxl
        values = None
        formulas = openpyxl.load_workbook(path, data_only=False, keep_links=False)
        try:
            for source in formulas:
                if source.sheet_state != 'visible':
                    continue
                if source.max_row > MAX_ROWS + 1 or source.max_column > MAX_COLS:
                    raise PayslipInputError('每张工资表最多1000人、200列，请移除多余格式行列。')
                if source.merged_cells.ranges:
                    raise PayslipInputError('工资表含合并单元格，请整理为首行标题、一行一人后导入。')
                rows = []
                cached_sheet = None
                for row in source:
                    cells = []
                    for cell in row:
                        cached = cell
                        if cell.data_type == 'f':
                            if values is None:
                                values = openpyxl.load_workbook(path, data_only=True, keep_links=False)
                            if cached_sheet is None:
                                cached_sheet = values[source.title]
                            cached = cached_sheet.cell(cell.row, cell.column)
                        value = cached.value
                        error = '单元格错误或公式缺少缓存，请重新计算后保存' if cell.data_type == 'e' or cached.data_type == 'e' or (cell.data_type == 'f' and value is None) else ''
                        try:
                            label = display(value, cell.number_format)
                        except PayslipInputError as e:
                            label = str(value or '')
                            error = str(e)
                        cells.append({'text': label, 'error': error or ''})
                    rows.append([] if source.row_dimensions[row[0].row].hidden and row[0].row != 1 else cells)
                sheets.append({'name': source.title, 'cells': rows})
        finally:
            if values is not None:
                values.close()
            formulas.close()
    else:
        import xlrd
        if not parser or not Path(parser).is_file():
            raise PayslipInputError('XLS公式检查组件缺失，请使用完整运行包。')
        parsed = subprocess.run([str(parser)], input=json.dumps({'schemaVersion': 1, 'requestId': 'payslip',
                                'path': str(path.resolve()), 'includePresentation': True}).encode(),
                                capture_output=True, timeout=30)
        metadata = json.loads(parsed.stdout)
        if parsed.returncode or metadata.get('status') != 'ok':
            raise PayslipInputError('XLS公式检查失败，请重新保存工资表后导入。')
        formula_errors = {}
        for item in metadata['workbook']['sheets']:
            if 'presentation' not in item:
                raise PayslipInputError('XLS公式检查组件版本不支持，请使用完整运行包。')
            for formula in item['presentation'].get('formulas', []):
                if '[' in formula['formula'] or not formula['cached']:
                    formula_errors[(item['name'], formula['row'], formula['column'])] = True
        book = xlrd.open_workbook(path, formatting_info=True)
        try:
            for source in book.sheets():
                if source.visibility != 0:
                    continue
                if source.nrows > MAX_ROWS + 1 or source.ncols > MAX_COLS or source.merged_cells:
                    raise PayslipInputError('工资表须首行标题、一行一人，最多1000人、200列，不含合并单元格。')
                rows = []
                for row in range(source.nrows):
                    cells = []
                    for col in range(source.ncols):
                        cell = source.cell(row, col)
                        value = cell.value
                        if cell.ctype == xlrd.XL_CELL_DATE:
                            value = xlrd.xldate.xldate_as_datetime(value, book.datemode)
                        fmt = book.format_map[book.xf_list[cell.xf_index].format_key].format_str
                        try:
                            label = display(value, fmt)
                            error = '单元格错误、外链或公式缺少缓存' if cell.ctype == xlrd.XL_CELL_ERROR or (source.name, row+1, col+1) in formula_errors else ''
                        except PayslipInputError as e:
                            label, error = str(value), str(e)
                        cells.append({'text': label, 'error': error})
                    hidden = source.rowinfo_map.get(row)
                    rows.append([] if hidden and hidden.hidden and row != 0 else cells)
                sheets.append({'name': source.name, 'cells': rows})
        finally:
            book.release_resources()
    if not sheets:
        raise PayslipInputError('没有可读取的可见工作表。')
    sheets = [sheet for sheet in sheets if any(c['text'] or c['error'] for row in sheet['cells'] for c in row)]
    if not sheets:
        raise PayslipInputError('没有包含工资数据的工作表。')
    for sheet in sheets:
        cells = sheet.pop('cells')
        if not cells or not cells[0]:
            raise PayslipInputError('工作表为空，首行须为标题。')
        if any(len(c['text']) > 4096 for row in cells for c in row):
            raise PayslipInputError('单元格文字超过4096字，请缩短后导入。')
        sheet['headers'] = [c['text'].strip() for c in cells[0]]
        if any(not x for x in sheet['headers']) or any(c['error'] for c in cells[0]):
            raise PayslipInputError('首行含空标题或错误，请先补齐标题。')
        sheet['rows'] = [{'sourceRow': i + 2, 'values': [c['text'] for c in row],
                          'error': '；'.join(sorted(set(c['error'] for c in row if c['error'])))}
                         for i, row in enumerate(cells[1:]) if any(c['text'] or c['error'] for c in row)]
    if digest(path) != original_digest:
        raise PayslipInputError('读取期间来源工资表已变化，请重新导入。')
    return {'path': str(path.resolve()), 'sha256': original_digest, 'sheets': sheets}


def email_valid(value):
    return len(value) <= 254 and bool(re.fullmatch(r'[A-Za-z0-9!#$%&\x27*+/=?^_`{|}~-]+(?:\.[A-Za-z0-9!#$%&\x27*+/=?^_`{|}~-]+)*@(?:[A-Za-z0-9](?:[A-Za-z0-9-]{0,61}[A-Za-z0-9])?\.)+[A-Za-z]{2,63}', value))


def normalize_mail(value):
    return str(value).replace('\r\n', '\n').replace('\r', '\n')


def mail_controls(value, single_line):
    import unicodedata
    return any((unicodedata.category(c) in ('Cc', 'Zl', 'Zp') if single_line
                else (ord(c) < 32 and c not in '\n\t') or ord(c) == 127) for c in value)


def attachment_filename(company, month, name, source_row):
    # Bound the complete final name, including the unique row suffix. Trim both
    # long identity parts so a Chinese company cannot hide the employee name.
    clean = lambda value: re.sub(r'[<>:"/\\|?*\x00-\x1f\x7f-\x9f]', '_', value)
    parts = [clean(company), clean(name)]
    def joined():
        return '%s_%s_工资条_%s_%d.xlsx' % (parts[0], month, parts[1], source_row)
    while len(joined()) > 160 or len(joined().encode('utf8')) > 240:
        index = 0 if len(parts[0].encode('utf8')) >= len(parts[1].encode('utf8')) else 1
        parts[index] = parts[index][:-1]
    return joined()


def expand_mail(template, mapping, maximum, label, single_line=False):
    template = normalize_mail(template)
    if not template.strip():
        raise PayslipInputError(label + '不能为空。')
    if len(template) > maximum:
        raise PayslipInputError(label + '模板超出%d字。' % (len(template) - maximum))
    if single_line and '\n' in template:
        raise PayslipInputError('邮件标题不能换行。')
    if mail_controls(template, single_line):
        raise PayslipInputError(label + '不能包含控制字符。')
    tokens = re.compile(r'\{([^{}]*)\}|（(\w+)）|\((\w+)\)')
    remainder = tokens.sub('', template)
    if '{' in remainder or '}' in remainder or re.search(r'[（(](?:姓名|工资所属月份|公司名称)', remainder):
        raise PayslipInputError('变量括号不完整，请使用插入变量。')
    def replace(match):
        key = next(g for g in match.groups() if g is not None)
        if key not in mapping:
            raise PayslipInputError('存在未知变量，请使用插入变量重新选择。')
        return mapping[key]
    result = tokens.sub(replace, template)
    if single_line and ('\n' in result or '\r' in result):
        raise PayslipInputError('邮件标题替换后不能包含换行。')
    result = normalize_mail(result)
    if mail_controls(result, single_line):
        raise PayslipInputError(label + '替换后不能包含控制字符。')
    if len(result) > maximum:
        raise PayslipInputError(label + '替换后超出%d字。' % (len(result) - maximum))
    return result


def prepare(request):
    book = read_book(request['path'], Path(request.get('runtime', '')) / 'excel-parser.exe')
    if book['sha256'] != request['sha256']:
        raise PayslipInputError('来源工资表已变化，请重新导入。')
    index = int(request['sheet'])
    if not 0 <= index < len(book['sheets']):
        raise PayslipInputError('工作表选择已失效。')
    sheet = book['sheets'][index]
    headers = sheet['headers']
    name_col, email_col = int(request['nameColumn']), int(request['emailColumn'])
    columns = request['columns']
    if name_col == email_col or not all(isinstance(c, int) and 0 <= c < len(headers) for c in [name_col, email_col] + columns):
        raise PayslipInputError('姓名、邮箱或附件列设置无效。')
    if not columns or len(set(columns)) != len(columns):
        raise PayslipInputError('请至少选择一个附件列，且列不能重复。')
    company, month = request['company'].strip(), request['month']
    if len(company) > 120 or not re.fullmatch(r'\d{4}年(?:0[1-9]|1[0-2])月', month):
        raise PayslipInputError('公司名称过长或工资所属月份无效。')
    selected = request['selected']
    if not selected or len(set(selected)) != len(selected):
        raise PayslipInputError('请选择不重复的员工记录。')
    edits = request.get('edits', {})
    purpose = request.get('purpose', 'send')
    if purpose not in ('export', 'preview', 'send'):
        raise PayslipInputError('不支持的工资条用途。')
    display_name = str(request.get('displayName', '')).strip()
    mail_errors = []
    raw_name = str(request.get('displayName', ''))
    if purpose != 'export':
        if mail_controls(raw_name, True):
            mail_errors.append('发件显示名称不能包含换行或控制字符。')
        elif len(display_name) > 40:
            mail_errors.append('发件显示名称超过40字，请缩短。')
    messages = []
    previews = []
    for row in sheet['rows']:
        key = str(row['sourceRow'])
        if row['sourceRow'] not in selected:
            continue
        if row['error']:
            raise PayslipInputError('第%d行含错误或无缓存公式，请重新计算保存后导入。' % row['sourceRow'])
        values = list(row['values'])
        edit = edits.get(key, {})
        name = str(edit.get('name', values[name_col])).strip()
        email = str(edit.get('email', values[email_col])).strip()
        if not name or len(name) > 120 or (purpose != 'export' and not email_valid(email)):
            raise PayslipInputError('第%d行的姓名或邮箱无效。' % row['sourceRow'])
        values[name_col], values[email_col] = name, email
        mapping = {'姓名': name, '工资所属月份': month, '公司名称': company}
        expanded = {}
        for field, limit, label in [('subject', 50, '邮件标题'), ('body', 500, '邮件正文')]:
            expanded[field] = ''
            if purpose != 'export':
                try:
                    expanded[field] = expand_mail(request.get(field, ''), mapping, limit, label, single_line=field == 'subject')
                except PayslipInputError as exc:
                    mail_errors.append('第%d行：%s' % (row['sourceRow'], exc))
        subject, body = expanded['subject'], expanded['body']
        import xlsxwriter
        stream = io.BytesIO()
        with xlsxwriter.Workbook(stream, {'in_memory': True, 'strings_to_formulas': False, 'strings_to_urls': False}) as wb:
            wb.set_properties({'created': dt.datetime(2000, 1, 1)})
            ws = wb.add_worksheet('工资条')
            title = wb.add_format({'font_size': 16, 'bold': True, 'align': 'center'})
            field = wb.add_format({'border': 1, 'text_wrap': True, 'valign': 'vcenter'})
            ws.set_column(0, 0, 24)
            ws.set_column(1, 1, 50)
            ws.merge_range(0, 0, 0, 1, company + ' 工资条', title)
            ws.write_string(1, 0, '工资所属月份', field)
            ws.write_string(1, 1, month, field)
            for index, col in enumerate(columns, 2):
                ws.write_string(index, 0, headers[col], field)
                ws.write_string(index, 1, values[col], field)
                ws.set_row(index, max(26, 18 * (1 + max(len(headers[col]) // 12, len(values[col]) // 25))))
            ws.set_paper(9)
            ws.fit_to_pages(1, 0)
            ws.print_area(0, 0, len(columns) + 1, 1)
        attachment = stream.getvalue()
        filename = attachment_filename(company, month, name, row['sourceRow'])
        sha = hashlib.sha256(attachment).hexdigest()
        previews.append({'sourceRow': row['sourceRow'], 'fields': [[headers[col], values[col]] for col in columns]})
        messages.append({'sourceRow': row['sourceRow'], 'recipient': email, 'name': name,
                         'subject': subject, 'body': body, 'filename': filename,
                         'attachment': base64.b64encode(attachment).decode(), 'sha256': sha})
    if purpose != 'export' and len({m['recipient'].casefold() for m in messages}) != len(messages):
        raise PayslipInputError('所选员工存在相同收件邮箱，请核对后分开处理。')
    if len(messages) != len(selected):
        raise PayslipInputError('选择的员工记录已失效，请重新导入。')
    if sum(len(m['attachment']) for m in messages) > 100 * 1024 * 1024:
        raise PayslipInputError('本批附件超过100MB，请拆分发送。')
    if purpose == 'send' and mail_errors:
        raise PayslipInputError('\n'.join(mail_errors[:8]) + ('\n另有%d项问题。' % (len(mail_errors)-8) if len(mail_errors)>8 else ''))
    return {'messages': messages, 'previews': previews, 'mailErrors': mail_errors, 'displayName': display_name}


def main():
    sys.stdout.reconfigure(encoding='utf8')
    try:
        request = json.loads(sys.stdin.buffer.read(2 * 1024 * 1024))
        runtime = Path(request['runtime'])
        sys.path[:0] = [str(runtime / 'payslip-deps'), str(runtime / 'invoicebatch-deps')]
        if request['operation'] not in ('load', 'prepare'):
            raise PayslipInputError('不支持的工资条操作。')
        result = read_book(request['path'], runtime / 'excel-parser.exe') if request['operation'] == 'load' else prepare(request)
        print(json.dumps({'ok': True, 'result': result}, ensure_ascii=False))
    except PayslipInputError as exc:
        print(json.dumps({'ok': False, 'error': str(exc)}, ensure_ascii=False))
    except Exception:
        # Third-party errors (including ValueError) may carry paths or payroll data.
        print(json.dumps({'ok': False, 'error': '工资表无法读取或生成，请核对文件格式及密码后重试。'}, ensure_ascii=False))


if __name__ == '__main__':
    main()
