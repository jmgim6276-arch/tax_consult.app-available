#pragma once

#include <QKeyEvent>
#include <QHBoxLayout>
#include <QPushButton>
#include <QTextCharFormat>
#include <QStyle>

namespace FooterReading {
inline qreal factor(const QWidget* widget)
{
    const QVariant scale = widget->window()->property("windowReadabilityFactor");
    return scale.isValid() ? qBound(qreal(1), scale.toReal(), qreal(1.5)) : 1;
}

inline QFont font(qreal scale, bool link = true)
{
    QFont result(QStringLiteral("Microsoft YaHei UI"));
    result.setPixelSize(qRound(13 * scale));
    result.setWeight(link ? QFont::DemiBold : QFont::Normal);
    return result;
}

inline QString color() { return QStringLiteral("#1768B3"); }

inline QString linkCss(qreal scale)
{
    // Qt 5.9 maps numeric CSS weights to its QFont scale by dividing by eight.
    return QStringLiteral("font-family:'Microsoft YaHei UI';font-size:%1px;font-weight:%2;color:%3;text-decoration:underline;")
        .arg(font(scale).pixelSize()).arg(int(QFont::DemiBold) * 8).arg(color());
}

inline QString secondaryCss(qreal scale = 1)
{
    return QStringLiteral("font-family:'Microsoft YaHei UI';font-size:%1px;font-weight:normal;color:#596572;")
        .arg(font(scale, false).pixelSize());
}

// Keep a complete link on one line. A narrow panel can add rows without
// changing the tab order or splitting a document title into separate targets.
class Row final : public QHBoxLayout
{
public:
    using QHBoxLayout::QHBoxLayout;

    bool hasHeightForWidth() const override { return true; }
    int heightForWidth(int width) const override { return arrange(QRect(0,0,width,0),false); }
    QSize minimumSize() const override
    {
        int width = 0, height = 0;
        for (int i=0; i<count(); ++i) {
            auto* item = itemAt(i);
            if (!item->widget() || item->isEmpty()) continue;
            width = qMax(width, item->minimumSize().width());
            height = qMax(height, item->minimumSize().height());
        }
        const auto margins = contentsMargins();
        return QSize(width + margins.left() + margins.right(), height + margins.top() + margins.bottom());
    }
    void setGeometry(const QRect& rect) override
    {
        QHBoxLayout::setGeometry(rect);
        if (rect.width() < sizeHint().width()) arrange(rect,true);
    }
private:
    int arrange(const QRect& rect, bool apply) const
    {
        const auto margins = contentsMargins();
        const QRect inner = rect.marginsRemoved(margins);
        const int gap = qMax(4,spacing());
        int x = inner.left(), y = inner.top(), height = 0;
        for (int i=0; i<count(); ++i) {
            auto* item = itemAt(i);
            if (!item->widget() || item->isEmpty()) continue;
            QSize size = item->sizeHint().expandedTo(item->minimumSize());
            if (height && x + size.width() > inner.left() + inner.width()) {
                x = inner.left();
                y += height + gap;
                height = 0;
            }
            if (apply) item->setGeometry(QRect(QPoint(x,y),size));
            x += size.width() + gap;
            height = qMax(height, size.height());
        }
        return y - rect.top() + height + margins.bottom();
    }
};

enum class Alignment { Center, Left, Diagram };

class ButtonStyle final : public QObject
{
public:
    ButtonStyle(QPushButton* button, Alignment placement)
        : QObject(button), target(button), alignment(placement),
          baseMinimum(button->minimumHeight()), baseMaximum(button->maximumHeight())
    {
        target->setProperty("footerReadingLink", true);
        target->setFocusPolicy(Qt::StrongFocus);
        target->setAutoDefault(false);
        target->installEventFilter(this);
        refresh();
    }

    void refresh()
    {
        const qreal scale = factor(target);
        const QString css = QStringLiteral("QPushButton{%1background:transparent;border:1px solid transparent;"
            "border-radius:2px;padding:0 1px;%2}QPushButton:hover:enabled{color:#104C86;}"
            "QPushButton:focus{border:1px dotted #1768B3;}"
            "QPushButton:disabled{color:#596572;text-decoration:none;}")
            .arg(linkCss(scale), alignment == Alignment::Center ? QString() : QStringLiteral("text-align:left;"));
        if (target->styleSheet() != css) target->setStyleSheet(css);
        target->setCursor(target->isEnabled() ? Qt::PointingHandCursor : Qt::ArrowCursor);
        if (alignment != Alignment::Diagram) {
            const int height = qMax(qRound(22 * scale), QFontMetrics(font(scale)).height() + 4);
            const int maximum = baseMaximum == QWIDGETSIZE_MAX ? baseMaximum : qMax(height, baseMaximum);
            target->setMaximumHeight(maximum);
            target->setMinimumHeight(qMax(baseMinimum, height));
        }
    }

protected:
    bool eventFilter(QObject*, QEvent* ev) override
    {
        if (ev->type() == QEvent::Show || ev->type() == QEvent::EnabledChange) refresh();
        if (ev->type() == QEvent::KeyPress) {
            auto* key = static_cast<QKeyEvent*>(ev);
            if (key->modifiers() == Qt::NoModifier && (key->key() == Qt::Key_Return || key->key() == Qt::Key_Enter)) {
                if (target->isEnabled() && !key->isAutoRepeat()) target->click();
                return true;
            }
        }
        return false;
    }
private:
    QPushButton* target;
    Alignment alignment;
    int baseMinimum, baseMaximum;
};

inline void styleLink(QPushButton* button, Alignment placement = Alignment::Center)
{
    if (!button->property("footerReadingLink").toBool()) new ButtonStyle(button, placement);
}

inline void refreshLinks(QWidget* root)
{
    for (auto* button : root->findChildren<QPushButton*>()) {
        if (button->window() != root->window() || !button->property("footerReadingLink").toBool()) continue;
        for (auto* child : button->children())
            if (auto* style = dynamic_cast<ButtonStyle*>(child)) { style->refresh(); break; }
    }
}
}
