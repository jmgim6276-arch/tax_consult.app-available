#include "integratedwordrenderer.h"
#include "businessanalysisadapter.h"
#include "businessanalysiscontroller.h"
#include "mainwindow.h"
#include "updateclient.h"
#include "bridgeupdate.h"
#include "../pdf-parser/extractor.h"
#include "desktopcrash.h"
#include <cstring>
#include "winupdatelifecycle.h"
#include "caishui-version.h"
#include "startupappearance.h"
#include "adaptivewindow.h"
#include "customerpromptstyle.h"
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
#include "desktopbuttontranslator.h"
#include <QLocale>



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
    DesktopCrash::install();
#ifdef CAISHUI_BUSINESS_ENGINE
    if (argc == 3 && std::strcmp(argv[1], "--fast-health-check") == 0) {
        QCoreApplication check(argc, argv);
        check.setApplicationVersion(QString::fromLatin1(CAISHUI_VERSION));
        return UpdateClient::HealthCheck(check.arguments());
    }
#endif
    if (argc == 2 && std::strcmp(argv[1], "--invoice-text-batch") == 0) {
        QCoreApplication worker(argc, argv);
        return ReadInvoicePdfStream(true);
    }
    if (argc >= 2 && (std::strcmp(argv[1],"--bridge-check") == 0 || std::strcmp(argv[1],"--bridge-apply") == 0)) {
        QCoreApplication worker(argc,argv);
        return BridgeUpdate::run(worker.arguments());
    }
    if(IntegratedWordRenderer::IsWorker(argc,argv)){
        QCoreApplication worker(argc,argv);
        return IntegratedWordRenderer::RunWorker();
    }
    DesktopDisplayPolicy::Initialize();

    if(!QLocale::system().uiLanguages().value(0).startsWith("zh",Qt::CaseInsensitive))QCoreApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QApplication application(argc, argv);
    DesktopButtonTranslator buttonTranslator;
    application.installTranslator(&buttonTranslator);
    DesktopDisplayPolicy::AfterApplication();
    DesktopDisplayPolicy::MonitorChanges monitorChanges(&application);
    AdaptiveWindow::Policy displayPolicy(&application);
    CustomerPromptStyle::Policy promptStyle(&application);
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
#ifndef CAISHUI_ACCOUNT_CLIENT
    DesktopActivation::Instance instance;
    int attempts = 0;
    for (;;) {
        const auto state = instance.Start();
        if (state == DesktopActivation::Instance::Primary) break;
        if (state == DesktopActivation::Instance::Notified) return 0;
        if (++attempts < 5) {
            if (state == DesktopActivation::Instance::NoWindow && attempts == 3)
                instance.requestHandoff();
            QThread::msleep(450);
            continue;
        }
        QMessageBox prompt(QMessageBox::Warning, QStringLiteral("税参谋2.0"),
            QStringLiteral("暂时无法显示已有窗口。强制重新打开会关闭旧进程，未保存的内容可能丢失。"));
        auto* reopen = prompt.addButton(QStringLiteral("强制重新打开"), QMessageBox::DestructiveRole);
        auto* cancel = prompt.addButton(QMessageBox::Cancel);
        cancel->setText(QStringLiteral("取消"));
        prompt.setDefaultButton(cancel);
        prompt.exec();
        if (prompt.clickedButton() != reopen) return 28;
        if (!instance.forceReopen()) {
            QMessageBox::warning(nullptr, QStringLiteral("税参谋2.0"), QStringLiteral("未能安全关闭旧进程，请重新启动电脑后打开软件。"));
            return 28;
        }
        attempts = 0;
    }
#endif
    ApplicationUpdateLock updateLock;
    const QString managedRoot = UpdateClient::ManagedRoot();
    if (!updateLock.Acquire(managedRoot)) {
        QMessageBox::information(0, QStringLiteral("税参谋2.0"), QStringLiteral("软件正在切换版本，请稍后重新打开。"));
        return 27;
    }
    WinUpdateLifecycle::Install(managedRoot);
    IntegratedWordRenderer::QueueRecovery();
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
    return RunAccountWindows(application,accountOrigin,accountDirectory,allowLoopback);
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
