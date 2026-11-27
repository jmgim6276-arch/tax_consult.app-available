#ifndef FINANCIALMETRICCARD_H
#define FINANCIALMETRICCARD_H

#include "externalhelpassets.h"
#include <QFrame>
#include <QFontMetrics>
#include <QLabel>
#include <QMovie>
#include <QPainter>
#include <QPainterPath>
#include <QResizeEvent>
#include <QToolButton>
#include <QVariantAnimation>
#include <QtMath>

class FinancialMetricCard : public QFrame
{
public:
    FinancialMetricCard(int index, const QString& title, QWidget* parent)
        : QFrame(parent), m_index(index), m_title(title), m_animation(this)
    {
        setObjectName("financialOverviewCard");
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        const QStringList colors = {QStringLiteral("#1689D1"), QStringLiteral("#B69B00"),
            QStringLiteral("#65B500"), QStringLiteral("#D4169A"), QStringLiteral("#FFFFFF"),
            QStringLiteral("#14CA08"), QStringLiteral("#F49B00"), QStringLiteral("#147AFF")};
        const QStringList ids = {"cwtj","cwtj","cwtj","cwtj","lrje","bfbgreen","bfbyellow","bfbblue"};
        m_original = new QMovie(ExternalHelpAssets::path(":/original-help/" + ids.at(index) + ".gif"),"gif",this);
        m_original->setObjectName("financialMovie_" + ids.at(index));
        connect(m_original,&QMovie::frameChanged,this,[this](int frame) {
            if (m_index >= 5 && frame >= RatioFrame()) m_original->setPaused(true);
            update();
        });
        m_color = QColor(colors.at(index));
        const QStringList textColors = {QStringLiteral("#087ABD"), QStringLiteral("#8B7200"),
            QStringLiteral("#3D8600"), QStringLiteral("#C4148D"), QStringLiteral("#FFFFFF"),
            QStringLiteral("#118500"), QStringLiteral("#B85C00"), QStringLiteral("#1264CB")};
        m_textColor = QColor(textColors.at(index));
        m_name = new QLabel(title, this);
        m_name->setObjectName("financialOverviewLabel");
        m_name->setTextFormat(Qt::PlainText);
        m_value = new QLabel(QStringLiteral("—"), this);
        m_value->setObjectName("financialOverviewValue");
        m_value->setAlignment(Qt::AlignCenter);
        m_value->setStyleSheet(QStringLiteral("background:transparent;color:%1;font-size:28px;font-weight:700;")
                              .arg(m_textColor.name()));
        m_unit = new QLabel(this);
        m_unit->setObjectName("financialOverviewUnit");
        m_unit->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        m_unit->setStyleSheet(QStringLiteral("background:transparent;color:%1;font-size:13px;").arg(m_textColor.name()));
        m_help = new QToolButton(this);
        m_help->setText(QStringLiteral("?"));
        m_help->setAccessibleName(title + QStringLiteral("计算口径"));
        m_help->setStyleSheet(QStringLiteral("QToolButton{background:#EC3842;color:white;border:0;border-radius:7px;font-size:11px;font-weight:bold;}"));
        const QStringList formulas = {QStringLiteral("利润表本期营业收入"), QStringLiteral("利润表本期营业成本"),
            QStringLiteral("利润表本期税金及附加，不代表全部已缴税款"), QStringLiteral("销售、管理、研发和财务费用合计"),
            QStringLiteral("利润表本期利润总额"), QStringLiteral("营业利润 ÷ 营业收入"),
            QStringLiteral("（营业收入－营业成本）÷ 营业收入"), QStringLiteral("净利润 ÷ 营业收入")};
        m_help->setToolTip(formulas.at(index));
        if (index == 4) setToolTip(QStringLiteral("柱形与箭头为利润模块示意图，不代表历史数据或增长趋势。"));
        m_animation.setDuration(1400);
        m_animation.setEasingCurve(QEasingCurve::OutCubic);
        connect(&m_animation, &QVariantAnimation::valueChanged, this, [this](const QVariant& value) {
            m_progress = value.toDouble();
            const double displayed = m_amount * m_progress;
            m_value->setText(QString::number(displayed, 'f', 2));
            setProperty("displayValue", displayed);
            PositionContent();
            update();
        });
        Clear();
    }

    void Clear()
    {
        m_animation.stop();
        m_hasValue = false;
        m_progress = 0.0;
        m_value->setText(QStringLiteral("—"));
        m_unit->clear();
        if (m_index >= 5 && m_original->isValid()) { m_original->stop(); m_original->jumpToFrame(0); }
        m_value->setToolTip(QString());
        setProperty("hasValue", false);
        setProperty("targetValue", QVariant());
        PositionContent();
        update();
    }

    void SetValue(double amount, bool percentage, const QString& unit)
    {
        if (!qIsFinite(amount)) { Clear(); return; }
        m_animation.stop();
        m_hasValue = true;
        m_amount = percentage ? amount * 100.0 : amount;
        m_unit->setText(percentage ? QStringLiteral("%") : unit);
        PositionContent();
        m_value->setToolTip(QString::number(m_amount, 'f', 2) + m_unit->text());
        setProperty("hasValue", true);
        setProperty("targetValue", amount);
        m_animation.setStartValue(0.0);
        m_animation.setEndValue(1.0);
        m_animation.start();
        if (isVisible() && m_index >= 5 && m_original->isValid()) {
            m_original->stop();
            m_original->start();
        }
    }

protected:
    void showEvent(QShowEvent* event) override {
        QFrame::showEvent(event);
        if (m_original->isValid() && (m_index < 5 || m_hasValue)) m_original->start();
    }
    void hideEvent(QHideEvent* event) override {
        m_original->setPaused(true);
        QFrame::hideEvent(event);
    }
    void resizeEvent(QResizeEvent* event) override
    {
        QFrame::resizeEvent(event);
        PositionContent();
    }

    void PositionContent()
    {
        const bool ratio = m_index >= 5;
        const bool centered = ratio || m_index == 4;
        m_name->setStyleSheet(QStringLiteral("background:transparent;color:%1;font-size:14px;")
                             .arg(m_index == 4 ? QStringLiteral("white") : QStringLiteral("#363636")));
        const int labelWidth = QFontMetrics(m_name->font()).width(m_title) + 2;
        int labelLeft = centered ? (width() - labelWidth - 20) / 2 : 16;
        int labelTop = ratio ? height() / 2 + 20 : m_index == 4 ? height() - 32 : 9;
        if (m_original->isValid()) {
            labelTop = ratio ? qRound(height()*0.60)-12 : m_index == 4 ? qRound(height()*0.89)-12 : qRound(height()*0.11)-12;
            labelLeft = centered ? (width()-labelWidth)/2 : qRound(width()*0.065);
            m_name->setStyleSheet(m_index == 4 ? "background:#46bfc2;color:white;font-size:14px;" :
                "background:white;color:#363636;font-size:14px;");
        }
        m_name->setGeometry(labelLeft, labelTop, labelWidth, 25);
        m_name->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        if (ratio)
        {
            const int numberWidth = QFontMetrics(m_value->font()).width(m_value->text()) + 4;
            const int unitWidth = m_unit->text().isEmpty() ? 0 : QFontMetrics(m_unit->font()).width(m_unit->text()) + 2;
            const int left = (width() - numberWidth - unitWidth - 6) / 2;
            m_value->setGeometry(left, height() / 2 - 22, numberWidth, 42);
            m_unit->setGeometry(left + numberWidth + 6, height() / 2 - 11, unitWidth, 24);
        }
        else
        {
            m_value->setGeometry(15, m_index == 4 ? 22 : 52, width() - 30, 42);
            m_unit->setGeometry(width() - 48, m_index == 4 ? 29 : 61, 33, 24);
        }
        m_help->setGeometry(labelLeft + labelWidth + 6, labelTop + 6, 14, 14);
    }

    void paintEvent(QPaintEvent*) override
    {
        QPainter painter(this);
        if (!m_original->currentPixmap().isNull()) {
            const QPixmap frame = m_original->currentPixmap();
            QRect crop = frame.rect();
            if (m_index < 4) {
                const int start = qRound(m_index * frame.width()/4.0);
                crop = QRect(start,0,qRound((m_index+1)*frame.width()/4.0)-start,frame.height());
            }
            painter.setRenderHint(QPainter::SmoothPixmapTransform);
            painter.drawPixmap(rect(),frame,crop);
            return;
        }
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(QPen(QColor("#DDDDDD"), 1));
        painter.setBrush(m_index == 4 ? QColor("#198287") : QColor(Qt::white));
        painter.drawRoundedRect(QRectF(0.5, 0.5, width() - 1.0, height() - 1.0), 6, 6);
        if (m_index < 4)
        {
            QPainterPath clip;
            clip.addRoundedRect(QRectF(1, 1, width() - 2, height() - 2), 5, 5);
            painter.setClipPath(clip);
            QPainterPath wave;
            const double baseline = height() - 48;
            wave.moveTo(0, height());
            for (int position = 0; position <= width(); ++position)
                wave.lineTo(position, baseline - 6.0 * qSin(position * (0.065 + m_index * 0.005)
                            + m_progress * 5.0) - 3.0 * qSin(position * 0.03));
            wave.lineTo(width(), height());
            wave.closeSubpath();
            QLinearGradient gradient(0, baseline - 12, 0, height());
            QColor tint = m_color; tint.setAlpha(95);
            gradient.setColorAt(0, tint);
            tint.setAlpha(0); gradient.setColorAt(1, tint);
            painter.setBrush(gradient);
            painter.setPen(QPen(m_color.lighter(140), 1));
            painter.drawPath(wave);
            painter.setClipping(false);
            painter.setPen(QPen(m_color, 2));
            const QRectF icon(width() - 39, 10, 23, 27);
            painter.setBrush(m_color.lighter(170));
            if (m_index == 0)
            {
                QPainterPath bag;
                bag.moveTo(icon.left() + 7, icon.top() + 6);
                bag.lineTo(icon.right() - 7, icon.top() + 6);
                bag.cubicTo(icon.right() + 4, icon.bottom(), icon.right() + 1, icon.bottom() + 2, icon.center().x(), icon.bottom());
                bag.cubicTo(icon.left() - 1, icon.bottom() + 2, icon.left() - 4, icon.bottom(), icon.left() + 7, icon.top() + 6);
                painter.drawPath(bag);
                painter.drawLine(QPointF(icon.left() + 7, icon.top() + 3), QPointF(icon.right() - 7, icon.top() + 3));
                painter.drawLine(QPointF(icon.center().x(), icon.top()), QPointF(icon.center().x(), icon.top() + 4));
                QFont symbol = font(); symbol.setPixelSize(15); symbol.setBold(true); painter.setFont(symbol);
                painter.setPen(m_textColor);
                painter.drawText(icon.adjusted(0, 7, 0, 0), Qt::AlignCenter, QStringLiteral("¥"));
            }
            else if (m_index == 1)
            {
                painter.drawRoundedRect(icon, 3, 3);
                painter.fillRect(icon.adjusted(6, -2, -6, -22), m_color);
                painter.setPen(QPen(Qt::white, 2));
                for (int line = 0; line < 3; ++line)
                    painter.drawLine(QPointF(icon.left() + 4, icon.top() + 7 + line * 5),
                                     QPointF(icon.right() - 4, icon.top() + 7 + line * 5));
            }
            else if (m_index == 2)
            {
                painter.drawRect(icon.adjusted(-3, 9, -3, -1));
                painter.drawRoundedRect(icon.adjusted(3, 0, 3, -8), 2, 2);
                QFont symbol = font(); symbol.setPixelSize(9); symbol.setBold(true); painter.setFont(symbol);
                painter.setPen(m_textColor);
                painter.drawText(icon.adjusted(3, 0, 3, -8), Qt::AlignCenter, QStringLiteral("TAX"));
                painter.setPen(QPen(m_color, 2));
                painter.drawEllipse(QRectF(icon.right() - 8, icon.bottom() - 9, 11, 11));
            }
            else
            {
                painter.drawRoundedRect(icon, 3, 3);
                painter.fillRect(icon.adjusted(4, 4, -4, -18), Qt::white);
                painter.setPen(Qt::NoPen); painter.setBrush(Qt::white);
                for (int key = 0; key < 6; ++key)
                    painter.drawRect(QRectF(icon.left() + 4 + key % 2 * 9, icon.top() + 13 + key / 2 * 4, 5, 2));
            }
        }
        else if (m_index == 4)
        {
            painter.setPen(QPen(Qt::white, 3));
            const double bottom = height() - 41;
            const double left = width() * 0.17;
            const double span = width() * 0.66;
            painter.drawLine(QPointF(left, bottom), QPointF(left + span, bottom));
            for (int bar = 0; bar < 6; ++bar)
            {
                const double barHeight = (20 + (bar % 3) * 13 + bar * 3) * (m_hasValue ? m_progress : 1.0);
                painter.fillRect(QRectF(left + 10 + bar * span / 6, bottom - barHeight, span / 13, barHeight), Qt::white);
            }
            QPainterPath trend;
            trend.moveTo(left + 4, bottom - 27);
            trend.lineTo(left + span * 0.34, bottom - 55);
            trend.lineTo(left + span * 0.62, bottom - 43);
            trend.lineTo(left + span, bottom - 67);
            painter.drawPath(trend);
            painter.drawLine(QPointF(left + span, bottom - 67), QPointF(left + span - 9, bottom - 64));
            painter.drawLine(QPointF(left + span, bottom - 67), QPointF(left + span - 4, bottom - 58));
        }
        else
        {
            const double diameter = qMin(width() - 38, height() - 30);
            const QRectF circle((width() - diameter) / 2, (height() - diameter) / 2, diameter, diameter);
            painter.setBrush(Qt::NoBrush);
            painter.setPen(QPen(QColor("#DDDDDD"), 16));
            painter.drawEllipse(circle);
            if (m_hasValue && m_amount > 0)
            {
                painter.setPen(QPen(m_color, 16));
                painter.drawArc(circle, 90 * 16, -qRound(qMin(m_amount / 100.0, 1.0) * m_progress * 360 * 16));
            }
        }
    }

private:
    int RatioFrame() const {
        // The source ring fills in the first 30 frames, then empties again.
        return m_hasValue ? qRound(qBound(0.0,m_amount,100.0)*0.30) : 0;
    }
    QMovie* m_original;
    int m_index;
    QString m_title;
    QColor m_color;
    QColor m_textColor;
    QLabel* m_name;
    QLabel* m_value;
    QLabel* m_unit;
    QToolButton* m_help;
    QVariantAnimation m_animation;
    bool m_hasValue = false;
    double m_amount = 0.0;
    double m_progress = 0.0;
};

#endif
