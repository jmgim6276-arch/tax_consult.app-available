#include "businessanalysisadapter.h"
#include "businessanalysiscontroller.h"
#include "mainwindow.h"
#include "updateclient.h"
#include "caishui-version.h"
#include "startupappearance.h"
#include "adaptivewindow.h"
#include "desktopdisplaypolicy.h"
#include "desktopactivation.h"
#ifdef CAISHUI_REPORT_TEST_ENTRY
#include "reporttestentry.h"
#endif
#ifdef CAISHUI_ACCOUNT_CLIENT
#include "accountclient.h"
#include "accountsessionflow.h"
#include "account-endpoint.h"
#include <QStandardPaths>
#endif
#ifdef CAISHUI_BUSINESS_ENGINE
#include "installverification.h"
#endif

#include <QApplication>
#include <QElapsedTimer>
#include <QFile>
#include <QFont>
#include <QMetaType>
#include <QMessageBox>
#include <QScreen>
#include <QSplashScreen>
#include <QStringList>
#include <QTimer>
#include <QProcess>
#include <QPushButton>

int main(int argc, char* argv[])
{
    DesktopDisplayPolicy::Initialize();

    QApplication application(argc, argv);
    DesktopDisplayPolicy::AfterApplication();
    DesktopDisplayPolicy::MonitorChanges monitorChanges(&application);
    AdaptiveWindow::Policy displayPolicy(&application);
    qRegisterMetaType<AnalysisParameters>("AnalysisParameters");
    application.setApplicationName(QStringLiteral("财税分析工具"));
    application.setApplicationDisplayName(QStringLiteral("税参谋2.0"));
    application.setApplicationVersion(QString::fromLatin1(CAISHUI_VERSION));
    application.setOrganizationName(QStringLiteral("Caishui Analysis"));
    application.setStyle("Fusion");
    application.setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 10));
    application.setWindowIcon(StartupAppearance::WindowIcon());

    QFile styleFile(":/styles/styles.qss");
    if (styleFile.open(QIODevice::ReadOnly | QIODevice::Text))
        application.setStyleSheet(QString::fromUtf8(styleFile.readAll()));

#ifdef CAISHUI_REPORT_TEST_ENTRY
    return RunReportTestEntry(application);
#endif

#ifdef CAISHUI_BUSINESS_ENGINE
    if (application.arguments().contains("--update-health-check"))
        return UpdateClient::HealthCheck(application.arguments());
#endif
    DesktopActivation::Instance instance;
    for(;;){
        const auto state=instance.Start();
        if(state==DesktopActivation::Instance::Primary)break;
        if(state==DesktopActivation::Instance::Notified)return 0;
        QMessageBox prompt(QMessageBox::Information,QStringLiteral("税参谋2.0已在运行"),
            QStringLiteral("已有窗口尚未响应，或当前系统无法确认窗口状态。请先查看任务栏中的税参谋2.0；若仍无响应，可打开任务管理器检查。结束进程可能丢失未保存内容。"));
        auto* retry=prompt.addButton(QStringLiteral("再次唤起"),QMessageBox::AcceptRole);
        auto* manager=prompt.addButton(QStringLiteral("打开任务管理器"),QMessageBox::ActionRole);
        prompt.addButton(QStringLiteral("取消"),QMessageBox::RejectRole);prompt.exec();
        if(prompt.clickedButton()==retry)continue;
#ifdef Q_OS_WIN
        if(prompt.clickedButton()==manager){
            wchar_t system[MAX_PATH];const UINT length=GetSystemDirectoryW(system,MAX_PATH);
            if(length&&length<MAX_PATH)QProcess::startDetached(QString::fromWCharArray(system)+"/Taskmgr.exe",QStringList());
        }
#endif
        return 28;
    }
    ApplicationUpdateLock updateLock;
    if (!updateLock.Acquire(UpdateClient::ManagedRoot())) {
        QMessageBox::information(0, QStringLiteral("税参谋2.0"), QStringLiteral("软件正在切换版本，请稍后重新打开。"));
        return 27;
    }
#if defined(CAISHUI_BUSINESS_ENGINE) && !defined(CAISHUI_ACCOUNT_CLIENT)
    if (application.arguments().contains("--verify-install"))
        return RunInstallVerification(application.arguments());
#endif

#ifdef CAISHUI_ACCOUNT_CLIENT
    const QUrl accountOrigin(QString::fromLatin1(CAISHUI_ACCOUNT_ORIGIN));
#ifdef CAISHUI_ACCOUNT_LOCAL_REHEARSAL
    const bool allowLoopback = true;
    const QString accountDirectory=QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)+"/CaishuiAnalysis/customer-login-rehearsal-20261102/desktop-account";
#else
    const bool allowLoopback = false;
    const QString accountDirectory=AccountClient::StateDirectory(accountOrigin);
#endif
    return RunAccountApplication(application,accountOrigin,accountDirectory,allowLoopback);
#else
    const QScreen* screen = application.primaryScreen();
    QSplashScreen splash(StartupAppearance::SplashPixmap(screen ? screen->devicePixelRatio() : 1));
    splash.setObjectName("startupSplash");
    splash.setWindowTitle(QStringLiteral("税参谋2.0 · 正在启动"));
    splash.setAccessibleName(QStringLiteral("税参谋2.0启动进度"));
    splash.setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 10));
    QElapsedTimer startupTime;
    startupTime.start();
    splash.show();
    auto showStartupMessage = [&application, &splash](const QString& message) {
        splash.showMessage(message, Qt::AlignBottom | Qt::AlignHCenter, Qt::white);
        application.processEvents();
    };
    showStartupMessage(QStringLiteral("正在加载分析引擎…"));

    showStartupMessage(QStringLiteral("正在加载工作区与资料目录…"));
    MainWindow window;
    UpdateClient updateClient(&window);
    BusinessAnalysisController analysisController(
        &window,
        CreateBusinessAnalysisAdapter());
    if (application.arguments().contains("--demo-ready-state"))
        window.ShowPreviewReadyState();
    showStartupMessage(QStringLiteral("准备就绪，正在打开工作区…"));
    // Include initialization in the minimum display time, then finish once the window is exposed.
    QTimer::singleShot(qMax(0, 1500 - int(startupTime.elapsed())), &window, [&window, &splash] {
        window.setProperty("desktopActivationRoot",true);
        window.show();
        splash.finish(&window);
        DesktopActivation::Present(&window);
    });

    return application.exec();
#endif
}
