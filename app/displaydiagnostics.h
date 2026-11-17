// Qt 5.9 read-only display metadata, collected only on explicit user action.
// Snapshot only: no file/settings writes, network, clipboard, capture or show().
#pragma once
#include "desktopdisplaypolicy.h"
#include <QApplication>
#include <QFontDatabase>
#include <QFontInfo>
#include <QFontMetricsF>
#include <QGlyphRun>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLibrary>
#include <QPlainTextEdit>
#include <QScreen>
#include <QSet>
#include <QTextEdit>
#include <QTextLayout>
#include <QWindow>
#ifdef Q_OS_WIN
#include <windows.h>
#endif

namespace DisplayDiagnostics {
inline QJsonArray Rect(const QRect& r) { return QJsonArray{r.x(),r.y(),r.width(),r.height()}; }
inline QJsonArray Size(const QSize& s) { return QJsonArray{s.width(),s.height()}; }
inline QJsonObject Font(const QFont& font, QPaintDevice* device=nullptr)
{
    const QFontInfo actual(font);
    const QFontMetricsF metrics(font,device);
    QTextLayout sample(QStringLiteral("税参谋2.0 Ag0123"),font);
    sample.beginLayout(); auto line=sample.createLine(); if(line.isValid())line.setLineWidth(1200); sample.endLayout();
    QJsonArray glyphFamilies; QStringList unique;
    for(const QGlyphRun& run:sample.glyphRuns()) {
        const QString family=run.rawFont().familyName();
        if(!unique.contains(family)){unique.append(family);glyphFamilies.append(family);}
    }
    return QJsonObject{{"requestedFamily",font.family()},{"requestedPointSizeF",font.pointSizeF()},
        {"requestedPixelSize",font.pixelSize()},{"resolvedFamily",actual.family()},
        {"resolvedPointSizeF",actual.pointSizeF()},{"resolvedPixelSize",actual.pixelSize()},
        {"exactMatch",actual.exactMatch()},{"metricsHeight",metrics.height()},
        {"sampleGlyphFamilies",glyphFamilies}};
}
// Call in the GUI thread AFTER normal styles/polish, on explicit user action.
// Pass the real visible application window; don't instantiate MainWindow here.
inline QJsonObject Snapshot(QWidget* root)
{
    QJsonObject data{{"schemaVersion",1},{"qtCompileVersion",QString::fromLatin1(QT_VERSION_STR)},
        {"qtRuntimeVersion",QString::fromLatin1(qVersion())},{"platform",QGuiApplication::platformName()},
        {"applicationVersion",QCoreApplication::applicationVersion()},
        {"rawEnvironmentCapturedBeforePolicy",DesktopDisplayPolicy::RawEnvironmentCaptured()},
        {"rawEnvironment",DesktopDisplayPolicy::RawEnvironmentCaptured()?DesktopDisplayPolicy::RawEnvironment():QJsonObject()},
        {"effectiveEnvironment",DesktopDisplayPolicy::Environment()},
        {"systemScale",DesktopDisplayPolicy::Diagnostic()},
        {"windowReadabilityFactor",root && root->property("windowReadabilityFactor").isValid()?root->property("windowReadabilityFactor").toDouble():1},
        {"applicationFont",Font(QApplication::font())},
        {"attributes",QJsonObject{{"enableHighDpi",QCoreApplication::testAttribute(Qt::AA_EnableHighDpiScaling)},
            {"disableHighDpi",QCoreApplication::testAttribute(Qt::AA_DisableHighDpiScaling)},
            {"use96Dpi",QCoreApplication::testAttribute(Qt::AA_Use96Dpi)},
            {"highDpiPixmaps",QCoreApplication::testAttribute(Qt::AA_UseHighDpiPixmaps)}}},
        {"fontCoverage","Widget/document defaults and fixed Chinese sample glyph fallback. Custom painter/bitmap/HTML inline fonts require separate evidence. Negative pt/px can mean the other unit is selected."}};
    QJsonArray screens;
    const auto all=QGuiApplication::screens();
    for(int index=0;index<all.size();++index) {
        auto* s=all.at(index);
        screens.append(QJsonObject{{"index",index},{"primary",s==QGuiApplication::primaryScreen()},
            {"name",s->name()},{"geometry",Rect(s->geometry())},{"availableGeometry",Rect(s->availableGeometry())},
            {"logicalDpiX",s->logicalDotsPerInchX()},{"logicalDpiY",s->logicalDotsPerInchY()},
            {"reportedPhysicalDpiX",s->physicalDotsPerInchX()},{"reportedPhysicalDpiY",s->physicalDotsPerInchY()},
            {"reportedPhysicalMm",QJsonArray{s->physicalSize().width(),s->physicalSize().height()}},
            {"dpr",s->devicePixelRatio()}});
    }
    data["screens"]=screens;
    data["requestedYaHeiUiAvailable"]=QFontDatabase().families().contains(QStringLiteral("Microsoft YaHei UI"),Qt::CaseInsensitive);
    if(root) {
        const auto* handle=root->windowHandle();
        data["window"]=QJsonObject{{"geometry",Rect(root->geometry())},{"frameGeometry",Rect(root->frameGeometry())},
            {"minimum",Size(root->minimumSize())},{"maximum",Size(root->maximumSize())},
            {"maximized",root->isMaximized()},{"fullScreen",root->isFullScreen()},
            {"logicalDpiX",root->logicalDpiX()},{"logicalDpiY",root->logicalDpiY()},
            {"dpr",root->devicePixelRatioF()},{"screenIndex",handle?all.indexOf(handle->screen()):-1}};
        QJsonArray fonts; auto widgets=root->findChildren<QWidget*>(); widgets.prepend(root);
        const QSet<QString> roles={"mainWindow","moduleList","workspaceSearch","workspaceBrand",
            "copyVersionInformation","programUpdateStatus","checkForUpdates",
            "libraryCategories","libraryFiles","librarySearch","smartTaxCatalogStatus","smartTaxScenario",
            "accountHeading","accountPhone","accountLoginDialog","invoiceSelectedFilesTable"};
        for(auto* w:widgets) {
            if(!w->isVisibleTo(root) || (w!=root && w->objectName().isEmpty()))continue;
            // Never copy arbitrary object identifiers (which could be dynamic).
            const QString role=roles.contains(w->objectName())?w->objectName():QStringLiteral("other-visible-widget");
            QJsonObject item{{"objectRole",role},{"class",QString::fromLatin1(w->metaObject()->className())},
                {"size",Size(w->size())},{"widgetFont",Font(w->font(),w)}};
            if(w->objectName().startsWith("smartTaxCategory_"))item["customRendering"]="reference raster card: QWidget font does not prove painted lettering size";
            if(auto* text=qobject_cast<QTextEdit*>(w))item["documentDefaultFont"]=Font(text->document()->defaultFont(),w);
            if(auto* text=qobject_cast<QPlainTextEdit*>(w))item["documentDefaultFont"]=Font(text->document()->defaultFont(),w);
            fonts.append(item);if(fonts.size()>=256)break;
        }
        data["visibleNamedWidgetFonts"]=fonts;
    }
#ifdef Q_OS_WIN
    QJsonObject windows;
    QLibrary shcore(QStringLiteral("shcore"));
    typedef HRESULT (WINAPI *Awareness)(HANDLE,int*);
    if(auto query=reinterpret_cast<Awareness>(shcore.resolve("GetProcessDpiAwareness"))) {
        int mode=-1;const HRESULT result=query(nullptr,&mode);
        windows["getProcessDpiAwarenessHresult"]=double(result); if(SUCCEEDED(result))windows["processDpiAwareness"]=mode;
    }
    QLibrary user32(QStringLiteral("user32"));
    typedef UINT (WINAPI *WindowDpi)(HWND);
    if(auto query=reinterpret_cast<WindowDpi>(user32.resolve("GetDpiForWindow"))) {
        if(root && root->windowHandle())windows["windowDpi"]=int(query(reinterpret_cast<HWND>(root->windowHandle()->winId())));
    }
    typedef HANDLE (WINAPI *WindowContext)(HWND);
    typedef int (WINAPI *ContextAwareness)(HANDLE);
    auto context=reinterpret_cast<WindowContext>(user32.resolve("GetWindowDpiAwarenessContext"));
    auto awareness=reinterpret_cast<ContextAwareness>(user32.resolve("GetAwarenessFromDpiAwarenessContext"));
    if(context && awareness && root && root->windowHandle())
        windows["windowDpiAwareness"]=awareness(context(reinterpret_cast<HWND>(root->windowHandle()->winId())));
    windows["awarenessCoverage"]="0/1/2 is unaware/system/per-monitor; mode2 alone does not distinguish V1/V2. Unsupported APIs stay absent, not guessed.";
    data["windows"]=windows;
#endif
    return data;
}
} // namespace DisplayDiagnostics
