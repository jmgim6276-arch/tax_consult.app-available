#include "invoiceprocessingpreview.h"
#include "legacybusinessanalysisadapter.h"

#include "businessworkbookreader.h"
#include "invoiceimportcontroller.h"
#include "invoicereportrenderer.h"
#include "legacyfinancialanalysisengine.h"
#include "nativereportrenderer.h"
#include "analysisreportcomposer.h"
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

QStringList FileVersions(const QStringList& paths)
{
    QStringList versions;
    for (const QString& path : paths)
    {
        const QFileInfo file(path);
        versions.append(QStringLiteral("%1:%2").arg(file.size()).arg(file.lastModified().toMSecsSinceEpoch()));
    }
    return versions;
}

FinancialPreviewData FinancialPreview(const CWBB& report)
{
    const AnalysisReportDocument document = AnalysisReportComposer::Compose(
        report, CWZT_RESULT(), SWFX_RESULT(), QString());
    FinancialPreviewData preview;
    preview.company = document.company;
    preview.period = document.period;
    preview.amountUnit = document.amountUnit;
    const auto addAmount = [&preview, &document](const QString& source, const QString& label) {
        for (const ReportComparisonRow& row : document.incomeRows)
            if (row.label == source) { preview.values.append({label, row.currentValue, false}); return; }
        for (const ReportComparisonRow& row : document.expenseRows)
            if (row.label == source) { preview.values.append({label, row.currentValue, false}); return; }
    };
    addAmount(QStringLiteral("营业收入"), QStringLiteral("收入金额"));
    addAmount(QStringLiteral("营业成本"), QStringLiteral("成本金额"));
    addAmount(QStringLiteral("税金及附加"), QStringLiteral("税金金额"));
    double periodExpenses = 0.0;
    for (const ReportComparisonRow& row : document.expenseRows)
        if (row.label != QStringLiteral("税金及附加")) periodExpenses += row.currentValue;
    preview.values.append({QStringLiteral("费用金额（期间费用）"), periodExpenses, false});
    addAmount(QStringLiteral("利润总额"), QStringLiteral("利润金额（利润总额）"));
    for (const QString& label : {QStringLiteral("营业利润率"), QStringLiteral("毛利率"), QStringLiteral("净利率")})
        for (const ReportMetric& metric : document.financialMetrics)
            if (metric.label == label && metric.hasValue) preview.values.append({label, metric.value, true});
    return preview;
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
    QString outputRoot;
    QString validatedModuleId;
    QStringList validatedFiles;
    QStringList validatedVersions;
    AnalysisParameters validatedParameters;
    CWBB validatedReport;
    InvoiceAnalysisResult validatedInvoices;
    BusinessContext context;
    QString analysisId;
    CWBB reviewedReport;
    BusinessContext reviewedContext;
    CWZT_RESULT reviewedFinancial;
    SWFX_RESULT reviewedTax;
};

LegacyBusinessAnalysisAdapter::LegacyBusinessAnalysisAdapter(const QString& outputRoot)
    : m_impl(new Impl)
{
    m_impl->outputRoot = outputRoot;
}

LegacyBusinessAnalysisAdapter::~LegacyBusinessAnalysisAdapter()
{
    delete m_impl;
}

AnalysisValidationResult LegacyBusinessAnalysisAdapter::PreviewInvoices(const QStringList& files)
{
    if (files.size() != 2)
        return AnalysisValidationResult(false, QStringLiteral("发票预览需要固定的进项、销项文件位置"));
    InvoiceAnalysisResult imported;
    InvoiceImportController importer;
    QStringList errors;
    for (int direction = 0; direction < 2; ++direction)
    {
        if (files.at(direction).isEmpty()) continue;
        QString error;
        QVector<InvoiceRecord>& rows = direction == 0 ? imported.purchaseRecords : imported.salesRecords;
        if (!importer.ImportFile(files.at(direction), rows, error))
            errors.append((direction == 0 ? QStringLiteral("进项：") : QStringLiteral("销项：")) + error);
    }
    if (errors.isEmpty()) {
        const auto issue = InvoiceImportController::SubjectProblem(imported.purchaseRecords, imported.salesRecords);
        if (!issue.isEmpty()) errors.append(issue);
    }
    imported.purchase.rowCount = imported.purchaseRecords.size();
    imported.sales.rowCount = imported.salesRecords.size();
    AnalysisValidationResult result(errors.isEmpty(), errors.join(QStringLiteral("；")));
    result.invoicePreview = InvoiceProcessingPreview(imported);
    return result;
}

AnalysisValidationResult LegacyBusinessAnalysisAdapter::Validate(
    const QString& moduleId,
    const QStringList& filePaths,
    const AnalysisParameters& parameters)
{
    if (moduleId == QStringLiteral("financial-statements"))
        m_impl->analysisId.clear();
    m_impl->validatedModuleId.clear();
    m_impl->validatedFiles.clear();
    m_impl->validatedParameters = AnalysisParameters();
    m_impl->validatedReport = CWBB();
    m_impl->validatedInvoices = InvoiceAnalysisResult();

    QString contextError;
    if (moduleId != QStringLiteral("purchase-sales-invoices")
            && !LoadBusinessContext(parameters, m_impl->context, contextError))
        return AnalysisValidationResult(false, contextError);

    if (moduleId == QStringLiteral("purchase-sales-invoices"))
    {
        const QStringList industries={"consumer-retail","manufacturing","real-estate","construction",
            "software-internet","life-services","modern-services","medical","finance","other"};
        const int industry=industries.indexOf(parameters.industry);
        if(industry<0)return AnalysisValidationResult(false,QStringLiteral("请选择行业"));
        const ENUM_CWTJ_HY values[]={ehy_KXP_LSY,ehy_ZZY,ehy_FDC,ehy_JZGC,ehy_RJ_HLW,ehy_SHFW,ehy_XDFW,ehy_YL,ehy_JR,ehy_QT};
        m_impl->context.industry=values[industry];
        m_impl->context.summary=QString();
        if (filePaths.count() != 2)
            return AnalysisValidationResult(false, QStringLiteral("请分别选择一份进项发票和一份销项发票文件"));
        for (const QString& filePath : filePaths)
        {
            if(filePath.isEmpty())continue;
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
        m_impl->validatedVersions = FileVersions(filePaths);
        AnalysisValidationResult validation(
            true,
            QStringLiteral("进项、销项发票字段、企业身份及金额数据校验通过"));
        validation.invoicePreview = InvoiceProcessingPreview(m_impl->validatedInvoices);
        return validation;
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
    const QStringList versions = FileVersions(filePaths);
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
    if (versions != FileVersions(filePaths))
        return AnalysisValidationResult(false, QStringLiteral("导入过程中财务报表发生变化，请重新导入"));
    m_impl->validatedVersions = versions;
    AnalysisValidationResult validation(
        true,
        QStringLiteral("资产负债表、利润表及报告期间校验通过（PDF 仅解析文本型报表，不执行 OCR）"));
    validation.financialPreview = FinancialPreview(m_impl->validatedReport);
    return validation;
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
        if(FileVersions(filePaths)!=m_impl->validatedVersions)
            return AnalysisGenerationResult(false,QString(),QStringLiteral("发票文件已变化，请重新导入后生成报告"));
        QString outputDirectory;
        QString renderError;
        if (!InvoiceReportRenderer::RenderOriginal(
                m_impl->validatedInvoices, m_impl->context.industry, outputDirectory, renderError))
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
            m_impl->outputRoot,
            m_impl->context.industry,
            static_cast<ENUM_Report_Theme>(financialTheme),
            static_cast<ENUM_Report_Theme>(taxTheme),
            m_impl->context.taxpayerType, m_impl->context.enterpriseSize, m_impl->context.region,
            parameters.reportAppearance.pptTheme.isEmpty() ? parameters.reportAppearance.financialPptTheme : parameters.reportAppearance.pptTheme,
            parameters.reportAppearance.pptTheme.isEmpty() ? parameters.reportAppearance.taxPptTheme : parameters.reportAppearance.pptTheme))
    {
        return AnalysisGenerationResult(false, QString(), renderError);
    }

    return AnalysisGenerationResult(true, outputDirectory, QStringLiteral("HTML 和 PPTX 报告已生成"));
}

AnalysisReviewResult LegacyBusinessAnalysisAdapter::Review(
    const QString& moduleId, const QStringList& files, const AnalysisParameters& parameters)
{
    AnalysisReviewResult review;
    m_impl->analysisId.clear();
    if (moduleId != QStringLiteral("financial-statements"))
    {
        review.message = QStringLiteral("该模块不支持财务简报");
        return review;
    }
    if (moduleId != m_impl->validatedModuleId || files != m_impl->validatedFiles)
    {
        const AnalysisValidationResult validation = Validate(moduleId, files, parameters);
        if (!validation.passed) { review.message = validation.message; return review; }
    }
    if (FileVersions(files) != m_impl->validatedVersions)
    {
        review.message = QStringLiteral("财务报表已改变，请重新导入后分析");
        return review;
    }
    if (!LoadBusinessContext(parameters, m_impl->context, review.message)) return review;
    m_impl->validatedParameters = parameters;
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

    m_impl->reviewedReport = m_impl->validatedReport;
    m_impl->reviewedContext = m_impl->context;
    m_impl->reviewedFinancial = financial;
    m_impl->reviewedTax = tax;
    m_impl->analysisId = QUuid::createUuid().toString();
    const AnalysisReportDocument document = AnalysisReportComposer::Compose(
            m_impl->validatedReport, financial, tax, m_impl->context.summary);
    AnalysisSummary& summary = review.summary;
    summary.analysisId = m_impl->analysisId;
    summary.company = document.company;
    summary.period = document.period;
    summary.context = m_impl->context.summary;
    summary.financialAdvantages = financial.strListAdv;
    summary.financialRisks = financial.strListWeak;
    summary.financialActions = financial.strListYD;
    summary.financialAdvantageDetails = financial.strListAdvMS;
    summary.financialRiskDetails = financial.strListWeakMS;
    summary.financialActionDetails = financial.strListYDMS;
    summary.financialConclusion = financial.strEnding;
    summary.taxScore = tax.nfs;
    summary.taxTitle = tax.strFSTitle;
    summary.taxConclusion = tax.strFSMS;
    for (const SWFX_MS& finding : tax.vecAdv)
    {
        summary.taxAdvantages.append(finding.strTitle);
        summary.taxAdvantageDetails.append(finding.strMS);
    }
    for (const SWFX_MS& finding : tax.vecWeak)
    {
        summary.taxRisks.append(finding.strTitle);
        summary.taxRiskDetails.append(finding.strMS);
    }
    const FinancialPreviewData preview = FinancialPreview(m_impl->validatedReport);
    summary.dashboardAmountUnit = preview.amountUnit;
    summary.dashboardValues = preview.values;
    review.succeeded = true;
    return review;
}

AnalysisGenerationResult LegacyBusinessAnalysisAdapter::Export(
    const QString& moduleId, const AnalysisExportRequest& request)
{
    if (moduleId != QStringLiteral("financial-statements")
            || request.analysisId.isEmpty()
            || request.analysisId != m_impl->analysisId)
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
    CWBB outputReport = m_impl->reviewedReport;
    if (request.hideCompanyName)
    {
        outputReport.zcfzb.strGS = AnalysisDisplayCompany(outputReport.zcfzb.strGS, true);
        outputReport.lrb.strGS = AnalysisDisplayCompany(outputReport.lrb.strGS, true);
    }
    if (!NativeReportRenderer::RenderReportPackage(outputReport,
            m_impl->reviewedFinancial, m_impl->reviewedTax, m_impl->reviewedContext.summary,
            directory, error, m_impl->outputRoot, m_impl->reviewedContext.industry,
            static_cast<ENUM_Report_Theme>(financialTheme), static_cast<ENUM_Report_Theme>(taxTheme),
            m_impl->reviewedContext.taxpayerType, m_impl->reviewedContext.enterpriseSize, m_impl->reviewedContext.region,
            request.appearance.pptTheme.isEmpty() ? request.appearance.financialPptTheme : request.appearance.pptTheme,
            request.appearance.pptTheme.isEmpty() ? request.appearance.taxPptTheme : request.appearance.pptTheme, selection))
        return AnalysisGenerationResult(false, QString(), error);
    const QString name = selection.financial ? QStringLiteral("财务状况分析报告") : QStringLiteral("税务风险评估报告");
    return AnalysisGenerationResult(true, QDir(directory).filePath(name + QLatin1Char('.') + request.format));
}
