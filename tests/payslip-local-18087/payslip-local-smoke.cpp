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

int main(int argc,char** argv) {
    DesktopDisplayPolicy::Initialize();QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QApplication app(argc,argv);AdaptiveWindow::Policy policy(&app);
    app.setApplicationName(QStringLiteral("财税分析工具"));app.setApplicationVersion(QString::fromLatin1(CAISHUI_VERSION));
    app.setOrganizationName("Caishui Analysis");app.setStyle("Fusion");app.setFont(QFont("Microsoft YaHei UI",10));app.setWindowIcon(StartupAppearance::WindowIcon());
    QFile qss(":/styles/styles.qss");if(qss.open(QIODevice::ReadOnly))app.setStyleSheet(QString::fromUtf8(qss.readAll()));
    auto argument=[&](const QString& key){const int i=app.arguments().indexOf(key);return i>=0?app.arguments().value(i+1):QString();};
    const auto state=argument("--state"),runtime=argument("--runtime"),fixture=argument("--fixture"),output=argument("--output");
    if(state.isEmpty()||QFileInfo::exists(output)||!QFileInfo(fixture).isFile())return 81;
    // Private test credentials arrive over stdin; arguments, receipts and
    // diagnostics contain no password or token. Only a fresh anonymous local
    // customer is accepted, never the user's real mailbox credentials.
    QFile input;if(!input.open(stdin,QIODevice::ReadOnly))return 82;
    auto credentials=QJsonDocument::fromJson(input.readAll()).object();
    QString phone=credentials.take("phone").toString(),password=credentials.take("password").toString();credentials={};
    if(phone!="13800000001"||password.isEmpty())return 83;
    QString stage="login",failure;QJsonArray checks;int loginClicks=0;bool done=false,failed=false,startedLoad=false;
    QPointer<MainWindow> window;QPointer<PayslipPanel> panel;QTimer timer;timer.setInterval(25);QElapsedTimer elapsed;elapsed.start();
    auto fail=[&](const QString& code){if(failed||done)return;failed=true;failure=code;timer.stop();for(auto* w:app.topLevelWidgets())if(auto* d=qobject_cast<QDialog*>(w))d->reject();if(window)window->close();else app.exit(90);};
    QObject::connect(&timer,&QTimer::timeout,&app,[&]{
        if(elapsed.elapsed()>60000){fail("timeout_"+stage);return;}
        for(auto* w:app.topLevelWidgets())if(qobject_cast<QMessageBox*>(w)&&w->isVisible()){fail("unexpected_message_box");return;}
        if(stage=="login") {
            for(auto* w:app.topLevelWidgets())if(w->objectName()=="accountLoginDialog"&&w->isVisible()) {
                if(loginClicks)return;
                auto* p=w->findChild<QLineEdit*>("accountPhone");auto* s=w->findChild<QLineEdit*>("accountPassword");if(!p||!s){fail("login_fields_absent");return;}
                p->setText(phone);s->setText(password);if(auto* remember=w->findChild<QCheckBox*>("accountRememberPassword"))remember->setChecked(false);
                for(auto* button:w->findChildren<QPushButton*>("accountPrimary"))if(button->isVisible()&&button->isEnabled()){++loginClicks;button->click();password.fill(QChar(0));password.clear();phone.clear();break;}
            }
            for(auto* w:app.topLevelWidgets())if(w->objectName()=="mainWindow"&&w->isVisible()) {
                window=static_cast<MainWindow*>(w);AnalysisWorkspace* invoices=nullptr;
                for(auto* workspace:window->findChildren<AnalysisWorkspace*>())if(workspace->ModuleId()=="purchase-sales-invoices")invoices=workspace;
                if(!invoices){fail("invoice_workspace_absent");return;}
                panel=static_cast<PayslipPanel*>(invoices->findChild<QWidget*>("payslipPanel"));if(!panel){fail("payslip_panel_absent");return;}panel->SetRuntime(runtime);
                auto* modules=window->findChild<QListWidget*>("moduleList");for(int i=0;modules&&i<modules->count();++i)if(modules->item(i)->data(Qt::UserRole).toString()=="purchase-sales-invoices")modules->setCurrentRow(i);
                auto* tabs=invoices->findChild<QTabWidget*>("invoiceWorkflowTabs");if(!tabs||tabs->count()!=3){fail("wrong_tabs");return;}tabs->setCurrentIndex(2);
                checks.append("ordinary_local_customer_actual_login_content_MainWindow");stage="load";
            }
            return;
        }
        if(!window||!panel||!panel->isVisible()){fail("actual_panel_lost");return;}
        auto* import=panel->findChild<QPushButton*>("payslipImport");auto* preview=panel->findChild<QPushButton*>("payslipPreview");auto* send=panel->findChild<QPushButton*>("payslipSend");
        if(stage=="load") {
            if(!startedLoad){if(!import->isEnabled())return;startedLoad=true;panel->Load(fixture);return;}
            auto* grid=panel->findChild<QTableWidget*>("payslipTable");if(grid->rowCount()!=3||!preview->isEnabled())return;
            if(send->isEnabled()){fail("unconfigured_sender_can_send");return;}
            panel->findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("匿名本机验收"));panel->findChild<QLineEdit*>("payslipDisplayName")->setText(QStringLiteral("匿名人事"));
            checks.append("actual_worker_imports_three_rows_without_mail_config");checks.append("send_disabled_after_valid_rows_and_name_when_sender_unconfigured");
            stage="preview";preview->click();return;
        }
        if(stage=="preview") {
            auto* view=panel->findChild<QDialog*>("payslipPreviewDialog");if(!view||!view->isVisible())return;
            const auto text=view->findChild<QTextBrowser*>("payslipPreviewText")->toPlainText();
            if(!text.contains("accepted@example.invalid")||text.contains("failed@example.invalid")||text.contains("unknown@example.invalid")||send->isEnabled()){fail("local_preview_or_disabled_send_boundary");return;}
            checks.append("local_individual_preview_available_without_provider_configuration");view->reject();done=true;stage="done";timer.stop();window->close();
        }
    });
    timer.start();const int flowExit=RunAccountApplication(app,QUrl("http://127.0.0.1:18087"),state,true);
    QJsonObject result{{"passed",done&&!failed&&flowExit==0},{"flowExit",flowExit},{"stage",stage},{"failure",failure},{"loginClicks",loginClicks},{"checks",checks},{"elapsedMs",double(elapsed.elapsed())},{"captures",0},{"providerConnectionsRequested",0},{"sendActions",0},{"scope","Private entry reuses actual1110 production objects and real persistent local backend; synthetic customer credentials via stdin, no provider secret read or used; not productionEXE click automation."}};
    QSaveFile out(output);if(!out.open(QIODevice::WriteOnly))return 84;out.write(QJsonDocument(result).toJson(QJsonDocument::Indented));if(!out.commit())return 85;
    return result["passed"].toBool()?0:90;
}
