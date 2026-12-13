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
    assert native['rows'] == native['batchRows'] == native['unique'] == native['sourceRows'] == rows
    assert native['total'] == native['batchTotal'] == (rows - 2) * 113 and native['tax'] == (rows - 2) * 13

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
