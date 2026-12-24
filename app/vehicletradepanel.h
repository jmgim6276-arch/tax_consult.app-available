#include "customermessage.h"
#include "footerreading.h"
#ifndef VEHICLETRADEPANEL_H
#define VEHICLETRADEPANEL_H
#include "dialogs/originalhelp.h"
#include "vehicletradetext.h"
#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QGraphicsOpacityEffect>
#include <QLabel>
#include <QLineEdit>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QRadioButton>
#include <QRegularExpression>
#include <QResizeEvent>
#include <QSaveFile>
#include <QScrollBar>
#include <QStyle>
#include <QTextBrowser>
#include <QTimer>
#include <QVBoxLayout>
#include <QtMath>
#include <functional>

// Owns its controls and both immutable results. No borrowed shared form widgets.
class VehicleTradePanel : public QWidget {
public:
    explicit VehicleTradePanel(QWidget* parent=nullptr):QWidget(parent) {
        setObjectName("vehicleTradePanel");
        setStyleSheet(QStringLiteral(
            "QWidget#vehicleTradePanel{background:#EDF4FB;color:#163A5F;}"
            "QLabel,QRadioButton,QCheckBox{color:#163A5F;font-size:14px;}"
            "QLineEdit,QComboBox{background:white;color:#163A5F;border:1px solid #B8CDE5;border-radius:3px;padding:2px 6px;font-size:14px;min-height:22px;}"
            "QLineEdit[invalid=true]{border:1px solid #B4233F;}"
            "QPushButton{min-height:26px;padding:1px 12px;}"
            "QTextBrowser{background:#103D6B;color:#EBF4FF;border:1px solid #76A9DF;border-radius:3px;padding:4px;font-size:14px;}"));
        auto root=new QVBoxLayout(this);root->setContentsMargins(14,4,14,6);root->setSpacing(4);
        auto title=Label(QStringLiteral("公司买车抵税/卖车缴税测算"));
        title->setAlignment(Qt::AlignCenter);title->setStyleSheet("font-size:18px;font-weight:bold;color:#164B82;");root->addWidget(title);
        auto subtitle=Label(QStringLiteral("除车辆以外，其他固定资产也是类似的处理方式"));
        subtitle->setAlignment(Qt::AlignCenter);root->addWidget(subtitle);
        auto enterprise=new QHBoxLayout;enterprise->setSpacing(12);
        enterprise->addWidget(Label(QStringLiteral("企业属性")));
        enterprise->addWidget(Choice("incomeRate",QStringList{QStringLiteral("一般企业(所得税25%)"),QStringLiteral("高新企业(所得税15%)"),QStringLiteral("小微企业(所得税5%)")},{25,15,5},25,-1),1);
        root->addLayout(enterprise);
        auto common=new QHBoxLayout;common->setSpacing(12);
        common->addWidget(Label(QStringLiteral("企业类型")));
        common->addWidget(Choice("general",QStringList{QStringLiteral("一般纳税人"),QStringLiteral("小规模纳税人")},{1,0},1,-1),1);
        common->addWidget(Label(QStringLiteral("所在地区")));
        auto region=new QComboBox(this);region->setObjectName("vehicle_region");
        region->addItems({QStringLiteral("市区"),QStringLiteral("县城、镇"),QStringLiteral("其他地区")});region->setMinimumWidth(110);
        for(int i=0;i<3;++i)region->setItemData(i,i);
        m_common["region"]=region;common->addWidget(region);
        connect(region,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){Invalidate(-1);});root->addLayout(common);
        Divider(root);

        root->addWidget(Heading(QStringLiteral("买车环节：能抵多少税？")));
        auto car=new QHBoxLayout;car->setSpacing(8);car->addWidget(Label(QStringLiteral("车辆类型")));
        car->addWidget(Choice("newCar",QStringList{QStringLiteral("全新车辆"),QStringLiteral("个人使用过的二手车(如老板或股东的车辆)")},{1,0},1,0),1);
        car->addWidget(Label(QStringLiteral("预计车辆一年报销费用")));
        auto costs=Money("annualVehicleCosts",0,"0.00");costs->setFixedWidth(110);car->addWidget(costs);car->addWidget(Label(QStringLiteral("元")));root->addLayout(car);
        root->addLayout(MoneyRow(QStringLiteral("车辆买入价格(含税)"),"gross",0));
        m_purchaseInvoice=new QWidget(this);auto invoiceRow=new QHBoxLayout(m_purchaseInvoice);invoiceRow->setContentsMargins(0,0,0,0);
        invoiceRow->addWidget(Label(QStringLiteral("购车发票类型")));
        invoiceRow->addWidget(Choice("specialInvoice",QStringList{QStringLiteral("普通发票"),QStringLiteral("专用发票")},{0,1},1,0),1);root->addWidget(m_purchaseInvoice);
        m_depreciation=new QWidget(this);auto depreciation=new QHBoxLayout(m_depreciation);depreciation->setContentsMargins(0,0,0,0);
        depreciation->addWidget(Label(QStringLiteral("超过500万元时：折旧年限")));
        auto years=Money("years",0,"4");years->setMaximumWidth(90);depreciation->addWidget(years);depreciation->addWidget(Label(QStringLiteral("年")));
        depreciation->addWidget(Label(QStringLiteral("折旧期满预计残值")));depreciation->addWidget(Money("residual",0,"0.00"),1);depreciation->addWidget(Label(QStringLiteral("元")));root->addWidget(m_depreciation);
        root->addLayout(Actions(0,QStringLiteral("计算能抵多少税")));
        root->addWidget(Result(0),3);
        Divider(root);
        root->addWidget(Heading(QStringLiteral("卖车环节：要缴多少税？")));
        root->addLayout(MoneyRow(QStringLiteral("车辆卖出价格(含税)"),"gross",1));
        root->addLayout(MoneyRow(QStringLiteral("当前账面车辆残值"),"residual",1,"0.00"));
        m_credited=new QCheckBox(QStringLiteral("购车时是专票且当时已抵扣过"),this);m_credited->setObjectName("vehicle_credited");m_credited->setChecked(true);
        m_inputs[1]["credited"]=m_credited;root->addWidget(m_credited);
        connect(m_credited,&QCheckBox::toggled,this,[this](){Invalidate(1);});
        m_saleInvoice=new QWidget(this);auto saleInvoice=new QHBoxLayout(m_saleInvoice);saleInvoice->setContentsMargins(0,0,0,0);
        saleInvoice->addWidget(Label(QStringLiteral("卖车发票类型")));
        saleInvoice->addWidget(Choice("invoiceType",QStringList{QStringLiteral("3%普通发票"),QStringLiteral("1%普通发票"),QStringLiteral("3%专用发票"),QStringLiteral("1%专用发票")},{0,1,2,3},0,1),1);root->addWidget(m_saleInvoice);
        root->addLayout(Actions(1,QStringLiteral("计算要缴多少税")));
        root->addWidget(Result(1),2);Divider(root);
        auto links=new FooterReading::Row;
        auto notices=new QPushButton(QStringLiteral("公司买车的注意事项"),this);
        auto invoice=new QPushButton(QStringLiteral("查看买车发票"),this);invoice->setObjectName("vehicleInvoicePreview");FooterReading::styleLink(invoice);
        auto personal=new QPushButton(QStringLiteral("个人将车辆卖给公司的注意事项"),this);
        for(auto button:{notices,invoice,personal}){button->setFlat(true);button->setStyleSheet("color:#1768B3;font-weight:600;text-decoration:underline;");links->addWidget(button,1);}
        OriginalHelp::Bind(notices,"company-car-notes");
        OriginalHelp::Bind(personal,"grmcggs");
        connect(invoice,&QPushButton::clicked,this,[this](){ShowInvoice();});root->addLayout(links);
        m_ready=true;UpdateConditions();
    }
    QWidget* Input(int side,const QString& key) const {return m_common.contains(key)?m_common.value(key):m_inputs[side].value(key);}
    SmartTaxRequest Request(int side,QString* invalid=nullptr) const {
        SmartTaxRequest r;r.scenarioId=side==0?"vehicle-purchase":"vehicle-sale";r.unit=SmartTaxRequest::Yuan;
        for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id==r.scenarioId)for(const auto& field:scenario.fields) {
            QWidget* w=Input(side,field.id);double value=field.defaultValue;
            if(auto edit=qobject_cast<QLineEdit*>(w)) {
                bool ok=false;value=edit->text().trimmed().toDouble(&ok);
                if(!ok){if(invalid)*invalid=field.id;return r;}
            } else if(auto combo=qobject_cast<QComboBox*>(w))value=combo->currentData().toDouble();
            else if(auto check=qobject_cast<QCheckBox*>(w))value=check->isChecked()?1:0;
            r.values[field.id]=value;
        }
        return r;
    }
    void SetRequest(int side,const SmartTaxRequest& r) {
        for(auto it=r.values.begin();it!=r.values.end();++it){
            QWidget* w=Input(side,it.key());
            if(auto edit=qobject_cast<QLineEdit*>(w))edit->setText(QString::number(it.value(),'g',15));
            else if(auto combo=qobject_cast<QComboBox*>(w))combo->setCurrentIndex(combo->findData(it.value()));
            else if(auto check=qobject_cast<QCheckBox*>(w))check->setChecked(it.value()!=0);
        }
    }
    void SetAuthorizationCheck(const std::function<bool()>& check){m_authorized=check;}
    void SetActive(bool active){if(m_active!=active){m_active=active;if(!active){++m_generation[0];++m_generation[1];for(auto b:m_calculate)if(b)b->setEnabled(true);}}}
    QString ResultHtml() const {
        QString html;
        for(int i=0;i<2;++i)if(!m_html[i].isEmpty())html+=QStringLiteral("<h2>%1</h2>").arg(i==0?QStringLiteral("买车测算"):QStringLiteral("卖车测算"))+m_html[i];
        return html.isEmpty()?html:QStringLiteral("<!doctype html><html><head><meta charset='utf-8'></head><body>")+html+"</body></html>";
    }
    bool SaveResult(const QString& path,QString* error=nullptr) const {
        const QByteArray bytes=ResultHtml().toUtf8();
        if(bytes.isEmpty()){if(error)*error=QStringLiteral("当前参数尚无有效计算结果。");return false;}
        QSaveFile file(path);if(!file.open(QIODevice::WriteOnly)||file.write(bytes)!=bytes.size()||!file.commit()){
            if(error)*error=CustomerError::Save();return false;
        }return true;
    }
    void Calculate(int side) {
        if(!m_active)return;
        Invalidate(side);
        if(m_authorized&&!m_authorized()){Error(side,QStringLiteral("智能算税权限未开通或已失效。"));return;}
        QString invalid;const SmartTaxRequest request=Request(side,&invalid);
        if(!invalid.isEmpty()){Error(side,QStringLiteral("请填写有效金额或年限。"),invalid);return;}
        const quint64 generation=m_generation[side];m_calculate[side]->setEnabled(false);
        // These two pure calculations are bounded scalar work. Queue the frozen request
        // to retain invalidation on edits/navigation without a second calculation engine.
        QTimer::singleShot(0,this,[this,side,request,generation](){
            if(!m_active||m_generation[side]!=generation)return;
            const SmartTaxResult result=SmartTaxEngine::Calculate(request);
            m_calculate[side]->setEnabled(true);
            if(!result.ok){Error(side,result.error,result.errorField);return;}
            if(m_authorized&&!m_authorized()){Error(side,QStringLiteral("智能算税权限已失效。"));return;}
            m_results[side]=result;m_html[side]=VehicleTradeText::Html(request,result);
            // Retain the existing caution about mixing expense reimbursement and tax.
            if(side==0&&request.values.value("annualVehicleCosts")>0)
                for(const auto& row:result.rows)if(row.id=="legacyCombinedBenefit")m_html[side]+="<p>"+row.explanation.toHtmlEscaped()+"</p>";
            ShowResult(side,m_html[side]);
        });
    }
    void Clear(int side){Invalidate(side);}
    QTextBrowser* Browser(int side)const{return m_result[side];}
    SmartTaxResult LastResult(int side)const{return m_results[side];}
    bool ResultsFit()const {for(auto browser:m_result)if(browser&&browser->document()->size().height()>browser->viewport()->height()+1)return false;return true;}
protected:
    void resizeEvent(QResizeEvent* event)override {QWidget::resizeEvent(event);if(m_ready)QTimer::singleShot(0,this,[this](){UpdateResultMinimums();});}
    void hideEvent(QHideEvent* event)override {SetActive(false);QWidget::hideEvent(event);}
    void showEvent(QShowEvent* event)override {SetActive(true);QWidget::showEvent(event);}
private:
    QLabel* Label(const QString& text){auto label=new QLabel(text,this);label->setTextFormat(Qt::PlainText);return label;}
    QLabel* Heading(const QString& text){auto label=Label(text);label->setAlignment(Qt::AlignCenter);label->setStyleSheet("font-weight:bold;font-size:15px;color:#1768B3;");return label;}
    void Divider(QVBoxLayout* root){auto line=new QFrame(this);line->setFrameShape(QFrame::HLine);line->setFixedHeight(2);line->setStyleSheet("color:#B8CDE5;");root->addWidget(line);}
    QWidget* Choice(const QString& key,const QStringList& titles,const QList<int>& values,int initial,int side) {
        auto host=new QWidget(this);auto layout=new QHBoxLayout(host);layout->setContentsMargins(0,0,0,0);layout->setSpacing(12);
        auto combo=new QComboBox(host);combo->setObjectName("vehicle_"+QString::number(side)+"_"+key);combo->hide();
        for(int i=0;i<values.size();++i)combo->addItem(titles[i],values[i]);combo->setCurrentIndex(values.indexOf(initial));
        if(side<0)m_common[key]=combo;else m_inputs[side][key]=combo;
        auto group=new QButtonGroup(host);
        for(int i=0;i<values.size();++i){auto radio=new QRadioButton(titles[i],host);radio->setObjectName(combo->objectName()+"_"+QString::number(values[i]));
            radio->setChecked(values[i]==initial);group->addButton(radio,i);layout->addWidget(radio);
            connect(radio,&QRadioButton::clicked,combo,[combo,i](){combo->setCurrentIndex(i);});
            connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),radio,[radio,i](int index){radio->setChecked(index==i);});}
        layout->addStretch();connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this,side](){Invalidate(side);UpdateConditions();});return host;
    }
    QLineEdit* Money(const QString& key,int side,const QString& initial=QString()) {
        auto edit=new QLineEdit(initial,this);edit->setObjectName("vehicle_"+QString::number(side)+"_"+key);edit->setAccessibleName(key);m_inputs[side][key]=edit;
        connect(edit,&QLineEdit::textChanged,this,[this,side](){Invalidate(side);UpdateConditions();});return edit;
    }
    QHBoxLayout* MoneyRow(const QString& label,const QString& key,int side,const QString& initial=QString()) {
        auto row=new QHBoxLayout;row->setSpacing(8);auto title=Label(label);title->setFixedWidth(175);auto edit=Money(key,side,initial);title->setBuddy(edit);edit->setAccessibleName(label);
        row->addWidget(title);row->addWidget(edit,1);row->addWidget(Label(QStringLiteral("元")));return row;
    }
    QHBoxLayout* Actions(int side,const QString& title) {
        auto row=new QHBoxLayout;row->addStretch();auto calculate=new QPushButton(title,this);m_calculate[side]=calculate;
        calculate->setObjectName("vehicleCalculate"+QString::number(side));calculate->setStyleSheet("background:#1F6FEB;color:white;border:0;border-radius:4px;min-width:150px;");
        auto clear=new QPushButton(QStringLiteral("清空结果"),this);clear->setObjectName("vehicleClear"+QString::number(side));row->addWidget(calculate);row->addSpacing(70);row->addWidget(clear);row->addStretch();
        connect(calculate,&QPushButton::clicked,this,[this,side](){Calculate(side);});connect(clear,&QPushButton::clicked,this,[this,side](){Clear(side);});return row;
    }
    QTextBrowser* Result(int side) {
        auto browser=new QTextBrowser(this);browser->setObjectName("vehicleResult"+QString::number(side));m_result[side]=browser;
        browser->setMinimumHeight(side==0?130:100);browser->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
        browser->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);browser->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        browser->setOpenLinks(false);browser->document()->setDocumentMargin(3);
        auto effect=new QGraphicsOpacityEffect(browser);effect->setOpacity(1);browser->setGraphicsEffect(effect);
        m_animation[side]=new QPropertyAnimation(effect,"opacity",browser);m_animation[side]->setDuration(280);m_animation[side]->setStartValue(0.2);m_animation[side]->setEndValue(1.0);m_animation[side]->setEasingCurve(QEasingCurve::OutCubic);
        return browser;
    }
    void ShowResult(int side,QString html) {
        html.replace(QRegularExpression("font-size:[0-9]+px;"),QString());
        html.replace("#01c5e0","#EBF4FF");html.replace("#e8e810","#D4EAFF");html.replace("#f4550c","#FFF0BE");html.replace("#ef63fc","#CFEBFF");html.replace("#d87819","#FFF0BE");
        m_result[side]->setHtml("<style>body{font-family:'Microsoft YaHei UI';font-size:14px;color:#EBF4FF;}p{margin:0 0 2px 0;}</style>"+html);
        m_result[side]->moveCursor(QTextCursor::Start);
        UpdateResultMinimums();
        if(qEnvironmentVariableIntValue("SYY_REDUCE_MOTION")!=1)m_animation[side]->start();
    }
    void Error(int side,const QString& message,const QString& field=QString()) {
        ShowResult(side,"<p>"+message.toHtmlEscaped()+"</p>");
        if(auto edit=qobject_cast<QLineEdit*>(Input(side,field))){edit->setProperty("invalid",true);edit->style()->unpolish(edit);edit->style()->polish(edit);edit->setFocus();}
    }
    void Invalidate(int side) {
        if(!m_ready)return;
        for(int i=0;i<2;++i)if(side<0||side==i){++m_generation[i];m_animation[i]->stop();qobject_cast<QGraphicsOpacityEffect*>(m_result[i]->graphicsEffect())->setOpacity(1);m_result[i]->clear();m_html[i].clear();m_results[i]=SmartTaxResult();m_calculate[i]->setEnabled(true);
            for(auto w:m_inputs[i])if(auto edit=qobject_cast<QLineEdit*>(w)){edit->setProperty("invalid",false);edit->style()->unpolish(edit);edit->style()->polish(edit);}}
        UpdateResultMinimums();
    }
    void UpdateResultMinimums() {
        for(int side=0;side<2;++side)if(m_result[side]) {
            auto browser=m_result[side];
            const int chrome=qMax(10,browser->height()-browser->viewport()->height());
            browser->setMinimumHeight(qMax(side==0?130:100,int(qCeil(browser->document()->size().height()))+chrome+2));
        }
    }
    void UpdateConditions() {
        if(!m_ready)return;
        const bool general=qobject_cast<QComboBox*>(m_common["general"])->currentData().toInt()==1;
        const bool newCar=qobject_cast<QComboBox*>(m_inputs[0]["newCar"])->currentData().toInt()==1;
        m_purchaseInvoice->setVisible(general&&newCar);m_credited->setVisible(general);m_saleInvoice->setVisible(!general);
        const double gross=qobject_cast<QLineEdit*>(m_inputs[0]["gross"])->text().toDouble();
        const bool special=qobject_cast<QComboBox*>(m_inputs[0]["specialInvoice"])->currentData().toInt()==1;
        m_depreciation->setVisible(gross>(general&&newCar&&special?5650000.0:5000000.0));
    }
    void ShowInvoice() {
        if(m_authorized&&!m_authorized())return;
        QString invalid;const auto request=Request(0,&invalid);const auto result=SmartTaxEngine::Calculate(request);
        if(!invalid.isEmpty()||!result.ok){Error(0,invalid.isEmpty()?result.error:QStringLiteral("请先填写有效的买入价格。"),invalid);return;}
        QDialog dialog(this);dialog.setObjectName("vehicleInvoiceDialog");dialog.setWindowTitle(QStringLiteral("买车发票金额示意"));dialog.resize(560,260);
        auto layout=new QVBoxLayout(&dialog);auto form=new QFormLayout;
        const bool isNew=request.values.value("newCar")==1;const double gross=request.values.value("gross"),net=isNew?gross/1.13:gross;
        for(const auto& item:QList<QPair<QString,QString>>{{QStringLiteral("价税合计（元）"),QString::number(gross,'f',2)},{QStringLiteral("金额（元）"),QString::number(net,'f',2)},{QStringLiteral("税额（元）"),QString::number(isNew?net*0.13:0,'f',2)}})form->addRow(item.first,new QLabel(item.second,&dialog));
        layout->addLayout(form);auto note=new QLabel(QStringLiteral("仅展示当前买车金额构成，不生成真实发票或填入企业身份。"),&dialog);note->setWordWrap(true);layout->addWidget(note);
        auto buttons=new QDialogButtonBox(QDialogButtonBox::Close,&dialog);connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);layout->addWidget(buttons);dialog.exec();
    }
    QMap<QString,QWidget*> m_common,m_inputs[2];
    QTextBrowser* m_result[2]={nullptr,nullptr};QPushButton* m_calculate[2]={nullptr,nullptr};
    QPropertyAnimation* m_animation[2]={nullptr,nullptr};
    QWidget *m_purchaseInvoice=nullptr,*m_saleInvoice=nullptr,*m_depreciation=nullptr;QCheckBox* m_credited=nullptr;
    QString m_html[2];SmartTaxResult m_results[2];quint64 m_generation[2]={0,0};bool m_ready=false,m_active=false;
    std::function<bool()> m_authorized;
};
#endif
