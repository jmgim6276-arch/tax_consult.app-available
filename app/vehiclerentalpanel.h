#pragma once

#include "dialogs/socialcontributiondialog.h"
#include "sourcehover.h"
#include "dialogs/deductionitemsdialog.h"
#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QRegularExpression>
#include <QSignalBlocker>
#include <QTextBrowser>
#include <QVBoxLayout>
#include <cmath>
#include <functional>
#include <QMap>
#include <QPointer>

// Issue81: presentation only. Hidden original fields keep the shared request,
// draft and validation contract; the engine and historical prose are unchanged.
class VehicleRentalPanel : public QWidget
{
public:
    std::function<bool()> allowed;
    explicit VehicleRentalPanel(const QMap<QString,QWidget*>& fields,QWidget* parent=nullptr)
        : QWidget(parent),m_fields(fields)
    {
        setObjectName("vehicleRentalPanel");
        setStyleSheet(QStringLiteral(
            "QWidget#vehicleRentalPanel{background:transparent;}"
            "QWidget#vehicleRentalPanel QLabel,QWidget#vehicleRentalPanel QCheckBox{color:#164B82;font-size:14px;}"
            "QWidget#vehicleRentalPanel QLineEdit,QWidget#vehicleRentalPanel QComboBox{min-height:0;font-size:14px;padding:3px 7px;}"));
        auto layout=new QVBoxLayout(this);layout->setContentsMargins(0,0,0,0);layout->setSpacing(8);
        auto title=new QLabel(QStringLiteral("个人将车辆租给公司使用，每月收取月租金，要缴哪些税？"),this);
        title->setObjectName("vehicleRentalHeading");title->setAlignment(Qt::AlignCenter);
        title->setWordWrap(true);title->setStyleSheet(QStringLiteral("color:#164B82;font-size:18px;font-weight:600;"));
        layout->addWidget(title);layout->addSpacing(10);
        for(QWidget* field:m_fields){field->setParent(this);field->hide();}
        auto grid=new QGridLayout;grid->setContentsMargins(0,0,0,0);
        grid->setHorizontalSpacing(10);grid->setVerticalSpacing(8);
        const QStringList ids={"rent","months"};
        const QStringList captions={QStringLiteral("月租金金额"),QStringLiteral("月租金支付周期")};
        for(int i=0;i<ids.size();++i){
            auto label=new QLabel(captions[i],this);label->setBuddy(m_fields.value(ids[i]));
            grid->addWidget(label,0,i*4);auto field=m_fields.value(ids[i]);
            field->setMinimumWidth(120);field->setMaximumWidth(QWIDGETSIZE_MAX);field->setFixedHeight(30);
            grid->addWidget(field,0,i*4+1);field->show();grid->setColumnStretch(i*4+1,1);
            grid->addWidget(new QLabel(i==0?QStringLiteral("元"):QStringLiteral("月"),this),0,i*4+2);
        }
        grid->setColumnMinimumWidth(3,24);layout->addLayout(grid);
        auto regionRow=new QHBoxLayout;regionRow->setContentsMargins(0,0,0,0);
        auto regionLabel=new QLabel(QStringLiteral("所在地区"),this);regionLabel->setBuddy(m_fields.value("region"));
        regionRow->addWidget(regionLabel);auto region=m_fields.value("region");
        region->setFixedSize(130,30);region->show();regionRow->addWidget(region);regionRow->addStretch();layout->addLayout(regionRow);
        AddChoice(layout,"agreement",QStringLiteral("与车主签订了租车协议"));
        auto employeeRow=new QHBoxLayout;employeeRow->setContentsMargins(0,0,0,0);
        auto employeeHost=new QWidget(this);auto employeeLayout=new QVBoxLayout(employeeHost);
        employeeLayout->setContentsMargins(0,0,0,0);AddChoice(employeeLayout,"employee",QStringLiteral("车主在公司上班，有在公司领取工资"));
        employeeRow->addWidget(employeeHost);
        m_wages=new QPushButton(QStringLiteral("工资与扣除…"),this);m_wages->setObjectName("vehicleRentalWages");
        m_wages->setFixedHeight(28);employeeRow->addWidget(m_wages);employeeRow->addStretch();layout->addLayout(employeeRow);
        connect(m_wages,&QPushButton::clicked,this,[this](){OpenWages();});
        RefreshConditions();
    }

    void RefreshConditions()
    {
        for(const char* id:{"agreement","employee","salary","social","fund","special"})m_fields.value(id)->hide();
        m_wages->setVisible(Choice("agreement")==0 && Choice("employee")==1);
    }

    void OpenWages()
    {
        if(allowed && !allowed())return;
        // A scenario can be replaced while the nested modal loop is running.
        // Keep the dialog out of the disposable panel and never commit to a dead panel.
        QPointer<VehicleRentalPanel> alive(this);
        QDialog dialog(window());dialog.setObjectName("vehicleRentalWageDialog");
        dialog.setWindowFlags(dialog.windowFlags() & ~Qt::WindowContextHelpButtonHint);
        connect(this,&QObject::destroyed,&dialog,&QDialog::reject);
        dialog.setWindowTitle(QStringLiteral("车主工资与个人扣除（元/月）"));dialog.setMinimumWidth(440);
        auto layout=new QVBoxLayout(&dialog);auto form=new QFormLayout;layout->addLayout(form);
        const QStringList ids={"salary","social","fund","special"};
        const QStringList labels={QStringLiteral("车主每月工资"),QStringLiteral("个人社保"),QStringLiteral("个人公积金"),QStringLiteral("专项附加扣除")};
        QMap<QString,QLineEdit*> edits;
        for(int i=0;i<ids.size();++i){
            auto edit=new QLineEdit(qobject_cast<QLineEdit*>(m_fields.value(ids[i]))->text(),&dialog);
            edit->setObjectName("vehicleRentalWage_"+ids[i]);edits.insert(ids[i],edit);form->addRow(labels[i],edit);
        }
        auto tools=new QHBoxLayout;
        auto social=new QPushButton(QStringLiteral("测算社保和公积金"),&dialog);
        auto deductions=new QPushButton(QStringLiteral("测算专项附加扣除"),&dialog);
        social->setObjectName("vehicleRentalSocialEstimate"); deductions->setObjectName("vehicleRentalDeductionEstimate");
        tools->addWidget(social); tools->addWidget(deductions); layout->addLayout(tools);
        auto socialDraft=m_socialRules; auto deductionDraft=m_deduction;
        connect(social,&QPushButton::clicked,&dialog,[&] {
            if (!alive || (allowed && !allowed())) return;
            SocialContributionDialog picker(socialDraft,&dialog);
            if (picker.exec()!=QDialog::Accepted || !alive || (allowed && !allowed())) return;
            socialDraft=picker.Selection();
            const auto amount=SocialContribution::Calculate(socialDraft,0);
            edits["social"]->setText(QString::number(amount.employeeSocial/100.0,'f',2));
            edits["fund"]->setText(QString::number(amount.employeeHousing/100.0,'f',2));
        });
        connect(deductions,&QPushButton::clicked,&dialog,[&] {
            if (!alive || (allowed && !allowed())) return;
            DeductionItemsDialog picker(deductionDraft,&dialog);
            if (picker.exec()!=QDialog::Accepted || !alive || (allowed && !allowed())) return;
            deductionDraft=picker.Selection();
            edits["special"]->setText(QString::number(deductionDraft.result.monthlySpecialCents/100.0,'f',2));
        });
        auto error=new QLabel(&dialog);error->setObjectName("vehicleRentalWageError");error->setWordWrap(true);
        error->setStyleSheet(QStringLiteral("color:#B4233F;"));layout->addWidget(error);
        auto buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,&dialog);
        buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("确定"));
        buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));layout->addWidget(buttons);
        connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
        connect(buttons,&QDialogButtonBox::accepted,&dialog,[&](){
            for(int i=0;i<ids.size();++i){bool ok=false;const double amount=edits[ids[i]]->text().trimmed().toDouble(&ok);
                if(!ok || !std::isfinite(amount) || amount<0 || (i==0 && amount<=0)){
                    error->setText(QStringLiteral("请填写有效的%1%2。").arg(labels[i],i==0?QStringLiteral("（须大于0）"):QStringLiteral("（不能为负）")));
                    edits[ids[i]]->setFocus();return;
                }
            }
            dialog.accept();
        });
        SourceHover tips(&dialog);
        tips.setScenario("vehicle-rental");
        const int answer=dialog.exec();
        if(!alive || answer!=QDialog::Accepted || (allowed && !allowed()))return;
        m_socialRules=socialDraft; m_deduction=deductionDraft;
        // Nothing mutates the live request until the complete modal is accepted.
        for(const QString& id:ids)qobject_cast<QLineEdit*>(m_fields.value(id))->setText(edits[id]->text().trimmed());
    }

    static QString Preview(QString html)
    {
        html.remove(QStringLiteral("<h3>原版计算过程与说明</h3>"));
        html.replace(QStringLiteral("background-color:#050f28;color:#F0F0F0;padding:18px;line-height:1.8"),
            QStringLiteral("color:#164B82"));
        const QPair<const char*,const char*> colors[]={
            {"#e8e810","#9A5800"},{"#f4550c","#B4233F"},{"#01c5e0","#1768B3"},
            {"#e3dfdc","#164B82"},{"#F0F0F0","#164B82"},{"#d87819","#8A4D00"}};
        for(const auto& color:colors)html.replace(QLatin1String(color.first),QLatin1String(color.second),Qt::CaseInsensitive);
        return QStringLiteral("<html><head><style>p{margin:0 0 4px;}body{font-family:'Microsoft YaHei UI';font-size:14px;color:#164B82;}</style></head><body>%1</body></html>").arg(html);
    }
private:
    int Choice(const QString& id) const {return qobject_cast<QComboBox*>(m_fields.value(id))->currentData().toInt();}
    void AddChoice(QVBoxLayout* layout,const QString& id,const QString& text)
    {
        auto combo=qobject_cast<QComboBox*>(m_fields.value(id));
        auto check=new QCheckBox(text,this);check->setObjectName("vehicleRental_"+id);
        check->setChecked(combo->currentData().toInt()==1);layout->addWidget(check);
        connect(check,&QCheckBox::toggled,this,[combo](bool value){combo->setCurrentIndex(combo->findData(value?1:0));});
        connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),check,[combo,check](){
            const QSignalBlocker blocker(check);check->setChecked(combo->currentData().toInt()==1);
        });
    }
    QMap<QString,QWidget*> m_fields;
    SocialContributionRules m_socialRules;
    DeductionSnapshot m_deduction;
    QPushButton* m_wages=nullptr;
};
