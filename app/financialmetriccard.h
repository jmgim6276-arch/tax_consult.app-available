#ifndef FINANCIALMETRICCARD_H
#define FINANCIALMETRICCARD_H

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QProgressBar>
#include <QToolButton>
#include <QVBoxLayout>
#include <QVariant>
#include <QtMath>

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
        auto* numbers = new QHBoxLayout;
        m_value = new QLabel(this);
        m_value->setObjectName("financialOverviewValue");
        m_unit = new QLabel(this);
        m_unit->setObjectName("financialOverviewUnit");
        numbers->addStretch();
        numbers->addWidget(m_value, 0, Qt::AlignBaseline);
        numbers->addWidget(m_unit, 0, Qt::AlignBaseline);
        numbers->addStretch();
        layout->addLayout(numbers);
        layout->addStretch();
        static const char* const colors[] = {"#1689D1", "#B69B00", "#65B500", "#D4169A",
                                             "#198287", "#14A108", "#C58100", "#147AFF"};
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
        m_value->setText(QString::number(displayed, 'f', 2));
        m_unit->setText(percentage ? QStringLiteral("%") : unit);
        m_value->setToolTip(m_value->text() + m_unit->text());
        m_bar->setValue(m_percentage ? qRound(qBound(0.0, value, 1.0) * 1000) : 1000);
        setProperty("hasValue", true);
        setProperty("targetValue", value);
        setProperty("displayValue", displayed);
    }
private:
    const bool m_percentage;
    QLabel* m_value;
    QLabel* m_unit;
    QProgressBar* m_bar;
};
#endif
