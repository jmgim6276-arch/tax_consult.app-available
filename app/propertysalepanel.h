#ifndef PROPERTYSALEPANEL_H
#define PROPERTYSALEPANEL_H

#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QDateEdit>
#include <QDialog>
#include <QDialogButtonBox>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QRegularExpression>
#include <QScrollBar>
#include <QShowEvent>
#include <QTextBrowser>
#include <QTextDocument>
#include <QToolButton>
#include <QVBoxLayout>

// Issue #69: adapt the existing controls without changing their request values,
// draft ownership, validation, worker revision, or original calculation output.
namespace PropertySaleUi {

inline QString Preview(QString html)
{
    html.remove(QStringLiteral("<h3>原版计算过程与说明</h3>"));
    html.remove(QRegularExpression(QStringLiteral("(?:background-color|padding|line-height)\\s*:[^;\"']*;?"),
        QRegularExpression::CaseInsensitiveOption));
    html.replace(QStringLiteral("<p>"),QStringLiteral("<p style='margin:1px 0;line-height:115%'>"));
    return QStringLiteral("<html><head><style>body{font-family:'Microsoft YaHei UI';font-size:15px;"
        "color:#F7FBFF;}p{margin:1px 0;}</style></head><body>%1</body></html>").arg(html);
}

class ExtrasDialog : public QDialog {
public:
    ExtrasDialog(const QMap<QString,QWidget*>& inputs,const QMap<QString,QWidget*>& cells,
                 const QMap<QString,QLabel*>& labels,QWidget* parent):QDialog(parent),m_inputs(inputs),m_deed(cells.value("deedTax")) {
        setObjectName("smartTaxPropertySaleExtrasDialog");
        setWindowTitle(QStringLiteral("个人卖房补充条件"));
        setFixedSize(850,185);
        auto layout=new QVBoxLayout(this);layout->setContentsMargins(16,12,16,12);
        m_fields=new QGridLayout;m_fields->setHorizontalSpacing(24);m_fields->setVerticalSpacing(10);
        for(const QString& id:Keys()) {
            labels.value(id)->setFixedWidth(id=="assessedRate"?168:120);
            inputs.value(id)->setMinimumWidth(id=="asOfDate"?126:100);
            if(id=="deedTax")m_fields->addWidget(cells.value(id),1,0,1,2);
            else m_fields->addWidget(cells.value(id),0,id=="asOfDate"?0:1);
        }
        layout->addLayout(m_fields);layout->addStretch();
        auto buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,this);
        buttons->setObjectName("propertySaleExtrasButtons");
        buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("确定"));
        buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));
        connect(buttons,&QDialogButtonBox::accepted,this,&QDialog::accept);
        connect(buttons,&QDialogButtonBox::rejected,this,&QDialog::reject);
        layout->addWidget(buttons);
    }
    void PlaceDeed(bool onPage,QGridLayout* page) {
        if(onPage)page->addWidget(m_deed,4,2);
        else m_fields->addWidget(m_deed,1,0,1,2);
        m_deed->show();
    }
protected:
    void showEvent(QShowEvent* event) override {
        m_before.clear();
        for(const QString& id:Keys()) {
            if(auto date=qobject_cast<QDateEdit*>(m_inputs.value(id)))m_before[id]=date->date();
            if(auto edit=qobject_cast<QLineEdit*>(m_inputs.value(id)))m_before[id]=edit->text();
        }
        QDialog::showEvent(event);
    }
    void done(int result) override {
        if(result!=QDialog::Accepted)for(const QString& id:Keys()) {
            if(auto date=qobject_cast<QDateEdit*>(m_inputs.value(id)))date->setDate(m_before.value(id).toDate());
            if(auto edit=qobject_cast<QLineEdit*>(m_inputs.value(id)))edit->setText(m_before.value(id).toString());
        }
        QDialog::done(result);
    }
private:
    static QStringList Keys() { return {"asOfDate","deedTax","assessedRate"}; }
    QMap<QString,QWidget*> m_inputs;
    QMap<QString,QVariant> m_before;
    QWidget* m_deed;
    QGridLayout* m_fields;
};

class Panel : public QWidget {
public:
    Panel(const QMap<QString,QWidget*>& inputs,const QMap<QString,QWidget*>& cells,
          const QMap<QString,QLabel*>& labels,QTextBrowser* result,QComboBox* amountUnit,
          ExtrasDialog* extras,QWidget* parent):QWidget(parent),
        m_result(result),m_vertical(result->verticalScrollBarPolicy()),
        m_horizontal(result->horizontalScrollBarPolicy()),m_wrap(result->wordWrapMode()),m_margin(result->document()->documentMargin()) {
        setObjectName("smartTaxPropertySaleCommon");
        auto grid=new QGridLayout(this);
        grid->setContentsMargins(0,0,0,0);grid->setHorizontalSpacing(12);grid->setVerticalSpacing(10);
        grid->setColumnMinimumWidth(0,290);grid->setColumnMinimumWidth(1,220);
        grid->setColumnStretch(2,1);
        const QMap<QString,QString> captions={
            {"region",QStringLiteral("个人所在地区")},{"propertyType",QStringLiteral("住宅类型")},
            {"purchaseDate",QStringLiteral("个人购房时间")},{"salePrice",QStringLiteral("卖给公司的价格")},
            {"priceProof",QStringLiteral("房屋原价证明方式")},{"originalPrice",QStringLiteral("购房发票房屋总价")},
            {"deedTax",QStringLiteral("取得房产时缴纳的契税")}};
        for(auto it=captions.constBegin();it!=captions.constEnd();++it) {
            labels.value(it.key())->setText(it.value());labels.value(it.key())->setFixedWidth(135);
            labels.value(it.key())->setWordWrap(false);
            inputs.value(it.key())->setMinimumWidth(80);inputs.value(it.key())->setFixedHeight(28);
            cells.value(it.key())->layout()->setSpacing(0);
        }
        labels.value("deedTax")->setFixedWidth(160);
        grid->addWidget(cells.value("region"),0,0);
        grid->addWidget(cells.value("propertyType"),1,0,1,3);
        grid->addWidget(cells.value("purchaseDate"),2,0);
        grid->addWidget(cells.value("onlyHome"),2,1);
        grid->addWidget(cells.value("salePrice"),2,2);
        grid->addWidget(cells.value("priceProof"),3,0,1,2);
        grid->addWidget(cells.value("originalPrice"),4,0,1,2);

        auto type=qobject_cast<QComboBox*>(inputs.value("propertyType"));
        connect(type,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[extras,grid,type](int){
            extras->PlaceDeed(type->currentData().toInt()==1,grid);
        });
        extras->PlaceDeed(type->currentData().toInt()==1,grid);
        auto typeRow=qobject_cast<QHBoxLayout*>(cells.value("propertyType")->layout()->itemAt(0)->layout());
        type->hide();
        auto choices=new QWidget(cells.value("propertyType"));
        auto choiceRow=new QHBoxLayout(choices);choiceRow->setContentsMargins(0,0,0,0);choiceRow->setSpacing(28);
        auto group=new QButtonGroup(choices);
        const QStringList titles={QStringLiteral("住宅(70年产权公寓、别墅等)"),QStringLiteral("非住宅(40年产权公寓、商铺等)")};
        for(int index=0;index<titles.size();++index) {
            auto radio=new QRadioButton(titles[index],choices);radio->setObjectName(index==0?"propertySaleResidential":"propertySaleNonResidential");
            group->addButton(radio,index);choiceRow->addWidget(radio);radio->setChecked(type->currentData().toInt()==index);
            connect(radio,&QRadioButton::clicked,type,[type,index](){type->setCurrentIndex(type->findData(index));});
        }
        choiceRow->addStretch();typeRow->insertWidget(1,choices,1);
        connect(type,QOverload<int>::of(&QComboBox::currentIndexChanged),choices,[group,type](int){
            if(auto button=group->button(type->currentData().toInt()))button->setChecked(true);
        });
        auto only=qobject_cast<QComboBox*>(inputs.value("onlyHome"));
        auto onlyCell=cells.value("onlyHome");
        labels.value("onlyHome")->hide();only->hide();
        if(auto help=onlyCell->findChild<QToolButton*>())help->hide();
        auto onlyRow=qobject_cast<QHBoxLayout*>(onlyCell->layout()->itemAt(0)->layout());
        auto checked=new QCheckBox(QStringLiteral("是个人名下唯一住房"),onlyCell);
        checked->setObjectName("propertySaleOnlyHome");checked->setChecked(only->currentData().toInt()==1);
        onlyRow->addWidget(checked);onlyRow->setSpacing(0);
        connect(checked,&QCheckBox::clicked,only,[only](bool value){only->setCurrentIndex(only->findData(value?1:0));});
        connect(only,QOverload<int>::of(&QComboBox::currentIndexChanged),checked,[checked,only](int){checked->setChecked(only->currentData().toInt()==1);});
        for(const QString& id:{"salePrice","originalPrice","deedTax"}) {
            auto row=qobject_cast<QHBoxLayout*>(cells.value(id)->layout()->itemAt(0)->layout());
            auto unit=new QLabel(amountUnit->currentIndex()==0?QStringLiteral("元"):QStringLiteral("万元"),cells.value(id));
            unit->setObjectName("propertySaleUnit_"+id);
            row->insertWidget(row->indexOf(inputs.value(id))+1,unit);
            connect(amountUnit,QOverload<int>::of(&QComboBox::currentIndexChanged),unit,[unit](int index){
                unit->setText(index==0?QStringLiteral("元"):QStringLiteral("万元"));
            });
        }
        result->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        result->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        result->document()->setDocumentMargin(8);
    }
    void RestoreResult() {
        m_result->setVerticalScrollBarPolicy(m_vertical);m_result->setHorizontalScrollBarPolicy(m_horizontal);
        m_result->setWordWrapMode(m_wrap);
        m_result->document()->setDocumentMargin(m_margin);
    }
private:
    QTextBrowser* m_result;
    Qt::ScrollBarPolicy m_vertical,m_horizontal;
    QTextOption::WrapMode m_wrap;
    qreal m_margin;
};
}
#endif
