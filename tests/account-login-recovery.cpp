#include "accountclient.h"
#include "accountlogindialog.h"
#include "accountstore.h"
#include <QApplication>
#include <QDir>
#include <QJsonDocument>
#include <QLineEdit>
#include <QPushButton>
#include <QStackedWidget>
#include <QTemporaryDir>
#include <QUuid>
#include <QTest>
#include <cstdio>
#include <QLabel>
#include <QAbstractButton>

static bool idle(AccountClient& client) {
    QElapsedTimer timer; timer.start();
    do { QTest::qWait(10); } while (client.Busy() && timer.elapsed() < 55000);
    return !client.Busy();
}

int main(int argc, char** argv) {
    QApplication application(argc, argv);
    const auto arguments=application.arguments();
    if (arguments.size()!=5) return 2;
    const QString scenario=arguments[1], directory=arguments[3];
    const QUrl origin(arguments[2]);
    if (origin.host()!="127.0.0.1" || origin.port()<1024 || !QFileInfo(directory).isDir()) return 3;
    application.setApplicationVersion("2.0.0.1134");
    if (scenario=="seed-slots") {
        QDir common(directory);
        QJsonObject identity{{"origin",origin.toString()},{"protocol_version",2},
            {"installation_id",QUuid::createUuid().toString().mid(1,36)},{"device_secret",AccountStore::RandomSecret()}};
        for (const QString slot : {QString("1"),QString("2")}) {
            if (common.exists(slot) || !common.mkdir(slot) || !AccountStore(common.filePath(slot)).Write(identity)) return 8;
        }
        return 0;
    }
    WorkAuthorization authorization;
    AccountClient client(origin,directory,true,&authorization);
    client.SetWindowSlot(arguments[4].toInt());
    if (!client.Start()) return 4;
    const bool wasRestoring=client.Busy();
    AccountLoginDialog dialog(&client);
    auto* phone=dialog.findChild<QLineEdit*>("accountPhone");
    auto* password=dialog.findChild<QLineEdit*>("accountPassword");
    auto* primary=dialog.findChild<QStackedWidget*>("accountLoginPages")->widget(0)->findChild<QPushButton*>("accountPrimary");
    if (scenario.startsWith("reset_")) {
        dialog.show(); QTest::qWait(30);
        auto* forgot=dialog.findChild<QPushButton*>("accountForgotPassword");
        auto* eye=password->findChild<QAbstractButton*>("accountPasswordEye");
        if (!forgot || !eye || password->echoMode()!=QLineEdit::Password) return 20;
        phone->setText("13900000000"); password->setText("only-local-fixture-password");
        password->setFocus(); QTest::mouseClick(eye, Qt::LeftButton);
        if (password->echoMode()!=QLineEdit::Normal || !eye->isChecked()
            || eye->width()<22 || eye->height()<22 || eye->geometry().right()>=password->width()
            || password->textMargins().right()<eye->width()) return 21;
        QTest::mouseClick(eye, Qt::LeftButton);
        if (password->echoMode()!=QLineEdit::Password) return 22;
        eye->click();
        QEvent inactive(QEvent::WindowDeactivate);
        QApplication::sendEvent(password, &inactive);
        if (eye->isChecked() || password->echoMode()!=QLineEdit::Password) return 32;
        if (scenario=="reset_pending") {
            eye->click();
            QElapsedTimer limit; limit.start();
            while (eye->isChecked() && limit.elapsed()<11500) QTest::qWait(50);
            if (eye->isChecked() || password->echoMode()!=QLineEdit::Password) return 33;
        }
        eye->click(); forgot->click(); QTest::qWait(10);
        if (password->echoMode()!=QLineEdit::Password || !password->text().isEmpty()) return 23;
        auto* resetPhone=dialog.findChild<QLineEdit*>("accountResetPhone");
        auto* first=dialog.findChild<QLineEdit*>("accountResetPassword");
        auto* second=dialog.findChild<QLineEdit*>("accountResetConfirm");
        auto* submit=dialog.findChild<QPushButton*>("accountResetSubmit");
        auto* back=dialog.findChild<QPushButton*>("accountResetBack");
        auto* notice=dialog.findChild<QLabel*>("accountResetNotice");
        if (!resetPhone || !first || !second || !submit || !back || !notice || !submit->isVisible()
            || resetPhone->text()!="13900000000") return 24;
        for (const char* name: {"accountRegisterPassword","accountRegisterConfirm","accountResetPassword","accountResetConfirm"}) {
            auto* field=dialog.findChild<QLineEdit*>(name);
            if (!field || !field->findChild<QAbstractButton*>("accountPasswordEye") || field->echoMode()!=QLineEdit::Password) return 25;
        }
        first->setText("only-local-fixture-password"); second->setText("wrong"); submit->click();
        if (client.Busy() || !dialog.findChild<QLabel*>("accountStatus")->text().contains(QStringLiteral("不一致"))) return 26;
        second->setText(first->text()); submit->click(); submit->click();
        if (!idle(client) || client.HasSession() || client.NeedsVerification() || !first->text().isEmpty() || !second->text().isEmpty()) return 27;
        const bool accepted=scenario=="reset_pending";
        if (notice->isVisible()!=accepted || (accepted && (!notice->text().contains("24") || !notice->text().contains(QStringLiteral("注册手机号"))
                || notice->text().contains(QStringLiteral("编号")) || notice->text().contains(QStringLiteral("回拨")) || submit->isVisible()))) return 28;
        const QString message=client.Message(); back->click(); QTest::qWait(10);
        if (!password->isVisible() || !password->text().isEmpty() || !notice->text().isEmpty()) return 29;
        const auto out=QJsonDocument(QJsonObject{{"message",message},{"work",client.BeginLocalWork()}}).toJson(QJsonDocument::Compact);
        std::fwrite(out.constData(),1,size_t(out.size()),stdout);
        return 0;
    }
    if (!wasRestoring) {
        phone->setText("13900000000");
        password->setText("only-local-fixture-password");
        primary->click(); primary->click();
    }
    if (!idle(client)) return 5;
    QJsonObject row{{"pending",client.NeedsVerification()},{"message",client.Message()},
        {"passwordKept",password->text()=="only-local-fixture-password"},
        {"action",primary->text()},{"buttonEnabled",primary->isEnabled()},
        {"accepted",dialog.result()==QDialog::Accepted}};
    if (scenario=="recover" || scenario=="get_429" || scenario=="session_denied") {
        row["beforeManualWork"]=client.BeginLocalWork();
        if (scenario!="session_denied") {
            if (scenario=="get_429") QTest::qWait(1200);
            primary->click(); primary->click(); client.Check(); client.RetryVerification();
            if (!idle(client)) return 6;
        }
    }
    if (scenario=="recover_refresh") {
        client.RetryVerification(); client.RetryVerification();
        if (!idle(client)) return 7;
    }
    if (scenario=="two-windows") {
        QFile marker(QDir(directory).filePath("verified"));
        if (dialog.result()!=QDialog::Accepted || !marker.open(QIODevice::WriteOnly)) return 9;
        marker.close();
        const QString other=QDir(directory).filePath(arguments[4]=="1" ? "../2/verified" : "../1/verified");
        QElapsedTimer deadline; deadline.start();
        while (!QFileInfo::exists(other) && deadline.elapsed()<20000) QTest::qWait(20);
        if (!QFileInfo::exists(other)) return 10;
        client.Check();
        if (!idle(client)) return 11;
    }
    row["wasRestoring"]=wasRestoring;
    row["work"]=client.BeginLocalWork();
    row["final"]=client.Message();
    const auto output=QJsonDocument(row).toJson(QJsonDocument::Compact);
    std::fwrite(output.constData(),1,size_t(output.size()),stdout);
    return 0;
}
