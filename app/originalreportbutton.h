#pragma once
#include "externalhelpassets.h"
#include "oncegifmovie.h"
#include <QPainter>
#include <QPushButton>
#include <QStyleOptionFocusRect>

// The original artwork contains its caption. Keep the native button for input,
// accessibility, the disabled state and the temporary export-progress caption.
class OriginalReportButton : public QPushButton {
public:
    OriginalReportButton(const QString& caption, const QString& id, QWidget* parent)
        : QPushButton(caption,parent), normalCaption(caption),
          movie(ExternalHelpAssets::path(":/original-help/" + id + ".gif"),this) {
        movie.setObjectName("reportMovie_" + id);
        connect(&movie,&QMovie::frameChanged,this,[this](int) { update(); });
    }
protected:
    void showEvent(QShowEvent* event) override {
        QPushButton::showEvent(event);
        if (isEnabled()) movie.playOrResume();
    }
    void hideEvent(QHideEvent* event) override {
        movie.setPaused(true);
        QPushButton::hideEvent(event);
    }
    void changeEvent(QEvent* event) override {
        QPushButton::changeEvent(event);
        if (event->type() == QEvent::EnabledChange && isVisible()) {
            if (isEnabled()) movie.playOrResume();
            else movie.setPaused(true);
        }
    }
    void paintEvent(QPaintEvent* event) override {
        if (!isEnabled() || text()!=normalCaption || movie.currentPixmap().isNull()) {
            QPushButton::paintEvent(event);
            return;
        }
        QPainter painter(this);
        const QPixmap frame = movie.currentPixmap();
        const QSize size = frame.size().scaled(this->size(),Qt::KeepAspectRatio);
        QRect area(QPoint(),size);
        area.moveCenter(rect().center());
        if (isDown()) area.translate(0,1);
        painter.setRenderHint(QPainter::SmoothPixmapTransform);
        painter.drawPixmap(area,frame);
        if (hasFocus()) {
            QStyleOptionFocusRect opt;
            opt.initFrom(this);
            opt.rect=area.adjusted(3,3,-3,-3);
            style()->drawPrimitive(QStyle::PE_FrameFocusRect,&opt,&painter,this);
        }
    }
private:
    QString normalCaption;
    OnceGifMovie movie;
};
