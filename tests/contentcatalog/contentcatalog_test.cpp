#include "../../app/contentcatalog.h"
#include <QtTest>
#include <QTemporaryDir>
#include <cstdio>
#include "../../app/loaninterestanimation.h"
#include "../../app/minimumwagecatalog.h"
#include "../../app/socialcontribution.h"
#include "../../app/deductionitems.h"
#include "../../app/taxparametercatalog.h"
#include "../../app/contracttemplate.h"

class ContentTests : public QObject {
    Q_OBJECT
private slots:
    void cleanup() { ContentCatalog::Reset(); }
    void manifestRejectsPathsAndDuplicateKeys() {
        const QByteArray payload="{\"contactText\":\"test\"}";
        QJsonObject entry{{"key","support-config"},{"kind","support"},{"version",1},{"state","published"},
            {"bytes",payload.size()},{"sha256",QString::fromLatin1(QCryptographicHash::hash(payload,QCryptographicHash::Sha256).toHex())},
            {"url","/api/v2/content/versions/1"}};
        auto manifest=[&](QJsonArray entries) {return QJsonDocument(QJsonObject{{"schemaVersion",1},{"entries",entries}}).toJson();};
        ContentCatalog::Snapshot parsed;
        QVERIFY(ContentCatalog::ParseManifest(manifest({entry}),&parsed));
        QVERIFY(!ContentCatalog::ParseManifest(manifest({entry,entry}),&parsed));
        entry["url"]="https://another-origin.example/token";
        QVERIFY(!ContentCatalog::ParseManifest(manifest({entry}),&parsed));
        entry["url"]="/api/v2/content/versions/1";entry["key"]="../escape";
        QVERIFY(!ContentCatalog::ParseManifest(manifest({entry}),&parsed));
    }
    void immutableSelectionChecksHashAndDoesNotFallbackAfterWithdrawal() {
        QTemporaryDir directory;QVERIFY(directory.isValid());
        const QByteArray payload="{\"contactText\":\"test\"}";
        const QString hash=QString::fromLatin1(QCryptographicHash::hash(payload,QCryptographicHash::Sha256).toHex());
        QJsonObject item{{"sha256",hash},{"bytes",payload.size()},{"state","published"},{"version",7}};
        QVERIFY(!ContentCatalog::SavePayload(directory.path(),item,"tampered"));
        QVERIFY(ContentCatalog::SavePayload(directory.path(),item,payload));
        ContentCatalog::Current().directory=directory.path();ContentCatalog::Current().entries["support-config"]=item;
        QCOMPARE(ContentCatalog::Document("support-config").value("contactText").toString(),QString("test"));
        QCOMPARE(ContentCatalog::Path("not-published","shipped"),QString("shipped"));
        item["state"]="unavailable";ContentCatalog::Current().entries["support-config"]=item;
        QVERIFY(ContentCatalog::Path("support-config","shipped").isEmpty());
        item["state"]="published";item["effectiveTo"]="2000-01-01";ContentCatalog::Current().entries["support-config"]=item;
        QVERIFY(ContentCatalog::Path("support-config","shipped").isEmpty());
        item.remove("effectiveTo");ContentCatalog::Current().entries["support-config"]=item;
        QFile corrupted(directory.path()+"/"+hash);QVERIFY(corrupted.open(QIODevice::WriteOnly));corrupted.write("bad");corrupted.close();
        QVERIFY(ContentCatalog::Path("support-config","shipped").isEmpty());
    }
};
int main(int argc,char** argv) {
    QCoreApplication application(argc,argv);
    const auto args=application.arguments();
    if(args.size()==3 && args[1]=="--export-lessons") {
        QJsonArray lessons;
        for(int i=0;i<5;++i) {
            const auto lesson=LoanInterestAnimation::Content(i);QJsonArray steps;
            for(const auto& step:lesson.steps)steps.append(QJsonObject{{"title",step.title},{"text",step.text},{"left",step.left},{"right",step.right},{"flow",step.flow}});
            lessons.append(QJsonObject{{"key","loan-interest-lesson-"+QString::number(i)},{"title",lesson.title},{"kind","help"},
                {"source",QStringLiteral("从已验收客户端说明迁入，保持原来源与参考性质。")},
                {"document",QJsonObject{{"title",lesson.title},{"sources",lesson.sources},{"steps",steps}}}});
        }
        QSaveFile file(args[2]);const auto bytes=QJsonDocument(lessons).toJson();
        return file.open(QIODevice::WriteOnly) && file.write(bytes)==bytes.size() && file.commit()?0:2;
    }
    if(args.size()==3 && args[1]=="--verify-published") {
        QFile file(args[2]);if(!file.open(QIODevice::ReadOnly))return 2;
        ContentCatalog::Snapshot snapshot;if(!ContentCatalog::ParseManifest(file.readAll(),&snapshot))return 3;
        snapshot.directory=QFileInfo(args[2]).absolutePath();ContentCatalog::Current()=snapshot;
        for(auto it=snapshot.entries.constBegin();it!=snapshot.entries.constEnd();++it)
            if(ContentCatalog::Available(it.value()) && ContentCatalog::Path(it.key()).isEmpty())return 4;
        MinimumWageCatalog wages;QList<SocialContributionRules> social;TaxParameterCatalog tax;
        if(!wages.Load() || !SocialContribution::Load(&social,nullptr) || !DeductionItems::Load().IsValid() || !tax.Load())return 5;
        int contracts=0;
        for(auto it=snapshot.entries.constBegin();it!=snapshot.entries.constEnd();++it) {
            if(it.value().value("kind").toString()!="contract")continue;
            ContractTemplate form;QString error;
            if(!form.Load(ContentCatalog::Path(it.key()),error)) {qWarning()<<it.key()<<error;return 6;}
            QMap<QString,QString> fields;for(const auto& field:form.Fields())fields[field.id]="Synthetic verification";
            QByteArray package;QStringList paragraphs;
            if(!form.Fill(fields,package,paragraphs,error)) {qWarning()<<it.key()<<error;return 7;}
            ++contracts;
        }
        if(contracts<1)return 8;
        std::printf("Verified %d published entries, four parameter readers and %d fillable templates.\n",snapshot.entries.size(),contracts);return 0;
    }
    ContentTests tests;return QTest::qExec(&tests,argc,argv);
}
#include "contentcatalog_test.moc"
