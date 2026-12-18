// Exercise the real Qt controls, Windows operation lock and E's multi-process broker.
// This executable also serves as a deterministic stdout fixture for the stage child.
#include "updateclient.h"
#include "desktopdeltaui.h"
#include "winupdatelifecycle.h"
#include <QAccessible>
#include <QApplication>
#include <QClipboard>
#include <QCloseEvent>
#include <QElapsedTimer>
#include <QLabel>
#include <QMainWindow>
#include <QMessageBox>
#include <QProcess>
#include <QPushButton>
#include <QTemporaryDir>
#include <QSharedPointer>
#include <QThread>
#include <cstdio>
#include <cstdlib>
namespace {
void require(bool ok,const char* why){if(!ok){std::fprintf(stderr,"%s\n",why);std::exit(2);}}
void put(const QString& path,const QByteArray& b){
    QDir().mkpath(QFileInfo(path).absolutePath());QSaveFile f(path);
    require(f.open(QIODevice::WriteOnly)&&f.write(b)==b.size()&&f.commit(),"fixture write");
}
QByteArray get(const QString& path){QFile f(path);return f.open(QIODevice::ReadOnly)?f.readAll():QByteArray();}
const QString sha(64,'a');
void marker(const QString& root,QString digest=sha){
    put(root+"/state/staged-ready.json",QStringLiteral("{\"schemaVersion\":1,\"product\":\"caishui-expert\",\"channel\":\"test\",\"version\":\"2.0.0.1127\",\"releaseId\":\"r2\",\"sequence\":9007199254740993,\"manifestSha256\":\"%1\",\"intent\":\"deferred\"}").arg(digest).toUtf8());
}
QString fixture(const QString& root){
    const QString program=root+"/versions/r1/program";QDir().mkpath(program);
    const auto self=QCoreApplication::applicationFilePath();
    const auto exe=program+"/caishui-ui-shell.exe";
    require(QFile::copy(self,exe)&&QFile::copy(self,root+QStringLiteral("/税参谋2.0.exe")),"copy fixture executables");
    put(root+"/update-config.json","{}");marker(root);return exe;
}
int stage(const QString& root){
    if(get(root+"/mode")=="wire"){
        QProcess rust;
        QProcessEnvironment env=QProcessEnvironment::systemEnvironment();env.insert("SYY_DELTA_QT_FIXTURE_ROOT",root);
        rust.setProcessEnvironment(env);rust.setProcessChannelMode(QProcess::ForwardedChannels);
        rust.start(env.value("SYY_DELTA_RUST_TEST"),QStringList()<<"--exact"<<"source::desktopdelta::tests::staged_from_signed_http_reuses_active_and_cache_refreshes_url_and_rechecks_identity"<<"--nocapture");
        return rust.waitForFinished(30000)?rust.exitCode():3;
    }
    if(get(root+"/mode")=="error"){std::puts("{\"status\":\"error\",\"reason\":\"network\"}");return 1;}
    std::puts("{\"status\":\"downloading\",\"doneBytes\":32,\"totalBytes\":64,\"bytesPerSecond\":2048}");std::fflush(stdout);
    QThread::msleep(300);
    std::printf("{\"status\":\"ready\",\"manifestSha256\":\"%s\"}\n{\"status\":\"staged\"}\n",sha.toLatin1().constData());return 0;
}
class Window:public QMainWindow{
public:bool veto=false;
protected:void closeEvent(QCloseEvent* e) override{if(veto)e->ignore();else QMainWindow::closeEvent(e);}
};
// Exercise the same nested application loop and quit policy as a signed-in workspace.
int recheckAccountWindow(Window& window, const QString& root, const QString& mode) {
    qApp->setQuitOnLastWindowClosed(false);
    UpdateClient client(&window, UpdateClient::Lifetime::AccountWorkspace);
    auto* check = window.findChild<QPushButton*>("checkForUpdates");
    auto* status = window.findChild<QLabel*>("programUpdateStatus");
    require(check && status, "update controls missing");
    QEventLoop session;
    QObject::connect(qApp, &QApplication::lastWindowClosed, &session, &QEventLoop::quit);
    const auto pid = QCoreApplication::applicationPid();
    const QByteArray initialMarker = get(root + "/state/staged-ready.json");
    int offers = 0;
    bool completed = false;
    QTimer observer;
    QObject::connect(&observer, &QTimer::timeout, [&] {
        auto* box = window.findChild<QMessageBox*>("desktopDeltaChoice");
        if (!box || !box->isVisible()) return;
        ++offers;
        require(QCoreApplication::applicationPid() == pid && window.isVisible(), "workspace disappeared");
        require(get(root + "/state/staged-ready.json") == initialMarker, "deferred state changed");
        QAbstractButton* later = nullptr;
        for (auto* item : box->buttons()) {
            if (item->text() == QStringLiteral("稍后")) later = item;
        }
        require(later && box->defaultButton() == later, "unexpected default choice");
        later->click();
        require(!box->isVisible() && !qApp->activeModalWidget(), "deferred prompt still visible");
        require(status->text().contains(QStringLiteral("再次选择")), "missing recheck guidance");
        require(check->isEnabled(), "check button still disabled");
        if (offers == 5) {
            completed = true;
            session.quit();
            return;
        }
        // The first manual check follows the automatic offer. Later cycles include
        // a new input immediately after the prior prompt has been dismissed.
        if (mode == "recheck-immediate" && offers > 1)
            check->click();
        else {
            QTimer::singleShot(offers == 1 ? 2800 : 50, check, [check] {
                auto* control = QAccessible::queryAccessibleInterface(check);
                auto* actions = control ? control->actionInterface() : nullptr;
                require(actions && control->text(QAccessible::Name) == QStringLiteral("检查程序更新"),
                        "check action not accessible");
                actions->doAction(QAccessibleActionInterface::pressAction());
            });
        }
    });
    observer.start(15);
    QTimer::singleShot(13000, &session, &QEventLoop::quit);
    session.exec();
    std::fprintf(stderr, "recheck offers=%d visible=%d status=%s\n", offers, window.isVisible(),
                 status->text().toUtf8().constData());
    require(completed && offers == 5 && window.isVisible(), "manual recheck lost its prompt or workspace");
    require(!QFile::exists(root + "/restart-called"), "Later started a new process");
    return 0;
}
int child(const QString& mode,const QString& root){
    Window window;window.setProperty("desktopActivationRoot",true);window.veto=(mode=="veto" || mode=="remind");
    window.resize(760,240);window.show();WinUpdateLifecycle::Install(root);
    ApplicationUpdateLock lock;require(lock.Acquire(root),"shared running lock");
    if(mode.startsWith("recheck-"))return recheckAccountWindow(window,root,mode);
    if(mode=="peer" || mode=="peer-swap-worker"){
        put(root+"/peer-ready","ready");
        QTimer voter;QObject::connect(&voter,&QTimer::timeout,[&]{
            for(QWidget* w:qApp->topLevelWidgets())if(auto* box=qobject_cast<QMessageBox*>(w))
                if(box->isVisible() && box->standardButtons().testFlag(QMessageBox::No)){
                    if(mode=="peer-swap-worker")marker(root,QString(64,'b'));
                    box->button(QMessageBox::No)->click();
                }
        });voter.start(25);
        QTimer::singleShot(14000,qApp,&QCoreApplication::quit);return qApp->exec();
    }
    UpdateClient client(&window);
    auto* check=window.findChild<QPushButton*>("checkForUpdates");auto* label=window.findChild<QLabel*>("programUpdateStatus");
    const QString evidence=QString::fromLocal8Bit(qgetenv("SYY_DELTA_UI_EVIDENCE"));
    QList<QString> seen;int choices=0;bool finished=false,progress=false;
    QTimer tick;QObject::connect(&tick,&QTimer::timeout,[&]{
        const auto msg=label->text();if(!seen.contains(msg))seen<<msg;
        progress|=msg.contains("50%")&&msg.contains("2.0 KiB/s");
        if(mode=="wire" && !msg.contains(" 0%") && msg.contains("%") && msg.contains("/ 0.25 MiB") && !msg.contains("0.0 KiB/s"))progress=true;
        if(mode=="wire" && progress && !evidence.isEmpty() && !QFile::exists(evidence+"/download.png"))
            require(window.grab().save(evidence+"/download.png"),"progress screenshot");
        auto* box=window.findChild<QMessageBox*>("desktopDeltaChoice");
        if(box&&box->isVisible()){
            require(box->buttons().size()==2,"choice button count");
            if(mode=="wire" && !evidence.isEmpty())require(box->grab().save(evidence+"/choice.png"),"choice screenshot");
            ++choices;const QString action=(mode=="later" || mode=="session-end" || mode=="wire") || (mode=="remind"&&choices==1)?QStringLiteral("稍后"):QStringLiteral("立即重启");
            if(mode=="changed")marker(root,QString(64,'b'));
            for(auto* b:box->buttons())if(b->text()==action){b->click();break;}
            if(mode=="remind" && choices==1){QTimer::singleShot(150,check,&QPushButton::click);return;}
        }
        const bool error=(mode=="error" && msg.contains(QStringLiteral("网络中断")));
        if(mode=="session-end" && choices==1) {
            // Exercise only this disposable window's Windows end-session messages.
            HWND hwnd=reinterpret_cast<HWND>(window.winId());
            SendMessageW(hwnd,WM_QUERYENDSESSION,0,ENDSESSION_LOGOFF);
            SendMessageW(hwnd,WM_ENDSESSION,FALSE,ENDSESSION_LOGOFF);
            finished=true;QCoreApplication::quit();
        }
        if(error || ((mode=="later"||mode=="wire")&&choices==1) || (mode=="changed"&&msg.contains(QStringLiteral("状态已变更")))
            || ((mode=="peer-no"||mode=="peer-swap"||mode=="veto"||mode=="remind")&&label->text().contains(QStringLiteral("已取消重启")))){
            finished=true;QCoreApplication::quit();
        }
    });tick.start(15);QTimer::singleShot(30,check,&QPushButton::click);QTimer::singleShot(9000,qApp,&QCoreApplication::quit);
    const int status=qApp->exec();
    if(mode=="accept")require(!window.isVisible(),"accepted window should close");
    else require(finished,"UI timed out");
    if(mode!="error")require(progress,"real controls missed speed or percentage");
    put(root+"/observed-"+mode,QStringList(seen).join("\n").toUtf8());
    return status;
}
}
int main(int argc,char** argv){
    QApplication app(argc,argv);auto args=app.arguments();
    if(args.value(1)=="copy-only"){
        require(app.platformName()=="offscreen","private clipboard required");
        for(const auto& version:{QString("2.0.0.1218"),QString("2.1.3.4567")}){
            app.setApplicationVersion(version);
            QMainWindow window;
            UpdateClient client(&window);
            auto* copy=window.findChild<QPushButton*>("copyVersionInformation");
            require(copy!=nullptr,"copy action missing");
            app.clipboard()->setText("private probe");
            copy->click();
            require(app.clipboard()->text()==version,"expected only the current version");
            require(copy->toolTip()==QStringLiteral("复制当前版本号"),"incorrect copy tooltip");
        }
        std::fprintf(stderr,"PASS copy-only\n");
        return 0;
    }
    if(args.size()>1){
        const auto mode=args[1];const auto root=DesktopDelta::ManagedRoot(app.applicationDirPath());require(!root.isEmpty(),"managed root recognition");
        if(mode=="stage")return stage(root);
        if(mode=="restart-ready"){put(root+"/restart-called",args.value(2).toUtf8());return 0;}
        return child(mode,root);
    }
    QStringList cases={"recheck-delayed","recheck-immediate","later","session-end","error","veto","changed","remind","peer-no","peer-swap","accept"};
    if(!qgetenv("SYY_DELTA_RUST_TEST").isEmpty())cases<<"wire";
    for(const QString& mode:cases){
        std::fprintf(stderr,"RUN %s\n",mode.toLatin1().constData());
        QTemporaryDir tmp;require(tmp.isValid(),"temp root");const auto root=tmp.path();const auto exe=fixture(root);
        require(DesktopDelta::ManagedRoot(root)==QDir(root).canonicalPath(),"bootstrap root");
        auto peer=QSharedPointer<QProcess>::create();
        if(mode=="peer-no" || mode=="peer-swap"){
            peer->start(exe,QStringList()<<(mode=="peer-no"?"peer":"peer-swap-worker"));
            QElapsedTimer t;t.start();while(!QFile::exists(root+"/peer-ready") && t.elapsed()<4000)QThread::msleep(25);
            require(QFile::exists(root+"/peer-ready"),"peer registration");
        }
        if(mode=="error")put(root+"/mode","error");
        if(mode=="wire"){
            require(QFile::remove(root+"/state/staged-ready.json"),"clear fixture marker");
            put(root+"/d-test-only-root","desktopdelta fixture");put(root+"/mode","wire");
        }
        if(mode=="remind")put(root+"/remind","1");
        QProcess process;process.setProcessChannelMode(QProcess::ForwardedChannels);
        process.start(exe,QStringList()<<mode);
        require(process.waitForFinished(16000) && process.exitCode()==0,"UI child failed");
        if(peer->state()!=QProcess::NotRunning){peer->kill();peer->waitForFinished(3000);}
        const auto raw=get(root+"/state/staged-ready.json");if(mode!="wire")require(raw.contains("9007199254740993"),"lost integer precision");
        if(mode=="accept"){
            QElapsedTimer t;t.start();while(!QFile::exists(root+"/restart-called")&&t.elapsed()<3000)QThread::msleep(25);
            require(get(root+"/restart-called")==sha.toUtf8() && raw.contains("restart-now"),"restart handoff");
        }else{
            require(!QFile::exists(root+"/restart-called")&&raw.contains("deferred"),"unexpected restart");
            if(mode=="changed"||mode=="peer-swap")require(raw.contains(QByteArray(64,'b')),"replaced newer marker");
        }
        if(mode=="wire")std::printf("%s\n",get(root+"/observed-wire").constData());
        std::printf("PASS %s\n",mode.toLatin1().constData());
    }
}
