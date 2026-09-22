#include <QtTest>
#include <QTemporaryDir>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "taxparametercatalog.h"
class TaxParameterTest : public QObject
{
    Q_OBJECT
private slots:
    void nationalVersions() {
        TaxParameterCatalog catalog;QVERIFY(catalog.Load());TaxParameterVersion value;
        QVERIFY(catalog.Find("childEducation",QStringLiteral("全国"),QDate(2022,12,31),value));QCOMPARE(value.value,1000.0);
        QVERIFY(catalog.Find("childEducation",QStringLiteral("全国"),QDate(2023,1,1),value));QCOMPARE(value.value,2000.0);
        QVERIFY(catalog.Find("childEducation",QStringLiteral("全国"),QDate(2023,1,2),value));QCOMPARE(value.value,2000.0);
        QVERIFY(!catalog.Find("infant",QStringLiteral("全国"),QDate(2021,12,31),value));QVERIFY(value.id.isEmpty());
        QVERIFY(catalog.Find("infant",QStringLiteral("全国"),QDate(2022,1,1),value));QCOMPARE(value.value,1000.0);
        QVERIFY(catalog.Find("infant",QStringLiteral("全国"),QDate(2023,1,1),value));QCOMPARE(value.value,2000.0);
        QVERIFY(catalog.Find("elderShared",QStringLiteral("全国"),QDate(2023,1,1),value));QCOMPARE(value.value,1500.0);
    }
    void noFallback() {
        TaxParameterCatalog catalog;QVERIFY(catalog.Load());TaxParameterVersion value;
        QVERIFY(catalog.Find("socialMin",QStringLiteral("上海"),QDate(2025,7,1),value));QCOMPARE(value.value,7460.0);
        QVERIFY(catalog.Find("socialMax",QStringLiteral("上海"),QDate(2025,12,31),value));QCOMPARE(value.value,37302.0);
        QVERIFY(!catalog.Find("socialMin",QStringLiteral("上海"),QDate(2025,6,30),value));QVERIFY(value.id.isEmpty());
        QVERIFY(!catalog.Find("socialMin",QStringLiteral("上海"),QDate(2026,1,1),value));
        QVERIFY(!catalog.Find("socialMin",QStringLiteral("北京"),QDate(2025,7,1),value));
        QVERIFY(!catalog.Find("fundRate",QStringLiteral("上海"),QDate(2025,7,1),value));
        QVERIFY(!catalog.Find("childEducation",QStringLiteral("全国"),QDate(2026,9,23),value));
        QVERIFY(!catalog.Find("childEducation",QStringLiteral("全国"),QDate(),value));
    }
    void invalidCatalogClearsPrior() {
        QFile resource(":/smart-tax/parameters.json");QVERIFY(resource.open(QIODevice::ReadOnly));
        const auto original=QJsonDocument::fromJson(resource.readAll()).object();
        QTemporaryDir directory;QVERIFY(directory.isValid());const auto path=directory.filePath("parameters.json");
        TaxParameterCatalog catalog;
        for(int mode=0;mode<5;++mode) {
            QVERIFY(catalog.Load());auto root=original;auto versions=root["versions"].toArray();auto first=versions[0].toObject();
            if(mode==0)versions.append(first);
            if(mode==1){first["source"]="missing";versions[0]=first;}
            if(mode==2){first["value"]=-1;versions[0]=first;}
            if(mode==3){first["coveredThrough"]="2030-01-01";versions[0]=first;}
            if(mode==4){first["effectiveTo"]="bad-date";versions[0]=first;}
            root["versions"]=versions;QFile file(path);QVERIFY(file.open(QIODevice::WriteOnly));file.write(QJsonDocument(root).toJson());file.close();
            QVERIFY(!catalog.Load(path));QVERIFY(catalog.Versions().isEmpty());QVERIFY(!catalog.Error().isEmpty());
        }
    }
};
QTEST_GUILESS_MAIN(TaxParameterTest)
#include "tax-parameter-test.moc"
