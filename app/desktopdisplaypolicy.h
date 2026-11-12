#pragma once

#include "nativedisplayprobe.h"
#include <QApplication>
#include <QAbstractNativeEventFilter>
#include <QJsonObject>
#include <QMainWindow>
#include <QScreen>
#include <QSet>
#include <QStatusBar>
#include <QTimer>

namespace DesktopDisplayPolicy {
inline QJsonObject Environment()
{
    QJsonObject result;
    for(const char* name:{"QT_SCALE_FACTOR","QT_SCREEN_SCALE_FACTORS","QT_AUTO_SCREEN_SCALE_FACTOR",
            "QT_DEVICE_PIXEL_RATIO","QT_QPA_PLATFORM","QT_QPA_PLATFORM_PLUGIN_PATH","QT_PLUGIN_PATH",
            "QT_FONT_DPI","__COMPAT_LAYER"})
        result[name]=qEnvironmentVariableIsSet(name)?QJsonValue(QString::fromLocal8Bit(qgetenv(name))):QJsonValue(QJsonValue::Null);
    return result;
}
struct State {
    QJsonObject rawEnvironment;
    bool captured=false;
    NativeDisplayProbe::Observation native;
    bool namedMap=false;
    bool effectiveMapVerified=false;
    bool restartRequired=false;
};
inline State& Current() { static State state;return state; }
inline QJsonObject RawEnvironment() { return Current().rawEnvironment; }
inline bool RawEnvironmentCaptured() { return Current().captured; }
inline QString ScreenFactors(const NativeDisplayProbe::Observation& input)
{
    if(!input.reliable || input.monitors.isEmpty())return QString();
    QStringList factors;QSet<QString> names;
    for(const auto& m:input.monitors) {
        if(m.device.isEmpty() || m.device.contains(';') || m.device.contains('=') || names.contains(m.device)
                || m.effectiveDpi<48 || m.effectiveDpi>768)return QString();
        names.insert(m.device);
        factors<<m.device+"="+QString::number(m.effectiveDpi/96.0,'f',4);
    }
    return factors.join(';');
}
// Before QApplication, once. S is native effective DPI, not an extra zoom.
// Qt 5.9 multiplies explicit screenFactor by automatic pixelDensity: AUTO=0
// is essential with a reliable map. Tests can inject a labelled observation.
inline void Initialize(const NativeDisplayProbe::Observation& native)
{
    auto& state=Current();state=State();state.rawEnvironment=Environment();state.captured=true;state.native=native;
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling,true);
    QCoreApplication::setAttribute(Qt::AA_DisableHighDpiScaling,false);
    QCoreApplication::setAttribute(Qt::AA_Use96Dpi,false);
    QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps,true);
#ifdef Q_OS_WIN
    const QString factors=ScreenFactors(native);state.namedMap=!factors.isEmpty();
    qputenv("QT_SCALE_FACTOR","1");qunsetenv("QT_DEVICE_PIXEL_RATIO");
    if(state.namedMap) {
        qputenv("QT_AUTO_SCREEN_SCALE_FACTOR","0");qputenv("QT_SCREEN_SCALE_FACTORS",factors.toLocal8Bit());
    } else {
        qputenv("QT_AUTO_SCREEN_SCALE_FACTOR","1");qunsetenv("QT_SCREEN_SCALE_FACTORS");
    }
#endif
}
inline void Initialize() { Initialize(NativeDisplayProbe::Read()); }
inline bool EffectiveMapMatches()
{
    const auto& state=Current();
    if(!state.namedMap || QGuiApplication::screens().size()!=state.native.monitors.size())return false;
    for(auto* screen:QGuiApplication::screens()) {
        bool matched=false;
        for(const auto& m:state.native.monitors)if(m.device==screen->name())
            matched=qAbs(screen->devicePixelRatio()-m.effectiveDpi/96.0)<0.02;
        if(!matched)return false;
    }
    return true;
}
inline void AfterApplication() { Current().effectiveMapVerified=EffectiveMapMatches(); }
inline QJsonObject Diagnostic()
{
    const auto& state=Current();
    return QJsonObject{{"native",NativeDisplayProbe::ToJson(state.native)},
        {"mode",state.namedMap?"native-named-screen-map":"qt-system-fallback"},
        {"effectiveMapVerified",state.effectiveMapVerified},{"restartRequired",state.restartRequired},
        {"globalAdditionalFactor",1},{"coverage","Native map verified only when all Qt screen names and effective DPRs match. Fallback fractional rounding is platform-dependent. Window readability R is separate; no stored manual zoom."}};
}
// Qt 5.9 has no public API to refresh our startup factor map. A real change
// needs a restart; AdaptiveWindow separately keeps windows and scroll usable.
class MonitorChanges : public QObject, public QAbstractNativeEventFilter {
public:
    explicit MonitorChanges(QApplication* app) : QObject(app) {
        app->installNativeEventFilter(this);
        app->installEventFilter(this);
        auto observe=[this](QScreen* screen) {
            connect(screen,&QScreen::logicalDotsPerInchChanged,this,[this](qreal){Schedule();});
            connect(screen,&QScreen::physicalDotsPerInchChanged,this,[this](qreal){Schedule();});
        };
        for(auto* screen:app->screens())observe(screen);
        connect(app,&QGuiApplication::screenAdded,this,[this,observe](QScreen* screen){observe(screen);Schedule();});
        connect(app,&QGuiApplication::screenRemoved,this,[this](QScreen*){Schedule();});
    }
    ~MonitorChanges() { if(qApp)qApp->removeNativeEventFilter(this); }
    bool nativeEventFilter(const QByteArray&,void* message,long*) override {
#ifdef Q_OS_WIN
        const auto* msg=static_cast<MSG*>(message);if(msg && msg->message==0x02E0 /* WM_DPICHANGED */)Schedule();
#else
        Q_UNUSED(message);
#endif
        return false;
    }
protected:
    bool eventFilter(QObject* object,QEvent* event) override {
        if(event->type()==QEvent::Show && Current().namedMap && !Current().effectiveMapVerified)
            if(auto* window=qobject_cast<QMainWindow*>(object))
                window->statusBar()->showMessage(QStringLiteral("当前显示配置未能匹配，请复制版本信息联系支持。"));
        return false;
    }
private:
    void Schedule() {
        if(m_pending || Current().restartRequired)return;
        m_pending=true;QTimer::singleShot(100,this,[this] {
            m_pending=false;const auto observed=NativeDisplayProbe::Read();
            if(observed.reliable && ScreenFactors(observed)==ScreenFactors(Current().native))return;
            Current().restartRequired=true;
            for(auto* widget:QApplication::topLevelWidgets())if(auto* window=qobject_cast<QMainWindow*>(widget))
                window->statusBar()->showMessage(QStringLiteral("显示设置已改变，请重新打开软件使缩放完整生效。"));
        });
    }
    bool m_pending=false;
};
} // namespace DesktopDisplayPolicy
