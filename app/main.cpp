#include "businessanalysisadapter.h"
#include "businessanalysiscontroller.h"
#include "mainwindow.h"
#include "updateclient.h"
#include "caishui-version.h"
#ifdef CAISHUI_ACCOUNT_CLIENT
#include "accountclient.h"
#include "account-endpoint.h"
#endif
#ifdef CAISHUI_BUSINESS_ENGINE
#include "installverification.h"
#endif

#include <QApplication>
#include <QFile>
#include <QFont>
#include <QMetaType>
#include <QMessageBox>
#include <QStringList>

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
#if defined(CAISHUI_BUSINESS_ENGINE) && !defined(CAISHUI_ACCOUNT_CLIENT)
    if (application.arguments().contains("--verify-install"))
        return RunInstallVerification(application.arguments());
#endif

#ifdef CAISHUI_ACCOUNT_CLIENT
    WorkAuthorization authorization;
    const QUrl accountOrigin(QString::fromLatin1(CAISHUI_ACCOUNT_ORIGIN));
#ifdef CAISHUI_ACCOUNT_LOCAL_REHEARSAL
    const bool allowLoopback = true;
#else
    const bool allowLoopback = false;
#endif
    AccountClient accountClient(accountOrigin, AccountClient::StateDirectory(accountOrigin), allowLoopback, &authorization);
    if (!accountClient.Start()) {
        QMessageBox::information(nullptr, QStringLiteral("账号服务"), accountClient.Message()); return 28;
    }
    MainWindow window(nullptr, &authorization);
    window.SetAccountClient(&accountClient);
#else
    MainWindow window;
#endif
    UpdateClient updateClient(&window);
    BusinessAnalysisController analysisController(
        &window,
        CreateBusinessAnalysisAdapter());
    if (application.arguments().contains("--demo-ready-state"))
        window.ShowPreviewReadyState();
    window.show();

    return application.exec();
}
