"""Export the verified Smart Tax UI inventory from the Qt contract test output."""

import json
import re
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
REGISTRY = ROOT / "build/smart-tax-test/scenario-registry.json"
PRESENTATION = ROOT / "app/smarttax-presentation.json"
WORKSPACE = ROOT / "app/smarttaxworkspace.cpp"
OUTPUT = ROOT / "docs/ui-redesign"


def main():
    scenarios = json.loads(REGISTRY.read_text(encoding="utf-8"))
    presentation = json.loads(PRESENTATION.read_text(encoding="utf-8"))
    source = WORKSPACE.read_text(encoding="utf-8")
    match = re.search(r"const TaxCategory categories\[\] = \{(.*?)\n\};", source, re.S)
    if not match:
        raise RuntimeError("TaxCategory source list was not found")
    cards = re.findall(
        r'\{"([^"]+)",\s*"([^"]+)",\s*"([^"]+)",\s*0x[0-9a-f]+,',
        match.group(1),
    )
    if len(cards) != 24:
        raise RuntimeError(f"Expected 24 current cards, found {len(cards)}")

    by_id = {scenario["id"]: scenario for scenario in scenarios}
    if len(by_id) != len(scenarios):
        raise RuntimeError("Duplicate scenario IDs in Qt runtime inventory")
    mapped = [scenario_id for _, _, ids in cards for scenario_id in ids.split("|")]
    if len(mapped) != len(set(mapped)) or set(mapped) != set(by_id):
        raise RuntimeError("The 24 UI cards do not map one-to-one to runtime scenarios")
    if set(presentation) != set(by_id):
        raise RuntimeError("Presentation plans and runtime scenario IDs differ")

    engine = (ROOT / "app/smarttaxengine.cpp").read_text(encoding="utf-8")
    restoration = (ROOT / "app/smarttaxrestoration.cpp").read_text(encoding="utf-8")
    conditional_ids = {
        "invoice-uplift", "procurement", "personal-business", "personal-business-net",
        "loan-personal", "loan-corporate", "vehicle-rental", "internet-labor",
        "severance", "bonus-planning", "multi-source-income", "annual-planning",
        "capital-reduction",
    }
    result = []
    for scenario in scenarios:
        scenario_id = scenario["id"]
        plan = presentation[scenario_id]
        source_file = "app/smarttaxengine.cpp" if f'"{scenario_id}"' in engine else "app/smarttaxrestoration.cpp"
        if f'"{scenario_id}"' not in (engine if source_file.endswith("engine.cpp") else restoration):
            raise RuntimeError(f"Cannot locate {scenario_id} in engine or restoration")
        result.append({
            **scenario,
            "sourceFile": source_file,
            "presentationFile": "app/smarttax-presentation.json",
            "layout": plan.get("layout", "compact"),
            "sections": plan.get("sections", []),
            "conditionalRulesSource": (
                "app/smarttaxworkspace.cpp::UpdateConditionalFields"
                if scenario_id in conditional_ids else None
            ),
            "baselineSample": "tests/smart-tax-test.cpp::Example",
            "baselineSampleStatus": "Qt test executed; see U0 test log",
        })
    OUTPUT.mkdir(parents=True, exist_ok=True)
    (OUTPUT / "SCENARIOS.json").write_text(
        json.dumps(result, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )

    lines = [
        "# 导航与场景映射（U0 源码核验）", "",
        "来源：`app/modulecatalog.cpp`、`app/mainwindow.cpp`、`app/smarttaxworkspace.cpp` 和 Qt 运行时 `SmartTaxEngine::Scenarios()`。", "",
        "| 一级入口 | 当前模块/页面 | 功能边界 |", "| --- | --- | --- |",
        "| 智能算税 | `smart-tax` / `SmartTaxWorkspace` | 可计算，24 卡片映射实际场景 |",
        "| 财税体检 | `financial-statements` / `AnalysisWorkspace`（现名财务体检） | 已有文件分析入口 |",
        "| 票据处理 | `purchase-sales-invoices` / `AnalysisWorkspace`（现名票据分析） | 已有进销项分析入口，其他录屏能力须单独核验 |",
        "| 财税文库 | `tax-library` / `LibraryWorkspace` | 已有入口，内容需外部资料包 |",
        "| 合同下载 | `contract-library` / `LibraryWorkspace` | 已有入口，内容需外部资料包 |",
        "| 报告中心 | `MainWindow::ShowReportCenterPage` / `ReportCenterPage` | 六类既有报告入口；按目标模块校验权限，视频课程已移除 |",
        "| 我的 | `MainWindow::SetAccountClient` 中的 `AccountWidget` | 仅账号构建接入；普通 UI 壳无账号服务 |",
        "", "## 24 个现有卡片", "",
        "卡片是入口分组，不能把 24 当作计算场景数。", "",
        "| 卡片 ID | 当前可见名称 | 真实场景 ID |", "| --- | --- | --- |",
    ]
    for card_id, title, ids in cards:
        lines.append(f"| `{card_id}` | {title} | {', '.join('`'+item+'`' for item in ids.split('|'))} |")
    lines += ["", f"合计：{len(cards)} 个卡片，{len(scenarios)} 个独立引擎场景；均由代码和 Qt 测试核验。", ""]
    (OUTPUT / "NAVIGATION_MAP.md").write_text("\n".join(lines), encoding="utf-8")
    print(f"Exported {len(scenarios)} scenarios and {len(cards)} navigation cards")


if __name__ == "__main__":
    main()
