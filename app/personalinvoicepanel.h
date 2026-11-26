#pragma once
#include "sourcehovertext.h"

#include "smarttaxengine.h"
#include "historicaltaxcalculations.h"
#include <QRegularExpression>
#include <QAbstractTextDocumentLayout>
#include <QResizeEvent>
#include <QtMath>
#include "workauthorization.h"
#include "dialogs/calculatorcontroller.h"
#include "dialogs/socialcontributiondialog.h"
#include "dialogs/deductionitemsdialog.h"
#include <QApplication>
#include <QClipboard>
#include <QMimeData>
#include <QMenu>
#include <QComboBox>
#include <QFileDialog>
#include <QFrame>
#include <QGridLayout>
#include <QHideEvent>
#include <QLabel>
#include <QLineEdit>
#include <QPointer>
#include <QPushButton>
#include <QRadioButton>
#include <QSaveFile>
#include <QShowEvent>
#include <QSignalBlocker>
#include <QTextBrowser>
#include <QToolButton>
#include <QPainter>
#include <functional>
#include <limits>

// Issue77: four independent request/result regions. All tax decisions stay in
// SmartTaxEngine; the host supplies its existing, complete HTML renderer.
class PersonalInvoicePanel : public QWidget
{
public:
    enum Area { Business, Payments, Net, Settlement, AreaCount };
    explicit PersonalInvoicePanel(QWidget* parent=nullptr):QWidget(parent)
    {
        setObjectName("personalInvoicePanel");
        setStyleSheet(QStringLiteral(
            "QWidget#personalInvoicePanel{background:white;color:#163A5F;}"
            "QLabel,QRadioButton{color:#163A5F;font-size:14px;}"
            "QLabel#personalInvoiceHeading{color:#164B82;font-size:16px;font-weight:700;}"
            "QLineEdit,QComboBox{background:white;color:#163A5F;border:1px solid #C7D9EE;"
            "border-radius:3px;min-height:25px;padding:0 5px;font-size:14px;}"
            "QLineEdit:focus,QComboBox:focus{border:2px solid #1768B3;}"
            "QPushButton{background:#1768B3;color:white;border:1px solid #1768B3;"
            "border-radius:3px;padding:4px 8px;font-size:14px;}"
            "QPushButton[secondary=true]{background:white;color:#1768B3;}"
            "QPushButton:disabled{background:#EAF0F6;color:#596572;border-color:#D3DDE7;}"
            "QToolButton{background:transparent;border:0;padding:0;}"
            "QTextBrowser{background:#F7FBFF;color:#163A5F;border:1px solid #C7D9EE;padding:5px;}"
            "QLabel[error=true]{color:#B4233F;font-size:12px;}"));
        auto root=new QVBoxLayout(this);root->setContentsMargins(12,6,12,6);root->setSpacing(6);
        auto heading=new QHBoxLayout;
        heading->addWidget(Heading(QStringLiteral("个人销售货物和提供运输服务，按经营所得缴税，其他情况按劳务报酬缴税")),1);
        heading->addWidget(new QLabel(QStringLiteral("所在地区"),this));
        m_region=new QComboBox(this);m_region->setObjectName("personalInvoiceRegion");
        m_region->addItem(QStringLiteral("市区"),0);m_region->addItem(QStringLiteral("县城、镇"),1);
        m_region->addItem(QStringLiteral("其他地区"),2);heading->addWidget(m_region);root->addLayout(heading);

        auto businessGrid=new QGridLayout;businessGrid->setHorizontalSpacing(10);businessGrid->setVerticalSpacing(4);
        auto amountModes=new QWidget(this);auto amountRow=new QHBoxLayout(amountModes);amountRow->setContentsMargins(0,0,0,0);
        m_businessGross=new QRadioButton(QStringLiteral("填写收入计算需要缴纳的税费"),amountModes);
        m_businessNet=new QRadioButton(QStringLiteral("填写扣税后的金额计算税前开票金额"),amountModes);
        m_businessGross->setObjectName("personalInvoiceBusinessGross");m_businessNet->setObjectName("personalInvoiceBusinessNet");
        m_businessGross->setChecked(true);amountRow->addWidget(m_businessGross);amountRow->addWidget(m_businessNet);amountRow->addStretch();
        businessGrid->addWidget(amountModes,0,0,1,4);
        m_businessAmountLabel=new QLabel(QStringLiteral("本次税前收入金额"),this);
        businessGrid->addWidget(m_businessAmountLabel,0,4);businessGrid->addWidget(Field(Business,"amount",QString()),0,5);
        businessGrid->addWidget(new QLabel(QStringLiteral("元"),this),0,6);
        auto profitModes=new QWidget(this);auto profitRow=new QHBoxLayout(profitModes);profitRow->setContentsMargins(0,0,0,0);
        profitRow->addWidget(new QLabel(QStringLiteral("利润确认方式"),profitModes));
        m_assessed=new QRadioButton(QStringLiteral("核定利润"),profitModes);m_actual=new QRadioButton(QStringLiteral("计算利润"),profitModes);
        m_assessed->setObjectName("personalInvoiceAssessed");m_actual->setObjectName("personalInvoiceActual");
        m_assessed->setChecked(true);profitRow->addWidget(m_assessed);profitRow->addWidget(m_actual);profitRow->addStretch();
        businessGrid->addWidget(profitModes,1,0,1,2);
        m_profitLabel=new QLabel(QStringLiteral("利润率"),this);businessGrid->addWidget(m_profitLabel,1,2);
        auto profitHost=new QWidget(this);auto profitFields=new QHBoxLayout(profitHost);profitFields->setContentsMargins(0,0,0,0);
        profitFields->addWidget(Field(Business,"profitRate",QStringLiteral("10")));
        profitFields->addWidget(Field(Business,"costOrProfitRate",QStringLiteral("0")));m_fields[Business]["costOrProfitRate"]->hide();
        m_profitUnit=new QLabel(QStringLiteral("%"),profitHost);profitFields->addWidget(m_profitUnit);businessGrid->addWidget(profitHost,1,3);
        businessGrid->addWidget(new QLabel(QStringLiteral("本年前期已缴纳个税"),this),1,4);
        businessGrid->addWidget(Field(Business,"prepaid",QStringLiteral("0")),1,5);businessGrid->addWidget(new QLabel(QStringLiteral("元"),this),1,6);
        root->addLayout(businessGrid);
        auto businessBody=new QHBoxLayout;auto businessActions=new QVBoxLayout;
        BuildActions(Business,businessActions,QStringLiteral("计算"));businessActions->addStretch();businessBody->addLayout(businessActions);
        businessBody->addWidget(Browser(Business,80),1);root->addLayout(businessBody);root->addWidget(Separator());

        auto columns=new QHBoxLayout;columns->setSpacing(24);
        auto left=new QVBoxLayout;left->setSpacing(6);left->addWidget(Heading(QStringLiteral("劳务报酬按次预缴算税")));
        auto paymentsGrid=new QGridLayout;paymentsGrid->setHorizontalSpacing(8);paymentsGrid->setVerticalSpacing(4);
        AddField(paymentsGrid,0,Payments,"gross",QStringLiteral("税前支付金额"),QString(),QStringLiteral("元"));
        AddField(paymentsGrid,1,Payments,"payments",QStringLiteral("平均拆分成"),QStringLiteral("1"),QStringLiteral("笔进行发放"));
        m_surcharge=new QComboBox(this);m_surcharge->setObjectName("personalInvoiceSurcharge");
        m_surcharge->addItem(QStringLiteral("符合减半条件"),0.5);m_surcharge->addItem(QStringLiteral("不享受减半"),1.0);
        paymentsGrid->addWidget(new QLabel(QStringLiteral("附加税减免"),this),2,0);paymentsGrid->addWidget(m_surcharge,2,1);
        left->addLayout(paymentsGrid);auto paymentActions=new QHBoxLayout;BuildActions(Payments,paymentActions,QStringLiteral("计算税费"));left->addLayout(paymentActions);
        left->addWidget(Browser(Payments,110));left->addWidget(Separator());
        auto netGrid=new QGridLayout;AddField(netGrid,0,Net,"net",QStringLiteral("要求单次到手"),QString(),QStringLiteral("元"));left->addLayout(netGrid);
        auto netActions=new QHBoxLayout;BuildActions(Net,netActions,QStringLiteral("计算税前支付费用"));left->addLayout(netActions);left->addWidget(Browser(Net,110));
        auto right=new QVBoxLayout;right->setSpacing(6);right->addWidget(Heading(QStringLiteral("劳务报酬汇算清缴算税")));
        auto settlementGrid=new QGridLayout;settlementGrid->setColumnMinimumWidth(0,210);settlementGrid->setHorizontalSpacing(8);settlementGrid->setVerticalSpacing(4);
        AddField(settlementGrid,0,Settlement,"gross",QStringLiteral("全年税前劳务报酬收入（原版）"),QString(),QStringLiteral("元"));
        AddField(settlementGrid,1,Settlement,"salaryAnnual",QStringLiteral("全年税前工资收入"),QStringLiteral("0"),QStringLiteral("元"));
        AddField(settlementGrid,2,Settlement,"social",QStringLiteral("每月社保个人承担金额"),QStringLiteral("0"),QStringLiteral("元"));
        AddField(settlementGrid,3,Settlement,"fund",QStringLiteral("每月公积金个人承担金额"),QStringLiteral("0"),QStringLiteral("元"));
        AddField(settlementGrid,4,Settlement,"special",QStringLiteral("每月专项附加扣除总额"),QStringLiteral("0"),QStringLiteral("元"));
        auto social=EditButton(QStringLiteral("配置社保与公积金"));social->setObjectName("personalInvoiceSocialAction");settlementGrid->addWidget(social,2,3);
        auto special=EditButton(QStringLiteral("配置专项附加扣除"));special->setObjectName("personalInvoiceDeductionAction");settlementGrid->addWidget(special,4,3);
        right->addLayout(settlementGrid);auto settlementActions=new QHBoxLayout;BuildActions(Settlement,settlementActions,QStringLiteral("计算税费"));right->addLayout(settlementActions);
        right->addWidget(Browser(Settlement,220));
        auto basis=new QLabel(QStringLiteral("沿用原版汇算模型：一次劳务收入与全年工资比较；不能作为申报汇算税额。"),this);
        basis->setWordWrap(true);basis->setStyleSheet(QStringLiteral("color:#805500;font-size:12px;"));right->addWidget(basis);
        columns->addLayout(left,1);columns->addLayout(right,1);root->addLayout(columns,1);
        m_materials=new QWidget(this);m_materials->setObjectName("personalInvoiceMaterials");
        m_materialLayout=new QGridLayout(m_materials);m_materialLayout->setContentsMargins(0,0,0,0);
        m_materials->hide();
        m_referenceLinks=new QWidget(this);m_referenceLinks->setObjectName("personalInvoiceReferenceLinks");
        m_referenceLayout=new QHBoxLayout(m_referenceLinks);m_referenceLayout->setContentsMargins(0,0,0,0);m_referenceLayout->setSpacing(8);
        root->addWidget(m_referenceLinks);m_referenceLayout->addWidget(m_materials);
        for(int i=0;i<AreaCount;++i) {
            const Area area=Area(i);m_jobs[i]=new CalculatorController(this);
            connect(m_jobs[i],&CalculatorController::BusyChanged,this,[this,area](bool busy){m_calculate[area]->setEnabled(!busy && Allowed());});
            connect(m_jobs[i],&CalculatorController::Completed,this,[this,area](const SmartTaxResult& result){
                if(!m_active || !Allowed())return;
                if(!result.ok){m_errors[area]->setText(result.error);m_errors[area]->show();return;}
                if(!render){m_errors[area]->setText(QStringLiteral("完整结果渲染接口未接入。"));m_errors[area]->show();return;}
                m_html[area]=render(result,m_requests[area].scenarioId);
                m_previews[PreviewKey(area)]=CompactResult(result,m_requests[area]);ShowHtml(area);
                if(area==Business)m_businessHtml[m_businessNet->isChecked()?1:0]=m_html[area];
                m_errors[area]->hide();m_save[area]->setEnabled(true);m_copy[area]->setEnabled(true);Publish();
            });
        }
        connect(m_region,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){if(!m_building)for(int i=0;i<AreaCount;++i)Clear(Area(i));});
        connect(m_surcharge,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){if(!m_building)Clear(Payments);});
        connect(m_businessNet,&QRadioButton::toggled,this,[this](){UpdateBusiness();});
        connect(m_assessed,&QRadioButton::toggled,this,[this](){UpdateBusiness();});
        connect(social,&QToolButton::clicked,this,[this](){ConfigureSocial();});
        connect(special,&QToolButton::clicked,this,[this](){ConfigureDeductions();});
        for(auto it=m_fields[Business].begin();it!=m_fields[Business].end();++it)
            m_businessDraft[0][it.key()]=m_businessDraft[1][it.key()]=it.value()->text();
        for(auto it=m_fields[Payments].begin();it!=m_fields[Payments].end();++it)
            m_paymentDraft[0][it.key()]=m_paymentDraft[1][it.key()]=it.value()->text();
        m_building=false;
    }
    void SetReferenceLink(const QString& id,const QString& title,bool available,const std::function<void()>& open,
                          const QString& originalId=QString())
    {
        auto link=m_referenceLinks->findChild<QPushButton*>("personalInvoiceReference_"+id);
        if(!link) {
            link=new QPushButton(title,m_referenceLinks);link->setObjectName("personalInvoiceReference_"+id);
            link->setProperty("resourceId",id);link->setCursor(Qt::PointingHandCursor);
            link->setStyleSheet(QStringLiteral("QPushButton{background:transparent;border:0;color:#1768B3;text-decoration:underline;font-weight:600;padding:2px 0;font-size:12px;} QPushButton:disabled{color:#596572;text-decoration:none;} QPushButton:focus{border:1px solid #1768B3;}"));
            m_referenceLayout->addWidget(link);
            connect(link,&QPushButton::clicked,this,[this,open](){if(m_active && Allowed())open();});
        }
        if (!originalId.isEmpty()) link->setProperty("originalHelpId",originalId);
        link->setEnabled(available);link->setToolTip(available?title:QStringLiteral("资料文件缺失，请检查完整资料包。"));
    }
    // Forward the host's existing actions, retaining its availability and permission checks.
    void SetMaterialActions(const QList<QPushButton*>& actions)
    {
        for(auto link:m_materials->findChildren<QPushButton*>("personalInvoiceMaterialLink"))delete link;
        while(auto item=m_materialLayout->takeAt(0)){delete item->widget();delete item;}
        auto button=new QPushButton(QStringLiteral("本场景资料"),m_materials);button->setProperty("secondary",true);
        auto menu=new QMenu(button);button->setMenu(menu);m_materialLayout->addWidget(button,0,0,Qt::AlignLeft);
        for(auto action:actions) {
            auto link=new QPushButton(action->text(),m_materials);
            link->setObjectName("personalInvoiceMaterialLink");link->setProperty("secondary",true);
            link->setProperty("resourceId",action->property("resourceId"));
            link->setProperty("resourceCategory",action->property("resourceCategory"));
            link->setEnabled(action->isEnabled());link->setToolTip(action->toolTip());
            const QPointer<QPushButton> source(action);
            connect(link,&QPushButton::clicked,this,[this,source](){if(m_active && Allowed() && source)source->click();});
            link->hide();auto item=menu->addAction(link->text());item->setEnabled(link->isEnabled());
            connect(item,&QAction::triggered,link,&QPushButton::click);
        }
        m_materials->setVisible(!actions.isEmpty());
    }
    bool CopyResult(Area area) const
    {
        if(!m_active || !Allowed() || m_html[area].isEmpty())return false;
        QTextDocument document;document.setHtml(m_html[area]);
        auto data=new QMimeData;data->setHtml(m_html[area]);data->setText(document.toPlainText());
        QApplication::clipboard()->setMimeData(data);return true;
    }
    static bool Handles(const QString& id)
    {return QStringList{"labor","labor-payments","labor-settlement","labor-net","personal-business","personal-business-net"}.contains(id);}
    std::function<QString(const SmartTaxResult&,const QString&)> render;
    std::function<void()> resultChanged;
    std::function<void()> entered;
    void SetAuthorization(WorkAuthorization* authorization)
    {m_authorization=authorization;for(auto job:m_jobs)job->SetAuthorization(authorization);}
    void HideHostControls(const QList<QWidget*>& widgets)
    {
        for(auto widget:widgets)if(widget) {
            if(!m_hostHidden.contains(widget))m_hostHidden[widget]=widget->isHidden();
            widget->hide();
        }
    }
    void RestoreHostControls()
    {for(auto it=m_hostHidden.begin();it!=m_hostHidden.end();++it)it.key()->setVisible(!it.value());m_hostHidden.clear();}
    void SetActive(bool active)
    {
        m_active=active;
        if(!active){for(auto job:m_jobs)job->Invalidate();if(m_dialog)m_dialog->reject();}
        if(active && !Allowed()) {
            m_building=true;
            for(int i=0;i<AreaCount;++i){Clear(Area(i));for(auto field:m_fields[i])field->clear();}
            m_socialRules=SocialContributionRules();m_deductions=DeductionSnapshot();m_previews.clear();m_building=false;
            for(int mode=0;mode<2;++mode){m_businessDraft[mode].clear();m_paymentDraft[mode].clear();m_businessHtml[mode].clear();m_paymentHtml[mode].clear();}
        }
        for(int i=0;i<AreaCount;++i)m_calculate[i]->setEnabled(active && Allowed() && !m_jobs[i]->IsBusy());
    }
    void Activate(const QString& id)
    {
        if(id==m_activeScenario)return;
        if(m_activeScenario=="labor" || m_activeScenario=="labor-payments") {
            const int old=m_activeScenario=="labor"?0:1;
            for(auto it=m_fields[Payments].begin();it!=m_fields[Payments].end();++it)m_paymentDraft[old][it.key()]=it.value()->text();
            m_paymentHtml[old]=m_html[Payments];
        }
        m_activeScenario=id;m_building=true;
        if(id=="personal-business" || id=="personal-business-net") {
            m_businessNet->setChecked(id=="personal-business-net");m_businessGross->setChecked(id=="personal-business");
            UpdateBusiness();
        }
        if(id=="labor" || id=="labor-payments") {
            const int current=id=="labor"?0:1;
            for(auto it=m_fields[Payments].begin();it!=m_fields[Payments].end();++it)it.value()->setText(m_paymentDraft[current].value(it.key()));
            m_html[Payments]=m_paymentHtml[current];ShowHtml(Payments);m_save[Payments]->setEnabled(!m_html[Payments].isEmpty());m_copy[Payments]->setEnabled(!m_html[Payments].isEmpty());
        }
        m_selectedArea=id=="labor-net"?Net:id=="labor-settlement"?Settlement:
            id.startsWith("personal-business")?Business:Payments;
        m_building=false;
    }
    SmartTaxRequest Request(Area area) const
    {
        SmartTaxRequest request;request.unit=SmartTaxRequest::Yuan;
        request.scenarioId=area==Business?(m_businessNet->isChecked()?"personal-business-net":"personal-business"):
            area==Payments?(m_activeScenario=="labor" && m_fields[Payments]["payments"]->text().trimmed()=="1"?"labor":"labor-payments"):
            area==Net?"labor-net":"labor-settlement";
        request.values["region"]=m_region->currentData().toDouble();
        for(auto it=m_fields[area].begin();it!=m_fields[area].end();++it) {
            bool ok=false;const double value=it.value()->text().trimmed().toDouble(&ok);
            request.values[it.key()]=ok?value:std::numeric_limits<double>::quiet_NaN();
        }
        if(area==Business) {
            request.values[m_businessNet->isChecked()?"net":"gross"]=request.values.take("amount");
            request.values["assessed"]=m_assessed->isChecked()?1:0;
            if(m_assessed->isChecked())request.values["costOrProfitRate"]=0;
            else request.values["profitRate"]=0;
        }
        if(area==Payments)request.values["surchargeFactor"]=m_surcharge->currentData().toDouble();
        return request;
    }
    void Calculate(Area area)
    {
        if(!m_active || !Allowed() || m_jobs[area]->IsBusy())return;
        Clear(area);m_selectedArea=area;m_requests[area]=Request(area);m_jobs[area]->Start(m_requests[area]);
    }
    void Clear(Area area)
    {
        if(m_jobs[area])m_jobs[area]->Invalidate();
        m_html[area].clear();m_previews.remove(PreviewKey(area));if(m_outputs[area])m_outputs[area]->clear();
        FitResults();
        if(area==Business)m_businessHtml[m_currentBusinessNet?1:0].clear();
        if(area==Payments)m_paymentHtml[m_activeScenario=="labor"?0:1].clear();
        if(m_save[area])m_save[area]->setEnabled(false);
        if(m_copy[area])m_copy[area]->setEnabled(false);
        if(m_errors[area])m_errors[area]->hide();Publish();
    }
    QString ResultHtml() const
    {
        if(!Allowed())return QString();
        return m_html[m_selectedArea];
    }
    QString AreaHtml(Area area) const{return Allowed()?m_html[area]:QString();}
    bool SaveResult(Area area,const QString& path,QString* error=nullptr) const
    {
        if(!Allowed() || m_html[area].isEmpty()){if(error)*error=QStringLiteral("当前区域尚无有效结果。");return false;}
        QSaveFile file(path);const QByteArray bytes=m_html[area].toUtf8();
        if(!file.open(QIODevice::WriteOnly) || file.write(bytes)!=bytes.size() || !file.commit()) {
            if(error)*error=file.errorString();return false;
        }
        return true;
    }
    bool SaveResult(const QString& path,QString* error=nullptr) const
    {
        return SaveResult(m_selectedArea,path,error);
    }
protected:
    void resizeEvent(QResizeEvent* event) override {QWidget::resizeEvent(event);FitResults();}
    void showEvent(QShowEvent* event) override {QWidget::showEvent(event);SetActive(true);if(entered)entered();}
    void hideEvent(QHideEvent* event) override {SetActive(false);QWidget::hideEvent(event);}
private:
    bool Allowed() const{return !m_authorization || m_authorization->Allows("smart-tax");}
    void Publish(){if(resultChanged)resultChanged();}
    QString PreviewKey(Area area) const
    {
        if(area==Business)return m_currentBusinessNet?QStringLiteral("business-net"):QStringLiteral("business-gross");
        if(area==Payments)return m_activeScenario=="labor"?QStringLiteral("labor"):QStringLiteral("payments");
        return area==Net?QStringLiteral("net"):QStringLiteral("settlement");
    }
    static QString CompactResult(const SmartTaxResult& result,const SmartTaxRequest& request)
    {
        QString html=result.detailHtml;
        if(!html.isEmpty()) {
            // The complete original narrative stays intact; only its wrapper is omitted.
            html.remove(QRegularExpression(QStringLiteral("<h3[^>]*>原版计算过程与说明</h3>")));
            html.replace(QStringLiteral("padding:18px;line-height:1.8"),QStringLiteral("padding:0;line-height:1.15"));
        } else {
            QMap<QString,double> rows;for(const auto& row:result.rows)rows[row.id]=row.value;
            const auto money=[&rows](const char* key){return QStringLiteral("<b>%1</b>").arg(rows.value(key),0,'f',2);};
            const auto amount=[](double value){return QStringLiteral("<b>%1</b>").arg(value,0,'f',2);};
            const auto& values=request.values;
            const double gross=values.value("gross"),salary=values.value("salaryAnnual");
            // Replay the existing original function only for display metadata that
            // SmartTaxResult does not carry (rate bracket and labor taxable amount).
            // All displayed taxes and take-home amounts come from the completed result.
            double taxable=0,expense=0,vat=0,surcharge=0,tax=0;
            const double payments=request.scenarioId=="labor-payments"?values.value("payments",1):1;
            const int rate=HistoricalTaxCalculations::GetLWBC_yjse(gross/payments,int(values.value("region")),
                taxable,expense,vat,surcharge,tax,values.value("surchargeFactor",0.5));
            if(request.scenarioId=="labor-settlement") {
                html=QStringLiteral("<p>工资+劳务报酬合计缴个税：%1 元（全年收入应纳税所得额 %2 元，其中劳务报酬应纳税所得额 %3 元）</p>")
                    .arg(money("incomeTax"),money("taxable"),amount(taxable));
                html+=QStringLiteral("<p>最终合计缴税：%1 元（增值税+附加税+个税）</p><p>最终到手：%2 元</p><p>综合税负：%3%</p>")
                    .arg(money("tax"),money("net"),amount(gross+salary>0?rows.value("tax")/(gross+salary)*100:0));
                html+=QStringLiteral("<p>劳务报酬缴增值税：%1 元<br>劳务报酬缴附加税：%2 元<br>劳务报酬预缴个税：%3 元，工资预缴个税：%4 元</p>")
                    .arg(money("vat"),money("surcharge"),money("laborPrepaid"),money("salaryPrepaid"));
                const double difference=rows.value("difference");
                html+=QStringLiteral("<p>汇算清缴%1个税：%2 元</p>").arg(difference<0?QStringLiteral("退"):QStringLiteral("补"),amount(qAbs(difference)));
            } else {
                html=QStringLiteral("<p>缴增值税：%1 元，缴附加税：%2 元</p><p>预缴个税：%3 元，税率档位：<b>%4%</b></p>")
                    .arg(money("vat"),money("surcharge"),money("incomeTax")).arg(rate);
                html+=QStringLiteral("<p>合计缴税：%1 元，综合税率：%2%</p><p>最终到手：%3 元</p>")
                    .arg(money("tax"),amount(gross>0?rows.value("tax")/gross*100:0),money("net"));

            }
        }
        if (request.scenarioId=="labor" || request.scenarioId=="labor-payments") {
            const double payments=request.scenarioId=="labor"?1:request.values.value("payments");
            for (const auto &row : result.rows) {
                if (row.id!="vat" || payments<=0) continue;
                const double perPayment=(request.values.value("gross")-row.value)/payments;
                html+="<p>"+SourceHoverText::definition(QStringLiteral("单次不含税金额"),QStringLiteral("单次不含税金额"))
                    +QStringLiteral("：%1 元</p>").arg(perPayment,0,'f',2);
                break;
            }
        }
        // Adapt historical dark-theme colors to the existing blue/white surface.
        for(const QString& color:{QStringLiteral("#050f28")})html.replace(color,QStringLiteral("#F7FBFF"),Qt::CaseInsensitive);
        for(const QString& color:{QStringLiteral("#F0F0F0"),QStringLiteral("#e3dfdc"),QStringLiteral("#e8e810"),QStringLiteral("#01c5e0")})
            html.replace(color,QStringLiteral("#164B82"),Qt::CaseInsensitive);
        html.replace(QStringLiteral("#f4550c"),QStringLiteral("#A33A00"),Qt::CaseInsensitive);
        return html;
    }
    void FitResults()
    {
        for(int i=0;i<AreaCount;++i)if(m_outputs[i]) {
            auto browser=m_outputs[i];
            const int height=m_html[i].isEmpty()?m_emptyHeights[i]:qCeil(browser->document()->size().height())+16;
            browser->setFixedHeight(qMax(m_emptyHeights[i],height));
        }
    }
    void ShowHtml(Area area)
    {
        m_outputs[area]->setHtml(m_html[area].isEmpty()?QString():m_previews.value(PreviewKey(area)));
        FitResults();
    }
    QLabel* Heading(const QString& title){auto label=new QLabel(title,this);label->setObjectName("personalInvoiceHeading");label->setWordWrap(true);return label;}
    QFrame* Separator(){auto line=new QFrame(this);line->setFrameShape(QFrame::HLine);line->setStyleSheet("color:#C7D9EE;");return line;}
    QLineEdit* Field(Area area,const QString& key,const QString& initial)
    {
        auto field=new QLineEdit(initial,this);field->setObjectName(QStringLiteral("personalInvoiceInput_%1_%2").arg(int(area)).arg(key));
        field->setProperty("fieldId",key);field->setAccessibleName(key);field->setMinimumWidth(80);m_fields[area][key]=field;
        connect(field,&QLineEdit::textChanged,this,[this,area,key](){
            if(m_building)return;
            if(area==Settlement && key=="special")m_deductions=DeductionSnapshot();
            if(area==Settlement && (key=="social" || key=="fund"))m_socialRules=SocialContributionRules();
            Clear(area);
        });return field;
    }
    void AddField(QGridLayout* grid,int row,Area area,const QString& key,const QString& title,const QString& initial,const QString& unit)
    {
        auto label=new QLabel(title,this);label->setWordWrap(true);auto field=Field(area,key,initial);field->setAccessibleName(title);label->setBuddy(field);
        grid->addWidget(label,row,0);grid->addWidget(field,row,1);grid->addWidget(new QLabel(unit,this),row,2);grid->setColumnStretch(1,1);
    }
    QWidget* Browser(Area area,int emptyHeight)
    {
        auto host=new QWidget(this);auto layout=new QVBoxLayout(host);layout->setContentsMargins(0,0,0,0);layout->setSpacing(3);
        m_errors[area]=new QLabel(host);m_errors[area]->setWordWrap(true);m_errors[area]->setProperty("error",true);m_errors[area]->hide();layout->addWidget(m_errors[area]);
        auto browser=new QTextBrowser(host);browser->setObjectName(QStringLiteral("personalInvoiceResult_%1").arg(int(area)));
        browser->setOpenExternalLinks(false);browser->setMinimumHeight(emptyHeight);m_outputs[area]=browser;m_emptyHeights[area]=emptyHeight;
        QFont resultFont(QStringLiteral("Microsoft YaHei UI"));resultFont.setPixelSize(14);browser->setFont(resultFont);
        browser->document()->setDefaultStyleSheet(QStringLiteral("p{margin-top:1px;margin-bottom:2px;line-height:115%;}body{color:#163A5F;font-size:14px;}b,strong{color:#164B82;}"));
        browser->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);browser->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        connect(browser->document()->documentLayout(),&QAbstractTextDocumentLayout::documentSizeChanged,this,[this](const QSizeF&){FitResults();});
        layout->addWidget(browser,1);
        return host;
    }
    void BuildActions(Area area,QBoxLayout* layout,const QString& title)
    {
        auto calculate=new QPushButton(title,this);calculate->setObjectName(QStringLiteral("personalInvoiceCalculate_%1").arg(int(area)));m_calculate[area]=calculate;
        auto clear=new QPushButton(QStringLiteral("清空结果"),this);clear->setProperty("secondary",true);
        clear->setObjectName(QStringLiteral("personalInvoiceClear_%1").arg(int(area)));
        auto save=new QPushButton(QStringLiteral("保存测算单"),this);save->setProperty("secondary",true);save->setEnabled(false);m_save[area]=save;
        save->setObjectName(QStringLiteral("personalInvoiceSave_%1").arg(int(area)));
        auto copy=new QPushButton(QStringLiteral("复制结果"),this);copy->setProperty("secondary",true);copy->setEnabled(false);m_copy[area]=copy;
        copy->setObjectName(QStringLiteral("personalInvoiceCopy_%1").arg(int(area)));
        layout->addWidget(calculate);layout->addWidget(clear);
        if(area==Business){auto secondary=new QHBoxLayout;secondary->addWidget(copy);secondary->addWidget(save);layout->addLayout(secondary);}
        else {layout->addWidget(copy);layout->addWidget(save);}
        connect(copy,&QPushButton::clicked,this,[this,area](){CopyResult(area);});
        connect(calculate,&QPushButton::clicked,this,[this,area](){Calculate(area);});connect(clear,&QPushButton::clicked,this,[this,area](){Clear(area);});
        connect(save,&QPushButton::clicked,this,[this,area](){
            if(!Allowed())return;const QString path=QFileDialog::getSaveFileName(this,QStringLiteral("保存测算单"),QString(),QStringLiteral("HTML测算单 (*.html)"));
            if(path.isEmpty())return;QString error;if(!SaveResult(area,path,&error)){m_errors[area]->setText(error);m_errors[area]->show();}
        });
    }
    QToolButton* EditButton(const QString& title)
    {
        auto button=new QToolButton(this);button->setToolTip(title);button->setAccessibleName(title);button->setFixedSize(24,28);
        QPixmap pixmap(40,40);pixmap.setDevicePixelRatio(2);pixmap.fill(Qt::transparent);
        QPainter painter(&pixmap);painter.setRenderHint(QPainter::Antialiasing);painter.setPen(QPen(QColor("#37668F"),1.5));
        painter.drawRoundedRect(QRectF(2.5,2.5,11,14),1.5,1.5);painter.drawLine(QPointF(5,6),QPointF(10,6));
        painter.drawLine(QPointF(10,15),QPointF(17,8));painter.drawLine(QPointF(11.5,16.5),QPointF(18.5,9.5));
        button->setIcon(QIcon(pixmap));return button;
    }
    void UpdateBusiness()
    {
        const bool net=m_businessNet->isChecked();const bool changed=net!=m_currentBusinessNet;
        if(changed) {
            const int old=m_currentBusinessNet?1:0,current=net?1:0;
            m_businessAssessed[old]=m_assessed->isChecked();
            for(auto it=m_fields[Business].begin();it!=m_fields[Business].end();++it)m_businessDraft[old][it.key()]=it.value()->text();
            m_businessHtml[old]=m_html[Business];
            if(m_jobs[Business])m_jobs[Business]->Invalidate();
            for(auto it=m_fields[Business].begin();it!=m_fields[Business].end();++it) {
                const QSignalBlocker blocker(it.value());it.value()->setText(m_businessDraft[current].value(it.key()));
            }
            m_currentBusinessNet=net;m_html[Business]=m_businessHtml[current];
            {const QSignalBlocker blocker(m_assessed),actualBlocker(m_actual);
                m_assessed->setChecked(m_businessAssessed[current]);m_actual->setChecked(!m_businessAssessed[current]);}
            ShowHtml(Business);m_save[Business]->setEnabled(!m_html[Business].isEmpty());m_copy[Business]->setEnabled(!m_html[Business].isEmpty());
            m_errors[Business]->hide();Publish();
        }
        m_businessAmountLabel->setText(m_businessNet->isChecked()?QStringLiteral("本次扣税后到手金额"):QStringLiteral("本次税前收入金额"));
        m_profitLabel->setText(m_assessed->isChecked()?QStringLiteral("利润率"):QStringLiteral("本期实际成本"));
        m_profitUnit->setText(m_assessed->isChecked()?QStringLiteral("%"):QStringLiteral("元"));
        m_fields[Business]["profitRate"]->setVisible(m_assessed->isChecked());m_fields[Business]["costOrProfitRate"]->setVisible(!m_assessed->isChecked());
        if(!m_building && !changed)Clear(Business);
    }
    void SetMoney(const QString& key,qint64 cents)
    {const QSignalBlocker blocker(m_fields[Settlement][key]);m_fields[Settlement][key]->setText(QString::number(cents/100.0,'f',2));}
    void ConfigureSocial()
    {
        if(!m_active || !Allowed())return;SocialContributionDialog dialog(m_socialRules,this);m_dialog=&dialog;
        const int choice=dialog.exec();m_dialog.clear();if(choice!=QDialog::Accepted || !m_active || !Allowed())return;
        m_socialRules=dialog.Selection();const auto preview=SocialContribution::Calculate(m_socialRules,0);
        SetMoney("social",preview.employeeSocial);SetMoney("fund",preview.employeeHousing);Clear(Settlement);
    }
    void ConfigureDeductions()
    {
        if(!m_active || !Allowed())return;DeductionItemsDialog dialog(m_deductions,this);m_dialog=&dialog;
        const int choice=dialog.exec();m_dialog.clear();if(choice!=QDialog::Accepted || !m_active || !Allowed())return;
        m_deductions=dialog.Selection();SetMoney("special",m_deductions.result.monthlySpecialCents);Clear(Settlement);
    }
    QMap<QString,QLineEdit*> m_fields[AreaCount];
    CalculatorController* m_jobs[AreaCount]={};SmartTaxRequest m_requests[AreaCount];
    QMap<QString,QString> m_previews;int m_emptyHeights[AreaCount]={};
    QTextBrowser* m_outputs[AreaCount]={};QLabel* m_errors[AreaCount]={};
    QWidget* m_referenceLinks=nullptr;QHBoxLayout* m_referenceLayout=nullptr;
    QWidget* m_materials=nullptr;QGridLayout* m_materialLayout=nullptr;
    QPushButton* m_copy[AreaCount]={};
    QPushButton* m_calculate[AreaCount]={};QPushButton* m_save[AreaCount]={};QString m_html[AreaCount];
    QComboBox* m_region=nullptr;QComboBox* m_surcharge=nullptr;
    QRadioButton *m_businessGross=nullptr,*m_businessNet=nullptr,*m_assessed=nullptr,*m_actual=nullptr;
    QLabel *m_businessAmountLabel=nullptr,*m_profitLabel=nullptr,*m_profitUnit=nullptr;
    WorkAuthorization* m_authorization=nullptr;bool m_active=false,m_building=true;
    QMap<QWidget*,bool> m_hostHidden;Area m_selectedArea=Payments;
    QMap<QString,QString> m_businessDraft[2],m_paymentDraft[2];QString m_businessHtml[2],m_paymentHtml[2];bool m_currentBusinessNet=false;
    bool m_businessAssessed[2]={true,true};
    QString m_activeScenario=QStringLiteral("labor");SocialContributionRules m_socialRules;DeductionSnapshot m_deductions;QPointer<QDialog> m_dialog;
};
