"""The local invoice worker must not forward parser or library diagnostics."""
import json
from pathlib import Path
import subprocess
import sys
import unittest

APP = Path(__file__).resolve().parents[1] / "app"
sys.path.insert(0, str(APP))
import invoicebatch_worker as worker
from invoicebatch_model import validate_records


class InvoiceFeedbackTest(unittest.TestCase):
    def test_non_business_failures_are_not_exposed(self):
        # UnicodeDecodeError is a ValueError. It must not cross the JSON boundary.
        result = subprocess.run([sys.executable, "-B", str(APP / "invoicebatch_worker.py")],
                                input=b"\xffprivate", capture_output=True, timeout=10)
        message = json.loads(result.stdout)
        self.assertFalse(message["ok"])
        self.assertNotIn("private", message["error"])
        self.assertRegex(message["error"], "[一-龥]")
        self.assertNotIn("codec", message["error"])

    def test_only_authored_messages_are_preserved(self):
        for diagnostic in (ValueError("bad format in private.xlsx"),
                           UnicodeDecodeError("utf8", b"x", 0, 1, "private"),
                           RuntimeError("Traceback: private.py")):
            self.assertNotIn("private", worker.customer_message(diagnostic))
        with self.assertRaises(ValueError) as failure:
            worker.checked_inputs({"inputs": []})
        self.assertIn("100", worker.customer_message(failure.exception))

    def test_reimbursement_uses_row_not_filename(self):
        from invoicebatch_reimbursement import prepare
        with self.assertRaises(ValueError) as failure:
            prepare([{"fields": {}, "path": "private.pdf"}], {})
        message = worker.customer_message(failure.exception)
        self.assertIn("第1项", message)
        self.assertIn("价税合计", message)
        self.assertNotIn("private", message)

    def test_review_uses_chinese_labels(self):
        item = {"fields": {"total": "?"}}
        validate_records([item])
        self.assertIn("金额格式异常：价税合计", item["warnings"])


if __name__ == "__main__":
    unittest.main()
