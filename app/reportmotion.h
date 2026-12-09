#pragma once

#include <QEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QStyleOptionButton>
#include <QStylePainter>
#include <QVariantAnimation>
#ifdef Q_OS_WIN
#include <qt_windows.h>
#endif

namespace ReportMotion {

inline bool enabled()
{
#ifdef Q_OS_WIN
    BOOL clientAnimations = TRUE;
    // Qt 5.9 targets an older Win32 header level which hides the Vista constant.
    const UINT getClientAreaAnimation = 0x1042; // SPI_GETCLIENTAREAANIMATION
    if (SystemParametersInfoW(getClientAreaAnimation, 0, &clientAnimations, 0))
        return clientAnimations != FALSE;
#endif
    return true;
}

class Reveal : public QVariantAnimation {
public:
    explicit Reveal(QWidget* target) : QVariantAnimation(target)
    {
        setObjectName("reportMotionTimeline");
        setDuration(460);
        setStartValue(0.0);
        setEndValue(1.0);
        setEasingCurve(QEasingCurve::OutCubic);
        connect(this, &QVariantAnimation::valueChanged, target, QOverload<>::of(&QWidget::update));
    }

    void showOnce()
    {
        stop();
        if (enabled()) start();
        else finish();
    }
    void finish()
    {
        stop();
        setCurrentTime(duration());
    }
    qreal fraction() const { return currentValue().toReal(); }
};

enum Action { Review, Back, Financial, Tax };

// The style owns keyboard, mouse and icon/caption layout. Only the icon pixmap
// is drawn here; the native button continues to draw its one, current caption.
class Button : public QPushButton {
public:
    Button(const QString& caption, Action action, QWidget* parent)
        : QPushButton(caption, parent), m_action(action), m_reveal(this)
    {
        setIconSize(QSize(20, 20));
        setIcon(iconFor(1.0, palette().color(QPalette::ButtonText)));
    }

protected:
    void showEvent(QShowEvent* event) override
    {
        QPushButton::showEvent(event);
        if (isEnabled()) m_reveal.showOnce();
    }
    void hideEvent(QHideEvent* event) override
    {
        m_reveal.finish();
        QPushButton::hideEvent(event);
    }
    void changeEvent(QEvent* event) override
    {
        QPushButton::changeEvent(event);
        if (event->type() == QEvent::EnabledChange) {
            if (isEnabled() && isVisible()) m_reveal.showOnce();
            else m_reveal.finish();
        }
    }
    void paintEvent(QPaintEvent*) override
    {
        QStyleOptionButton opt;
        initStyleOption(&opt);
        const qreal progress = isEnabled() ? m_reveal.fraction() : 1.0;
        const QColor ink = opt.palette.color(QPalette::ButtonText);
        const qreal scale = devicePixelRatioF();
        if (progress != m_cachedProgress || ink != m_cachedInk || scale != m_cachedScale) {
            m_cachedIcon = iconFor(progress, ink);
            m_cachedProgress = progress;
            m_cachedInk = ink;
            m_cachedScale = scale;
        }
        opt.icon = m_cachedIcon;
        QStylePainter painter(this);
        painter.drawControl(QStyle::CE_PushButton, opt);
    }

private:
    QIcon iconFor(qreal progress, QColor ink) const
    {
        const qreal scale = devicePixelRatioF();
        QPixmap image(qRound(20 * scale), qRound(20 * scale));
        image.fill(Qt::transparent);
        image.setDevicePixelRatio(scale);
        QPainter p(&image);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QPen(ink, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        if (m_action == Back) {
            p.translate((1.0 - progress) * 3, 0);
            QPainterPath arrow;
            arrow.moveTo(9, 4);
            arrow.lineTo(3, 10);
            arrow.lineTo(9, 16);
            p.drawPath(arrow);
            p.drawLine(QPointF(3, 10), QPointF(13 + 4 * progress, 10));
        } else {
            QPainterPath sheet;
            sheet.moveTo(4, 2);
            sheet.lineTo(12, 2);
            sheet.lineTo(16, 6);
            sheet.lineTo(16, 18);
            sheet.lineTo(4, 18);
            sheet.closeSubpath();
            p.drawPath(sheet);
            p.drawLine(QPointF(12, 2), QPointF(12, 6));
            p.drawLine(QPointF(12, 6), QPointF(16, 6));
            if (m_action == Financial) {
                for (int i = 0; i < 3; ++i) {
                    const int x = 7 + 3 * i;
                    p.drawLine(QPointF(x, 15), QPointF(x, 15 - (2 + 2 * i) * progress));
                }
            } else if (m_action == Tax) {
                QPainterPath tick;
                tick.moveTo(6, 12);
                tick.lineTo(8 + 2 * progress, 12 + 2 * progress);
                tick.lineTo(10 + 3 * progress, 14 - 5 * progress);
                p.drawPath(tick);
            } else {
                p.drawLine(QPointF(7, 10), QPointF(9 + 4 * progress, 10));
                p.drawLine(QPointF(7, 14), QPointF(8 + 3 * progress, 14));
            }
        }
        return QIcon(image);
    }
    Action m_action;
    Reveal m_reveal;
    QIcon m_cachedIcon;
    QColor m_cachedInk;
    qreal m_cachedProgress = -1;
    qreal m_cachedScale = 0;
};
}
