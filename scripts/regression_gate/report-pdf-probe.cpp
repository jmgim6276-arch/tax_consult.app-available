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
    if (app.arguments().size() != 2) return 2;
    BusinessWorkbookReader reader;
    QString error;
    FinancialWorkbook workbook;
    const QString path = app.arguments().at(1);
    if (!reader.Read(path, workbook, error)) return 3;
    std::vector<QString> paths{path};
    std::vector<CWBB> reports;
    const bool parsed = ParseCWTJ::ParseSelectFiles(paths, reports, error, reader);
    QJsonObject result{{"parsed", parsed}, {"pages", workbook.SheetCount()}};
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
