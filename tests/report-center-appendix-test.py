"""Anonymous workbook fixtures exercise the real worker and appendix presenter."""
import datetime
import importlib.util
import json
import os
import re
from pathlib import Path
import subprocess
import tempfile
import unittest
import zipfile
from openpyxl import Workbook

ROOT = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location("appendix", ROOT / "app/report-center-appendix.py")
appendix = importlib.util.module_from_spec(spec)
spec.loader.exec_module(appendix)


class AppendixTest(unittest.TestCase):
    def test_native_merge_ranges_keep_blank_coordinates(self):
        for merges in ([], ["A1:C1"], ["A1:C1", "A3:B4"]):
            with self.subTest(merges=merges):
                workbook = Workbook(); sheet = workbook.active
                sheet["A1"] = "合并标题"; sheet["A2"] = 0; sheet["C2"] = "普通单元格"; sheet["C4"] = "末格"
                for area in merges: sheet.merge_cells(area)
                workbook.save(self.path)
                result = appendix.run(dict(parser=self.parser, path=str(self.path), requestId="native-merges", includeNative=True))
                blocks = result["nativeBlocks"]
                notes = [b["text"] for b in blocks if b["kind"] == "paragraph"]
                if merges:
                    expected = "原合并区域：" + "、".join(merges) + "；值保留在原起始单元格。"
                    self.assertIn(expected, notes); self.assertIn(expected, result["html"])
                else:
                    self.assertFalse(any("原合并区域：" in n for n in notes))
                rows = next(b["rows"] for b in blocks if b["kind"] == "table")
                self.assertEqual((len(rows), len(rows[0])), (5, 4))
                self.assertEqual(rows[1][1]["text"], "合并标题")
                self.assertEqual([rows[1][c]["text"] for c in (2, 3)], ["", ""])
                self.assertEqual(rows[2][1]["text"], "0"); self.assertEqual(rows[2][2]["text"], "")
                self.assertEqual(rows[4][3]["text"], "末格")

    def test_native_preserves_unavailable_merge_metadata_notice(self):
        workbook = dict(sheets=[dict(name="旧格式表", lastRow=1, lastColumn=1, cells=[])])
        blocks = []; content, _ = appendix.render(workbook, {}, "", False, native=blocks)
        note = "按原单元格值展示；此格式的原行列隐藏状态、合并与显示格式未取得。公式不重新计算。"
        self.assertIn(note, content)
        self.assertTrue(any(b.get("text") == note for b in blocks))

    def test_html_does_not_display_format_codes(self):
        result = appendix.run(dict(parser=self.parser, path=str(self.path), requestId="no-format-code"))
        self.assertNotIn("class='cell-format'", result["html"])
        self.assertNotIn("格式：0.00%", result["html"])

    def test_native_tables_come_from_all_original_sheets(self):
        result = appendix.run(dict(parser=self.parser, path=str(self.path), requestId="native", includeNative=True))
        blocks = result["nativeBlocks"]
        tables = [b["rows"] for b in blocks if b["kind"] == "table"]
        self.assertEqual(len(tables), 3)
        self.assertEqual(tables[0][1][1]["text"], "匿名测试企业")
        self.assertEqual(tables[0][1][2]["text"], "001234")
        self.assertEqual(tables[0][1][3]["text"], "0")
        self.assertEqual(tables[0][1][4]["text"], "-12.5")
        self.assertEqual(tables[0][2][2]["text"], "公式无缓存值（未重算）")
        self.assertEqual(tables[0][2][0]["text"], "2（原隐藏）")
        self.assertEqual(tables[1][3][3]["text"], "完整保留末单元格")
        self.assertTrue(any(b.get("text") == "未参与分析的表" for b in blocks))
        self.assertTrue(any(b.get("text") == "空表" for b in blocks))

    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.path = Path(self.temp.name) / "anonymous.xlsx"
        workbook = Workbook()
        sheet = workbook.active
        sheet.title = "原始数据"
        sheet.append(["匿名测试企业", "001234", 0, -12.5, True])
        sheet.append([datetime.datetime(2025, 12, 31), "=SUM(C1:D1)", "<script>alert(1)</script>", 12.5])
        sheet["D2"].number_format = "0.00%"
        sheet.row_dimensions[2].hidden = True
        sheet.column_dimensions["B"].hidden = True
        sheet.merge_cells("A4:C4")
        sheet["A4"] = "合并标题"
        hidden = workbook.create_sheet("未参与分析的表")
        hidden.sheet_state = "veryHidden"
        hidden["C3"] = "完整保留末单元格"
        workbook.create_sheet("空表")
        workbook.save(self.path)
        self.parser = os.environ["SYY_EXCEL_PARSER_PATH"]

    def parse(self, parser, include=None):
        request = dict(schemaVersion=1, requestId="appendix-contract", path=str(self.path))
        if include is not None:
            request["includePresentation"] = include
        process = subprocess.run([parser], input=json.dumps(request).encode(), capture_output=True, check=True)
        response = json.loads(process.stdout)
        self.assertEqual(response["status"], "ok", response)
        return response

    def test_default_worker_response_remains_identical(self):
        self.remove_date()
        old = self.parse(os.environ["PHASE1_EXCEL_PARSER"])
        new = self.parse(self.parser)
        self.assertEqual(new, old)
        self.assertEqual(new, self.parse(self.parser, False))

    def test_presentation_is_additive_and_source_values_unchanged(self):
        self.remove_date()
        raw = self.parse(self.parser)
        result = self.parse(self.parser, True)
        for old, new in zip(raw["workbook"]["sheets"], result["workbook"]["sheets"]):
            presentation = new.pop("presentation")
            self.assertEqual(new, old)
            if old["name"] == "原始数据":
                self.assertEqual(presentation["formulas"][0]["formula"], "SUM(C1:D1)")

    def remove_date(self):
        from openpyxl import load_workbook
        workbook=load_workbook(self.path)
        workbook.active['A2']='2025-12-31'
        workbook.save(self.path)

    def test_full_sheets_hidden_metadata_and_formula_without_cache(self):
        result = appendix.run(dict(parser=self.parser, path=str(self.path), requestId="fixture"))
        self.assertEqual(result["sheets"], 3)
        for value in ["未参与分析的表", "完整保留末单元格", "原深度隐藏工作表", "空表", "原隐藏", "公式无缓存值", "001234", "-12.5", "2025-12-31", "A4:C4"]:
            self.assertIn(value, result["html"])
        self.assertNotIn("class='cell-format'", result["html"])
        self.assertIn("&lt;script&gt;", result["html"])
        self.assertNotIn("<script>", result["html"])

    def test_privacy_applies_to_source_cells_and_metadata(self):
        result = appendix.run(dict(parser=self.parser, path=str(self.path), requestId="privacy", hideCompany=True, company="匿名测试企业"))
        self.assertNotIn("匿名测试企业", result["html"])
        self.assertIn("****公司", result["html"])

    def test_old_worker_is_readable_without_fabricated_metadata(self):
        self.remove_date()
        result = appendix.run(dict(parser=os.environ["PHASE1_EXCEL_PARSER"], path=str(self.path), requestId="old"))
        self.assertEqual(result["sheets"], 3)
        self.assertIn("公式无缓存值", result["html"])

    def test_formula_cached_zero_is_not_missing(self):
        replacement = self.path.with_name("cached.xlsx")
        with zipfile.ZipFile(self.path) as source, zipfile.ZipFile(replacement, "w") as target:
            for entry in source.infolist():
                data = source.read(entry.filename)
                if entry.filename == "xl/worksheets/sheet1.xml":
                    data, count = re.subn(rb"(<f>SUM\(C1:D1\)</f>)<v(?:></v>|\s*/>)", rb"\1<v>0</v>", data)
                    self.assertEqual(count, 1)
                target.writestr(entry, data)
        result = appendix.run(dict(parser=self.parser, path=str(replacement), requestId="cached"))
        self.assertIn("data-cell='B2'>0<details>", result["html"])
        self.assertNotIn("公式无缓存值", result["html"])

    def test_both_date_systems_time_and_plain_number(self):
        from openpyxl.utils.datetime import CALENDAR_MAC_1904, CALENDAR_WINDOWS_1900
        for epoch in (CALENDAR_WINDOWS_1900, CALENDAR_MAC_1904):
            workbook=Workbook();workbook.epoch=epoch
            workbook.active.append([datetime.datetime(2025,12,31,12,34,56),datetime.time(6,30),46022])
            workbook.active['B1'].number_format='h:mm:ss'
            workbook.save(self.path)
            result=appendix.run(dict(parser=self.parser,path=str(self.path),requestId='dates'))
            self.assertIn('2025-12-31 12:34:56',result['html'])
            self.assertIn("data-cell='B1'>06:30:00",result['html'])
            self.assertIn("data-cell='C1'>46022",result['html'])

    def test_formula_empty_string_cache_is_distinct_from_missing(self):
        workbook=Workbook()
        for column in ('A','B','C'):
            workbook.active[column+'1']='=IF(TRUE,"","")'
        workbook.save(self.path)
        replacement=self.path.with_name('empty-cache.xlsx')
        with zipfile.ZipFile(self.path) as source,zipfile.ZipFile(replacement,'w') as target:
            for entry in source.infolist():
                data=source.read(entry.filename)
                if entry.filename=='xl/worksheets/sheet1.xml':
                    data,count=re.subn(rb'<c r="A1">',b'<c r="A1" t="str">',data)
                    self.assertEqual(count,1)
                    data,count=re.subn(rb'(<c r="B1">.*?</f>)<v(?:></v>|\s*/>)',rb'\1',data)
                    self.assertEqual(count,1)
                    data,count=re.subn(rb'(<c r="C1">.*?</f>)<v(?:></v>|\s*/>)',rb'\1<v>0</v>',data)
                    self.assertEqual(count,1)
                target.writestr(entry,data)
        result=appendix.run(dict(parser=self.parser,path=str(replacement),requestId='empty-cache'))
        self.assertIn("data-cell='A1'><details><summary>公式（缓存值）",result['html'])
        self.assertIn("data-cell='B1'>公式无缓存值（未重算）",result['html'])
        self.assertIn("data-cell='C1'>0<details>",result['html'])

    def test_midnight_time_in_both_date_systems(self):
        from openpyxl.utils.datetime import CALENDAR_MAC_1904,CALENDAR_WINDOWS_1900
        for epoch in (CALENDAR_WINDOWS_1900,CALENDAR_MAC_1904):
            workbook=Workbook();workbook.epoch=epoch
            workbook.active.append([0,datetime.time(0,0),datetime.datetime(2025,12,31),0])
            for column in ('A','B'):workbook.active[column+'1'].number_format='h:mm:ss'
            workbook.save(self.path)
            result=appendix.run(dict(parser=self.parser,path=str(self.path),requestId='midnight'))
            for column in ('A','B'):
                self.assertIn("data-cell='"+column+"1'>00:00:00",result['html'])
            self.assertIn("data-cell='C1'>2025-12-31",result['html'])
            self.assertIn("data-cell='D1'>0",result['html'])

    def test_default_date_failure_is_not_changed(self):
        request=dict(schemaVersion=1,requestId='default-date',path=str(self.path))
        responses=[]
        for parser in (os.environ['PHASE1_EXCEL_PARSER'],self.parser):
            responses.append(json.loads(subprocess.run([parser],input=json.dumps(request).encode(),capture_output=True,check=True).stdout))
        self.assertEqual(responses[0],responses[1])
        self.assertEqual(responses[1]['error']['message'],'Excel 日期数值无效')
        self.assertEqual(appendix.run(dict(parser=self.parser,path=str(self.path),requestId='date-display'))['status'],'ok')


if __name__ == "__main__":
    unittest.main(verbosity=2)
