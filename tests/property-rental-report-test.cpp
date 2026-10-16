#include "propertyrentalreport.h"
#include "propertyrentalpanel.h"
#include <QtTest>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextDocument>
#ifdef PROPERTY_RENTAL_SOURCE_ORACLE
#include "../build/property-rental-source/original-reference.h"
#endif

class PropertyRentalReportTest : public QObject {
    Q_OBJECT
private slots:
    void originalNumericFixtures()
    {
        QFile file(QFINDTESTDATA("smart-tax/dialog-oracle.json"));QVERIFY(file.open(QIODevice::ReadOnly));
        int count=0;
        for(const auto& value:QJsonDocument::fromJson(file.readAll()).array()) {
            auto fixture=value.toObject();if(fixture["scenario"]!="property-rental")continue;
            SmartTaxResult result;result.ok=true;
            auto inputs=fixture["input"].toObject(),outputs=fixture["output"].toObject();
            for(auto it=inputs.begin();it!=inputs.end();++it)result.inputsInYuan[it.key()]=it.value().toDouble();
            for(auto it=outputs.begin();it!=outputs.end();++it){SmartTaxRow row;row.id=it.key();row.value=it.value().toDouble();result.rows<<row;}
            const QString html=PropertyRentalReport::Original(result);QTextDocument document;document.setHtml(html);
            const QString text=document.toPlainText();QVERIFY2(!text.contains(QChar::ReplacementCharacter),qPrintable(text));
#ifdef PROPERTY_RENTAL_SOURCE_ORACLE
            QTextDocument reference;reference.setHtml(PropertyRentalSourceOracle::Original(result));
            QCOMPARE(text,reference.toPlainText());
#endif
            const bool receipt=inputs["receipt"].toInt()==1 && inputs["rent"].toDouble()<1010;
            const QList<QPair<QString,QString>> labels={{"property",QStringLiteral("缴房产税：")},{"vat",QStringLiteral("缴增值税：")},
                {"stamp",QStringLiteral("缴印花税：")},{"incomeTax",QStringLiteral("缴个税：")}};
            for(const auto& entry:labels) {
                if(receipt && (entry.first=="vat" || entry.first=="stamp" || (entry.first=="incomeTax" && inputs["rent"].toDouble()<=800)))continue;
                QString expected;expected.sprintf("%.2f",outputs[entry.first].toDouble());
                QVERIFY2(text.contains(entry.second+expected),qPrintable(QString::number(count)+" "+entry.second+expected+" / "+text));
            }
            if(!receipt || inputs["rent"].toDouble()>800) {
                QVERIFY(text.contains(QStringLiteral("合计交税：")));QVERIFY(text.contains(QStringLiteral("最终到手：")));
                QVERIFY(text.contains(QStringLiteral("综合税率：")));QVERIFY(text.contains('%'));QVERIFY(!text.contains("%%"));
            }
            QTextDocument preview;preview.setHtml(PropertyRentalPanel::Preview(html));
            QCOMPARE(preview.toPlainText(),text); // palette/layout adaptation must not drop any body text
            ++count;
        }
        QCOMPARE(count,3168);
    }
    void errorHasNoReport() {QVERIFY(PropertyRentalReport::Original(SmartTaxResult()).isEmpty());}
};
QTEST_MAIN(PropertyRentalReportTest)
#include "property-rental-report-test.moc"
