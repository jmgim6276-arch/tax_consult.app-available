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
#ifndef Q_MOC_RUN
#include "../../app/taxburdenpanel.h"
#include "../../app/invoiceupliftpanel.h"
#include "../../app/severancepanel.h"
#endif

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
    void cacheIsScopedCompleteAndRetainsWithdrawals() {
        QTemporaryDir directory;QVERIFY(directory.isValid());
        const QByteArray payload="{\"contactText\":\"cached\"}";
        const QString hash=QString::fromLatin1(QCryptographicHash::hash(payload,QCryptographicHash::Sha256).toHex());
        QJsonObject item{{"key","support-config"},{"kind","support"},{"sha256",hash},{"bytes",payload.size()},
            {"state","published"},{"version",7},{"url","/api/v2/content/versions/7"}};
        auto manifest=[&]() {return QJsonDocument(QJsonObject{{"schemaVersion",1},{"entries",QJsonArray{item}}}).toJson();};
        ContentCatalog::Snapshot cached;
        QVERIFY(ContentCatalog::SaveManifest(directory.path(),"account-A:modules-A",manifest()));
        QVERIFY(!ContentCatalog::LoadVerifiedCache(directory.path(),"account-A:modules-A",&cached));
        QVERIFY(ContentCatalog::SavePayload(directory.path(),item,payload));
        QVERIFY(ContentCatalog::LoadVerifiedCache(directory.path(),"account-A:modules-A",&cached));
        QVERIFY(!ContentCatalog::LoadVerifiedCache(directory.path(),"account-B:modules-A",&cached));
        QVERIFY(!ContentCatalog::LoadVerifiedCache(directory.path(),"account-A:modules-B",&cached));
        ContentCatalog::Current()=cached;QVERIFY(!ContentCatalog::Path("support-config").isEmpty());
        item["state"]="unavailable";
        QVERIFY(ContentCatalog::SaveManifest(directory.path(),"account-A:modules-A",manifest()));
        QVERIFY(ContentCatalog::LoadVerifiedCache(directory.path(),"account-A:modules-A",&cached));
        ContentCatalog::Current()=cached;QVERIFY(ContentCatalog::Path("support-config","shipped").isEmpty());
        item["state"]="published";item["version"]=8;item["url"]="/api/v2/content/versions/8";
        item["sha256"]=QString(64,'a');
        QVERIFY(ContentCatalog::SaveManifest(directory.path(),"account-A:modules-A",manifest()));
        QVERIFY(!ContentCatalog::LoadVerifiedCache(directory.path(),"account-A:modules-A",&cached));
    }
    void moduleChangesCannotResurrectOlderManifest() {
        QTemporaryDir directory;const QByteArray payload="{}";
        const QString hash=QString::fromLatin1(QCryptographicHash::hash(payload,QCryptographicHash::Sha256).toHex());
        QJsonObject item{{"key","help"},{"kind","help"},{"sha256",hash},{"bytes",2},{"state","published"},{"version",1},{"url","/api/v2/content/versions/1"}};
        auto manifest=[&]() {return QJsonDocument(QJsonObject{{"schemaVersion",1},{"entries",QJsonArray{item}}}).toJson();};
        ContentCatalog::Snapshot cached;
        QVERIFY(ContentCatalog::SavePayload(directory.path(),item,payload));
        QVERIFY(ContentCatalog::SaveManifest(directory.path(),"account-A",manifest(),"modules-A"));
        QVERIFY(ContentCatalog::LoadVerifiedCache(directory.path(),"account-A",&cached,"modules-A"));
        item["state"]="unavailable";
        QVERIFY(ContentCatalog::SaveManifest(directory.path(),"account-A",manifest(),"modules-B"));
        QVERIFY(!ContentCatalog::LoadVerifiedCache(directory.path(),"account-A",&cached,"modules-A"));
        QVERIFY(ContentCatalog::LoadVerifiedCache(directory.path(),"account-A",&cached,"modules-B"));
        ContentCatalog::Current()=cached;QVERIFY(ContentCatalog::Path("help").isEmpty());
    }
    void blockedReferenceConsumersDoNotResurrectBuiltins() {
        QVERIFY(!TaxBurdenUi::IndustryRates().isEmpty());
        QVERIFY(!InvoiceUpliftUi::Margins().isEmpty());
        QVERIFY(!SeveranceUi::Wages().isEmpty());
        ContentCatalog::Current().allowBundledFallback=false;
        QVERIFY(TaxBurdenUi::IndustryRates().isEmpty());
        QVERIFY(InvoiceUpliftUi::Margins().isEmpty());
        QVERIFY(SeveranceUi::Wages().isEmpty());
        QVERIFY(SeveranceUi::OriginalNotes().isEmpty());
    }
    void socialConsumerUsesSnapshotDate() {
        QTemporaryDir directory;
        QJsonObject rates;
        for(int i=0;i<7;++i)rates[SocialContribution::ItemKey(i)]=QJsonObject{{"employee",0},{"employer",0}};
        QJsonObject range{{"min",1000},{"max",10000}};
        QJsonObject region{{"id","synthetic"},{"name","Synthetic"},{"version",1},{"review_status",QStringLiteral("已复核")},
            {"effective_from","2000-01-01"},{"effective_to","2000-01-31"},
            {"bases",QJsonObject{{"social",range},{"housing",range}}},{"rates_percent",rates}};
        QJsonObject document{{"schema_version",1}};
        document["regions"]=QJsonArray{region};const QByteArray payload=QJsonDocument(document).toJson();
        QJsonObject item{{"sha256",QString::fromLatin1(QCryptographicHash::hash(payload,QCryptographicHash::Sha256).toHex())},{"bytes",payload.size()},{"state","published"}};
        QVERIFY(ContentCatalog::SavePayload(directory.path(),item,payload));
        ContentCatalog::Current().directory=directory.path();ContentCatalog::Current().entries["social-contribution"]=item;
        ContentCatalog::Current().selectedOn=QDate(2000,1,31);
        QList<SocialContributionRules> rows;QString error;QVERIFY(SocialContribution::Load(&rows,&error));
        QVERIFY(SocialContribution::IsCurrent(rows.first(),&error));
        ContentCatalog::Current().selectedOn=QDate(2000,2,1);
        QVERIFY(!SocialContribution::IsCurrent(rows.first(),&error));
    }
    void corruptManifestAndPayloadAreRejected() {
        QTemporaryDir directory;const QByteArray payload="{}";
        const QString hash=QString::fromLatin1(QCryptographicHash::hash(payload,QCryptographicHash::Sha256).toHex());
        QJsonObject item{{"key","help"},{"kind","help"},{"sha256",hash},{"bytes",2},{"state","published"},{"version",1},{"url","/api/v2/content/versions/1"}};
        const QByteArray manifest=QJsonDocument(QJsonObject{{"schemaVersion",1},{"entries",QJsonArray{item}}}).toJson();
        QVERIFY(ContentCatalog::SaveManifest(directory.path(),"scope",manifest));
        QVERIFY(ContentCatalog::SavePayload(directory.path(),item,payload));
        ContentCatalog::Snapshot cached;QVERIFY(ContentCatalog::LoadVerifiedCache(directory.path(),"scope",&cached));
        QFile file(directory.path()+"/"+hash);QVERIFY(file.open(QIODevice::WriteOnly));file.write("xx");file.close();
        QVERIFY(!ContentCatalog::LoadVerifiedCache(directory.path(),"scope",&cached));
        QVERIFY(ContentCatalog::SavePayload(directory.path(),item,payload));
        const QString manifestHash=QString::fromLatin1(QCryptographicHash::hash(manifest,QCryptographicHash::Sha256).toHex());
        file.setFileName(directory.path()+"/manifest-"+manifestHash+".json");QVERIFY(file.open(QIODevice::WriteOnly));file.write("{}");file.close();
        QVERIFY(!ContentCatalog::LoadVerifiedCache(directory.path(),"scope",&cached));
    }
    void effectiveDateIsFrozenAndMissingDataDoesNotUseBundledValues() {
        QJsonObject item{{"state","published"},{"effectiveFrom","2026-11-01"},{"effectiveTo","2026-11-16"}};
        ContentCatalog::Current().selectedOn=QDate(2026,11,16);
        QVERIFY(ContentCatalog::Available(item));
        QVERIFY(!ContentCatalog::Available(item,QDate(2026,11,17)));
        QVERIFY(ContentCatalog::Available(item));
        ContentCatalog::Current().allowBundledFallback=false;
        QVERIFY(ContentCatalog::Path("minimum-wage","unverified-shipped-file").isEmpty());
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
