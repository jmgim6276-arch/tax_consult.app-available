#include "desktopdisplaypolicy.h"
#include <QApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <QScreen>
#include <cstdio>

int main(int argc,char** argv)
{
    DesktopDisplayPolicy::Initialize();
    QApplication app(argc,argv);
    const bool enabled=QCoreApplication::testAttribute(Qt::AA_EnableHighDpiScaling);
    const bool disabled=QCoreApplication::testAttribute(Qt::AA_DisableHighDpiScaling);
    const bool fixed96=QCoreApplication::testAttribute(Qt::AA_Use96Dpi);
    const bool passed=enabled && !disabled && !fixed96;
    QJsonObject data{{"passed",passed},{"enableHighDpi",enabled},{"disableHighDpi",disabled},
        {"use96Dpi",fixed96},{"qt",QString::fromLatin1(qVersion())},
        {"platform",QGuiApplication::platformName()},
        {"dpr",app.primaryScreen()->devicePixelRatio()},
        {"scope","New authorized follow-system contract; no customer physical-size diagnosis or screenshots"}};
    const auto bytes=QJsonDocument(data).toJson();std::fwrite(bytes.constData(),1,size_t(bytes.size()),stdout);
    return passed?0:7;
}
