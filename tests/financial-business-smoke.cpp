#include "app/nativereportrenderer.h"
#include "app/businessworkbookreader.h"
#include "app/legacyfinancialanalysisengine.h"
#include "parsecwtj.h"
#include "swtjzb.h"

#include <QApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QTemporaryDir>
#include <QTextStream>

#include <vector>

QDateTime g_timeStart = QDateTime::currentDateTime();

namespace
{
int Fail(const QString& message, int exitCode)
{
    QTextStream(stderr) << "FAIL: " << message << endl;
    return exitCode;
}
}

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);
    const QStringList arguments = application.arguments();
    if (arguments.count() != 3 && arguments.count() != 4 && arguments.count() != 8 && arguments.count() != 9 && arguments.count() != 10)
    {
        return Fail(QStringLiteral(
            "expected <workbook-path> <excel-parser-path> "
            "[output-root industry taxpayer-type enterprise-size region]"), 1);
    }

    ENUM_CWTJ_HY industry = ehy_RJ_HLW;
    ENUM_CWBB_QYLX taxpayerType = eqylx_xgm;
    ENUM_CWBB_QYSX enterpriseSize = eqysx_xwqy;
    ENUM_CWBB_DQ region = edq_sq;
    QString contextSummary = QStringLiteral(
        "业务参数：软件与互联网｜小规模纳税人｜小微企业｜城区");
    if (arguments.count() >= 8)
    {
        bool industryOk = false;
        bool taxpayerOk = false;
        bool sizeOk = false;
        bool regionOk = false;
        const int industryValue = arguments.at(4).toInt(&industryOk);
        const int taxpayerValue = arguments.at(5).toInt(&taxpayerOk);
        const int sizeValue = arguments.at(6).toInt(&sizeOk);
        const int regionValue = arguments.at(7).toInt(&regionOk);
        if (!industryOk || industryValue < ehy_KXP_LSY || industryValue > ehy_QT
                || !taxpayerOk || taxpayerValue < eqylx_xgm || taxpayerValue > eqylx_ybnsr
                || !sizeOk || sizeValue < eqysx_xwqy || sizeValue > eqysx_ybqy
                || !regionOk || regionValue < edq_sq || regionValue > edq_qt)
        {
            return Fail(QStringLiteral("analysis context enum value is out of range"), 1);
        }

        industry = static_cast<ENUM_CWTJ_HY>(industryValue);
        taxpayerType = static_cast<ENUM_CWBB_QYLX>(taxpayerValue);
        enterpriseSize = static_cast<ENUM_CWBB_QYSX>(sizeValue);
        region = static_cast<ENUM_CWBB_DQ>(regionValue);
        const QStringList industries = QStringList()
                << QStringLiteral("消费品及零售") << QStringLiteral("制造业")
                << QStringLiteral("房地产") << QStringLiteral("建筑工程")
                << QStringLiteral("软件与互联网") << QStringLiteral("生活服务")
                << QStringLiteral("现代服务") << QStringLiteral("医疗")
                << QStringLiteral("金融") << QStringLiteral("其他行业");
        const QStringList taxpayerTypes = QStringList()
                << QStringLiteral("小规模纳税人") << QStringLiteral("一般纳税人");
        const QStringList enterpriseSizes = QStringList()
                << QStringLiteral("小微企业") << QStringLiteral("高新技术企业")
                << QStringLiteral("一般企业");
        const QStringList regions = QStringList()
                << QStringLiteral("城区") << QStringLiteral("乡镇")
                << QStringLiteral("其他地区");
        contextSummary = QStringLiteral("业务参数：%1｜%2｜%3｜%4")
                .arg(industries.at(industryValue),
                     taxpayerTypes.at(taxpayerValue),
                     enterpriseSizes.at(sizeValue),
                     regions.at(regionValue));
    }

    const QString workbookPath = QFileInfo(arguments.at(1)).absoluteFilePath();
    const QString parserPath = QFileInfo(arguments.at(2)).absoluteFilePath();
    if (!QFileInfo(workbookPath).isFile() || !QFileInfo(parserPath).isFile())
        return Fail(QStringLiteral("workbook or parser worker is missing"), 2);

    qputenv("SYY_EXCEL_PARSER_PATH", parserPath.toUtf8());

    std::vector<QString> paths;
    paths.push_back(workbookPath);
    std::vector<CWBB> reports;
    QString parseError;
    BusinessWorkbookReader workbookReader;
    if (!ParseCWTJ::ParseSelectFiles(paths, reports, parseError, workbookReader))
    {
        parseError.replace(workbookPath, QStringLiteral("<workbook>"));
        return Fail(parseError, 3);
    }
    if (reports.size() != 1)
        return Fail(QStringLiteral("one workbook did not produce one financial report"), 4);
    const QString balanceUnit = reports.front().zcfzb.strDW;
    const QString incomeUnit = reports.front().lrb.strDW;
    if ((balanceUnit != QStringLiteral("元") && balanceUnit != QStringLiteral("万元"))
            || (incomeUnit != QStringLiteral("元") && incomeUnit != QStringLiteral("万元")))
    {
        return Fail(QStringLiteral("report currency units were not normalized"), 5);
    }

    SWFX_RESULT riskResult;
    SWTJ_ZB engine;
    if (!engine.GetZHFXZB(reports.front(),
                         riskResult,
                         industry,
                         taxpayerType,
                         enterpriseSize,
                         region))
    {
        return Fail(QStringLiteral("tax risk engine rejected the parsed report"), 5);
    }

    CWZT_RESULT financialResult;
    QString financialError;
    if (!LegacyFinancialAnalysisEngine::Analyze(
            reports.front(), industry, financialResult, financialError))
    {
        return Fail(financialError, 6);
    }
    if (financialResult.strEnding.trimmed().isEmpty()
            || (financialResult.strListAdv.isEmpty() && financialResult.strListWeak.isEmpty()))
    {
        return Fail(QStringLiteral("legacy financial rules returned no material conclusion"), 7);
    }

    QTemporaryDir temporaryOutputRoot;
    QString outputRootPath = temporaryOutputRoot.path();
    if (arguments.count() >= 4)
    {
        outputRootPath = QFileInfo(arguments.at(3)).absoluteFilePath();
        if (!QDir().mkpath(outputRootPath))
            return Fail(QStringLiteral("requested report directory could not be created"), 6);
    }
    else if (!temporaryOutputRoot.isValid())
    {
        return Fail(QStringLiteral("temporary report directory could not be created"), 6);
    }

    QString outputDirectory;
    QString renderError;
    if (!NativeReportRenderer::RenderReportPackage(
            reports.front(),
            financialResult,
            riskResult,
            contextSummary,
            outputDirectory,
            renderError,
            outputRootPath,
            industry,
            arguments.count() >= 9 ? static_cast<ENUM_Report_Theme>(arguments[8].toInt()) : etheme_random,
            arguments.count() >= 10 ? static_cast<ENUM_Report_Theme>(arguments[9].toInt()) : etheme_random,
            taxpayerType, enterpriseSize, region))
    {
        return Fail(renderError, 7);
    }

    const QString financialHtmlPath = outputDirectory + QStringLiteral("/财务状况分析报告.html");
    const QString financialPptxPath = outputDirectory + QStringLiteral("/财务状况分析报告.pptx");
    const QString taxHtmlPath = outputDirectory + QStringLiteral("/税务风险评估报告.html");
    const QString taxPptxPath = outputDirectory + QStringLiteral("/税务风险评估报告.pptx");
    QFile financialHtmlFile(financialHtmlPath);
    QFile taxHtmlFile(taxHtmlPath);
    if (!financialHtmlFile.open(QIODevice::ReadOnly | QIODevice::Text)
            || !taxHtmlFile.open(QIODevice::ReadOnly | QIODevice::Text))
        return Fail(QStringLiteral("financial or tax HTML report is missing"), 8);
    const QString financialHtml = QString::fromUtf8(financialHtmlFile.readAll());
    const QString taxHtml = QString::fromUtf8(taxHtmlFile.readAll());
    const QRegularExpression scorePattern(QStringLiteral("id=\"overallScore\"[^>]*>(-?\\d+)</span>"));
    const QRegularExpressionMatch scoreMatch = scorePattern.match(taxHtml);
    if (!scoreMatch.hasMatch() || scoreMatch.captured(1).toInt() != riskResult.nfs)
        return Fail(QStringLiteral("tax HTML score differs from the analysis result"), 9);
    if (!financialHtml.contains(QStringLiteral("关键财务指标分析"))
            || !taxHtml.contains(QStringLiteral("税务健康度得分"))
            || !QFileInfo(financialPptxPath).isFile()
            || QFileInfo(financialPptxPath).size() == 0
            || !QFileInfo(taxPptxPath).isFile()
            || QFileInfo(taxPptxPath).size() == 0)
    {
        return Fail(QStringLiteral("generated HTML/PPTX report is incomplete"), 9);
    }

    QTextStream(stdout)
        << "PASS: one-workbook Calamine -> financial/tax analysis -> full native HTML/PPTX package smoke test."
        << endl;
    return 0;
}
