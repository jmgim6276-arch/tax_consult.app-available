"""Compare new HTML cells with the unchanged original turnover grouping."""
import importlib.util
from html.parser import HTMLParser
from pathlib import Path

root = Path(__file__).resolve().parents[1]
def load(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module
original = load("original", root / "app/invoice-turnover-worker.py")
presenter = load("presenter", root / "app/report-center-turnover.py")
class Cells(HTMLParser):
    def __init__(self):
        super().__init__()
        self.active = False
        self.cells = []
    def handle_starttag(self, tag, attrs):
        if tag == "td":
            self.cells.append("")
            self.active = True
        assert tag != "script", "Source data became executable markup"
    def handle_data(self, data):
        if self.active:
            self.cells[-1] += data
    def handle_endtag(self, tag):
        if tag == "td":
            self.active = False

cases = 0
for only_purchase in (False, True):
    for only_sales in (False, True):
        for by_price in (False, True):
            purchases = [dict(name="中文<&></script>商品", spec="001", price="001", quantity="0", amount="-12.34", total="-13.94"),
                         dict(name="中文<&></script>商品", spec="001", price="1", quantity="-2", amount="1", total="1"),
                         dict(name="仅进", quantity="0", amount="0")]
            sales = [dict(name="中文<&></script>商品", spec="001", price="001", quantity="1", amount="20", total="22.6"), dict(name="仅销", amount="0")]
            rows = original.grouped_rows(purchases, sales, [True, True, True, by_price], only_purchase, only_sales)
            parser = Cells()
            parser.feed(presenter.render(rows))
            expected = ["" if row[i] is None else str(row[i]) for row in rows for i in (0,1,2,3,7,8,9,10,11,12)]
            assert parser.cells == expected
            cases += 1
print(f"PASS: {cases} original-grouping HTML comparisons including zero/negative values, raw prices, one-sided rows and markup escaping")
