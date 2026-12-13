#include "businessworkbookreader.h"
#include "parsecwtj.h"

#include <QCoreApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>

QDateTime g_timeStart = QDateTime::currentDateTime();

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    if (app.arguments().size() < 2 || app.arguments().size() > 3) return 2;
    BusinessWorkbookReader reader;
    QString error;
    int pages = 0;
    std::vector<QString> paths;
    for (const auto& path : app.arguments().mid(1)) {
        FinancialWorkbook part;
        if (!reader.Read(path, part, error)) return 3;
        pages += part.SheetCount();
        paths.push_back(path);
    }
    std::vector<CWBB> reports;
    const bool parsed = ParseCWTJ::ParseSelectFiles(paths, reports, error, reader);
    QJsonObject result{{"parsed", parsed}, {"pages", pages}};
    if (parsed && reports.size() == 1) {
        const auto& income = reports.front().lrb;
        auto& balance = reports.front().zcfzb;
        result["incomeOracle"] = income.djlr_bq == -100 && income.dglfy_bq == 90;
        result["balanceOracle"] = balance.GetValue("资产总计", true) == 5000
                              && balance.GetValue("资产总计", false) == 3000;
    }
    QTextStream(stdout) << QJsonDocument(result).toJson(QJsonDocument::Compact);
    return 0;
}
