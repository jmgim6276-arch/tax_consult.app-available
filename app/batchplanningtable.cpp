#include "batchplanningtable.h"
#include <QHeaderView>
#include <QPainter>
#include <QSignalBlocker>
#include <QStyledItemDelegate>
#include <QStyle>
#include <QVariantAnimation>

namespace {
class ResultDelegate : public QStyledItemDelegate
{
public:
    explicit ResultDelegate(BatchPlanningTable* table):QStyledItemDelegate(table),m_table(table){}
    void paint(QPainter* painter,const QStyleOptionViewItem& option,const QModelIndex& index) const override
    {
        QStyleOptionViewItem styled(option);initStyleOption(&styled,index);
        if(index.column()>=5) {
            // Draw native background/focus first; QSS must not overwrite text opacity.
            const QString text=styled.text;styled.text.clear();
            m_table->style()->drawControl(QStyle::CE_ItemViewItem,&styled,painter,styled.widget);
            const QRect textRect=m_table->style()->subElementRect(QStyle::SE_ItemViewItemText,&styled,styled.widget);
            painter->save();painter->setOpacity(m_table->RevealProgress());
            painter->setFont(styled.font);painter->setPen(QColor("#164B82"));
            painter->drawText(textRect,styled.displayAlignment,text);painter->restore();return;
        }
        m_table->style()->drawControl(QStyle::CE_ItemViewItem,&styled,painter,styled.widget);
    }
private:
    BatchPlanningTable* m_table;
};
}

BatchPlanningTable::BatchPlanningTable(QWidget* parent):QTableWidget(0,10,parent),m_animation(new QVariantAnimation(this))
{
    setObjectName("smartTaxRecords");setAccessibleName(QStringLiteral("批量工资个税规划输入与结果"));
    setHorizontalHeaderLabels({QStringLiteral("税前年收入"),QStringLiteral("月个人\n社保"),
        QStringLiteral("月个人\n公积金"),QStringLiteral("月专项\n附加扣除"),QStringLiteral("姓名"),
        QStringLiteral("月工资"),QStringLiteral("年终奖"),QStringLiteral("个税"),
        QStringLiteral("综合税率"),QStringLiteral("税后到手")});
    horizontalHeader()->moveSection(4,0);horizontalHeader()->setSectionsMovable(false);
    horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);horizontalHeader()->setFixedHeight(44);
    verticalHeader()->hide();verticalHeader()->setDefaultSectionSize(32);
    setMinimumHeight(160);setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
    setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    setSelectionBehavior(QAbstractItemView::SelectItems);setSortingEnabled(false);
    setItemDelegate(new ResultDelegate(this));
    setStyleSheet(QStringLiteral("QTableWidget#smartTaxRecords{background:#EDF5FE;color:#164B82;"
        "border:1px solid #C7D9EE;gridline-color:#C7D9EE;font-size:14px;}"
        "QTableWidget#smartTaxRecords::item{padding:0 4px;}"
        "QTableWidget#smartTaxRecords::item:selected{background:#DDEBFA;color:#164B82;}"
        "QHeaderView::section{background:#DDEBFA;color:#164B82;border:0;"
        "border-right:1px solid #C7D9EE;border-bottom:1px solid #C7D9EE;font-size:13px;font-weight:600;}"
        "QLineEdit{background:#EDF5FE;color:#164B82;border:1px solid #1768B3;}"));
    setToolTip(QStringLiteral("前 5 列填写人员收入与扣除，后 5 列只读显示结果；金额单位为元。"));
    m_animation->setDuration(300);m_animation->setStartValue(0.0);m_animation->setEndValue(1.0);
    m_animation->setEasingCurve(QEasingCurve::OutCubic);
    connect(m_animation,&QVariantAnimation::valueChanged,this,[this](const QVariant& value){
        m_progress=value.toReal();setProperty("batchRevealProgress",m_progress);viewport()->update();
    });
    connect(m_animation,&QVariantAnimation::finished,this,[this](){m_progress=1;viewport()->update();});
    setProperty("batchRevealProgress",1.0);
}

void BatchPlanningTable::ClearResults()
{
    m_animation->stop();m_progress=1;setProperty("batchRevealProgress",1.0);
    const QSignalBlocker blocker(this);
    for(int row=0;row<rowCount();++row)
        for(int col=5;col<10;++col)if(item(row,col))item(row,col)->setText(QString());
    viewport()->update();
}

void BatchPlanningTable::SetResults(const QList<BatchPlanningRowResult>& rows)
{
    ClearResults();const QSignalBlocker blocker(this);
    if(rows.size()!=rowCount())return;
    for(int row=0;row<rows.size();++row) {
        const auto& result=rows[row];
        const double values[]={result.monthlySalary,result.annualBonus,result.tax,result.burdenPercent,result.net};
        for(int col=5;col<10;++col)item(row,col)->setText(QString::number(values[col-5],'f',2)+(col==8?"%":""));
    }
    FitColumns();
    if(qgetenv("SYY_REDUCE_MOTION")!="1") {
        m_progress=0;setProperty("batchRevealProgress",0.0);m_animation->start();
    }
    viewport()->update();
}

void BatchPlanningTable::FitColumns()
{
    int widths[]={94,84,84,94,64,94,94,92,82,104};int minimum=0;
    for(int col=0;col<10;++col) {
        for(int row=0;row<rowCount();++row)if(item(row,col))
            widths[col]=qMax(widths[col],col==4?qMin(112,fontMetrics().width(item(row,col)->text())+16):
                fontMetrics().width(item(row,col)->text())+16);
        minimum+=widths[col];
    }
    const int spare=qMax(0,viewport()->width()-minimum);
    for(int col=0;col<10;++col)setColumnWidth(col,widths[col]+spare/10+(col<spare%10?1:0));
}

void BatchPlanningTable::resizeEvent(QResizeEvent* event)
{
    QTableWidget::resizeEvent(event);FitColumns();
}
