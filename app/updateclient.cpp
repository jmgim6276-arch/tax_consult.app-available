#include "pdfhelperpaths.h"
#include "updateclient.h"
#include "desktopdeltaui.h"
#include "winupdatelifecycle.h"
#include <QPointer>
#include "manualupdatefetch.h"
#include "automaticupdate.h"
#include "bridgeupdate.h"
#include <QSaveFile>
#include <QSettings>
#include <QDateTime>
#include <QUuid>
#include <QSharedPointer>
#include "caishui-version.h"
#include "displaydiagnostics.h"
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QMainWindow>
#include <QProcess>
#include <QPushButton>
#include <QStatusBar>
#include <QTimer>
#include <QMessageBox>
#include <QApplication>
#include <QClipboard>
#include <QScreen>
#include <QWindow>
#include <QSysInfo>
#include <QPainter>
#include <QFontMetrics>
#ifdef Q_OS_WIN
#include <windows.h>
#endif

namespace {
QString DisplayVersion(const QString& version) { return version.section('.', 0, 1); }
class UpdateStatusLabel : public QLabel {
public:
    explicit UpdateStatusLabel(QWidget* parent):QLabel(parent){setTextFormat(Qt::PlainText);}
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);painter.setFont(font());painter.setPen(palette().color(foregroundRole()));
        painter.drawText(contentsRect(),Qt::AlignLeft|Qt::AlignVCenter,
            fontMetrics().elidedText(text(),Qt::ElideRight,contentsRect().width()));
    }
    bool event(QEvent* event) override {
        if(event->type()==QEvent::ToolTip)setToolTip(text());
        return QLabel::event(event);
    }
};
}

QString UpdateClient::ManagedRoot()
{
    return DesktopDelta::ManagedRoot(QCoreApplication::applicationDirPath());
}

UpdateClient::UpdateClient(QMainWindow* window, Lifetime lifetime)
    : QObject(window), m_root(ManagedRoot()), m_process(new QProcess(this)),
      m_label(new UpdateStatusLabel(window)), m_button(new QPushButton(QStringLiteral("检查更新"), window)),m_window(window)
{
    window->setWindowTitle(QStringLiteral("税参谋2.0"));
    m_label->setText(QStringLiteral("当前版本 ") + DisplayVersion(QCoreApplication::applicationVersion()));
    m_label->setMinimumWidth(0);m_label->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Preferred);
    m_label->setObjectName("programUpdateStatus");
    m_button->setObjectName("checkForUpdates");m_button->setAccessibleName(QStringLiteral("检查程序更新"));
    window->statusBar()->addWidget(m_label, 1);
    window->statusBar()->addPermanentWidget(m_button);
    auto* copyVersion=new QPushButton(QStringLiteral("复制版本信息"),window);
    copyVersion->setObjectName("copyVersionInformation");
    copyVersion->setToolTip(QStringLiteral("复制版本和只读显示诊断，便于向客服反馈；不含账号或财务资料"));
    window->statusBar()->addPermanentWidget(copyVersion);
    connect(copyVersion,&QPushButton::clicked,this,[this,window] {
        auto* screen=window->windowHandle() ? window->windowHandle()->screen() : QApplication::primaryScreen();
        const QRect available=screen ? screen->availableGeometry() : QRect();
        QString information=QStringLiteral("税参谋2.0（诊断构建 %1）\nWindows内核 %2\n可用工作区 %3×%4\n窗口 %5×%6\n显示倍率 %7；逻辑DPI %8")
            .arg(QCoreApplication::applicationVersion(),QSysInfo::kernelVersion()).arg(available.width()).arg(available.height())
            .arg(window->width()).arg(window->height()).arg(screen ? screen->devicePixelRatio() : 1)
            .arg(screen ? screen->logicalDotsPerInch() : 96);
        information+=QStringLiteral("\n只读显示诊断：\n")+QString::fromUtf8(QJsonDocument(DisplayDiagnostics::Snapshot(window)).toJson());
        QApplication::clipboard()->setText(information);
        m_label->setText(QStringLiteral("版本和显示信息已复制，可粘贴给客服；未包含账号或财务资料。"));
    });
    connect(m_button, &QPushButton::clicked, this, [this]() { if(m_root.isEmpty())CheckManual();else Check(); });
    connect(m_process, &QProcess::readyReadStandardOutput, this, [this]() { ReadProgress(); });
    connect(m_process, static_cast<void(QProcess::*)(int, QProcess::ExitStatus)>(&QProcess::finished),
            this, [this](int code, QProcess::ExitStatus status) {
        ReadProgress();
        m_button->setEnabled(true);
        if (code != 0 || status != QProcess::NormalExit) {
            m_label->setText(DesktopDelta::Failure(m_failureReason));
        } else if (m_status == "staged" && !m_backgroundCheck && !m_candidateDigest.isEmpty()) {
            OfferRestart(m_candidateDigest);
        } else if (m_status == "staged") {
            m_label->setText(QStringLiteral("新版已下载，关闭软件后再次打开即可生效。"));
        } else if (m_status == "restart-pending") {
            m_label->setText(QStringLiteral("另一个窗口正在确认重启，请稍候。"));
        } else if (m_status == "full-required") {
            m_label->setText(QStringLiteral("正在核对新版安装包，您可以继续使用。"));
            if (!m_backgroundCheck) CheckBridge();
        } else if (m_status == "no-release") {
            m_label->setText(QStringLiteral("此渠道暂无已发布版本，可继续使用当前版本。"));
        } else if (m_status == "current") {
            m_label->setText(QStringLiteral("已是当前发布版本 ") + DisplayVersion(QCoreApplication::applicationVersion()));
        } else {
            m_label->setText(DesktopDelta::Failure(m_failureReason));
        }
    });
    connect(m_process, &QProcess::errorOccurred, this, [this](QProcess::ProcessError) {
        m_button->setEnabled(true);
        m_label->setText(QStringLiteral("更新服务暂不可用，可继续使用。"));
    });
    connect(qApp, &QGuiApplication::commitDataRequest, this, [this] { m_sessionEnding = true; });
    if (lifetime == Lifetime::Application)
        connect(qApp,&QCoreApplication::aboutToQuit,this,&UpdateClient::ApplyOnNormalExit);
    if (!m_root.isEmpty()) {
        QFile state(QDir(m_root).filePath("state/current.json"));
        if (state.open(QIODevice::ReadOnly)) {
            const QString notice = QJsonDocument::fromJson(state.readAll()).object().value("notice").toString();
            if (notice.contains("retained") || notice.contains("recovered") || notice == "rolled back")
                m_label->setText(QStringLiteral("上次更新未完成，已恢复可用版本 ") + DisplayVersion(QCoreApplication::applicationVersion()));
        }
        QTimer* timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, [this]() { Check(true); });
        // Spread repeat checks across devices. Server-side jitter and rollout
        // assignment will be integrated with the account service in phase B.
        timer->start(6 * 60 * 60 * 1000 + (QCoreApplication::applicationPid() % 600) * 1000);
    } else {
        QTimer::singleShot(2500,this,[this] { CheckManual(true); });
        auto* timer=new QTimer(this);connect(timer,&QTimer::timeout,this,[this]{CheckManual(true);});
        timer->start(6*60*60*1000);
    }
}

UpdateClient::~UpdateClient()
{
    // A logout may keep this process alive. Release its pending helper for the next login.
    if (!m_pendingRequest.isEmpty()) {
        QSaveFile cancel(m_pendingRequest + ".cancel");
        if (cancel.open(QIODevice::WriteOnly) && cancel.write("cancel") == 6) cancel.commit();
    }
    if(m_bridge && m_bridge->state()!=QProcess::NotRunning){
        m_bridge->kill();m_bridge->waitForFinished(5000);
    }
    if(m_fetch){m_fetch->Cancel();m_fetch->wait();}
    if(m_download){m_download->Cancel();m_download->wait();}
    if (m_process->state() != QProcess::NotRunning) {
        m_process->kill();
        m_process->waitForFinished(5000);
    }
}

void UpdateClient::CheckManual(bool automatic)
{
    if(!DesktopDelta::VersionedRoot(QCoreApplication::applicationDirPath()).isEmpty()){
        m_label->setText(QStringLiteral("此安装的更新配置不完整，请先修复安装。"));return;
    }
    if(m_fetch||m_download||!m_readyRequest.isEmpty())return;
    m_available=ManualUpdates::Release();
    m_button->setText(QStringLiteral("检查更新"));
    if(auto* existing=m_window->findChild<QMessageBox*>("programUpdateDialog"))existing->close();
    QFile configuration(QCoreApplication::applicationDirPath()+"/desktop-update.json");
    if(!configuration.open(QIODevice::ReadOnly)||configuration.size()>65536){
        if(automatic)return;
        m_label->setText(QStringLiteral("当前版本 %1 · 更新渠道尚未配置，请联系发布方获取新版。").arg(DisplayVersion(QCoreApplication::applicationVersion())));return;
    }
    const auto config=QJsonDocument::fromJson(configuration.readAll()).object();
    const QUrl feed(config.value("feedUrl").toString());const QString channel=config.value("channel").toString();
    if(config.value("schemaVersion").toInt()!=1 || config.value("product").toString()!="caishui-expert" ||
       !ManualUpdates::Https(feed)||channel!=QString::fromLatin1(CAISHUI_CHANNEL)){
        if(automatic)return;
        m_label->setText(QStringLiteral("当前版本 %1 · 更新渠道尚未配置或配置无效，请联系发布方。").arg(DisplayVersion(QCoreApplication::applicationVersion())));return;
    }
    m_button->setEnabled(false);m_label->setText(QStringLiteral("正在检查程序更新，可继续使用…"));
    auto* request=new ManualUpdateFetch(feed,this);m_fetch=request;
    connect(request,&QThread::finished,this,[this,request,feed,channel] {
        m_fetch=nullptr;m_button->setEnabled(true);
        const auto result=ManualUpdates::Evaluate(request->succeeded,request->statusCode,request->bytes,
            feed,channel,QCoreApplication::applicationVersion(),&m_available);
        if(result==ManualUpdates::CheckResult::Unavailable)
            m_label->setText(QStringLiteral("暂时无法获取有效的更新信息，可继续使用；稍后重试。"));
        else if(result==ManualUpdates::CheckResult::NoRelease)
            m_label->setText(QStringLiteral("此渠道暂无已发布版本，可继续使用当前版本 %1。").arg(DisplayVersion(QCoreApplication::applicationVersion())));
        else if(result==ManualUpdates::CheckResult::Available){
            DownloadAutomaticRelease(feed,channel);
        }else m_label->setText(QStringLiteral("当前版本 %1；此渠道暂无更高版本。").arg(DisplayVersion(QCoreApplication::applicationVersion())));
        request->deleteLater();
    });
    request->start();
}

void UpdateClient::DownloadAutomaticRelease(const QUrl& feed,const QString& channel)
{
    const QString cache=AutomaticUpdate::Cache();if(cache.isEmpty())return;
    QSettings state(cache+"/status.ini",QSettings::IniFormat);
    if(state.value("failedHash").toString()==m_available.sha256 &&
       QDateTime::currentSecsSinceEpoch()-state.value("failedAt").toLongLong()<24*60*60) {
        m_label->setText(QStringLiteral("上次更新未完成，旧版仍可使用，稍后自动重试。"));return;
    }
    const auto release=m_available;const QString file=cache+"/"+release.sha256+".exe";
    m_readyRequest.clear();m_button->setEnabled(false);
    m_label->setText(QStringLiteral("正在后台下载新版，可继续使用；正常退出后自动更新。"));
    auto* download=new ManualUpdateFetch(release.download,this);m_download=download;
    download->SetDownload(file,release.bytes,release.sha256,release.version);
    connect(download,&QThread::finished,this,[this,download,release,file,cache,feed,channel] {
        m_download=nullptr;m_button->setEnabled(true);
        if(download->succeeded) {
            QJsonObject published{{"schemaVersion",1},{"product","caishui-expert"},{"channel",channel},
                {"version",release.version},{"notes",release.notes},{"downloadUrl",release.download.toString()},
                {"bytes",double(release.bytes)},{"sha256",release.sha256},{"sourceCommit",release.source}};
            QSaveFile request(cache+"/"+QUuid::createUuid().toString().mid(1,36)+".json");
            const QByteArray bytes=QJsonDocument(QJsonObject{{"feed",feed.toString()},{"channel",channel},{"release",published}}).toJson();
            if(request.open(QIODevice::WriteOnly)&&request.write(bytes)==bytes.size()&&request.commit()) {
                const QString program=QCoreApplication::applicationDirPath();QDir root(program);root.cdUp();
                if(QProcess::startDetached(program+"/automatic-update.exe",{"--apply",QString::number(QCoreApplication::applicationPid()),
                    request.fileName(),root.absolutePath()},program)) {
                    m_pendingRequest = request.fileName();
                    m_button->setEnabled(false);const QString pending=m_pendingRequest;
                    auto* poll=new QTimer(this);auto elapsed=QSharedPointer<QElapsedTimer>::create();elapsed->start();
                    connect(poll,&QTimer::timeout,this,[this,poll,elapsed,pending] {
                        if(QFileInfo::exists(pending+".ready")) {
                            m_readyRequest=pending;m_label->setText(QStringLiteral("新版已准备好，将在正常退出后自动安装并重新打开。"));
                        } else if(elapsed->elapsed()<10000)return;
                        else {
                            QSaveFile cancel(pending+".cancel");
                            if(cancel.open(QIODevice::WriteOnly)&&cancel.write("cancel")==6)cancel.commit();
                            m_label->setText(QStringLiteral("自动安装服务未准备好，旧版仍可正常使用。"));
                        }
                        m_button->setEnabled(true);poll->stop();poll->deleteLater();
                    });
                    poll->start(200);
                } else m_label->setText(QStringLiteral("自动安装服务未能启动，旧版仍可正常使用。"));
            } else m_label->setText(QStringLiteral("新版暂未准备完成，可继续使用，稍后自动重试。"));
        } else m_label->setText(QStringLiteral("新版下载或校验未完成，可继续使用，稍后自动重试。"));
        download->deleteLater();
    });
    download->start();
}

void UpdateClient::ApplyOnNormalExit()
{
    if(m_sessionEnding || qApp->isSavingSession())return;
    const QString staged=m_root.isEmpty()?QString():BridgeUpdate::staged(m_root);
    if (!staged.isEmpty()) {
        QProcess::startDetached(QCoreApplication::applicationFilePath(),
                {"--bridge-apply",staged,QString::number(QCoreApplication::applicationPid())},
                QCoreApplication::applicationDirPath());
        return;
    }
    if(m_readyRequest.isEmpty())return;
    QSaveFile consent(m_readyRequest+".exit");
    if(consent.open(QIODevice::WriteOnly) && consent.write("normal-exit")==11 && consent.commit()) {
        m_pendingRequest.clear();
        m_readyRequest.clear();
    }
}

void UpdateClient::CheckBridge()
{
    if(m_bridge || m_restartChoice)return;
    m_bridge = new QProcess(this);
    m_button->setEnabled(false);
    const auto reset = [this] {
        m_bridge->deleteLater();
        m_bridge=nullptr;
        m_button->setEnabled(true);
    };
    connect(m_bridge,&QProcess::errorOccurred,this,[this,reset](QProcess::ProcessError error) {
        if(error==QProcess::FailedToStart){
            reset();
            m_label->setText(QStringLiteral("无法检查完整更新，可稍后重试。"));
        }
    });
    connect(m_bridge,static_cast<void(QProcess::*)(int,QProcess::ExitStatus)>(&QProcess::finished),this,
            [this,reset](int code,QProcess::ExitStatus status) {
        const auto digest=QString::fromLatin1(m_bridge->readAllStandardOutput().trimmed());
        reset();
        if(status!=QProcess::NormalExit || (code!=0 && code!=1 && code!=2)){
            m_label->setText(QStringLiteral("完整更新未能确认，可继续使用，稍后重试。"));
            return;
        }
        if(code || !DesktopDelta::ValidDigest(digest))return;
        m_label->setText(QStringLiteral("新版已下载，正常退出后将自动安装。"));
        auto* box=new QMessageBox(QMessageBox::Information,QStringLiteral("税参谋2.0 更新"),
            QStringLiteral("新版已准备好。请先保存工作并关闭其他税参谋窗口。"),QMessageBox::NoButton,m_window);
        box->setObjectName("desktopBridgeChoice");
        m_restartChoice=box;
        auto* now=box->addButton(QStringLiteral("立即升级"),QMessageBox::AcceptRole);
        auto* later=box->addButton(QStringLiteral("稍后退出时升级"),QMessageBox::RejectRole);
        box->setDefaultButton(later);box->setEscapeButton(later);
        connect(box,&QDialog::finished,this,[this,box,now] {
            const bool restart=box->clickedButton()==now;
            m_restartChoice.clear();
            box->deleteLater();
            if(restart && !m_sessionEnding && !qApp->isSavingSession())QTimer::singleShot(0,m_window,&QWidget::close);
        });
        box->open();
    });
    m_bridge->start(QCoreApplication::applicationFilePath(), {"--bridge-check"});
}

void UpdateClient::Check(bool background)
{
    if (m_root.isEmpty() || m_bridge || m_process->state() != QProcess::NotRunning) return;
    if (m_restartChoice) return;
    m_backgroundCheck = background;
    m_candidateDigest.clear(); m_failureReason.clear();
    m_output.clear(); m_status.clear(); m_button->setEnabled(false);
    m_label->setText(QStringLiteral("正在检查并准备更新，可继续分析和导出报告…"));
    m_process->setWorkingDirectory(m_root);
    m_process->start(DesktopDelta::Launcher(m_root), QStringList() << "stage");
}

void UpdateClient::ReadProgress()
{
    m_output += m_process->readAllStandardOutput();
    m_process->readAllStandardError(); // Do not expose endpoint or file paths in the customer UI.
    int newline = -1;
    while ((newline = m_output.indexOf('\n')) >= 0) {
        const QJsonObject message = QJsonDocument::fromJson(m_output.left(newline)).object();
        m_output.remove(0, newline + 1);
        if (!message.value("status").isString()) continue;
        m_status = message.value("status").toString();
        if (m_status == "retrying")
            m_label->setText(QStringLiteral("更新服务器繁忙，将在 %1 秒后重试。").arg(message.value("retryAfter").toInt()));
        if (m_status == "ready" && DesktopDelta::ValidDigest(message.value("manifestSha256").toString()))
            m_candidateDigest = message.value("manifestSha256").toString();
        if (m_status == "error") m_failureReason = message.value("reason").toString();
        if (m_status == "downloading" && message.contains("doneBytes"))
            m_label->setText(DesktopDelta::Progress(message));
        else if (m_status == "downloading")
            m_label->setText(QStringLiteral("正在准备更新（%1/%2），可继续使用…")
                             .arg(message.value("done").toInt()).arg(message.value("total").toInt()));
    }
    if (m_output.size() > 16384) m_output.clear();
}

void UpdateClient::OfferRestart(const QString& digest)
{
    if (qApp->isSavingSession() || !m_window->isVisible()) return;
    const QString root=m_root;
    // One offer per installation, so a second update prompt cannot block the peer save vote.
    auto choice=QSharedPointer<DesktopDelta::FileLease>::create();
    if (choice->Acquire(QDir(root).filePath("state/update-choice.lock"))!=DesktopDelta::Change::Written || QApplication::activeModalWidget()) {
        m_label->setText(QStringLiteral("新版已准备好，可稍后点击“检查更新”。"));
        return;
    }
    auto* box=new QMessageBox(QMessageBox::Information,QStringLiteral("更新已准备好"),
        QStringLiteral("新版已下载并通过校验。立即重启将先请各窗口保存工作；选择稍后，将在下次打开时处理。"),
        QMessageBox::NoButton,m_window);
    box->setObjectName("desktopDeltaChoice");
    m_restartChoice = box;
    auto* now=box->addButton(QStringLiteral("立即重启"),QMessageBox::AcceptRole);
    auto* later=box->addButton(QStringLiteral("稍后"),QMessageBox::RejectRole);
    box->setEscapeButton(later);box->setDefaultButton(later);
    m_label->setText(QStringLiteral("新版已准备好，可选择立即重启或稍后。"));
    connect(box,&QDialog::finished,this,[this,box,now,digest,choice](int) mutable {
        const bool restart=box->clickedButton()==now;
        m_restartChoice.clear();
        box->deleteLater();
        m_label->setText(QStringLiteral("新版已准备好，下次打开时处理。点击“检查更新”可再次选择。"));
        if (restart && !qApp->isSavingSession()) {
            // Peer voting runs a nested event loop. Let Qt finish dismissing the
            // message box before entering it, retaining the choice lease meanwhile.
            QTimer::singleShot(0, this, [this,digest,choice] { Restart(digest); });
        }
        choice.clear();
    });
    box->open();
}

void UpdateClient::Restart(const QString& digest)
{
    if (qApp->isSavingSession()) return;
    const QString root = m_root;
    if (DesktopDelta::ChangeIntent(root,digest,"deferred","restart-now") != DesktopDelta::Change::Written) {
        m_label->setText(QStringLiteral("更新状态已变更或正在使用，请重新检查更新。"));
        return;
    }
    // Closing approved windows can destroy this client during the broker call.
    QPointer<UpdateClient> self(this);
    if (!WinUpdateLifecycle::RequestRestart(root)) {
        DesktopDelta::RestoreDeferred(root,digest);
        if (self) self->m_label->setText(QStringLiteral("已取消重启，可继续工作。点击“检查更新”可再次选择。"));
    }
}

int UpdateClient::HealthCheck(const QStringList& arguments)
{
    const bool fast = arguments.contains("--fast-health-check");
    const int flag = arguments.indexOf(fast ? "--fast-health-check" : "--update-health-check");
    if (flag < 0 || flag + 1 >= arguments.size() || arguments.at(flag + 1) != QCoreApplication::applicationVersion())
        return 21;
    const QDir installed(QCoreApplication::applicationDirPath());
    const QStringList required = QStringList() << "excel-parser.exe" << "pdfium.dll"
        << "library/index.json" << "runtime/python/python.exe" << "legacy-ppt.ini";
    const QDir helpers = PdfHelperPaths::Directory(installed);
    for (const QString& file : QStringList{"pdf-parser.exe", "invoice-processing-pdf-worker.exe", "pdfium.dll"})
        if (!QFileInfo(helpers.filePath(file)).isFile()) return 22;
    for (const QString& file : required)
        if (!QFileInfo(installed.filePath(file)).isFile()) return 22;
    // Keep the lists alive: operator<< returns a reference to a temporary, whose
    // lifetime is not extended by range-for in this C++11 build.
    const QStringList types = QStringList() << "cw" << "sw";
    const QStringList themes = QStringList() << "commercial" << "dark" << "red" << "green" << "white";
    for (const QString& type : types)
        for (const QString& theme : themes)
            if (!QFileInfo(installed.filePath("templates/ppt/" + type + "_" + theme + ".pptx")).isFile()) return 23;
    if (fast) return 0;
    QProcess python;
    python.setWorkingDirectory(installed.absolutePath());
    python.start(installed.filePath("runtime/python/python.exe"), QStringList() << "-B" << "-c"
                 << "import pptx, matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot; from lxml import etree; from PIL import Image");
    if (!python.waitForStarted(5000)) return 24;
    if (!python.waitForFinished(30000)) { python.kill(); python.waitForFinished(5000); return 25; }
    return python.exitStatus() == QProcess::NormalExit && python.exitCode() == 0 ? 0 : 26;
}

ApplicationUpdateLock::ApplicationUpdateLock() : m_handle(0) {}
ApplicationUpdateLock::~ApplicationUpdateLock()
{
#ifdef Q_OS_WIN
    if (m_handle) CloseHandle(static_cast<HANDLE>(m_handle));
#endif
}
bool ApplicationUpdateLock::Acquire(const QString& root)
{
    if (root.isEmpty()) return true;
#ifdef Q_OS_WIN
    const QString path = QDir::toNativeSeparators(QDir(root).filePath("state/running.lock"));
    HANDLE handle = CreateFileW(reinterpret_cast<LPCWSTR>(path.utf16()), GENERIC_READ | GENERIC_WRITE,
                                FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (handle == INVALID_HANDLE_VALUE) return false;
    OVERLAPPED overlapped = {};
    if (!LockFileEx(handle, LOCKFILE_FAIL_IMMEDIATELY, 0, MAXDWORD, MAXDWORD, &overlapped)) {
        CloseHandle(handle); return false;
    }
    m_handle = handle;
#endif
    return true;
}
