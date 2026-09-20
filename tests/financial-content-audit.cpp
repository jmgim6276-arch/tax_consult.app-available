// Issue #21: behavior capture only. Production random and calculation code is unchanged.
#include "cwtjdccw.h"
#include "historicalfinancialsource.h"
#include "historicalfinancialrenderer.h"
#include "historicalchartcompiler.h"
#include "legacyfinancialanalysisengine.h"
#include "legacybusinessanalysisadapter.h"
#include "analysisreportcomposer.h"
#include "businessworkbookreader.h"
#include "nativereportrenderer.h"
#include "legacypresentationrenderer.h"
#include "parsecwtj.h"
#include "swtjzb.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>

void ResetOracleRandom(unsigned seed);

namespace {
bool Write(const QString& path, const QByteArray& data)
{
    QFile file(path);
    return file.open(QIODevice::WriteOnly) && file.write(data) == data.size();
}
QJsonArray Rows(const QVector<ReportComparisonRow>& rows)
{
    QJsonArray out;
    for (const auto& row : rows)
        out.append(QJsonObject{{"label",row.label},{"previous",row.previousValue},
            {"current",row.currentValue},{"hasChangeRate",row.hasChangeRate},
            {"changeRate",row.changeRate},{"assessment",row.assessment}});
    return out;
}
QJsonArray Balance(const std::vector<ZCFZB_Item>& rows)
{
    QJsonArray out;
    for (const auto& row : rows)
        out.append(QJsonObject{{"label",row.strName},{"opening",row.dqc},
            {"closing",row.dqm},{"children",Balance(row.vecSubItem)}});
    return out;
}
QJsonObject Findings(const CWZT_RESULT& result)
{
    return QJsonObject{{"advantages",QJsonArray::fromStringList(result.strListAdv)},
        {"advantagesDetail",QJsonArray::fromStringList(result.strListAdvMS)},
        {"risks",QJsonArray::fromStringList(result.strListWeak)},
        {"risksDetail",QJsonArray::fromStringList(result.strListWeakMS)},
        {"actions",QJsonArray::fromStringList(result.strListYD)},
        {"actionsDetail",QJsonArray::fromStringList(result.strListYDMS)},
        {"conclusion",result.strEnding}};
}
QJsonArray Income(const LRB& income)
{
    QJsonArray out;
#define CAPTURE_INCOME(field, label) out.append(QJsonObject{{"field",#field},{"label",QStringLiteral(label)}, {"current",income.field##_bq},{"previous",income.field##_sq}})
    CAPTURE_INCOME(dyysr,"营业收入"); CAPTURE_INCOME(dyycb,"营业成本");
    CAPTURE_INCOME(dsjjfj,"税金及附加"); CAPTURE_INCOME(dcswhjss,"城市维护建设税");
    CAPTURE_INCOME(dxsfy,"销售费用"); CAPTURE_INCOME(dglfy,"管理费用");
    CAPTURE_INCOME(dywzdf,"业务招待费"); CAPTURE_INCOME(dyffy,"研发费用");
    CAPTURE_INCOME(dcwfy,"财务费用"); CAPTURE_INCOME(dlxfy,"利息费用");
    CAPTURE_INCOME(dlxsr,"利息收入"); CAPTURE_INCOME(dtzsy,"投资收益");
    CAPTURE_INCOME(dqtsy,"其他收益"); CAPTURE_INCOME(djcktqsy,"净敞口套期收益");
    CAPTURE_INCOME(dgyjzbdsy,"公允价值变动收益"); CAPTURE_INCOME(dxyjzss,"信用减值损失");
    CAPTURE_INCOME(dzcjzss,"资产减值损失"); CAPTURE_INCOME(dzcczsy,"资产处置收益");
    CAPTURE_INCOME(dyylr,"营业利润"); CAPTURE_INCOME(dyywsr,"营业外收入");
    CAPTURE_INCOME(dyywzc,"营业外支出"); CAPTURE_INCOME(dlrze,"利润总额");
    CAPTURE_INCOME(dsdsfy,"所得税费用"); CAPTURE_INCOME(djlr,"净利润");
#undef CAPTURE_INCOME
    return out;
}
bool Capture(const QString& fixture, const QString& directory, unsigned seed,
             const LegacyPresentationOptions& ppt, QString& error)
{
    if (!QDir().mkpath(directory)) { error="Cannot create capture directory"; return false; }
    AnalysisParameters parameters;
    parameters.industry="manufacturing"; parameters.taxpayerType="general";
    parameters.enterpriseSize="small-micro"; parameters.region="urban";
    LegacyBusinessAnalysisAdapter adapter;
    ResetOracleRandom(seed);
    const auto review=adapter.Review("financial-statements",QStringList()<<fixture,parameters);
    if (!review.succeeded) { error=review.message; return false; }
    std::vector<CWBB> parsed;
    BusinessWorkbookReader reader;
    std::vector<QString> files{fixture};
    if (!ParseCWTJ::ParseSelectFiles(files,parsed,error,reader)
            || parsed.size()!=1) return false;
    CWBB report=parsed.front();
    SWFX_RESULT tax;
    SWTJ_ZB taxEngine;
    CWZT_RESULT financial;
    ResetOracleRandom(seed);
    if (!taxEngine.GetZHFXZB(report,tax,ehy_ZZY,eqylx_ybnsr,eqysx_xwqy,edq_sq)
            || !LegacyFinancialAnalysisEngine::Analyze(report,ehy_ZZY,financial,error)) return false;
    // Ensure the independent parser/engine capture corresponds to the actual brief.
    const auto& summary=review.summary;
    if (summary.financialAdvantages!=financial.strListAdv || summary.financialRisks!=financial.strListWeak
            || summary.financialActions!=financial.strListYD || summary.financialConclusion!=financial.strEnding) {
        error="Brief and controlled engine findings differ"; return false;
    }
    QJsonArray briefMetrics;
    for (const auto& m : summary.metrics)
        briefMetrics.append(QJsonObject{{"label",m.label},{"value",m.value},{"unit",m.unit},
            {"basis",m.basis},{"source",m.source},{"unavailableReason",m.unavailableReason}});
    const auto document=AnalysisReportComposer::Compose(report,financial,tax,parameters.Summary());
    QJsonArray modelMetrics;
    for (const auto& m : document.financialMetrics)
        modelMetrics.append(QJsonObject{{"label",m.label},{"formula",m.formula},{"hasValue",m.hasValue},
            {"value",m.value},{"assessment",m.assessment}});
    QJsonObject record{{"seed",int(seed)},{"company",summary.company},{"period",summary.period},
        {"parameters",summary.context},{"balanceUnit",report.zcfzb.strDW},{"incomeUnit",report.lrb.strDW},
        {"balance",Balance(report.zcfzb.vecItem)},{"income",Income(report.lrb)},
        {"briefMetrics",briefMetrics},{"findings",Findings(financial)},
        {"genericAmountUnit",document.amountUnit},{"genericAssets",Rows(document.assetRows)},
        {"genericLiabilities",Rows(document.liabilityRows)},{"genericEquity",Rows(document.equityRows)},
        {"genericIncome",Rows(document.incomeRows)},{"genericExpenses",Rows(document.expenseRows)},
        {"genericMetrics",modelMetrics},{"balanceLabels",QJsonArray{report.zcfzb.strQCName,report.zcfzb.strQMName}},
        {"incomeLabels",QJsonArray{report.lrb.strSQName,report.lrb.strBQName}}};
    QString py=directory+"/archived.py",oldHtml=directory+"/archived.html",spec,htmlTemplate;
    ResetOracleRandom(seed);
    if (!CWTJ_DC_CW::GenerateReport(report,financial,false,py,oldHtml,error,ehy_ZZY,etheme_simple)) return false;
    QFile original(py);
    if (!original.open(QIODevice::ReadOnly)) { error="Archived script missing"; return false; }
    const QString source=QString::fromUtf8(original.readAll());
    const int chartStart=source.indexOf("def generate_webpage():")+QString("def generate_webpage():").size();
    const int chartEnd=source.indexOf("    html_template =");
    const int htmlStart=source.indexOf("<!DOCTYPE html>");
    const int htmlEnd=source.indexOf("</html>",htmlStart)+7;
    if (chartStart<23 || chartEnd<=chartStart || htmlStart<0 || htmlEnd<=htmlStart) {
        error="Archived output boundaries changed"; return false;
    }
    const QString oldSpec=source.mid(chartStart,chartEnd-chartStart).trimmed();
    const QString oldTemplate=source.mid(htmlStart,htmlEnd-htmlStart).trimmed();
    ResetOracleRandom(seed);
    if (!HistoricalFinancialSource::GenerateReport(report,financial,false,spec,htmlTemplate,error,ehy_ZZY,etheme_simple)) return false;
    record["narrativeVariant"]=HistoricalFinancialSource::s_nMSType;
    record["archivedChartSourceEqual"]=oldSpec==spec.trimmed();
    record["archivedTemplateEqual"]=oldTemplate==htmlTemplate.trimmed();
    QFile schema(":/historical/historical-chart-schema.json");
    if (!schema.open(QIODevice::ReadOnly)) return false;
    QList<HistoricalChart> charts;
    QMap<QString,QString> fragments;
    if (!HistoricalChartCompiler::Compile(spec,schema.readAll(),charts,fragments,error)) return false;
    QJsonArray chartData;
    for (const auto& chart : charts)
        chartData.append(QJsonObject{{"id",chart.id},{"option",QJsonObject::fromVariantMap(chart.option)}});
    record["charts"]=chartData;
    if (!Write(directory+"/archived-template.html",oldTemplate.toUtf8())
            || !Write(directory+"/current-template.html",htmlTemplate.toUtf8())
            || !Write(directory+"/archived-charts.txt",oldSpec.toUtf8())
            || !Write(directory+"/current-charts.txt",spec.toUtf8())) return false;
    ReportOutputSelection selection;
    selection.financial=true; selection.tax=false; selection.html=true; selection.pptx=true;
    QString generated;
    ResetOracleRandom(seed);
    if (!NativeReportRenderer::RenderReportPackage(report,financial,tax,parameters.Summary(),generated,error,
        directory,ehy_ZZY,etheme_simple,etheme_simple,eqylx_ybnsr,eqysx_xwqy,edq_sq,QString(),QString(),selection)) return false;
    record["nativeOutput"]=QDir(directory).relativeFilePath(generated);
    // Explicit legacy mode; never modify the installed app's configuration.
    ResetOracleRandom(seed);
    if (!LegacyPresentationRenderer::Render(report,financial,tax,ehy_ZZY,eqylx_ybnsr,eqysx_xwqy,edq_sq,
        ppt,directory+"/legacy.pptx",QString(),error)) return false;
    return Write(directory+"/capture.json",QJsonDocument(record).toJson());
}
}

int main(int argc,char** argv)
{
    QApplication application(argc,argv);
    const QStringList args=application.arguments();
    if (args.size()!=6) {
        QTextStream(stderr)<<"Expected: generated-fixtures parser-worker output-root legacy-python templates"<<endl;
        return 1;
    }
    if (QFileInfo(QCoreApplication::applicationDirPath()+"/legacy-ppt.ini").exists()
            || !qgetenv("SYY_LEGACY_PPT_CONFIG").isEmpty()) {
        QTextStream(stderr)<<"Run in an isolated test build without legacy-ppt.ini"<<endl; return 1;
    }
    qputenv("SYY_EXCEL_PARSER_PATH",args[2].toUtf8());
    LegacyPresentationOptions ppt;
    ppt.pythonPath=args[4]; ppt.templateDirectory=args[5];
    for (const QString& name : QStringList{"A","B","B-yuan","B-mixed"}) {
        for (unsigned seed : {1u,5u}) {
            const QString directory=QDir(args[3]).absoluteFilePath(name+"-"+QString::number(seed));
            QString error;
            if (!Capture(QDir(args[1]).absoluteFilePath(name+".xlsx"),directory,seed,ppt,error)) {
                QTextStream(stderr)<<"FAIL "<<name<<" seed "<<seed<<": "<<error<<endl; return 2;
            }
            QTextStream(stdout)<<"CAPTURED "<<name<<" seed "<<seed<<endl;
        }
    }
    return 0;
}
