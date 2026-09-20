#include "legacybusinessanalysisadapter.h"

#include "businessworkbookreader.h"
#include "invoiceimportcontroller.h"
#include "invoicereportrenderer.h"
#include "legacyfinancialanalysisengine.h"
#include "nativereportrenderer.h"
#include "analysisreportcomposer.h"
#include "analysisdetailcomposer.h"
#include "analysisbasiscomposer.h"
#include "parsecwtj.h"
#include "swtjzb.h"

#include <QDateTime>
#include <QFileInfo>
#include <QMap>
#include <QDir>
#include <QUuid>
#include <QtGlobal>

QDateTime g_timeStart = QDateTime::currentDateTime();

namespace
{
struct BusinessContext
{
    ENUM_CWTJ_HY industry;
    ENUM_CWBB_QYLX taxpayerType;
    ENUM_CWBB_QYSX enterpriseSize;
    ENUM_CWBB_DQ region;
    QString summary;
};

struct FinancialSnapshot : AnalysisSnapshot
{
    CWBB report;
    BusinessContext context;
    CWZT_RESULT financial;
    SWFX_RESULT tax;
};

QVector<AnalysisDisplayMetric> OverviewMetrics(const CWBB& report)
{
    QVector<AnalysisDisplayMetric> metrics;
    const auto& values = report.lrb.values;
    const auto amount = [&](const QString& key, const QString& label) {
        AnalysisDisplayMetric metric;
        metric.id = "metric-" + key;
        const auto row = values.Row(key);
        metric.label = label;
        metric.unit = values.unit;
        metric.basis = values.currentColumn;
        metric.source = values.SourceText(row);
        metric.unavailableReason = values.Reason(row.current);
        if (metric.unavailableReason.isEmpty()) metric.value = QString::number(row.current.value, 'f', 2);
        metrics.append(metric);
    };
    amount(QStringLiteral("dyysr"), QStringLiteral("营业收入"));
    amount(QStringLiteral("dyycb"), QStringLiteral("营业成本"));
    amount(QStringLiteral("dxsfy"), QStringLiteral("销售费用"));
    amount(QStringLiteral("dglfy"), QStringLiteral("管理费用"));
    amount(QStringLiteral("dyffy"), QStringLiteral("研发费用"));
    amount(QStringLiteral("dcwfy"), QStringLiteral("财务费用"));
    amount(QStringLiteral("dsjjfj"), QStringLiteral("税金及附加"));
    amount(QStringLiteral("djlr"), QStringLiteral("净利润"));
    AnalysisDisplayMetric ratio;
    ratio.id = "metric-net-margin";
    ratio.label = QStringLiteral("净利率");
    ratio.unit = QStringLiteral("%");
    ratio.basis = QStringLiteral("本期净利润 ÷ 本期营业收入 × 100%");
    const auto profit = values.Row(QStringLiteral("djlr"));
    const auto revenue = values.Row(QStringLiteral("dyysr"));
    ratio.source = values.SourceText(profit) + QStringLiteral("；") + values.SourceText(revenue);
    QStringList reasons;
    for (const auto& row : { profit, revenue }) {
        const QString reason = values.Reason(row.current);
        if (!reason.isEmpty()) reasons << row.label + QStringLiteral("：") + reason;
    }
    if (!reasons.isEmpty()) ratio.unavailableReason = reasons.join(QStringLiteral("；"));
    else if (revenue.current.value == 0.0) ratio.unavailableReason = QStringLiteral("营业收入为零，净利率不可计算");
    else {
        const double value = profit.current.value / revenue.current.value * 100.0;
        if (qIsFinite(value)) ratio.value = QString::number(value, 'f', 2);
        else ratio.unavailableReason = QStringLiteral("比率超出可显示范围");
    }
    metrics.append(ratio);
    return metrics;
}

bool LoadBusinessContext(const AnalysisParameters& parameters,
                         BusinessContext& context,
                         QString& errorMessage)
{
    if (!parameters.IsComplete())
    {
        errorMessage = QStringLiteral("请先完整选择行业、纳税人类型、企业规模和地区");
        return false;
    }

    const QMap<QString, ENUM_CWTJ_HY> industries = {
        { QStringLiteral("consumer-retail"), ehy_KXP_LSY },
        { QStringLiteral("manufacturing"), ehy_ZZY },
        { QStringLiteral("real-estate"), ehy_FDC },
        { QStringLiteral("construction"), ehy_JZGC },
        { QStringLiteral("software-internet"), ehy_RJ_HLW },
        { QStringLiteral("life-services"), ehy_SHFW },
        { QStringLiteral("modern-services"), ehy_XDFW },
        { QStringLiteral("medical"), ehy_YL },
        { QStringLiteral("finance"), ehy_JR },
        { QStringLiteral("other"), ehy_QT }
    };
    const QMap<QString, ENUM_CWBB_QYLX> taxpayers = {
        { QStringLiteral("small-scale"), eqylx_xgm },
        { QStringLiteral("general"), eqylx_ybnsr }
    };
    const QMap<QString, ENUM_CWBB_QYSX> sizes = {
        { QStringLiteral("small-micro"), eqysx_xwqy },
        { QStringLiteral("high-tech"), eqysx_gxqy },
        { QStringLiteral("general"), eqysx_ybqy }
    };
    const QMap<QString, ENUM_CWBB_DQ> regions = {
        { QStringLiteral("urban"), edq_sq },
        { QStringLiteral("town"), edq_xcz },
        { QStringLiteral("other"), edq_qt }
    };

    if (!industries.contains(parameters.industry)
            || !taxpayers.contains(parameters.taxpayerType)
            || !sizes.contains(parameters.enterpriseSize)
            || !regions.contains(parameters.region))
    {
        errorMessage = QStringLiteral("行业、纳税人类型、企业属性或地区参数无效");
        return false;
    }

    context.industry = industries.value(parameters.industry);
    context.taxpayerType = taxpayers.value(parameters.taxpayerType);
    context.enterpriseSize = sizes.value(parameters.enterpriseSize);
    context.region = regions.value(parameters.region);
    context.summary = QStringLiteral("分析参数：%1")
        .arg(parameters.Summary(QStringLiteral(" / ")));
    return true;
}
}

class LegacyBusinessAnalysisAdapter::Impl
{
public:
    QString validatedModuleId;
    QStringList validatedFiles;
    AnalysisParameters validatedParameters;
    CWBB validatedReport;
    InvoiceAnalysisResult validatedInvoices;
    BusinessContext context;
    QMap<QString, QWeakPointer<const FinancialSnapshot>> reviews;
};

LegacyBusinessAnalysisAdapter::LegacyBusinessAnalysisAdapter()
    : m_impl(new Impl)
{
}

LegacyBusinessAnalysisAdapter::~LegacyBusinessAnalysisAdapter()
{
    delete m_impl;
}

void LegacyBusinessAnalysisAdapter::ClearSession()
{
    delete m_impl;
    m_impl = new Impl;
}

AnalysisValidationResult LegacyBusinessAnalysisAdapter::Validate(
    const QString& moduleId,
    const QStringList& filePaths,
    const AnalysisParameters& parameters)
{
    m_impl->validatedModuleId.clear();
    m_impl->validatedFiles.clear();
    m_impl->validatedParameters = AnalysisParameters();
    m_impl->validatedReport = CWBB();
    m_impl->validatedInvoices = InvoiceAnalysisResult();

    QString contextError;
    if (!LoadBusinessContext(parameters, m_impl->context, contextError))
        return AnalysisValidationResult(false, contextError);

    if (moduleId == QStringLiteral("purchase-sales-invoices"))
    {
        if (filePaths.count() != 2)
            return AnalysisValidationResult(false, QStringLiteral("请分别选择一份进项发票和一份销项发票文件"));
        for (const QString& filePath : filePaths)
        {
            const QFileInfo file(filePath);
            if (!file.isFile())
                return AnalysisValidationResult(false, QStringLiteral("找不到文件：%1").arg(file.fileName()));
            const QString extension = file.suffix().toLower();
            if (extension != QStringLiteral("xls") && extension != QStringLiteral("xlsx"))
                return AnalysisValidationResult(false, QStringLiteral("发票导入首版支持 XLS/XLSX 文件"));
        }
        InvoiceImportController controller;
        QString invoiceError;
        if (!controller.ImportAndAnalyze(filePaths.at(0), filePaths.at(1),
                                         m_impl->context.summary,
                                         m_impl->validatedInvoices,
                                         invoiceError))
            return AnalysisValidationResult(false, invoiceError);

        m_impl->validatedModuleId = moduleId;
        m_impl->validatedFiles = filePaths;
        m_impl->validatedParameters = parameters;
        return AnalysisValidationResult(
            true,
            QStringLiteral("进项、销项发票字段、企业身份及金额数据校验通过"));
    }
    if (moduleId != QStringLiteral("financial-statements"))
        return AnalysisValidationResult(false, QStringLiteral("不支持的分析模块"));

    if (filePaths.isEmpty() || filePaths.count() > 2)
        return AnalysisValidationResult(false, QStringLiteral("请选择一份财务报表文件，或两份同期间的补充文件"));

    for (const QString& filePath : filePaths)
    {
        const QFileInfo file(filePath);
        if (!file.isFile())
            return AnalysisValidationResult(false, QStringLiteral("找不到文件：%1").arg(file.fileName()));
        const QString extension = file.suffix().toLower();
        if (extension != QStringLiteral("xls") && extension != QStringLiteral("xlsx")
                && extension != QStringLiteral("pdf"))
        {
            return AnalysisValidationResult(
                false,
                QStringLiteral("财务报表引擎支持 XLS、XLSX 和文本型 PDF"));
        }
    }

    std::vector<QString> paths;
    for (const QString& filePath : filePaths)
        paths.push_back(filePath);
    std::vector<CWBB> reports;
    QString parseError;
    BusinessWorkbookReader reader;
    if (!ParseCWTJ::ParseSelectFiles(paths, reports, parseError, reader))
        return AnalysisValidationResult(false, parseError);
    if (reports.size() != 1)
    {
        return AnalysisValidationResult(
            false,
            QStringLiteral("所选文件未能形成同一报告期间的完整财务报表"));
    }

    m_impl->validatedModuleId = moduleId;
    m_impl->validatedFiles = filePaths;
    m_impl->validatedParameters = parameters;
    m_impl->validatedReport = reports.front();
    return AnalysisValidationResult(
        true,
        QStringLiteral("资产负债表、利润表及报告期间校验通过（PDF 仅解析文本型报表，不执行 OCR）"));
}

AnalysisGenerationResult LegacyBusinessAnalysisAdapter::Generate(
    const QString& moduleId,
    const QStringList& filePaths,
    const AnalysisParameters& parameters)
{
    if (moduleId != m_impl->validatedModuleId
            || filePaths != m_impl->validatedFiles
            || parameters != m_impl->validatedParameters)
    {
        const AnalysisValidationResult validation = Validate(
            moduleId,
            filePaths,
            parameters);
        if (!validation.passed)
            return AnalysisGenerationResult(false, QString(), validation.message);
    }

    if (moduleId == QStringLiteral("purchase-sales-invoices"))
    {
        QString outputDirectory;
        QString renderError;
        if (!InvoiceReportRenderer::Render(
                m_impl->validatedInvoices, outputDirectory, renderError))
            return AnalysisGenerationResult(false, QString(), renderError);
        return AnalysisGenerationResult(
            true,
            outputDirectory,
            QStringLiteral("发票分析报告.html 和 发票分析报告.pptx 已生成"));
    }

    SWFX_RESULT riskResult;
    SWTJ_ZB engine;
    if (!engine.GetZHFXZB(m_impl->validatedReport,
                         riskResult,
                         m_impl->context.industry,
                         m_impl->context.taxpayerType,
                         m_impl->context.enterpriseSize,
                         m_impl->context.region))
    {
        return AnalysisGenerationResult(false, QString(), QStringLiteral("税务风险规则引擎执行失败"));
    }

    CWZT_RESULT financialResult;
    QString financialError;
    if (!LegacyFinancialAnalysisEngine::Analyze(
            m_impl->validatedReport, m_impl->context.industry, financialResult, financialError))
    {
        return AnalysisGenerationResult(false, QString(), financialError);
    }

    QString outputDirectory;
    QString renderError;
    int financialTheme = -1;
    const QList<AnalysisParameterOption> themeOptions = FinancialHtmlThemeOptions();
    for (int index = 0; index < themeOptions.size(); ++index)
        if (themeOptions[index].value == parameters.reportAppearance.financialHtmlTheme) financialTheme = index;
    if (financialTheme < 0)
        return AnalysisGenerationResult(false, QString(), QStringLiteral("财务 HTML 主题无效，请重新选择"));
    int taxTheme = -1;
    for (int index = 0; index < themeOptions.size(); ++index)
        if (themeOptions[index].value == parameters.reportAppearance.taxHtmlTheme) taxTheme = index;
    if (taxTheme < 0)
        return AnalysisGenerationResult(false, QString(), QStringLiteral("税务 HTML 主题无效，请重新选择"));
    if (!NativeReportRenderer::RenderReportPackage(
            m_impl->validatedReport,
            financialResult,
            riskResult,
            m_impl->context.summary,
            outputDirectory,
            renderError,
            QString(),
            m_impl->context.industry,
            static_cast<ENUM_Report_Theme>(financialTheme),
            static_cast<ENUM_Report_Theme>(taxTheme),
            m_impl->context.taxpayerType, m_impl->context.enterpriseSize, m_impl->context.region,
            parameters.reportAppearance.financialPptTheme, parameters.reportAppearance.taxPptTheme))
    {
        return AnalysisGenerationResult(false, QString(), renderError);
    }

    return AnalysisGenerationResult(true, outputDirectory, QStringLiteral("HTML 和 PPTX 报告已生成"));
}

AnalysisReviewResult LegacyBusinessAnalysisAdapter::Review(
    const QString& moduleId, const QStringList& files, const AnalysisParameters& parameters)
{
    AnalysisReviewResult review;
    if (moduleId != QStringLiteral("financial-statements"))
    {
        review.message = QStringLiteral("该模块不支持财务简报");
        return review;
    }
    if (moduleId != m_impl->validatedModuleId || files != m_impl->validatedFiles
            || parameters != m_impl->validatedParameters)
    {
        const AnalysisValidationResult validation = Validate(moduleId, files, parameters);
        if (!validation.passed) { review.message = validation.message; return review; }
    }
    SWFX_RESULT tax;
    SWTJ_ZB engine;
    if (!engine.GetZHFXZB(m_impl->validatedReport, tax, m_impl->context.industry,
            m_impl->context.taxpayerType, m_impl->context.enterpriseSize, m_impl->context.region))
    {
        review.message = QStringLiteral("税务风险规则引擎执行失败");
        return review;
    }
    CWZT_RESULT financial;
    if (!LegacyFinancialAnalysisEngine::Analyze(m_impl->validatedReport,
            m_impl->context.industry, financial, review.message)) return review;

    QSharedPointer<FinancialSnapshot> snapshot(new FinancialSnapshot);
    snapshot->report = m_impl->validatedReport;
    snapshot->context = m_impl->context;
    snapshot->financial = financial;
    snapshot->tax = tax;
    for (auto it = m_impl->reviews.begin(); it != m_impl->reviews.end();) {
        if (it.value().isNull()) it = m_impl->reviews.erase(it);
        else ++it;
    }
    const QString analysisId = QUuid::createUuid().toString();
    m_impl->reviews.insert(analysisId, snapshot.toWeakRef());
    const AnalysisReportDocument document = AnalysisReportComposer::Compose(
            m_impl->validatedReport, financial, tax, m_impl->context.summary);
    AnalysisSummary& summary = review.summary;
    summary.analysisId = analysisId;
    summary.snapshot = snapshot;
    summary.analyzedAt = QDateTime::currentDateTime();
    summary.metrics = OverviewMetrics(snapshot->report);
    summary.balanceValues = snapshot->report.zcfzb.values;
    summary.incomeValues = snapshot->report.lrb.values;
    summary.balanceDetails = AnalysisDetailComposer::Balance(summary.balanceValues);
    summary.incomeDetails = AnalysisDetailComposer::Income(summary.incomeValues, snapshot->report.lrb.bSQIsBNLJ);
    summary.company = document.company;
    summary.period = document.period;
    summary.context = m_impl->context.summary;
    summary.financialAdvantages = financial.strListAdv;
    summary.financialRisks = financial.strListWeak;
    summary.financialActions = financial.strListYD;
    summary.financialConclusion = financial.strEnding;
    summary.financialFindings = AnalysisBasisComposer::Compose(summary, financial);
    summary.taxScore = tax.nfs;
    summary.taxTitle = tax.strFSTitle;
    summary.taxConclusion = tax.strFSMS;
    for (const SWFX_MS& finding : tax.vecAdv) summary.taxAdvantages.append(finding.strTitle);
    for (const SWFX_MS& finding : tax.vecWeak) summary.taxRisks.append(finding.strTitle);
    review.succeeded = true;
    return review;
}

AnalysisGenerationResult LegacyBusinessAnalysisAdapter::Export(
    const QString& moduleId, const AnalysisExportRequest& request)
{
    const QSharedPointer<const FinancialSnapshot> snapshot = m_impl->reviews.value(request.analysisId).toStrongRef();
    if (moduleId != QStringLiteral("financial-statements")
            || request.analysisId.isEmpty()
            || snapshot.isNull())
        return AnalysisGenerationResult(false, QString(), QStringLiteral("分析结果已失效，请返回文件页重新分析"));
    if ((request.reportType != QStringLiteral("financial") && request.reportType != QStringLiteral("tax"))
            || (request.format != QStringLiteral("html") && request.format != QStringLiteral("pptx")))
        return AnalysisGenerationResult(false, QString(), QStringLiteral("请选择有效的报告类型和文件格式"));

    ReportOutputSelection selection;
    selection.financial = request.reportType == QStringLiteral("financial");
    selection.tax = !selection.financial;
    selection.html = request.format == QStringLiteral("html");
    selection.pptx = !selection.html;
    int financialTheme = etheme_random, taxTheme = etheme_random;
    if (selection.html)
    {
        const QString selected = selection.financial ? request.appearance.financialHtmlTheme : request.appearance.taxHtmlTheme;
        int theme = -1;
        const QList<AnalysisParameterOption> options = FinancialHtmlThemeOptions();
        for (int index = 0; index < options.size(); ++index)
            if (options[index].value == selected) theme = index;
        if (theme < 0) return AnalysisGenerationResult(false, QString(), QStringLiteral("HTML 主题无效，请重新选择"));
        if (selection.financial) financialTheme = theme;
        else taxTheme = theme;
    }
    QString directory, error;
    if (!NativeReportRenderer::RenderReportPackage(snapshot->report,
            snapshot->financial, snapshot->tax, snapshot->context.summary,
            directory, error, QString(), snapshot->context.industry,
            static_cast<ENUM_Report_Theme>(financialTheme), static_cast<ENUM_Report_Theme>(taxTheme),
            snapshot->context.taxpayerType, snapshot->context.enterpriseSize, snapshot->context.region,
            request.appearance.financialPptTheme, request.appearance.taxPptTheme, selection))
        return AnalysisGenerationResult(false, QString(), error);
    const QString name = selection.financial ? QStringLiteral("财务分析报告") : QStringLiteral("税务风险分析报告");
    return AnalysisGenerationResult(true, QDir(directory).filePath(name + QLatin1Char('.') + request.format));
}
