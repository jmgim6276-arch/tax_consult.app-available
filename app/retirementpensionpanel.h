#pragma once

#include "retirementregions.h"
#include "customererror.h"
#include "pensiondatatransport.h"
#include "smarttaxengine.h"
#include "dialogs/socialcontributiondialog.h"
#include <QApplication>
#include <QClipboard>
#include <QComboBox>
#include <QDateEdit>
#include <QJsonDocument>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include "fieldicons.h"
#include <QRadioButton>
#include <QRegularExpression>
#include <QScrollBar>
#include <QSignalBlocker>
#include <QSettings>
#include <QSpinBox>
#include <QStyle>
#include <QTextBrowser>
#include <QTextDocument>
#include <QToolButton>
#include <functional>
#include <cmath>

namespace RetirementUi {
inline bool IsScenario(const QString& id) {return id=="retirement-age" || id=="pension";}

// Keep the calculation and saved HTML untouched. Adapt only display styles.
inline QString DisplayHtml(QString html,int pixels)
{
    html.remove(QRegularExpression(QStringLiteral("(?:font-size|line-height)\\s*:[^;\"']*;?"),QRegularExpression::CaseInsensitiveOption));
    const QMap<QString,QString> colors={{"#050f28","#FFFFFF"},{"#F0F0F0","#163A5F"},
        {"#e8e810","#1768B3"},{"#e3dfdc","#163A5F"},
        {"#01c5e0","#1768B3"},{"#d87819","#855016"},{"#ef63fc","#9B356A"},{"#f4550c","#A34B00"}};
    for(auto it=colors.constBegin();it!=colors.constEnd();++it)html.replace(it.key(),it.value(),Qt::CaseInsensitive);
    return QStringLiteral("<html><head><style>body{font-family:'Microsoft YaHei UI';font-size:%1px;color:#163A5F;}"
        "p{margin:0 0 3px;}h3{font-size:%1px;margin:0 0 5px;}strong{font-weight:600;}</style></head><body>%2</body></html>")
        .arg(pixels).arg(html);
}

class ResultView : public QTextBrowser {
public:
    explicit ResultView(QWidget* parent):QTextBrowser(parent)
    {
        setObjectName("retirementResult");setMinimumSize(0,0);setFrameShape(QFrame::NoFrame);
        setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);setOpenLinks(false);
        setStyleSheet("QTextBrowser#retirementResult{background:#FFFFFF;color:#163A5F;border:1px solid #9ABFE5;border-radius:4px;padding:4px;}");
    }
    void SetContent(const QString& html) {m_html=html;Refit();}
    QString OriginalHtml() const {return m_html;}
    void Refit()
    {
        if(m_fitting)return;m_fitting=true;
        document()->setDocumentMargin(5);
        for(int pixels=16;pixels>=14;--pixels) {
            setHtml(DisplayHtml(m_html,pixels));document()->setTextWidth(viewport()->width());
            const bool fits=document()->size().height()<=viewport()->height();
            setProperty("completeContentFits",fits);setProperty("fittedFontPixels",pixels);
            if(fits)break;
        }
        verticalScrollBar()->setValue(0);horizontalScrollBar()->setValue(0);m_fitting=false;
    }
protected:
    void resizeEvent(QResizeEvent* event) override {QTextBrowser::resizeEvent(event);Refit();}
private:
    QString m_html;bool m_fitting=false;
};

class Panel : public QWidget {
public:
    explicit Panel(QWidget* parent=nullptr):QWidget(parent)
    {
        setObjectName("retirementPensionPanel");setMinimumSize(0,0);
        setStyleSheet(QStringLiteral(
            "QWidget#retirementPensionPanel{background:#FFFFFF;color:#163A5F;}"
            "QWidget#retirementPensionPanel QLabel,QWidget#retirementPensionPanel QRadioButton{color:#163A5F;font-size:14px;}"
            "QWidget#retirementPensionPanel QLineEdit,QWidget#retirementPensionPanel QSpinBox,QWidget#retirementPensionPanel QDateEdit,QWidget#retirementPensionPanel QComboBox{background:#FFFFFF;color:#163A5F;border:1px solid #A9C5E2;border-radius:3px;min-height:0;padding:0 4px;font-size:14px;}"
            "QWidget#retirementPensionPanel QPushButton{background:#EEF5FC;color:#1768B3;border:1px solid #A9C5E2;border-radius:4px;min-height:0;padding:0 9px;font-size:14px;}"
            "QWidget#retirementPensionPanel QPushButton:hover{background:#E1EFFC;}"
            "QWidget#retirementPensionPanel QPushButton:focus{border:2px solid #1768B3;}"
            "QWidget#retirementPensionPanel QPushButton:disabled{color:#6C879F;background:#F7FBFF;}"
            "QWidget#retirementPensionPanel *[inputError=true]{border:1px solid #B4233F;}"));
        auto root=new QVBoxLayout(this);root->setContentsMargins(0,0,0,0);root->setSpacing(8);
        auto title=new QLabel(QStringLiteral("选择所在地区，输入出生年月，测算退休年龄，以及每月能够领取到的养老金"),this);
        title->setStyleSheet("color:#164B82;font-size:16px;font-weight:600;");title->setAlignment(Qt::AlignCenter);root->addWidget(title);
        auto first=new QHBoxLayout;first->setSpacing(7);
        first->addWidget(new QLabel(QStringLiteral("退休地区"),this));
        m_region=new QPushButton(QStringLiteral("请选择地区  ▾"),this);m_region->setObjectName("retirementRegion");m_region->setFixedSize(187,28);first->addWidget(m_region);
        first->addSpacing(12);first->addWidget(new QLabel(QStringLiteral("已参保年限"),this));
        m_years=Spin("insuredYears",0,80,20,63);first->addWidget(m_years);first->addWidget(new QLabel(QStringLiteral("年"),this));
        first->addSpacing(12);first->addWidget(new QLabel(QStringLiteral("每月社保缴费基数"),this));
        m_contribution=Money("contributionBase",QStringLiteral("6000"));first->addWidget(m_contribution,1);first->addWidget(UnitLabel());
        auto social=new QToolButton(this);social->setObjectName("retirementSocialEdit");social->setFixedSize(25,27);
        social->setAccessibleName(QStringLiteral("编辑社保缴费基数"));social->setToolTip(QStringLiteral("打开社保设置，确认后回填所选地区最低社保基数"));
        social->setIcon(FieldIcons::edit());social->setIconSize(QSize(20,20));social->setStyleSheet("QToolButton{background:transparent;border:0;}");first->addWidget(social);root->addLayout(first);
        auto second=new QHBoxLayout;second->setSpacing(8);second->addWidget(new QLabel(QStringLiteral("退休身份"),this));
        m_type=new QComboBox(this);m_type->setObjectName("smartTaxInput_retirementType");m_type->hide();m_fields.insert("retirementType",m_type);
        const QStringList names={QStringLiteral("男同志"),QStringLiteral("女干部"),QStringLiteral("女工人")};
        for(int i=0;i<3;++i) {
            m_type->addItem(names[i],i);auto radio=new QRadioButton(names[i],this);radio->setObjectName("retirementIdentity_"+QString::number(i));radio->setChecked(i==0);second->addWidget(radio);
            connect(radio,&QRadioButton::clicked,this,[this,i](){m_type->setCurrentIndex(i);});
            connect(m_type,QOverload<int>::of(&QComboBox::currentIndexChanged),radio,[radio,i](int index){radio->setChecked(index==i);});
        }
        second->addSpacing(12);second->addWidget(new QLabel(QStringLiteral("出生年月"),this));
        m_birthYear=Spin("birthYear",1900,2100,1970,77);m_birthMonth=Spin("birthMonth",1,12,1,58);
        second->addWidget(m_birthYear);second->addWidget(new QLabel(QStringLiteral("年"),this));second->addWidget(m_birthMonth);second->addWidget(new QLabel(QStringLiteral("月"),this));
        second->addStretch();second->addWidget(new QLabel(QStringLiteral("测算日期"),this));
        m_date=new QDateEdit(QDate::currentDate(),this);m_date->setObjectName("smartTaxInput_asOfDate");m_date->setCalendarPopup(true);m_date->setDisplayFormat("yyyy-MM-dd");m_date->setFixedSize(127,28);m_fields.insert("asOfDate",m_date);second->addWidget(m_date);root->addLayout(second);
        // Unqualified annual data stays automatic. Show inputs when a region
        // has multiple eligible populations or an applicable value is unknown.
        m_baseLabel=new QLabel(this);m_baseLabel->setObjectName("retirementBaseLabel");m_baseLabel->hide();
        m_base=Money("localBase",QString());m_base->setPlaceholderText(QStringLiteral("填写所选地区上年计发基数"));m_base->setMaximumWidth(210);m_base->hide();
        m_baseUnit=UnitLabel();m_baseUnit->setObjectName("retirementBaseUnit");m_baseUnit->hide();
        m_update=new QPushButton(QStringLiteral("更新地区数据"),this);m_update->setObjectName("retirementUpdateData");m_update->setFixedHeight(28);m_update->hide();
        auto settings=new QPushButton(QStringLiteral("更新设置"),this);settings->setObjectName("retirementUpdateSettings");settings->setFixedHeight(28);settings->hide();
        auto amountUnit=new QLabel(QStringLiteral("金额单位"),this);amountUnit->setObjectName("retirementAmountUnitLabel");amountUnit->hide();
        m_unitChoice=new QComboBox(this);m_unitChoice->setObjectName("retirementUnit");m_unitChoice->addItems({QStringLiteral("元"),QStringLiteral("万元")});m_unitChoice->setFixedSize(83,28);m_unitChoice->hide();
        m_dataStatus=new QLabel(this);m_dataStatus->setObjectName("retirementDataStatus");m_dataStatus->setTextFormat(Qt::PlainText);m_dataStatus->setWordWrap(true);
        m_dataStatus->setStyleSheet("color:#526D88;font-size:12px;");m_dataStatus->hide();
        auto basisInput=new QHBoxLayout;
        basisInput->addWidget(m_baseLabel);basisInput->addWidget(m_base);basisInput->addWidget(m_baseUnit);
        m_useBase=new QPushButton(QStringLiteral("确认适用并采用"),this);m_useBase->setObjectName("retirementAcceptBasis");
        m_useBase->hide();basisInput->addWidget(m_useBase);
        m_scopeHint=new QLabel(this);m_scopeHint->setObjectName("retirementBasisScope");m_scopeHint->setTextFormat(Qt::PlainText);
        m_scopeHint->setWordWrap(true);m_scopeHint->hide();root->addWidget(m_scopeHint);
        connect(m_useBase,&QPushButton::clicked,this,[this](){
            const auto entry=m_catalog.Find(m_regionName,m_basisYear);
            if(!entry || !entry->confirmCoverage)return;
            {const QSignalBlocker block(m_base);m_base->setText(QString::number(entry->cents/(m_unit?1000000.0:100.0),'f',m_unit?6:2));}
            m_baseManual=false;Changed();
        });
        basisInput->addStretch();root->addLayout(basisInput);root->addWidget(m_dataStatus);
        auto actions=new QHBoxLayout;actions->setSpacing(18);actions->addStretch();
        m_age=new QPushButton(QStringLiteral("单独测算退休年龄"),this);m_age->setObjectName("retirementCalculateAge");m_age->setFixedSize(180,34);actions->addWidget(m_age);
        m_pension=new QPushButton(QStringLiteral("测算退休时每月能领取的养老金金额"),this);m_pension->setObjectName("retirementCalculatePension");m_pension->setFixedSize(310,34);
        m_pension->setStyleSheet("QPushButton{background:#1768B3;color:#FFFFFF;}QPushButton:disabled{background:#E6EFF8;color:#6C879F;}");actions->addWidget(m_pension);
        auto clear=new QPushButton(QStringLiteral("清空测算结果"),this);clear->setObjectName("retirementClearResult");clear->setFixedSize(150,34);actions->addWidget(clear);actions->addStretch();root->addLayout(actions);
        m_notice=new QLabel(this);m_notice->setObjectName("retirementStatus");m_notice->setWordWrap(true);m_notice->setStyleSheet("color:#526D88;font-size:12px;");root->addWidget(m_notice);
        m_result=new ResultView(this);root->addWidget(m_result,1);
        auto footer=new QHBoxLayout;footer->addStretch();
        m_copy=new QPushButton(QStringLiteral("复制结果"),this);m_copy->setObjectName("retirementCopy");m_copy->setFixedHeight(27);footer->addWidget(m_copy);
        m_save=new QPushButton(QStringLiteral("保存测算单"),this);m_save->setObjectName("retirementSave");m_save->setFixedHeight(27);footer->addWidget(m_save);root->addLayout(footer);
        connect(m_region,&QPushButton::clicked,this,[this](){
            if(!Allowed())return;RegionDialog dialog(m_regionName,this);dialog.PlaceBelow(m_region);
            if(dialog.exec()==QDialog::Accepted && Allowed())SetRegion(dialog.Selection());
        });
        connect(social,&QToolButton::clicked,this,[this](){OpenSocial();});
        connect(m_update,&QPushButton::clicked,this,[this](){StartDataUpdate();});
        connect(settings,&QPushButton::clicked,this,[this](){ConfigureUpdate();});
        connect(m_age,&QPushButton::clicked,this,[this](){m_mode="retirement-age";if(calculate)calculate();});
        connect(m_pension,&QPushButton::clicked,this,[this](){m_mode="pension";if(calculate)calculate();});
        connect(clear,&QPushButton::clicked,this,[this](){Changed();});
        connect(m_copy,&QPushButton::clicked,this,[this](){if(Allowed())QApplication::clipboard()->setText(m_result->toPlainText());});
        connect(m_save,&QPushButton::clicked,this,[this](){if(Allowed() && save)save();});
        connect(m_unitChoice,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](int unit){if(changeUnit)changeUnit(unit);else SetUnit(unit);});
        connect(m_type,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){Changed();});
        connect(m_base,&QLineEdit::textChanged,this,[this](){
            m_baseManual=true;m_dataStatus->setText(QStringLiteral("手工填写：%1 · %2年度计发基数。").arg(m_regionName).arg(m_basisYear));
            m_dataStatus->setToolTip(QString());
        });
        connect(m_date,&QDateEdit::dateChanged,this,[this](const QDate& date){const bool yearChanged=m_basisYear!=date.year()-1;UpdateYear();if(yearChanged)ApplyRegionBase();Changed();});
        QString dataError;m_catalog.Load(BaseCatalog::InitialPath(),BaseCatalog::CachePath(),&dataError);
        QSettings preferences;m_updateOrigin=QUrl(preferences.value("pensionData/origin").toString());
        if(!DataTransport::ValidOrigin(m_updateOrigin)) {
            QFile source(QCoreApplication::applicationDirPath()+"/pension-data/source.json");
            if(source.open(QIODevice::ReadOnly))m_updateOrigin=QUrl(QJsonDocument::fromJson(source.read(2048)).object().value("origin").toString());
        }
        UpdateYear();ApplyRegionBase();ClearResult();if(!dataError.isEmpty())m_dataStatus->setText(CustomerError::Safe(dataError));
    }
    ~Panel() override
    {
        if(m_updateWorker){disconnect(m_updateWorker,nullptr,this,nullptr);m_updateWorker->requestInterruption();m_updateWorker->wait();delete m_updateWorker;}
    }
    std::function<void()> calculate,changed,save;
    std::function<void(int)> changeUnit;
    std::function<bool()> allowed;
    QMap<QString,QWidget*> Fields() const {return m_fields;}
    QString ScenarioId() const {return m_mode;}
    QString Region() const {return m_regionName;}
    QString WithRegion(QString html) const
    {
        if(!m_regionName.isEmpty())html.replace(QStringLiteral("所填地区"),m_regionName.toHtmlEscaped());
        html.remove(QRegularExpression(QStringLiteral("^\\s*<h3\\b[^>]*>\\s*计算过程与说明\\s*</h3>\\s*"),QRegularExpression::CaseInsensitiveOption));
        return html;
    }
    int Unit() const {return m_unit;}
    QString DataReference() const
    {
        if(m_base->text().trimmed().isEmpty())return {};
        if(m_baseManual)return QStringLiteral("养老金计发基数：%1，%2年度，手工填写。").arg(m_regionName).arg(m_basisYear);
        const auto entry=m_catalog.Find(m_regionName,m_basisYear);
        return entry?QStringLiteral("养老金计发基数：%1，%2年度，%3元/月；数据版本%4；%5；内容SHA256 %6。")
            .arg(m_regionName).arg(m_basisYear).arg(entry->cents/100.0,0,'f',2).arg(m_catalog.Version()).arg(entry->source,m_catalog.Digest()):QString();
    }
    void SetActive(bool active) {
        m_active=active;
        if(!active){++m_dataRevision;ClearResult();if(m_updateWorker){m_updateWorker->requestInterruption();m_dataStatus->setText(QStringLiteral("本次更新已取消，保留原地区数据。"));}}
    }
    void SetMode(const QString& id) {m_mode=id;}
    void SetRegion(const QString& name)
    {
        if(name==m_regionName)return;m_regionName=name;
        m_region->setText(m_region->fontMetrics().elidedText(name,Qt::ElideRight,160)+QStringLiteral(" ▾"));m_region->setToolTip(name);
        ApplyRegionBase();Changed();
    }
    void SetUnit(int unit)
    {
        if(m_unit==unit)return;
        const double factor=unit?0.0001:10000.0;
        for(QLineEdit* edit:{m_base,m_contribution}) {
            bool ok=false;const double value=edit->text().toDouble(&ok);
            if(ok && std::isfinite(value)){const QSignalBlocker block(edit);edit->setText(QString::number(value*factor,'g',15));}
        }
        m_unit=unit;{const QSignalBlocker block(m_unitChoice);m_unitChoice->setCurrentIndex(unit);}
        for(QLabel* label:m_units)label->setText(unit?QStringLiteral("万元"):QStringLiteral("元"));Changed();
    }
    QVariantMap Draft() const
    {
        QVariantMap draft={{"_unit",m_unit},{"_retirementRegion",m_regionName},{"retirementType",m_type->currentData()},
            {"birthYear",m_birthYear->value()},{"birthMonth",m_birthMonth->value()},{"asOfDate",m_date->date()},
            {"insuredYears",m_years->value()},{"contributionBase",m_contribution->text()},{"localBase",m_base->text()}};
        return draft;
    }
    bool Request(SmartTaxRequest* request,QString* error,QString* field) const
    {
        request->scenarioId=m_mode;request->unit=SmartTaxRequest::Unit(m_unit);
        const QDate date=m_date->date();request->values={{"retirementType",double(m_type->currentData().toInt())},
            {"birthYear",double(m_birthYear->value())},{"birthMonth",double(m_birthMonth->value())},
            {"asOfDate",double(date.year()*10000+date.month()*100+date.day())}};
        if(m_mode=="retirement-age")return true;
        if(m_regionName.isEmpty()){*error=QStringLiteral("请选择退休地区。");*field="_retirementRegion";return false;}
        request->values.insert("insuredYears",m_years->value());
        for(const QString& id:QStringList{"contributionBase","localBase"}) {
            auto edit=qobject_cast<QLineEdit*>(m_fields.value(id));bool ok=false;const double value=edit->text().trimmed().toDouble(&ok);
            if(!ok || !std::isfinite(value) || (id=="localBase" && value<=0)) {*error=id=="localBase"?QStringLiteral("请填写所选地区对应年度的正数养老金计发基数。"):QStringLiteral("请填写每月社保缴费基数。");*field=id;return false;}
            request->values.insert(id,value);
        }
        return true;
    }
    void ClearResult()
    {
        m_result->SetContent(QString());m_copy->setEnabled(false);m_save->setEnabled(false);
        m_region->setProperty("inputError",false);m_region->style()->unpolish(m_region);m_region->style()->polish(m_region);
        for(QWidget* field:m_fields){field->setProperty("inputError",false);field->style()->unpolish(field);field->style()->polish(field);}
        m_notice->setText(QStringLiteral("社保弹窗确认回填所选地区最低缴费基数；可按个人实际情况手工调整。"));
        m_notice->setStyleSheet("color:#526D88;font-size:12px;");
    }
    void ShowError(const QString& error,const QString& field)
    {
        ClearResult();m_notice->setText(CustomerError::Safe(error));m_notice->setStyleSheet("color:#B4233F;font-size:13px;");
        QWidget* input=field=="_retirementRegion"?static_cast<QWidget*>(m_region):m_fields.value(field);
        if(input){input->setProperty("inputError",true);input->style()->unpolish(input);input->style()->polish(input);input->setFocus();}
    }
    void ShowResult(const SmartTaxResult& result)
    {
        m_result->SetContent(WithRegion(result.detailHtml));m_copy->setEnabled(true);m_save->setEnabled(true);
        m_notice->setText(QStringLiteral("测算日期：%1　退休地区：%2　计发基数年度：%3")
            .arg(m_date->date().toString("yyyy-MM-dd"),m_regionName.isEmpty()?QStringLiteral("未选择"):m_regionName).arg(m_basisYear));
    }
    void SetBusy(bool busy)
    {
        m_age->setEnabled(!busy);m_pension->setEnabled(!busy);
        if(busy)m_notice->setText(QStringLiteral("正在测算…"));
    }
    void Refit() {m_result->Refit();}
private:
    bool Allowed() const {return m_active && (!allowed || allowed());}
    void Changed() {++m_dataRevision;if(changed)changed();else ClearResult();}
    QLabel* UnitLabel() {auto label=new QLabel(QStringLiteral("元"),this);m_units<<label;return label;}
    QSpinBox* Spin(const QString& id,int low,int high,int value,int width)
    {
        auto spin=new QSpinBox(this);spin->setObjectName("smartTaxInput_"+id);spin->setRange(low,high);spin->setValue(value);spin->setFixedSize(width,28);m_fields.insert(id,spin);
        connect(spin,QOverload<int>::of(&QSpinBox::valueChanged),this,[this](){Changed();});return spin;
    }
    QLineEdit* Money(const QString& id,const QString& value)
    {
        auto edit=new QLineEdit(value,this);edit->setObjectName("smartTaxInput_"+id);edit->setMinimumWidth(90);edit->setFixedHeight(28);m_fields.insert(id,edit);
        connect(edit,&QLineEdit::textChanged,this,[this](){Changed();});return edit;
    }
    void ApplyRegionBase()
    {
        m_baseManual=false;
        const auto entry=m_catalog.Find(m_regionName,m_basisYear);
        const bool needsConfirmation=entry && entry->confirmCoverage;
        const bool manualInput=!m_regionName.isEmpty() && (!entry || needsConfirmation);
        m_baseLabel->setVisible(manualInput);m_base->setVisible(manualInput);
        m_baseUnit->setVisible(manualInput);m_dataStatus->setVisible(!entry && manualInput);
        m_useBase->setVisible(needsConfirmation);m_scopeHint->setVisible(entry!=nullptr);
        const QSignalBlocker block(m_base);
        if(entry) {
            if(needsConfirmation) {
                m_base->clear();
                const QString scope=entry->coverage.isEmpty()?QStringLiteral("发布方未单列参保范围，请核对您的参保类型。%1").arg(entry->source):entry->coverage;
                m_scopeHint->setText(QStringLiteral("%1年度参考值 %2 元/月。%3 确认适用后可采用；也可直接填写已核实的金额。")
                    .arg(m_basisYear).arg(entry->cents/100.0,0,'f',2).arg(scope));
            }else {
                m_base->setText(QString::number(entry->cents/(m_unit?1000000.0:100.0),'f',m_unit?6:2));
                m_scopeHint->setText(QStringLiteral("%1年度计发基数 %2 元/月。%3").arg(m_basisYear)
                                     .arg(entry->cents/100.0,0,'f',2).arg(entry->coverage));
            }
            m_dataStatus->setText(QStringLiteral("%1 · %2年 · %3元/月 · %4").arg(m_regionName).arg(m_basisYear)
                .arg(entry->cents/100.0,0,'f',2).arg(m_catalog.Version()==0?QStringLiteral("内置数据"):QStringLiteral("已发布版本 %1").arg(m_catalog.Version())));
            m_dataStatus->setToolTip(entry->source);
        } else {
            m_base->clear();m_dataStatus->setText(m_regionName.isEmpty()?QStringLiteral("选择退休地区后，按测算日期的上年度读取养老金计发基数。"):
                QStringLiteral("%1的%2年度养老金计发基数待核实，请填写已核实的数值。").arg(m_regionName).arg(m_basisYear));
            m_dataStatus->setToolTip(QString());
        }
    }
    bool ConfigureUpdate()
    {
        if(!Allowed())return false;bool accepted=false;
        const QString value=QInputDialog::getText(this,QStringLiteral("地区数据更新设置"),QStringLiteral("管理后台地址（HTTPS；本机试用可用 http://127.0.0.1:端口）"),QLineEdit::Normal,m_updateOrigin.toString(),&accepted).trimmed();
        if(!accepted || !Allowed())return false;const QUrl origin(value);
        if(!DataTransport::ValidOrigin(origin)){m_dataStatus->setText(QStringLiteral("请填写有效后台地址，不含账号密码、接口路径或查询参数。"));return false;}
        ++m_dataRevision;m_updateOrigin=origin;QSettings preferences;preferences.setValue("pensionData/origin",origin.toString());return true;
    }
    void StartDataUpdate()
    {
        if(!Allowed() || m_updateWorker)return;
        if(!DataTransport::ValidOrigin(m_updateOrigin) && !ConfigureUpdate())return;
        m_update->setEnabled(false);m_dataStatus->setText(QStringLiteral("正在更新地区数据…"));
        const quint64 revision=m_dataRevision;auto worker=new DataTransport(m_updateOrigin,this);m_updateWorker=worker;
        connect(worker,&QThread::finished,this,[this,worker,revision](){
            m_updateWorker=nullptr;m_update->setEnabled(true);worker->deleteLater();
            if(!Allowed() || revision!=m_dataRevision){if(m_active)m_dataStatus->setText(QStringLiteral("输入或页面已变化，本次更新未应用；请重新更新。"));return;}
            QString error=worker->error;
            if(error.isEmpty() && m_catalog.Apply(worker->bytes,BaseCatalog::CachePath(),&error)) {ApplyRegionBase();Changed();}
            else {
                const auto hint=CustomerError::Safe(error,QStringLiteral("地区数据更新失败，请稍后重试。"));
                m_dataStatus->setText(hint);
                CustomerError::Show(this,hint);
            }
        });worker->start();
    }
    void UpdateYear() {m_basisYear=m_date->date().year()-1;m_baseLabel->setText(QStringLiteral("%1 年养老金计发基数").arg(m_basisYear));}
    void OpenSocial()
    {
        if(!Allowed())return;SocialContributionDialog dialog(m_social,this);
        if(dialog.exec()!=QDialog::Accepted || !Allowed())return;
        const auto rules=dialog.Selection();QString error;
        if(!rules.IsValid() || !SocialContribution::IsCurrent(rules,&error)) {ShowError(error.isEmpty()?QStringLiteral("社保配置无效，请重新选择地区。"):error,"contributionBase");return;}
        const double actualBase=rules.useActualBases?rules.actualSocialBase:rules.socialMin;
        m_social=rules;m_contribution->setText(QString::number(actualBase/(m_unit?10000.0:1.0),'g',15));
        Changed();m_notice->setText(QStringLiteral("已回填%1实际社保缴费基数 %2 元；可按实际缴费基数手工调整。").arg(rules.regionName).arg(actualBase,0,'f',2));
    }
    QMap<QString,QWidget*> m_fields;QList<QLabel*> m_units;
    QPushButton *m_region,*m_age,*m_pension,*m_copy,*m_save,*m_useBase;
    QLabel* m_scopeHint;
    QSpinBox *m_years,*m_birthYear,*m_birthMonth;QLineEdit *m_contribution,*m_base;
    QDateEdit* m_date;QComboBox *m_type,*m_unitChoice;QLabel *m_baseLabel,*m_baseUnit,*m_notice,*m_dataStatus;ResultView* m_result;
    BaseCatalog m_catalog;QUrl m_updateOrigin;QPushButton* m_update;DataTransport* m_updateWorker=nullptr;quint64 m_dataRevision=0;bool m_baseManual=false;
    QString m_regionName,m_mode="retirement-age";int m_basisYear=0,m_unit=0;bool m_active=false;
    SocialContributionRules m_social;
};
}
