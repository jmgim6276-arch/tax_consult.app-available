"""Anonymous large-invoice regression, invoked with a packaged probe and runtime."""
import json
from pathlib import Path
import subprocess
import sys
import tempfile

probe = Path(sys.argv[1]).resolve()
runtime = probe.parent
batch = Path(__file__).resolve().parents[1] / 'app/report-center-batch.py'
sys.path.insert(0, str(runtime / 'payslip-deps'))
from openpyxl import Workbook


def run(cmd, request=None):
    data = (json.dumps(request) + '\n').encode('utf8') if request else None
    p = subprocess.run(cmd, input=data, capture_output=True, timeout=180, check=True)
    return json.loads(p.stdout)


with tempfile.TemporaryDirectory() as temp:
    source = Path(temp) / '匿名 样本.xlsx'
    book = Workbook(write_only=True)
    sheet = book.create_sheet('信息汇总表')
    sheet.append(['发票号码', '开票日期', '购方识别号', '销方识别号', '购方名称', '销方名称',
                  '商品名称', '金额', '税额', '价税合计', '税率'])
    rows = 50001
    for index in range(rows):
        sign = -1 if index == rows - 1 else 1
        sheet.append([str(9000000 + index), '2026-01-01', 'private-self', 'other-' + str(index),
                      '匿名本方', '匿名对方' + str(index), '样品', 100 * sign, 13 * sign, 113 * sign, '13%'])
    book.save(source)
    metadata = run([runtime / 'runtime/python/python.exe', '-I', '-S', '-B', batch], dict(
        sources=[str(source)], stagingParent=temp, runtimeRoot=str(runtime),
        requestId='volume', invoicePolicy=run([probe, '--policy']), declaredModule='purchase-sales-invoices'))
    native = run([probe, '--volume', source])
    assert metadata['selection']['ready'] and metadata['selection']['selected']['purchase'] == [0]
    assert metadata['files'][0]['inspection']['invoice']['rowCount'] == rows
    assert 'private-self' not in json.dumps(metadata)
    assert len(json.dumps(metadata, ensure_ascii=False).encode('utf8')) < 1024 * 1024
    assert native['single'] and native['batch'] and native['aboveOldLimit'] and native['dedup']
    assert native['clean'] and native['retainedWarning']
    assert native['rows'] == native['batchRows'] == native['unique'] == native['sourceRows'] == rows
    assert native['total'] == native['batchTotal'] == (rows - 2) * 113 and native['tax'] == (rows - 2) * 13

    # Only the first thousand rows are previewed. Validate and warn using
    # every detail in both entry points, without disclosing invoice content.
    def review(tail):
        sample = Workbook(write_only=True)
        page = sample.create_sheet('信息汇总表')
        page.append(['发票号码', '开票日期', '购方识别号', '销方识别号', '购方名称', '销方名称', '商品名称', '金额', '税额', '价税合计'])
        for i in range(1000):
            page.append([str(i), '2026-01-01', 'private-self', 'seller-' + str(i), '匿名本方', '匿名对方', '项目A', 100, 13, 113])
        for tax_id, name, product, amount in tail:
            number = '999' if tax_id == 'private-self' else '1001'
            page.append([number, '2026-01-01', tax_id, 'seller-999', name, '匿名对方', product, amount, 13, amount+13])
        sample.save(source)
        return run([probe, '--review', source])

    distinct = review([('private-self', '匿名本方', '项目B', 100), ('private-self', '匿名本方', '项目A', -100)])
    assert distinct['single'] and distinct['batch'] and not distinct['singleWarning'] and not distinct['batchWarning']
    assert distinct['tickets'] == 1000 and distinct['rows'] == distinct['batchRows'] == 1002
    assert distinct['overlap']
    repeated = review([('private-self', '匿名本方', '项目A', 100)])
    assert repeated['single'] and repeated['batch'] and repeated['previewRows'] == 1000
    assert repeated['amount'] == repeated['batchAmount'] == 100100 and repeated['tickets'] == 1000
    assert repeated['singleWarning'] == repeated['batchWarning'] and '疑似重复' in repeated['singleWarning']
    assert repeated['overlap']
    assert not any(word in repeated['singleWarning'] for word in ('private-self', '匿名本方', '项目A', '999'))
    for tax_id, name in (('other-id', '匿名本方'), ('', '匿名其他')):
        mixed = review([(tax_id, name, '项目B', 25)])
        assert mixed['mixed'] and mixed['mixedBatch'] and not mixed['single'] and not mixed['batch']
    # An invalid formula far beyond the header forces the streaming reader
    # after one good row. Neither the UI nor the analysis may keep that row.
    broken = Workbook()
    broken.active.title = '信息汇总表'
    broken.active.append(['发票号码', '开票日期', '金额', '税额', '购方名称', '销方名称'])
    broken.active.append(['00001', '2026-01-01', 100, 13, '本方', '对方'])
    broken.active.cell(200050, 3, '=1+2')
    broken.save(source)
    failure = run([probe, source])
    assert not failure['ok'] and failure['rows'] == 0 and '公式' in failure['error']
    print(json.dumps({'native': native, 'batchStatus': metadata['files'][0]['status'], 'partialRejected': True}))
