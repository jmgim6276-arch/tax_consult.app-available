#pragma once

#include <QCoreApplication>

namespace DesktopDisplayPolicy {

// Call once, before QApplication. The Windows desktop uses the user's chosen
// fixed 100% application density; Qt still owns native, DPI-aware windows.
// Work-area fitting and scrolling are separate from this coordinate policy.
inline void Initialize()
{
#ifdef Q_OS_WIN
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling, false);
    QCoreApplication::setAttribute(Qt::AA_DisableHighDpiScaling, true);
    QCoreApplication::setAttribute(Qt::AA_Use96Dpi, true);
    // Qt 5.9 accepts explicit environment factors even when automatic scaling
    // is disabled. Normalize only this process, including inherited factors.
    qputenv("QT_SCALE_FACTOR", "1");
    qputenv("QT_AUTO_SCREEN_SCALE_FACTOR", "0");
    qunsetenv("QT_SCREEN_SCALE_FACTORS");
    qunsetenv("QT_DEVICE_PIXEL_RATIO");
#else
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
#endif
    QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
}

} // namespace DesktopDisplayPolicy
