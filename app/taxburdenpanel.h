#ifndef TAXBURDENPANEL_H
#define TAXBURDENPANEL_H
#include "contentcatalog.h"

#include "smarttaxengine.h"
#include <QCoreApplication>
#include <QDialog>
#include <QDialogButtonBox>
#include <QButtonGroup>
#include <QGridLayout>
#include <QLabel>
#include <QMovie>
#include <QPushButton>
#include <QVBoxLayout>

// Issue79: preserve the historical QSFLKZDlg calculation paragraphs, using
// immutable engine results. R1 corrects only the gross-amount formula's sign.
namespace TaxBurdenUi {
struct IndustryRate {
    QString industry;
    double rate;
};

inline QVector<IndustryRate> IndustryRates()
{
    if(ContentCatalog::Managed("industry-vat")) {
        QVector<IndustryRate> rows;
        for(const auto value:ContentCatalog::Document("industry-vat").value("entries").toArray()) {
            const auto item=value.toObject();rows.append({item.value("name").toString(),item.value("value").toDouble()});
        }
        return rows;
    }
    // Issue84 screenshot 2026-10-14 210914.png (SHA256
    // 15dae44ba0a014371eadb37ac0fe92fcd50718d7aefae51e386a0be66d4f3263).
    // These are historical reference values, not current official thresholds.
    return {
        {QStringLiteral("农副产品加工"),3.5}, {QStringLiteral("食品饮料"),4.5},
        {QStringLiteral("纺织品（化纤）"),2.25}, {QStringLiteral("纺织服装/皮革羽毛（绒）及制品"),2.91},
        {QStringLiteral("造纸及纸制品"),5.0}, {QStringLiteral("建材产品"),4.98},
        {QStringLiteral("化工产品"),3.35}, {QStringLiteral("医药制造业"),8.5},
        {QStringLiteral("卷烟加工"),12.5}, {QStringLiteral("塑料制品业"),3.5},
        {QStringLiteral("非金属矿物制品"),5.5}, {QStringLiteral("金属制品业"),2.2},
        {QStringLiteral("机械交通运输设备"),3.7}, {QStringLiteral("电子通信设备"),2.65},
        {QStringLiteral("工艺品及其他制造业"),3.5}, {QStringLiteral("电气机械及器材"),3.7},
        {QStringLiteral("电力、热力生产和供应业"),4.95}, {QStringLiteral("商业批发"),0.9},
        {QStringLiteral("商业零售"),2.5}, {QStringLiteral("其他"),3.5}
    };
}

// Reuses the historical margin-reference dialog's selection/confirm/cancel
// interaction only. The data above remains the distinct VAT reference table.
class IndustryDialog : public QDialog {
public:
    explicit IndustryDialog(int currentIndex, QWidget* parent=nullptr) : QDialog(parent)
    {
        setObjectName("taxBurdenIndustryDialog");
        setWindowTitle(QStringLiteral("各行业增值税税负率参考值"));
        setMinimumWidth(520);
        auto layout=new QVBoxLayout(this);
        auto choices=new QWidget(this);auto grid=new QGridLayout(choices);
        grid->setContentsMargins(0,0,0,0);grid->setHorizontalSpacing(10);grid->setVerticalSpacing(6);
        auto group=new QButtonGroup(choices);group->setObjectName("taxBurdenIndustryOptions");group->setExclusive(true);
        const QVector<IndustryRate> rates=IndustryRates();
        for(int index=0;index<rates.size();++index) {
            const IndustryRate& rate=rates.at(index);
            auto choice=new QPushButton(QStringLiteral("%1    %2% ").arg(rate.industry).arg(rate.rate,0,'f',rate.rate==int(rate.rate)?0:2),choices);
            choice->setObjectName("taxBurdenIndustryOption_"+QString::number(index));
            choice->setCheckable(true);choice->setMinimumHeight(34);
            choice->setToolTip(QStringLiteral("%1：%2%（历史参考值）").arg(rate.industry).arg(rate.rate,0,'f',rate.rate==int(rate.rate)?0:2));
            choice->setStyleSheet(QStringLiteral("QPushButton{background:#FFFFFF;color:#24496D;border:1px solid #B8CCE0;border-radius:3px;padding:4px 8px;text-align:left;}QPushButton:checked{background:#E7F1FB;border:1px solid #1768B3;color:#174C7D;font-weight:600;}"));
            group->addButton(choice,index);grid->addWidget(choice,index/2,index%2);
            if(index==currentIndex)choice->setChecked(true);
        }
        layout->addWidget(choices);
        auto buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,this);
        buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("确定"));
        buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));
        buttons->button(QDialogButtonBox::Ok)->setEnabled(group->checkedId()>=0);
        connect(group,QOverload<int>::of(&QButtonGroup::buttonClicked),this,[buttons](int index){buttons->button(QDialogButtonBox::Ok)->setEnabled(index>=0);});
        connect(buttons,&QDialogButtonBox::accepted,this,&QDialog::accept);
        connect(buttons,&QDialogButtonBox::rejected,this,&QDialog::reject);
        layout->addWidget(buttons);
    }

    int SelectedIndex() const
    {
        if(result()!=QDialog::Accepted)return -1;
        const auto group=findChild<QButtonGroup*>("taxBurdenIndustryOptions");
        return group?group->checkedId():-1;
    }
};

class HelpDialog : public QDialog {
public:
    HelpDialog(bool abnormal, QWidget* parent) : QDialog(parent)
    {
        setObjectName("taxBurdenHelpDialog");
        setWindowTitle(abnormal?QStringLiteral("税负率异常指什么"):
            QStringLiteral("增值税税负率计算方式"));
        auto layout=new QVBoxLayout(this);
        auto display=new QLabel(this);display->setObjectName("taxBurdenOriginalHelp");
        display->setAlignment(Qt::AlignCenter);layout->addWidget(display);
        QString directory=QString::fromLocal8Bit(qgetenv("SYY_TAX_BURDEN_HELP_PATH"));
        if(directory.isEmpty())directory=QCoreApplication::applicationDirPath()+"/tax-burden-help";
        const QString filename = abnormal ? "/zzssflyc.gif" : "/zzssfl.gif";
        const QString legacy = directory+filename;
        const QString bundled = QFile::exists(legacy) ? legacy : ":/original-help"+filename;
        auto movie=new QMovie(ContentCatalog::Path(abnormal?"animation-vat-abnormal":"animation-vat-burden",bundled),QByteArray(),this);
        movie->setObjectName("taxBurdenHelpMovie");
        setProperty("animationReady",movie->isValid());
        if(movie->isValid()) {
            movie->jumpToFrame(0);
            QSize size=movie->currentImage().size();size.scale(QSize(960,580),Qt::KeepAspectRatio);
            movie->setScaledSize(size);display->setFixedSize(size);display->setMovie(movie);movie->start();
        } else display->setText(QStringLiteral("原版说明资源缺失，请使用完整运行包。"));
        auto close=new QPushButton(QStringLiteral("关闭"),this);layout->addWidget(close);
        connect(close,&QPushButton::clicked,this,&QDialog::accept);
    }
};

inline QString Amount(double value) { return QString::number(value, 'f', 2); }

inline QString ResultHtml(const SmartTaxResult& result, bool salesSection)
{
    if (!result.ok) return QString();
    QMap<QString, double> values;
    for (const SmartTaxRow& row : result.rows) values.insert(row.id, row.value);
    const QString rate = QString::number(result.inputsInYuan.value("outputRate"), 'g', 12);
    const QString burden = Amount(result.inputsInYuan.value("burden"));
    const QString start = QStringLiteral("<html><head><style>p{margin:0 0 3px 0;}"
        "strong{color:#FFFFFF;}</style></head><body>");
    if (salesSection) {
        return start + QStringLiteral(
            "<p>当月可开具的增值税发票<strong>不含税金额</strong>为：<strong>%1</strong> 元</p>"
            "<p> = %2 ÷ (%3% - %4%)</p>"
            "<p>当月可开具的增值税发票<strong>价税合计</strong>为：<strong>%5</strong> 元</p>"
            "<p> = %1 × (1 + %3%)</p></body></html>")
            .arg(Amount(values.value("sales")), Amount(result.inputsInYuan.value("credit")),
                 rate, burden, Amount(values.value("gross")));
    }
    return start + QStringLiteral(
        "<p>当月可抵扣的<strong>进项税额</strong>为：<strong>%1</strong> 元</p>"
        "<p> = %2 × (%3% - %4%)</p></body></html>")
        .arg(Amount(values.value("credit")), Amount(result.inputsInYuan.value("sales")), rate, burden);
}
}

#endif
