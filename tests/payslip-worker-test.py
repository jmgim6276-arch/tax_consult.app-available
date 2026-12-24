import base64
import importlib.util
import io
import os
import sys
import tempfile
import unittest
from pathlib import Path
import openpyxl

spec = importlib.util.spec_from_file_location('payslip', Path(__file__).resolve().parents[1] / 'app/payslip_worker.py')
m = importlib.util.module_from_spec(spec)
spec.loader.exec_module(m)


class PayslipTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.path = Path(self.tmp.name) / '工资.xlsx'
        self.book = openpyxl.Workbook()
        self.sheet = self.book.active
        self.sheet.append(['姓名', '邮箱', '工号', '实发', '备注'])
        self.sheet.append(['合成人甲', 'one@example.invalid', 7, 1234.5, '=literal'])
        self.sheet['E2'].data_type = 's'
        self.sheet['C2'].number_format = '00000'
        self.sheet['D2'].number_format = '#,##0.00'
        self.sheet.append(['合成人乙', 'two@example.invalid', '00008', -12.5, '不应泄露'])
        self.book.create_sheet('隐藏工资').sheet_state = 'hidden'
        self.save()

    def save(self):
        self.book.save(self.path)

    def tearDown(self):
        self.book.close()
        self.tmp.cleanup()

    def test_worker_only_returns_authored_messages(self):
        import json
        import subprocess
        import zipfile

        def read_failure(path):
            data = json.dumps(dict(operation='load', path=str(path), runtime=str(self.path.parent))).encode()
            cp = subprocess.run([sys.executable, '-B', m.__file__], input=data, capture_output=True,
                                timeout=30, check=True)
            self.assertNotIn(str(path).encode(), cp.stderr)
            result = json.loads(cp.stdout)
            self.assertFalse(result['ok'])
            return result['error']

        # Force a real openpyxl ValueError at the workbook boundary. Its text includes a path.
        bad = self.path.with_name('anonymous-invalid.xlsx')
        with zipfile.ZipFile(self.path) as source, zipfile.ZipFile(bad, 'w') as output:
            for name in source.namelist():
                data = source.read(name)
                if name == 'xl/worksheets/sheet1.xml':
                    self.assertIn(b'<v>1234.5</v>', data)
                    data = data.replace(b'<v>1234.5</v>', b'<v>not-a-number</v>')
                output.writestr(name, data)
        self.assertEqual(read_failure(bad), '工资表无法读取或生成，请核对文件格式及密码后重试。')
        self.sheet.merge_cells('A4:C4')
        self.save()
        self.assertIn('合并单元格', read_failure(self.path))

    def request(self):
        return dict(path=str(self.path), sha256=m.digest(self.path), sheet=0, nameColumn=0, emailColumn=1,
                    columns=[0, 2, 3, 4], selected=[2], company='合成公司', month='2026年11月',
                    subject='{公司名称} 工资条 {姓名}', body='{姓名}：附件为{工资所属月份}工资条。',
                    displayName='合成公司人事部', purpose='send')

    @unittest.skipUnless(os.environ.get('PAYSLIP_NATIVE_PARSER'), '指定已有 excel-parser.exe 后运行原生兼容回归')
    def test_native_simple_and_exact_fallback(self):
        import zipfile
        from unittest import mock
        parser = Path(os.environ['PAYSLIP_NATIVE_PARSER'])
        self.assertTrue(parser.is_file())
        path = Path(self.tmp.name) / '原生导入.xlsx'
        book = openpyxl.Workbook()
        source = book.active
        source.append(['姓名','工资','比例'])
        source.append(['合成', 1234.5, .12])
        source.append(['其他', 2, 0])
        book.save(path)
        expected = m.read_book(path)
        with mock.patch.object(openpyxl, 'load_workbook', side_effect=AssertionError('普通表应走原生解析')):
            self.assertEqual(m.read_book(path,parser),expected)
        source['B2'].number_format = '#,##0.00'
        source['C2'].number_format = '0.00%'
        source.row_dimensions[3].hidden = True
        book.save(path)
        self.assertEqual(m.read_book(path,parser),m.read_book(path))
        source['B2'].number_format = 'General'
        source['C2'].number_format = 'General'
        source['B2'] = 100
        source.row_dimensions[3].hidden = False
        book.save(path)
        with zipfile.ZipFile(path) as z:
            members = {n:z.read(n) for n in z.namelist()}
        members['xl/worksheets/sheet1.xml'] = members['xl/worksheets/sheet1.xml'].replace(
            b'<v>100</v>',b'<v>9007199254740993</v>')
        with zipfile.ZipFile(path,'w') as z:
            for n,raw in members.items(): z.writestr(n,raw)
        actual = m.read_book(path,parser)
        self.assertEqual(actual,m.read_book(path))
        self.assertEqual(actual['sheets'][0]['rows'][0]['values'][1], '9007199254740993')
        source.merge_cells('B2:C2')
        book.save(path)
        with self.assertRaisesRegex(ValueError,'合并'):
            m.read_book(path,parser)
        book.close()

    def test_blank_tabs_do_not_reject_valid_payroll(self):
        self.book.create_sheet('空白二')
        self.book.create_sheet('空白三')
        self.sheet.cell(12, 1).number_format = '0.00'
        self.save()
        result = m.read_book(self.path)
        self.assertEqual(len(result['sheets']), 1)
        self.assertEqual([row['sourceRow'] for row in result['sheets'][0]['rows']], [2, 3])

    def test_optional_identity_and_hidden_name_email_attachment(self):
        result = m.prepare(dict(self.request(), company='', displayName='', columns=[3],
                                subject='工资条（姓名）', body='请查收（工资所属月份）工资条。'))
        self.assertEqual(result['displayName'], '')
        self.assertEqual(result['mailErrors'], [])
        self.assertEqual(result['previews'][0]['fields'], [['实发', '1,234.50']])
        self.assertEqual(result['messages'][0]['recipient'], 'one@example.invalid')
        with self.assertRaises(ValueError):
            m.prepare(dict(self.request(), columns=[]))

    def test_visible_values_and_individual_attachment(self):
        source = m.read_book(self.path)
        self.assertEqual(len(source['sheets']), 1)
        self.assertEqual(source['sheets'][0]['rows'][0]['values'][2:4], ['00007', '1,234.50'])
        message = m.prepare(self.request())['messages'][0]
        w = openpyxl.load_workbook(io.BytesIO(base64.b64decode(message['attachment'])))
        values = [str(c.value) for row in w.active for c in row if c.value is not None]
        self.assertIn('00007', values)
        self.assertIn('1,234.50', values)
        self.assertNotIn('不应泄露', values)
        self.assertEqual(len(w.sheetnames), 1)
        self.assertTrue(all(c.data_type != 'f' for row in w.active for c in row))
        self.assertEqual(message['sha256'], m.prepare(self.request())['messages'][0]['sha256'])
        w.close()

    def test_source_change_cached_formula_and_external_links(self):
        req = self.request()
        self.sheet['D2'] = '=1+2'
        self.save()
        with self.assertRaisesRegex(ValueError, '来源'):
            m.prepare(req)
        req['sha256'] = m.digest(self.path)
        with self.assertRaisesRegex(ValueError, '缓存'):
            m.prepare(req)

    def test_preview_uses_same_edited_email_and_selected_row(self):
        req = self.request()
        req['columns'] = [0, 1, 3]
        req['edits'] = {'2': {'email': 'changed@example.invalid'}}
        result = m.prepare(req)
        self.assertEqual(result['previews'][0]['fields'][1], ['邮箱', 'changed@example.invalid'])
        self.assertEqual(result['messages'][0]['recipient'], 'changed@example.invalid')
        w = openpyxl.load_workbook(io.BytesIO(base64.b64decode(result['messages'][0]['attachment'])))
        self.assertEqual(w.active['B4'].value, result['previews'][0]['fields'][1][1])
        w.close()

    def test_formula_cached_error_is_blocked(self):
        import zipfile
        self.sheet['D2'] = '=1/0'
        self.save()
        with zipfile.ZipFile(self.path) as z:
            members = {n: z.read(n) for n in z.namelist()}
        members['xl/worksheets/sheet1.xml'] = members['xl/worksheets/sheet1.xml'].replace(b'<c r="D2" s="2"><f>1/0</f><v></v></c>', b'<c r="D2" s="2" t="e"><f>1/0</f><v>#DIV/0!</v></c>')
        with zipfile.ZipFile(self.path, 'w') as z:
            for n, data in members.items(): z.writestr(n, data)
        self.assertTrue(m.read_book(self.path)['sheets'][0]['rows'][0]['error'])
        with self.assertRaises(ValueError): m.prepare(self.request())

    def test_hidden_rows_and_dates(self):
        self.sheet.row_dimensions[3].hidden = True
        import datetime
        self.sheet['D2'] = datetime.date(2026, 11, 6)
        self.sheet['D2'].number_format = 'yyyy-mm-dd'
        self.save()
        rows = m.read_book(self.path)['sheets'][0]['rows']
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]['sourceRow'], 2)
        self.assertEqual(rows[0]['values'][3], '2026-11-06')

    def test_mapping_duplicates_and_unknown_rows(self):
        req = self.request()
        req['emailColumn'] = 0
        with self.assertRaises(ValueError):
            m.prepare(req)
        req = self.request()
        req['selected'] = [2, 3]
        req['edits'] = {'3': {'email': 'one@example.invalid'}}
        with self.assertRaisesRegex(ValueError, '相同'):
            m.prepare(req)
        req = self.request()
        req['selected'] = [999]
        with self.assertRaisesRegex(ValueError, '失效'):
            m.prepare(req)

    def test_columns_templates_and_literal_cells(self):
        req = self.request()
        req['columns'] = [0]
        msg = m.prepare(req)['messages'][0]
        w = openpyxl.load_workbook(io.BytesIO(base64.b64decode(msg['attachment'])))
        self.assertEqual(w.active.max_row, 3)
        w.close()
        for key, value in [('body', '{未知}'), ('subject', 'x\r\nBcc:other'), ('month', '2026年99月')]:
            bad = dict(req, **{key: value})
            with self.assertRaises(ValueError):
                m.prepare(bad)
        req['columns'] = [2]
        self.assertEqual(m.prepare(req)['previews'][0]['fields'], [['工号', '00007']])

    def test_merged_unknown_format_and_errors_are_visible(self):
        self.sheet['D2'].number_format = '$0.00'
        self.save()
        self.assertTrue(m.read_book(self.path)['sheets'][0]['rows'][0]['error'])
        self.sheet.merge_cells('A2:B2')
        self.save()
        with self.assertRaisesRegex(ValueError, '合并'):
            m.read_book(self.path)

    def test_mail_unicode_limits_aliases_and_single_pass(self):
        mapping = {'姓名': '员工（公司名称）', '公司名称': '合成公司', '工资所属月份': '2026年11月'}
        self.assertEqual(m.expand_mail('{姓名}(工资所属月份)（公司名称）', mapping, 50, '邮件标题', True),
                         '员工（公司名称）2026年11月合成公司')
        self.assertEqual(m.expand_mail('😀'*50, mapping, 50, '邮件标题', True), '😀'*50)
        self.assertEqual(len(m.expand_mail('文'*499+'\r\n', mapping, 500, '邮件正文')), 500)
        for source, limit, label in [('😀'*51,50,'邮件标题'), ('文'*501,500,'邮件正文'),
                                      ('（未知）',50,'邮件标题'), ('{姓名',50,'邮件标题'),
                                      ('（姓名',50,'邮件标题'), ('(姓名）',50,'邮件标题')]:
            with self.assertRaises(ValueError): m.expand_mail(source,mapping,limit,label,single_line=label=='邮件标题')
        with self.assertRaisesRegex(ValueError,'换行'):
            m.expand_mail('{姓名}',dict(mapping,姓名='甲\r\nBcc:other'),50,'邮件标题',True)
        with self.assertRaises(ValueError):
            m.expand_mail('{姓名}',dict(mapping,姓名='甲\nother'),50,'任意文案',single_line=True)

    def test_export_independent_of_mail_and_preview_explains_errors(self):
        req=dict(self.request(),purpose='export',displayName='',subject='x'*51,body='{未知}')
        exported=m.prepare(req)
        self.assertEqual(len(exported['messages']),1)
        self.assertEqual(exported['messages'][0]['subject'],'')
        req['purpose']='preview'
        preview=m.prepare(req)
        self.assertEqual(preview['messages'][0]['sha256'],exported['messages'][0]['sha256'])
        self.assertGreaterEqual(len(preview['mailErrors']),2)
        req['purpose']='send'
        with self.assertRaises(ValueError):m.prepare(req)

    def test_later_employee_expanded_limit_and_display_name(self):
        req=dict(self.request(),selected=[2,3],subject='{姓名}')
        req['edits']={'3':{'name':'长'*51}}
        with self.assertRaisesRegex(ValueError,'第3行.*超出1字'):m.prepare(req)
        for display in ['名'*41, '名称\r\nBcc:injection', 'x\x7f']:
            with self.assertRaises(ValueError):m.prepare(dict(self.request(),displayName=display))

    def test_complete_filename_bounds_preserve_identity_and_unique_row(self):
        req = dict(self.request(), company='公司'*60, selected=[2,3], subject='工资条', body='请查收。',
                   edits={'2': {'name':'员工'*60}, '3': {'name':'员工'*60}})
        sent = m.prepare(req)['messages']
        preview = m.prepare(dict(req,purpose='preview'))['messages']
        exported = m.prepare(dict(req,purpose='export'))['messages']
        self.assertNotEqual(sent[0]['filename'], sent[1]['filename'])
        for index, item in enumerate(sent):
            filename = item['filename']
            self.assertLessEqual(len(filename),160)
            self.assertLessEqual(len(filename.encode('utf8')),240)
            self.assertIn('公司',filename)
            self.assertIn('员工',filename)
            self.assertTrue(filename.endswith('_%d.xlsx' % item['sourceRow']))
            self.assertEqual(filename,preview[index]['filename'])
            self.assertEqual(filename,exported[index]['filename'])
        for bad in ['.alice@example.invalid','alice.@example.invalid','a@-bad.example','a@bad-.example']:
            self.assertFalse(m.email_valid(bad))
        self.assertNotIn('\x85',m.attachment_filename('公司\x85','2026年11月','员工',2))

    def test_mail_control_characters_before_and_after_substitution(self):
        mapping={'姓名':'甲\x00','公司名称':'公司','工资所属月份':'月份'}
        for title in [True,False]:
            for text in ['正文\x00','正文\x7f','{姓名}']:
                with self.assertRaisesRegex(ValueError,'控制字符'):
                    m.expand_mail(text,mapping,500,'邮件',title)
        self.assertEqual(m.expand_mail('甲\r\n乙\t丙',mapping,500,'邮件'), '甲\n乙\t丙')
        with self.assertRaises(ValueError):m.expand_mail('甲\t乙',mapping,50,'邮件',True)
        with self.assertRaises(ValueError):m.prepare(dict(self.request(),displayName='人事\u2028部'))


if __name__ == '__main__':
    unittest.main(verbosity=2)
