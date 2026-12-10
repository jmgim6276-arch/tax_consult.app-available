#pragma once

#include "reportmotion.h"
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QToolButton>
#include <QVBoxLayout>
#include <QtMath>

class FinancialArtwork : public QWidget
{
public:
    FinancialArtwork(const QString& id, QSize tile, bool stretch, int frames,
                     ReportMotion::Reveal& clock, QWidget* parent)
        : QWidget(parent), m_sheet(id,tile), m_tile(tile), m_stretch(stretch),
          m_frames(frames), m_clock(clock)
    {
        setAttribute(Qt::WA_TransparentForMouseEvents);
        connect(&clock,&QVariantAnimation::valueChanged,this,QOverload<>::of(&QWidget::update));
    }
protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter painter(this);
        QRect area = rect();
        if (!m_stretch) {
            area.setSize(m_tile.scaled(size(),Qt::KeepAspectRatio));
            area.moveCenter(rect().center());
        }
        m_sheet.paint(painter,area,qMin(m_frames-1,int(m_clock.fraction()*m_frames)));
    }
private:
    ReportMotion::Artwork m_sheet;
    QSize m_tile;
    bool m_stretch;
    int m_frames;
    ReportMotion::Reveal& m_clock;
};

class FinancialMetricCard : public QFrame
{
public:
    FinancialMetricCard(int index, const QString& title, QWidget* parent)
        : QFrame(parent), m_index(index), m_motion(this,index<4?2000:index==4?1800:900),
          m_counter(this)
    {
        setObjectName("financialOverviewCard");
        setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
        auto* outer = new QVBoxLayout(this);
        outer->setContentsMargins(4,3,4,3);
        outer->setSpacing(1);
        auto* heading = new QHBoxLayout;
        heading->setSpacing(4);
        m_name = new QLabel(title,this);
        m_name->setObjectName("financialOverviewLabel");
        m_name->setTextFormat(Qt::PlainText);
        m_name->setSizePolicy(QSizePolicy::Maximum,QSizePolicy::Preferred);
        heading->addWidget(m_name);
        m_help = new QToolButton(this);
        m_help->setText(QStringLiteral("?"));
        m_help->setAccessibleName(title + QStringLiteral("计算口径"));
        m_help->setFixedSize(15,15);
        m_help->setStyleSheet("QToolButton{background:#ec3842;color:white;border:0;border-radius:7px;font-size:11px;font-weight:bold;padding:0}");
        const QStringList formulas = {QStringLiteral("利润表本期营业收入"), QStringLiteral("利润表本期营业成本"),
            QStringLiteral("利润表本期税金及附加，不代表全部已缴税款"), QStringLiteral("销售、管理、研发和财务费用合计"),
            QStringLiteral("利润表本期利润总额"), QStringLiteral("营业利润 ÷ 营业收入"),
            QStringLiteral("（营业收入－营业成本）÷ 营业收入"), QStringLiteral("净利润 ÷ 营业收入")};
        m_help->setToolTip(formulas.at(index));
        heading->addWidget(m_help,0,Qt::AlignVCenter);
        auto* numbers = new QHBoxLayout;
        numbers->setSpacing(4);
        numbers->setAlignment(Qt::AlignCenter);
        m_value = new QLabel(this);
        m_value->setObjectName("financialOverviewValue");
        m_value->setAlignment(Qt::AlignCenter);
        m_unit = new QLabel(this);
        m_unit->setObjectName("financialOverviewUnit");
        static const char* const ink[] = {"#087abd","#8b7200","#3d8600","#c4148d","#ffffff","#118500","#b85c00","#1264cb"};
        const QString color = QString::fromLatin1(ink[index]);
        m_value->setStyleSheet("background:transparent;color:"+color+";font-size:25px;font-weight:700");
        m_unit->setStyleSheet("background:transparent;color:"+color+";font-size:13px");
        numbers->addWidget(m_value,0,Qt::AlignVCenter);
        numbers->addWidget(m_unit,0,Qt::AlignVCenter);
        m_name->setStyleSheet(index==4 ? "background:transparent;color:white;font-size:13px" :
                                          "background:transparent;color:#363636;font-size:13px");
        if (index<4) {
            heading->setContentsMargins(4,0,2,0);
            heading->addStretch();
            auto* icon = new FinancialArtwork("icon-"+QString::number(index),QSize(47,37),false,50,m_motion,this);
            icon->setFixedSize(35,29);
            icon->setObjectName("financialOverviewIcon");
            heading->addWidget(icon);
            outer->addLayout(heading);
            outer->addLayout(numbers,2);
            auto* wave = new FinancialArtwork("wave-"+QString::number(index),QSize(243,68),true,50,m_motion,this);
            wave->setObjectName("financialOverviewGlyph");
            wave->setMinimumHeight(24);
            outer->addWidget(wave,2);
        } else if (index==4) {
            setStyleSheet("QFrame#financialOverviewCard{background:#44c4c6;border:1px solid #dadada;border-radius:6px}");
            setToolTip(QStringLiteral("柱形与箭头为利润模块示意图，不代表历史数据或增长趋势。"));
            heading->setAlignment(Qt::AlignCenter);
            outer->addLayout(numbers,2);
            auto* chart = new FinancialArtwork("profit",QSize(199,93),false,60,m_motion,this);
            chart->setObjectName("financialOverviewGlyph");
            chart->setMinimumHeight(24);
            outer->addWidget(chart,4);
            outer->addLayout(heading);
        } else {
            // Both text rows fit inside the circle's inscribed area. Its grey track
            // and foreground arc are painted strictly outside that reserved box.
            outer->setAlignment(Qt::AlignCenter);
            heading->setAlignment(Qt::AlignCenter);
            outer->addLayout(numbers);
            outer->addLayout(heading);
        }
        m_counter.setDuration(1400);
        m_counter.setEasingCurve(QEasingCurve::OutCubic);
        m_counter.setStartValue(0.0);
        m_counter.setEndValue(1.0);
        connect(&m_counter,&QVariantAnimation::valueChanged,this,[this](const QVariant& t) {
            display(m_amount*t.toDouble());
        });
        Clear();
    }

    QSize minimumSizeHint() const override
    {
        QSize hint=QFrame::minimumSizeHint();
        if (m_index>=5) {
            const int d=qCeil(qSqrt(double(hint.width())*hint.width()+double(hint.height())*hint.height())*82/63)+4;
            hint=hint.expandedTo(QSize(d,d));
        }
        return hint;
    }

    void Clear()
    {
        m_counter.stop();
        m_amount=0;
        m_targetRatio=0;
        m_value->setMinimumWidth(0);
        m_value->setText(QStringLiteral("—"));
        m_unit->clear();
        m_value->setToolTip(QString());
        setProperty("hasValue",false);
        setProperty("targetValue",QVariant());
        setProperty("displayValue",QVariant());
        updateGeometry();
        update();
    }

    void SetValue(double value,bool percentage,const QString& unit)
    {
        const double amount=percentage?value*100.0:value;
        if (!qIsFinite(amount)) { Clear(); return; }
        const QString suffix=percentage?QStringLiteral("%"):unit;
        if (property("hasValue").toBool() && property("targetValue").toDouble()==value &&
            m_unit->text()==suffix && m_amount==amount) return;
        m_counter.stop();
        m_amount=amount;
        m_targetRatio=qBound(0.0,value,1.0);
        const QString final=QString::number(amount,'f',2);
        m_value->ensurePolished();
        m_value->setMinimumWidth(m_value->fontMetrics().width(final)+2);
        m_unit->setText(suffix);
        m_value->setToolTip(final+suffix);
        setProperty("hasValue",true);
        setProperty("targetValue",value);
        // Reserve room for the final digits before the first animation frame.
        if (isVisible() && ReportMotion::enabled()) {
            display(0);
            m_counter.start();
        } else display(amount);
        if (isVisible()) m_motion.showOnce();
        updateGeometry();
        update();
    }
protected:
    void showEvent(QShowEvent* event) override
    {
        QFrame::showEvent(event);
        m_motion.showOnce();
    }
    void hideEvent(QHideEvent* event) override
    {
        m_motion.finish();
        m_counter.stop();
        if (property("hasValue").toBool()) display(m_amount);
        QFrame::hideEvent(event);
    }
    void paintEvent(QPaintEvent* event) override
    {
        QFrame::paintEvent(event);
        if (m_index<5) return;
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        const qreal diameter=qMin(width(),height())-6;
        const qreal stroke=diameter*18/164;
        const qreal size=diameter-stroke;
        const QRectF ring((width()-size)/2,(height()-size)/2,size,size);
        p.setPen(QPen(QColor("#dadada"),stroke));
        p.drawEllipse(ring);
        const QColor colors[]={QColor("#26d118"),QColor("#f59c0c"),QColor("#0c75f5")};
        p.setPen(QPen(colors[m_index-5],stroke,Qt::SolidLine,Qt::FlatCap));
        const qreal ratio=qMin(m_targetRatio,m_motion.fraction());
        p.drawArc(ring,90*16,-qRound(360*16*ratio));
    }
private:
    void display(double amount)
    {
        m_value->setText(QString::number(amount,'f',2));
        setProperty("displayValue",amount);
    }
    int m_index;
    ReportMotion::Reveal m_motion;
    QVariantAnimation m_counter;
    QLabel* m_name;
    QLabel* m_value;
    QLabel* m_unit;
    QToolButton* m_help;
    double m_amount=0;
    double m_targetRatio=0;
};
