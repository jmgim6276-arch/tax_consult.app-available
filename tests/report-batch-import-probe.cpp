#include <QCoreApplication>
#include <QTextStream>
#include "reportbatchimport.h"
#include "reportbatchpanel.h"
#include "integratedreportpage.h"

// Native worker-boundary probe. Prints structural evidence only, never source
// identifiers, amounts, company names, paths, or the full parser response.
int main(int argc,char** argv){
    QCoreApplication app(argc,argv);const auto args=app.arguments();
    if(args.size()!=3)return 2;
    auto storage=std::make_shared<QTemporaryDir>();QJsonObject result;QString error;
    const bool ok=ReportBatchImport::Run(QJsonObject{{"sources",QJsonArray{args[2]}}},args[1],storage,[]{return true;},result,error);
    QJsonArray entries;
    for(const auto& value:result.value("files").toArray()){
        const auto file=value.toObject(),inspection=file.value("inspection").toObject();
        entries.append(QJsonObject{{"status",file.value("status")},{"roles",inspection.value("roles")},
                                  {"direction",file.value("direction")},
                                  {"rows",inspection.value("invoice").toObject().value("rowCount")}});
    }
    QJsonObject summary{{"passed",ok},{"entries",entries},{"needsReview",!result.value("selection").toObject().value("ready").toBool()}};
    if(!ok)summary["error"]=error;
    QTextStream stream(stdout);stream.setCodec("UTF-8");stream<<QJsonDocument(summary).toJson();
    return ok?0:1;
}
