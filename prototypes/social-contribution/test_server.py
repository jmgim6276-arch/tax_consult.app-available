import json
import threading
import tempfile
import unittest
from pathlib import Path
from http.server import ThreadingHTTPServer
from urllib.error import HTTPError
from urllib.request import Request, urlopen
from unittest.mock import patch

import server


class SocialContributionTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.data = server.load_data()
        cls.shanghai = cls.data["regions"][0]
        cls.http = ThreadingHTTPServer(("127.0.0.1", 0), server.Handler)
        cls.thread = threading.Thread(target=cls.http.serve_forever, daemon=True)
        cls.thread.start()
        cls.origin = f"http://127.0.0.1:{cls.http.server_port}"

    @classmethod
    def tearDownClass(cls):
        cls.http.shutdown()
        cls.http.server_close()
        cls.thread.join(timeout=3)

    def post(self, payload):
        request = Request(
            self.origin + "/api/public/calculate",
            data=json.dumps(payload).encode("utf-8"),
            headers={"Content-Type": "application/json"},
            method="POST",
        )
        return urlopen(request)

    def test_shanghai_original_window_values(self):
        result = server.calculate_region(self.shanghai)
        self.assertEqual((result["socialBase"], result["housingBase"]), (7546, 2690))
        self.assertEqual(
            (result["employeeSocial"], result["employeeHousing"], result["employerTotal"]),
            (792.33, 188.3, 2275.52),
        )
        self.assertEqual(result["rows"][3]["employee"], None)
        self.assertEqual(result["rows"][4]["employee"], None)
        self.assertEqual(result["rows"][6]["employee"], 0)

    def test_recorded_regions_match_reference_with_cent_rounding(self):
        self.assertEqual(len(self.data["regions"]), 38)
        for region in self.data["regions"]:
            with self.subTest(region=region["name"]):
                result = server.calculate_region(region)
                for row in result["rows"]:
                    recorded = region["source_display"]["amounts_yuan"][row["key"]]
                    for side in ("employee", "employer"):
                        expected = recorded[side]
                        if expected is None:
                            self.assertIsNone(row[side])
                        else:
                            self.assertLessEqual(abs(row[side] - expected), 0.055)
                totals = region["source_display"]["totals_yuan"]
                for source_key, result_key in (
                    ("employee_social", "employeeSocial"),
                    ("employee_housing", "employeeHousing"),
                    ("employer_all", "employerTotal"),
                ):
                    self.assertLessEqual(abs(result[result_key] - totals[source_key]), 0.055)

    def test_salary_bounds_and_white_rate_override(self):
        at_zero = server.calculate_region(self.shanghai, 0)
        at_lower = server.calculate_region(self.shanghai, 7546)
        above_upper = server.calculate_region(self.shanghai, 1000000)
        self.assertEqual(at_zero["socialBase"], 7546)
        self.assertEqual(at_zero["housingBase"], 2690)
        self.assertEqual(at_lower["socialBase"], 7546)
        self.assertEqual(above_upper["socialBase"], 37731)
        self.assertEqual(above_upper["housingBase"], 36921)

        rates = json.loads(json.dumps(self.shanghai["rates_percent"]))
        rates["pension"]["employee"] = 9
        changed = server.calculate_region(self.shanghai, rates_percent=rates)
        self.assertEqual(changed["rows"][0]["employee"], 679.14)
        self.assertEqual(changed["employeeSocial"], 867.79)

    def test_public_api_uses_selected_version_and_rejects_invalid_salary(self):
        with urlopen(self.origin + "/api/public/regions/region-001") as response:
            region = json.load(response)
        self.assertEqual(region["version"], 1)
        payload = {"region_id": region["id"], "region_version": region["version"], "monthly_salary": 10000}
        with self.post(payload) as response:
            calculated = json.load(response)
        self.assertEqual(calculated["socialBase"], 10000)
        self.assertEqual(calculated["housingBase"], 10000)
        self.assertEqual(calculated["region_version"], 1)

        for invalid, status in ((-1, 400), ("10000", 400)):
            with self.subTest(invalid=invalid), self.assertRaises(HTTPError) as error:
                self.post({**payload, "monthly_salary": invalid})
            self.assertEqual(error.exception.code, status)
        with self.assertRaises(HTTPError) as error:
            self.post({**payload, "region_version": 0})
        self.assertEqual(error.exception.code, 409)

    def test_technician_update_uses_selected_data_file_and_increments_version(self):
        with tempfile.TemporaryDirectory() as directory:
            data_file = Path(directory) / "regions.json"
            data_file.write_text(json.dumps(self.data, ensure_ascii=False), encoding="utf-8")
            region = self.shanghai
            bases = json.loads(json.dumps(region["bases"]))
            bases["social"]["min"] = 8000
            payload = {
                "version": 1,
                "effective_from": region["effective_from"],
                "effective_to": region["effective_to"],
                "review_status": region["review_status"],
                "bases": bases,
                "rates_percent": region["rates_percent"],
            }
            request = Request(
                self.origin + "/api/regions/region-001",
                data=json.dumps(payload, ensure_ascii=False).encode("utf-8"),
                headers={"Content-Type": "application/json"},
                method="PUT",
            )
            with patch.object(server, "DATA_FILE", data_file):
                with urlopen(request) as response:
                    updated = json.load(response)["region"]
                self.assertEqual(updated["version"], 2)
                self.assertEqual(updated["bases"]["social"]["min"], 8000)
                self.assertEqual(server.load_data()["regions"][0]["version"], 2)
                with self.assertRaises(HTTPError) as error:
                    urlopen(request)
                self.assertEqual(error.exception.code, 409)
            self.assertNotIn("version", self.shanghai)


if __name__ == "__main__":
    unittest.main()
