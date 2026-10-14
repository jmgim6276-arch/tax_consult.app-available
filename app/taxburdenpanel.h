#ifndef TAXBURDENPANEL_H
#define TAXBURDENPANEL_H

#include "smarttaxengine.h"
#include <QCoreApplication>
#include <QDialog>
#include <QLabel>
#include <QMovie>
#include <QPushButton>
#include <QVBoxLayout>

// Issue79: preserve the historical QSFLKZDlg calculation paragraphs, using
// immutable engine results. R1 corrects only the gross-amount formula's sign.
namespace TaxBurdenUi {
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
        auto movie=new QMovie(directory+(abnormal?"/zzssflyc.gif":"/zzssfl.gif"),QByteArray(),this);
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
