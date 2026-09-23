#include "businessanalysisadapter.h"
#include "businessanalysiscontroller.h"
#include "mainwindow.h"
#include "updateclient.h"
#include "caishui-version.h"
#include "startupappearance.h"
#ifdef CAISHUI_ACCOUNT_CLIENT
#include "accountclient.h"
#include "account-endpoint.h"
#endif
#ifdef CAISHUI_HOSTED_ACCOUNT_CLIENT
#include "hostedaccountclient.h"
#include "hostedauthorizedadapter.h"
#include "hostedlogindialog.h"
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

int main(int argc, char* argv[])
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);

    QApplication application(argc, argv);
    qRegisterMetaType<AnalysisParameters>("AnalysisParameters");
    application.setApplicationName(QStringLiteral("财税分析工具"));
    application.setApplicationVersion(QString::fromLatin1(CAISHUI_VERSION));
    application.setOrganizationName(QStringLiteral("Caishui Analysis"));
    application.setStyle("Fusion");
    application.setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 10));
    application.setWindowIcon(StartupAppearance::WindowIcon());

    QFile styleFile(":/styles/styles.qss");
    if (styleFile.open(QIODevice::ReadOnly | QIODevice::Text))
        application.setStyleSheet(QString::fromUtf8(styleFile.readAll()));

#ifdef CAISHUI_BUSINESS_ENGINE
    if (application.arguments().contains("--update-health-check"))
        return UpdateClient::HealthCheck(application.arguments());
#endif
    ApplicationUpdateLock updateLock;
    if (!updateLock.Acquire(UpdateClient::ManagedRoot())) {
        QMessageBox::information(0, QStringLiteral("财税分析工具"), QStringLiteral("软件正在切换版本，请稍后重新打开。"));
        return 27;
    }
#if defined(CAISHUI_BUSINESS_ENGINE) && !defined(CAISHUI_ACCOUNT_CLIENT) && !defined(CAISHUI_HOSTED_ACCOUNT_CLIENT)
    if (application.arguments().contains("--verify-install"))
        return RunInstallVerification(application.arguments());
#endif

    const QScreen* screen = application.primaryScreen();
    QSplashScreen splash(StartupAppearance::SplashPixmap(screen ? screen->devicePixelRatio() : 1));
    splash.setObjectName("startupSplash");
    splash.setWindowTitle(QStringLiteral("财税分析工具 · 正在启动"));
    splash.setAccessibleName(QStringLiteral("财税分析工具启动进度"));
    splash.setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 10));
    QElapsedTimer startupTime;
    startupTime.start();
    splash.show();
    auto showStartupMessage = [&application, &splash](const QString& message) {
        splash.showMessage(message, Qt::AlignBottom | Qt::AlignHCenter, Qt::white);
        application.processEvents();
    };
    showStartupMessage(QStringLiteral("正在加载分析引擎…"));

#ifdef CAISHUI_HOSTED_ACCOUNT_CLIENT
    splash.hide();
    HostedAccountClient hostedClient;
    HostedLoginDialog login(&hostedClient);
    if (login.exec() != QDialog::Accepted)
        return 0;
    startupTime.restart();
    splash.show();
    showStartupMessage(QStringLiteral("正在加载工作区与资料目录…"));
    WorkAuthorization authorization;
    HostedAccessGate accessGate(&authorization);
    accessGate.Renew();
    MainWindow window(nullptr, &authorization);
#elif defined(CAISHUI_ACCOUNT_CLIENT)
    showStartupMessage(QStringLiteral("正在准备账号服务…"));
    WorkAuthorization authorization;
    const QUrl accountOrigin(QString::fromLatin1(CAISHUI_ACCOUNT_ORIGIN));
#ifdef CAISHUI_ACCOUNT_LOCAL_REHEARSAL
    const bool allowLoopback = true;
#else
    const bool allowLoopback = false;
#endif
    AccountClient accountClient(accountOrigin, AccountClient::StateDirectory(accountOrigin), allowLoopback, &authorization);
    if (!accountClient.Start()) {
        splash.hide();
        QMessageBox::information(nullptr, QStringLiteral("账号服务"), accountClient.Message()); return 28;
    }
    showStartupMessage(QStringLiteral("正在加载工作区与资料目录…"));
    MainWindow window(nullptr, &authorization);
    window.SetAccountClient(&accountClient);
#else
    showStartupMessage(QStringLiteral("正在加载工作区与资料目录…"));
    MainWindow window;
#endif
    UpdateClient updateClient(&window);
    BusinessAnalysisController analysisController(
        &window,
#ifdef CAISHUI_HOSTED_ACCOUNT_CLIENT
        new HostedAuthorizedAdapter(&hostedClient, &accessGate, CreateBusinessAnalysisAdapter()));
#else
        CreateBusinessAnalysisAdapter());
#endif
#ifdef CAISHUI_HOSTED_ACCOUNT_CLIENT
    QTimer sessionTimer;
    QObject::connect(&sessionTimer, &QTimer::timeout, [&]() {
        QString status;
        QString error;
        if (!hostedClient.CheckAccess(&status, &error) || !accessGate.Renew()) {
            accessGate.Revoke();
            sessionTimer.stop();
            window.setEnabled(false);
            splash.hide();
            QMessageBox::warning(&window, QStringLiteral("账号权限已失效"), error);
            application.quit();
            return;
        }
    });
    sessionTimer.start(5000);
#endif
    if (application.arguments().contains("--demo-ready-state"))
        window.ShowPreviewReadyState();
    showStartupMessage(QStringLiteral("准备就绪，正在打开工作区…"));
    // Include initialization in the minimum display time, then finish once the window is exposed.
    QTimer::singleShot(qMax(0, 1500 - int(startupTime.elapsed())), &window, [&window, &splash] {
        window.show();
        splash.finish(&window);
    });

    const int exitCode = application.exec();
#ifdef CAISHUI_HOSTED_ACCOUNT_CLIENT
    accessGate.Revoke();
    hostedClient.Logout();
#endif
    return exitCode;
}
