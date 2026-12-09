#pragma once

#include <QEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QStyleOptionFocusRect>
#include <QVariantAnimation>
#ifdef Q_OS_WIN
#include <qt_windows.h>
#endif

namespace ReportMotion {

inline bool enabled()
{
#ifdef Q_OS_WIN
    BOOL animations = TRUE;
    if (SystemParametersInfoW(0x1042 /* SPI_GETCLIENTAREAANIMATION */, 0, &animations, 0))
        return animations != FALSE;
#endif
    return true;
}

class Reveal : public QVariantAnimation {
public:
    Reveal(QWidget* target, int duration) : QVariantAnimation(target)
    {
        setObjectName("reportMotionTimeline");
        setDuration(duration);
        setStartValue(0.0);
        setEndValue(1.0);
        connect(this, &QVariantAnimation::valueChanged, target, QOverload<>::of(&QWidget::update));
    }
    void showOnce()
    {
        stop();
        if (enabled()) start();
        else finish();
    }
    void finish() { stop(); setCurrentTime(duration()); }
    qreal fraction() const { return currentValue().toReal(); }
};

// Frames are arranged in eight columns. Each sheet contains only decoration;
// the original moving caption pixels never reach the paint device.
class Artwork {
public:
    Artwork(const QString& id, const QSize& tile) : m_id(id), m_tile(tile) {}
    void paint(QPainter& painter, const QRectF& dest, int frame) const
    {
        if (m_image.isNull()) m_image.load(":/financial-motion/" + m_id + ".png");
        const QRect source(QPoint((frame % 8) * m_tile.width(), (frame / 8) * m_tile.height()), m_tile);
        painter.setRenderHint(QPainter::SmoothPixmapTransform);
        painter.drawPixmap(dest, m_image, source);
    }
private:
    QString m_id;
    QSize m_tile;
    mutable QPixmap m_image;
};

enum Action { Review, Back, Financial, Tax };
class Button : public QPushButton {
public:
    Button(const QString& caption, Action action, QWidget* parent)
        : QPushButton(caption, parent), m_action(action),
          m_motion(this, (action == Back ? 153 : 117) * 30),
          m_art(QStringList{"report","back","dccwtj","dcswtj"}.at(action),
                action == Back ? QSize(26,24) : QSize(220,action == Review ? 33 : 30))
    {
        // The animated face supplies its own silhouette. Let the parent show
        // through rounded corners instead of drawing the QSS button underneath.
        setStyleSheet("QPushButton:enabled{background:transparent;border-color:transparent;}");
    }
    QRect captionRect() const
    {
        const int widthNeeded = fontMetrics().width(text()) + 4;
        const int arrowSpace = m_action == Back ? 29 : 0;
        return QRect((width()-widthNeeded+arrowSpace)/2, 0, widthNeeded, height());
    }
    QSize sizeHint() const override
    {
        return QPushButton::sizeHint().expandedTo(
            QSize(fontMetrics().width(text()) + (m_action == Back ? 45 : 18), fontMetrics().height()+6));
    }
protected:
    void showEvent(QShowEvent* event) override
    {
        QPushButton::showEvent(event);
        if (isEnabled()) m_motion.showOnce();
    }
    void hideEvent(QHideEvent* event) override
    {
        m_motion.finish();
        QPushButton::hideEvent(event);
    }
    void changeEvent(QEvent* event) override
    {
        QPushButton::changeEvent(event);
        if (event->type() == QEvent::EnabledChange && isVisible()) {
            if (isEnabled()) m_motion.showOnce(); else m_motion.finish();
        }
    }
    void paintEvent(QPaintEvent* event) override
    {
        if (!isEnabled()) { QPushButton::paintEvent(event); return; }
        static const char* const colors[] = {"#0e96fe", "#b5152f", "#2dcc70", "#fe6f00"};
        QColor base(colors[m_action]);
        const QRect title = captionRect();
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        QRectF face = QRectF(rect()).adjusted(1,1,-1,-1);
        if (isDown()) p.translate(0,1);
        const qreal radius = m_action == Back ? face.height()/2 : 4;
        QPainterPath outline;
        outline.addRoundedRect(face,radius,radius);
        p.fillPath(outline,base);
        p.save();
        p.setClipPath(outline);
        // Keep the travelling original glint and returning arrow outside the live caption.
        p.setClipRegion(QRegion(rect()).subtracted(title.adjusted(-3,0,3,0)),Qt::IntersectClip);
        const int frame = qMin(m_motion.duration()/30-1,m_motion.currentTime()/30);
        if (m_action == Back) {
            const QSizeF size = QSizeF(26,24).scaled(24,height()-4,Qt::KeepAspectRatio);
            m_art.paint(p,QRectF(title.left()-4-size.width(),(height()-size.height())/2,size.width(),size.height()),frame);
        } else {
            m_art.paint(p, face, frame);
        }
        p.restore();
        if (underMouse() || isDown()) p.fillPath(outline, QColor(0,0,0,isDown()?35:12));
        p.setPen(Qt::white);
        p.drawText(title, Qt::AlignCenter | Qt::TextSingleLine, text());
        if (hasFocus()) {
            QStyleOptionFocusRect opt;
            opt.initFrom(this);
            opt.rect = rect().adjusted(4,3,-4,-3);
            style()->drawPrimitive(QStyle::PE_FrameFocusRect,&opt,&p,this);
        }
    }
private:
    Action m_action;
    Reveal m_motion;
    Artwork m_art;
};
}
