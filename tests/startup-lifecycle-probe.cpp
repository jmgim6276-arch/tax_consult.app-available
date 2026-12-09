#include "accountsessionflow.h"
#include "accountclient.h"
#include "accounttransport.h"
#include "mainwindow.h"
#ifndef STARTUP_BEFORE
#include "publiccontentrefresh.h"
#include "accountlogindialog.h"
#include <QLabel>
#endif
#include <QApplication>
#include <QElapsedTimer>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QStackedWidget>
#include <QTest>
#include <QTimer>
#include <cstdio>
#ifdef Q_OS_WIN
#include <windows.h>
#endif

int main(int argc,char** argv)
{
    const QString tracePath=QString::fromLocal8Bit(qgetenv("SCM_STARTUP_QA_TRACE"));
    const auto trace=[&](const QByteArray& text){
        if (tracePath.isEmpty()) return;
        QFile f(tracePath);if(f.open(QIODevice::WriteOnly|QIODevice::Append))f.write(text+'\n');
    };
    trace("entry");
    QApplication app(argc,argv);
    trace("qt-ready");
    const auto args=app.arguments();
    if(args.size()!=4) return 2;
    const QUrl origin(args[2]);
    if(origin.host()!="127.0.0.1" || origin.scheme()!="http" || origin.port()<1024) return 2;
    QElapsedTimer clock;
    clock.start();
    QJsonObject output;
    bool passed=false;
    if(args[1]=="login") {
        QTimer scan;
        QObject::connect(&scan,&QTimer::timeout,[&] {
            QWidget* dialog=app.activeModalWidget();
            if (!dialog || dialog->objectName()!="accountLoginDialog" || !dialog->isVisible()) return;
            auto* field=dialog->findChild<QLineEdit*>("accountPhone");
            if(!field || !field->isVisible() || !field->isEnabled()) return;
            QTest::mouseClick(field,Qt::LeftButton);
            QTest::keyClicks(field,"1");
            if(field->text()!="1") return;
            output["interactiveMs"]=clock.elapsed();
#ifdef Q_OS_WIN
            if (app.platformName()=="windows") {
                if (!IsWindowVisible(reinterpret_cast<HWND>(dialog->winId()))) return;
                output["visibleNativeWindow"]=true;
            }
#endif
            passed=true; scan.stop(); dialog->close();
        });
        QTimer::singleShot(14000,&scan,[&]{
            auto* modal=app.activeModalWidget();
            trace(modal ? modal->objectName().toUtf8()+" "+modal->metaObject()->className() : QByteArray("no-dialog"));
            if(modal) modal->close();
        });
        scan.start(10);
        RunAccountWindows(app,origin,args[3],true);
    } else if(args[1]=="modules") {
        WorkAuthorization grant(false);
        AccountClient account(origin,args[3],true,&grant);
#ifdef STARTUP_BEFORE
        MainWindow window(nullptr,&grant);
#else
        MainWindow window(nullptr,&grant,false,true);
#endif
        window.SetAccountClient(&account);
        window.show(); app.processEvents();
        auto* stack=window.findChild<QStackedWidget*>("workspaceStack");
        auto* menu=window.findChild<QListWidget*>("moduleList");
        if(!stack || !menu || menu->count()!=5) return 3;
        const int initial=stack->count();
        output["accountPageMs"]=clock.elapsed(); output["initialPages"]=initial;
        QJsonArray entrances;
        QSet<QWidget*> pages;
        for(int row=0; row<menu->count(); ++row){
            auto* item=menu->item(row);
            menu->scrollToItem(item);
            QTest::mouseClick(menu->viewport(),Qt::LeftButton,Qt::NoModifier,menu->visualItemRect(item).center());
            app.processEvents(); auto* page=stack->currentWidget(); if(!page || !page->isVisible() || pages.contains(page)) return 4;
            pages.insert(page); entrances.append(item->data(Qt::UserRole).toString());
        }
        QPushButton* report=nullptr;
        for(auto* button:window.findChildren<QPushButton*>()) if(button->accessibleName()==QStringLiteral("报告中心")) report=button;
        if(!report) return 5;
        QTest::mouseClick(report,Qt::LeftButton); app.processEvents();
        auto* last=stack->currentWidget();
        if(!last || !last->isVisible() || pages.contains(last)) return 6;
        entrances.append("report-center");
        const int materialized=stack->count();
        QTest::mouseClick(report,Qt::LeftButton); app.processEvents();
        if(stack->currentWidget()!=last || stack->count()!=materialized) return 7;
        for (int row=0; row<menu->count(); ++row) {
            auto* item=menu->item(row);
            QTest::mouseClick(menu->viewport(),Qt::LeftButton,Qt::NoModifier,menu->visualItemRect(item).center());
            if(!pages.contains(stack->currentWidget()) || stack->count()!=materialized) return 8;
        }
        output["entrances"]=entrances;output["finalPages"]=materialized;
#ifdef STARTUP_BEFORE
        passed=initial==materialized;
#else
        passed=initial==1 && materialized==7;
#endif
#ifndef STARTUP_BEFORE
    } else if(args[1]=="denied-module") {
        WorkAuthorization grant;
        grant.Grant(QSet<QString>{"smart-tax"},60000);
        AccountClient account(origin,args[3],true,&grant);
        MainWindow window(nullptr,&grant,false,true);
        window.SetAccountClient(&account);window.show();app.processEvents();
        auto* menu=window.findChild<QListWidget*>("moduleList");
        auto* stack=window.findChild<QStackedWidget*>("workspaceStack");
        QWidget* accountPage=stack->currentWidget();
        auto click=[&](int row){auto* item=menu->item(row);QTest::mouseClick(menu->viewport(),Qt::LeftButton,Qt::NoModifier,menu->visualItemRect(item).center());app.processEvents();};
        click(1);
        if(stack->currentWidget()!=accountPage || stack->count()!=1) return 11;
        click(0);
        if(stack->currentWidget()==accountPage || stack->count()!=2) return 12;
        grant.Deny();QTest::qWait(30);
        passed=stack->currentWidget()==accountPage;
        output["deniedBeforeCreation"]=true;output["returnedOnRevocation"]=passed;
    } else if(args[1]=="public-fetch") {
        PublicContentRefresh refresh(origin,args[3]);
        refresh.start();refresh.wait();
        output["publicEntries"]=refresh.result.entries.size();
        passed=refresh.result.entries.contains("support-config");
    } else if(args[1]=="public-ui") {
        WorkAuthorization grant;
        AccountClient account(origin,args[3],true,&grant);
        AccountLoginDialog dialog(&account);
        auto* password=dialog.findChild<QLineEdit*>("accountPassword");
        if(!password) return 13;
        password->setText("fixture");
        auto showsContact=[&] {
            for(auto* label:dialog.findChildren<QLabel*>())
                if(label->text().contains("fixture contact")) return true;
            return false;
        };
        auto refresh=[&](const QString& directory,const QString& legacy) {
            PublicContentRefresh task(origin,directory,legacy);
            task.start();task.wait();ContentCatalog::Current()=task.result;
            dialog.RefreshPublicContent();
            return showsContact();
        };
        const QString legacy=args[3]+"/old",shared=args[3]+"/new";
        const bool published=refresh(legacy,{});
        const bool migrated=refresh(shared,legacy);
        const bool denied=!refresh(shared,legacy);
        const bool stillDenied=!refresh(shared,legacy);
        passed=published && migrated && denied && stillDenied && password->text()=="fixture";
        output["publishedTextVisible"]=published;output["firstOfflineAfterUpgrade"]=migrated;
        output["denialSurvivesOffline"]=denied && stillDenied;output["inputPreserved"]=password->text()=="fixture";
    } else if(args[1]=="cache") {
        auto fetch=[&] {
            PublicContentRefresh refresh(origin,args[3]);
            refresh.start();refresh.wait();
            return refresh.result;
        };
        auto a=fetch();
        auto b=fetch();
        auto c=fetch();
        auto d=fetch();
        output["first"]=a.entries.size();output["repeat"]=b.entries.size();output["withdrawn"]=c.entries.size();
        output["offline"]=d.entries.size();
        passed=a.entries.contains("support-config") && b.entries.contains("support-config") &&
            !ContentCatalog::Available(c.entries.value("support-config"),c.selectedOn) &&
            !ContentCatalog::Available(d.entries.value("support-config"),d.selectedOn);
    } else if(args[1]=="wire") {
        QJsonArray rows;
        for (const auto& op : QStringList{"readonly","readonly","retry","deny","write"}) {
            const QString path=op=="write" ? "/api/v2/login" : "/api/v2/content/"+op;
            AccountTransport req(origin,path,op=="write" ? QByteArray("{}") : QByteArray(),{},op!="write");
            req.start();req.wait();
            rows.append(QJsonObject{{"op",op},{"status",req.reply.status},{"error",req.reply.error},
                {"decoded",req.reply.body==QByteArray(4096,'x')},{"retries",req.retryDiagnostics.size()}});
        }
        output["rows"]=rows;
        passed=rows[0].toObject()["decoded"].toBool() && rows[1].toObject()["decoded"].toBool() &&
            rows[2].toObject()["decoded"].toBool() && rows[2].toObject()["retries"].toInt()==2 &&
            rows[3].toObject()["status"].toInt()==403 && rows[3].toObject()["retries"].toInt()==0 &&
            rows[4].toObject()["status"].toInt()==503 && rows[4].toObject()["retries"].toInt()==0;
#endif
    } else return 9;
    output["passed"]=passed;
    const QByteArray json=QJsonDocument(output).toJson(QJsonDocument::Compact);
    std::fwrite(json.constData(),1,size_t(json.size()),stdout);
    return passed ? 0 : 10;
}
