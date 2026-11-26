#pragma once

#include "smarttaxengine.h"
#include <QApplication>
#include <QButtonGroup>
#include <QComboBox>
#include <QFileDialog>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QPushButton>
#include <QRadioButton>
#include <QSaveFile>
#include <QSignalBlocker>
#include <QStyledItemDelegate>
#include <QTableWidget>
#include <QTextDocument>
#include <QTextTable>
#include <QTimer>
#include <QVBoxLayout>
#include <functional>

// Display and input adapter only. Both modes retain the existing engine contract.
namespace ProcurementUi {
class AmountDelegate : public QStyledItemDelegate
{
public:
    explicit AmountDelegate(QObject* parent):QStyledItemDelegate(parent) {}
    void paint(QPainter* painter,const QStyleOptionViewItem& option,const QModelIndex& index) const override
    {
        QStyleOptionViewItem background(option);initStyleOption(&background,index);
        const QString text=background.text;background.text.clear();
        const QWidget* widget=option.widget;
        (widget?widget->style():QApplication::style())->drawControl(QStyle::CE_ItemViewItem,&background,painter,widget);
        painter->save();painter->setFont(background.font);
        painter->setPen(index.data(Qt::ForegroundRole).value<QBrush>().color());
        const QRect area=option.rect.adjusted(3,2,-3,-2);
        // Large, valid amounts wrap rather than losing digits to ellipses.
        painter->drawText(area,Qt::AlignCenter|Qt::TextWrapAnywhere,text);
        painter->restore();
    }
    QWidget* createEditor(QWidget* parent,const QStyleOptionViewItem&,const QModelIndex& index) const override
    {
        if(index.row()!=0 || index.column()<2)return nullptr;
        auto editor=new QLineEdit(parent);editor->setAlignment(Qt::AlignRight);
        editor->setObjectName("procurementQuoteEditor");
        editor->setAccessibleName(QStringLiteral("供应商含税报价（元）"));return editor;
    }
    void setEditorData(QWidget* editor,const QModelIndex& index) const override
    {auto line=static_cast<QLineEdit*>(editor);line->setText(index.data(Qt::EditRole).toString());line->selectAll();}
    void setModelData(QWidget* editor,QAbstractItemModel* model,const QModelIndex& index) const override
    {model->setData(index,static_cast<QLineEdit*>(editor)->text().trimmed(),Qt::EditRole);}
};

class Panel : public QWidget
{
public:
    std::function<bool()> canCalculate;
    std::function<void()> changed;

    explicit Panel(QWidget* parent=nullptr):QWidget(parent)
    {
        setObjectName("procurementPanel");setMinimumSize(0,0);
        setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Ignored);
        setStyleSheet(QStringLiteral(
            "QWidget#procurementPanel{background:#FFFFFF;color:#164B82;}"
            "QWidget#procurementPanel QLabel,QWidget#procurementPanel QRadioButton{font-size:14px;color:#164B82;}"
            "QWidget#procurementPanel QLineEdit,QWidget#procurementPanel QComboBox{font-size:14px;min-height:26px;padding:0 5px;border:1px solid #A9C6E7;background:#FFFFFF;}"
            "QWidget#procurementPanel QTableWidget{font-size:14px;color:#164B82;background:#FFFFFF;gridline-color:#C7D9EE;border:1px solid #C7D9EE;selection-background-color:#DCEBFA;selection-color:#164B82;}"
            "QWidget#procurementPanel QHeaderView::section{font-size:14px;font-weight:600;background:#DCEBFA;color:#164B82;border:0;border-right:1px solid #C7D9EE;padding:2px;}"));
        for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id=="procurement")
            for(const auto& field:scenario.fields)m_defaults[field.id]=field.defaultValue;
        auto root=new QVBoxLayout(this);root->setContentsMargins(0,0,0,0);root->setSpacing(5);
        auto attributes=new QHBoxLayout;attributes->setSpacing(12);
        attributes->addWidget(new QLabel(QStringLiteral("采购方企业属性"),this));
        m_enterprise=new QButtonGroup(this);m_enterprise->setObjectName("procurementEnterprise");
        const QStringList labels={QStringLiteral("一般企业(企业所得税25%)"),QStringLiteral("高新企业(企业所得税15%)"),QStringLiteral("小微企业(企业所得税5%)")};
        const QList<int> rates={25,15,5};
        auto addOption=[this](QHBoxLayout* row,QButtonGroup* choices,const QString& text,int value,int selected) {
            auto option=new QHBoxLayout;
            option->setSpacing(3);
            auto radio=new QRadioButton(text,this);
            choices->addButton(radio,value);
            radio->setChecked(value==selected);
            option->addWidget(radio);
            row->addLayout(option);
            row->addStretch();
        };
        for(int i=0;i<rates.size();++i)
            addOption(attributes,m_enterprise,labels[i],rates[i],int(m_defaults.value("incomeRate")));
        root->addLayout(attributes);
        auto types=new QHBoxLayout;types->setSpacing(12);
        types->addWidget(new QLabel(QStringLiteral("采购方企业类型"),this));
        m_general=new QButtonGroup(this);m_general->setObjectName("procurementTaxpayer");
        for(int i=1;i>=0;--i)
            addOption(types,m_general,i?QStringLiteral("一般纳税人"):QStringLiteral("小规模纳税人"),i,int(m_defaults.value("general")));
        types->addWidget(new QLabel(QStringLiteral("所在地区"),this));
        m_region=new QComboBox(this);m_region->setObjectName("procurementRegion");
        m_region->addItems({QStringLiteral("市区"),QStringLiteral("县城、镇"),QStringLiteral("其他地区")});
        m_region->setCurrentIndex(int(m_defaults.value("region")));types->addWidget(m_region);root->addLayout(types);
        auto title=[this](const QString& text){auto label=new QLabel(text,this);label->setAlignment(Qt::AlignCenter);label->setStyleSheet(QStringLiteral("font-size:16px;font-weight:600;color:#164B82;padding:3px;"));return label;};
        root->addWidget(title(QStringLiteral("不考虑产品最终售价的模式")));
        auto help=new QLabel(QStringLiteral("使用方法介绍：选择上方企业属性和类型，在下方表格“供应商报价”这一行，对应发票类型下双击单元格（标黄色底纹）\n填写供应商的报价，选择实际支出最少的方案即可（标绿色底纹）"),this);
        help->setWordWrap(true);help->setObjectName("procurementInstructions");root->addWidget(help);
        m_tables[0]=CreateTable(0);root->addWidget(m_tables[0],6);
        m_errors[0]=new QLabel(this);m_errors[0]->setObjectName("procurementNoSaleError");m_errors[0]->setStyleSheet("color:#A52A2A;font-size:13px;");m_errors[0]->setWordWrap(true);m_errors[0]->hide();root->addWidget(m_errors[0]);
        root->addWidget(title(QStringLiteral("考虑产品销售带来收益的模式")));
        auto sales=new QHBoxLayout;sales->setSpacing(6);
        sales->addWidget(new QLabel(QStringLiteral("产品销售含税价："),this));
        m_sale=new QLineEdit(QString::number(m_defaults.value("salePrice"),'f',2),this);
        m_sale->setObjectName("procurementSalePrice");m_sale->setMaximumWidth(155);sales->addWidget(m_sale);
        sales->addWidget(new QLabel(QStringLiteral("元　销售发票类型："),this));
        m_invoice=new QComboBox(this);m_invoice->setObjectName("procurementInvoiceType");sales->addWidget(m_invoice);
        auto saleHelp=new QLabel(QStringLiteral("使用方法同上，选择老板到手最多的方案（标绿色底纹）"),this);saleHelp->setWordWrap(true);sales->addWidget(saleHelp,1);root->addLayout(sales);
        RefreshInvoices();
        m_tables[1]=CreateTable(1);root->addWidget(m_tables[1],8);
        m_errors[1]=new QLabel(this);m_errors[1]->setObjectName("procurementSaleError");m_errors[1]->setStyleSheet("color:#A52A2A;font-size:13px;");m_errors[1]->setWordWrap(true);m_errors[1]->hide();root->addWidget(m_errors[1]);
        auto footer=new QHBoxLayout;footer->addStretch();
        m_save=new QPushButton(QStringLiteral("保存测算单"),this);m_save->setObjectName("procurementSave");m_save->setEnabled(false);footer->addWidget(m_save);root->addLayout(footer);
        connect(m_enterprise,static_cast<void(QButtonGroup::*)(int)>(&QButtonGroup::buttonClicked),this,[this](int){Calculate();});
        connect(m_general,static_cast<void(QButtonGroup::*)(int)>(&QButtonGroup::buttonClicked),this,[this](int){RefreshInvoices();Calculate();});
        connect(m_region,static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),this,[this](int){Calculate();});
        connect(m_invoice,static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),this,[this](int){CalculateMode(1);});
        connect(m_sale,&QLineEdit::textChanged,this,[this](){CalculateMode(1);});
        for(int mode=0;mode<2;++mode)connect(m_tables[mode],&QTableWidget::cellChanged,this,[this,mode](int row,int column){if(row==0&&column>=2)CalculateMode(mode);});
        connect(m_save,&QPushButton::clicked,this,[this](){
            const QString snapshot=ResultHtml();if(snapshot.isEmpty())return;
            const QString path=QFileDialog::getSaveFileName(this,QStringLiteral("保存测算单"),QStringLiteral("采购比价.html"),QStringLiteral("HTML 测算单 (*.html)"));
            if(path.isEmpty())return;
            if(snapshot!=ResultHtml()){m_errors[1]->setText(QStringLiteral("参数已更改，请核对结果后保存。"));m_errors[1]->show();return;}
            QString error;if(!SaveResult(path,&error)){m_errors[1]->setText(QStringLiteral("保存失败：")+error);m_errors[1]->show();}
        });
    }

    QSize minimumSizeHint() const override {return QSize(0,0);}
    void Calculate(){CalculateMode(0);CalculateMode(1);}
    SmartTaxRequest Request(int mode,QString* error=nullptr) const
    {
        SmartTaxRequest request;request.scenarioId="procurement";request.unit=SmartTaxRequest::Yuan;request.values=m_defaults;
        request.values["withSale"]=mode;request.values["general"]=m_general->checkedId();request.values["incomeRate"]=m_enterprise->checkedId();request.values["region"]=m_region->currentIndex();
        request.values["invoiceType"]=m_invoice->currentIndex();
        bool valid=false;const double sale=m_sale->text().trimmed().toDouble(&valid);
        request.values["salePrice"]=mode?sale:m_defaults.value("salePrice");
        if(mode && !valid && error)*error=QStringLiteral("请填写有效的产品销售含税价（元）。");
        for(int col=2;col<9;++col){const QString text=m_tables[mode]->item(0,col)->text().trimmed();const double value=text.isEmpty()?0:text.toDouble(&valid);
            if(!text.isEmpty()&&!valid&&error)*error=QStringLiteral("请填写有效的供应商报价（元）。");request.values["quote"+QString::number(col)]=value;}
        return request;
    }
    const SmartTaxResult& Result(int mode) const {return m_results[mode];}
    QString ResultHtml() const
    {
        if(!m_results[0].ok&&!m_results[1].ok)return QString();
        QString html=QStringLiteral("<!doctype html><html><head><meta charset='utf-8'><title>采购比价</title></head><body><h1>采购比价（元）</h1>");
        html+=QStringLiteral("<p>%1 · %2 · %3</p>").arg(m_enterprise->checkedButton()->text().toHtmlEscaped(),m_general->checkedButton()->text().toHtmlEscaped(),m_region->currentText().toHtmlEscaped());
        for(int mode=0;mode<2;++mode){html+=mode?QStringLiteral("<h2>考虑产品销售带来收益的模式</h2>"):QStringLiteral("<h2>不考虑产品最终售价的模式</h2>");
            if(mode)html+=QStringLiteral("<p>产品销售含税价：%1 元；销售发票类型：%2</p>").arg(m_sale->text().toHtmlEscaped(),m_invoice->currentText().toHtmlEscaped());
            html+=m_results[mode].ok?m_results[mode].detailHtml+"<p>"+m_results[mode].conclusion.toHtmlEscaped()+"</p>":"<p>"+m_errors[mode]->text().toHtmlEscaped()+"</p>";}
        return html+QStringLiteral("</body></html>");
    }
    bool SaveResult(const QString& path,QString* error=nullptr) const
    {
        const QByteArray bytes=ResultHtml().toUtf8();if(bytes.isEmpty()){if(error)*error=QStringLiteral("当前参数尚无有效计算结果。");return false;}
        QSaveFile file(path);if(!file.open(QIODevice::WriteOnly)||file.write(bytes)!=bytes.size()||!file.commit()){if(error)*error=file.errorString();return false;}return true;
    }

protected:
    bool eventFilter(QObject* object,QEvent* event) override
    {if(event->type()==QEvent::Resize)QTimer::singleShot(0,this,[this](){FitTables();});return QWidget::eventFilter(object,event);}
    void resizeEvent(QResizeEvent* event) override {QWidget::resizeEvent(event);FitTables();QTimer::singleShot(0,this,[this](){FitTables();});}

private:
    QTableWidget* CreateTable(int mode)
    {
        const QStringList rows=mode?QStringLiteral("供应商报价(含税价)|缴增值税|缴附加税|利润|缴企业所得税|净利润|缴分红个税|老板到手").split('|'):QStringLiteral("供应商报价(含税价)|成本|省增值税|省附加税|省所得税|实际支出").split('|');
        auto table=new QTableWidget(rows.size(),9,this);table->setObjectName(mode?"procurementSaleTable":"procurementNoSaleTable");
        table->setHorizontalHeaderLabels(QStringLiteral("序号|项目|13%专票|9%专票|6%专票|3%专票|1%专票|普票|没有发票").split('|'));
        table->viewport()->installEventFilter(this);
        table->verticalHeader()->hide();table->horizontalHeader()->setMinimumSectionSize(0);table->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
        table->horizontalHeader()->setFixedHeight(27);table->setWordWrap(true);table->setTextElideMode(Qt::ElideNone);
        table->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);table->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        table->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Ignored);table->setMinimumHeight(0);table->setMinimumWidth(0);
        table->setEditTriggers(QAbstractItemView::DoubleClicked|QAbstractItemView::EditKeyPressed|QAbstractItemView::AnyKeyPressed);
        table->setSelectionMode(QAbstractItemView::SingleSelection);table->setItemDelegate(new AmountDelegate(table));
        for(int row=0;row<rows.size();++row)for(int col=0;col<9;++col){auto item=new QTableWidgetItem(col==0?QString::number(row+1):col==1?rows[row]:row==0?QString::number(m_defaults.value("quote"+QString::number(col)),'f',2):QString());
            item->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable|((row==0&&col>=2)?Qt::ItemIsEditable:Qt::NoItemFlags));
            item->setForeground(QColor("#164B82"));item->setBackground(QColor(row==0&&col>=2?"#FFF6D6":row==rows.size()-1?"#E4EFFA":row%2?"#F4F8FC":"#FFFFFF"));
            item->setTextAlignment(Qt::AlignCenter);if(row==rows.size()-1){QFont font=item->font();font.setBold(true);item->setFont(font);}table->setItem(row,col,item);}
        return table;
    }
    void RefreshInvoices()
    {
        const int old=m_invoice->currentIndex();const QSignalBlocker blocker(m_invoice);m_invoice->clear();
        m_invoice->addItems(m_general->checkedId()==1?QStringLiteral("13%发票|9%发票|6%发票|免税发票").split('|'):QStringLiteral("普票(季度未超30万)|普票(季度超30万)|3%专票|1%专票|免税发票").split('|'));
        m_invoice->setCurrentIndex(qBound(0,old,m_invoice->count()-1));
    }
    void CalculateMode(int mode)
    {
        const QSignalBlocker blocker(m_tables[mode]);m_results[mode]=SmartTaxResult();
        for(int row=1;row<m_tables[mode]->rowCount();++row)for(int col=2;col<9;++col){auto item=m_tables[mode]->item(row,col);item->setText(QString());item->setBackground(QColor(row==m_tables[mode]->rowCount()-1?"#E4EFFA":row%2?"#F4F8FC":"#FFFFFF"));}
        QString error;const SmartTaxRequest request=Request(mode,&error);
        if(canCalculate&&!canCalculate())error=QStringLiteral("当前页面或权限已变化，请返回采购比价并确认权限后重算。");
        if(error.isEmpty())m_results[mode]=SmartTaxEngine::Calculate(request);
        if(error.isEmpty())error=m_results[mode].error;
        if(m_results[mode].ok){
            QTextDocument document;document.setHtml(m_results[mode].detailHtml);QTextTable* original=nullptr;
            for(QTextFrame* frame:document.rootFrame()->childFrames())if(auto table=qobject_cast<QTextTable*>(frame)){original=table;break;}
            if(!original||original->rows()!=m_tables[mode]->rowCount()+1||original->columns()!=8){m_results[mode]=SmartTaxResult();error=QStringLiteral("原版采购结果表结构不完整，请保留输入并反馈。");}
            else for(int row=0;row<m_tables[mode]->rowCount();++row)for(int col=2;col<9;++col){const QTextTableCell cell=original->cellAt(row+1,col-1);
                if(row>0){auto cursor=cell.firstCursorPosition();cursor.setPosition(cell.lastCursorPosition().position(),QTextCursor::KeepAnchor);m_tables[mode]->item(row,col)->setText(cursor.selectedText());}
                if(row==m_tables[mode]->rowCount()-1&&cell.format().background().color()==QColor("#DDF2E6"))m_tables[mode]->item(row,col)->setBackground(QColor("#DDF2E6"));}
        }
        m_errors[mode]->setText(error.isEmpty()?m_results[mode].conclusion:error);
        m_errors[mode]->setStyleSheet(error.isEmpty()?"color:#164B82;font-size:13px;":"color:#A52A2A;font-size:13px;");
        m_errors[mode]->setVisible(!m_errors[mode]->text().isEmpty());m_save->setEnabled(m_results[0].ok||m_results[1].ok);
        FitTables();if(changed)changed();
    }
    void FitTables()
    {
        for(auto table:m_tables){if(!table)continue;const int width=table->viewport()->width();table->setColumnWidth(0,42);table->setColumnWidth(1,164);
            const int rest=qMax(7,width-206);for(int col=2;col<9;++col)table->setColumnWidth(col,rest/7+(col-2<rest%7?1:0));
            const int height=qMax(1,table->viewport()->height());for(int row=0;row<table->rowCount();++row)table->setRowHeight(row,height/table->rowCount()+(row<height%table->rowCount()?1:0));}
    }
    QMap<QString,double> m_defaults;
    QButtonGroup *m_enterprise=nullptr,*m_general=nullptr;
    QComboBox *m_region=nullptr,*m_invoice=nullptr;
    QLineEdit* m_sale=nullptr;
    QTableWidget* m_tables[2]={nullptr,nullptr};
    QLabel* m_errors[2]={nullptr,nullptr};
    QPushButton* m_save=nullptr;
    SmartTaxResult m_results[2];
};
}
