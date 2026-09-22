#include "modulecatalog.h"

QList<QPair<QString, QString>> ModuleCatalog::CalculatorDialogs()
{
    return {qMakePair(QString("qgzch"), QStringLiteral("工资综合计税 · 年薪规划")),
        qMakePair(QString("qlwbc"),QStringLiteral("劳务报酬 · 正算与倒算")),
        qMakePair(QString("qgth"),QStringLiteral("个体户 · 四类征收方式")),
        qMakePair(QString("qkpjs"),QStringLiteral("开票计税 · 一般与小规模"))};
}

QList<AnalysisModuleDefinition> ModuleCatalog::DefaultModules()
{
    const QStringList financialExtensions = QStringList() << "xlsx" << "xls" << "pdf";
    const QStringList invoiceExtensions = QStringList() << "xlsx" << "xls";

    QList<FileRequirement> financialFiles;
    financialFiles.append(FileRequirement(
        "financial-statements",
        QStringLiteral("财务报表文件"),
        QStringLiteral("可选择一份同时包含资产负债表和利润表的 Excel 或文本型 PDF"),
        financialExtensions));
    financialFiles.append(FileRequirement(
        "supplemental-statements",
        QStringLiteral("补充财务报表（可选）"),
        QStringLiteral("两张报表分开导出时，再选择第二份同期间文件"),
        financialExtensions,
        false));

    QList<FileRequirement> invoiceFiles;
    invoiceFiles.append(FileRequirement(
        "purchase-invoices",
        QStringLiteral("进项发票"),
        QStringLiteral("上传税务平台导出的进项发票明细 Excel"),
        invoiceExtensions));
    invoiceFiles.append(FileRequirement(
        "sales-invoices",
        QStringLiteral("销项发票"),
        QStringLiteral("上传税务平台导出的销项发票明细 Excel"),
        invoiceExtensions));

    QList<AnalysisModuleDefinition> modules;
    modules.append(AnalysisModuleDefinition(
        "financial-statements",
        QStringLiteral("财务报表分析"),
        QStringLiteral("上传包含资产负债表和利润表的 Excel 或 PDF，校验后生成风险分析报告"),
        financialFiles));
    modules.append(AnalysisModuleDefinition(
        "purchase-sales-invoices",
        QStringLiteral("进销项发票分析"),
        QStringLiteral("分别上传进项发票和销项发票，校验后生成发票分析报告"),
        invoiceFiles));

    modules.append(AnalysisModuleDefinition(
        "smart-tax",
        QStringLiteral("智能算税"),
        QStringLiteral("按业务场景计算税费，查看明细与计税口径"),
        QList<FileRequirement>(),
        AnalysisModuleDefinition::SmartTax));

    modules.append(AnalysisModuleDefinition(
        "tax-library", QStringLiteral("财税文库"), QStringLiteral("按原版分类查找和阅读财税文章"),
        QList<FileRequirement>(), AnalysisModuleDefinition::ResourceLibrary));
    modules.append(AnalysisModuleDefinition(
        "contract-library", QStringLiteral("合同下载"), QStringLiteral("查找合同、制度、股权资料及原版报表模板"),
        QList<FileRequirement>(), AnalysisModuleDefinition::ResourceLibrary));

    return modules;
}
