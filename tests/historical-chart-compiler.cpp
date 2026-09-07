#include "app/historicalchartcompiler.h"
#include <QCoreApplication>
#include <QFile>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QTextStream>
int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    if (app.arguments().size() != 4) return 1;
    QFile input(app.arguments()[1]), definitions(app.arguments()[2]);
    if (!input.open(QIODevice::ReadOnly) || !definitions.open(QIODevice::ReadOnly)) return 2;
    QList<HistoricalChart> charts; QMap<QString,QString> fragments; QString error;
    if (!HistoricalChartCompiler::Compile(QString::fromUtf8(input.readAll()),definitions.readAll(),charts,fragments,error))
    { QTextStream(stderr)<<error<<endl; return 3; }
    QJsonArray list;
    for (const auto& chart:charts) list.append(QJsonObject{{"id",chart.id},{"theme",chart.theme},{"width",chart.width},{"height",chart.height},{"option",QJsonObject::fromVariantMap(chart.option)}});
    QFile output(app.arguments()[3]); if (!output.open(QIODevice::WriteOnly)) return 4;
    output.write(QJsonDocument(list).toJson());
}
