#ifndef FINANCIALMETRICCARD_H
#define FINANCIALMETRICCARD_H

#include "reportmotion.h"
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QProgressBar>
#include <QToolButton>
#include <QVBoxLayout>
#include <QVariant>
#include <QtMath>

// This widget owns only the illustration column. Label/value/unit are actual
// sibling widgets, so neither high-DPI painting nor long values can overlap it.
class FinancialMetricGlyph : public QWidget
{
public:
    FinancialMetricGlyph(int index, QColor ink, QWidget* parent)
        : QWidget(parent), m_ratio(index >= 5), m_ink(ink), m_reveal(this)
    {
        setObjectName("financialOverviewGlyph");
        setFixedSize(32, 32);
        setAttribute(Qt::WA_TransparentForMouseEvents);
    }
    void setMetric(double value)
    {
        m_target = qBound(0.0, value, 1.0);
        m_hasValue = true;
        if (isVisible()) m_reveal.showOnce();
        update();
    }
    void clear()
    {
        m_hasValue = false;
        m_target = 0;
        m_reveal.finish();
        update();
    }
protected:
    void showEvent(QShowEvent* e) override
    {
        QWidget::showEvent(e);
        if (m_hasValue) m_reveal.showOnce();
    }
    void hideEvent(QHideEvent* event) override
    {
        m_reveal.finish();
        QWidget::hideEvent(event);
    }
    void paintEvent(QPaintEvent*) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const QColor track("#D8E2EB");
        if (m_ratio) {
            const QRectF ring(3.5, 3.5, 25, 25);
            p.setPen(QPen(track, 3.1));
            p.drawEllipse(ring);
            const qreal arc = 360 * m_target * m_reveal.fraction();
            if (m_hasValue && arc > 0) {
                p.setPen(QPen(m_ink, 3.1, Qt::SolidLine, Qt::RoundCap));
                p.drawArc(ring, 90 * 16, -qRound(arc * 16));
            }
        } else {
            p.setPen(QPen(m_hasValue ? m_ink : track, 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            const qreal progress = m_hasValue ? m_reveal.fraction() : 0;
            p.drawRoundedRect(QRectF(5.5, 4.5, 21, 23), 2, 2);
            p.drawLine(QPointF(10, 10), QPointF(14 + 7 * progress, 10));
            p.drawLine(QPointF(10, 16), QPointF(13 + 8 * progress, 16));
            p.drawLine(QPointF(10, 22), QPointF(12 + 4 * progress, 22));
        }
    }
private:
    const bool m_ratio;
    QColor m_ink;
    ReportMotion::Reveal m_reveal;
    bool m_hasValue = false;
    double m_target = 0;
};

class FinancialMetricCard : public QFrame
{
public:
    FinancialMetricCard(int index, const QString& title, QWidget* parent)
        : QFrame(parent), m_percentage(index >= 5)
    {
        setObjectName("financialOverviewCard");
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        auto* layout = new QVBoxLayout(this);
        layout->setContentsMargins(9, 6, 9, 6);
        layout->setSpacing(4);
        auto* heading = new QHBoxLayout;
        auto* name = new QLabel(title, this);
        name->setObjectName("financialOverviewLabel");
        name->setTextFormat(Qt::PlainText);
        name->setWordWrap(true);
        heading->addWidget(name, 1);
        auto* help = new QToolButton(this);
        help->setText(QStringLiteral("?"));
        help->setAccessibleName(title + QStringLiteral("计算口径"));
        const QStringList formulas = {QStringLiteral("利润表本期营业收入"), QStringLiteral("利润表本期营业成本"),
            QStringLiteral("利润表本期税金及附加，不代表全部已缴税款"), QStringLiteral("销售、管理、研发和财务费用合计"),
            QStringLiteral("利润表本期利润总额"), QStringLiteral("营业利润 ÷ 营业收入"),
            QStringLiteral("（营业收入－营业成本）÷ 营业收入"), QStringLiteral("净利润 ÷ 营业收入")};
        help->setToolTip(formulas.at(index));
        heading->addWidget(help, 0, Qt::AlignTop);
        layout->addLayout(heading);
        layout->addStretch();
        static const char* const colors[] = {"#1689D1", "#B69B00", "#65B500", "#D4169A",
                                             "#198287", "#14A108", "#C58100", "#147AFF"};
        auto* numbers = new QHBoxLayout;
        numbers->setSpacing(4);
        m_glyph = new FinancialMetricGlyph(index, QColor(colors[index]), this);
        numbers->addWidget(m_glyph, 0, Qt::AlignVCenter);
        numbers->addStretch();
        m_value = new QLabel(this);
        m_value->setObjectName("financialOverviewValue");
        m_unit = new QLabel(this);
        m_unit->setObjectName("financialOverviewUnit");
        numbers->addWidget(m_value, 0, Qt::AlignBaseline);
        numbers->addWidget(m_unit, 0, Qt::AlignBaseline);
        layout->addLayout(numbers);
        layout->addStretch();
        m_bar = new QProgressBar(this);
        m_bar->setObjectName("financialOverviewBar");
        m_bar->setRange(0, 1000);
        m_bar->setFixedHeight(6);
        m_bar->setTextVisible(false);
        m_bar->setAccessibleName(title);
        m_bar->setStyleSheet(QStringLiteral("QProgressBar{border:0;background:#E8EDF1;}"
            "QProgressBar::chunk{background:%1;}").arg(QString::fromLatin1(colors[index])));
        layout->addWidget(m_bar);
        Clear();
    }

    void Clear()
    {
        m_glyph->clear();
        m_value->setText(QStringLiteral("—"));
        m_unit->clear();
        m_value->setToolTip(QString());
        m_bar->setValue(0);
        setProperty("hasValue", false);
        setProperty("targetValue", QVariant());
        setProperty("displayValue", QVariant());
    }

    void SetValue(double value, bool percentage, const QString& unit)
    {
        const double displayed = percentage ? value * 100.0 : value;
        if (!qIsFinite(displayed)) {
            Clear();
            return;
        }
        const bool changed = !property("hasValue").toBool() || property("targetValue").toDouble() != value;
        m_value->setText(QString::number(displayed, 'f', 2));
        m_unit->setText(percentage ? QStringLiteral("%") : unit);
        m_value->setToolTip(m_value->text() + m_unit->text());
        m_bar->setValue(m_percentage ? qRound(qBound(0.0, value, 1.0) * 1000) : 1000);
        setProperty("hasValue", true);
        setProperty("targetValue", value);
        setProperty("displayValue", displayed);
        if (changed) m_glyph->setMetric(value);
    }
private:
    const bool m_percentage;
    QLabel* m_value;
    QLabel* m_unit;
    QProgressBar* m_bar;
    FinancialMetricGlyph* m_glyph;
};
#endif
