#pragma once

#include "dialogs/calculatorcontroller.h"
#include "invoicetaxdetail.h"
#include "smarttaxtabulario.h"
#include <QButtonGroup>
#include <QComboBox>
#include <QDateTime>
#include <QFileDialog>
#include <QFileInfo>
#include <QGridLayout>
#include <QHideEvent>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRadioButton>
#include <QResizeEvent>
#include <QRegExp>
#include <QSaveFile>
#include <QScrollBar>
#include <QSignalBlocker>
#include <QStyle>
#include <QTextBrowser>
#include <QTimer>
#include <QVBoxLayout>
#include <cmath>
#include <functional>

// Module-private UI. Requests use the unchanged engine; the controller rejects
// replies after editing, switching taxpayer type, clearing, leaving or expiry.
class InvoiceTaxPanel : public QWidget
{
public:
    std::function<bool()> allowed;
    std::function<void(const QString&)> scenarioRequested;
    std::function<void(const QString&)> materialRequested;
    std::function<QString(const SmartTaxResult&)> renderReport;
    std::function<void()> resultChanged;

    explicit InvoiceTaxPanel(QWidget* parent=nullptr):QWidget(parent)
    {
        setObjectName("invoiceTaxPanel");
        setMinimumSize(0,0);
        setStyleSheet(QStringLiteral(
            "QWidget#invoiceTaxPanel{background:white;color:#163A5F;}"
            "QLabel,QRadioButton{font-size:14px;color:#163A5F;}"
            "QLineEdit,QComboBox{background:white;color:#163A5F;border:1px solid #C7D9EE;"
            "border-radius:3px;min-height:25px;padding:0 5px;font-size:14px;}"
            "QLineEdit:focus,QComboBox:focus{border:2px solid #1768B3;padding:0 4px;}"
            "QLineEdit[inputError=\"true\"]{border:2px solid #B4233F;}"
            "QPushButton{background:#1768B3;color:white;border:1px solid #1768B3;"
            "border-radius:3px;padding:3px 10px;font-size:14px;min-height:23px;}"
            "QPushButton:hover{background:#125DA6;}QPushButton:focus{border:2px solid #4C8DD9;}"
            "QPushButton:disabled{background:#EAF0F6;color:#596572;border-color:#D3DDE7;}"
            "QPushButton[invoiceLink=\"true\"]{background:transparent;color:#1768B3;border:0;"
            "padding:0;text-decoration:underline;font-size:13px;}"
            "QPushButton#invoiceTaxClear{background:#EEF5FC;color:#1768B3;border-color:#C7D9EE;}"
            "QPushButton[invoiceHelp=\"true\"]{background:transparent;color:#1768B3;"
            "border:1px solid #C7D9EE;border-radius:9px;padding:0;min-height:17px;max-height:17px;"
            "min-width:17px;max-width:17px;font-size:12px;}"
            "QTextBrowser{background:#103D6B;color:#F7FBFF;border:1px solid #C7D9EE;}"));
        auto root=new QVBoxLayout(this);root->setContentsMargins(12,6,12,6);root->setSpacing(5);
        auto title=Label(QStringLiteral("开一张发票要缴的税费测算，如果要测算公司整年的缴税情况，可将相应发票金额汇总填入对应栏次即可"));
        title->setObjectName("invoiceTaxInstruction");title->setAlignment(Qt::AlignCenter);
        title->setWordWrap(true);title->setStyleSheet("font-size:16px;font-weight:700;color:#164B82;");
        root->addWidget(title);
        auto subtitle=Label(QStringLiteral("计算一般纳税人/小规模企业，开票对应需要缴纳的税费测算"));
        subtitle->setAlignment(Qt::AlignCenter);root->addWidget(subtitle);
        auto goRow=new QHBoxLayout;goRow->setSpacing(8);goRow->addStretch();
        goRow->addWidget(Label(QStringLiteral("如果是“个人独资企业/合伙企业/个体户”算税，请移步【个体户算税】模块")));
        auto go=Button(QStringLiteral("立即前往"),"invoiceTaxGoIndividual");goRow->addWidget(go);goRow->addStretch();
        connect(go,&QPushButton::clicked,this,[this](){if(scenarioRequested)scenarioRequested("individual-fixed");});
        root->addLayout(goRow);root->addSpacing(7);

        auto choices=new QGridLayout;choices->setHorizontalSpacing(10);choices->setVerticalSpacing(4);
        choices->setColumnMinimumWidth(0,110);choices->setColumnStretch(1,1);
        m_fields["incomeRate"]=Choice("incomeRate");
        auto enterprise=qobject_cast<QComboBox*>(m_fields["incomeRate"]);
        enterprise->addItem(QStringLiteral("一般企业(所得税25%)"),25);
        enterprise->addItem(QStringLiteral("高新企业(所得税15%)"),15);
        enterprise->addItem(QStringLiteral("小微企业(所得税5%)"),5);enterprise->hide();
        auto radios=new QWidget(this);auto row=new QHBoxLayout(radios);row->setContentsMargins(0,0,0,0);row->setSpacing(24);
        auto enterpriseGroup=new QButtonGroup(this);
        for(int i=0;i<3;++i) {
            auto radio=new QRadioButton(enterprise->itemText(i),radios);
            radio->setObjectName("invoiceTaxEnterprise_"+QString::number(enterprise->itemData(i).toInt()));
            enterpriseGroup->addButton(radio);row->addWidget(radio);radio->setChecked(i==0);
            connect(radio,&QRadioButton::clicked,this,[enterprise,i](){enterprise->setCurrentIndex(i);});
            connect(enterprise,QOverload<int>::of(&QComboBox::currentIndexChanged),radio,[enterprise,radio,i](){radio->setChecked(enterprise->currentIndex()==i);});
        }
        row->addStretch();auto enterpriseLabel=FieldLabel(QStringLiteral("企业属性"),"label_qysx_tip");enterpriseLabel->setFixedWidth(110);
        choices->addWidget(enterpriseLabel,0,0);choices->addWidget(radios,0,1);
        auto types=new QWidget(this);auto typeRow=new QHBoxLayout(types);typeRow->setContentsMargins(0,0,0,0);typeRow->setSpacing(54);
        auto typeGroup=new QButtonGroup(this);
        m_general=new QRadioButton(QStringLiteral("一般纳税人"),types);m_small=new QRadioButton(QStringLiteral("小规模纳税人"),types);
        m_general->setObjectName("invoiceTaxGeneral");m_small->setObjectName("invoiceTaxSmall");
        typeGroup->addButton(m_general);typeGroup->addButton(m_small);typeRow->addWidget(m_general);typeRow->addWidget(m_small);typeRow->addStretch();
        m_general->setChecked(true);
        connect(m_general,&QRadioButton::clicked,this,[this](){if(scenarioRequested)scenarioRequested("invoice-general");});
        connect(m_small,&QRadioButton::clicked,this,[this](){if(scenarioRequested)scenarioRequested("invoice-small");});
        auto typeLabel=FieldLabel(QStringLiteral("企业类型"),"label_qylx_tip");typeLabel->setFixedWidth(110);
        choices->addWidget(typeLabel,1,0);choices->addWidget(types,1,1);
        auto region=Choice("region");m_fields["region"]=region;
        region->addItem(QStringLiteral("市区"),0);region->addItem(QStringLiteral("县城、镇"),1);region->addItem(QStringLiteral("其他地区"),2);
        region->setFixedWidth(175);auto regionLabel=FieldLabel(QStringLiteral("所在地区"),"label_dqtip");regionLabel->setFixedWidth(110);
        choices->addWidget(regionLabel,2,0);choices->addWidget(region,2,1,Qt::AlignLeft);
        root->addLayout(choices);root->addSpacing(5);

        auto form=new QGridLayout;form->setHorizontalSpacing(10);form->setVerticalSpacing(4);
        form->setColumnStretch(1,3);form->setColumnStretch(4,2);
        const QStringList ids={"gross","cost","expenses"};
        const QStringList labels={QStringLiteral("* 销售开票含税金额"),QStringLiteral("对应采购的成本发票含税金额（如有）"),QStringLiteral("其他相关联的可入账费用金额（如有）")};
        const QStringList helps={"label_kphsje_tip","label_cbhsje_tip","label_fy_tip"};
        for(int i=0;i<ids.size();++i) {
            auto edit=new QLineEdit(this);edit->setMaxLength(32);edit->setMinimumWidth(100);
            edit->setAccessibleName(labels[i]);m_fields[ids[i]]=edit;
            connect(edit,&QLineEdit::textChanged,this,[this](){ClearResult();});
            connect(edit,&QLineEdit::returnPressed,this,[this](){Calculate();});
            form->addWidget(FieldLabel(labels[i],helps[i]),i,0);form->addWidget(edit,i,1);
            auto unit=Label(QStringLiteral("元"));unit->setObjectName("invoiceTaxAmountUnit");m_suffixes<<unit;form->addWidget(unit,i,2);
        }
        auto sale=new QWidget(this);auto saleLayout=new QVBoxLayout(sale);saleLayout->setContentsMargins(0,0,0,0);saleLayout->setSpacing(0);
        auto output=Choice("outputRate");output->addItem(QStringLiteral("13%发票"),13);output->addItem(QStringLiteral("9%发票"),9);output->addItem(QStringLiteral("6%发票"),6);
        auto smallInvoice=Choice("invoiceType");
        smallInvoice->addItem(QStringLiteral("普票(季度未超30万)"),0);smallInvoice->addItem(QStringLiteral("普票(季度超30万)"),1);
        smallInvoice->addItem(QStringLiteral("3%专票"),2);smallInvoice->addItem(QStringLiteral("1%专票"),3);
        m_fields["outputRate"]=output;m_fields["invoiceType"]=smallInvoice;
        saleLayout->addWidget(output);saleLayout->addWidget(smallInvoice);smallInvoice->hide();
        auto purchase=Choice("inputType");const QStringList purchases={QStringLiteral("13%专票"),QStringLiteral("9%专票"),QStringLiteral("6%专票"),QStringLiteral("3%专票"),QStringLiteral("1%专票"),QStringLiteral("普通发票"),QStringLiteral("农产品免税发票，按9%计算抵扣"),QStringLiteral("农产品3%专票，按9%计算抵扣")};
        for(int i=0;i<purchases.size();++i)purchase->addItem(purchases[i],i);
        m_fields["inputType"]=purchase;
        form->addWidget(FieldLabel(QStringLiteral("销售开票类型"),"label_xskplx_tip"),0,3);form->addWidget(sale,0,4);
        form->addWidget(FieldLabel(QStringLiteral("成本发票类型"),"label_cbfplx_tip"),1,3);form->addWidget(purchase,1,4);
        root->addLayout(form);
        auto actions=new QHBoxLayout;actions->setContentsMargins(120,2,120,0);actions->setSpacing(40);
        m_calculate=Button(QStringLiteral("计 算"),"invoiceTaxCalculate");m_clear=Button(QStringLiteral("清空结果"),"invoiceTaxClear");
        m_calculate->setFixedWidth(124);m_clear->setFixedWidth(124);actions->addStretch();actions->addWidget(m_calculate);actions->addStretch();actions->addWidget(m_clear);actions->addStretch();root->addLayout(actions);
        connect(m_calculate,&QPushButton::clicked,this,[this](){Calculate();});connect(m_clear,&QPushButton::clicked,this,[this](){ClearResult();});
        auto resultTitle=new QHBoxLayout;resultTitle->addWidget(Label(QStringLiteral("结果")));
        m_status=Label(QString());m_status->setObjectName("invoiceTaxStatus");m_status->setStyleSheet("font-size:12px;");resultTitle->addWidget(m_status,1);
        m_save=Button(QStringLiteral("保存完整测算单"),"invoiceTaxSave");m_save->setProperty("invoiceLink",true);m_save->setEnabled(false);
        resultTitle->addWidget(m_save);root->addLayout(resultTitle);
        auto corporate=Button(QStringLiteral("企业所得税"),"invoiceTaxCorporate");corporate->setProperty("invoiceLink",true);resultTitle->addWidget(corporate);
        connect(corporate,&QPushButton::clicked,this,[this](){if(scenarioRequested)scenarioRequested("corporate-income");});
        connect(m_save,&QPushButton::clicked,this,[this](){const auto path=QFileDialog::getSaveFileName(this,QStringLiteral("保存测算单"),QStringLiteral("开票缴税测算.html"),QStringLiteral("HTML 文件 (*.html)"));if(path.isEmpty())return;QString error;if(!SaveResult(path,&error))ShowError(error);});
        m_result=new QTextBrowser(this);m_result->setObjectName("invoiceTaxResult");m_result->setAccessibleName(QStringLiteral("开票缴税完整结果"));
        m_result->setMinimumSize(0,180);m_result->setOpenLinks(false);m_result->setOpenExternalLinks(false);
        m_result->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);m_result->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        m_result->document()->setDocumentMargin(8);root->addWidget(m_result,1);
        auto links=new QHBoxLayout;links->setSpacing(12);
        const QStringList titles={QStringLiteral("签订销售合同"),QStringLiteral("3种企业属性的不同"),QStringLiteral("一般纳税人和小规模的区别"),QStringLiteral("一般纳税人计算抵扣汇总"),QStringLiteral("公司3大税种")};
        for(const auto& title:titles){auto link=Button(title,"invoiceTaxMaterial");link->setProperty("invoiceLink",true);links->addWidget(link);connect(link,&QPushButton::clicked,this,[this,title](){if(materialRequested)materialRequested(title);});}
        root->addLayout(links);
        m_controller=new CalculatorController(this);
        connect(m_controller,&CalculatorController::BusyChanged,this,[this](bool busy){m_calculate->setEnabled(!busy);});
        connect(m_controller,&CalculatorController::Completed,this,[this](const SmartTaxResult& result){
            if(!m_active || (allowed && !allowed())){ClearResult();return;}
            if(!result.ok){ShowError(result.error,result.errorField);return;}
            auto complete=result;complete.detailHtml=InvoiceTaxDetail::OriginalHtml(result,m_isSmall);
            m_original=complete.detailHtml;
            QStringList retained;
            for(const auto& entry:result.rows)
                if(entry.id=="outputVat" || entry.id=="credit" || entry.id=="taxable")
                    retained<<QStringLiteral("%1：%2 元").arg(entry.label.toHtmlEscaped(),QString::number(entry.value,'f',2));
            if(!retained.isEmpty())m_original+=QStringLiteral("<p>%1</p>").arg(retained.join(QStringLiteral("　")));
            // The original displayed zero for negative VAT. Preserve its sourced
            // prose and expose the existing engine's negative difference as well.
            if(InvoiceTaxDetail::Value(result,"vat")<0)
                for(const auto& entry:result.rows)if(entry.id=="vat")m_original+=QStringLiteral("<p>%1：%2 元；%3</p>").arg(entry.label.toHtmlEscaped(),QString::number(entry.value,'f',2),entry.explanation.toHtmlEscaped());
            for(const auto& note:result.notes)m_original+=QStringLiteral("<p>%1</p>").arg(note.toHtmlEscaped());
            m_html=renderReport?renderReport(complete):QStringLiteral("<!doctype html><meta charset='utf-8'>")+complete.detailHtml;
            m_save->setEnabled(true);m_status->clear();FitResult();if(resultChanged)resultChanged();
        });
        SetActive(false);
    }

    void SetActive(bool active)
    {
        m_active=active;
        for(auto it=m_fields.begin();it!=m_fields.end();++it)it.value()->setObjectName((active?"smartTaxInput_":"invoiceTaxInactive_")+it.key());
        if(!active)ClearResult();
    }
    void SetScenario(const QString& id)
    {
        m_isSmall=id=="invoice-small";
        const QSignalBlocker a(m_general),b(m_small);m_general->setChecked(!m_isSmall);m_small->setChecked(m_isSmall);
        m_fields["outputRate"]->setVisible(!m_isSmall);m_fields["invoiceType"]->setVisible(m_isSmall);
        ClearResult();
    }
    QString ScenarioId() const {return m_isSmall?QStringLiteral("invoice-small"):QStringLiteral("invoice-general");}
    QMap<QString,QWidget*> Inputs() const
    {
        auto fields=m_fields;
        if(m_isSmall){fields.remove("outputRate");fields.remove("inputType");}else fields.remove("invoiceType");
        return fields;
    }
    QString ResultHtml() const {return m_html;}
    QString OriginalHtml() const {return m_original;}
    SmartTaxRequest::Unit Unit() const {return m_unit;}
    void ClearResult()
    {
        if(m_controller)m_controller->Invalidate();m_original.clear();m_html.clear();
        if(m_result)m_result->clear();if(m_status){m_status->clear();m_status->setStyleSheet("font-size:12px;color:#4E7399;");}if(m_save)m_save->setEnabled(false);
        for(QWidget* field:m_fields){field->setProperty("inputError",false);field->style()->unpolish(field);field->style()->polish(field);}
        if(resultChanged)resultChanged();
    }
    bool SetUnit(SmartTaxRequest::Unit unit)
    {
        if(unit==m_unit)return true;
        const double scale=m_unit==SmartTaxRequest::Yuan?1:10000;
        for(const QString& id:{QStringLiteral("gross"),QStringLiteral("cost"),QStringLiteral("expenses")}){
            auto edit=qobject_cast<QLineEdit*>(m_fields[id]);if(edit->text().trimmed().isEmpty())continue;
            bool ok=false;const double cents=edit->text().toDouble(&ok)*scale*100;
            if(!ok || !std::isfinite(cents) || std::abs(cents-std::round(cents))>0.0001){ShowError(QStringLiteral("请先修正金额，再切换单位。"),id);return false;}
        }
        for(const QString& id:{QStringLiteral("gross"),QStringLiteral("cost"),QStringLiteral("expenses")}){
            auto edit=qobject_cast<QLineEdit*>(m_fields[id]);if(edit->text().trimmed().isEmpty())continue;
            const QSignalBlocker blocker(edit);edit->setText(QString::number(edit->text().toDouble()*scale/(unit==SmartTaxRequest::Yuan?1:10000),'f',unit==SmartTaxRequest::Yuan?2:6));
        }
        m_unit=unit;for(auto suffix:m_suffixes)suffix->setText(unit==SmartTaxRequest::Yuan?QStringLiteral("元"):QStringLiteral("万元"));ClearResult();return true;
    }
    void Calculate()
    {
        if(!m_active || m_controller->IsBusy())return;
        ClearResult();
        if(allowed && !allowed()){ShowError(QStringLiteral("智能算税权限已失效，请重新连接。"));return;}
        SmartTaxRequest request;request.scenarioId=ScenarioId();request.unit=m_unit;
        const auto fields=Inputs();
        for(auto it=fields.begin();it!=fields.end();++it){
            if(auto combo=qobject_cast<QComboBox*>(it.value()))request.values[it.key()]=combo->currentData().toDouble();
            else if(auto edit=qobject_cast<QLineEdit*>(it.value())){
                const auto text=edit->text().trimmed();if(text.isEmpty() && it.key()!="gross"){request.values[it.key()]=0;continue;}
                bool ok=false;const double value=text.toDouble(&ok);
                if(!ok || !std::isfinite(value) || (it.key()=="gross" && value<=0)){ShowError(it.key()=="gross"?QStringLiteral("请输入大于0的销售开票含税金额。"):QStringLiteral("请填写有效金额。"),it.key());return;}
                request.values[it.key()]=value;
            }
        }
        m_status->setText(QStringLiteral("正在计算…"));m_controller->Start(request);
    }
    bool SaveResult(const QString& path,QString* error=nullptr) const
    {
        if(m_html.isEmpty()){if(error)*error=QStringLiteral("当前参数尚无有效计算结果。");return false;}
        QSaveFile file(path);const auto bytes=QFileInfo(path).suffix().compare("csv",Qt::CaseInsensitive)==0?
            SmartTaxTabularIo::ResultCsv(m_html):m_html.toUtf8();
        if(!file.open(QIODevice::WriteOnly) || file.write(bytes)!=bytes.size() || !file.commit()){if(error)*error=file.errorString();return false;}return true;
    }
    void FitResult()
    {
        if(m_original.isEmpty())return;
        QString html=m_original;html.replace(QRegExp("font-size:[^;\"']*;?"),QString());
        html.replace("#e8e810","#8EC9FF");html.replace("#01c5e0","#A8D7FF");html.replace("#ef63fc","#8EC9FF");html.replace("#f4550c","#8EC9FF");html.replace("#e3dfdc","#F7FBFF");
        html.replace("<p>","<p style='margin:0 0 3px 0;line-height:112%;'>");
        int pixels=14;
        for(;pixels>=12;--pixels){
            QFont font(QStringLiteral("Microsoft YaHei UI"));font.setPixelSize(pixels);m_result->document()->setDefaultFont(font);
            m_result->setHtml(QStringLiteral("<body style='color:#F7FBFF;'>")+html+"</body>");
            m_result->document()->setTextWidth(m_result->viewport()->width());
            if(m_result->document()->size().height()<=m_result->viewport()->height())break;
        }
        m_result->setProperty("invoiceFontPixels",qMax(12,pixels));
        m_result->setProperty("invoiceContentFits",m_result->document()->size().height()<=m_result->viewport()->height());
        m_result->verticalScrollBar()->setValue(0);m_result->horizontalScrollBar()->setValue(0);
    }
protected:
    void resizeEvent(QResizeEvent* event) override {QWidget::resizeEvent(event);QTimer::singleShot(0,this,[this](){FitResult();});}
    void hideEvent(QHideEvent* event) override {ClearResult();QWidget::hideEvent(event);}
private:
    QLabel* Label(const QString& text){auto label=new QLabel(text,this);return label;}
    QPushButton* Button(const QString& text,const QString& name){auto button=new QPushButton(text,this);button->setObjectName(name);button->setCursor(Qt::PointingHandCursor);return button;}
    QComboBox* Choice(const QString& id){auto combo=new QComboBox(this);combo->setMinimumWidth(0);combo->setObjectName("invoiceTaxInput_"+id);connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){ClearResult();});return combo;}
    QWidget* FieldLabel(const QString& text,const QString& sourceKey)
    {
        auto host=new QWidget(this);auto row=new QHBoxLayout(host);row->setContentsMargins(0,0,0,0);row->setSpacing(5);
        row->addWidget(Label(text));row->addStretch();const auto tip=InvoiceTaxDetail::Help(sourceKey);
        auto help=Button(QStringLiteral("?"),"invoiceTaxHelp_"+sourceKey);help->setProperty("invoiceHelp",true);help->setToolTip(tip);help->setAccessibleName(text+QStringLiteral("说明"));row->addWidget(help);
        connect(help,&QPushButton::clicked,this,[this,text,tip](){QMessageBox::information(this,text,tip);});return host;
    }
    void ShowError(const QString& text,const QString& field=QString())
    {
        m_status->setText(text);m_status->setStyleSheet("font-size:12px;color:#B4233F;");
        if(QWidget* input=m_fields.value(field)){input->setProperty("inputError",true);input->style()->unpolish(input);input->style()->polish(input);input->setFocus();}
    }
    QMap<QString,QWidget*> m_fields;
    QList<QLabel*> m_suffixes;
    QRadioButton *m_general=nullptr,*m_small=nullptr;
    QPushButton *m_calculate=nullptr,*m_clear=nullptr,*m_save=nullptr;
    QLabel* m_status=nullptr;
    QTextBrowser* m_result=nullptr;
    CalculatorController* m_controller=nullptr;
    SmartTaxRequest::Unit m_unit=SmartTaxRequest::Yuan;
    bool m_active=false,m_isSmall=false;
    QString m_html,m_original;
};
