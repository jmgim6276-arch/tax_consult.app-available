// Concentrated same-month, same-seller inputs catch accidental copies of
// growing invoice sets in report rendering, after the importer has succeeded.
#include "historicalinvoicesource.h"
#include <QCoreApplication>
#include <QElapsedTimer>
#include <cstdio>

int main(int argc, char** argv)
{
    QCoreApplication app(argc, argv);
    JXX_FP_INFO row;
    row.strKPRQ = "2026-01-01";
    row.strXFMC = QStringLiteral("合成销方");
    row.strGFMC = QStringLiteral("合成购方");
    row.strSPMC = QStringLiteral("*示例*商品");
    row.strFPPZ = QStringLiteral("专用");
    row.strSL = "13%";
    row.strJE = "100";
    row.strSE = "13";
    row.strJSHJ = "113";
    row.strKPR = QStringLiteral("示例");
    std::vector<JXX_FP_INFO> purchases, sales;
    for (int i = 0; i < 50001; ++i) {
        row.strFPHM = QString::number(81000000 + i);
        purchases.push_back(row);
        if (i < 7) sales.push_back(row);
    }
    // Legitimate extra lines on the last invoice must not inflate ticket count.
    purchases.push_back(purchases.back());
    QString chart, html, error;
    QElapsedTimer time;
    time.start();
    if (!HistoricalInvoiceSource::GenerateReport(sales,purchases,ehy_ZZY,chart,html,error)
            || chart.isEmpty() || !html.contains(QStringLiteral("50001 张"))
            || html.contains(QStringLiteral("50002 张")))
        return 1;
    std::printf("%lld\n",static_cast<long long>(time.elapsed()));
    return 0;
}
