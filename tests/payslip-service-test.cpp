#include "accountclient.h"
#include "accountstore.h"
#include "payslipaccountservice.h"
#include <QtTest>

class PayslipServiceTest:public QObject {
    Q_OBJECT
    QUrl origin;QTemporaryDir accountDirectory;WorkAuthorization authorization;
    QScopedPointer<AccountClient> client;
    QJsonObject result;QString error;QByteArray attachment;
    bool Call(PayslipAccountService& service,const QString& action,const QJsonObject& data=QJsonObject(),int deadline=30000){
        bool done=false;result={};error.clear();
        service.Request(action,data,[&](const QJsonObject& value,const QString& problem){result=value;error=problem;done=true;});
        QElapsedTimer elapsed;elapsed.start();while(!done&&elapsed.elapsed()<deadline)QTest::qWait(10);
        return done;
    }
    QJsonObject Draft(const QString& name,int count=2){
        QJsonArray messages;for(int i=0;i<count;++i)messages.append(QJsonObject{{"sourceRow",i+2},{"recipient",QString("employee%1@example.invalid").arg(i)},{"subject",QStringLiteral("匿名工资条")},{"body","SYNTHETIC_WAGE_MARKER_ONLY"},{"filename",QString("payslip_%1.xlsx").arg(i+2)},{"attachment",QString::fromLatin1(attachment.toBase64())},{"sha256",QString::fromLatin1(QCryptographicHash::hash(attachment,QCryptographicHash::Sha256).toHex())}});
        return {{"displayName",name},{"senderRevision","7"},{"sender",result["sender"]},{"messages",messages}};
    }
    QJsonObject Events(){QFile file(QString::fromLocal8Bit(qgetenv("PAYSLIP_MOCK_EVENTS")));if(!file.open(QIODevice::ReadOnly))return {};return QJsonDocument::fromJson(file.readAll()).object();}
private slots:
    void initTestCase(){
        QCoreApplication::setApplicationVersion("0.4.3.1107");
        QString phone="13900000000",password="anonymous-test-password";
        const auto privateFixture=QString::fromLocal8Bit(qgetenv("PAYSLIP_REAL_FIXTURE"));
        if(privateFixture.isEmpty())origin=QUrl(QString::fromLocal8Bit(qgetenv("PAYSLIP_SERVICE_ORIGIN")));
        else {QFile file(privateFixture);QVERIFY(file.open(QIODevice::ReadOnly));const auto value=QJsonDocument::fromJson(file.readAll()).object();origin=QUrl(value["baseUrl"].toString());const auto user=value["accounts"].toArray().first().toObject();phone=user["phone"].toString();password=user["password"].toString();}
        QVERIFY(origin.scheme()=="http"&&origin.host()=="127.0.0.1");
        const auto persistentAccount=QString::fromLocal8Bit(qgetenv("PAYSLIP_HTTP_ACCOUNT_DIRECTORY"));
        client.reset(new AccountClient(origin,persistentAccount.isEmpty()?accountDirectory.path():persistentAccount,true,&authorization));QVERIFY(client->Start());QTRY_VERIFY_WITH_TIMEOUT(!client->Busy(),15000);
        if(!qgetenv("PAYSLIP_REQUIRE_RESTORED_SESSION").isEmpty())QVERIFY2(client->HasSession(),qPrintable(client->Message()));
        if(!client->HasSession())client->Login(phone,password,"anonymous-payroll-http-test");
        QTRY_VERIFY_WITH_TIMEOUT(!client->Busy(),15000);QVERIFY2(client->HasSession(),qPrintable(client->Message()));
        const auto xlsx=QString::fromLocal8Bit(qgetenv("PAYSLIP_XLSX_FIXTURE"));
        if(xlsx.isEmpty())attachment="anonymous-binary-fixture";else{QFile file(xlsx);QVERIFY(file.open(QIODevice::ReadOnly));attachment=file.readAll();QVERIFY(attachment.startsWith("PK"));}
    }
    void missingStatusEndpointCannotSubmitOrBecomeAvailable(){
        QTemporaryDir readyRoot;PayslipAccountService ready(client.data(),origin,readyRoot.path());
        QVERIFY(Call(ready,"status"));QVERIFY(error.isEmpty());QVERIFY(result["available"].toBool());
        const auto draft=Draft("missing-production-endpoint");const auto before=Events();
        QTemporaryDir otherDirectory,taskRoot;WorkAuthorization auth;
        AccountClient other(origin,otherDirectory.path(),true,&auth);QVERIFY(other.Start());
        QTRY_VERIFY_WITH_TIMEOUT(!other.Busy(),10000);other.Login("13900000008","anonymous-test-password","missing-endpoint-test");
        QTRY_VERIFY_WITH_TIMEOUT(!other.Busy(),10000);QVERIFY(other.HasSession());
        PayslipAccountService missing(&other,origin,taskRoot.path());
        QVERIFY(Call(missing,"status"));QVERIFY(!error.isEmpty());
        QVERIFY(!result["available"].toBool());QVERIFY(!result["canSend"].toBool());QVERIFY(!missing.Busy());
        QVERIFY(Call(missing,"submit",draft));QVERIFY(!error.isEmpty());QVERIFY(!missing.Busy());
        QCOMPARE(Events()["starts"].toInt(),before["starts"].toInt());
        QCOMPARE(Events()["uploads"].toInt(),before["uploads"].toInt());
        QCOMPARE(Events()["commits"].toInt(),before["commits"].toInt());
        QCOMPARE(Events()["status404"].toInt()-before["status404"].toInt(),2);
    }
    void emptyDisplayNameSurvivesSubmitRecoverAndBinding(){
        QTemporaryDir root;QJsonObject draft;QJsonValue id;
        {PayslipAccountService service(client.data(),origin,root.path());QVERIFY(Call(service,"status"));draft=Draft("");
            QVERIFY(Call(service,"submit",draft));QVERIFY2(error.isEmpty(),qPrintable(error));id=result["id"];QCOMPARE(result["displayName"].toString(),QString());}
        {PayslipAccountService service(client.data(),origin,root.path());QVERIFY(Call(service,"recover"));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(result["id"].toString(),id.toString());
            QVERIFY(Call(service,"bind-draft",draft));QVERIFY2(error.isEmpty(),qPrintable(error));QVERIFY(result["originalDraftLoaded"].toBool());
            QVERIFY(Call(service,"cancel",{{"confirmed",true},{"expectedRevision",result["revision"]}}));QVERIFY(error.isEmpty());
            QVERIFY(Call(service,"close",{{"confirmed",true}}));QVERIFY(error.isEmpty());}
    }
    void submitReplayRecoverAndCancel(){
        QTemporaryDir root;QJsonObject submitted;QJsonObject draft;
        {PayslipAccountService service(client.data(),origin,root.path());QVERIFY(Call(service,"status"));QVERIFY(error.isEmpty());QVERIFY(result["available"].toBool());const auto runName=QString::fromLocal8Bit(qgetenv("PAYSLIP_HTTP_RUN_NAME"));draft=Draft(runName.isEmpty()?QString("ordinary"):runName);
            QVERIFY(Call(service,"submit",draft));QVERIFY2(error.isEmpty(),qPrintable(error));submitted=result;QCOMPARE(result["items"].toArray().size(),2);QCOMPARE(result["counts"].toObject()["queued"].toInt(),2);
            QVERIFY(Call(service,"submit",draft));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(result["id"],submitted["id"]);}
        {PayslipAccountService restored(client.data(),origin,root.path());QVERIFY(Call(restored,"recover"));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(result["id"],submitted["id"]);QVERIFY(!result["originalDraftLoaded"].toBool());
            const auto revision=result["revision"];QVERIFY(Call(restored,"cancel",{{"confirmed",true},{"expectedRevision",revision}}));QVERIFY2(error.isEmpty(),qPrintable(error));QVERIFY(result["complete"].toBool());QCOMPARE(result["counts"].toObject()["cancelled"].toInt(),2);
            QVERIFY(Call(restored,"close",{{"confirmed",true}}));QVERIFY(error.isEmpty());QVERIFY(result["closed"].toBool());}
    }
    void droppedResponsesReuseSameBatchAndOperation(){
        for(const QString mode:QStringList{"drop-start","drop-upload","drop-commit"}){
            QTemporaryDir root;PayslipAccountService service(client.data(),origin,root.path());QVERIFY(Call(service,"status"));auto draft=Draft(mode);const auto before=Events();
            QVERIFY(Call(service,"submit",draft));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(result["counts"].toObject()["queued"].toInt(),2);QCOMPARE(Events()["enqueued"].toInt()-before["enqueued"].toInt(),2);
            if(mode=="drop-commit")QCOMPARE(Events()["commits"].toInt()-before["commits"].toInt(),1);
        }
    }
    void paginationRestartsOnRevisionChangeAndReturnsAllRows(){
        QTemporaryDir root;PayslipAccountService service(client.data(),origin,root.path());QVERIFY(Call(service,"status"));auto draft=Draft("revisions",60);
        QVERIFY(Call(service,"submit",draft));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(result["items"].toArray().size(),60);QCOMPARE(result["counts"].toObject()["queued"].toInt(),60);QVERIFY(!result["complete"].toBool());
        QVERIFY(Call(service,"query"));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(result["items"].toArray().size(),60);
    }
    void explicitRetryExcludesUnknownAndPreservesFrozenDraft(){
        QTemporaryDir root;PayslipAccountService service(client.data(),origin,root.path());QVERIFY(Call(service,"status"));auto draft=Draft("failure");
        QVERIFY(Call(service,"submit",draft));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(result["counts"].toObject()["unknown"].toInt(),1);const QString revision=result["revision"].toString();const int retries=Events()["retries"].toInt();
        QVERIFY(Call(service,"retry",{{"confirmed",true},{"expectedRevision",revision},{"sourceRows",QJsonArray{2,3}}}));QVERIFY(!error.isEmpty());QCOMPARE(Events()["retries"].toInt(),retries);
        QVERIFY(Call(service,"retry",{{"confirmed",true},{"expectedRevision",revision},{"sourceRows",QJsonArray{2}}}));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(result["counts"].toObject()["queued"].toInt(),1);QCOMPARE(result["counts"].toObject()["unknown"].toInt(),1);
        QVERIFY(Call(service,"close",{{"confirmed",true}}));QVERIFY(!error.isEmpty());
    }
    void recoveryAfterUnknownDoesNotReplaySideEffects(){
        QTemporaryDir root;
        {PayslipAccountService service(client.data(),origin,root.path());QVERIFY(Call(service,"status"));const auto draft=Draft("unknown-read");QVERIFY(Call(service,"submit",draft));QVERIFY(!error.isEmpty());QVERIFY(result["queryRequired"].toBool());QVERIFY(!service.Busy());}
        const auto before=Events();
        {PayslipAccountService restored(client.data(),origin,root.path());QVERIFY(Call(restored,"recover"));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(result["counts"].toObject()["queued"].toInt(),2);QVERIFY(!result["originalDraftLoaded"].toBool());}
        QCOMPARE(Events()["commits"].toInt(),before["commits"].toInt());QCOMPARE(Events()["starts"].toInt(),before["starts"].toInt());QCOMPARE(Events()["uploads"].toInt(),before["uploads"].toInt());
    }
    void bindOriginalDraftAfterRestartOnlyQueriesBeforeExplicitRetry(){
        QTemporaryDir root;QJsonObject draft,original;
        {PayslipAccountService first(client.data(),origin,root.path());QVERIFY(Call(first,"status"));draft=Draft("failure");
            auto messages=draft["messages"].toArray();auto item=messages[0].toObject();item["subject"]=QStringLiteral("重启绑定独立匿名用例");messages[0]=item;draft["messages"]=messages;
            QVERIFY(Call(first,"submit",draft));QVERIFY2(error.isEmpty(),qPrintable(error));original=result;QCOMPARE(result["counts"].toObject()["failed"].toInt(),1);}
        const auto before=Events();PayslipAccountService restored(client.data(),origin,root.path());
        QVERIFY(Call(restored,"recover"));QVERIFY2(error.isEmpty(),qPrintable(error));QVERIFY(!result["originalDraftLoaded"].toBool());
        QVERIFY(Call(restored,"retry",{{"confirmed",true},{"expectedRevision",result["revision"]},{"sourceRows",QJsonArray{2}}}));QVERIFY(!error.isEmpty());
        QVERIFY(Call(restored,"bind-draft",draft));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(result["id"],original["id"]);QCOMPARE(result["key"],original["key"]);QVERIFY(result["originalDraftLoaded"].toBool());QCOMPARE(result["counts"].toObject()["unknown"].toInt(),1);
        for(const auto& counter:QStringList{"starts","uploads","commits","retries","cancels","enqueued"})QCOMPARE(Events()[counter].toInt(),before[counter].toInt());
        const auto revision=result["revision"].toString();
        QVERIFY(Call(restored,"retry",{{"confirmed",false},{"expectedRevision",revision},{"sourceRows",QJsonArray{2}}}));QVERIFY(!error.isEmpty());
        QVERIFY(Call(restored,"retry",{{"confirmed",true},{"expectedRevision",revision},{"sourceRows",QJsonArray{3}}}));QVERIFY(!error.isEmpty());
        QVERIFY(Call(restored,"retry",{{"confirmed",true},{"expectedRevision",revision},{"sourceRows",QJsonArray{2}}}));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(Events()["retries"].toInt(),before["retries"].toInt()+1);QCOMPARE(result["counts"].toObject()["unknown"].toInt(),1);
    }
    void bindRejectsChangedContentAndActualAttachmentBytes(){
        QTemporaryDir root;QJsonObject draft,original;
        {PayslipAccountService first(client.data(),origin,root.path());QVERIFY(Call(first,"status"));draft=Draft("bind-content");QVERIFY(Call(first,"submit",draft));QVERIFY2(error.isEmpty(),qPrintable(error));original=result;}
        const auto before=Events();PayslipAccountService restored(client.data(),origin,root.path());
        for(const auto& field:QStringList{"displayName","senderRevision","sender","recipient","subject","body","filename","attachment","rehashed-attachment","sourceRow"}){
            auto changed=draft;
            if(field=="displayName")changed[field]="changed";
            else if(field=="senderRevision")changed[field]="8";
            else if(field=="sender")changed[field]="other@example.invalid";
            else {
                auto messages=changed["messages"].toArray();auto item=messages[0].toObject();
                if(field=="attachment"||field=="rehashed-attachment"){
                    const QByteArray bytes="different-binary-bytes";item["attachment"]=QString::fromLatin1(bytes.toBase64());
                    if(field=="rehashed-attachment")item["sha256"]=QString::fromLatin1(QCryptographicHash::hash(bytes,QCryptographicHash::Sha256).toHex());
                }else if(field=="sourceRow")item[field]=90;
                else item[field]=field=="recipient"?QString("changed@example.invalid"):field=="filename"?QString("changed.xlsx"):QString("changed-content");
                messages[0]=item;changed["messages"]=messages;
            }
            QVERIFY(Call(restored,"bind-draft",changed));QVERIFY2(!error.isEmpty(),qPrintable(field));QVERIFY(result["recoveryRequired"].toBool());
            QVERIFY(Call(restored,"query"));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(result["id"],original["id"]);QCOMPARE(result["key"],original["key"]);QVERIFY(!result["originalDraftLoaded"].toBool());
        }
        for(const auto& counter:QStringList{"starts","uploads","commits","retries","cancels","enqueued"})QCOMPARE(Events()[counter].toInt(),before[counter].toInt());
        QVERIFY(Call(restored,"bind-draft",draft));QVERIFY2(error.isEmpty(),qPrintable(error));QVERIFY(result["originalDraftLoaded"].toBool());
    }
    void bindUnfinishedUnknownOperationNeverResumesIt(){
        QTemporaryDir root;QJsonObject draft;
        {PayslipAccountService first(client.data(),origin,root.path());QVERIFY(Call(first,"status"));draft=Draft("unknown-read");
            // Distinct anonymous case from the earlier unknown-read test,
            // frozen before its first submit; never replace an unknown batch.
            auto messages=draft["messages"].toArray();auto item=messages[0].toObject();item["subject"]=QStringLiteral("原稿绑定独立匿名用例");messages[0]=item;draft["messages"]=messages;
            QVERIFY(Call(first,"submit",draft));QVERIFY(!error.isEmpty());QVERIFY(result["queryRequired"].toBool());}
        const auto before=Events();
        {PayslipAccountService restored(client.data(),origin,root.path());QVERIFY(Call(restored,"bind-draft",draft));QVERIFY2(error.isEmpty(),qPrintable(error));QVERIFY(result["originalDraftLoaded"].toBool());QCOMPARE(result["counts"].toObject()["queued"].toInt(),2);}
        for(const auto& counter:QStringList{"starts","uploads","commits","retries","cancels","enqueued"})QCOMPARE(Events()[counter].toInt(),before[counter].toInt());
    }
    void bindRequiresOriginalOwnerAndExistingRecord(){
        QTemporaryDir root;QJsonObject draft;
        {PayslipAccountService first(client.data(),origin,root.path());QVERIFY(Call(first,"status"));draft=Draft("bind-owner");QVERIFY(Call(first,"submit",draft));QVERIFY2(error.isEmpty(),qPrintable(error));}
        QTemporaryDir otherDirectory;WorkAuthorization auth;AccountClient other(origin,otherDirectory.path(),true,&auth);QVERIFY(other.Start());other.Login("13900000009","anonymous-test-password","bind-other-owner");QTRY_VERIFY_WITH_TIMEOUT(!other.Busy(),10000);QVERIFY(other.HasSession());
        const auto before=Events();PayslipAccountService isolated(&other,origin,root.path());QVERIFY(Call(isolated,"bind-draft",draft));QVERIFY(!error.isEmpty());QVERIFY(!isolated.Busy());
        for(const auto& counter:QStringList{"starts","uploads","commits","retries","cancels","enqueued"})QCOMPARE(Events()[counter].toInt(),before[counter].toInt());
    }
    void journalWithoutBatchIdRecoversByKeyWithoutSending(){
        QTemporaryDir root;QJsonObject draft;
        {PayslipAccountService service(client.data(),origin,root.path());QVERIFY(Call(service,"status"));draft=Draft("start-unknown-read");QVERIFY(Call(service,"submit",draft));QVERIFY(!error.isEmpty());QVERIFY(result["queryRequired"].toBool());}
        const auto before=Events();
        {PayslipAccountService restored(client.data(),origin,root.path());QVERIFY(Call(restored,"recover"));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(result["counts"].toObject()["awaitingUpload"].toInt(),2);QCOMPARE(result["items"].toArray().size(),0);QVERIFY(!result["id"].toString().isEmpty());}
        QCOMPARE(Events()["starts"].toInt(),before["starts"].toInt());QCOMPARE(Events()["uploads"].toInt(),before["uploads"].toInt());QCOMPARE(Events()["commits"].toInt(),before["commits"].toInt());
    }
    void journalContainsNoWageAndCorruptionFailsClosed(){
        QTemporaryDir root;
        {PayslipAccountService service(client.data(),origin,root.path());QVERIFY(Call(service,"status"));const auto draft=Draft("journal");QVERIFY(Call(service,"submit",draft));QVERIFY2(error.isEmpty(),qPrintable(error));}
        QDirIterator files(root.path(),{"session.dpapi"},QDir::Files,QDirIterator::Subdirectories);QVERIFY(files.hasNext());const auto path=files.next();QFile file(path);QVERIFY(file.open(QIODevice::ReadOnly));QVERIFY(!file.readAll().contains("SYNTHETIC_WAGE_MARKER_ONLY"));file.close();
        QJsonObject protectedRecord;QVERIFY(AccountStore(QFileInfo(path).absolutePath()).Read(&protectedRecord));QVERIFY(!protectedRecord.contains("messages"));QVERIFY(!protectedRecord.contains("displayName"));protectedRecord["expiresAt"]=QDateTime::currentDateTimeUtc().addSecs(-1).toString(Qt::ISODate);QVERIFY(AccountStore(QFileInfo(path).absolutePath()).Write(protectedRecord));
        {PayslipAccountService expired(client.data(),origin,root.path());QVERIFY(Call(expired,"recover"));QVERIFY(!error.isEmpty());QVERIFY(!expired.Busy());}
        QVERIFY(file.open(QIODevice::WriteOnly|QIODevice::Truncate));file.write("corrupt anonymous fixture");file.close();
        PayslipAccountService corrupt(client.data(),origin,root.path());QVERIFY(Call(corrupt,"recover"));QVERIFY(!error.isEmpty());QVERIFY(!corrupt.Busy());
    }
    void otherOwnerCannotRecoverAndUnconfiguredCannotSend(){
        QTemporaryDir root;QJsonObject first;
        {PayslipAccountService service(client.data(),origin,root.path());QVERIFY(Call(service,"status"));const auto draft=Draft("owner-isolation");QVERIFY(Call(service,"submit",draft));QVERIFY2(error.isEmpty(),qPrintable(error));first=result;}
        QTemporaryDir otherDirectory;WorkAuthorization otherAuthorization;AccountClient other(origin,otherDirectory.path(),true,&otherAuthorization);QVERIFY(other.Start());other.Login("13900000009","anonymous-test-password","other-owner");QTRY_VERIFY_WITH_TIMEOUT(!other.Busy(),10000);QVERIFY(other.HasSession());
        PayslipAccountService isolated(&other,origin,root.path());QVERIFY(Call(isolated,"recover",{{"id",first["id"]}}));QVERIFY(!error.isEmpty());
        QVERIFY(Call(isolated,"status"));QVERIFY(error.isEmpty());QVERIFY(!result["available"].toBool());QVERIFY(!result["canSend"].toBool());const auto draft=Draft("unconfigured");const auto before=Events();
        QVERIFY(Call(isolated,"submit",draft));QVERIFY(!error.isEmpty());QCOMPARE(Events()["starts"].toInt(),before["starts"].toInt());
        PayslipWireRequest query;query.kind=PayslipWireRequest::Query;query.batchId=first["id"].toString();auto* wire=other.PayrollRequest(query,this);QVERIFY(wire);wire->Start();QTRY_VERIFY_WITH_TIMEOUT(wire->IsFinished(),10000);QCOMPARE(wire->Reply().status,404);delete wire;
    }
    void accountDestructionDuringLongBackoffCompletesCallback(){
        QTemporaryDir directory,root;WorkAuthorization auth;auto* account=new AccountClient(origin,directory.path(),true,&auth);QVERIFY(account->Start());account->Login("13900000000","anonymous-test-password","backoff-lifetime-test");QTRY_VERIFY_WITH_TIMEOUT(!account->Busy(),10000);QVERIFY(account->HasSession());
        PayslipAccountService service(account,origin,root.path());QVERIFY(Call(service,"status"));const auto draft=Draft("long-backoff");const int before=Events()["longBackoffStarted"].toInt();bool done=false;QString problem;
        service.Request("submit",draft,[&](const QJsonObject&,const QString& error){done=true;problem=error;});QTRY_VERIFY_WITH_TIMEOUT(Events()["longBackoffStarted"].toInt()>before,10000);
        QTRY_VERIFY_WITH_TIMEOUT(service.findChildren<PayslipMailTransport*>().isEmpty(),3000);QVERIFY(service.Busy());QVERIFY(!done);
        QElapsedTimer elapsed;elapsed.start();delete account;QTRY_VERIFY_WITH_TIMEOUT(done,1000);QVERIFY(elapsed.elapsed()<1000);QVERIFY(!problem.isEmpty());QVERIFY(!service.Busy());
        const int starts=Events()["starts"].toInt();QTest::qWait(150);QCOMPARE(Events()["starts"].toInt(),starts);
    }
    void accountDestructionWithActiveControllerIsSafe(){
        QTemporaryDir directory,root;WorkAuthorization auth;auto* account=new AccountClient(origin,directory.path(),true,&auth);QVERIFY(account->Start());account->Login("13900000000","anonymous-test-password","inflight-lifetime-test");QTRY_VERIFY_WITH_TIMEOUT(!account->Busy(),10000);QVERIFY(account->HasSession());
        PayslipAccountService service(account,origin,root.path());QVERIFY(Call(service,"status"));const auto draft=Draft("hold-start");const int before=Events()["heldServiceStart"].toInt();bool done=false;QString problem;
        service.Request("submit",draft,[&](const QJsonObject&,const QString& error){done=true;problem=error;});QTRY_VERIFY_WITH_TIMEOUT(Events()["heldServiceStart"].toInt()>before,10000);QVERIFY(!service.findChildren<PayslipMailTransport*>().isEmpty());QVERIFY(service.Busy());QVERIFY(!done);
        QElapsedTimer elapsed;elapsed.start();delete account;QVERIFY(elapsed.elapsed()<250);QTRY_VERIFY_WITH_TIMEOUT(done,1000);QVERIFY(!problem.isEmpty());QVERIFY(!service.Busy());QTRY_COMPARE_WITH_TIMEOUT(PayslipMailTransport::LiveStates(),0,3000);
    }
    void uploadTeardownInBothOwnershipOrdersReleasesAllStates(){
        for(bool accountFirst:{true,false}){
            QTemporaryDir directory,root;WorkAuthorization auth;QScopedPointer<AccountClient> account(new AccountClient(origin,directory.path(),true,&auth));QVERIFY(account->Start());account->Login("13900000000","anonymous-test-password","upload-teardown-test");QTRY_VERIFY_WITH_TIMEOUT(!account->Busy(),10000);QVERIFY(account->HasSession());
            QScopedPointer<PayslipAccountService> service(new PayslipAccountService(account.data(),origin,root.path()));QVERIFY(Call(*service,"status"));const auto draft=Draft(accountFirst?"hold-upload-account":"hold-upload-service");const int before=Events()["heldServiceUpload"].toInt();int callbacks=0;QString problem;
            service->Request("submit",draft,[&](const QJsonObject&,const QString& error){++callbacks;problem=error;});QTRY_VERIFY_WITH_TIMEOUT(Events()["heldServiceUpload"].toInt()>before,10000);QVERIFY(!service->findChildren<PayslipMailTransport*>().isEmpty());QVERIFY(PayslipMailTransport::AttachmentBytesInFlight()>=attachment.size());
            QElapsedTimer elapsed;elapsed.start();
            if(accountFirst){account.reset();QTRY_COMPARE_WITH_TIMEOUT(callbacks,1,1000);QVERIFY(!problem.isEmpty());QVERIFY(!service->Busy());service.reset();}
            else {service.reset();account.reset();}
            QVERIFY(elapsed.elapsed()<250);QTRY_COMPARE_WITH_TIMEOUT(PayslipMailTransport::LiveStates(),0,3000);QCOMPARE(PayslipMailTransport::AttachmentBytesInFlight(),qint64(0));
            QTest::qWait(150);QCOMPARE(callbacks,accountFirst?1:0);
        }
    }
    void logoutCompletesPendingCallbackAndStopsBackoff(){
        QTemporaryDir root;PayslipAccountService service(client.data(),origin,root.path());QVERIFY(Call(service,"status"));auto draft=Draft("always-unknown");auto messages=draft["messages"].toArray();auto item=messages[0].toObject();item["body"]="SYNTHETIC_SESSION_CHANGE";messages[0]=item;draft["messages"]=messages;
        const int commits=Events()["commits"].toInt();bool finished=false;QString problem;
        service.Request("submit",draft,[&](const QJsonObject&,const QString& error){finished=true;problem=error;});
        QTRY_VERIFY_WITH_TIMEOUT(Events()["commits"].toInt()>commits,10000);client->Logout();QTRY_VERIFY_WITH_TIMEOUT(finished,3000);QVERIFY(!problem.isEmpty());QVERIFY(!service.Busy());
        const int after=Events()["commits"].toInt();QTest::qWait(1500);QCOMPARE(Events()["commits"].toInt(),after);QTRY_VERIFY_WITH_TIMEOUT(!client->Busy(),10000);
    }
    void httpSubmitForProcessRestart(){
        const auto root=QString::fromLocal8Bit(qgetenv("PAYSLIP_HTTP_JOURNAL_DIRECTORY"));const auto receipt=QString::fromLocal8Bit(qgetenv("PAYSLIP_HTTP_BATCH_RECEIPT"));const auto name=QString::fromLocal8Bit(qgetenv("PAYSLIP_HTTP_RUN_NAME"));QVERIFY(!root.isEmpty()&&!receipt.isEmpty()&&!name.isEmpty());
        PayslipAccountService service(client.data(),origin,root);QVERIFY(Call(service,"status"));QVERIFY2(error.isEmpty(),qPrintable(error));QVERIFY(result["available"].toBool());const auto draft=Draft(name);
        QVERIFY(Call(service,"submit",draft));QVERIFY2(error.isEmpty(),qPrintable(error));const auto id=result["id"].toString();QCOMPARE(result["counts"].toObject()["queued"].toInt(),2);
        QVERIFY(Call(service,"submit",draft));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(result["id"].toString(),id);QCOMPARE(result["counts"].toObject()["queued"].toInt(),2);
        QSaveFile file(receipt);QVERIFY(file.open(QIODevice::WriteOnly));file.write(QJsonDocument(QJsonObject{{"batchId",id},{"state",result["state"]},{"counts",result["counts"]},{"phaseOnePid",QString::number(QCoreApplication::applicationPid())}}).toJson());QVERIFY(file.commit());
    }
    void httpRecoverAfterProcessRestart(){
        const auto root=QString::fromLocal8Bit(qgetenv("PAYSLIP_HTTP_JOURNAL_DIRECTORY"));const auto receipt=QString::fromLocal8Bit(qgetenv("PAYSLIP_HTTP_BATCH_RECEIPT"));QVERIFY(!root.isEmpty()&&!receipt.isEmpty());QFile prior(receipt);QVERIFY(prior.open(QIODevice::ReadOnly));const auto before=QJsonDocument::fromJson(prior.readAll()).object();prior.close();QVERIFY(before["phaseOnePid"].toString()!=QString::number(QCoreApplication::applicationPid()));
        PayslipAccountService service(client.data(),origin,root);QVERIFY(Call(service,"recover"));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(result["id"].toString(),before["batchId"].toString());QCOMPARE(result["items"].toArray().size(),2);QVERIFY(!result["originalDraftLoaded"].toBool());
        const QString revision=result["revision"].toString();QVERIFY(Call(service,"cancel",{{"confirmed",true},{"expectedRevision",revision}}));QVERIFY2(error.isEmpty(),qPrintable(error));QVERIFY(result["complete"].toBool());QCOMPARE(result["counts"].toObject()["cancelled"].toInt(),2);
        QSaveFile file(receipt+".recovered.json");QVERIFY(file.open(QIODevice::WriteOnly));file.write(QJsonDocument(QJsonObject{{"batchId",result["id"]},{"counts",result["counts"]},{"phaseTwoPid",QString::number(QCoreApplication::applicationPid())}}).toJson());QVERIFY(file.commit());
    }
    void httpRetryAfterMockDispatch(){
        const auto root=QString::fromLocal8Bit(qgetenv("PAYSLIP_HTTP_JOURNAL_DIRECTORY"));const auto receipt=QString::fromLocal8Bit(qgetenv("PAYSLIP_HTTP_BATCH_RECEIPT"));const auto name=QString::fromLocal8Bit(qgetenv("PAYSLIP_HTTP_RUN_NAME"));QVERIFY(!root.isEmpty()&&!receipt.isEmpty()&&!name.isEmpty());
        PayslipAccountService service(client.data(),origin,root);QVERIFY(Call(service,"status"));QVERIFY2(error.isEmpty(),qPrintable(error));const auto draft=Draft(name);QVERIFY(Call(service,"submit",draft));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(result["counts"].toObject()["queued"].toInt(),2);
        const QString batchId=result["id"].toString();QSaveFile ready(receipt);QVERIFY(ready.open(QIODevice::WriteOnly));ready.write(QJsonDocument(QJsonObject{{"batchId",batchId},{"readyForMockDispatch",true}}).toJson());QVERIFY(ready.commit());
        QTRY_VERIFY_WITH_TIMEOUT(QFileInfo::exists(receipt+".dispatch-done"),90000);
        QVERIFY(Call(service,"query"));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(result["counts"].toObject()["failed"].toInt(),1);QCOMPARE(result["counts"].toObject()["unknown"].toInt(),1);const QString failedRevision=result["revision"].toString();
        QVERIFY(Call(service,"retry",{{"confirmed",true},{"expectedRevision",failedRevision},{"sourceRows",QJsonArray{2,3}}}));QVERIFY(!error.isEmpty());
        QVERIFY(Call(service,"retry",{{"confirmed",true},{"expectedRevision",failedRevision},{"sourceRows",QJsonArray{2}}}));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(result["counts"].toObject()["queued"].toInt(),1);QCOMPARE(result["counts"].toObject()["unknown"].toInt(),1);
        const QString retryRevision=result["revision"].toString();QVERIFY(Call(service,"retry",{{"confirmed",true},{"expectedRevision",retryRevision},{"sourceRows",QJsonArray{3}}}));QVERIFY(!error.isEmpty());
        QVERIFY(Call(service,"cancel",{{"confirmed",true},{"expectedRevision",retryRevision}}));QVERIFY2(error.isEmpty(),qPrintable(error));QCOMPARE(result["counts"].toObject()["cancelled"].toInt(),1);QCOMPARE(result["counts"].toObject()["unknown"].toInt(),1);QVERIFY(result["complete"].toBool());QVERIFY(result["recoveryRequired"].toBool());
        QSaveFile complete(receipt+".completed.json");QVERIFY(complete.open(QIODevice::WriteOnly));complete.write(QJsonDocument(QJsonObject{{"batchId",batchId},{"counts",result["counts"]},{"unknownRetryBlocked",true},{"failedRetryQueued",true}}).toJson());QVERIFY(complete.commit());
    }
    void cleanupTestCase(){client.reset();QTRY_COMPARE_WITH_TIMEOUT(PayslipMailTransport::LiveStates(),0,5000);}
};
QTEST_MAIN(PayslipServiceTest)
#include "payslip-service-test.moc"
