#pragma once

#include "minimumwagecatalog.h"
#include <QDialog>
#include <QDialogButtonBox>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

class MinimumWageDialog : public QDialog
{
public:
    explicit MinimumWageDialog(const MinimumWageSelection& initial,QWidget* parent=nullptr):QDialog(parent)
    {
        setObjectName("minimumWageDialog");setWindowTitle(QStringLiteral("各地最低月工资标准"));
        resize(780,600);setMinimumSize(650,440);
        setStyleSheet(QStringLiteral("QDialog{background:#FFFFFF;color:#163A5F;}"
            "QLabel{color:#163A5F;}QTableWidget{background:#FFFFFF;color:#163A5F;border:1px solid #C7D9EE;"
            "selection-background-color:#E8F1FF;selection-color:#164B82;gridline-color:#D6E3F0;font-size:14px;}"
            "QHeaderView::section{background:#EDF4FB;color:#164B82;border:0;border-right:1px solid #C7D9EE;"
            "padding:7px;font-weight:600;}QPushButton{min-height:30px;min-width:82px;}"));
        auto layout=new QVBoxLayout(this);layout->setContentsMargins(16,16,16,16);layout->setSpacing(10);
        m_selected=new QLabel(QStringLiteral("请选择所在地区"),this);m_selected->setObjectName("minimumWageSelected");
        layout->addWidget(m_selected);
        auto note=new QLabel(QStringLiteral("选择地区后采用第一档最低月工资。双击记录可直接确认；金额单位：元。"),this);
        note->setWordWrap(true);layout->addWidget(note);
        m_table=new QTableWidget(this);m_table->setObjectName("minimumWageRegions");m_table->setColumnCount(5);
        m_table->setHorizontalHeaderLabels({QStringLiteral("地区"),QStringLiteral("第一档"),QStringLiteral("第二档"),QStringLiteral("第三档"),QStringLiteral("第四档")});
        m_table->setSelectionBehavior(QAbstractItemView::SelectRows);m_table->setSelectionMode(QAbstractItemView::SingleSelection);
        m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);m_table->verticalHeader()->hide();
        m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        m_table->verticalHeader()->setDefaultSectionSize(30);layout->addWidget(m_table,1);
        m_status=new QLabel(this);m_status->setObjectName("minimumWageStatus");m_status->setWordWrap(true);layout->addWidget(m_status);
        auto buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,this);
        m_ok=buttons->button(QDialogButtonBox::Ok);m_ok->setText(QStringLiteral("确定"));m_ok->setObjectName("minimumWageConfirm");
        buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));layout->addWidget(buttons);
        connect(buttons,&QDialogButtonBox::accepted,this,[this](){Confirm();});
        connect(buttons,&QDialogButtonBox::rejected,this,&QDialog::reject);
        connect(m_table,&QTableWidget::itemSelectionChanged,this,[this](){
            const int row=m_table->currentRow();m_ok->setEnabled(row>=0);
            if(row>=0)m_selected->setText(QStringLiteral("您选择的地区：%1　第一档：%2 元")
                .arg(m_catalog.regions.at(row).name).arg(m_catalog.regions.at(row).FirstTier(),0,'f',0));
        });
        connect(m_table,&QTableWidget::cellDoubleClicked,this,[this](int,int){Confirm();});
        QString error;
        if(!m_catalog.Load(&error)) {m_status->setText(error);m_ok->setEnabled(false);return;}
        m_status->setText(QStringLiteral("资料日期：%1 · %2（截图参考值，适用期待核实）")
            .arg(m_catalog.recordedOn,m_catalog.sourceTitle));
        m_table->setRowCount(m_catalog.regions.size());int initialRow=-1;
        for(int row=0;row<m_catalog.regions.size();++row) {
            const auto& region=m_catalog.regions.at(row);
            if(region.id==initial.regionId)initialRow=row;
            for(int col=0;col<5;++col) {
                const QString text=col==0?region.name:region.tiers.value(col-1)>0?QString::number(region.tiers.at(col-1),'f',0):QString();
                auto item=new QTableWidgetItem(text);item->setTextAlignment(Qt::AlignCenter);m_table->setItem(row,col,item);
            }
        }
        m_ok->setEnabled(false);
        if(initialRow>=0) {m_table->setCurrentCell(initialRow,0);m_table->selectRow(initialRow);}
    }
    MinimumWageSelection Selection() const {return m_selection;}
private:
    void Confirm()
    {
        const int row=m_table->currentRow();if(row<0 || row>=m_catalog.regions.size())return;
        const auto selected=m_catalog.Select(row);QString error;
        if(!MinimumWageCatalog::IsCurrent(selected,&error)) {m_status->setText(error);m_ok->setEnabled(false);return;}
        m_selection=selected;accept();
    }
    MinimumWageCatalog m_catalog;
    MinimumWageSelection m_selection;
    QTableWidget* m_table=nullptr;
    QLabel* m_selected=nullptr;
    QLabel* m_status=nullptr;
    QPushButton* m_ok=nullptr;
};
