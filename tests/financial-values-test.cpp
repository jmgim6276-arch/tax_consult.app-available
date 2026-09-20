#include "legacybusinessanalysisadapter.h"
#include "businessworkbookreader.h"
#include "parsecwtj.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>

QJsonObject Statement(const FinancialStatementValues& values)
{
    const auto amount=[](const FinancialAmountSource& value) {
        const QStringList states={"present","missing-row","blank","invalid","untracked"};
        return QJsonObject{{"state",states[int(value.state)]},{"value",value.value},
            {"raw",value.rawText},{"location",value.location}};
    };
    QJsonArray rows;
    for (const auto& row : values.rows)
        rows.append(QJsonObject{{"key",row.key},{"label",row.label},{"originalItem",row.originalItem},
            {"itemLocation",row.itemLocation},{"group",row.group},{"current",amount(row.current)},
            {"comparison",amount(row.comparison)}});
    const QStringList unitStates={"known","missing","unknown","conflicting"};
    return QJsonObject{{"statement",values.statement},{"file",values.fileName},{"sheet",values.sheetName},
        {"period",values.period},{"currentColumn",values.currentColumn},{"comparisonColumn",values.comparisonColumn},
        {"unit",values.unit},{"unitState",unitStates[int(values.unitState)]},{"rawUnit",values.rawUnit},
        {"unitLocation",values.unitLocation},{"rows",rows}};
}

QJsonArray Details(const QVector<AnalysisDetailSection>& details)
{
    QJsonArray sections;
    for (const auto& section : details) {
        QJsonArray rows;
        for (const auto& row : section.rows)
            rows.append(QJsonObject{{"id",row.id},{"label",row.label},{"originalItem",row.originalItem},{"group",row.group},
                {"previous",row.previousValue},{"current",row.currentValue},{"previousSource",row.previousSource},
                {"currentSource",row.currentSource},{"difference",row.difference},{"changeRate",row.changeRate},
                {"changeReason",row.changeReason}});
        sections.append(QJsonObject{{"id",section.id},{"title",section.title},{"unit",section.unit},{"rows",rows},
            {"previousColumn",section.previousColumn},{"currentColumn",section.currentColumn},
            {"basis",section.comparisonBasis},{"period",section.period}});
    }
    return sections;
}

int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    if (app.arguments().size()!=4) return 1;
    const QDir fixtures(app.arguments()[1]);
    qputenv("SYY_EXCEL_PARSER_PATH", QFile::encodeName(app.arguments()[2]+"/excel-parser.exe"));
    qputenv("SYY_PDF_PARSER_PATH", QFile::encodeName(app.arguments()[2]+"/pdf-parser.exe"));
    AnalysisParameters p;
    p.industry="manufacturing"; p.taxpayerType="general"; p.enterpriseSize="small-micro"; p.region="urban";
    QJsonObject captures;
    for (const QString& name : fixtures.entryList(QStringList()<<"*.xlsx"<<"*.pdf",QDir::Files)) {
        const QString path=fixtures.filePath(name);
        BusinessWorkbookReader reader;
        std::vector<QString> paths{path}; std::vector<CWBB> reports; QString error;
        const bool parsed=ParseCWTJ::ParseSelectFiles(paths,reports,error,reader);
        LegacyBusinessAnalysisAdapter adapter;
        const auto review=adapter.Review("financial-statements",QStringList()<<path,p);
        QJsonObject item{{"parsed",parsed},{"succeeded",review.succeeded}};
        if (!reports.empty()) {
            const auto& r=reports.front();
            item["amounts"]=QJsonArray{r.lrb.dyysr_bq,r.lrb.dyycb_bq,r.lrb.dcwfy_bq,r.lrb.djlr_bq};
            item["units"]=QJsonArray{r.zcfzb.strDW,r.lrb.strDW};
        }
        if (review.succeeded) {
            item["company"]=review.summary.company; item["period"]=review.summary.period; item["context"]=review.summary.context;
            item["balance"]=Statement(review.summary.balanceValues);
            item["income"]=Statement(review.summary.incomeValues);
            item["balanceDetails"]=Details(review.summary.balanceDetails);
            item["incomeDetails"]=Details(review.summary.incomeDetails);
            QJsonArray findings;
            for (const auto& finding : review.summary.financialFindings) {
                QJsonArray evidence;
                for (const auto& link : finding.evidence)
                    evidence.append(QJsonObject{{"target",link.targetId},{"label",link.label},{"values",link.values}});
                findings.append(QJsonObject{{"id",finding.id},{"rule",finding.ruleId},{"kind",finding.kind},
                    {"title",finding.title},{"explanation",finding.explanation},{"period",finding.period},
                    {"context",finding.context},{"calculation",finding.calculation},{"source",finding.behaviorSource},
                    {"status",finding.approvalStatus},{"gap",finding.approvalGap},{"evidence",evidence}});
            }
            item["findings"]=findings;
            item["advantages"]=QJsonArray::fromStringList(review.summary.financialAdvantages);
            item["risks"]=QJsonArray::fromStringList(review.summary.financialRisks);
            item["actions"]=QJsonArray::fromStringList(review.summary.financialActions);
            item["conclusion"]=review.summary.financialConclusion;
            item["score"]=review.summary.taxScore;
            item["taxTitle"]=review.summary.taxTitle;
            item["taxConclusion"]=review.summary.taxConclusion;
            item["taxAdvantages"]=QJsonArray::fromStringList(review.summary.taxAdvantages);
            item["taxRisks"]=QJsonArray::fromStringList(review.summary.taxRisks);
            QJsonArray metrics;
            for (const auto& m : review.summary.metrics)
                metrics.append(QJsonObject{{"id",m.id},{"label",m.label},{"value",m.value},{"unit",m.unit},
                    {"source",m.source},{"basis",m.basis},{"reason",m.unavailableReason}});
            item["metrics"]=metrics;
            const QJsonObject retained=Statement(review.summary.incomeValues);
            p.industry="construction";
            if (adapter.Review("financial-statements",QStringList()<<fixtures.filePath("damaged.xlsx"),p).succeeded) return 3;
            if (Statement(review.summary.incomeValues)!=retained) return 4;
            adapter.ClearSession();
            AnalysisExportRequest request;
            request.analysisId=review.summary.analysisId; request.reportType="financial"; request.format="html";
            if (adapter.Export("financial-statements",request).succeeded) return 5;
            p.industry="manufacturing";
        }
        captures[name]=item;
        QTextStream(stdout)<<name<<": "<<(review.succeeded ? "reviewed" : "rejected")<<endl;
    }
    QFile output(app.arguments()[3]);
    if (!output.open(QIODevice::WriteOnly)) return 2;
    output.write(QJsonDocument(captures).toJson());
    return 0;
}
