"""Generate a read-only field comparison. An original client database is a lead, not policy."""
import argparse
import hashlib
import json
import sqlite3
from decimal import Decimal
from pathlib import Path
from urllib.parse import urlparse


PENSION_KEYS = {
    "inner-mongolia": "neimenggu", "liaoning-shenyang": "liaoningshenyang",
    "liaoning-dalian": "liaoningdalian", "liaoning-other": "liaoningqt",
    "jilin-changchun": "jilinchangchun", "jilin-other": "jilinqt", "guangdong-other": "guangdong",
    "hubei-wuhan-provincial": "hubei1", "hubei-group-two": "hubei2", "hubei-group-three": "hubei3",
    "tibet": "xizang", "shaanxi": "shanxi", "shanxi": "shanxisheng",
}


def figures(values):
    return [str(Decimal(str(x)).quantize(Decimal("0.01"))) for x in values]


def extract(database, repo):
    social = json.loads((repo / "app/assets/social-contribution/regions.json").read_bytes())
    pension = json.loads(json.loads((repo / "app/assets/retirement-pension/initial.json").read_bytes())["payload"])
    connection = sqlite3.connect(database.resolve().as_uri() + "?mode=ro&immutable=1", uri=True)
    try:
        social_records = list(connection.execute(
            "SELECT cast(index_no AS INTEGER),dq,minsbjs,maxsbjs,mingjjjs,maxgjjjs "
            "FROM sbgjj_info ORDER BY cast(index_no AS INTEGER)"))
        pension_records = {k.strip(): (v, new) for k, v, new in connection.execute(
            'SELECT dq, "2025", "2026" FROM ylj_info')}
        links = dict(connection.execute(
            "SELECT keyname,value FROM key_value WHERE keyname LIKE '%!_rsj' ESCAPE '!'"))
    finally:
        connection.close()
    if len(social_records) != 38 or len(social["regions"]) != 38 or len(pension_records) != 37:
        raise ValueError("Unexpected reference region set")
    comparison = {"unit": "CNY/month", "socialFields": ["socialMin", "socialMax", "housingMin", "housingMax"],
                  "social": [], "pension": []}
    for region, (number, key, *values) in zip(social["regions"], social_records):
        if region["id"] != f"region-{number:03}":
            raise ValueError("Social region order differs")
        before = region["bases"]
        url = links.get(key + "_rsj", "")
        host = urlparse(url).hostname or ""
        comparison["social"].append({
            "id": region["id"], "name": region["name"], "legacyKey": key,
            "installed": figures([before["social"]["min"], before["social"]["max"],
                                  before["housing"]["min"], before["housing"]["max"]]),
            "legacyReference": figures(values),
            "sourceUrlLead": url if host.endswith(".gov.cn") else "",
            "effectivePeriod": None, "review": "待逐险种、城市与适用期核对；其他地区为用户设置",
        })
    seen = set()
    for region in pension["entries"] + pension.get("pendingEntries", []):
        if region["baseYear"] != 2025 or region["regionId"] in seen:
            raise ValueError("Unexpected pension comparison year or repeated ID")
        seen.add(region["regionId"])
        key = PENSION_KEYS.get(region["regionId"], region["regionId"])
        amount, following = pension_records.pop(key)
        comparison["pension"].append({
            "id": region["regionId"], "name": region["regionName"], "legacyKey": key,
            "baseYear": 2025, "installed": region.get("amount"), "legacyReference": figures([amount])[0],
            "legacy2026": following, "review": "原库2025年度值；仅发现正式文件后标记政策复核",
        })
    if pension_records or len(comparison["social"]) != 38:
        raise ValueError("Unmapped source regions")
    return comparison


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--database", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    result = extract(args.database, Path(__file__).resolve().parents[1])
    data = json.dumps(result, ensure_ascii=False, indent=2).encode("utf-8")
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_bytes(data)
    print(f"social=38, pension=37, comparison SHA-256={hashlib.sha256(data).hexdigest()}")
