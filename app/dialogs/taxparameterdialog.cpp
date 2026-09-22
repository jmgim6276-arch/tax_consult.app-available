#include "taxparameterdialog.h"
#include <QComboBox>
#include <QDateEdit>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QDialogButtonBox>
#include <QLabel>
#include <QLineEdit>
#include <QTextBrowser>
#include <QPushButton>
#include <QApplication>
#include <QClipboard>
#include <QSet>
#include <QLocale>

TaxParameterDialog::TaxParameterDialog(QWidget* parent):QDialog(parent)
{
    setObjectName("taxParameterDialog");setWindowTitle(QStringLiteral("参数与适用依据查询"));resize(780,640);
    setFont(QFont(QStringLiteral("Microsoft YaHei"),10));
    setStyleSheet("QDialog {background:#f5f7fa;color:#24313e;} QTextBrowser,QComboBox,QDateEdit {background:white;color:#24313e;} QPushButton {padding:6px 10px;}");
    auto layout=new QVBoxLayout(this);
    auto note=new QLabel(QStringLiteral("按项目、地区和适用日期查阅已核对的参数版本。全国性标准请选择“全国”。未收录不代表零；请查证后手工填写原表单。关闭本窗口保留原输入。"),this);
    note->setWordWrap(true);layout->addWidget(note);
    auto form=new QFormLayout;layout->addLayout(form);
    m_parameter=new QComboBox(this);m_parameter->setObjectName("parameterId");
    m_region=new QComboBox(this);m_region->setObjectName("parameterRegion");m_region->setEditable(true);
    m_date=new QDateEdit(QDate::currentDate(),this);m_date->setObjectName("parameterDate");
    m_date->setLocale(QLocale(QLocale::Chinese,QLocale::China));m_date->setDisplayFormat("yyyy-MM-dd");m_date->setCalendarPopup(true);m_date->setDateRange(QDate(1900,1,1),QDate(2100,12,31));
    form->addRow(QStringLiteral("参数项目"),m_parameter);form->addRow(QStringLiteral("地区（可手工输入）"),m_region);form->addRow(QStringLiteral("适用日期"),m_date);
    m_result=new QTextBrowser(this);m_result->setObjectName("parameterResult");m_result->setOpenExternalLinks(true);layout->addWidget(m_result);
    m_catalog.Load();QSet<QString> ids,regions;
    for(const auto& version:m_catalog.Versions()) {
        if(!ids.contains(version.id)){m_parameter->addItem(version.label,version.id);ids.insert(version.id);}
        if(!regions.contains(version.region)){m_region->addItem(version.region);regions.insert(version.region);}
    }
    auto buttons=new QDialogButtonBox(QDialogButtonBox::Close,this);layout->addWidget(buttons);
    buttons->button(QDialogButtonBox::Close)->setText(QStringLiteral("返回表单"));
    auto copy=buttons->addButton(QStringLiteral("复制查询结果与来源"),QDialogButtonBox::ActionRole);copy->setObjectName("parameterCopy");
    connect(copy,&QPushButton::clicked,this,[this](){QApplication::clipboard()->setText(m_result->toPlainText());});
    connect(buttons,&QDialogButtonBox::rejected,this,&QDialog::reject);
    connect(m_parameter,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){Refresh();});
    connect(m_region,&QComboBox::currentTextChanged,this,[this](){Refresh();});
    connect(m_date,&QDateEdit::dateChanged,this,[this](){Refresh();});Refresh();
}

void TaxParameterDialog::Refresh()
{
    if(!m_catalog.Error().isEmpty()){m_result->setPlainText(m_catalog.Error());return;}
    TaxParameterVersion version;
    if(!m_catalog.Find(m_parameter->currentData().toString(),m_region->currentText().trimmed(),m_date->date(),version)) {
        m_result->setPlainText(QStringLiteral("未收录该项目在此地区、此日期的可用版本。\n请核对主管部门文件后手工填写；不要沿用相邻年份或其他地区的值。\n社保费率、公积金基数和比例尚未收录，仍需按当地文件填写。\n这也可能是所选日期超出了数据核对覆盖期，不表示政策已失效。"));return;
    }
    const QString ending=version.effectiveTo.isValid()?version.effectiveTo.toString(Qt::ISODate):QStringLiteral("来源未列终止日期");
    m_result->setHtml(QStringLiteral("<h2>%1</h2><p><b>%2 %3</b></p><p>地区：%4<br>适用起日：%5<br>政策终止日：%6<br>已收录覆盖至：%7<br>核查日期：%8</p><h3>适用条件与口径</h3><p>%9</p><h3>官方依据</h3><p><a href='%10'>%11</a><br>%10</p><p>这是参数标准，不是个人可直接扣除的总额；先核对资格、分摊、月份及扣除环节，再填写原表单。覆盖截止是本地数据边界，不等于政策终止。</p>")
        .arg(version.label.toHtmlEscaped(),QString::number(version.value,'f',2),version.unit.toHtmlEscaped(),version.region.toHtmlEscaped(),version.effectiveFrom.toString(Qt::ISODate),ending,version.coveredThrough.toString(Qt::ISODate),version.checkedOn.toString(Qt::ISODate),version.conditions.toHtmlEscaped())
        .arg(version.sourceUrl.toHtmlEscaped(),version.sourceTitle.toHtmlEscaped()));
}
