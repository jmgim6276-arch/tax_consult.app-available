#include "mainwindow.h"
#include "analysisworkspace.h"
#include "payslippanel.h"
#include "desktopdisplaypolicy.h"
#include "adaptivewindow.h"
#include "startupappearance.h"
#include "caishui-version.h"
#include <QtTest>
#include <QFontInfo>
#include <QScreen>
#include <cstdio>
#include <functional>

// This private deterministic boundary never creates a transport or an account
// client. Its results exercise rendering only, and are not SMTP observations.
class VisualMail : public PayslipService {
public:
    bool configured=true;
    QMap<QString,int> actions;
    QJsonObject draft;
    void Request(const QString& action,const QJsonObject& data,const Reply& reply) override {
        ++actions[action];
        if(action=="status") {
            reply({{"available",configured},{"sender",configured?QString("visual@example.invalid"):QString()},
                   {"senderRevision",configured?QString("visual-1"):QString()},
                   {"message",QStringLiteral("尚未配置或未通过验证")}},{});return;
        }
        if(action=="recover") {
            reply({{"definitiveFailure",true},{"queryRequired",false},{"recoveryRequired",false}},
                  QStringLiteral("当前账号没有可恢复的工资条任务。"));return;
        }
        if(action=="submit") { draft=data;reply(Task(),{});return; }
        if(action=="query") { reply(Task(),{});return; }
        reply({{"definitiveFailure",true}},QStringLiteral("视觉辅助程序不执行此操作。"));
    }
    QJsonObject Task()const {
        QJsonArray items;int index=0;
        for(const auto& value:draft["messages"].toArray()) {
            const auto message=value.toObject();const bool failed=index++==0;
            items.append(QJsonObject{{"sourceRow",message["sourceRow"]},{"state",failed?"failed":"unknown"},
                                     {"retryAllowed",failed},{"errorCode",failed?"visual_rejected":"visual_unknown"}});
        }
        return {{"id","visual-task"},{"key",draft["key"]},{"revision","1"},{"complete",true},
                {"originalDraftLoaded",true},{"recoveryRequired",true},{"cancel_allowed",false},
                {"displayName",draft["displayName"]},{"senderRevision","visual-1"},
                {"counts",QJsonObject{{"awaitingUpload",0},{"uploaded",0},{"queued",0},{"sending",0},
                                      {"accepted",0},{"failed",1},{"unknown",1},{"cancelled",0}}},{"items",items}};
    }
};

static bool Until(const std::function<bool()>& predicate,int limit=15000) {
    QElapsedTimer elapsed;elapsed.start();
    while(!predicate()&&elapsed.elapsed()<limit) {QCoreApplication::processEvents();QTest::qWait(20);}
    return predicate();
}
static QJsonArray Rect(const QRect& rect) {return {rect.x(),rect.y(),rect.width(),rect.height()};}
static QJsonObject Measure(QWidget* target) {
    const qreal dpr=target->devicePixelRatioF();const QFontInfo font(target->font());
    return {{"objectName",target->objectName()},{"class",target->metaObject()->className()},
            {"logicalWidth",target->width()},{"logicalHeight",target->height()},
            {"pixelWidth",qRound(target->width()*dpr)},{"pixelHeight",qRound(target->height()*dpr)},
            {"dpr",dpr},{"geometry",Rect(target->geometry())},
            {"resolvedFont",font.family()},{"fontPointSize",font.pointSizeF()},{"fontPixelSize",font.pixelSize()}};
}

int main(int argc,char** argv) {
    const QByteArray inherited=qgetenv("QT_SCALE_FACTOR");
    DesktopDisplayPolicy::Initialize();
    QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QApplication application(argc,argv);
    AdaptiveWindow::Policy policy(&application);
    application.setApplicationName(QStringLiteral("财税分析工具"));
    application.setApplicationVersion(QString::fromLatin1(CAISHUI_VERSION));
    application.setOrganizationName("Caishui Analysis");
    application.setStyle("Fusion");application.setFont(QFont("Microsoft YaHei UI",10));
    application.setWindowIcon(StartupAppearance::WindowIcon());
    const QStringList args=application.arguments();
    auto argument=[&](const QString& name){const int i=args.indexOf(name);return i>=0&&i+1<args.size()?args[i+1]:QString();};
    const bool preflight=args.contains("--preflight"),capture=args.contains("--allow-capture");
    const QString state=argument("--state"),runtime=argument("--runtime"),fixture=argument("--fixture"),output=argument("--output");
    QJsonObject result{{"passed",false},{"state",state},{"captured",false},{"productionVersion",application.applicationVersion()},
                       {"inheritedScaleFactor",QString::fromLatin1(inherited)},{"effectiveScaleFactor",QString::fromLatin1(qgetenv("QT_SCALE_FACTOR"))},
                       {"scope","production MainWindow/Panel objects with private service and anonymous workbook; no login, network, or SMTP"}};
    int code=1;
    auto finish=[&](const QString& error){
        if(!error.isEmpty())result["error"]=error;
        const auto bytes=QJsonDocument(result).toJson(QJsonDocument::Compact);
        fwrite(bytes.constData(),1,size_t(bytes.size()),stdout);fputc('\n',stdout);return code;
    };
    if(preflight==capture||!QStringList{"empty","loaded","preview","confirmation","task","sender"}.contains(state)
       ||!QFileInfo(runtime+"/runtime/python/python.exe").isFile()||!QFileInfo(fixture).isFile())return finish("invalid private helper arguments");
    if(capture&&(output.isEmpty()||QFileInfo::exists(output)||!output.endsWith(".png")))return finish("use a new explicit PNG output");
    QFile stylesheet(":/styles/styles.qss");if(!stylesheet.open(QIODevice::ReadOnly))return finish("stylesheet missing");
    const auto qss=stylesheet.readAll();application.setStyleSheet(QString::fromUtf8(qss));
    result["qssSha256"]=QString::fromLatin1(QCryptographicHash::hash(qss,QCryptographicHash::Sha256).toHex());
    VisualMail service;service.configured=state!="empty"&&state!="sender";
    WorkAuthorization authority(false);MainWindow window(nullptr,&authority);
    const QSize requested(argument("--client-width").isEmpty()?1248:argument("--client-width").toInt(),
                          argument("--client-height").isEmpty()?828:argument("--client-height").toInt());
    if(requested.width()<800||requested.height()<500)return finish("private fixture window too small");
    result["requestedClient"]=QJsonArray{requested.width(),requested.height()};
    result["smallClientFixture"]=args.contains("--client-width")||args.contains("--client-height");
    AdaptiveWindow::Fit(&window,requested);window.show();
    AnalysisWorkspace* invoices=nullptr;
    for(auto* workspace:window.findChildren<AnalysisWorkspace*>())if(workspace->ModuleId()=="purchase-sales-invoices")invoices=workspace;
    if(!invoices)return finish("invoice workspace absent");
    // Session/client injection is tested separately. The helper injects only
    // the private visual service through the same production workspace seam.
    invoices->SetPayslipService(&service);
    auto* panel=static_cast<PayslipPanel*>(invoices->findChild<QWidget*>("payslipPanel"));
    auto* modules=window.findChild<QListWidget*>("moduleList");if(!panel||!modules)return finish("production page missing");
    panel->SetRuntime(runtime);
    for(int i=0;i<modules->count();++i)if(modules->item(i)->data(Qt::UserRole).toString()=="purchase-sales-invoices")modules->setCurrentRow(i);
    auto* tabs=invoices->findChild<QTabWidget*>("invoiceWorkflowTabs");if(!tabs||tabs->count()!=3)return finish("tab composition differs");
    tabs->setCurrentIndex(2);if(!Until([&]{return panel->isVisible();}))return finish("page not visible");
    QPointer<QWidget> target=&window;QJsonObject measured;bool imageWritten=false;
    auto observe=[&](QWidget* widget){
        QCoreApplication::processEvents();measured=Measure(widget);
        QJsonObject labels;
        if(auto* box=qobject_cast<QMessageBox*>(widget)) {
            for(auto* button:box->buttons())labels[QString::number(int(box->buttonRole(button)))]=button->text();
        } else if(auto* buttons=widget->findChild<QDialogButtonBox*>()) {
            if(auto* close=buttons->button(QDialogButtonBox::Close))labels["close"]=close->text();
        }
        result["dialogButtonLabels"]=labels;
        if(capture){const auto pixmap=widget->grab();imageWritten=pixmap.save(output,"PNG");}
    };
    if(state!="empty"&&state!="sender") {
        panel->Load(fixture);auto* grid=panel->findChild<QTableWidget*>("payslipTable");
        if(!Until([&]{return grid->rowCount()==2&&!panel->Busy();}))return finish("anonymous workbook did not load");
        panel->findChild<QLineEdit*>("payslipCompany")->setText(QStringLiteral("合成公司"));
        panel->findChild<QLineEdit*>("payslipDisplayName")->setText(QStringLiteral("合成人事"));
        panel->findChild<QDateEdit*>("payslipMonth")->setDate(QDate(2026,10,1));
        grid->setCurrentCell(0,2);
    }
    bool dialogObserved=false;
    QTimer driver;driver.setInterval(20);
    if(state=="confirmation"||state=="task") {
        QObject::connect(&driver,&QTimer::timeout,panel,[&]{
            auto* box=panel->findChild<QMessageBox*>("payslipSendConfirmation");
            if(!box||!box->isVisible())return;driver.stop();dialogObserved=true;
            if(state=="confirmation"){observe(box);box->button(QMessageBox::No)->click();}
            else box->button(QMessageBox::Yes)->click();
        });driver.start();panel->findChild<QPushButton*>("payslipSend")->click();
        if(!Until([&]{return dialogObserved&&(state!="task"||service.actions.value("submit")==1);}))return finish("confirmation not observed");
        if(state=="task") {
            panel->findChild<QPushButton*>("payslipTaskDetails")->setChecked(true);
            auto* table=panel->findChild<QTableWidget*>("payslipTaskTable");
            if(table->rowCount()!=2||!(table->item(0,0)->flags()&Qt::ItemIsUserCheckable)
               ||(table->item(1,0)->flags()&Qt::ItemIsUserCheckable))return finish("failed/unknown selection differs");
            panel->findChild<QPushButton*>("payslipTaskPause")->click();
            tabs->setCurrentIndex(1);QCoreApplication::processEvents();tabs->setCurrentIndex(2);
            if(!Until([&]{return panel->isVisible();})||table->rowCount()!=2||service.actions.value("submit")!=1)
                return finish("tab round trip changed original task");
            result["taskTabRoundTrip"]=true;
            QCoreApplication::processEvents();
        }
    } else if(state=="preview") {
        panel->findChild<QPushButton*>("payslipPreview")->click();
        if(!Until([&]{auto* view=panel->findChild<QDialog*>("payslipPreviewDialog");return view&&view->isVisible();}))return finish("preview absent");
        target=panel->findChild<QDialog*>("payslipPreviewDialog");
    } else if(state=="sender") {
        panel->findChild<QPushButton*>("payslipSenderSettings")->click();
        if(!Until([&]{auto* box=panel->findChild<QMessageBox*>("payslipSenderDialog");return box&&box->isVisible();}))return finish("sender explanation absent");
        target=panel->findChild<QMessageBox*>("payslipSenderDialog");
    }
    // The loaded frame reviews the mail editor after a normal bottom scroll;
    // it does not render off-viewport controls into a synthetic panel image.
    if(state=="loaded"||state=="task") {
        QTest::qWait(200); // Let the expanded table finish its queued layout first.
        for(auto* ancestor=panel->parentWidget();ancestor;ancestor=ancestor->parentWidget()) {
            if(auto* scroll=qobject_cast<QScrollArea*>(ancestor)) {
                scroll->verticalScrollBar()->setValue(scroll->verticalScrollBar()->maximum());
                QCoreApplication::processEvents();
            }
        }
    }
    QTest::qWait(200);if(measured.isEmpty())observe(target);
    if(capture&&!imageWritten)return finish("explicit PNG save failed");
    if(state!="task"&&service.actions.value("submit")!=0)return finish("unexpected private submission");
    result["capture"]=measured;result["captured"]=capture&&imageWritten;
    result["mainWindow"]=Measure(&window);result["panel"]=Measure(panel);
    result["sendEnabled"]=panel->findChild<QPushButton*>("payslipSend")->isEnabled();
    result["localStatusText"]=panel->findChild<QLabel*>("payslipStatus")->text();
    auto* month=panel->findChild<QDateEdit*>("payslipMonth");auto* subject=panel->findChild<QLineEdit*>("payslipSubject");
    result["mailHeading"]=QJsonObject{{"sameRow",qAbs(month->geometry().center().y()-subject->geometry().center().y())<=1},
        {"monthWidth",month->width()},{"subjectWidth",subject->width()}};
    QJsonObject viewports;
    for(auto* ancestor=panel->parentWidget();ancestor;ancestor=ancestor->parentWidget())if(auto* scroll=qobject_cast<QScrollArea*>(ancestor)) {
        auto* bar=scroll->verticalScrollBar();viewports[scroll->objectName()]=QJsonObject{{"verticalValue",bar->value()},{"verticalMaximum",bar->maximum()},{"viewport",Rect(scroll->viewport()->rect())}};
    }
    result["viewports"]=viewports;
    QJsonObject controls;
    for(const auto& name:QStringList{"payslipDisplayName","payslipCompany","payslipMonth","payslipSubject","payslipBody","payslipSend","payslipCancel","payslipTaskTable","payslipTaskQuery","payslipTaskOriginal","payslipTaskRetry"}) {
        if(auto* control=panel->findChild<QWidget*>(name)) {
            QRect visible(control->mapToGlobal(QPoint()),control->size());
            for(auto* parent=control->parentWidget();parent;parent=parent->parentWidget())visible=visible.intersected(QRect(parent->mapToGlobal(QPoint()),parent->size()));
            controls[name]=QJsonObject{{"visible",control->isVisible()},{"globalBounds",Rect(QRect(control->mapToGlobal(QPoint()),control->size()))},{"clippedVisibleBounds",Rect(visible)},{"actualVisibleRegion",Rect(control->visibleRegion().boundingRect())}};
        }
    }
    result["controls"]=controls;
    auto* taskTable=panel->findChild<QTableWidget*>("payslipTaskTable");
    if(taskTable->rowCount()) {
        const QRect last=taskTable->visualRect(taskTable->model()->index(taskTable->rowCount()-1,2));
        result["lastTaskRow"]=QJsonObject{{"viewportRect",Rect(last)},{"viewportVisibleRegion",Rect(taskTable->viewport()->visibleRegion().boundingRect())},
            {"fullyVisible",taskTable->viewport()->visibleRegion().contains(last)}};
    }
    result["privateServiceActions"]=QJsonObject::fromVariantMap([&]{QVariantMap map;for(auto it=service.actions.begin();it!=service.actions.end();++it)map[it.key()]=it.value();return map;}());
    result["networkCalls"]=0;result["realSmtp"]=false;
    if(auto* screen=QGuiApplication::primaryScreen())result["screen"]=QJsonObject{{"available",Rect(screen->availableGeometry())},{"geometry",Rect(screen->geometry())},{"logicalDpi",screen->logicalDotsPerInch()},{"physicalDpi",screen->physicalDotsPerInch()},{"dpr",screen->devicePixelRatio()}};
    result["passed"]=true;code=0;
    if(auto* dialog=qobject_cast<QDialog*>(target.data()))dialog->reject();
    window.hide();return finish({});
}
