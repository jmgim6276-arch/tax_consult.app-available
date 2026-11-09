#include "accountclient.h"
#include "payslipauthorizationcontext.h"
#include <QtTest>

class PayslipAuthorizationTest:public QObject {
    Q_OBJECT
    QUrl Origin()const{return QUrl(QString::fromLocal8Bit(qgetenv("PAYSLIP_AUTH_ORIGIN")));}
    void Control(const QJsonObject& value=QJsonObject()){
        QSaveFile file(QString::fromLocal8Bit(qgetenv("PAYSLIP_AUTH_CONTROL")));QVERIFY(file.open(QIODevice::WriteOnly));file.write(QJsonDocument(value).toJson());QVERIFY(file.commit());
    }
    int Received()const{QFile file(QString::fromLocal8Bit(qgetenv("PAYSLIP_MOCK_EVENTS")));if(!file.open(QIODevice::ReadOnly))return -1;return QJsonDocument::fromJson(file.readAll()).object()["meReceived"].toInt();}
    bool Login(AccountClient& client,const QString& phone="13900000000"){
        if(!client.Start())return false;client.Login(phone,"anonymous-test-password","authorization-observation-test");QElapsedTimer clock;clock.start();while(client.Busy()&&clock.elapsed()<10000)QTest::qWait(10);return client.HasSession()&&!client.Busy();
    }
    void Bind(AccountClient& client,WorkAuthorization& auth,PayslipAuthorizationContext& context,QVector<QJsonObject>& events){
        connect(&client,&AccountClient::PayrollAuthorizationObserved,this,[&auth,&context,&events](const QJsonObject& observation){events.append(observation);context.Observe(observation,&auth);});
        connect(&client,&AccountClient::Changed,this,[&client,&auth,&context]{context.Observe(client.PayrollAuthorizationContext(),&auth);});
    }
private slots:
    void initTestCase(){QCoreApplication::setApplicationVersion("0.4.3.1107");QVERIFY(Origin().host()=="127.0.0.1");}
    void init(){Control();}
    void normalRenewalKeepsInputEpochButInvalidatesConfirmation(){
        QTemporaryDir directory;WorkAuthorization auth;AccountClient client(Origin(),directory.path(),true,&auth);PayslipAuthorizationContext context;QVector<QJsonObject> events;Bind(client,auth,context,events);QVERIFY(Login(client));QVERIFY(context.Active(&auth));
        const auto epoch=context.PrincipalEpoch(),confirmation=context.ConfirmationEpoch(),revision=auth.Revision();events.clear();client.Check();QTRY_VERIFY_WITH_TIMEOUT(!client.Busy(),10000);
        QVERIFY(context.Active(&auth));QCOMPARE(context.PrincipalEpoch(),epoch);QVERIFY(context.ConfirmationEpoch()>confirmation);QCOMPARE(auth.Revision(),revision+1);QCOMPARE(events.size(),1);QCOMPARE(events.last()["kind"].toString(),QString("verified_renewal"));
    }
    void refreshRotatesNetworkWithoutReusingConfirmation(){
        QTemporaryDir directory;WorkAuthorization auth;AccountClient client(Origin(),directory.path(),true,&auth);PayslipAuthorizationContext context;QVector<QJsonObject> events;Bind(client,auth,context,events);QVERIFY(Login(client,"13900000001"));const auto epoch=context.PrincipalEpoch(),confirmation=context.ConfirmationEpoch(),network=context.NetworkGeneration();
        client.Check();QTRY_VERIFY_WITH_TIMEOUT(!client.Busy(),10000);QVERIFY(context.Active(&auth));QCOMPARE(context.PrincipalEpoch(),epoch);QVERIFY(context.ConfirmationEpoch()>confirmation);QVERIFY(context.NetworkGeneration()>network);
    }
    void interveningDenyAndGrantCannotPreserveOldEpoch(){
        QTemporaryDir directory;WorkAuthorization auth;AccountClient client(Origin(),directory.path(),true,&auth);PayslipAuthorizationContext context;QVector<QJsonObject> events;Bind(client,auth,context,events);QVERIFY(Login(client));const auto epoch=context.PrincipalEpoch();Control({{"delayMs",400}});const int received=Received();events.clear();client.Check();QTRY_VERIFY_WITH_TIMEOUT(Received()>received,3000);
        auth.Deny();auth.Grant({"purchase-sales-invoices"},60000);QVERIFY(!context.Active(&auth));QTRY_VERIFY_WITH_TIMEOUT(!client.Busy(),10000);QVERIFY(context.Active(&auth));QVERIFY(context.PrincipalEpoch()!=epoch);
        for(const auto& value:events)QVERIFY(value["kind"].toString()!="verified_renewal");
    }
    void changedDeviceNeverRetainsOldInput(){
        QTemporaryDir directory;WorkAuthorization auth;AccountClient client(Origin(),directory.path(),true,&auth);PayslipAuthorizationContext context;QVector<QJsonObject> events;Bind(client,auth,context,events);QVERIFY(Login(client,"13900000001"));const auto epoch=context.PrincipalEpoch();events.clear();Control({{"deviceChanged",true}});client.Check();QTRY_VERIFY_WITH_TIMEOUT(!client.Busy(),10000);QVERIFY(context.Active(&auth));QVERIFY(context.PrincipalEpoch()!=epoch);for(const auto& value:events)QVERIFY(value["kind"].toString()!="verified_renewal");
    }
    void lostAndOutOfOrderEventsNeverPreserveOldInput(){
        QTemporaryDir directory;WorkAuthorization auth;AccountClient client(Origin(),directory.path(),true,&auth);QVERIFY(Login(client));PayslipAuthorizationContext context;const auto first=client.PayrollAuthorizationContext();context.Observe(first,&auth);const auto epoch=context.PrincipalEpoch();
        client.Check();QTRY_VERIFY_WITH_TIMEOUT(!client.Busy(),10000);auto next=client.PayrollAuthorizationContext();next["sequence"]=QString::number(next["sequence"].toString().toULongLong()+2);context.Observe(next,&auth);QVERIFY(context.PrincipalEpoch()!=epoch);const auto current=context.PrincipalEpoch();context.Observe(first,&auth);QCOMPARE(context.PrincipalEpoch(),current);
        auto bad=next;bad["sequence"]="+99";context.Observe(bad,&auth);QVERIFY(!context.Active(&auth));
    }
    void changedOrUntrustedIdentityNeverUsesRenewal_data(){
        QTest::addColumn<QString>("mode");QTest::addColumn<bool>("privateActive");
        QTest::newRow("owner")<<QString("owner_changed")<<true;QTest::newRow("permission-revision")<<QString("revision_changed")<<true;QTest::newRow("module-set")<<QString("modules_changed")<<true;
        QTest::newRow("missing-revision")<<QString("revision_missing")<<false;QTest::newRow("invalid-revision")<<QString("revision_invalid")<<false;QTest::newRow("invalid-modules")<<QString("modules_invalid")<<false;QTest::newRow("removed-module")<<QString("module_removed")<<false;
        QTest::newRow("empty-revision")<<QString("revision_empty")<<false;QTest::newRow("null-revision")<<QString("revision_null")<<false;QTest::newRow("fractional-revision")<<QString("revision_float")<<false;QTest::newRow("unsafe-number-revision")<<QString("revision_unsafe")<<false;
    }
    void changedOrUntrustedIdentityNeverUsesRenewal(){
        QFETCH(QString,mode);QFETCH(bool,privateActive);QTemporaryDir directory;WorkAuthorization auth;AccountClient client(Origin(),directory.path(),true,&auth);PayslipAuthorizationContext context;QVector<QJsonObject> events;Bind(client,auth,context,events);QVERIFY(Login(client));const auto epoch=context.PrincipalEpoch();events.clear();Control({{"mode",mode}});client.Check();QTRY_VERIFY_WITH_TIMEOUT(!client.Busy(),10000);QVERIFY(context.PrincipalEpoch()!=epoch);QCOMPARE(context.Active(&auth),privateActive);
        for(const auto& value:events)QVERIFY(value["kind"].toString()!="verified_renewal");
    }
    void invalidResponseAndExpiryRejectGrants_data(){QTest::addColumn<QString>("mode");QTest::newRow("bad-response")<<QString("invalid_response");QTest::newRow("server-expiry")<<QString("expired");}
    void invalidResponseAndExpiryRejectGrants(){
        QFETCH(QString,mode);QTemporaryDir directory;WorkAuthorization auth;AccountClient client(Origin(),directory.path(),true,&auth);PayslipAuthorizationContext context;QVector<QJsonObject> events;Bind(client,auth,context,events);QVERIFY(Login(client));Control({{"mode",mode}});events.clear();client.Check();QTRY_VERIFY_WITH_TIMEOUT(!client.Busy(),10000);QVERIFY(!context.Active(&auth));QVERIFY(!auth.Allows("purchase-sales-invoices"));for(const auto& value:events)QCOMPARE(value["kind"].toString(),QString("invalidated"));
    }
    void replyWindowConsumedDuringNetworkIsNotActiveRenewal(){
        QTemporaryDir directory;WorkAuthorization auth;AccountClient client(Origin(),directory.path(),true,&auth);PayslipAuthorizationContext context;QVector<QJsonObject> events;Bind(client,auth,context,events);QVERIFY(Login(client));Control({{"mode","short_window"},{"delayMs",1300}});events.clear();client.Check();QTRY_VERIFY_WITH_TIMEOUT(!client.Busy(),10000);QVERIFY(!context.Active(&auth));QVERIFY(!auth.Allows("purchase-sales-invoices"));for(const auto& value:events)QVERIFY(value["kind"].toString()!="verified_renewal");
    }
    void aGrantAfterMonotonicExpiryCannotRetainOldInput(){
        Control({{"mode","initial_short_window"}});QTemporaryDir directory;WorkAuthorization auth;AccountClient client(Origin(),directory.path(),true,&auth);PayslipAuthorizationContext context;QVector<QJsonObject> events;Bind(client,auth,context,events);QVERIFY(Login(client));QVERIFY(context.Active(&auth));const auto epoch=context.PrincipalEpoch();QTest::qWait(2300);QVERIFY(!context.Active(&auth));Control();events.clear();client.Check();QTRY_VERIFY_WITH_TIMEOUT(!client.Busy(),10000);QVERIFY(context.Active(&auth));QVERIFY(context.PrincipalEpoch()!=epoch);for(const auto& value:events)QVERIFY(value["kind"].toString()!="verified_renewal");
    }
    void refreshFailureAndExpiredAccessClearContext(){
        QTemporaryDir directory;WorkAuthorization auth;AccountClient client(Origin(),directory.path(),true,&auth);PayslipAuthorizationContext context;QVector<QJsonObject> events;Bind(client,auth,context,events);QVERIFY(Login(client,"13900000001"));QTest::qWait(1100);context.Observe(client.PayrollAuthorizationContext(),&auth);QVERIFY(!context.Active(&auth));Control({{"refreshError",true}});client.Check();QTRY_VERIFY_WITH_TIMEOUT(!client.Busy(),10000);QVERIFY(!client.HasSession());QVERIFY(!context.Active(&auth));QVERIFY(!auth.Allows("purchase-sales-invoices"));
    }
    void staleReplyCannotRestoreAfterProtectedSaveFailure(){
        QTemporaryDir directory;WorkAuthorization auth;AccountClient client(Origin(),directory.path(),true,&auth);PayslipAuthorizationContext context;QVector<QJsonObject> events;Bind(client,auth,context,events);QVERIFY(Login(client));Control({{"delayMs",400}});const int received=Received();client.Check();QTRY_VERIFY_WITH_TIMEOUT(Received()>received,3000);
        const auto state=directory.filePath("session.dpapi");QVERIFY(QFile::rename(state,directory.filePath("session.synthetic-backup")));QVERIFY(QDir().mkdir(state));client.SetRememberPassword(false);events.clear();QTRY_VERIFY_WITH_TIMEOUT(!client.Busy(),10000);QVERIFY(!context.Active(&auth));QVERIFY(!auth.Allows("purchase-sales-invoices"));QVERIFY(!client.HasSession());for(const auto& value:events)QCOMPARE(value["kind"].toString(),QString("invalidated"));
    }
    void observerReentryCannotPublishAnOldSnapshot(){
        QTemporaryDir directory;WorkAuthorization auth;AccountClient client(Origin(),directory.path(),true,&auth);PayslipAuthorizationContext context;QVector<QJsonObject> events;Bind(client,auth,context,events);QVERIFY(Login(client));const auto epoch=context.PrincipalEpoch();
        connect(&client,&AccountClient::PayrollAuthorizationObserved,this,[&](const QJsonObject& value){if(value["kind"].toString()=="verified_renewal"){auth.Deny();auth.Grant({"purchase-sales-invoices"},60000);}});
        client.Check();QTRY_VERIFY_WITH_TIMEOUT(!client.Busy(),10000);QVERIFY(!context.Active(&auth));context.Observe(client.PayrollAuthorizationContext(),&auth);QVERIFY(!context.Active(&auth));QVERIFY(context.PrincipalEpoch()!=epoch);
    }
    void logoutFromInvalidationObserverCannotBeUndoneByOldReply(){
        QTemporaryDir directory;WorkAuthorization auth;AccountClient client(Origin(),directory.path(),true,&auth);PayslipAuthorizationContext context;QVector<QJsonObject> events;Bind(client,auth,context,events);QVERIFY(Login(client));bool requested=false;events.clear();
        connect(&client,&AccountClient::PayrollAuthorizationObserved,this,[&](const QJsonObject& value){if(!requested&&value["kind"].toString()=="invalidated"){requested=true;client.Logout();}});
        Control({{"mode","revision_changed"}});client.Check();QTRY_VERIFY_WITH_TIMEOUT(requested,10000);QTRY_VERIFY_WITH_TIMEOUT(!client.Busy(),10000);QVERIFY(!client.HasSession());QVERIFY(!auth.Allows("purchase-sales-invoices"));QVERIFY(!context.Active(&auth));
        for(const auto& value:events)QCOMPARE(value["kind"].toString(),QString("invalidated"));
    }
    void observationsContainNoAccountCredentials(){
        QTemporaryDir directory;WorkAuthorization auth;AccountClient client(Origin(),directory.path(),true,&auth);QVector<QJsonObject> events;connect(&client,&AccountClient::PayrollAuthorizationObserved,this,[&](const QJsonObject& value){events.append(value);});QVERIFY(Login(client));
        for(const auto& event:events){const auto json=QJsonDocument(event).toJson();QVERIFY(!json.contains("access_token"));QVERIFY(!json.contains("refresh_token"));QVERIFY(!json.contains("password"));QVERIFY(!json.contains(QByteArray(43,'A')));QVERIFY(!json.contains("anonymous-owner"));}
    }
};
QTEST_MAIN(PayslipAuthorizationTest)
#include "payslip-authorization-test.moc"
