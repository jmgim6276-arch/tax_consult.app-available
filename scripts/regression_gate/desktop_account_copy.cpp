#include "accountclient.h"
#include "accountwidget.h"
#include "accountlogindialog.h"
#include <QApplication>
#include <QDialog>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QPushButton>
#include <QRegularExpression>
#include <QTemporaryDir>
#include <QTimer>
#include <cstdio>

static QString labels(const QWidget& window) {
    QStringList list;
    for (auto* label : window.findChildren<QLabel*>()) list << label->text();
    return list.join('\n');
}

static bool revised(const QString& s) {
    return !s.contains(QStringLiteral("固定登记")) && !s.contains(QStringLiteral("换机"))
        && !s.contains(QStringLiteral("退出不会释放")) && !s.contains(QStringLiteral("服务人员"))
        && !s.contains(QRegularExpression(QStringLiteral("已登记\\s*\\d+\\s*/\\s*\\d+\\s*台")));
}

int main(int argc,char** argv) {
    QApplication application(argc,argv);
    QTemporaryDir profile;
    if (!profile.isValid()) return 2;
    WorkAuthorization authorization;
    AccountClient client(QUrl("http://127.0.0.1:1"),profile.path(),true,&authorization);
    AccountWidget mine(&client);
    AccountWidget help(&client,nullptr,true);
    AccountLoginDialog login(&client);
    const QString mineText=labels(mine),helpText=labels(help),loginText=labels(login);
    if (!revised(mineText)||!revised(helpText)||!revised(loginText)
        ||!loginText.contains(QStringLiteral("账号使用问题"))
        ||!helpText.contains(QStringLiteral("账号使用问题"))) return 3;
    QPushButton* contact=nullptr;
    for (auto* button : login.findChildren<QPushButton*>())
        if (button->text()==QStringLiteral("联系客服")) { contact=button; break; }
    if (!contact) return 4;
    bool popupOk=false;
    QTimer::singleShot(20,[&] {
        auto* modal=qobject_cast<QDialog*>(QApplication::activeModalWidget());
        if (!modal) return;
        const QString text=labels(*modal);
        popupOk=revised(text)&&text.contains(QStringLiteral("账号使用问题"));
        modal->accept();
    });
    contact->click();
    if (!popupOk) return 5;
    std::puts("PASS account login, account support, My account and contact modal");
    return 0;
}
