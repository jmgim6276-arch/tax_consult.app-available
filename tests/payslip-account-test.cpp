#include "accountclient.h"
#include "payslipmailtransport.h"
#include "payslipmailmanifest.h"
#include <QtTest>
#include <QCryptographicHash>
#include <QJsonDocument>

class PayslipAccountTest:public QObject {
    Q_OBJECT
    QUrl origin() const {return QUrl(QString::fromLocal8Bit(qgetenv("PAYSLIP_MOCK_ORIGIN")));}
    QJsonObject events()const {QFile f(QString::fromLocal8Bit(qgetenv("PAYSLIP_MOCK_EVENTS")));if(!f.open(QIODevice::ReadOnly))return {};return QJsonDocument::fromJson(f.readAll()).object();}
    void login(AccountClient& client,const QString& phone=QStringLiteral("13900000000")) {
        QVERIFY(client.Start());client.Login(phone,"anonymous-test-password","payroll-protocol-test");QTRY_VERIFY_WITH_TIMEOUT(!client.Busy(),10000);QVERIFY(client.HasSession());
    }
private slots:
    void optionalDisplayNamePreservesCanonicalEmptyValue() {
        QFile file(QFINDTESTDATA("fixtures/payroll-mail-manifest-v1.json"));QVERIFY(file.open(QIODevice::ReadOnly));const auto vector=QJsonDocument::fromJson(file.readAll()).object();
        PayslipMailLimits limits;QVERIFY(limits.Read(vector["limits"].toObject()));QString error;PayslipMailManifest manifest;auto draft=vector["draft"].toObject();draft["displayName"]="";
        QVERIFY2(manifest.Build(draft,limits,&error),qPrintable(error));QCOMPARE(manifest.StartControl()["displayName"].toString(),QString());
        const auto emptyHash=manifest.payloadSha256;draft["displayName"]="HR";QVERIFY(manifest.Build(draft,limits,&error));QVERIFY(manifest.payloadSha256!=emptyHash);
        for(const auto& value:QStringList{QString("\r\n"),QString(QChar(0x2028)),QString(41,'x')}){draft["displayName"]=value;QVERIFY(!manifest.Build(draft,limits,&error));}
    }
    void initTestCase(){QVERIFY(origin().isValid());}
    void canonicalManifestVectorAndLimits() {
        QFile file(QFINDTESTDATA("fixtures/payroll-mail-manifest-v1.json"));QVERIFY(file.open(QIODevice::ReadOnly));const auto vector=QJsonDocument::fromJson(file.readAll()).object();
        PayslipMailLimits limits;QVERIFY(limits.Read(vector["limits"].toObject()));QString error;PayslipMailManifest manifest;const auto draft=vector["draft"].toObject();
        QVERIFY2(manifest.Build(draft,limits,&error),qPrintable(error));QCOMPARE(manifest.payloadSha256,vector["expectedPayloadSha256"].toString());QCOMPARE(manifest.batchKey,vector["expectedBatchKey"].toString());QCOMPARE(manifest.items.first().metadata["sourceRow"].toInt(),2);
        QCOMPARE(manifest.items.last().metadata["recipient"].toString(),QString("Alice@example.invalid"));QCOMPARE(manifest.items.first().Decode(&error),QByteArray("xyz"));
        const auto original=manifest.payloadSha256;auto changed=draft;changed["displayName"]=QStringLiteral("其他人事");QVERIFY(manifest.Build(changed,limits,&error));QVERIFY(manifest.payloadSha256!=original);
        changed=draft;changed["senderRevision"]="8";QVERIFY(manifest.Build(changed,limits,&error));QVERIFY(manifest.payloadSha256!=original);
        changed=draft;changed["displayName"]=QStringLiteral("\n合成人事");QVERIFY(!manifest.Build(changed,limits,&error));QVERIFY(manifest.payloadSha256.isEmpty());
        auto messages=draft["messages"].toArray();auto item=messages[0].toObject();item["filename"]=QString(80,QChar(0x5408))+".xlsx";messages[0]=item;changed=draft;changed["messages"]=messages;QVERIFY(!manifest.Build(changed,limits,&error));
        limits.maxItems=1;QVERIFY(!manifest.Build(draft,limits,&error));
    }
    void serverLimitsClampAndInvalidAddressesAndControlNamesAreRejected() {
        QFile file(QFINDTESTDATA("fixtures/payroll-mail-manifest-v1.json"));QVERIFY(file.open(QIODevice::ReadOnly));const auto vector=QJsonDocument::fromJson(file.readAll()).object();
        auto server=vector["limits"].toObject();server["maxItems"]=2000000;server["maxAttachmentBytes"]=double(2LL*1024*1024*1024);server["maxBatchBytes"]=double(4LL*1024*1024*1024);
        PayslipMailLimits limits;QVERIFY(limits.Read(server));QCOMPARE(limits.maxItems,1000);QCOMPARE(limits.maxAttachmentBytes,100LL*1024*1024);QCOMPARE(limits.maxBatchBytes,100LL*1024*1024);
        for(const QString address:QStringList{".alice@example.invalid","alice.@example.invalid","alice@example-.invalid","alice@-example.invalid","a..b@example.invalid"})QVERIFY(!PayslipMailManifest::Email(address));
        QVERIFY(PayslipMailManifest::Email("a.b+payroll@sub-domain.example.invalid"));
        QString error;PayslipMailManifest manifest;auto draft=vector["draft"].toObject();auto messages=draft["messages"].toArray();auto item=messages[0].toObject();
        for(int control=0x80;control<=0x9f;++control){item["filename"]=QString("payslip")+QChar(control)+".xlsx";messages[0]=item;draft["messages"]=messages;QVERIFY(!manifest.Build(draft,limits,&error));QCOMPARE(error,QString("invalid_attachment_filename"));}
        server["maxItems"]=1.5;QVERIFY(!limits.Read(server));
    }
    void ordinarySessionStatusAndMultipart() {
        QTemporaryDir dir;WorkAuthorization auth;AccountClient client(origin(),dir.path(),true,&auth);login(client);
        const auto generation=client.PayrollGeneration();QVERIFY(client.PayrollContextCurrent(generation));
        PayslipWireRequest request;auto* status=client.PayrollRequest(request,this);QVERIFY(status);status->Start();QTRY_VERIFY_WITH_TIMEOUT(status->IsFinished(),10000);QCOMPARE(status->Reply().status,200);QVERIFY(status->Reply().error.isEmpty());delete status;
        const QByteArray attachment=QByteArray(140000,'x')+QByteArray("binary\0snapshot",15);request.kind=PayslipWireRequest::Upload;request.batchId="11111111-1111-4111-8111-111111111111";request.sourceRow=2;request.maxAttachmentBytes=200000;
        request.metadata={{"sourceRow",2},{"recipient","employee@example.invalid"},{"subject",QStringLiteral("合成工资条")},{"body",QStringLiteral("您好\n附件为工资条")},{"filename",QStringLiteral("合成工资条.xlsx")},{"bytes",attachment.size()},{"sha256",QString::fromLatin1(QCryptographicHash::hash(attachment,QCryptographicHash::Sha256).toHex())}};
        QByteArray borrowed=attachment;request.attachment=QByteArray::fromRawData(borrowed.data(),borrowed.size());auto* upload=client.PayrollRequest(std::move(request),this);QVERIFY(upload);borrowed.fill('z');upload->Start();QTRY_VERIFY_WITH_TIMEOUT(upload->IsFinished(),10000);QCOMPARE(upload->Reply().status,201);QVERIFY(upload->Reply().error.isEmpty());delete upload;
        QTRY_COMPARE_WITH_TIMEOUT(events()["uploadBytes"].toInt(),attachment.size(),3000);QCOMPARE(events()["uploadSha256"].toString(),QString::fromLatin1(QCryptographicHash::hash(attachment,QCryptographicHash::Sha256).toHex()));
        QTRY_COMPARE_WITH_TIMEOUT(PayslipMailTransport::LiveStates(),0,3000);
    }
    void invalidUploadAndControlBudgetAreRejected() {
        QTemporaryDir dir;WorkAuthorization auth;AccountClient client(origin(),dir.path(),true,&auth);login(client);
        PayslipWireRequest request;request.kind=PayslipWireRequest::StartBatch;request.control={{"content",QString(17000,QChar('x'))}};QVERIFY(!client.PayrollRequest(request,this));
        request.control={{"content",QString(16000,QChar('x'))}};auto* bounded=client.PayrollRequest(request,this);QVERIFY(bounded);delete bounded;
        request.kind=PayslipWireRequest::Upload;request.batchId="11111111-1111-4111-8111-111111111111";request.sourceRow=2;request.maxAttachmentBytes=3;request.attachment="test";QVERIFY(!client.PayrollRequest(request,this));
        request.kind=PayslipWireRequest::Query;request.batchId="../../outside";request.attachment.clear();QVERIFY(!client.PayrollRequest(request,this));
        QList<PayslipMailTransport*> held;for(int i=0;i<4;++i){auto* transport=client.PayrollRequest(PayslipWireRequest(),this);QVERIFY(transport);held<<transport;}QVERIFY(!client.PayrollRequest(PayslipWireRequest(),this));qDeleteAll(held);QCOMPARE(PayslipMailTransport::LiveStates(),0);
    }
    void redirectAndOversizedResponseStayBounded() {
        QTemporaryDir dir;WorkAuthorization auth;AccountClient client(origin(),dir.path(),true,&auth);login(client);
        for(const QString cursor:QStringList{"redirect","oversize"}){
            PayslipWireRequest request;request.kind=PayslipWireRequest::Query;request.batchId="11111111-1111-4111-8111-111111111111";request.cursor=cursor;
            auto* transport=client.PayrollRequest(request,this);QVERIFY(transport);transport->Start();QTRY_VERIFY_WITH_TIMEOUT(transport->IsFinished(),10000);
            QCOMPARE(transport->Reply().error,cursor=="redirect"?QString("redirect_rejected"):QString("response_too_large"));if(cursor=="oversize")QVERIFY(transport->Reply().body.isEmpty());delete transport;
        }
        QCOMPARE(events()["redirectTargetCalls"].toInt(),0);QTRY_COMPARE_WITH_TIMEOUT(PayslipMailTransport::LiveStates(),0,3000);
    }
    void cancellingBlockedRequestDestroysWithoutUiHang() {
        QTemporaryDir dir;WorkAuthorization auth;AccountClient client(origin(),dir.path(),true,&auth);login(client);
        const int initial=events()["holdStarted"].toInt();PayslipWireRequest request;request.kind=PayslipWireRequest::Query;request.batchId="11111111-1111-4111-8111-111111111111";request.cursor="hold";
        auto* transport=client.PayrollRequest(request,this);QVERIFY(transport);transport->Start();QTRY_VERIFY_WITH_TIMEOUT(events()["holdStarted"].toInt()>initial,5000);
        QElapsedTimer elapsed;elapsed.start();delete transport;QVERIFY(elapsed.elapsed()<250);QTRY_COMPARE_WITH_TIMEOUT(PayslipMailTransport::LiveStates(),0,3000);QCOMPARE(PayslipMailTransport::AttachmentBytesInFlight(),qint64(0));
    }
    void logoutInvalidatesPendingContext() {
        QTemporaryDir dir;WorkAuthorization auth;AccountClient client(origin(),dir.path(),true,&auth);login(client);const auto frozen=client.PayrollGeneration();
        const int initial=events()["holdStarted"].toInt();PayslipWireRequest request;request.kind=PayslipWireRequest::Query;request.batchId="11111111-1111-4111-8111-111111111111";request.cursor="hold";
        auto* transport=client.PayrollRequest(request,this);QVERIFY(transport);transport->Start();QTRY_VERIFY_WITH_TIMEOUT(events()["holdStarted"].toInt()>initial,5000);
        client.Logout();QVERIFY(!client.PayrollContextCurrent(frozen));QTRY_VERIFY_WITH_TIMEOUT(transport->IsFinished(),3000);delete transport;QTRY_VERIFY_WITH_TIMEOUT(!client.Busy(),10000);QVERIFY(!client.HasSession());QTRY_COMPARE_WITH_TIMEOUT(PayslipMailTransport::LiveStates(),0,3000);
    }
    void refreshAndClientDestructionHideOldReplies() {
        {QTemporaryDir dir;WorkAuthorization auth;AccountClient client(origin(),dir.path(),true,&auth);login(client,"13900000001");const auto generation=client.PayrollGeneration();
            const int initial=events()["holdStarted"].toInt();PayslipWireRequest request;request.kind=PayslipWireRequest::Query;request.batchId="11111111-1111-4111-8111-111111111111";request.cursor="hold";
            auto* transport=client.PayrollRequest(request,this);QVERIFY(transport);transport->Start();QTRY_VERIFY_WITH_TIMEOUT(events()["holdStarted"].toInt()>initial,5000);client.Check();QVERIFY(!client.PayrollContextCurrent(generation));
            QTRY_VERIFY_WITH_TIMEOUT(!client.Busy(),10000);QVERIFY(client.PayrollContextCurrent(client.PayrollGeneration()));QTRY_VERIFY_WITH_TIMEOUT(transport->IsFinished(),3000);QCOMPARE(transport->Reply().error,QString("session_context_changed"));QVERIFY(transport->Reply().body.isEmpty());delete transport;}
        {QTemporaryDir dir;WorkAuthorization auth;auto* client=new AccountClient(origin(),dir.path(),true,&auth);login(*client);
            const int initial=events()["holdStarted"].toInt();PayslipWireRequest request;request.kind=PayslipWireRequest::Query;request.batchId="11111111-1111-4111-8111-111111111111";request.cursor="hold";
            auto* transport=client->PayrollRequest(request,this);QVERIFY(transport);transport->Start();QTRY_VERIFY_WITH_TIMEOUT(events()["holdStarted"].toInt()>initial,5000);QElapsedTimer elapsed;elapsed.start();delete client;QVERIFY(elapsed.elapsed()<250);
            QTRY_VERIFY_WITH_TIMEOUT(transport->IsFinished(),3000);QCOMPARE(transport->Reply().error,QString("session_context_changed"));QVERIFY(transport->Reply().body.isEmpty());delete transport;}
        QTRY_COMPARE_WITH_TIMEOUT(PayslipMailTransport::LiveStates(),0,3000);
    }
    void supportAndExpiredAccessCannotCreatePayrollRequest() {
        {QTemporaryDir dir;WorkAuthorization auth;AccountClient client(origin(),dir.path(),true,&auth);QVERIFY(client.Start());client.Login("13900000002","anonymous-test-password","test");QTRY_VERIFY_WITH_TIMEOUT(!client.Busy(),10000);QVERIFY(client.HasSupport());QVERIFY(!client.PayrollRequest(PayslipWireRequest(),this));}
        {QTemporaryDir dir;WorkAuthorization auth;AccountClient client(origin(),dir.path(),true,&auth);login(client,"13900000001");QTest::qWait(1100);QVERIFY(!client.PayrollRequest(PayslipWireRequest(),this));}
    }
};
QTEST_MAIN(PayslipAccountTest)
#include "payslip-account-test.moc"
