#include "accountsessionflow.h"
#include "mainwindow.h"
#include "analysisworkspace.h"
#include "payslippanel.h"
#include "desktopdisplaypolicy.h"
#include "adaptivewindow.h"
#include "startupappearance.h"
#include "caishui-version.h"
#include <QtWidgets>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QSaveFile>
#include <cstdio>

static QJsonObject Read(const QString& path) {
    QFile f(path);if(!f.open(QIODevice::ReadOnly))return {};
    QJsonParseError e;auto d=QJsonDocument::fromJson(f.readAll(),&e);
    return e.error==QJsonParseError::NoError?d.object():QJsonObject();
}

int main(int argc,char** argv) {
    DesktopDisplayPolicy::Initialize();QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QApplication app(argc,argv);AdaptiveWindow::Policy policy(&app);
    app.setApplicationName(QStringLiteral("财税分析工具"));app.setApplicationVersion(QString::fromLatin1(CAISHUI_VERSION));
    app.setOrganizationName("Caishui Analysis");app.setStyle("Fusion");app.setFont(QFont("Microsoft YaHei UI",10));
    app.setWindowIcon(StartupAppearance::WindowIcon());
    QFile qss(":/styles/styles.qss");if(qss.open(QIODevice::ReadOnly))app.setStyleSheet(QString::fromUtf8(qss.readAll()));
    auto argument=[&](const QString& key){const int i=app.arguments().indexOf(key);return i>=0?app.arguments().value(i+1):QString();};
    const auto readyPath=argument("--ready"),fixture=argument("--fixture"),runtime=argument("--runtime"),output=argument("--output");
    auto ready=Read(readyPath);
    if(ready["http"].toString()!="http://127.0.0.1:18086"||QFileInfo::exists(output)||!QFileInfo(fixture).isFile())return 81;
    const auto state=ready["suggestedClientStateRoot"].toString();
    const auto accessPath=ready["syntheticAccessFile"].toString();
    const auto tempRoot=QDir(ready["temporaryRoot"].toString()).absolutePath()+"/";
    if(state.isEmpty()||!QDir::cleanPath(state).startsWith(tempRoot)||!QDir::cleanPath(accessPath).startsWith(tempRoot))return 82;
    // Generated synthetic credentials are read only in this process. Never
    // print them, put them in arguments, or copy them to the evidence directory.
    auto access=Read(accessPath);QString phone=access["phone"].toString(),password=access["password"].toString();access={};
    if(phone!="13800000001"||password.isEmpty())return 83;
    QPointer<MainWindow> window;QPointer<PayslipPanel> panel;
    QTimer driver,dialogs;driver.setInterval(25);dialogs.setInterval(20);
    QElapsedTimer clock;clock.start();
    QString stage="login",failure;int loginClicks=0,sendConfirmations=0,retryConfirmations=0,previewed=0;
    QJsonArray checks;bool failed=false,done=false,loadStarted=false;
    const QStringList recipients{"accepted@example.invalid","failed@example.invalid","unknown@example.invalid"};
    auto checked=[&](const QString& name){checks.append(name);};
    auto fail=[&](const QString& why){if(failed||done)return;failed=true;failure=why;driver.stop();dialogs.stop();
        for(auto* w:app.topLevelWidgets())if(auto* d=qobject_cast<QDialog*>(w))d->reject();
        if(window)window->close();else app.exit(90);
    };
    QObject::connect(&dialogs,&QTimer::timeout,&app,[&]{
        for(auto* w:app.topLevelWidgets()) {
            auto* box=qobject_cast<QMessageBox*>(w);if(!box||!box->isVisible())continue;
            if(box->objectName()=="payslipSendConfirmation") {
                if(sendConfirmations){fail("duplicate_send_confirmation");return;}
                for(const auto& recipient:recipients)if(!box->detailedText().contains(recipient)){fail("send_frozen_details_missing_recipient");return;}
                if(!box->text().contains("system@example.invalid")){fail("wrong_frozen_from");return;}
                ++sendConfirmations;checked("real_panel_frozen_three_recipient_confirmation");box->button(QMessageBox::Yes)->click();return;
            }
            if(box->objectName()=="payslipTaskRetryConfirmation") {
                if(retryConfirmations||!box->detailedText().contains(recipients[1])||box->detailedText().contains(recipients[0])||box->detailedText().contains(recipients[2])){fail("retry_details_not_failed_only");return;}
                ++retryConfirmations;checked("explicit_retry_confirmation_failed_only");box->button(QMessageBox::Yes)->click();return;
            }
            fail("unexpected_message_box_in_"+stage);return;
        }
    });
    QObject::connect(&driver,&QTimer::timeout,&app,[&]{
        if(failed||done)return;
        if(clock.elapsed()>90000){fail("scenario_timeout_in_"+stage);return;}
        if(stage=="login") {
            for(auto* w:app.topLevelWidgets())if(w->objectName()=="accountLoginDialog"&&w->isVisible()) {
                if(loginClicks)return;
                auto* p=w->findChild<QLineEdit*>("accountPhone");auto* s=w->findChild<QLineEdit*>("accountPassword");
                if(!p||!s){fail("actual_login_fields_missing");return;}
                p->setText(phone);s->setText(password);if(auto* r=w->findChild<QCheckBox*>("accountRememberPassword"))r->setChecked(false);
                for(auto* b:w->findChildren<QPushButton*>("accountPrimary"))if(b->isVisible()&&b->isEnabled()){++loginClicks;b->click();password.fill(QChar(0));password.clear();phone.clear();break;}
            }
            for(auto* w:app.topLevelWidgets())if(w->objectName()=="mainWindow"&&w->isVisible()) {
                window=static_cast<MainWindow*>(w);AnalysisWorkspace* invoices=nullptr;
                for(auto* v:window->findChildren<AnalysisWorkspace*>())if(v->ModuleId()=="purchase-sales-invoices")invoices=v;
                if(!invoices){fail("invoice_workspace_absent");return;}
                panel=static_cast<PayslipPanel*>(invoices->findChild<QWidget*>("payslipPanel"));
                if(!panel){fail("payslip_panel_absent");return;}panel->SetRuntime(runtime);
                auto* modules=window->findChild<QListWidget*>("moduleList");
                for(int i=0;modules&&i<modules->count();++i)if(modules->item(i)->data(Qt::UserRole).toString()=="purchase-sales-invoices")modules->setCurrentRow(i);
                auto* tabs=invoices->findChild<QTabWidget*>("invoiceWorkflowTabs");if(!tabs||tabs->count()!=3){fail("wrong_invoice_tabs");return;}tabs->setCurrentIndex(2);
                checked("actual_RunAccountApplication_login_content_and_MainWindow_service");stage="load";return;
            }
            return;
        }
        if(!window||!panel||!panel->isVisible()){fail("actual_window_or_panel_lost");return;}
        auto button=[&](const char* name){return panel->findChild<QPushButton*>(name);};
        auto* grid=panel->findChild<QTableWidget*>("payslipTable");
        auto* tasks=panel->findChild<QTableWidget*>("payslipTaskTable");
        auto* task=static_cast<PayslipTaskView*>(panel->findChild<QWidget*>("payslipTaskView"));
        if(stage=="load") {
            if(!loadStarted){if(!button("payslipImport")->isEnabled())return;loadStarted=true;panel->Load(fixture);return;}
            if(grid->rowCount()!=3||!button("payslipPreview")->isEnabled()||!button("payslipSend")->isEnabled())return;
            panel->findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("匿名联调公司"));
            panel->findChild<QLineEdit*>("payslipDisplayName")->setText(QStringLiteral("匿名人事"));
            panel->findChild<QDateEdit*>("payslipMonth")->setDate(QDate(2026,10,1));
            checked("real_packaged_worker_loaded_three_row_xlsx");stage="preview-start";return;
        }
        if(stage=="preview-start") {
            if(!button("payslipPreview")->isEnabled())return;
            grid->setCurrentCell(previewed,2);stage="preview-wait";button("payslipPreview")->click();return;
        }
        if(stage=="preview-wait") {
            auto* view=panel->findChild<QDialog*>("payslipPreviewDialog");if(!view||!view->isVisible())return;
            const auto text=view->findChild<QTextBrowser*>("payslipPreviewText")->toPlainText();
            if(!text.contains(recipients[previewed])){fail("preview_wrong_recipient");return;}
            for(int i=0;i<3;++i)if(i!=previewed&&text.contains(recipients[i])){fail("preview_other_employee");return;}
            if(!text.contains("system@example.invalid")){fail("preview_wrong_from");return;}
            view->reject();++previewed;
            if(previewed==3){checked("three_individual_frozen_previews_no_other_recipient");stage="submit";}else stage="preview-start";
            return;
        }
        if(stage=="submit") {
            if(!button("payslipSend")->isEnabled())return;stage="first-results";button("payslipSend")->click();return;
        }
        auto matches=[&](int row,const QString& stateLabel){return tasks->rowCount()==3&&tasks->item(row,4)&&tasks->item(row,4)->text()==stateLabel;};
        if(stage=="first-results") {
            if(!matches(0,QStringLiteral("已提交邮箱服务"))||!matches(1,QStringLiteral("发送失败"))||!matches(2,QStringLiteral("结果待核对"))||task->Working())return;
            button("payslipTaskPause")->click();button("payslipTaskDetails")->setChecked(true);
            if(tasks->item(0,0)->flags().testFlag(Qt::ItemIsUserCheckable)||!tasks->item(1,0)->flags().testFlag(Qt::ItemIsUserCheckable)||tasks->item(2,0)->flags().testFlag(Qt::ItemIsUserCheckable)){fail("retry_selection_boundary");return;}
            if(tasks->item(1,1)->text()!="3"||button("payslipTaskClose")->isEnabled()){fail("source_row_or_unknown_close_boundary");return;}
            checked("ui_first_results_accepted1_failed1_unknown1");checked("accepted_and_unknown_not_retryable_unknown_blocks_close");
            tasks->item(1,0)->setCheckState(Qt::Checked);
            if(!button("payslipTaskRetry")->isEnabled()){fail("failed_retry_unavailable");return;}
            stage="retry-results";button("payslipTaskRetry")->click();return;
        }
        if(stage=="retry-results") {
            if(!matches(0,QStringLiteral("已提交邮箱服务"))||!matches(1,QStringLiteral("已提交邮箱服务"))||!matches(2,QStringLiteral("结果待核对"))||task->Working())return;
            button("payslipTaskPause")->click();
            if(tasks->item(2,0)->flags().testFlag(Qt::ItemIsUserCheckable)||button("payslipTaskClose")->isEnabled()||sendConfirmations!=1||retryConfirmations!=1){fail("final_unknown_or_confirmation_boundary");return;}
            checked("ui_final_results_accepted2_unknown1");checked("unknown_retained_not_retried_or_closed");
            done=true;stage="done";driver.stop();dialogs.stop();window->close();
        }
    });
    driver.start();dialogs.start();
    const int flowExit=RunAccountApplication(app,QUrl("http://127.0.0.1:18086"),state,true);
    QJsonObject result{{"passed",done&&!failed&&flowExit==0},{"stage",stage},{"failure",failure},{"flowExit",flowExit},{"loginClicks",loginClicks},{"previewed",previewed},{"sendConfirmations",sendConfirmations},{"retryConfirmations",retryConfirmations},{"elapsedMs",double(clock.elapsed())},{"checks",checks},{"captures",0},{"realProvider",false},{"scope","Private entry reusing actual1110 RunAccountApplication/Client/Service/MainWindow objects; ordinary synthetic login, real Django and fixture-only local fake SMTP; not root production EXE UI automation."}};
    QSaveFile out(output);if(!out.open(QIODevice::WriteOnly))return 84;
    out.write(QJsonDocument(result).toJson(QJsonDocument::Indented));if(!out.commit())return 85;
    const bool passed=result["passed"].toBool();const QByteArray note=passed?"anonymous actual flow passed\n":"anonymous actual flow failed; inspect redacted receipt\n";fwrite(note.constData(),1,size_t(note.size()),stdout);
    return passed?0:90;
}
