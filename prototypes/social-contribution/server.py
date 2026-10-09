"""Local, editable demonstration API for the extracted regional parameters.

Run: python server.py, then open http://127.0.0.1:8765/
This is a local prototype; production use needs authentication and publication review.
"""

import argparse
import json
import os
import re
import threading
from decimal import Decimal, ROUND_HALF_UP
from datetime import datetime, timezone
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import urlparse


ROOT = Path(__file__).resolve().parent
DATA_FILE = ROOT.parents[1] / "app" / "assets" / "social-contribution" / "regions.json"
LOCK = threading.Lock()
STATIC = {
    "/panel.html": ("panel.html", "text/html; charset=utf-8"),
    "/front.html": ("front.html", "text/html; charset=utf-8"),
    "/styles.css": ("styles.css", "text/css; charset=utf-8"),
    "/common.js": ("common.js", "text/javascript; charset=utf-8"),
    "/panel.js": ("panel.js", "text/javascript; charset=utf-8"),
    "/front.js": ("front.js", "text/javascript; charset=utf-8"),
    "/front.css": ("front.css", "text/css; charset=utf-8"),
}
ITEMS = ("pension", "medical", "unemployment", "injury", "maternity", "housing", "supplementary_housing")
ITEM_NAMES = ("养老保险", "医疗保险", "失业保险", "工伤保险", "生育保险", "基本住房公积金", "补充住房公积金")


def load_data():
    return json.loads(DATA_FILE.read_text(encoding="utf-8"))


def public_region(region):
    result = {key: region[key] for key in ("id", "name", "review_status", "effective_from", "effective_to", "bases", "rates_percent")}
    result["version"] = region.get("version", 1)
    return result


def valid_date(value):
    return value is None or (isinstance(value, str) and bool(re.fullmatch(r"\d{4}-\d{2}-\d{2}", value)))


def valid_number(value, allow_none=False):
    return (allow_none and value is None) or (type(value) in (int, float) and 0 <= value <= 1000000)


def valid_rate(value, allow_none=False):
    return (allow_none and value is None) or (
        valid_number(value) and value <= 100 and Decimal(str(value)) * 100 % 1 == 0
    )


def validate(payload):
    if not isinstance(payload, dict):
        return "请求数据必须是对象"
    if not isinstance(payload.get("version"), int):
        return "缺少版本号"
    if any(key not in payload for key in ("effective_from", "effective_to", "review_status", "bases", "rates_percent")):
        return "缺少必要字段"
    if payload.get("review_status") not in ("待核实适用期", "已复核", "已停用"):
        return "状态无效"
    if not valid_date(payload.get("effective_from")) or not valid_date(payload.get("effective_to")):
        return "日期须为 YYYY-MM-DD"
    if payload.get("effective_from") and payload.get("effective_to") and payload["effective_from"] > payload["effective_to"]:
        return "失效日期不能早于生效日期"
    bases = payload.get("bases")
    rates = payload.get("rates_percent")
    if not isinstance(bases, dict) or not isinstance(rates, dict):
        return "缺少基数或比例"
    for group in ("social", "housing"):
        values = bases.get(group)
        if not isinstance(values, dict) or not valid_number(values.get("min")) or not valid_number(values.get("max")):
            return f"{group} 基数须为非负数"
        if any(Decimal(str(values[side])) * 100 % 1 != 0 for side in ("min", "max")):
            return f"{group} 基数须精确到分"
        if values["min"] > values["max"]:
            return f"{group} 最低基数不能超过最高基数"
    for item in ITEMS:
        values = rates.get(item)
        if not isinstance(values, dict):
            return f"缺少 {item} 比例"
        for side in ("employee", "employer"):
            value = values.get(side)
            if not valid_rate(value, allow_none=True):
                return f"{item} 的 {side} 比例须在 0–100% 之间、最多两位小数，或留空"
    return None


def validate_calculation(payload, region):
    if not isinstance(payload, dict):
        return "请求数据必须是对象"
    salary = payload.get("monthly_salary")
    if salary is not None and not valid_number(salary):
        return "月工资须为 0–1000000 元的数字"
    rates = payload.get("rates_percent")
    if rates is None:
        return None
    if not isinstance(rates, dict) or set(rates) != set(ITEMS):
        return "缴费比例项目不完整"
    for item in ITEMS:
        sides = rates[item]
        if not isinstance(sides, dict) or set(sides) != {"employee", "employer"}:
            return f"{item} 缴费比例格式无效"
        for side in ("employee", "employer"):
            value = sides[side]
            if region["rates_percent"][item][side] is None:
                if value is not None:
                    return f"{item} 的 {side} 不适用，不能设置比例"
            elif not valid_rate(value):
                return f"{item} 的 {side} 比例须在 0–100% 之间、最多两位小数"
    return None


def calculate_region(region, monthly_salary=None, rates_percent=None):
    """Round each contribution to cents, then sum the rounded line items."""
    amount = None if monthly_salary is None else Decimal(str(monthly_salary))
    rates = rates_percent or region["rates_percent"]

    def base(group):
        limits = region["bases"][group]
        minimum, maximum = Decimal(str(limits["min"])), Decimal(str(limits["max"]))
        return minimum if amount is None else max(minimum, min(amount, maximum))

    social_base, housing_base = base("social"), base("housing")
    employee_social = employee_housing = employer_total = Decimal("0")
    rows = []
    for item, name in zip(ITEMS, ITEM_NAMES):
        housing = item in ("housing", "supplementary_housing")
        item_base = housing_base if housing else social_base
        row = {"key": item, "name": name}
        for side in ("employee", "employer"):
            rate = rates[item][side]
            value = None if rate is None else (item_base * Decimal(str(rate)) / 100).quantize(Decimal("0.01"), rounding=ROUND_HALF_UP)
            row[side + "Rate"] = rate
            row[side] = None if value is None else float(value)
            if value is not None:
                if side == "employer":
                    employer_total += value
                elif housing:
                    employee_housing += value
                else:
                    employee_social += value
        rows.append(row)
    return {
        "region_id": region["id"],
        "region_name": region["name"],
        "region_version": region.get("version", 1),
        "monthly_salary": monthly_salary,
        "socialBase": float(social_base),
        "housingBase": float(housing_base),
        "rows": rows,
        "employeeSocial": float(employee_social),
        "employeeHousing": float(employee_housing),
        "employeeTotal": float(employee_social + employee_housing),
        "employerTotal": float(employer_total),
    }


class Handler(BaseHTTPRequestHandler):
    def send_json(self, data, status=200):
        body = json.dumps(data, ensure_ascii=False).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        path = urlparse(self.path).path
        if path == "/":
            self.send_response(302)
            self.send_header("Location", "/panel.html")
            self.end_headers()
            return
        if path in STATIC:
            name, mime = STATIC[path]
            body = (ROOT / name).read_bytes()
            self.send_response(200)
            self.send_header("Content-Type", mime)
            self.send_header("Content-Length", str(len(body)))
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(body)
            return
        data = load_data()
        if path == "/api/regions":
            self.send_json({"regions": data["regions"]})
            return
        if path == "/api/public/regions":
            self.send_json({"regions": [{"id": x["id"], "name": x["name"], "review_status": x["review_status"]} for x in data["regions"] if x["review_status"] != "已停用"]})
            return
        if path.startswith("/api/public/regions/"):
            region_id = path.rsplit("/", 1)[-1]
            region = next((x for x in data["regions"] if x["id"] == region_id), None)
            if region and region["review_status"] == "已停用":
                self.send_json({"error": "该地区参数已停用"}, 410)
            else:
                self.send_json(public_region(region) if region else {"error": "地区不存在"}, 200 if region else 404)
            return
        self.send_json({"error": "页面不存在"}, 404)

    def do_PUT(self):
        path = urlparse(self.path).path
        if not path.startswith("/api/regions/"):
            self.send_json({"error": "接口不存在"}, 404)
            return
        try:
            length = int(self.headers.get("Content-Length", "0"))
            if length <= 0 or length > 20000:
                raise ValueError("请求大小无效")
            payload = json.loads(self.rfile.read(length))
        except (ValueError, json.JSONDecodeError) as exc:
            self.send_json({"error": str(exc)}, 400)
            return
        error = validate(payload)
        if error:
            self.send_json({"error": error}, 400)
            return
        region_id = path.rsplit("/", 1)[-1]
        with LOCK:
            data = load_data()
            region = next((x for x in data["regions"] if x["id"] == region_id), None)
            if region is None:
                self.send_json({"error": "地区不存在"}, 404)
                return
            if payload["version"] != region.get("version", 1):
                self.send_json({"error": "这条数据已被更新，请刷新后再编辑"}, 409)
                return
            for key in ("bases", "rates_percent", "effective_from", "effective_to", "review_status"):
                region[key] = payload[key]
            region["version"] = region.get("version", 1) + 1
            region["updated_at"] = datetime.now(timezone.utc).isoformat()
            temp = DATA_FILE.with_suffix(".json.tmp")
            temp.write_text(json.dumps(data, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
            os.replace(temp, DATA_FILE)
        self.send_json({"region": region})

    def do_POST(self):
        if urlparse(self.path).path != "/api/public/calculate":
            self.send_json({"error": "接口不存在"}, 404)
            return
        try:
            length = int(self.headers.get("Content-Length", "0"))
            if length <= 0 or length > 20000:
                raise ValueError("请求大小无效")
            payload = json.loads(self.rfile.read(length))
        except (ValueError, json.JSONDecodeError) as exc:
            self.send_json({"error": str(exc)}, 400)
            return
        if not isinstance(payload, dict) or not isinstance(payload.get("region_id"), str):
            self.send_json({"error": "缺少地区编号"}, 400)
            return
        region = next((x for x in load_data()["regions"] if x["id"] == payload["region_id"]), None)
        if region is None:
            self.send_json({"error": "地区不存在"}, 404)
            return
        if region["review_status"] == "已停用":
            self.send_json({"error": "该地区参数已停用"}, 410)
            return
        if payload.get("region_version") is not None and payload["region_version"] != region.get("version", 1):
            self.send_json({"error": "地区参数已更新，请重新选择地区后确认"}, 409)
            return
        error = validate_calculation(payload, region)
        if error:
            self.send_json({"error": error}, 400)
            return
        self.send_json(calculate_region(region, payload.get("monthly_salary"), payload.get("rates_percent")))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="本机地区缴费参数原型")
    parser.add_argument("--port", type=int, default=8766)
    parser.add_argument("--data-file", type=Path, default=DATA_FILE,
                        help="App 实际读取的 regions.json；维护已部署参数时须指向该文件")
    args = parser.parse_args()
    DATA_FILE = args.data_file.resolve()
    if not DATA_FILE.is_file():
        parser.error(f"地区参数文件不存在：{DATA_FILE}")
    server = ThreadingHTTPServer(("127.0.0.1", args.port), Handler)
    print(f"面板：http://127.0.0.1:{args.port}/panel.html")
    print(f"前端预览：http://127.0.0.1:{args.port}/front.html")
    server.serve_forever()
