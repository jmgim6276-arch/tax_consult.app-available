#include "businessanalysisadapter.h"
#include "businessanalysiscontroller.h"
#include "mainwindow.h"

#include <QApplication>
#include <QFile>
#include <QFont>
#include <QMetaType>
#include <QStringList>

int main(int argc, char* argv[])
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);

    QApplication application(argc, argv);
    qRegisterMetaType<AnalysisParameters>("AnalysisParameters");
    application.setApplicationName(QStringLiteral("财税分析工具"));
    application.setApplicationVersion(QStringLiteral("0.1.0"));
    application.setOrganizationName(QStringLiteral("Caishui Analysis"));
    application.setStyle("Fusion");
    application.setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 10));

    QFile styleFile(":/styles/styles.qss");
    if (styleFile.open(QIODevice::ReadOnly | QIODevice::Text))
        application.setStyleSheet(QString::fromUtf8(styleFile.readAll()));

    MainWindow window;
    BusinessAnalysisController analysisController(
        &window,
        CreateBusinessAnalysisAdapter());
    if (application.arguments().contains("--demo-ready-state"))
        window.ShowPreviewReadyState();
    window.show();

    return application.exec();
}
