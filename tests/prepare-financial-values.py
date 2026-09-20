"""Synthetic #22 inputs only; requires development openpyxl/reportlab."""
import importlib.util
from pathlib import Path
import sys

import openpyxl
from reportlab.pdfgen import canvas
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.cidfonts import UnicodeCIDFont
from reportlab.lib.pdfencrypt import StandardEncryption


def pdf(workbook, target, encrypted=False):
    pdfmetrics.registerFont(UnicodeCIDFont('STSong-Light'))
    c = canvas.Canvas(str(target), pagesize=(1100, 720),
                      encrypt=StandardEncryption('synthetic-test-only') if encrypted else None)
    for sheet in workbook:
        c.setFont('STSong-Light', 11)
        for row in sheet:
            for cell in row:
                if cell.value is None:
                    continue
                y = 680 - (cell.row - 1) * 25
                # Fixed, separated columns keep both four-column halves legible.
                if cell.row <= 2:
                    x = {1:30, 3:370, 4:950, 8:950}.get(cell.column, 30)
                    c.drawString(x, y, str(cell.value))
                else:
                    right = [230, 270, 380, 490, 760, 810, 920, 1030][cell.column-1]
                    value = format(cell.value, '.2f') if isinstance(cell.value, (int, float)) else str(cell.value)
                    if not isinstance(cell.value,(int,float)) or cell.column in (1,5): c.drawRightString(right,y,value)
                    else: c.drawCentredString(right,y,value)
        c.showPage()
    c.save()


def main(out):
    out.mkdir(parents=True, exist_ok=True)
    spec = importlib.util.spec_from_file_location('content_fixtures', Path(__file__).with_name('prepare-financial-content-audit.py'))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    module.write_fixtures(out)
    changes = {'zero':0, 'blank':None, 'invalid':'金额待核对', 'dash':'—'}
    for name, value in changes.items():
        w = openpyxl.load_workbook(out/'A.xlsx')
        w['利润表']['C10'] = value
        w.save(out/(name+'.xlsx'))
    for name in ['missing','revenue-zero','profit-zero','unknown-unit','absent-unit','reordered','missing-sheet']:
        w = openpyxl.load_workbook(out/'A.xlsx')
        s = w['利润表']
        if name == 'missing': s.delete_rows(10)
        elif name == 'revenue-zero': s['C4'] = 0
        elif name == 'profit-zero': s['C16'] = 0
        elif name == 'unknown-unit': s['D2'] = '单位：千元'
        elif name == 'absent-unit': s['D2'] = None
        elif name == 'missing-sheet': del w['利润表']
        else:
            values = list(s.values)[5:10]
            for i, row in enumerate(reversed(values), 6):
                for j, value in enumerate(row, 1): s.cell(i,j,value)
        w.save(out/(name+'.xlsx'))
    for path in sorted(out.glob('*.xlsx')):
        if path.stem == 'damaged': continue
        pdf(openpyxl.load_workbook(path),path.with_suffix('.pdf'))
    pdf(openpyxl.load_workbook(out/'A.xlsx'),out/'encrypted.pdf',True)
    c = canvas.Canvas(str(out/'scanned.pdf'))
    c.rect(20,20,300,400,fill=1)  # Image-only/no-text class: deliberately no text layer.
    c.save()
    (out/'damaged.pdf').write_bytes(b'%PDF-1.7\ninvalid synthetic payload')
    (out/'damaged.xlsx').write_bytes(b'invalid synthetic workbook')
    print('Prepared synthetic value-state Excel/PDF fixtures.')


if __name__ == '__main__':
    main(Path(sys.argv[1]))
