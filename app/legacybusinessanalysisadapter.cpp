#include "legacybusinessanalysisadapter.h"

#include "businessworkbookreader.h"
#include "invoiceimportcontroller.h"
#include "invoicereportrenderer.h"
#include "legacyfinancialanalysisengine.h"
#include "nativereportrenderer.h"
#include "parsecwtj.h"
#include "swtjzb.h"

#include <QDateTime>
#include <QFileInfo>
#include <QMap>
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
};

LegacyBusinessAnalysisAdapter::LegacyBusinessAnalysisAdapter()
    : m_impl(new Impl)
{
}

LegacyBusinessAnalysisAdapter::~LegacyBusinessAnalysisAdapter()
{
    delete m_impl;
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
            m_impl->context.taxpayerType, m_impl->context.enterpriseSize, m_impl->context.region))
    {
        return AnalysisGenerationResult(false, QString(), renderError);
    }

    return AnalysisGenerationResult(true, outputDirectory, QStringLiteral("HTML 和 PPTX 报告已生成"));
}
