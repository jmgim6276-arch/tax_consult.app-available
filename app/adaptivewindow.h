#ifndef ADAPTIVEWINDOW_H
#define ADAPTIVEWINDOW_H

#include <QApplication>
#include "remarkicon.h"
#include <QDialog>
#include <QEvent>
#include <QLayout>
#include <QMainWindow>
#include <QScreen>
#include <QScrollArea>
#include <QStackedWidget>
#include <QStyle>
#include <QTimer>
#include <QVBoxLayout>
#include <QWindow>
#include <functional>
#ifdef Q_OS_WIN
#include <qt_windows.h>
#endif

namespace AdaptiveWindow {
// A hidden page must not determine the current page's minimum canvas.
class PageStack : public QStackedWidget {
public:
    explicit PageStack(QWidget* parent) : QStackedWidget(parent) {
        connect(this, &QStackedWidget::currentChanged, this, [this] { updateGeometry(); });
    }
    QSize minimumSizeHint() const override {
        return currentWidget() ? currentWidget()->minimumSizeHint().expandedTo(currentWidget()->minimumSize()) : QSize();
    }
    QSize sizeHint() const override { return currentWidget() ? currentWidget()->sizeHint() : QSize(); }
};

inline QScrollArea* Viewport(QWidget* content, QWidget* parent, const char* name)
{
    auto* scroll = new QScrollArea(parent);
    scroll->setObjectName(name);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scroll->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    scroll->setWidget(content);
    return scroll;
}

inline QRect AvailableClient(QWidget* window)
{
    QScreen* screen = window->windowHandle() ? window->windowHandle()->screen() : QApplication::primaryScreen();
    if (!screen) return QRect(0, 0, 1024, 720);
    const int border = qMax(4, window->style()->pixelMetric(QStyle::PM_DefaultFrameWidth) * 2);
    const int title = qMax(30, window->style()->pixelMetric(QStyle::PM_TitleBarHeight));
    return screen->availableGeometry().adjusted(border, title + border, -border, -border);
}

// Qt 5.9 can deliver a native maximize resize before QWidget::isMaximized()
// changes. Refitting then applies a normal window's title-bar inset to the
// maximized frame and leaves a strip of desktop visible above it.
inline bool SystemManaged(QWidget* window)
{
    if (window->isMaximized() || window->isFullScreen() || window->isMinimized()) return true;
#ifdef Q_OS_WIN
    const auto hwnd = reinterpret_cast<HWND>(window->internalWinId());
    if (hwnd && (IsZoomed(hwnd) || IsIconic(hwnd))) return true;
#endif
    return false;
}

inline void FitInto(QWidget* window, const QSize& preferred, const QRect& area)
{
    if (SystemManaged(window)) return;
    window->setMinimumSize(qMin(360, area.width()), qMin(240, area.height()));
    window->resize(preferred.boundedTo(area.size()));
    window->move(area.topLeft() + QPoint((area.width() - window->width()) / 2, (area.height() - window->height()) / 2));
}
inline void Fit(QWidget* window, const QSize& preferred) { FitInto(window, preferred, AvailableClient(window)); }

inline QSize MainWindowPreferred(const QSize& available)
{
    return QSize(1248,828).boundedTo(available);
}
inline void FitMainWindow(QWidget* window)
{
    const QRect area=AvailableClient(window);
    FitInto(window,MainWindowPreferred(area.size()),area);
}

// Apply to all top-level Qt dialogs as well as the shell. This also covers
// calculator dialogs that are created lazily after login. Screen coordinates
// are Qt logical units: no hard-coded monitor resolution or DPI multiplier.
class Policy : public QObject {
public:
    explicit Policy(QApplication* application, std::function<QRect(QWidget*)> workArea = AvailableClient)
        : QObject(application), m_workArea(workArea) {
        QToolTip::setFont(RemarkStyle::font());
        application->installEventFilter(this);
        auto observe = [this](QScreen* screen) {
            connect(screen, &QScreen::availableGeometryChanged, this, [this](const QRect&) {
                for (auto* window : QApplication::topLevelWidgets()) {
                    if (!window->isVisible() || SystemManaged(window) ||
                        (!qobject_cast<QDialog*>(window) && !qobject_cast<QMainWindow*>(window))) continue;
                    const QRect area=m_workArea(window);
                    if (!area.contains(window->geometry())) FitInto(window,window->size(),area);
                }
            });
        };
        for (auto* screen : application->screens()) observe(screen);
        connect(application, &QGuiApplication::screenAdded, this, observe);
    }
protected:
    bool eventFilter(QObject* object, QEvent* event) override {
        auto* window = qobject_cast<QWidget*>(object);
        // A field's inline QSS outranks the application stylesheet and is
        // inherited by its tip. Apply the rule to the tip itself, including
        // when Qt reuses it for a new field with a different local style.
        if (window && window->windowType()==Qt::ToolTip && window->objectName()!="fullHoverRemark" &&
            (event->type()==QEvent::Polish || event->type()==QEvent::StyleChange || event->type()==QEvent::FontChange || event->type()==QEvent::Show)) {
            if (m_tipStyling) return false;
            m_tipStyling=true;
            const auto style=QStringLiteral("QToolTip{color:#FFFFFF;background:#26313C;"
                                            "border:1px solid #26313C;padding:5px 7px;opacity:230;")+RemarkStyle::fontRule()+"}";
            if (window->styleSheet()!=style) window->setStyleSheet(style);
            if (window->font()!=RemarkStyle::font()) window->setFont(RemarkStyle::font());
            m_tipStyling=false;
            return false;
        }
        if (m_adjusting || !window || !window->isWindow() ||
            (!qobject_cast<QDialog*>(window) && !qobject_cast<QMainWindow*>(window))) return false;
        // QMessageBox recalculates its own grid during show. Moving it to a
        // scroll area on an intermediate resize can hide every action button.
        if (window->property("customerPrompt").toBool()
                && (window->inherits("QMessageBox") || window->objectName()=="inputFeedback")) return false;
        // Windows owns the layout of native file/print/font/color pickers.
        for(const char* native : {"QFileDialog","QPrintDialog","QFontDialog","QColorDialog"})
            if(window->inherits(native))return false;
        if (event->type() != QEvent::Show && event->type() != QEvent::ScreenChangeInternal && event->type() != QEvent::Resize)
            return false;
        if (window->windowHandle() && !window->property("adaptiveScreenConnected").toBool()) {
            window->setProperty("adaptiveScreenConnected", true);
            connect(window->windowHandle(), &QWindow::screenChanged, window, [window](QScreen*) { Fit(window, window->size()); });
        }
        if (SystemManaged(window)) return false;
        m_adjusting = true;
        const QRect area = m_workArea(window);
        if (qobject_cast<QDialog*>(window) && !window->property("adaptiveDialog").toBool() &&
            (window->minimumSizeHint().width() > area.width() || window->minimumSizeHint().height() > area.height() ||
             window->width() > area.width() || window->height() > area.height())) {
            window->setProperty("adaptiveDialog", true);
            auto* content = new QWidget;
            if(window->layout())content->setLayout(window->layout());
            else {
                // Preserve the coordinate canvas of older designer dialogs.
                content->setMinimumSize(window->size().expandedTo(window->minimumSize()));
                const auto children=window->findChildren<QWidget*>(QString(),Qt::FindDirectChildrenOnly);
                for(auto* child:children)if(!child->isWindow()) {
                    const bool hidden=child->isHidden();const QRect geometry=child->geometry();
                    child->setParent(content);child->setGeometry(geometry);if(!hidden)child->show();
                }
            }
            auto* layout = new QVBoxLayout(window);
            layout->setContentsMargins(0, 0, 0, 0);
            layout->addWidget(Viewport(content, window, "adaptiveDialogViewport"));
            window->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
        }
        if (window->minimumWidth() > area.width() || window->minimumHeight() > area.height())
            window->setMinimumSize(window->minimumSize().boundedTo(area.size()));
        if (window->width() > area.width() || window->height() > area.height())
            FitInto(window, window->size(), area);
        m_adjusting = false;
        return false;
    }
private:
    std::function<QRect(QWidget*)> m_workArea;
    bool m_tipStyling = false;
    bool m_adjusting = false;
};
}
#endif
