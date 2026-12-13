#include "businesscontractdialog.h"
#include <QtWidgets>
#include <cmath>
#include <limits>

namespace {
QJsonObject schema(const QString& key)
{
    static const auto all=[](){
        QFile file(":/contracts/business.json");
        if(!file.open(QIODevice::ReadOnly))return QJsonObject();
        return QJsonDocument::fromJson(file.readAll()).object();
    }();
    return all.value(key).toObject();
}
QString schemaKey(const QString& kind)
{
    if(kind.endsWith("-receipt"))return "singlesj";
    if(kind.startsWith("jkht"))return "jkht";
    return kind;
}
QString uid() {return QUuid::createUuid().toString().mid(1,36);}
QString clientPath(const QString& client) {return "businessContracts/clients/"+client+"/";}
QString partyPath(const QString& client,const QString& party) {return clientPath(client)+"subjects/"+party+"/";}
QStringList groups(QSettings& data,const QString& prefix)
{
    data.beginGroup(prefix);const auto result=data.childGroups();data.endGroup();return result;
}
QString decimal(double value) {return QString::number(value,'f',2);}
QString termLabel(const QString& key)
{
    static const QMap<QString,QString> labels={
        {"start","起始日期"},{"end","结束日期"},{"signed","签订日期"},{"trialStart","试用期起始日期"},
        {"trialEnd","试用期结束日期"},{"fixedStart","固定期限起始日期"},{"fixedEnd","固定期限结束日期"},
        {"taskStart","任务起始日期"},{"taskEnd","任务结束日期"},{"openStart","无固定期限起始日期"},
        {"rentMonth","支付租金月份"},{"birth","出生年月"},{"leaseMonths","租赁时长（月）"},
        {"term","合同类型"},{"hours","工作时间"},{"preEnabled","收取预付款"},{"guaranteeEnabled","收取质保金"},
        {"depositEnabled","收取押金"},{"deposit","押金（元）"},{"today","今天签订"},
        {"invoice","开具发票类型"},{"notice","单方解除提前通知天数"},{"penalty","违约金（元）"},{"landlordCosts","出租方承担费用"},
        {"tenantCosts","承租方承担费用"},{"model","车辆型号"},{"fee","报酬（元）"}};
    return labels.value(key);
}
QString fieldLabel(const QString& key,bool person)
{
    static const QMap<QString,QString> labels={{"rep","法定代表人"},{"address","联系地址"},{"phone","联系电话"},
        {"bank","开户银行"},{"holder","账户名称"},{"account","银行账号"},{"sex","性别"},{"education","文化程度"}};
    if(key=="name")return person?"姓名":"单位名称";
    if(key=="id")return person?"身份证号":"单位税号";
    return labels.value(key,key);
}
bool isAccount(const QString& key) {return key=="bank" || key=="holder" || key=="account";}
QStringList accountKeys() {return {"holder","account","bank"};}
QString widgetValue(QWidget* w)
{
    if(auto edit=qobject_cast<QLineEdit*>(w))return edit->text().trimmed();
    if(auto combo=qobject_cast<QComboBox*>(w))return combo->currentData().toString();
    if(auto date=qobject_cast<QDateEdit*>(w))return date->date().toString(Qt::ISODate);
    if(auto box=qobject_cast<QCheckBox*>(w))return box->isChecked()?"1":"0";
    if(w && w->property("expenseChoices").toBool()){
        QStringList selected;
        for(auto box:w->findChildren<QCheckBox*>())if(box->isChecked())selected<<box->text();
        return selected.join("、");
    }
    return {};
}
}

QString BusinessContractDialog::TemplatePath(const QString& kind,const QString& library)
{
    const QString name=schema(schemaKey(kind)).value("template").toString();
    return name.isEmpty()?QString():QDir(library).filePath("templates/"+name);
}

BusinessContractDialog::BusinessContractDialog(const QString& kind,const QString& library,const QVariantMap& result,
        QWidget* scope,const std::function<bool()>& current)
    : QDialog(scope),m_kind(kind),m_schemaKey(schemaKey(kind)),m_library(library),m_result(result),
      m_scope(scope),m_current(current),m_schema(schema(m_schemaKey))
{
    setObjectName("businessContract_"+kind);
    setStyleSheet("QGroupBox{color:#164B82;font-weight:600;border:1px solid #C7D9E8;"
                  "border-radius:5px;margin-top:12px;padding:10px 5px 5px;background:white;}"
                  "QGroupBox::title{subcontrol-origin:margin;subcontrol-position:top left;padding:0 4px;}"
                  "QGroupBox QLabel,QGroupBox QLineEdit,QGroupBox QComboBox{font-weight:normal;}");

    const bool receipt=m_schemaKey=="singlesj";
    setWindowTitle(receipt?(kind=="house-receipt"?"房屋出租收据":"租车收据"):m_schema.value("title").toString());
    auto root=new QVBoxLayout(this);
    if(receipt)root->addWidget(new QLabel(QStringLiteral("单笔1000元以下的支出，可凭收据直接入账"),this));
    auto customer=new QHBoxLayout;root->addLayout(customer);customer->addWidget(new QLabel("客户",this));
    m_clients=new QComboBox(this);m_clients->setObjectName("contractClient");customer->addWidget(m_clients);
    m_newClient=new QLineEdit(this);m_newClient->setObjectName("contractClientName");m_newClient->setPlaceholderText("新客户名称");customer->addWidget(m_newClient);customer->addStretch();
    QSettings data;data.sync();m_clients->addItem("新客户",QString());
    for(const auto& id:groups(data,"businessContracts/clients"))
        m_clients->addItem(data.value(clientPath(id)+"name").toString()+" · "+id.right(4),id);
    m_originalClient=scope->property("contractClientId").toString();
    m_clients->setCurrentIndex(qMax(0,m_clients->findData(m_originalClient)));
    m_scroll=new QScrollArea(this);m_scroll->setWidgetResizable(true);root->addWidget(m_scroll,1);
    auto body=new QWidget(m_scroll);auto form=new QVBoxLayout(body);m_scroll->setWidget(body);
    if(m_schemaKey=="jkht"){
        m_mode=new QComboBox(body);m_mode->setObjectName("contractLoanMode");m_mode->addItem("个人借款给公司","person");m_mode->addItem("公司借款给公司","company");
        m_mode->setCurrentIndex(kind=="jkht-company"?1:0);form->addWidget(m_mode);
    }
    auto parties=new QHBoxLayout;form->addLayout(parties);
    if(QApplication::desktop()->availableGeometry(scope).width()<760)parties->setDirection(QBoxLayout::TopToBottom);
    const auto roles=m_schema.value("roles").toArray();m_a.prefix="a";m_b.prefix="b";
    const auto tokens=m_schema.value("tokens").toObject();
    for(auto party:{&m_a,&m_b}){
        const bool a=party==&m_a;
        bool person=a?(receipt || m_schemaKey=="zfht" || m_schemaKey=="zcht" || (m_mode && m_mode->currentIndex()==0)):
            (m_schemaKey=="ldht" || m_schemaKey=="lwht" || m_schemaKey=="jjht");
        QStringList keys={"name","id","phone","address"};
        for(auto key:QStringList{"rep","sex","education","holder","account","bank"}){
            for(auto it=tokens.begin();it!=tokens.end();++it)if(it.value().toString()==party->prefix+"."+key){keys<<key;break;}
        }
        buildParty(*party,roles.at(a?0:1).toString(),person,keys);
    }
    const bool employeeFirst=m_b.type=="person";
    parties->addWidget(employeeFirst?m_b.box:m_a.box,1,Qt::AlignTop);
    parties->addWidget(employeeFirst?m_a.box:m_b.box,1,Qt::AlignTop);

    QString error;bool loaded=m_template.Load(TemplatePath(kind,library),error);
    auto terms=new QGroupBox(receipt?"收据信息":"合同信息",body);form->addWidget(terms);
    auto rows=new QFormLayout(terms);rows->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);rows->setRowWrapPolicy(QFormLayout::WrapLongRows);
    if(loaded)buildTerms(rows);
    else terms->hide();
    form->addStretch();
    m_status=new QLabel(error,this);m_status->setWordWrap(true);m_status->setObjectName("contractStatus");root->addWidget(m_status);
    m_blank=new QPushButton("另存空白模板",this);m_blank->setObjectName("businessSaveBlankTemplate");
    m_blank->setAutoDefault(false);m_blank->hide();root->addWidget(m_blank,0,Qt::AlignRight);
    connect(m_blank,&QPushButton::clicked,this,&BusinessContractDialog::saveBlank);
    m_open=new QPushButton("打开已保存的文档",this);m_open->setObjectName("businessOpenDocument");
    m_open->setAutoDefault(false);m_open->hide();root->addWidget(m_open,0,Qt::AlignRight);
    connect(m_open,&QPushButton::clicked,this,[this](){
        if(!QFileInfo(m_savedPath).isFile() || !QDesktopServices::openUrl(QUrl::fromLocalFile(m_savedPath)))
            m_status->setText("未能打开已保存的文档，请到保存位置检查文件。");
    });
    auto buttons=new QDialogButtonBox(this);root->addWidget(buttons);
    auto make=buttons->addButton(receipt?"一键生成收据":"一键生成合同",QDialogButtonBox::AcceptRole);make->setObjectName("businessContractGenerate");make->setEnabled(loaded);
    auto remember=buttons->addButton("保存主体资料",QDialogButtonBox::ActionRole);
    connect(buttons->addButton("取消",QDialogButtonBox::RejectRole),&QPushButton::clicked,this,&QDialog::reject);
    remember->setObjectName("businessSaveSubjects");
    connect(remember,&QPushButton::clicked,this,[this](){
        if(!m_current()){m_status->setText("当前客户、权限或测算结果已变化，请重新打开。");return;}
        if(clientId().isEmpty() && m_newClient->text().trimmed().isEmpty()){
            m_status->setText("请选择客户或填写新客户名称。");locate(m_newClient);return;}
        if(m_a.fields["name"]->text().trimmed().isEmpty() && m_b.fields["name"]->text().trimmed().isEmpty()){
            m_status->setText("请填写需要保存的主体名称。");locate(m_a.fields["name"]);return;}
        QString error;
        if(!checkIdentifiers(error)){m_status->setText(error);return;}
        confirmProfiles();
    });
    connect(make,&QPushButton::clicked,this,[this](){
        m_blank->hide();m_open->hide();
        if(!m_current()){m_status->setText("本次测算或权限已失效，请重新打开。");return;}
        QString error;values(error);
        if(!error.isEmpty()){m_status->setText(error);return;}
        m_status->clear();
        QString path=QFileDialog::getSaveFileName(this,"选择保存位置",windowTitle()+".docx","Word 文档 (*.docx)");
        if(path.isEmpty())return;
        if(!path.endsWith(".docx",Qt::CaseInsensitive))path+=".docx";
        if(!WriteDocument(path,error)){m_status->setText(error);return;}
        offerOpen(path);
    });
    connect(m_clients,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){
        m_open->hide();m_blank->hide();m_status->clear();
        loadParties();
        if(!m_originalClient.isEmpty() && clientId()!=m_originalClient){
            m_scope->setProperty("contractClientId",clientId());m_scope->setProperty("contractClientChanged",true);
            if(!m_result.isEmpty())m_status->setText("客户已切换，请返回重新测算。");
        }
    });
    if(m_mode)connect(m_mode,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){
        m_a.type=m_mode->currentIndex()==0?"person":"company";
        auto layout=qobject_cast<QFormLayout*>(m_a.box->layout());
        for(const QString key:{"name","id"})if(auto label=qobject_cast<QLabel*>(layout->labelForField(m_a.fields[key])))label->setText(fieldLabel(key,m_a.type=="person"));
        loadParties(&m_a);
    });
    loadParties();m_ready=true;updateTerms();
    const auto available=QApplication::desktop()->availableGeometry(scope).size();
    resize(QSize(820,740).boundedTo(available-QSize(30,65)));
}

void BusinessContractDialog::buildParty(Party& party,const QString& role,bool person,const QStringList& keys)
{
    party.type=person?"person":"company";party.box=new QGroupBox(role,this);
    auto layout=new QFormLayout(party.box);layout->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);layout->setRowWrapPolicy(QFormLayout::WrapLongRows);
    party.profiles=new QComboBox(party.box);party.profiles->setObjectName("subject_"+party.prefix);layout->addRow("已存主体",party.profiles);
    for(const auto& key:keys){
        if(key=="holder"){
            party.accounts=new QComboBox(party.box);party.accounts->setObjectName("accounts_"+party.prefix);layout->addRow("已存账户",party.accounts);
            connect(party.accounts,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this,&party](){readAccount(party,true);});
        }
        auto edit=new QLineEdit(party.box);edit->setMaxLength(500);edit->setObjectName(party.prefix+"_"+key);
        party.fields.insert(key,edit);layout->addRow(fieldLabel(key,person),edit);
        if(key=="id"){
            auto other=new QCheckBox("已核对，使用其他证件格式",party.box);
            other->setObjectName(party.prefix+"_otherId");other->hide();layout->addRow(other);
            party.otherId=other;
            connect(edit,&QLineEdit::textChanged,other,[other](){other->setChecked(false);other->hide();});
        }
    }
    connect(party.profiles,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this,&party](){loadParty(party,true);});
}
QString BusinessContractDialog::clientId() const {return m_clients->currentData().toString();}
void BusinessContractDialog::loadParties(Party* only)
{
    QSettings data;data.sync();m_newClient->setVisible(clientId().isEmpty());
    for(auto p:{&m_a,&m_b}){
        if(only && p!=only)continue;
        QSignalBlocker block(p->profiles);p->profiles->clear();p->profiles->addItem("新主体",QString());
        if(!clientId().isEmpty())for(const auto& id:groups(data,clientPath(clientId())+"subjects")){
            const auto path=partyPath(clientId(),id);
            if(data.value(path+"type").toString()!=p->type)continue;
            const auto number=data.value(path+"id").toString();
            const QString suffix=number.isEmpty()?id.right(4):number.right(4);
            p->profiles->addItem(data.value(path+"name").toString()+" · "+suffix,id);
        }
        p->profiles->setCurrentIndex(p->profiles->count()==2 && m_a.type!=m_b.type?1:0);
        loadParty(*p,true);
    }
}
void BusinessContractDialog::refreshChoices()
{
    QSettings data;data.sync();
    for(const auto& id:groups(data,"businessContracts/clients"))
        if(m_clients->findData(id)<0)m_clients->addItem(data.value(clientPath(id)+"name").toString()+" · "+id.right(4),id);
    if(clientId().isEmpty())return;
    for(auto p:{&m_a,&m_b}){
        for(const auto& id:groups(data,clientPath(clientId())+"subjects")){
            const auto path=partyPath(clientId(),id);
            if(data.value(path+"type").toString()!=p->type)continue;
            const QString doc=data.value(path+"id").toString();
            const QString label=data.value(path+"name").toString()+" · "+(doc.isEmpty()?id:doc).right(4);
            const int index=p->profiles->findData(id);
            if(index<0)p->profiles->addItem(label,id);else p->profiles->setItemText(index,label);
        }
        if(p->selected.isEmpty())continue;
        if(p->accounts){
            const auto path=partyPath(clientId(),p->selected)+"accounts/";
            for(const auto& id:groups(data,path))if(p->accounts->findData(id)<0){
                const auto account=path+id+"/";
                p->accounts->addItem(data.value(account+"bank").toString()+" · "+data.value(account+"account").toString().right(4),id);
            }
        }
        loadParty(*p,false);
    }
}
void BusinessContractDialog::loadParty(Party& p,bool overwrite)
{
    if(overwrite){
        p.otherId->setChecked(false);p.otherId->hide();
        m_open->hide();m_blank->hide();
    }
    QSettings data;data.sync();p.selected=p.profiles->currentData().toString();
    const auto path=partyPath(clientId(),p.selected);
    for(auto i=p.fields.begin();i!=p.fields.end();++i){
        if(isAccount(i.key()))continue;
        if(overwrite || !i.value()->isModified())i.value()->setText(p.selected.isEmpty()?QString():data.value(path+i.key()).toString());
    }
    if(overwrite)loadAccounts(p);else readAccount(p,false);
}
void BusinessContractDialog::loadAccounts(Party& p)
{
    if(!p.accounts)return;
    QSettings data;const auto path=partyPath(clientId(),p.selected)+"accounts/";
    QSignalBlocker block(p.accounts);p.accounts->clear();p.accounts->addItem("新增账户",QString());
    if(!p.selected.isEmpty())for(const auto& id:groups(data,path)){
        const auto a=path+id+"/";p.accounts->addItem(data.value(a+"bank").toString()+" · "+data.value(a+"account").toString().right(4),id);
    }
    p.accounts->setCurrentIndex(p.accounts->count()==2?1:0);readAccount(p,true);
}
void BusinessContractDialog::readAccount(Party& p,bool overwrite)
{
    if(!p.accounts)return;
    QSettings data;data.sync();p.accountId=p.accounts->currentData().toString();
    const auto path=partyPath(clientId(),p.selected)+"accounts/"+p.accountId+"/";
    for(const auto& k:accountKeys()){
        auto field=p.fields.value(k);if(!field)continue;
        if(overwrite || !field->isModified())field->setText(p.accountId.isEmpty()?QString():data.value(path+k).toString());
    }
}
void BusinessContractDialog::confirmProfiles()
{
    QSettings data;data.sync();
    auto client=clientId();
    if(client.isEmpty()){
        client=uid();const auto name=m_newClient->text().trimmed();data.setValue(clientPath(client)+"name",name);
        QSignalBlocker block(m_clients);m_clients->addItem(name,client);m_clients->setCurrentIndex(m_clients->count()-1);
        m_newClient->hide();
    }
    for(auto p:{&m_a,&m_b}){
        const auto name=p->fields["name"]->text().trimmed();if(name.isEmpty())continue;
        const bool fresh=p->selected.isEmpty();
        if(fresh)p->selected=uid();
        const auto prefix=partyPath(client,p->selected);data.setValue(prefix+"type",p->type);
        const bool newAccount=p->accountId.isEmpty();
        for(auto i=p->fields.begin();i!=p->fields.end();++i){
            QString path=prefix;const QString v=i.value()->text().trimmed();
            if(isAccount(i.key())){
                if(newAccount && v.isEmpty())continue;
                if(!newAccount && !i.value()->isModified())continue;
                if(p->accountId.isEmpty())p->accountId=uid();
                path+="accounts/"+p->accountId+"/";
            }else if(!fresh && !i.value()->isModified())continue;
            data.setValue(path+i.key(),v);i.value()->setModified(false);
        }
        if(fresh){QSignalBlocker block(p->profiles);p->profiles->addItem(name+" · "+p->selected.right(4),p->selected);p->profiles->setCurrentIndex(p->profiles->count()-1);}
        if(p->accounts && newAccount && !p->accountId.isEmpty()){
            QSignalBlocker block(p->accounts);p->accounts->addItem(p->fields["bank"]->text()+" · "+p->fields["account"]->text().right(4),p->accountId);p->accounts->setCurrentIndex(p->accounts->count()-1);
        }
    }
    data.sync();m_scope->setProperty("contractClientId",client);
    m_originalClient=client;
    m_status->setText(data.status()==QSettings::NoError?QString():"本机主体资料写入失败，请检查用户目录权限。");
}
bool BusinessContractDialog::eventFilter(QObject* watched,QEvent* e)
{
    if(e->type()==QEvent::FocusIn){
        if(auto info=qobject_cast<QToolButton*>(watched))QToolTip::showText(info->mapToGlobal(QPoint(0,info->height())),info->toolTip(),info);
    }
    return QDialog::eventFilter(watched,e);
}
bool BusinessContractDialog::event(QEvent* e)
{
    if(m_ready && e->type()==QEvent::WindowActivate){
        refreshChoices();
    }
    return QDialog::event(e);
}
QString BusinessContractDialog::UpperMoney(double amount)
{
    if(!std::isfinite(amount) || amount<0 || amount>=1e15)return {};
    const qint64 cents=qRound64(amount*100);qint64 yuan=cents/100;
    const QString digits="零壹贰叁肆伍陆柒捌玖";const QStringList unit={"","拾","佰","仟"},group={"","万","亿","兆"};
    QVector<int> chunks;while(yuan){chunks.prepend(int(yuan%10000));yuan/=10000;}
    QString text;bool missing=false;
    for(int i=0;i<chunks.size();++i){
        const int value=chunks[i];if(!value){missing=true;continue;}
        if(!text.isEmpty() && (missing || value<1000))text+=digits[0];
        bool gap=false;QString part;
        for(int pos=3,div=1000;pos>=0;--pos,div/=10){
            const int digit=value/div%10;
            if(!digit){if(!part.isEmpty())gap=true;continue;}
            if(gap)part+=digits[0];gap=false;part+=digits[digit];part+=unit[pos];
        }
        text+=part+group[chunks.size()-i-1];missing=false;
    }
    if(text.isEmpty())text=digits[0];text+="圆";
    const int jiao=cents/10%10,fen=cents%10;
    if(!jiao && !fen)return text+"整";
    if(jiao)text+=digits.mid(jiao,1)+"角";else if(cents>=100 && fen)text+=digits[0];
    if(fen)text+=digits.mid(fen,1)+"分";return text;
}

void BusinessContractDialog::buildTerms(QFormLayout* layout)
{
    const auto tokens=m_schema.value("tokens").toObject();
    QStringList keys;
    for(const auto& field:m_template.Fields()){
        QString key=tokens.value(field.id).toString();
        if(key.startsWith("a.") || key.startsWith("b.") || key.startsWith("upper."))continue;
        key=key.section('.',0,0);
        if(!keys.contains(key)){keys<<key;m_labels[key]=field.label;}
    }
    const QStringList derived={"blank","leaseEnd","total","annualFee","balanceRate","pre","guarantee","balance","signature","lenderTitle","idTitle","addressTitle","effective","signing","lenderSeal","prefix","item","unit","one","costClause","depositClause","trialEnd","birth"};
    for(const auto& k:derived)keys.removeAll(k);
    if(m_schemaKey=="zfht"){keys<<"leaseMonths"<<"invoice"<<"depositEnabled"<<"deposit";}
    if(m_schemaKey=="zcht")keys.insert(keys.indexOf("deposit"),"depositEnabled");
    if(m_schemaKey=="xsht"){keys.insert(keys.indexOf("preDays"),"preEnabled");keys.insert(keys.indexOf("guaranteeRate"),"guaranteeEnabled");}
    keys.removeAll("signed");keys<<"today"<<"signed";
    const QStringList dates={"start","end","fixedStart","fixedEnd","openStart","taskStart","taskEnd","signed","trialStart","rentMonth"};
    for(const auto& key:keys){
        QWidget* w=nullptr;QString label=termLabel(key);if(label.isEmpty())label=m_labels.value(key,key);
        if(key=="landlordCosts" || key=="tenantCosts"){
            auto choices=new QWidget(this);auto grid=new QGridLayout(choices);grid->setContentsMargins(0,0,0,0);
            choices->setProperty("expenseChoices",true);
            int i=0;
            for(const QString name:QStringList{"水费","电费","燃气费","有线电视费","网费","物业费"}){
                auto box=new QCheckBox(name,choices);box->setObjectName(key+name);grid->addWidget(box,i/3,i%3);++i;
                connect(box,&QCheckBox::toggled,this,[this,key,name](bool checked){
                    if(!checked)return;
                    const QString other=key=="landlordCosts"?"tenantCosts":"landlordCosts";
                    if(auto opposite=findChild<QCheckBox*>(other+name))opposite->setChecked(false);
                });
            }
            w=choices;
        }else if(dates.contains(key)){
            auto date=new QDateEdit(QDate::currentDate(),this);date->setDisplayFormat(key=="rentMonth"?"yyyy-MM":"yyyy-MM-dd");date->setCalendarPopup(true);w=date;
        }else if(key.endsWith("Enabled") || key=="today"){
            auto box=new QCheckBox(this);box->setChecked(key=="today");w=box;
            connect(box,&QCheckBox::toggled,this,[this](){updateTerms();});
        }else if(key=="invoice" && m_schemaKey=="kpjdht" && m_result.value("chooseInvoice").toBool()){
            auto combo=new QComboBox(this);
            for(const QString& name:QStringList{"普通发票","增值税专用发票"})combo->addItem(name,name);
            combo->setToolTip("本次测算已确定税率，请按双方约定选择发票种类。");w=combo;
        }else if(key=="term" || key=="hours" || key=="freight"){
            auto combo=new QComboBox(this);QStringList items;
            if(key=="term")items=QStringList{"固定期限","无固定期限","以完成一定工作任务为期限"};
            else if(key=="hours")items=QStringList{"标准工时","不定时工作","综合计算工时"};
            else items=QStringList{"甲方","乙方"};
            for(int i=0;i<items.size();++i)combo->addItem(items[i],key=="freight"?items[i]:QString::number(i+1));
            w=combo;connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){updateTerms();});
        }else{
            auto edit=new QLineEdit(this);edit->setMaxLength(1500);w=edit;
            if(m_result.contains(key)){edit->setText(m_result.value(key).toString());edit->setReadOnly(key!="leaseMonths");}
        }
        w->setObjectName("term_"+key);m_terms.insert(key,w);
        const QString tip=m_schema.value("notes").toObject().value(key).toString();
        if(!tip.isEmpty()){
            auto info=new QToolButton(this);info->setText(label+" ⓘ");info->setAutoRaise(true);info->setToolTip(tip);info->setAccessibleDescription(tip);
            info->setFocusPolicy(Qt::StrongFocus);info->installEventFilter(this);
            connect(info,&QToolButton::clicked,this,[info,tip](){QToolTip::showText(info->mapToGlobal(QPoint(0,info->height())),tip,info);});
            layout->addRow(info,w);
        }else layout->addRow(label,w);
    }
}
void BusinessContractDialog::updateTerms()
{
    if(!m_ready)return;
    const auto on=[this](const QString& k){return widgetValue(m_terms.value(k))=="1";};
    auto enable=[this](const QString& k,bool active){if(auto w=m_terms.value(k))w->setEnabled(active);};
    enable("signed",!on("today"));
    for(const QString k:{"preDays","preRate"})enable(k,on("preEnabled"));
    for(const QString k:{"guaranteeDays","guaranteeRate"})enable(k,on("guaranteeEnabled"));enable("deposit",on("depositEnabled"));
    const int term=widgetValue(m_terms.value("term")).toInt();
    for(const QString k:{"fixedStart","fixedEnd"})enable(k,term==1);
    enable("openStart",term==2);for(const QString k:{"task","taskStart","taskEnd"})enable(k,term==3);
}

void BusinessContractDialog::locate(QWidget* field) const
{
    if(!field || !field->isEnabled())return;
    field->setFocus(Qt::OtherFocusReason);
    if(auto edit=qobject_cast<QLineEdit*>(field))edit->selectAll();
    if(m_scroll->widget()->isAncestorOf(field))m_scroll->ensureWidgetVisible(field,8,24);
}

bool BusinessContractDialog::checkIdentifiers(QString& error) const
{
    // These are common input shapes, not identity checks. Uncommon documents
    // can be confirmed for this party and this value only.
    static const QRegularExpression identity("^(?:[0-9]{15}|[0-9]{17}[0-9Xx])$");
    static const QRegularExpression tax("^[A-Za-z0-9]{15}(?:[A-Za-z0-9]{2,3}|[A-Za-z0-9]{5})?$");
    for(auto p:{&m_a,&m_b}){
        auto field=p->fields.value("id");
        const auto id=field->text().trimmed();
        if(id.isEmpty() || p->fields.value("name")->text().trimmed().isEmpty() || p->otherId->isChecked())continue;
        const bool person=p->type=="person";
        if(person && identity.match(id).hasMatch()){
            auto date=id.size()==18?id.mid(6,8):"19"+id.mid(6,6);
            if(QDate::fromString(date,"yyyyMMdd").isValid())continue;
        }
        if(!person && tax.match(id).hasMatch())continue;
        p->otherId->show();
        const auto title=p->box->title();
        const auto label=fieldLabel("id",person);
        error=QString("请核对%1的%2。若使用其他证件格式，请在号码下方勾选确认。").arg(title,label);
        locate(field);
        return false;
    }
    return true;
}

QMap<QString,QString> BusinessContractDialog::values(QString& error) const
{
    error.clear();QMap<QString,QString> d;
    if(clientId().isEmpty() && m_newClient->text().trimmed().isEmpty()){
        error="请选择客户或填写新客户名称。";locate(m_newClient);return {};
    }
    for(auto p:{&m_a,&m_b})for(auto i=p->fields.begin();i!=p->fields.end();++i)d[p->prefix+"."+i.key()]=i.value()->text().trimmed();
    for(auto p:{&m_a,&m_b})if(d[p->prefix+".name"].isEmpty()){
        error=QString("请填写%1的%2。").arg(p->box->title(),fieldLabel("name",p->type=="person"));
        locate(p->fields.value("name"));return {};
    }
    if(!checkIdentifiers(error))return {};
    for(auto i=m_terms.begin();i!=m_terms.end();++i)if(i.value()->isEnabled())d[i.key()]=widgetValue(i.value());
    if(d["today"]=="1")d["signed"]=QDate::currentDate().toString(Qt::ISODate);
    auto date=[&](const QString& key){return QDate::fromString(d.value(key),Qt::ISODate);};
    auto number=[&](const QString& key){
        const QString s=d.value(key);if(s.isEmpty())return 0.0;
        bool ok=false;double v=s.toDouble(&ok);
        if(!ok || !std::isfinite(v) || v<0 || v>=1e15){
            error=QString("请核对“%1”的数值。").arg(m_labels.value(key,termLabel(key)));
            locate(m_terms.value(key));return 0.0;
        }
        return ok?v:0.0;
    };
    for(const QString& pair:QStringList{"start:end","fixedStart:fixedEnd","taskStart:taskEnd"}){
        const auto end=pair.section(':',1,1);
        const auto a=date(pair.section(':',0,0)),b=date(end);
        if(a.isValid() && b.isValid() && b<a){
            error="结束日期应在起始日期当天或之后。";locate(m_terms.value(end));return {};
        }
    }
    const QStringList quantities={"trial","wage","trialWage","fee","notice","handover","days","penalty","principal","misuse","rate",
        "cycle","advance","lateRate","lateDays","lenderLate","quantity","price","preDays","preRate","acceptPayDays","guaranteeRate",
        "guaranteeDays","deliveryDays","inspectDays","resolveDays","warranty","responseHours","solutionDays","deliveryRate",
        "deliveryLate","rent","deposit","area","usable","propertyFee","breachRate"};
    for(const QString& key:quantities)if(d.contains(key)){
        number(key);if(!error.isEmpty())return {};
    }
    d["signature"]=QString();
    if(m_schemaKey=="ldht"){
        const double months=number("trial");
        if(months==0){d.remove("trialStart");d.remove("trialEnd");}
        else {
            const QDate start=date("trialStart");
            const int remainingMonths=(9999-start.year())*12+13-start.month();
            if(months!=std::floor(months) || months>remainingMonths){
                error="请填写有效的试用期整月数，无试用期可填 0。";locate(m_terms.value("trial"));return {};
            }
            if(d["term"]=="3"){
                error="已选择以完成任务为期限，请将试用期填为 0 或调整合同类型。";locate(m_terms.value("trial"));return {};
            }
            const auto begin=d["term"]=="1"?date("fixedStart"):date("openStart");
            if(start<begin){
                error="试用期起始日期不能早于合同起始日期。";locate(m_terms.value("trialStart"));return {};
            }
            const auto end=start.addMonths(int(months)).addDays(-1);
            if(end.toString(Qt::ISODate).isEmpty() || (d["term"]=="1" && end>date("fixedEnd"))){
                error="试用期超出合同期限，请核对试用期月数和起始日期。";locate(m_terms.value("trial"));return {};
            }
            d["trialEnd"]=end.toString(Qt::ISODate);
        }
        if(!m_b.otherId->isChecked() && d["b.id"].size()==18){
            const auto b=QDate::fromString(d["b.id"].mid(6,8),"yyyyMMdd");if(b.isValid())d["birth"]=b.toString("yyyy年M月");
        }
    }else if(m_schemaKey=="jkht"){
        bool person=m_mode->currentIndex()==0;d["lenderTitle"]=person?"姓名":"公司名称";d["idTitle"]=person?"身份证号":"公司税号";
        d["addressTitle"]=person?"联系":"公司";d["effective"]=person?"甲方签字、乙方":"甲乙双方";
        d["signing"]=person?"签字":"公司盖章";d["signature"]=person?"":"法定代表人签字：";d["lenderSeal"]=person?QString():d["a.name"];d["prefix"]=person?"个人与公司":"";
    }else if(m_schemaKey=="xsht"){
        const double total=std::round(number("quantity")*number("price")*100)/100;
        const double pre=number("preRate"),guarantee=number("guaranteeRate");
        if(pre+guarantee>100)error="预付款与质保金比例合计不能超过 100%。";
        d["total"]=decimal(total);d["balanceRate"]=decimal(100-pre-guarantee);
        if(d["preEnabled"]=="1")d["pre"]=decimal(total*pre/100);
        if(d["guaranteeEnabled"]=="1")d["guarantee"]=decimal(total*guarantee/100);
        d["balance"]=decimal(total-number("pre")-number("guarantee"));
    }else if(m_schemaKey=="kpjdht"){
        d["total"]=decimal(number("gross")*(1+number("uplift")/100));
    }else if(m_schemaKey=="singlesj"){
        d["item"]=m_kind=="house-receipt"?"租房租金":"租车租金";d["rentMonth"]=date("rentMonth").toString("yyyy年M月租金");
    }else if(m_schemaKey=="zfht" || m_schemaKey=="zcht"){
        const double months=number("leaseMonths");
        if(months<1 || months>std::numeric_limits<int>::max() || months!=std::floor(months))error="请填写整月租赁期限。";
        else {
            d["leaseEnd"]=date("start").addMonths(int(months)).addDays(-1).toString(Qt::ISODate);
            if(d["leaseEnd"].isEmpty())error="租赁期限超出可填写的日期范围。";
        }
        if(!error.isEmpty()){locate(m_terms.value("leaseMonths"));return {};}
        if(d["depositEnabled"]=="1" && number("deposit")<=0){
            error="已勾选收取押金，请填写具体押金金额。";locate(m_terms.value("deposit"));return {};
        }
        if(m_schemaKey=="zfht"){
            const bool landlord=d["landlordCosts"].contains("物业费");
            if(landlord || d["tenantCosts"].contains("物业费")){
                const auto who=landlord?"出租方":"承租方";
                if(number("area")<=0){
                    error=QString("已选%1承担物业费，请填写大于 0 的建筑面积。").arg(who);
                    locate(m_terms.value("area"));return {};
                }
                if(d["propertyFee"].isEmpty()){
                    error=QString("已选%1承担物业费，请填写物业费单价。免收时请填 0。").arg(who);
                    locate(m_terms.value("propertyFee"));return {};
                }
            }
        }
        d["total"]=decimal(number("rent")*months);d["annualFee"]=decimal(number("area")*number("propertyFee")*12);
        if(m_schemaKey=="zfht" && !d["invoice"].isEmpty())d["costClause"]=QString("双方约定的租金凭据为：%1。").arg(d["invoice"]);
        if(d["depositEnabled"]=="1")d["depositClause"]=QString("另收取押金人民币 %1 元。").arg(decimal(number("deposit")));
        else if(m_schemaKey=="zcht")d["deposit"]="0";
    }
    for(auto p:{&m_a,&m_b})if(d[p->prefix+".holder"].isEmpty() && !d[p->prefix+".account"].isEmpty())d[p->prefix+".holder"]=d[p->prefix+".name"];
    QMap<QString,QString> mapped;const auto tokens=m_schema.value("tokens").toObject();
    for(const auto& field:m_template.Fields()){
        const auto key=tokens.value(field.id).toString();
        if(key.isEmpty()){error="业务表单与合同模板版本不匹配。";return {};}
        QString value=d.value(key);
        if(key.startsWith("upper.")){
            const auto input=key.mid(6);
            if(!d.value(input).isEmpty())value=UpperMoney(number(input));
        }else if(key.endsWith(".year") || key.endsWith(".month") || key.endsWith(".day")){
            const auto dt=date(key.section('.',0,0));if(dt.isValid())value=QString::number(key.endsWith(".year")?dt.year():key.endsWith(".month")?dt.month():dt.day());
        }
        mapped[field.id]=value;
    }
    return mapped;
}
bool BusinessContractDialog::WriteDocument(const QString& destination,QString& error)
{
    m_open->hide();m_blank->hide();
    if(!m_current()){error="当前客户、权限或测算结果已变化，请重新测算后再生成。";return false;}
    const auto mapped=values(error);if(!error.isEmpty())return false;
    QByteArray bytes;QStringList paragraphs;
    if(!m_template.Fill(mapped,bytes,paragraphs,error)){
        QByteArray blank;QString ignored;
        if(blankDocument(blank,ignored)){
            m_blank->show();
            error+=" 可另存空白模板后手动填写。";
        }
        return false;
    }
    if(!m_template.Save(bytes,destination,m_library,error))return false;
    confirmProfiles();return true;
}

bool BusinessContractDialog::blankDocument(QByteArray& bytes,QString& error) const
{
    if(!m_current()){error="当前客户、权限或测算结果已变化，请重新打开。";return false;}
    if(!m_template.SourceCurrent()){error="原模板已变化，请重新打开并核对。";return false;}
    QMap<QString,QString> empty;
    for(const auto& field:m_template.Fields())empty.insert(field.id,QString());
    QStringList paragraphs;
    return m_template.Fill(empty,bytes,paragraphs,error);
}

void BusinessContractDialog::saveBlank()
{
    QString error;QByteArray bytes;
    if(!blankDocument(bytes,error)){m_blank->hide();m_status->setText(error);return;}
    QString path=QFileDialog::getSaveFileName(this,"另存空白模板",windowTitle()+"（空白）.docx","Word 文档 (*.docx)");
    if(path.isEmpty())return;
    if(!path.endsWith(".docx",Qt::CaseInsensitive))path+=".docx";
    if(!m_current()){m_blank->hide();m_status->setText("当前客户、权限或测算结果已变化，请重新打开。");return;}
    if(!m_template.Save(bytes,path,m_library,error)){
        if(!m_template.SourceCurrent())m_blank->hide();
        m_status->setText(error);return;
    }
    m_blank->hide();m_status->clear();offerOpen(path);
}

void BusinessContractDialog::offerOpen(const QString& path)
{
    m_savedPath=path;
    m_open->show();
}
