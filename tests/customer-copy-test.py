"""Check customer-facing text. Only read source and bundled metadata, never user documents."""
from pathlib import Path
import html
import os
import re
import unittest

ROOT = Path(__file__).resolve().parents[1]
WORD = "原版"
SOURCE_TYPES = {".cpp", ".h", ".ui", ".qrc", ".json", ".html", ".css", ".qss",
                ".py", ".js", ".txt", ".ts", ".qml", ".xml", ".nsi", ".nsh", ".rs"}
SOURCES = ("app", "packaging", "updater/src")


def forbidden(text):
    # Include escaped JSON literals, UI entity references and version-preservation text.
    literal = re.sub(r"\\u([A-Fa-f0-9]{4})", lambda m: chr(int(m[1], 16)), text)
    return WORD in html.unescape(literal)


class CustomerCopy(unittest.TestCase):
    def test_detector(self):
        for value in ("原版", r"\u539f\u7248", "&#21407;&#29256;"):
            self.assertTrue(forbidden(value))
        self.assertFalse(forbidden("模板"))

    def test_shipped_text(self):
        issues = []
        for folder in SOURCES:
            for path in (ROOT / folder).rglob("*"):
                if path.suffix.lower() not in SOURCE_TYPES or not path.is_file():
                    continue
                # Historical preview provenance records are not part of the UI or deliverable.
                if path.relative_to(ROOT).as_posix() == "app/assets/report-previews/provenance.json":
                    continue
                data = path.read_bytes()
                if not any(t in data for t in (WORD.encode(), b"\\u539", b"&#", WORD.encode("utf-16-le"))):
                    continue
                text = data.decode("utf-16" if data.startswith(b"\xff\xfe") else "utf-8-sig", errors="replace")
                if forbidden(text):
                    issues.append(path.relative_to(ROOT).as_posix())
        self.assertEqual(sorted(issues), [])


    def test_no_raw_diagnostics_in_exports_or_installer(self):
        for name in ("nativereportrenderer.cpp", "nativepresentationwriter.cpp",
                     "smarttaxtabulario.cpp", "historicalchartcompiler.cpp"):
            text = (ROOT / "app" / name).read_text("utf-8-sig")
            self.assertNotRegex(text, r"\.(?:errorString|what)\s*\(", name)
        save = (ROOT / "app/report-center-exchange.js").read_text("utf-8-sig")
        self.assertNotRegex(save, r"error\.message|String\(error\)")
        self.assertIn("当前填写内容仍保留", save)
        self.assertNotRegex(save, r"\balert\s*\(")
        self.assertIn("showModal", save)
        self.assertIn("report-save-error", save)
        self.assertIn("CustomerPromptStyle::Policy", (ROOT / "app/main.cpp").read_text("utf-8-sig"))
        setup = (ROOT / "packaging/unified-tester.nsi").read_text("utf-8-sig")
        self.assertNotRegex(setup, r"(?im)^\s*MessageBox[^\n]*\$(?:[0-9]|INSTDIR)")

    def test_no_success_only_notices(self):
        retired = {
            "analysisworkspace.cpp": ("名称显示设置已更新", "财务 HTML 已生成", "已生成并调用默认程序打开"),
            "smarttaxworkspace.cpp": ("已清空当前结果", "已复制当前测算结果", "模板已保存", "测算单已保存"),
            "libraryworkspace.cpp": ("副本已保存",),
            "payslippanel.h": ("本批已清空", "工资条已保存至"),
            "capitalreductionpanel.cpp": ("测算结果已清空",),
            "updateclient.cpp": ("版本和显示信息已复制",),
        }
        for name, messages in retired.items():
            text = (ROOT / "app" / name).read_text("utf-8-sig")
            for message in messages:
                with self.subTest(file=name, message=message):
                    self.assertFalse(message in text, msg=name + " still reports routine success")

    def test_template_migration(self):
        for script in ("migrate-original-library", "package-capital-assessment", "package-loan-interest-80",
                       "stage-affiliation-package"):
            self.assertFalse(forbidden((ROOT / "scripts" / (script + ".py")).read_text("utf-8-sig")), script)

    @unittest.skipUnless(os.environ.get("SYY_COPY_TEST_PROGRAM"), "requires the staged runtime")
    def test_staged_copy(self):
        program = Path(os.environ["SYY_COPY_TEST_PROGRAM"])
        for relative in ("library/index.json", "assets/smart-tax/source-hover.json", "minimum-wage/regions.json"):
            self.assertFalse(forbidden((program / relative).read_text("utf-8-sig")), relative)
        data = (program / "caishui-ui-shell.exe").read_bytes()
        for codec in ("utf-8", "utf-16-le"):
            self.assertEqual(data.count(WORD.encode(codec)), 0, codec)


if __name__ == "__main__":
    unittest.main()
