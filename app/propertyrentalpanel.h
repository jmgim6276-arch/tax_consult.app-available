#pragma once
#include <QButtonGroup>
#include <QMap>
#include <QComboBox>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QRadioButton>
#include <QCheckBox>
#include <QTextBrowser>
#include <QTextDocument>
#include <QRegularExpression>
#include <QVBoxLayout>

// Presentation only. The existing input widgets retain validation and draft semantics.
class PropertyRentalPanel : public QWidget
{
public:
    PropertyRentalPanel(const QMap<QString,QWidget*>& inputs, QWidget* parent=nullptr)
        : QWidget(parent), m_inputs(inputs)
    {
        setObjectName("propertyRentalPanel");
        setStyleSheet(QStringLiteral(
            "QWidget#propertyRentalPanel QLabel,QWidget#propertyRentalPanel QRadioButton,QWidget#propertyRentalPanel QCheckBox{color:#164B82;font-size:14px;}"
            "QWidget#propertyRentalPanel QLineEdit,QWidget#propertyRentalPanel QComboBox{min-height:0;padding:2px 6px;font-size:14px;}"));
        auto root=new QVBoxLayout(this);root->setContentsMargins(0,0,0,0);root->setSpacing(8);
        auto title=new QLabel(QStringLiteral("个人租房给公司要交哪些税？"),this);
        title->setAlignment(Qt::AlignCenter);title->setStyleSheet("font-size:19px;font-weight:600;color:#164B82;");root->addWidget(title);
        auto description=new QLabel(QStringLiteral("按大部分地区常用的模式计算，个人租房给公司需要承担的各类税费情况"),this);
        description->setAlignment(Qt::AlignCenter);root->addWidget(description);
        auto grid=new QGridLayout;m_grid=grid;grid->setHorizontalSpacing(12);grid->setVerticalSpacing(8);root->addLayout(grid);
        grid->setColumnStretch(1,1);grid->setColumnStretch(3,1);
        grid->addWidget(Label(QStringLiteral("房屋性质")),0,0);
        grid->addWidget(Radios("residential",{QStringLiteral("个人住宅"),QStringLiteral("非住宅，如写字楼、商铺等")},{1,0}),0,1);
        grid->addWidget(Label(QStringLiteral("房屋所在地为")),0,2);grid->addWidget(Input("region",120),0,3);
        grid->addWidget(Label(QStringLiteral("月租金")),1,0);grid->addWidget(WithUnit(Input("rent",180),QStringLiteral("元")),1,1);
        auto receipt=qobject_cast<QComboBox*>(inputs.value("receipt"));receipt->setParent(this);receipt->hide();
        auto receiptCheck=new QCheckBox(QStringLiteral("不含税1000元以下直接用收据入账"),this);receiptCheck->setObjectName("propertyRentalReceipt");
        receiptCheck->setChecked(receipt->currentData().toInt()==1);grid->addWidget(receiptCheck,1,2,1,2);
        connect(receiptCheck,&QCheckBox::toggled,receipt,[receipt](bool on){receipt->setCurrentIndex(receipt->findData(on?1:0));});
        connect(receipt,QOverload<int>::of(&QComboBox::currentIndexChanged),receiptCheck,[receipt,receiptCheck](){receiptCheck->setChecked(receipt->currentData().toInt()==1);});
        grid->addWidget(Label(QStringLiteral("税费承担方")),2,0);
        grid->addWidget(Radios("landlordPays",{QStringLiteral("个人房东承担"),QStringLiteral("公司承担")},{1,0}),2,1,1,3);
        grid->addWidget(Label(QStringLiteral("租赁时长")),3,0);
        m_lease=new QLineEdit(this);m_lease->setObjectName("propertyRentalLeaseMonths");m_lease->setText("12");m_lease->setFixedSize(110,28);
        m_lease->setAccessibleName(QStringLiteral("租赁时长（月）"));grid->addWidget(WithUnit(m_lease,QStringLiteral("月")),3,1);
        grid->addWidget(Label(QStringLiteral("租金支付频率")),3,2);grid->addWidget(WithUnit(Input("months",80),QStringLiteral("月支付一次")),3,3);
        grid->addWidget(Label(QStringLiteral("开票类型")),4,0);
        grid->addWidget(Radios("ordinaryInvoice",{QStringLiteral("普通发票"),QStringLiteral("专用发票")},{1,0}),4,1);
        grid->addWidget(Label(QStringLiteral("个税征收方式")),4,2);
        auto assessed=qobject_cast<QComboBox*>(Input("assessed",120));
        assessed->setItemText(assessed->findData(0),QStringLiteral("普通征收"));assessed->setItemText(assessed->findData(1),QStringLiteral("核定征收"));
        auto assessment=new QWidget(this);auto row=new QHBoxLayout(assessment);row->setContentsMargins(0,0,0,0);row->setSpacing(6);
        row->addWidget(assessed);auto rate=WithUnit(Input("levyRate",65),QStringLiteral("%"));m_rate=rate;row->addWidget(rate);row->addStretch();grid->addWidget(assessment,4,3);
        auto update=[assessed,rate](){rate->setVisible(assessed->currentData().toInt()==1);};
        connect(assessed,QOverload<int>::of(&QComboBox::currentIndexChanged),this,update);update();
        connect(qobject_cast<QLineEdit*>(inputs.value("rent")),&QLineEdit::textChanged,this,[this](){SyncConditions();});
        connect(receiptCheck,&QCheckBox::toggled,this,[this](){SyncConditions();});
        connect(assessed,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){SyncConditions();});
        SyncConditions();
    }
    QString LeaseMonths() const {return m_lease->text();}
    void SetLeaseMonths(const QString& value) {m_lease->setText(value);}
    QLineEdit* LeaseInput() const {return m_lease;}
    void Sync()
    {
        for(const QString& id:{QStringLiteral("residential"),QStringLiteral("landlordPays"),QStringLiteral("ordinaryInvoice")}) {
            const int selected=qobject_cast<QComboBox*>(m_inputs.value(id))->currentData().toInt();
            for(int value:{0,1})if(auto radio=findChild<QRadioButton*>("propertyRental_"+id+QString::number(value)))radio->setChecked(value==selected);
        }
        findChild<QCheckBox*>("propertyRentalReceipt")->setChecked(qobject_cast<QComboBox*>(m_inputs.value("receipt"))->currentData().toInt()==1);
        SyncConditions();
    }
    static QString Preview(QString html)
    {
        html.remove(QRegularExpression("font-size:[^;]+;"));
        for(const QString& color:{QStringLiteral("#e8e810"),QStringLiteral("#e3dfdc"),QStringLiteral("#01c5e0"),QStringLiteral("#d87819")})
            html.replace(color,QStringLiteral("#164B82"));
        html.replace("#f4550c","#A34B00");
        return QStringLiteral("<html><head><style>body{font-family:'Microsoft YaHei UI';font-size:14px;color:#164B82;}p{margin:0 0 5px;}</style></head><body>%1</body></html>").arg(html);
    }
private:
    void SyncConditions()
    {
        auto receipt=findChild<QCheckBox*>("propertyRentalReceipt");
        const QString rent=qobject_cast<QLineEdit*>(m_inputs.value("rent"))->text();
        const bool eligible=!rent.isEmpty() && rent.toDouble()<1010;
        receipt->setVisible(eligible);
        const bool invoice=!(eligible && receipt->isChecked());
        for(int i=0;i<m_grid->count();++i) {
            int row,col,rows,cols;m_grid->getItemPosition(i,&row,&col,&rows,&cols);
            if(row==2 || row==4 || (row==3 && col>=2))
                if(auto widget=m_grid->itemAt(i)->widget())widget->setVisible(invoice);
        }
        m_rate->setVisible(invoice && qobject_cast<QComboBox*>(m_inputs.value("assessed"))->currentData().toInt()==1);
    }
    QLabel* Label(const QString& text) {auto label=new QLabel(text,this);label->setWordWrap(false);return label;}
    QWidget* Input(const QString& id,int width) {
        QWidget* input=m_inputs.value(id);input->setParent(this);input->setMinimumWidth(0);input->setFixedSize(width,28);input->show();return input;
    }
    QWidget* WithUnit(QWidget* input,const QString& text) {
        auto host=new QWidget(this);auto row=new QHBoxLayout(host);row->setContentsMargins(0,0,0,0);row->setSpacing(6);
        row->addWidget(input);row->addWidget(Label(text));row->addStretch();return host;
    }
    QWidget* Radios(const QString& id,const QStringList& labels,const QList<int>& values) {
        auto combo=qobject_cast<QComboBox*>(m_inputs.value(id));combo->setParent(this);combo->hide();
        auto host=new QWidget(this);auto row=new QHBoxLayout(host);row->setContentsMargins(0,0,0,0);row->setSpacing(16);
        auto group=new QButtonGroup(host);
        for(int i=0;i<labels.size();++i) {
            auto radio=new QRadioButton(labels[i],host);const int value=values[i];radio->setObjectName("propertyRental_"+id+QString::number(value));
            group->addButton(radio,value);row->addWidget(radio);radio->setChecked(combo->currentData().toInt()==value);
            connect(radio,&QRadioButton::clicked,combo,[combo,value](){combo->setCurrentIndex(combo->findData(value));});
            connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),radio,[combo,radio,value](){radio->setChecked(combo->currentData().toInt()==value);});
        }
        row->addStretch();return host;
    }
    QMap<QString,QWidget*> m_inputs;
    QLineEdit* m_lease=nullptr;
    QWidget* m_rate=nullptr;
    QGridLayout* m_grid=nullptr;
};
