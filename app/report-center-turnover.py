"""Present the existing turnover grouping as HTML; no additional calculations."""
import html
import importlib.util
import json
import sys
from pathlib import Path


def render(rows):
    # These are the same populated columns as the original workbook. Its empty
    # opening/closing-stock columns do not become invented zeroes or metrics.
    columns = (0, 1, 2, 3, 7, 8, 9, 10, 11, 12)
    headings = ("商品名称", "规格型号", "单位", "单价", "进项数量", "进项不含税金额", "进项价税合计",
                "销项数量", "销项不含税金额", "销项价税合计")
    result = ["<!doctype html><html lang='zh-CN'><meta charset='utf-8'><title>商品周转分析报告</title>",
              "<style>body{margin:24px;font:14px/1.7 'Microsoft YaHei',sans-serif;color:#1f2933}"
              "table{border-collapse:collapse;width:100%}th,td{padding:8px;border:1px solid #d6dce3;text-align:right}"
              "th{background:#f3f7fc}td:first-child,th:first-child{text-align:left}.table{overflow-x:auto}</style>",
              "<h1>商品周转分析报告</h1><p>按原商品区分条件汇总进销项。金额单位：元。未发生的一侧保留空白；",
              "原表未提供的期初、期末库存及周转天数不作推算。</p><div class='table'><table><thead><tr>",
              "".join("<th>" + html.escape(value) + "</th>" for value in headings), "</tr></thead><tbody>"]
    for row in rows:
        result.append("<tr>" + "".join("<td>" + html.escape("" if row[col] is None else str(row[col]))
                                      + "</td>" for col in columns) + "</tr>")
    result.append("</tbody></table></div></html>")
    return "".join(result)


def run(request):
    worker_path = Path(request["worker"]).resolve()
    spec = importlib.util.spec_from_file_location("existing_turnover", worker_path)
    worker = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(worker)
    files = request["files"]
    if len(files) != 2 or not any(files):
        raise ValueError("请至少选择一侧进销项文件")
    purchases, sales = [worker.read_invoices(path, request["parser"]) for path in files]
    rows = worker.grouped_rows(purchases, sales, request["dimensions"], request["purchaseOnly"], request["salesOnly"])
    return dict(status="ok", rows=len(rows), html=render(rows))


if __name__ == "__main__":
    request = {}
    try:
        request = json.loads(sys.stdin.buffer.readline(1024 * 1024).decode("utf-8"))
        result = run(request)
    except Exception as error:
        result = dict(status="error", message=str(error) if type(error) is ValueError else "商品周转分析失败，请检查组件或文件")
    result["requestId"] = request.get("requestId", "")
    sys.stdout.buffer.write((json.dumps(result, ensure_ascii=False) + "\n").encode("utf-8"))
    sys.exit(0 if result["status"] == "ok" else 1)
