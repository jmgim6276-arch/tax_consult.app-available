#include <QApplication>
#include <QDir>
#include <QFile>
#include <QHelpEvent>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QSettings>
#include <QTest>
#include <QTextBrowser>
#include <QToolTip>
#include <QToolButton>
#include "adaptivewindow.h"
#include "desktopdisplaypolicy.h"
#include "mainwindow.h"
#include "sourcehovertext.h"

namespace {
QJsonObject bounds(QMainWindow& window)
{
    HWND hwnd = reinterpret_cast<HWND>(window.winId());
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    RECT rect = {};
    const bool valid = GetWindowRect(hwnd, &rect)
        && GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST), &mi);
    const bool covers = valid && rect.top <= mi.rcWork.top + 1 && rect.left <= mi.rcWork.left + 1
        && rect.right >= mi.rcWork.right - 1 && rect.bottom >= mi.rcWork.bottom - 1;
    return {{"nativeMaximized",bool(IsZoomed(hwnd))}, {"qtMaximized",window.isMaximized()},
            {"topGap",int(rect.top-mi.rcWork.top)}, {"coversWorkArea",covers},
            {"passed",covers && IsZoomed(hwnd) && window.isMaximized()}};
}

QJsonObject grabTip(const QDir& out,const QString& id,const QString& value)
{
    QTest::qWait(120);
    for (auto* tip : QApplication::topLevelWidgets()) {
        if (!tip->isVisible() || tip->windowType()!=Qt::ToolTip || QToolTip::text()!=value) continue;
        auto image = tip->grab().toImage().convertToFormat(QImage::Format_ARGB32);
        const auto background = image.pixelColor(3,3);
        const int pixels=tip->fontInfo().pixelSize();
        int white=0;
        for(int y=0;y<image.height();++y)
            for(int x=0;x<image.width();++x) {
                const auto c=image.pixelColor(x,y);
                if (c.red()>224 && c.blue()>224 && c.green()>224) ++white;
            }
        const bool imageSaved=image.save(out.filePath(id+".png"));
        const qreal opacity = tip->windowOpacity();
        QToolTip::hideText();
        QTest::qWait(400);
        return {{"background",background.name(QColor::HexArgb)}, {"opacity",opacity},
                {"whitePixels",white}, {"fontPixels",pixels}, {"passed",pixels==13 && imageSaved && white>20 && background.name()=="#26313c"
                    && qAbs(opacity-230.0/255)<0.005}};
    }
    return {{"passed",false}};
}

QJsonObject checkTip(QWidget& label, const QDir& out, const QString& id, bool clicked=false)
{
    const auto pos = label.rect().center();
    const auto value = QStringLiteral("备注测试\n说明文字 ") + id;
    label.setToolTip(value);
    if (clicked) QTest::mouseClick(&label,Qt::LeftButton,Qt::NoModifier,pos);
    else {
        QHelpEvent event(QEvent::ToolTip, pos, label.mapToGlobal(pos));
        QApplication::sendEvent(&label, &event);
    }
    return grabTip(out,id,value);
}

QJsonObject checkInlineIcon(QWidget& host,const QDir& out)
{
    QTextBrowser browser(&host);
    browser.resize(host.size());
    browser.setStyleSheet("color:#164B82;background:white;");
    const auto note=QStringLiteral("备注测试 核对说明");
    browser.setHtml(SourceHoverText::definition(QStringLiteral("指标"),note));
    browser.show();
    const auto icon=browser.document()->find(QStringLiteral("ⓘ"));
    if (icon.isNull()) return {{"passed",false}};
    auto start=icon;
    start.setPosition(icon.selectionStart());
    const auto pos=browser.cursorRect(start).united(browser.cursorRect(icon)).center();
    QHelpEvent event(QEvent::ToolTip,pos,browser.viewport()->mapToGlobal(pos));
    QApplication::sendEvent(browser.viewport(),&event);
    return grabTip(out,"rich",note);
}
}

int main(int argc,char** argv)
{
    if (argc!=3) return 2;
    auto native=NativeDisplayProbe::Read();
    const int dpi=QByteArray(argv[1]).toInt();
    for(auto& monitor:native.monitors)monitor.effectiveDpi=dpi;
    DesktopDisplayPolicy::Initialize(native);
    QApplication app(argc,argv);
    DesktopDisplayPolicy::AfterApplication();
    if(!DesktopDisplayPolicy::Current().effectiveMapVerified ||
       qAbs(app.primaryScreen()->devicePixelRatio()-dpi/96.0)>0.02) return 3;
    app.setStyle("Fusion");
    app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"),10));
    QFile style(":/styles/styles.qss");
    if(!style.open(QIODevice::ReadOnly)) return 4;
    app.setStyleSheet(QString::fromUtf8(style.readAll()));
    QDir out(QString::fromLocal8Bit(argv[2]));
    app.setOrganizationName("SmartTaxTest");
    app.setApplicationName("WindowAndTooltip");
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,out.absoluteFilePath("settings"));
    AdaptiveWindow::Policy policy(&app);
    WorkAuthorization auth(false);
    MainWindow window(nullptr,&auth);
    QWidget tipHost(&window);
    auto* label=new QLabel(QStringLiteral("ⓘ"),&tipHost);
    label->resize(120,42);
    tipHost.resize(label->size());
    window.show();
    tipHost.raise();
    QTest::qWait(100);
    const auto normalSize=window.size();
    QJsonObject data{{"dpi",dpi}};
    data["standard"]=checkTip(*label,out,"standard");
    tipHost.setStyleSheet("QLabel{color:#164B82;background:white;}");
    data["scoped"]=checkTip(*label,out,"scoped");
    label->setStyleSheet("color:#164B82;background:white;");
    data["inline"]=checkTip(*label,out,"inline");
    QToolButton button(label);
    button.setText(QStringLiteral("ⓘ"));
    button.setAutoRaise(true);
    QObject::connect(&button,&QToolButton::clicked,&button,[&button]{
        QToolTip::showText(button.mapToGlobal(QPoint(0,button.height())),button.toolTip(),&button);
    });
    button.show();
    data["clicked"]=checkTip(button,out,"clicked",true);
    data["rich"]=checkInlineIcon(tipHost,out);
    tipHost.hide();
    HWND hwnd=reinterpret_cast<HWND>(window.winId());
    SendMessageW(hwnd, WM_SYSCOMMAND, SC_MAXIMIZE, 0);
    QTest::qWait(150);
    data["maximized"]=bounds(window);
    // Re-deliver the same signal that Qt emits after a monitor change. This
    // checks geometry preservation on a single monitor without changing OS DPI.
    window.windowHandle()->screenChanged(window.windowHandle()->screen());
    QTest::qWait(150);
    data["monitorNotification"]=bounds(window);
    SendMessageW(hwnd, WM_SYSCOMMAND, SC_RESTORE, 0);
    QTest::qWait(120);
    data["restored"]=QJsonObject{{"passed",!window.isMaximized() && !IsZoomed(hwnd) && window.size()==normalSize}};
    window.showFullScreen();
    QTest::qWait(100);
    auto full=window.windowHandle()->screen()->geometry();
    window.windowHandle()->screenChanged(window.windowHandle()->screen());
    QTest::qWait(150);
    data["fullscreen"]=QJsonObject{{"passed",window.isFullScreen() && window.geometry()==full}};
    bool passed=true;
    for(const auto& item:data.keys()) if(item!="dpi") passed&=data[item].toObject()["passed"].toBool();
    data["passed"]=passed;
    QFile receipt(out.filePath("policy.json"));
    if(!receipt.open(QIODevice::WriteOnly) || receipt.write(QJsonDocument(data).toJson())<0) return 6;
    return passed ? 0 : 7;
}
