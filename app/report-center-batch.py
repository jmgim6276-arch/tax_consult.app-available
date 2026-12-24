"""Private report-center input staging; originals are never changed.

The caller owns the staging directory for the complete import/generation job.
Only a fully staged response may be consumed. Failure removes this job's files.
"""
from contextlib import contextmanager, closing
from copy import copy
from itertools import chain, islice
import hashlib
import json
import os
import re
from pathlib import Path, PurePosixPath
import shutil
import stat
import sys
import tempfile
import subprocess
import zipfile
import xml.etree.ElementTree as ET
import uuid
import time

SUPPORTED = {'.xls', '.xlsx', '.pdf'}
MAX_ENTRIES = 2000
MAX_FILES = 200
MAX_BYTES = 512 * 1024 * 1024
MAX_DEPTH = 8


class ImportFailure(ValueError):
    pass


_invoice_policy = None
_invoice_aliases = {}


def configure_invoice_policy(policy):
    """Accept only the native versioned contract; never guess a fallback."""
    global _invoice_policy, _invoice_aliases
    _invoice_policy = None
    _invoice_aliases = {}
    expected = {'schema': 'invoice-header-policy', 'version': 1,
                'maximumHeaderRows': 30, 'minimumScore': 8, 'summaryBonus': 3,
                'summaryName': '信息汇总', 'normalizationPattern': r'[\s\r\n:：()（）_-]'}
    if not isinstance(policy, dict) or any(type(policy.get(k)) is not type(v) or policy[k] != v for k, v in expected.items()):
        raise ImportFailure('发票选表规则缺失或版本不匹配，请使用配套完整程序。')
    aliases = policy.get('aliases')
    required = {'amount', 'issueDate', 'invoiceNumber', 'digitalNumber', 'buyerTaxId', 'buyerName', 'sellerTaxId', 'sellerName'}
    if not isinstance(aliases, dict) or not required.issubset(aliases):
        raise ImportFailure('发票字段规则不完整，未采用本次资料。')
    lookup = {}
    for key, values in aliases.items():
        if not isinstance(key, str) or not isinstance(values, list) or not values:
            raise ImportFailure('发票字段规则无效，未采用本次资料。')
        for value in values:
            if not isinstance(value, str) or not value:
                raise ImportFailure('发票字段别名无效，未采用本次资料。')
            normalized_header = re.sub(policy['normalizationPattern'], '', value.strip().lower())
            if normalized_header in lookup and lookup[normalized_header] != key:
                raise ImportFailure('发票字段规则冲突，未采用本次资料。')
            lookup[normalized_header] = key
    _invoice_policy = policy
    _invoice_aliases = lookup


def canonical_invoice_field(value):
    if _invoice_policy is None:
        raise ImportFailure('发票选表规则尚未提供，未读取资料。')
    return _invoice_aliases.get(re.sub(_invoice_policy['normalizationPattern'], '', str(value).strip().lower()), '')


def normalized(value):
    return re.sub(r'[\s()（）]', '', str(value)).lower()


def sheet_companies(row_cells, first_rows):
    """Read the labeled cell, without appending neighboring form codes."""
    names=[]
    for row,column,text in ((row,column,text) for row in first_rows[:8]
                            for column,text in row_cells[row]):
        # 账套名称 may contain an internal code/year and is not a legal issuer.
        for match in re.finditer(r'(?:编制单位|^\s*(?:企业名称|单位名称|核算单位))\s*[:：]\s*([^\r\n]*)',text,re.MULTILINE):
            value=match[1].strip()
            if not value:
                value=next((v.strip() for c,v in row_cells[row] if c>column and v.strip()),'')
            value=re.split(r'\s{2,}|\s+(?:(?:单位|日期|期间|会计|报表|币种|表号)\s*[:：]|(?:会小企|小企会|会企|企会)\s*\d+\s*表)',value)[0].strip()
            value=re.split(r'(?:金额单位|单位|日期|期间|会计期间|编制日期|报表日期|币种|表号|纳税人识别号|统一社会信用代码)\s*[:：]|(?:会小企|小企会|会企|企会)\s*\d+\s*表$',value)[0].strip()
            compact=re.sub(r'\s','',value)
            metadata=(re.fullmatch(r'(?:会小企|小企会|会企|企会)\d+表',compact)
                      or re.match(r'^(?:单位|日期|期间|会计期间|报表日期|编制日期|币种|表号|纳税人识别号|统一社会信用代码)[:：]',compact)
                      or re.fullmatch(r'\d+(?:[年/月.\-]\d+){0,2}[月日]?',compact)
                      or compact in ('元','万元','人民币','人民币元','人民币万元','CNY','资产负债表','利润表','现金流量表','科目余额表','项目','行次'))
            if metadata:continue
            if value and value not in names:names.append(value)
    return names


@contextmanager
def checked_invoice_rows(path, *, presentation=False):
    """Yield a name + repeatable, row-wise reader per worksheet, within file budgets."""
    # Only the frozen runtime supplies readers. Never import next to an input.
    deps = Path(sys.executable).resolve().parents[2] / 'payslip-deps'
    if not deps.is_dir():
        raise ImportFailure('缺少大表读取组件，请使用完整安装包。')
    if str(deps) not in sys.path:
        sys.path.insert(0, str(deps))
    if path.stat().st_size > MAX_BYTES:
        raise ImportFailure('发票文件超过安全读取容量，请分批导入。')

    def text(value):
        if value is None:
            return ''
        if isinstance(value, bool):
            return 'TRUE' if value else 'FALSE'
        if isinstance(value, (int, float)):
            return format(value, '.15g')
        if len(str(value).encode('utf8')) > 256 * 1024:
            raise ImportFailure('发票单元格内容过长，请检查文件格式。')
        return str(value)

    if path.suffix.lower() == '.xlsx':
        from openpyxl import load_workbook
        from openpyxl.utils.datetime import to_excel
        import datetime
        with zipfile.ZipFile(path) as archive:
            entries = archive.infolist()
            if (len(entries) > 4096 or sum(info.file_size for info in entries) > MAX_BYTES
                    or len({info.filename for info in entries}) != len(entries)
                    or any(info.file_size > 64*1024*1024 and not info.filename.startswith('xl/worksheets/')
                           for info in entries)):
                raise ImportFailure('工作簿结构异常或展开后超过安全容量，请拆分后导入。')
        book = load_workbook(path, read_only=True, data_only=False, keep_links=False)

        def value(cell):
            if cell.data_type in ('f', 'e'):
                raise ImportFailure('大表中有公式或错误值，请先在 Excel/WPS 核对并另存为数值后导入。')
            if isinstance(cell.value, (datetime.date, datetime.time, datetime.timedelta)):
                if presentation:
                    return str(cell.value).removesuffix(' 00:00:00')
                return text(to_excel(cell.value, book.epoch))
            if (presentation and cell.data_type == 'n' and isinstance(cell.value, int)
                    and re.fullmatch(r'0{2,64}', cell.number_format or '')):
                return str(cell.value).zfill(len(cell.number_format))
            return text(cell.value)

        def rows(sheet):
            sheet.reset_dimensions()  # A stale <dimension> must not truncate later rows.
            for row in sheet.iter_rows():
                if len(row) > 512:
                    raise ImportFailure('工作表超过 512 列，请检查文件格式。')
                yield [value(cell) for cell in row]
        try:
            if len(book.worksheets) > 64 or book.chartsheets:
                raise ImportFailure('工作表过多或含独立图表页，请单独导出发票表。')
            yield [(sheet.title, lambda sheet=sheet: rows(sheet)) for sheet in book.worksheets]
        finally:
            book.close()
    elif path.suffix.lower() == '.xls':
        import xlrd
        if path.stat().st_size > 50 * 1024 * 1024:
            raise ImportFailure('旧版 XLS 文件过大，请另存为 XLSX 后重试。')
        book = xlrd.open_workbook(str(path), on_demand=True, ragged_rows=True)

        def rows(index):
            sheet = book.sheet_by_index(index)
            try:
                for row in range(sheet.nrows):
                    if xlrd.XL_CELL_ERROR in sheet.row_types(row):
                        raise ImportFailure('工作表有错误值，请先核对后再导入。')
                    values = sheet.row_values(row)
                    if presentation:
                        for n, kind in enumerate(sheet.row_types(row)):
                            if kind == xlrd.XL_CELL_DATE:
                                values[n] = str(xlrd.xldate_as_datetime(values[n], book.datemode)).removesuffix(' 00:00:00')
                    yield [text(value) for value in values]
            finally:
                book.unload_sheet(index)
        try:
            if book.nsheets > 64:
                raise ImportFailure('工作表超过 64 张，请拆分后重试。')
            yield [(name, lambda index=index: rows(index)) for index, name in enumerate(book.sheet_names())]
        finally:
            book.release_resources()
    else:
        raise ImportFailure('发票只支持 XLS/XLSX。')


def stream_invoice_table(tables, sheets):
    """The preview identifies headers, not whether data starts after row 30."""
    eligible = [t for t in tables if t['score'] >= _invoice_policy['minimumScore']]
    if not eligible:
        raise ImportFailure('发票字段不足，请导入标准发票明细。')
    if len(eligible) == 1:
        return eligible[0]
    # Probe only until we find the first valid invoice in score order. Reopen
    # the chosen worksheet from the start before emitting any stream data.
    eligible.sort(key=lambda t: (-t['score'], t['sheetIndex']))
    for table in eligible:
        positions = [n-1 for key, n in table['_columns'].items() if key in ('invoiceNumber','digitalNumber')]
        with closing(sheets[table['sheetIndex']][1]()) as source:
            for row in islice(source, table['_header'], None):
                if any(pos < len(row) and row[pos].strip() for pos in positions):
                    return table
    return eligible[0]  # Preserve the empty-stream contract if every table is empty.


def large_invoice(path, request_id=None):
    """Share the native policy across report inspection and native record streaming."""

    def send(obj):
        sys.stdout.buffer.write((json.dumps(obj, ensure_ascii=False, separators=(',', ':')) + '\n').encode('utf8'))

    with checked_invoice_rows(Path(path)) as sheets:
        previews = []
        for name, rows in sheets:
            with closing(rows()) as source:
                head = list(islice(source, _invoice_policy['maximumHeaderRows']))
            previews.append({'name': name, 'lastRow': len(head), 'lastColumn': max(map(len, head), default=0),
                             'cells': [{'row': r, 'column': c, 'text': text}
                                       for r, values in enumerate(head, 1)
                                       for c, text in enumerate(values, 1) if text]})
        info = describe_workbook({'sheets': previews}, return_columns=True)
        invoice = info.get('invoice')
        if not invoice:
            raise ImportFailure('大表中未找到发票明细，请检查表头或拆分后再导入。')
        tables = invoice['tables']
        if request_id is not None:
            tables = [stream_invoice_table(tables, sheets)]
        for table in tables:
            index = table['sheetIndex']
            header, columns = table.pop('_header'), table.pop('_columns')
            positions = [column - 1 for column in columns.values()]
            if request_id is not None:
                send({'requestId': request_id, 'columns': list(columns)})
            count = 0
            identities = {}
            digest = hashlib.sha256(b'[')
            for number, row in enumerate(sheets[index][1](), 1):
                sheet = info['sheets'][index]
                sheet['rows'] = number
                sheet['columns'] = max(sheet['columns'], len(row))
                if number <= header or not any(row):
                    continue
                values = [row[i].strip() if i < len(row) else '' for i in positions]
                if request_id is not None:
                    send(values)
                    count += 1
                    continue
                record = dict(zip(columns, values))
                if not record.get('invoiceNumber') and not record.get('digitalNumber'):
                    continue
                names = ('buyerTaxId', 'sellerTaxId', 'buyerName', 'sellerName', 'issueDate')
                identity = tuple(record.get(field, '') for field in names)
                if identity not in identities:
                    identities[identity] = dict(zip(('buyerId', 'sellerId', 'buyerName', 'sellerName', 'date'), identity))
                if count:
                    digest.update(b', ')
                digest.update(json.dumps(record, ensure_ascii=False, sort_keys=True).encode('utf8'))
                count += 1
            if request_id is not None:
                send({'requestId': request_id, 'complete': count})
                return
            digest.update(b']')
            table.update(rows=list(identities.values()), rowCount=count, fingerprint=digest.hexdigest())
        # Identity proof needs every distinct tuple, not repeated rows. Keep the
        # actual row count independent, including multiple lines per invoice.
        info['invoice'] = summarize_invoice_tables(invoice['tables'], info)
        info['largeInvoice'] = True
        return info


def invoice_row_count(table):
    return table.get('rowCount', len(table.get('rows', [])))


def summarize_invoice_tables(tables, result):
    selected = dict(max(tables, key=lambda t: (t['score'] >= _invoice_policy['minimumScore'],
                                                invoice_row_count(t) > 0, t['score'])))
    selected['identityRows'] = [row for candidate in tables for row in candidate['rows']]
    selected['sheetNames'] = [candidate['sheet'] for candidate in tables]
    selected['analysisSheetCount'] = len({candidate['fingerprint'] for candidate in tables if candidate['rows']})
    selected['tables'] = tables
    dates = sorted(set(row['date'][:10] for row in selected['identityRows'] if row['date']))
    result['period'] = ' ~ '.join([dates[0], dates[-1]]) if dates else ''
    return selected


def describe_workbook(workbook, declared_module='', return_columns=False):
    """Classify by sheet content; never infer invoice direction from a filename."""
    if _invoice_policy is None:
        raise ImportFailure('发票选表规则尚未提供，未读取资料。')
    result = {'roles': [], 'sheets': [], 'invoiceCandidates': [], 'companies': [], 'companySources': [], 'issues': [], 'invoicePolicyVersion': 1}
    for sheet_index,sheet in enumerate(workbook.get('sheets', [])):
        if any(not cell.get('cached', True) for cell in sheet.get('presentation', {}).get('formulas', [])):
            result['issues'].append('工作表“' + sheet.get('name', '') + '”有公式缺少已保存的计算结果，请在Excel或WPS计算并保存后重新导入。')
        cells = {(c['row'], c['column']): str(c.get('text', c.get('number', c.get('value', ''))))
                 for c in sheet.get('cells', [])}
        for cell in sheet.get('presentation', {}).get('dates', []):
            cells[cell['row'], cell['column']] = cell['display']
        # Index once: header/identity checks must not sort the whole sheet per row.
        # Preserve column order and last-cell-wins/date-display semantics above.
        row_cells = {}
        for (row, column), value in cells.items():
            row_cells.setdefault(row, []).append((column, value))
        for values_in_row in row_cells.values():
            values_in_row.sort(key=lambda entry: entry[0])
        ordered_rows = sorted(row_cells)
        first_rows = ordered_rows[:30]
        heading = '\n'.join(' '.join(v for c, v in row_cells[row])
                            for row in first_rows[:8])
        dates = re.findall(r'(?:19|20)\d{2}\s*[年/.-]\s*\d{1,2}\s*[月/.-]\s*\d{1,2}\s*日?', heading)
        if dates:
            result['period'] = ' ~ '.join(dict.fromkeys(date.strip() for date in dates))
        roles = []
        for title, role in [('资产负债表', 'balance'), ('利润表', 'profit'),
                            ('现金流量表', 'cashflow'), ('科目余额表', 'ledger')]:
            if title in heading or title in sheet.get('name', ''):
                roles.append(role)
        if not roles and '科目' in heading and ('期末余额' in heading or '本期发生' in heading):
            roles.append('ledger')
        for company in sheet_companies(row_cells,first_rows):
            if company not in result['companies']:result['companies'].append(company)
            result['companySources'].append({'sheet':sheet_index,'company':company})
        candidates = []
        for row in range(1, min(sheet.get('lastRow', ordered_rows[-1] if ordered_rows else 0), _invoice_policy['maximumHeaderRows']) + 1):
            headers = {}
            for c, value in row_cells.get(row, []):
                field = canonical_invoice_field(value)
                if field and field not in headers:
                    headers[field] = c
            if not {'amount', 'issueDate'}.issubset(headers) or not ({'invoiceNumber', 'digitalNumber'} & set(headers)):
                continue
            score = len(headers) + (_invoice_policy['summaryBonus'] if _invoice_policy['summaryName'] in sheet['name'] else 0)
            def values(field, rr):
                return cells.get((rr, headers.get(field)), '').strip()
            records = []
            complete_records = []
            for rr in ordered_rows:
                if rr <= row:
                    continue
                if not values('invoiceNumber', rr) and not values('digitalNumber', rr):
                    continue
                records.append({'buyerId': values('buyerTaxId', rr),
                                'sellerId': values('sellerTaxId', rr),
                                'buyerName': values('buyerName', rr),
                                'sellerName': values('sellerName', rr),
                                'date': values('issueDate', rr)})
                complete_records.append({key: cells.get((rr, col), '') for key, col in sorted(headers.items())})
            candidates.append({'sheet': sheet['name'], 'sheetIndex':sheet_index, 'rows': records,
                               'fingerprint': hashlib.sha256(json.dumps(complete_records, ensure_ascii=False, sort_keys=True).encode('utf8')).hexdigest(),
                               'score': score, '_records':complete_records, '_header':row, '_columns':headers})
        if candidates:
            roles.append('invoice')
            candidate=max(candidates, key=lambda x: x['score'])
            candidate.pop('_records')
            if not return_columns:
                candidate.pop('_header')
                candidate.pop('_columns')
            result['invoiceCandidates'].append(candidate)
        for role in roles:
            if role not in result['roles']:
                result['roles'].append(role)
        result['sheets'].append({'name': sheet['name'], 'roles': roles,
                                 'rows': sheet.get('lastRow', 0), 'columns': sheet.get('lastColumn', 0)})
    if result['invoiceCandidates']:
        result['invoice'] = summarize_invoice_tables(result['invoiceCandidates'], result)
    del result['invoiceCandidates']
    return result


def resolve_invoice_directions(items):
    """A unique shared identity is required; ambiguity stays visible to the user."""
    invoices = [(i,table) for i,item in enumerate(items) if 'invoice' in item.get('inspection',{})
                for table in item['inspection']['invoice'].get('tables',[item['inspection']['invoice']])]
    subjects = None
    for _, table in invoices:
        rows=table['rows']
        buyers = {normalized(r['buyerId']) for r in rows if r['buyerId']}
        sellers = {normalized(r['sellerId']) for r in rows if r['sellerId']}
        # The company must occur on one consistent side of every record.
        options = set()
        if rows and len(buyers) == 1 and all(r['buyerId'] for r in rows):
            options |= buyers
        if rows and len(sellers) == 1 and all(r['sellerId'] for r in rows):
            options |= sellers
        subjects = options if subjects is None else subjects & options
    companies = {normalized(company) for item in items
                 for company in item.get('inspection', {}).get('companies', []) if company}
    if subjects and companies:
        subjects = {subject for subject in subjects if all(
            any(normalized(r[side + 'Id']) == subject and normalized(r[side + 'Name']) in companies
                for r in table['rows'] for side in ('buyer', 'seller')) for _, table in invoices)}
    # A single invoice may have two plausible subjects. Do not choose the first.
    subject = next(iter(subjects)) if subjects and len(subjects) == 1 else None
    for index, table in invoices:
        rows=table['rows']
        directions = []
        if subject and all(normalized(r['buyerId']) == subject for r in rows):
            directions.append('purchase')
        if subject and all(normalized(r['sellerId']) == subject for r in rows):
            directions.append('sales')
        table['direction'] = directions[0] if len(directions) == 1 else 'unresolved'
        table['needsConfirmation'] = len(directions) != 1
    for item in items:
        invoice=item.get('inspection',{}).get('invoice')
        if not invoice:continue
        directions={table['direction'] for table in invoice.get('tables',[invoice])}
        item['direction']=next(iter(directions)) if len(directions)==1 else 'mixed'
        item['needsConfirmation']='unresolved' in directions
    return items


def inspection_cache_key(item, parser, declared_module, parser_hashes):
    if str(parser) not in parser_hashes:
        parser_hashes[str(parser)] = hashlib.sha256(parser.read_bytes()).hexdigest()
    if '_script' not in parser_hashes:
        parser_hashes['_script'] = hashlib.sha256(Path(__file__).read_bytes()).hexdigest()
    identity = [item['sha256'], item['extension'], declared_module, parser_hashes[str(parser)],
                parser_hashes['_script'], _invoice_policy]
    return hashlib.sha256(json.dumps(identity, sort_keys=True).encode('utf8')).hexdigest()


def read_inspection_cache(previous):
    """Only consume the immutable receipt from this panel's previous import.

    The file is private to the temporary import storage. Cache corruption is a
    miss, never authority to bypass parsing or complete-catalog identity checks.
    """
    try:
        path = Path(previous['path'])
        if path.stat().st_size > 128 * 1024 * 1024:
            return {}
        data = path.read_bytes()
        if hashlib.sha256(data).hexdigest() != previous['sha256']:
            return {}
        value = json.loads(data)
        return value if isinstance(value, dict) else {}
    except (OSError, ValueError, KeyError, TypeError):
        return {}


def pdf_classification_text(page):
    segments = [segment.get('text', '') for segment in page.get('segments', [])]
    # PDFium can insert tracking space between glyphs, or split one title
    # into several segments. Join characters only within one rendered line.
    titles = {'资产负债表': '资产负债表', '利润表': '利润表', '损益表': '利润表',
              '现金流量表': '现金流量表', '科目余额表': '科目余额表'}
    recognized = []
    for part in chain(segments, (page.get('text', ''),)):
        for line in part.splitlines():
            title = titles.get(''.join(line.split()))
            if title and title not in recognized:
                recognized.append(title)
    # The PDF classifier models each page as one cell, including the footer.
    # A print stamp can occupy its own segment or split across the next line.
    # Remove it only from the classification copy, never from the source table.
    text = '\n'.join(segments + recognized)
    return re.sub(r'打\s*印\s*日\s*期\s*[:：]?\s*(?:19|20)\d{2}\s*[年/.-]\s*\d{1,2}'
                  r'\s*[月/.-]\s*\d{1,2}(?!\d)(?:[ \t]*日)?', '', text)


def name_evidence(rows, side):
    """Two distinct normalized names already prove a conflict. Preserve the
    conflict without returning tens of thousands of counterparty names to Qt.
    """
    names = {}
    for row in rows:
        value = row[side + 'Name']
        key = normalized(value)
        if key:
            names.setdefault(key, value)
            if len(names) == 2:
                break
    return list(names.values())


def inspect_staged(result, runtime, declared_module='', previous_cache=None, progress=None):
    """Use the shipped parsers, keeping full analysis fields in the originals."""
    runtime = Path(runtime)
    native = runtime / "runtime" / "native64"
    pdf_parser = (native if native.is_dir() else runtime) / "pdf-parser.exe"
    cache = read_inspection_cache(previous_cache or {})
    next_cache = {}; parser_hashes = {}; reused = 0; started = time.perf_counter()
    for index, item in enumerate(result['files']):
        parser = pdf_parser if item['extension'] == '.pdf' else runtime / 'excel-parser.exe'
        if progress:
            progress('recognize', index, len(result['files']))
        request = {'schemaVersion': 1, 'requestId': 'batch-inspect', 'path': item['path']}
        if item['extension'] != '.pdf':
            request['includePresentation'] = True
        try:
            key = inspection_cache_key(item, parser, declared_module, parser_hashes)
            if key in cache:
                # Raw per-sheet identities are re-grouped with ALL current files
                # below. Never reuse old batch-scoped identity-group numbers.
                item['inspection'] = json.loads(json.dumps(cache[key]))
                reused += 1
            else:
                process = subprocess.run([str(parser)], input=(json.dumps(request) + '\n').encode('utf8'),
                                     stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=45,
                                     creationflags=getattr(subprocess, 'CREATE_NO_WINDOW', 0))
                oversized = len(process.stdout) > 64 * 1024 * 1024
                response = {} if oversized else json.loads(process.stdout)
                if (not process.returncode and item['extension'] in ('.xls', '.xlsx')
                        and (oversized or (response.get('requestId') == 'batch-inspect'
                                          and response.get('status') == 'error'
                                          and response.get('error', {}).get('code') == 'RESOURCE_LIMIT'))):
                    try:
                        item['inspection'] = large_invoice(item['path'])
                    except ImportFailure:
                        raise
                    except Exception:
                        raise ImportFailure('大表无法完整读取，请检查工作簿内容后重新导入。')
                elif process.returncode or response.get('status') != 'ok' or response.get('requestId') != 'batch-inspect':
                    detail = str(response.get('error', {}).get('message', ''))
                    if any(word in detail.lower() for word in ('password', 'encrypt', '密码', '加密')):
                        raise ImportFailure('文件已加密或需要密码，请解密并另存后重新上传。')
                    raise ImportFailure('文件无法读取，请检查格式或文件是否损坏，并用Excel/WPS或PDF软件另存后重新上传。')
                elif item['extension'] == '.pdf':
                # Text classification only: the existing C++ PDF reader remains
                # responsible for reconstructing financial tables for analysis.
                    sheets = []
                    for i, page in enumerate(response.get('document', {}).get('pages', [])):
                        text = pdf_classification_text(page)
                        sheets.append({'name': 'PDF %d' % (i + 1), 'lastRow': 1, 'lastColumn': 1,
                                   'cells': [{'row': 1, 'column': 1, 'text': text}]})
                    workbook = {'sheets': sheets}
                    if not any(cell['text'].strip() for sheet in sheets for cell in sheet['cells']):
                        raise ImportFailure('PDF没有可识别的文字，可能是扫描件；请上传原始Excel或可选择文字的PDF。')
                    item['inspection'] = describe_workbook(workbook, declared_module)
                else:
                    item['inspection'] = describe_workbook(response['workbook'], declared_module)
            if not item['inspection'].get('largeInvoice'):
                next_cache[key] = json.loads(json.dumps(item['inspection']))
            roles = item['inspection']['roles']
            finance = any(role in roles for role in ('balance','profit','cashflow','ledger'))
            scope_error = ((declared_module == 'financial-statements' and ('invoice' in roles or not finance))
                           or (declared_module == 'purchase-sales-invoices' and ('invoice' not in roles or finance)))
            if scope_error:
                item['inspection'] = {'roles': [], 'sheets': [], 'companies': [], 'issues': [
                    '资料包含未授权或不符合声明的类型，整份文件未采用；请使用仅含当前授权类型的独立文件。']}
            if declared_module == 'purchase-sales-invoices':
                item['inspection']['roles'] = [role for role in roles if role == 'invoice']
                item['inspection']['companies'] = []
                item['inspection']['companySources'] = []
            if item['inspection']['issues']:
                item['status'] = 'error'
                item['message'] = '\n'.join(item['inspection']['issues'])
            else:
                item['status'] = 'recognized' if item['inspection']['roles'] else 'attachment'
        except ImportFailure as failure:
            item['status'] = 'error'
            item['message'] = str(failure)
        except subprocess.TimeoutExpired:
            item['status'] = 'error'
            item['message'] = '此文件读取超时，请缩小文件或另存后重新上传。'
        except FileNotFoundError:
            item['status'] = 'error'
            item['message'] = '资料或配套读取组件缺失，请重新选择资料或使用完整程序。'
        except (OSError, ValueError, KeyError):
            item['status'] = 'error'
            item['message'] = '无法完整识别，请更换资料或检查配套读取组件。'
    # Keep private raw inspection data only in temporary storage, never in UI
    # JSON or logs. Source bytes are still staged/hashed on every import.
    data = json.dumps(next_cache, ensure_ascii=False).encode('utf8')
    if len(data) <= 128 * 1024 * 1024:
        path = Path(result['directory']) / 'inspection-cache.json'
        try:
            path.write_bytes(data)
            result['inspectionCache'] = {'path': str(path), 'sha256': hashlib.sha256(data).hexdigest()}
        except OSError:
            pass  # Cache is optional; readable originals remain authoritative.
    result['inspectionMetrics'] = {'files': len(result['files']), 'reused': reused,
                                   'elapsedMs': round((time.perf_counter()-started)*1000, 2)}
    if progress:
        progress('identity', len(result['files']), len(result['files']))
    resolve_invoice_directions(result['files'])
    # Equivalence classes have one complete-catalog scope. Raw tax identifiers
    # never enter the UI response; later direction choices use only these states.
    identity_scope=uuid.uuid4().hex;identity_groups={}
    for item in result['files']:
        invoice=item.get('inspection',{}).get('invoice')
        if not invoice:continue
        for table in invoice.get('tables',[invoice]):
            table['identityScope']=identity_scope
            for side in ('buyer','seller'):
                ids={normalized(row[side+'Id']) for row in table['rows'] if normalized(row[side+'Id'])}
                for identity in ids:
                    if identity not in identity_groups:identity_groups[identity]=len(identity_groups)
                table[side+'IdentityConflict']=len(ids)>1
                table[side+'IdentityUnknown']=not table['rows'] or any(not normalized(row[side+'Id']) for row in table['rows'])
                table[side+'IdentityGroup']=identity_groups[next(iter(ids))] if len(ids)==1 else None
    # Raw invoice identifiers are only needed inside this process for matching.
    for item in result['files']:
        invoice = item.get('inspection', {}).get('invoice')
        if invoice:
            identity_rows = invoice.pop('identityRows',invoice['rows'])
            invoice['buyerNames'] = name_evidence(identity_rows, 'buyer')
            invoice['sellerNames'] = name_evidence(identity_rows, 'seller')
            invoice.setdefault('rowCount', len(invoice.pop('rows')))
            for table in invoice.get('tables',[]):
                rows=table.pop('rows');table.setdefault('rowCount',len(rows))
                for side in ('buyer','seller'):table[side+'Names']=name_evidence(rows, side)
    return result


def apply_sheet_roles(files, choices, declared_module=''):
    """Manual labels never replace detected roles or identity evidence."""
    overrides = choices.get('sheetRoles', {})
    if not isinstance(overrides, dict):
        raise ImportFailure('工作表类型选择无效。')
    known_keys = set()
    for index, item in enumerate(files):
        info = item.get('inspection', {})
        changed = False
        for sheet_index, sheet in enumerate(info.get('sheets', [])):
            key = str(index)+':'+str(sheet_index)
            if key not in overrides:
                continue
            known_keys.add(key)
            role = overrides[key]
            detected = sheet.get('detectedRoles', sheet.get('roles', []))
            if detected or item.get('status') == 'error' or role not in ('attachment','balance','profit','cashflow','ledger'):
                raise ImportFailure('只能为未识别的可读工作表指定类型；已识别内容和读取错误不能覆盖。')
            if role != 'attachment' and declared_module == 'purchase-sales-invoices':
                raise ImportFailure('当前账号未授权财务资料类型。')
            sheet['detectedRoles'] = list(detected)
            sheet['roles'] = [] if role == 'attachment' else [role]
            changed = True
        if changed:
            info['roles'] = list(dict.fromkeys(role for sheet in info['sheets'] for role in sheet.get('roles', [])))
            item['status'] = 'recognized' if info['roles'] else 'attachment'
            for role in ('balance','profit','cashflow','ledger'):
                if role in choices and role not in info['roles']:
                    choices[role] = [value for value in choices[role] if value != index]
    if set(overrides) != known_keys:
        raise ImportFailure('工作表选择已失效，请重新导入。')


def selection_plan(files, choices=None, analysis_roles=None):
    """Resolve analysis sources separately from the complete appendix inventory.

    Keys in choices are the visible classification rows, values are file indices.
    Financial overlap is never silently won by directory order or timestamps.
    """
    choices = choices or {}
    needed = set(('balance','profit','purchase','sales') if analysis_roles is None else analysis_roles)
    excluded = choices.get('excluded', [])
    if not isinstance(excluded, list) or any(type(i) is not int or i < 0 or i >= len(files) for i in excluded):
        raise ImportFailure('排除资料的选择无效。')
    roles = ('balance', 'profit', 'cashflow', 'ledger', 'purchase', 'sales')
    candidates = {role: [] for role in roles}
    assigned = {index: side for side in ('purchase', 'sales') for index in (choices.get(side,[]) if isinstance(choices.get(side,[]),list) else []) if type(index) is int}
    sheet_choices=choices.get('sheets',{})
    invoice_units=[]
    source_companies=[];company_sources=[];source_identities=[];identity_scopes=set();identity_groups=set();identity_warnings=[]
    hints=set()
    for i,item in enumerate(files):
        if i in excluded:continue
        invoice=item.get('inspection',{}).get('invoice',{})
        for table in invoice.get('tables',[invoice] if invoice else []):
            key=str(i)+':'+str(table.get('sheetIndex',-1));side=choices.get('invoiceDirections',{}).get(key,assigned.get(i))
            name='buyer' if side=='purchase' else 'seller' if side=='sales' else None
            if name and table.get('identityScope') and table.get(name+'IdentityGroup') is not None and not table.get(name+'IdentityConflict'):hints.add((table['identityScope'],table[name+'IdentityGroup']))
    hint=next(iter(hints)) if len(hints)==1 else None
    problems = []
    availability_problems = []
    for index, item in enumerate(files):
        if index in excluded:
            continue
        if item.get('status') == 'error':
            problems.append({'file': index, 'reason': item.get('message') or '读取失败，请排除或更换资料。'})
            continue
        for role in item.get('inspection', {}).get('roles', []):
            if role in candidates:
                candidates[role].append(index)
        info=item.get('inspection',{})
        source_companies.extend(info.get('companies',[]))
        details=info.get('companySources') or [{'sheet':None,'company':name} for name in info.get('companies',[])]
        company_sources.extend(dict(detail,file=index) for detail in details)
        if 'invoice' in info:
            for table in info['invoice'].get('tables',[info['invoice']]):
                sheet_index=table.get('sheetIndex',-1);key=str(index)+':'+str(sheet_index)
                direction=choices.get('invoiceDirections',{}).get(key,assigned.get(index,table.get('direction',item.get('direction'))))
                if hint and key not in choices.get('invoiceDirections',{}) and index not in assigned:
                    matches=[side for side,name in [('purchase','buyer'),('sales','seller')] if (table.get('identityScope'),table.get(name+'IdentityGroup'))==hint and not table.get(name+'IdentityConflict')]
                    if len(matches)==1:direction=matches[0]
                invoice_units.append((index,sheet_index,key,direction,table))
                if direction in ('purchase','sales'):
                    if index not in candidates[direction]:candidates[direction].append(index)
                    name_key='buyer' if direction=='purchase' else 'seller'
                    source_companies.extend(table.get(name_key+'Names',[row[name_key+'Name'] for row in table.get('identityRows',table.get('rows',[]))]))
                    company_sources.extend({'file':index,'sheet':sheet_index,'company':name} for name in table.get(name_key+'Names',[row[name_key+'Name'] for row in table.get('identityRows',table.get('rows',[]))]))
                    scope=table.get('identityScope')
                    if scope:
                        identity_scopes.add(scope);group=table.get(name_key+'IdentityGroup');unknown=table.get(name_key+'IdentityUnknown',False)
                        source_identities.append({'file':index,'sheet':sheet_index,'direction':direction,'scope':scope,'group':group,'unknown':unknown,'conflict':table.get(name_key+'IdentityConflict',False)})
                        if group is not None:identity_groups.add(group)
                        if table.get(name_key+'IdentityConflict'):problems.append({'file':index,'sources':[{'file':index,'sheet':sheet_index}],'reason':'工作表内识别到不同本方企业税号，请纠正或移除混合企业资料。'})
                        if unknown and not identity_warnings:identity_warnings.append('部分发票缺少本方税号，主体尚未完全核验；不能将缺失值当作相同税号。')
                else:problems.append({'file':index,'sources':[{'file':index,'sheet':sheet_index}],'reason':'请确认工作表“'+table.get('sheet','发票')+'”的进项或销项方向。'})
    selected = {}
    for role in roles:
        permitted = candidates[role]
        requested = choices.get(role)
        if requested is not None:
            if not isinstance(requested, list) or any(type(i) is not int or i < 0 or i >= len(files) for i in requested):
                raise ImportFailure('资料选择无效，请重新核对。')
            for i in requested:
                if i in excluded:
                    raise ImportFailure('已排除的资料不能同时用于分析。')
                info = files[i].get('inspection', {})
                valid = 'invoice' in info if role in ('purchase', 'sales') else role in info.get('roles', [])
                if not valid or files[i].get('status') == 'error':
                    raise ImportFailure('所选资料不符合该类别，请重新核对。')
            selected[role] = list(dict.fromkeys(requested))
        elif role in ('balance', 'profit') and role in needed and len(permitted) > 1:
            selected[role] = []
            problems.append({'role': role, 'candidates': permitted,
                             'reason': '存在多份同类财报，请核对企业、期间并选择采用版本。'})
        else:
            selected[role] = list(permitted)
        if role in ('balance', 'profit') and role in needed and len(selected[role]) > 1:
            raise ImportFailure('每类财报只能选择一个分析版本，原资料仍可保留在附件。')
    for i in set(selected['purchase']) & set(selected['sales']):
        if len(files[i].get('inspection',{}).get('invoice',{}).get('tables',[]))<2:
            raise ImportFailure('同一发票工作表不能同时作为进项和销项。')
    # The incumbent engine reads whole workbooks. Selecting a combined workbook
    # and an overlapping separate sheet would feed the same report twice.
    financial = sorted({index for role in ('balance','profit') if role in needed for index in selected[role]})
    selected_sheets={role:{} for role in ('balance','profit','purchase','sales')}
    for role in ('balance', 'profit'):
        if role not in needed:
            continue
        providers = [i for i in financial if role in files[i].get('inspection', {}).get('roles', [])]
        if len(providers) > 1:
            problems.append({'role': role, 'candidates': providers,
                             'reason': '综合工作簿已包含该表，请统一选择综合版本或分文件版本。'})
        for i in providers:
            if files[i].get('extension')=='.pdf':continue
            matching=[s for s,sheet in enumerate(files[i].get('inspection',{}).get('sheets',[])) if role in sheet.get('roles',[])]
            chosen=sheet_choices.get(role,{}).get(str(i))
            if chosen is not None and (type(chosen) is not int or chosen not in matching):raise ImportFailure('所选财报工作表无效，请重新核对。')
            if len(matching)>1 and chosen is None:
                problems.append({'file':i,'role':role,'sources':[{'file':i,'sheet':s} for s in matching],'reason':'同一工作簿包含多张同类财报工作表，请选择具体工作表作为分析版本。请在资料详情中核对采用范围。'})
            elif matching:selected_sheets[role][str(i)]=matching[0] if chosen is None else chosen
    invoice_table_notices = []
    for side in ('purchase','sales'):
        if side not in needed:continue
        for i in list(selected[side]):
            units=[unit for unit in invoice_units if unit[0]==i and unit[3]==side]
            if not units:continue
            # Per file and direction, preserve the incumbent score/tie rule
            # among populated sheets. Other sheets remain in the appendix.
            if any(type(unit[4].get('score')) is not int for unit in units):
                raise ImportFailure('发票选表信息缺失，请重新导入。')
            eligible = [unit for unit in units if unit[4]['score'] >= _invoice_policy['minimumScore']]
            if not eligible:
                availability_problems.append({'file': i, 'direction': side, 'sources': [{'file': i, 'sheet': unit[1]} for unit in units], 'reason': '发票字段不足，仅保留附件；补充标准发票明细后可用于分析。'})
                selected[side].remove(i)
                continue
            populated = [unit for unit in eligible if invoice_row_count(unit[4]) > 0]
            if not populated:
                availability_problems.append({'file': i, 'direction': side, 'reason': '发票没有有效明细，仅保留附件；请补充资料。'})
                selected[side].remove(i)
                continue
            picked = max(populated, key=lambda unit: (unit[4]['score'], -unit[1]))
            selected_sheets[side][str(i)] = picked[1]
            fingerprint = picked[4].get('fingerprint')
            omitted = [u[1] for u in units if u[1] != picked[1] and invoice_row_count(u[4]) > 0
                       and (not fingerprint or u[4].get('fingerprint') != fingerprint)]
            if omitted:
                direction = '进项' if side == 'purchase' else '销项'
                numbers = '、'.join(str(s+1) for s in omitted)
                reason = (f'第 {i+1} 份资料的{direction}分析仅采用第 {picked[1]+1} 张工作表。'
                          f'第 {numbers} 张工作表的字段或明细不同，未参与计算。如需合并，请先核对重复明细，整理到同一工作表后重新导入。')
                invoice_table_notices.append(dict(file=i, direction=side, selectedSheet=picked[1],
                                                  omittedSheets=omitted, reason=reason))
    companies={normalized(name) for name in source_companies if name}
    if len(companies) > 1:
        problems.append({'candidates':sorted({s['file'] for s in company_sources}),'sources':company_sources,'reason':'保留资料中识别到不同企业名称，请移除或纠正不属于同一企业的资料；取消正文勾选不能跳过此核验。'})
    identity_sources=[{'file':s['file'],'sheet':s['sheet']} for s in source_identities]
    if len(identity_scopes)>1:problems.append({'candidates':sorted({s['file'] for s in source_identities}),'sources':identity_sources,'reason':'资料来自不同识别批次，身份组不能跨批比较；请重新导入完整资料集合。'})
    elif len(identity_groups)>1:problems.append({'candidates':sorted({s['file'] for s in source_identities}),'sources':identity_sources,'reason':'保留资料中识别到不同本方企业税号；名称相同或取消正文勾选均不能跳过此冲突，请纠正或移除相关资料。'})
    return {'candidates': candidates, 'selected': selected, 'financial': financial,'selectedSheets':selected_sheets,'sourceCompanies':list(dict.fromkeys(source_companies)),'sourceIdentities':source_identities,'identityWarnings':identity_warnings,
            'appendix': [i for i, item in enumerate(files) if i not in excluded and item.get('status') != 'error'],
            'excluded': excluded, 'problems': problems, 'availabilityProblems': availability_problems,
            'invoiceTableNotices': invoice_table_notices, 'ready': not problems}


def remap_choices(files,previous):
    """Carry user decisions by immutable content, never carry identity groups."""
    old=previous.get('choices',{});hashes=previous.get('hashes',[])
    current={item['sha256']:i for i,item in enumerate(files)}
    def index(value):return current.get(hashes[value]) if type(value) is int and 0<=value<len(hashes) else None
    def indices(values):return list(dict.fromkeys(index(value) for value in values if index(value) is not None))
    result={}
    for role in ('balance','profit'):
        if role not in old:continue
        values=indices(old[role])
        if values or (not old[role] and previous.get('available',{}).get(role)):result[role]=values
    if 'excluded' in old:result['excluded']=indices(old['excluded'])
    sheets={}
    for role,choices in old.get('sheets',{}).items():
        for key,sheet in choices.items():
            new=index(int(key))
            if new is not None:sheets.setdefault(role,{})[str(new)]=sheet
    if sheets:result['sheets']=sheets
    def remap_key(key):
        file,sheet=key.split(':',1);new=index(int(file))
        return str(new)+':'+sheet if new is not None else None
    directions={}
    for key,side in old.get('invoiceDirections',{}).items():
        new=remap_key(key)
        if new is not None:directions[new]=side
    if directions:result['invoiceDirections']=directions
    labels={}
    for key,role in old.get('sheetRoles',{}).items():
        new=remap_key(key)
        if new is not None:labels[new]=role
    if labels:result['sheetRoles']=labels
    if 'invoiceAnalysis' in old:
        result['invoiceAnalysis']=[]
        for key in old['invoiceAnalysis']:
            new=remap_key(key)
            if new is not None:result['invoiceAnalysis'].append(new)
        result['invoiceAnalysisFiles']=indices(old.get('invoiceAnalysisFiles',list(range(len(hashes)))))
    if 'invoiceAnalysisGroups' in old:
        result['invoiceAnalysisGroups']=[]
        for key in old['invoiceAnalysisGroups']:
            new=remap_key(key)
            if new is not None:result['invoiceAnalysisGroups'].append(new)
    return result


def validate_catalog_sources(files,excluded,source_fingerprints):
    paths={}
    for i,item in enumerate(files):
        if i in excluded:continue
        paths[item['path']]=item['sha256']
        for original in [item.get('originalPath')]+item.get('originalPaths',[]):
            if original in source_fingerprints:paths[original]=source_fingerprints[original]
    for path,expected in paths.items():
        digest=hashlib.sha256()
        try:
            with Path(path).open('rb') as stream:
                for block in iter(lambda:stream.read(1024*1024),b''):digest.update(block)
        except OSError:raise ImportFailure('原资料或冻结副本不可读取，请重新导入完整资料。')
        if digest.hexdigest()!=expected:raise ImportFailure('原资料或冻结副本已改变，旧身份核验无效，请重新导入完整资料。')


def analysis_copies(files, selection, runtime, parent):
    """Select worksheet versions privately; the original remains the appendix source."""
    selection['analysisPaths']={role:[] for role in ('financial','purchase','sales')}
    selection['analysisSources']=[]
    if not selection['ready']:return
    selected=selection['selectedSheets']
    plans=[]
    for i in selection['financial']:
        indices=sorted({selected[role][str(i)] for role in ('balance','profit') if str(i) in selected[role]})
        ambiguous=any(sum(role in s.get('roles',[]) for s in files[i].get('inspection',{}).get('sheets',[]))>1 for role in ('balance','profit') if str(i) in selected[role])
        plans.append(('financial',i,indices,ambiguous))
    for role in ('purchase','sales'):
        for key,sheet in selected[role].items():
            i=int(key);plans.append((role,i,[sheet],len(files[i]['inspection']['invoice'].get('tables',[]))>1))
    ns='http://schemas.openxmlformats.org/spreadsheetml/2006/main'
    rel='http://schemas.openxmlformats.org/officeDocument/2006/relationships'
    root=Path(tempfile.mkdtemp(prefix='analysis-',dir=str(parent))) if any(p[3] for p in plans) else None
    def digest(path):
        value=hashlib.sha256()
        with Path(path).open('rb') as stream:
            for block in iter(lambda:stream.read(1024*1024),b''):value.update(block)
        return value.hexdigest()
    try:
        for role,i,indices,derive in plans:
            item=files[i];source=Path(item['path']);path=source;mode='original'
            if digest(source)!=item['sha256']:raise ImportFailure('原始资料已改变，请重新导入后选择工作表。')
            if derive:
                path=root/(role+'-'+str(i)+'-'+('_'.join(map(str,indices)))+'.xlsx')
                if source.suffix.lower()=='.xlsx':
                    with zipfile.ZipFile(source) as original,zipfile.ZipFile(path,'x') as output:
                        if sum(entry.file_size for entry in original.infolist())>MAX_BYTES:raise ImportFailure('工作簿展开后超过512MB，无法安全生成分析副本。')
                        book=ET.fromstring(original.read('xl/workbook.xml'));sheets=book.find('{'+ns+'}sheets');all_sheets=list(sheets)
                        if any(index<0 or index>=len(all_sheets) for index in indices):raise ImportFailure('工作表选择已失效，请重新导入。')
                        for index,sheet in enumerate(all_sheets):
                            if index not in indices:sheets.remove(sheet)
                        names=book.find('{'+ns+'}definedNames')
                        if names is not None:
                            for name in list(names):
                                if 'localSheetId' in name.attrib:
                                    old_index=int(name.attrib['localSheetId'])
                                    if old_index not in indices:names.remove(name)
                                    else:name.set('localSheetId',str(indices.index(old_index)))
                        for view in book.findall('.//{'+ns+'}workbookView'):view.set('activeTab','0');view.set('firstSheet','0')
                        for entry in original.infolist():
                            if entry.filename == 'xl/workbook.xml':
                                output.writestr(entry, ET.tostring(book, encoding='utf-8', xml_declaration=True))
                            else:
                                with original.open(entry) as src, output.open(copy(entry), 'w') as dest:
                                    shutil.copyfileobj(src, dest, length=1024 * 1024)
                    mode='original-xlsx-parts'
                elif item.get('inspection', {}).get('largeInvoice') and role in ('purchase', 'sales'):
                    with checked_invoice_rows(source) as sheets:
                        from openpyxl import Workbook
                        from openpyxl.cell import WriteOnlyCell
                        output = Workbook(write_only=True)
                        for index in indices:
                            title, read = sheets[index]
                            target = output.create_sheet(title)
                            for values in read():
                                cells = []
                                for value in values:
                                    cell = WriteOnlyCell(target, value=value)
                                    cell.data_type = 's'  # Never turn a vendor string into an active formula.
                                    cells.append(cell)
                                target.append(cells)
                        output.save(path)
                    mode='cached-reader-values'
                else:
                    request={'schemaVersion':1,'requestId':'analysis-copy','path':str(source),'includePresentation':True}
                    process=subprocess.run([str(Path(runtime)/'excel-parser.exe')],input=(json.dumps(request)+'\n').encode('utf8'),stdout=subprocess.PIPE,stderr=subprocess.PIPE,timeout=45,creationflags=getattr(subprocess,'CREATE_NO_WINDOW',0))
                    response=json.loads(process.stdout)
                    if process.returncode or response.get('status')!='ok' or response.get('requestId')!='analysis-copy':raise ImportFailure('无法读取所选工作表，未生成分析副本。')
                    workbook=response['workbook']
                    if any(not cell.get('cached', True) for sheet in workbook.get('sheets', []) for cell in sheet.get('presentation', {}).get('formulas', [])):raise ImportFailure('工作表公式缺少已保存结果，请计算保存后重新导入。')
                    write_value_workbook(path,[workbook['sheets'][index] for index in indices])
                    mode='cached-reader-values'
            if digest(source)!=item['sha256']:raise ImportFailure('原始资料在选择工作表时发生变化，未采用分析副本。')
            selection['analysisPaths'][role].append(str(path))
            selection['analysisSources'].append({'role':role,'file':i,'sourcePath':str(source),'sourceSha256':item['sha256'],'sheets':indices,'sheetNames':[item['inspection']['sheets'][s]['name'] for s in indices if s>=0],'path':str(path),'sha256':digest(path),'mode':mode})
    except Exception:
        if root is not None:
            root.resolve().relative_to(Path(parent).resolve());shutil.rmtree(root)
        raise


def write_value_workbook(path,sheets):
    """Copy scalar values from the production XLS reader, never evaluate formulas."""
    ns='http://schemas.openxmlformats.org/spreadsheetml/2006/main';rel='http://schemas.openxmlformats.org/officeDocument/2006/relationships'
    def node(tag,attrs=None):return ET.Element('{'+ns+'}'+tag,attrs or {})
    def column(value):
        text=''
        while value:value,rem=divmod(value-1,26);text=chr(65+rem)+text
        return text
    book=node('workbook');listing=ET.SubElement(book,'{'+ns+'}sheets')
    relationships=ET.Element('Relationships',xmlns='http://schemas.openxmlformats.org/package/2006/relationships')
    content=ET.Element('Types',xmlns='http://schemas.openxmlformats.org/package/2006/content-types')
    ET.SubElement(content,'Default',Extension='rels',ContentType='application/vnd.openxmlformats-package.relationships+xml')
    ET.SubElement(content,'Default',Extension='xml',ContentType='application/xml')
    ET.SubElement(content,'Override',PartName='/xl/workbook.xml',ContentType='application/vnd.openxmlformats-officedocument.spreadsheetml.sheet.main+xml')
    with zipfile.ZipFile(path,'x',compression=zipfile.ZIP_DEFLATED) as output:
        for index,sheet in enumerate(sheets,1):
            ET.SubElement(listing,'{'+ns+'}sheet',{'name':sheet['name'],'sheetId':str(index),'{'+rel+'}id':'rId'+str(index)})
            ET.SubElement(relationships,'Relationship',Id='rId'+str(index),Type=rel+'/worksheet',Target='worksheets/sheet'+str(index)+'.xml')
            ET.SubElement(content,'Override',PartName='/xl/worksheets/sheet'+str(index)+'.xml',ContentType='application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml')
            xml=node('worksheet');data=ET.SubElement(xml,'{'+ns+'}sheetData');rows={}
            for cell in sorted(sheet.get('cells',[]),key=lambda c:(c['row'],c['column'])):
                r=cell['row'];row=rows.get(r)
                if row is None:row=ET.SubElement(data,'{'+ns+'}row',r=str(r));rows[r]=row
                target=ET.SubElement(row,'{'+ns+'}c',r=column(cell['column'])+str(r));kind=cell.get('type')
                if kind=='number':ET.SubElement(target,'{'+ns+'}v').text=repr(cell['number'])
                elif kind=='boolean':target.set('t','b');ET.SubElement(target,'{'+ns+'}v').text='1' if cell['boolean'] else '0'
                elif kind=='error':target.set('t','e');ET.SubElement(target,'{'+ns+'}v').text=cell.get('text','#VALUE!')
                elif kind=='text':
                    target.set('t','inlineStr');value=ET.SubElement(ET.SubElement(target,'{'+ns+'}is'),'{'+ns+'}t');value.set('{http://www.w3.org/XML/1998/namespace}space','preserve');value.text=cell.get('text','')
                else:raise ImportFailure('所选XLS工作表含不支持的单元格类型，请另存XLSX后导入。')
            output.writestr('xl/worksheets/sheet'+str(index)+'.xml',ET.tostring(xml,encoding='utf-8',xml_declaration=True))
        output.writestr('xl/workbook.xml',ET.tostring(book,encoding='utf-8',xml_declaration=True));output.writestr('xl/_rels/workbook.xml.rels',ET.tostring(relationships,encoding='utf-8',xml_declaration=True))
        output.writestr('[Content_Types].xml',ET.tostring(content,encoding='utf-8',xml_declaration=True))
        output.writestr('_rels/.rels','<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships"><Relationship Id="rId1" Type="'+rel+'/officeDocument" Target="xl/workbook.xml"/></Relationships>')


def stage(sources, parent, cancelled=lambda: False):
    """Snapshot a bounded file set; return paths, fingerprints and skip reasons."""
    if not sources:
        raise ImportFailure('请先选择文件夹、ZIP或资料文件。')
    target = Path(tempfile.mkdtemp(prefix='report-import-', dir=str(parent)))
    files, skipped, identities = [], [], {}
    source_fingerprints = {}
    total = entries = candidates = 0

    def check():
        if cancelled():
            raise ImportFailure('已取消资料导入。')

    def count():
        nonlocal entries
        check()
        entries += 1
        if entries > MAX_ENTRIES:
            raise ImportFailure('资料目录超过2000个项目，请缩小导入范围。')

    def accept(name):
        leaf = PurePosixPath(name.replace('\\', '/')).name
        if leaf.startswith('~$'):
            skipped.append({'source': name, 'reason': 'Office临时锁文件'})
            return False
        if Path(leaf).suffix.lower() not in SUPPORTED:
            skipped.append({'source': name, 'reason': '仅支持XLS、XLSX和文本PDF资料；包内压缩文件不展开'})
            return False
        return True

    def copy(stream, name, source_path, declared_size):
        nonlocal total, candidates
        candidates += 1
        if candidates > MAX_FILES:
            raise ImportFailure('一次最多导入200份资料，请分批选择。')
        if declared_size < 0 or total + declared_size > MAX_BYTES:
            raise ImportFailure('资料展开后超过512MB，请缩小导入范围。')
        destination = target / ('%04d%s' % (candidates, Path(name).suffix.lower()))
        digest = hashlib.sha256()
        length = 0
        with destination.open('xb') as output:
            while True:
                check()
                block = stream.read(1024 * 1024)
                if not block:
                    break
                length += len(block)
                total += len(block)
                if total > MAX_BYTES or length > declared_size:
                    raise ImportFailure('资料在读取时发生变化或超过512MB，请重新选择。')
                digest.update(block)
                output.write(block)
        if length != declared_size:
            raise ImportFailure('资料在读取时发生变化，请重新选择。')
        fingerprint = digest.hexdigest()
        if Path(source_path).suffix.lower() != '.zip':
            source_fingerprints[str(source_path)] = fingerprint
        if fingerprint in identities:
            destination.unlink()
            files[identities[fingerprint]]['sources'].append(name)
            originals=files[identities[fingerprint]]['originalPaths']
            if str(source_path) not in originals:originals.append(str(source_path))
            skipped.append({'source': name, 'reason': '内容完全相同，已合并',
                            'duplicateOf': identities[fingerprint]})
        else:
            identities[fingerprint] = len(files)
            files.append({'path': str(destination), 'sources': [name],
                          'originalPath': str(source_path), 'originalPaths':[str(source_path)], 'sha256': fingerprint,
                          'bytes': length, 'extension': destination.suffix})

    def regular(path, display):
        if not accept(display):
            return
        before = path.stat()
        try:
            source = path.open('rb')
        except OSError as error:
            # Only the source open is classified here. A staging failure may
            # concern our own directory and must not be blamed on the source.
            if getattr(error, 'winerror', None) in (32, 33):
                raise ImportFailure('文件正被其他程序占用，请关闭对应文件后重试。') from None
            if isinstance(error, PermissionError):
                raise ImportFailure('无法读取文件，请检查读取权限或另存到可访问的位置。') from None
            raise
        with source:
            copy(source, display, path, before.st_size)
        after = path.stat()
        if (before.st_size, before.st_mtime_ns, before.st_ino) != (after.st_size, after.st_mtime_ns, after.st_ino):
            raise ImportFailure('资料在读取时发生变化，请重新选择。')

    def archive(path):
        before = path.stat()
        def file_digest():
            digest = hashlib.sha256()
            with path.open('rb') as stream:
                while True:
                    check()
                    block = stream.read(1024 * 1024)
                    if not block:
                        return digest.hexdigest()
                    digest.update(block)
        original_digest = file_digest()
        with zipfile.ZipFile(path) as bundle:
            infos = bundle.infolist()
            if len(infos) + entries > MAX_ENTRIES:
                raise ImportFailure('ZIP超过2000个项目，请缩小导入范围。')
            expanded = 0
            for item in infos:
                count()
                raw = item.filename.replace('\\', '/')
                parts = PurePosixPath(raw).parts
                if not parts or raw.startswith('/') or any(p in ('..', '.') or ':' in p for p in parts):
                    raise ImportFailure('ZIP包含无效路径，请重新打包资料。')
                if len(parts) > MAX_DEPTH + 1:
                    raise ImportFailure('ZIP目录层级超过8层，请简化目录。')
                mode = item.external_attr >> 16
                if stat.S_ISLNK(mode):
                    raise ImportFailure('ZIP包含链接，请仅打包实际资料文件。')
                if item.flag_bits & 1:
                    raise ImportFailure('暂不支持密码ZIP，请解密后导入。')
                expanded += item.file_size
                if expanded > MAX_BYTES:
                    raise ImportFailure('ZIP展开后超过512MB，请缩小导入范围。')
                if item.is_dir():
                    continue
                display = path.name + '/' + raw
                if accept(display):
                    with bundle.open(item) as stream:
                        copy(stream, display, path, item.file_size)
        after = path.stat()
        if (before.st_size, before.st_mtime_ns) != (after.st_size, after.st_mtime_ns) or file_digest() != original_digest:
            raise ImportFailure('ZIP在读取时发生变化，请重新选择。')
        source_fingerprints[str(path)] = original_digest

    def visit(path, display, depth, top=False):
        count()
        info = path.lstat()
        reparse = bool(getattr(info, 'st_file_attributes', 0) & 0x400)
        if path.is_symlink() or reparse:
            skipped.append({'source': display, 'reason': '链接或重解析目录不导入'})
            return
        if path.is_dir():
            if depth > MAX_DEPTH:
                raise ImportFailure('资料目录层级超过8层，请简化目录。')
            # Bound traversal while enumerating, rather than materializing an
            # unbounded directory or following junctions outside the selection.
            with os.scandir(path) as children:
                for child in children:
                    visit(Path(child.path), display + '/' + child.name, depth + 1)
        elif path.is_file():
            if path.suffix.lower() == '.zip' and top:
                archive(path)
            else:
                regular(path, display)
        else:
            skipped.append({'source': display, 'reason': '不是普通文件'})

    try:
        for source in sources:
            check()
            path = Path(source).absolute()
            visit(path, path.name, 0, True)
        if not files:
            raise ImportFailure('未找到可读取的XLS、XLSX或PDF资料。')
        check()
        return {'status': 'ok', 'directory': str(target), 'files': files,
                'skipped': skipped, 'bytesRead': total, 'sourceFingerprints': source_fingerprints}
    except BaseException:
        # target is always the fresh child created above, never a source path.
        shutil.rmtree(target)
        raise


def main():
    request = {}
    try:
        request = json.loads(sys.stdin.buffer.readline(1024 * 1024).decode('utf8'))
        def progress(phase, completed=0, total=0):
            if not request.get('progressPath'):
                return
            target = Path(request['progressPath'])
            if target.parent.resolve() != Path(request['stagingParent']).resolve():
                raise ImportFailure('读取进度位置无效。')
            pending = target.with_suffix('.pending')
            try:
                pending.write_text(json.dumps({'phase':phase,'completed':completed,'total':total,
                                          'requestId':request.get('requestId','')},ensure_ascii=False),encoding='utf8')
                os.replace(pending,target)
            except OSError:
                pass  # Progress reporting cannot invalidate readable inputs.
        configure_invoice_policy(request.get('invoicePolicy'))
        if request.get('action') == 'invoiceRows':
            large_invoice(request['path'], request['requestId'])
            return 0
        progress('staging')
        if request.get('action') == 'select':
            apply_sheet_roles(request['files'],request.get('choices',{}),request.get('declaredModule',''))
            result = {'status': 'ok', 'files':request['files'], 'choices':request.get('choices',{}), 'selection': selection_plan(request['files'], request.get('choices'), request.get('analysisRoles'))}
            validate_catalog_sources(request['files'],result['selection']['excluded'],request.get('sourceFingerprints',{}))
            analysis_copies(request['files'],result['selection'],request['runtimeRoot'],request['stagingParent'])
        else:
            result = stage(request['sources'], request['stagingParent'])
            if request.get('runtimeRoot'):
                result = inspect_staged(result, request['runtimeRoot'], request.get('declaredModule', ''), request.get('inspectionCache'), progress)
                result['choices']=remap_choices(result['files'],request.get('previousSelection',{}))
                apply_sheet_roles(result['files'],result['choices'],request.get('declaredModule',''))
                result['selection'] = selection_plan(result['files'],result['choices'],request.get('analysisRoles'))
                validate_catalog_sources(result['files'],result['selection']['excluded'],result['sourceFingerprints'])
                progress('prepare',len(result['files']),len(result['files']))
                analysis_copies(result['files'],result['selection'],request['runtimeRoot'],request['stagingParent'])
    except Exception as error:
        result = {'status': 'error', 'message': str(error) if isinstance(error, ImportFailure)
                  else '资料无法完整读取，请检查文件是否可用。'}
    result['requestId'] = request.get('requestId', '')
    sys.stdout.buffer.write((json.dumps(result, ensure_ascii=False) + '\n').encode('utf8'))
    return 0 if result['status'] == 'ok' else 1


if __name__ == '__main__':
    sys.exit(main())
