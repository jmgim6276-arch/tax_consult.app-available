"""Private report-center input staging; originals are never changed.

The caller owns the staging directory for the complete import/generation job.
Only a fully staged response may be consumed. Failure removes this job's files.
"""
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

SUPPORTED = {'.xls', '.xlsx', '.pdf'}
MAX_ENTRIES = 2000
MAX_FILES = 200
MAX_BYTES = 512 * 1024 * 1024
MAX_DEPTH = 8


class ImportFailure(ValueError):
    pass


def normalized(value):
    return re.sub(r'[\s()（）]', '', str(value)).lower()


def describe_workbook(workbook, declared_module=''):
    """Classify by sheet content; never infer invoice direction from a filename."""
    result = {'roles': [], 'sheets': [], 'invoiceCandidates': [], 'companies': [], 'issues': []}
    for sheet in workbook.get('sheets', []):
        if any(not cell.get('cached', True) for cell in sheet.get('presentation', {}).get('formulas', [])):
            result['issues'].append('工作表“' + sheet.get('name', '') + '”有公式缺少已保存的计算结果，请在Excel或WPS计算并保存后重新导入。')
        cells = {(c['row'], c['column']): str(c.get('text', c.get('number', c.get('value', ''))))
                 for c in sheet.get('cells', [])}
        for cell in sheet.get('presentation', {}).get('dates', []):
            cells[cell['row'], cell['column']] = cell['display']
        first_rows = sorted(set(r for r, _ in cells))[:30]
        heading = '\n'.join(' '.join(v for (r, c), v in sorted(cells.items()) if r == row)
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
        for match in re.finditer(r'(?:编制单位|账套名称)\s*[:：]\s*([^\r\n]+)', heading):
            company = re.split(r'\s{2,}|\s+(?:单位|日期|期间|会计|报表|币种)\s*[:：]', match[1])[0].strip()
            if company and company not in result['companies']:
                result['companies'].append(company)
        candidates = []
        for row in first_rows:
            headers = {re.sub(r'\s', '', v): c for (r, c), v in cells.items() if r == row}
            if '开票日期' not in headers or not any(k in headers for k in ('金额', '不含税金额')):
                continue
            if not any(k in headers for k in ('发票号码', '数电发票号码', '全面数字化电子发票号码')):
                continue
            def values(aliases, rr):
                col = next((headers[k] for k in aliases if k in headers), None)
                return cells.get((rr, col), '').strip()
            records = []
            for rr in sorted(set(r for r, _ in cells if r > row)):
                if not values(('发票号码',), rr) and not values(('数电发票号码', '全面数字化电子发票号码'), rr):
                    continue
                records.append({'buyerId': values(('购方识别号', '购买方纳税人识别号'), rr),
                                'sellerId': values(('销方识别号', '销售方纳税人识别号'), rr),
                                'buyerName': values(('购方名称', '购买方名称'), rr),
                                'sellerName': values(('销方名称', '销售方名称'), rr),
                                'date': values(('开票日期',), rr)})
            candidates.append({'sheet': sheet['name'], 'rows': records,
                               'score': len(headers) + (3 if '信息汇总' in sheet['name'] else 0)})
        if candidates:
            roles.append('invoice')
            result['invoiceCandidates'].append(max(candidates, key=lambda x: x['score']))
        for role in roles:
            if role not in result['roles']:
                result['roles'].append(role)
        result['sheets'].append({'name': sheet['name'], 'roles': roles,
                                 'rows': sheet.get('lastRow', 0), 'columns': sheet.get('lastColumn', 0)})
    if result['invoiceCandidates']:
        selected = max(result['invoiceCandidates'], key=lambda x: x['score'])
        result['invoice'] = selected
        dates = sorted(set(row['date'][:10] for row in selected['rows'] if row['date']))
        result['period'] = ' ~ '.join([dates[0], dates[-1]]) if dates else ''
    del result['invoiceCandidates']
    return result


def resolve_invoice_directions(items):
    """A unique shared identity is required; ambiguity stays visible to the user."""
    invoices = [(i, item['inspection']['invoice']['rows']) for i, item in enumerate(items)
                if 'invoice' in item.get('inspection', {})]
    subjects = None
    for _, rows in invoices:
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
                for r in rows for side in ('buyer', 'seller')) for _, rows in invoices)}
    # A single invoice may have two plausible subjects. Do not choose the first.
    subject = next(iter(subjects)) if subjects and len(subjects) == 1 else None
    for index, rows in invoices:
        directions = []
        if subject and all(normalized(r['buyerId']) == subject for r in rows):
            directions.append('purchase')
        if subject and all(normalized(r['sellerId']) == subject for r in rows):
            directions.append('sales')
        items[index]['direction'] = directions[0] if len(directions) == 1 else 'unresolved'
        items[index]['needsConfirmation'] = len(directions) != 1
    return items


def inspect_staged(result, runtime, declared_module=''):
    """Use the shipped parsers, keeping full analysis fields in the originals."""
    runtime = Path(runtime)
    for item in result['files']:
        parser = runtime / ('pdf-parser.exe' if item['extension'] == '.pdf' else 'excel-parser.exe')
        request = {'schemaVersion': 1, 'requestId': 'batch-inspect', 'path': item['path']}
        if item['extension'] != '.pdf':
            request['includePresentation'] = True
        try:
            process = subprocess.run([str(parser)], input=(json.dumps(request) + '\n').encode('utf8'),
                                     stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=45,
                                     creationflags=getattr(subprocess, 'CREATE_NO_WINDOW', 0))
            if process.returncode or len(process.stdout) > 64 * 1024 * 1024:
                raise ImportFailure('资料读取失败或超过组件容量。')
            response = json.loads(process.stdout)
            if response.get('status') != 'ok' or response.get('requestId') != 'batch-inspect':
                raise ImportFailure('资料无法识别，请核对文件格式。')
            if item['extension'] == '.pdf':
                # Text classification only: the existing C++ PDF reader remains
                # responsible for reconstructing financial tables for analysis.
                sheets = []
                for i, page in enumerate(response.get('document', {}).get('pages', [])):
                    text = '\n'.join(s.get('text', '') for s in page.get('segments', []))
                    sheets.append({'name': 'PDF %d' % (i + 1), 'lastRow': 1, 'lastColumn': 1,
                                   'cells': [{'row': 1, 'column': 1, 'text': text}]})
                workbook = {'sheets': sheets}
            else:
                workbook = response['workbook']
            item['inspection'] = describe_workbook(workbook, declared_module)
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
            if item['inspection']['issues']:
                item['status'] = 'error'
                item['message'] = '\n'.join(item['inspection']['issues'])
            else:
                item['status'] = 'recognized' if item['inspection']['roles'] else 'attachment'
        except (ImportFailure, OSError, ValueError, KeyError, subprocess.TimeoutExpired):
            item['status'] = 'error'
            item['message'] = '无法完整识别，请更换资料或检查配套读取组件。'
    resolve_invoice_directions(result['files'])
    # Raw invoice identifiers are only needed inside this process for matching.
    for item in result['files']:
        invoice = item.get('inspection', {}).get('invoice')
        if invoice:
            invoice['buyerNames'] = list(dict.fromkeys(row['buyerName'] for row in invoice['rows'] if row['buyerName']))
            invoice['sellerNames'] = list(dict.fromkeys(row['sellerName'] for row in invoice['rows'] if row['sellerName']))
            invoice['rowCount'] = len(invoice.pop('rows'))
    return result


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
    assigned = {index: side for side in ('purchase', 'sales')
                for index in (choices.get(side, []) if isinstance(choices.get(side, []), list) else [])
                if type(index) is int}
    problems = []
    for index, item in enumerate(files):
        if index in excluded:
            continue
        if item.get('status') == 'error':
            problems.append({'file': index, 'reason': '读取失败，请排除或更换资料。'})
            continue
        for role in item.get('inspection', {}).get('roles', []):
            if role in candidates:
                candidates[role].append(index)
        if 'invoice' in item.get('inspection', {}):
            direction = assigned.get(index, item.get('direction'))
            if direction in ('purchase', 'sales'):
                candidates[direction].append(index)
            elif index not in choices.get('purchase', []) + choices.get('sales', []):
                problems.append({'file': index, 'reason': '请确认进项或销项方向。'})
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
    if set(selected['purchase']) & set(selected['sales']):
        raise ImportFailure('同一发票文件不能同时作为进项和销项。')
    # The incumbent engine reads whole workbooks. Selecting a combined workbook
    # and an overlapping separate sheet would feed the same report twice.
    financial = sorted({index for role in ('balance','profit') if role in needed for index in selected[role]})
    for role in ('balance', 'profit'):
        if role not in needed:
            continue
        providers = [i for i in financial if role in files[i].get('inspection', {}).get('roles', [])]
        if len(providers) > 1:
            problems.append({'role': role, 'candidates': providers,
                             'reason': '综合工作簿已包含该表，请统一选择综合版本或分文件版本。'})
    return {'candidates': candidates, 'selected': selected, 'financial': financial,
            'appendix': [i for i, item in enumerate(files) if i not in excluded and item.get('status') != 'error'],
            'excluded': excluded, 'problems': problems, 'ready': not problems}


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
            skipped.append({'source': name, 'reason': '内容完全相同，已合并',
                            'duplicateOf': identities[fingerprint]})
        else:
            identities[fingerprint] = len(files)
            files.append({'path': str(destination), 'sources': [name],
                          'originalPath': str(source_path), 'sha256': fingerprint,
                          'bytes': length, 'extension': destination.suffix})

    def regular(path, display):
        if not accept(display):
            return
        before = path.stat()
        with path.open('rb') as source:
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
        if request.get('action') == 'select':
            result = {'status': 'ok', 'selection': selection_plan(request['files'], request.get('choices'), request.get('analysisRoles'))}
        else:
            result = stage(request['sources'], request['stagingParent'])
            if request.get('runtimeRoot'):
                result = inspect_staged(result, request['runtimeRoot'], request.get('declaredModule', ''))
                result['selection'] = selection_plan(result['files'], analysis_roles=request.get('analysisRoles'))
    except Exception as error:
        result = {'status': 'error', 'message': str(error) if isinstance(error, ImportFailure)
                  else '资料无法完整读取，请检查文件是否可用。'}
    result['requestId'] = request.get('requestId', '')
    sys.stdout.buffer.write((json.dumps(result, ensure_ascii=False) + '\n').encode('utf8'))
    return 0 if result['status'] == 'ok' else 1


if __name__ == '__main__':
    sys.exit(main())
