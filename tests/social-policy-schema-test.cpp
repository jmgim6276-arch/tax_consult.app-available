#include <QtTest>
#include <QTemporaryDir>
#include <QJsonDocument>
#include <QJsonArray>
#include "socialcontribution.h"
#include "contentcatalog.h"
class SocialPolicySchemaTest:public QObject{
    Q_OBJECT
    QTemporaryDir dir;
    QJsonObject source(){return {{"title","Synthetic source"},{"url","https://example.gov.cn/synthetic"},{"authority","Synthetic authority"},{"published_on","2026-01-01"},{"checked_on","2026-11-17"},{"effective_from","2026-01-01"},{"effective_to","2026-12-31"},{"scope","Synthetic scope; not production policy"}};}
    QJsonObject region(){
        QJsonObject components;
        for(const auto& key:{"social_base","housing_base"})components[key]=QJsonObject{{"state","verified"},{"min",1000},{"max",10000},{"source",source()}};
        for(int i=0;i<7;++i)for(const auto& side:{"employee","employer"})components[SocialContribution::ItemKey(i)+"_"+side]=QJsonObject{{"state","verified"},{"percent",8},{"model","percentage"},{"rounding","half_up_cent"},{"source",source()}};
        return {{"id","synthetic"},{"name","Synthetic"},{"version",1},{"review_status",QStringLiteral("待核实适用期")},{"scope","Synthetic scope"},{"components",components}};
    }
    bool load(QJsonObject object,QList<SocialContributionRules>* rules){
        QFile file(dir.filePath("regions.json"));if(!file.open(QIODevice::WriteOnly))return false;
        file.write(QJsonDocument(QJsonObject{{"schema_version",2},{"regions",QJsonArray{object}}}).toJson());file.close();
        qputenv("SYY_SOCIAL_CONTRIBUTION_DATA",QFile::encodeName(file.fileName()));QString error;return SocialContribution::Load(rules,&error);
    }
private slots:
    void init(){ContentCatalog::Reset();ContentCatalog::Current().selectedOn=QDate(2026,11,17);}
    void cleanup(){qunsetenv("SYY_SOCIAL_CONTRIBUTION_DATA");ContentCatalog::Reset();}
    void verifiedComponentsPreserveScopeAndCalculate(){QList<SocialContributionRules> list;QVERIFY(load(region(),&list));QCOMPARE(list.size(),1);QVERIFY(list[0].ReadyToCalculate());QVERIFY(list[0].sourceDescription.contains("Synthetic authority"));QVERIFY(list[0].sourceDescription.contains("https://example.gov.cn/synthetic"));const auto result=SocialContribution::Calculate(list[0],1234.56);QVERIFY(result.valid);QCOMPARE(result.employee[0],qint64(9876));}
    void pendingNullAndExplicitZeroAreDifferent(){
        auto r=region(),components=r["components"].toObject();components["pension_employee"]=QJsonObject{{"state","pending"},{"percent",QJsonValue()}};r["components"]=components;QList<SocialContributionRules> list;
        QVERIFY(load(r,&list));QVERIFY(!list[0].rates[0].employeeKnown);QVERIFY(!SocialContribution::Calculate(list[0],2000).valid);
        auto item=components["pension_employee"].toObject();item["percent"]=0;components["pension_employee"]=item;r["components"]=components;QVERIFY(!load(r,&list));
        item=QJsonObject{{"state","verified"},{"percent",0},{"model","percentage"},{"rounding","half_up_cent"},{"source",source()}};components["pension_employee"]=item;r["components"]=components;
        QVERIFY(load(r,&list));QVERIFY(list[0].rates[0].employeeKnown);QVERIFY(list[0].rates[0].employeeApplicable);QCOMPARE(SocialContribution::Calculate(list[0],2000).employee[0],qint64(0));
        item["state"]="not_applicable";item["percent"]=QJsonValue();components["pension_employee"]=item;r["components"]=components;QVERIFY(load(r,&list));QVERIFY(!list[0].rates[0].employeeApplicable);
    }
    void componentExpiryDoesNotInvalidateOtherReferences(){auto r=region(),components=r["components"].toObject(),item=components["social_base"].toObject(),src=source();src["effective_to"]="2026-06-30";item["source"]=src;components["social_base"]=item;r["components"]=components;QList<SocialContributionRules> list;QVERIFY(load(r,&list));QVERIFY(!list[0].socialReferenceKnown);QVERIFY(list[0].housingReferenceKnown);QVERIFY(!list[0].ReadyToCalculate());list[0].useActualBases=true;list[0].actualSocialBase=2000;list[0].actualHousingBase=2000;QVERIFY(list[0].ReadyToCalculate());}
    void rejectMalformedSourceUrls(){
        for(const auto& url:{"https://[","https://example.gov.cn:bad/policy","https://example.gov.cn:65536/policy"}){
            auto r=region(),components=r["components"].toObject(),item=components["social_base"].toObject(),src=source();
            src["url"]=url;item["source"]=src;components["social_base"]=item;r["components"]=components;
            QList<SocialContributionRules> list;QVERIFY(!load(r,&list));
        }
    }
    void rejectMissingSourceUnsupportedModelAndBadDates(){
        for(const auto& mutation:{"authority","fixed","rounding","date"}){
            auto r=region(),components=r["components"].toObject(),item=components["medical_employee"].toObject(),src=source();
            if(QString(mutation)=="authority")src.remove("authority");if(QString(mutation)=="date")src["published_on"]="2026-99-99";
            item["source"]=src;if(QString(mutation)=="fixed")item["model"]="fixed";if(QString(mutation)=="rounding")item["rounding"]="whole_yuan";
            components["medical_employee"]=item;r["components"]=components;QList<SocialContributionRules> list;QVERIFY(!load(r,&list));
        }
    }
};
QTEST_MAIN(SocialPolicySchemaTest)
#include "social-policy-schema-test.moc"
