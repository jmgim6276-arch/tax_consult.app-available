#pragma once

#include "bonusplanningstate.h"
#include "sourcehovertext.h"
#include "minimumwagedialog.h"
#include "smarttaxengine.h"
#include "dialogs/socialcontributiondialog.h"
#include "dialogs/deductionitemsdialog.h"
#include <QComboBox>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QPushButton>
#include <QRadioButton>
#include <QRegularExpression>
#include <QScrollBar>
#include <QScrollArea>
#include <QSignalBlocker>
#include <QTextBrowser>
#include <QTextDocument>
#include <QThread>
#include <QTimer>
#include <QToolButton>
#include <QVariantMap>
#include <QVBoxLayout>
#include <functional>

class BonusPlanningTask : public QThread
{
public:
    explicit BonusPlanningTask(const SmartTaxRequest& input,QObject* parent):QThread(parent),request(input) {}
    SmartTaxRequest request;
    SmartTaxResult result;
protected:
    void run() override {result=SmartTaxEngine::Calculate(request);}
};

// A private surface: dialogs and fixed deductions never change the annual page.
class BonusPlanningPanel : public QWidget
{
public:
    std::function<bool()> allowed;
    std::function<void()> invalidated;
    std::function<void(const SmartTaxResult&)> completed;
    std::function<void(const QString&)> articleRequested;

    explicit BonusPlanningPanel(BonusPlanningState& state,SmartTaxRequest::Unit unit,QWidget* parent=nullptr,
                                QPushButton* calculate=nullptr,QScrollArea* formScroll=nullptr)
        :QWidget(parent),m_state(state),m_unit(unit),m_formScroll(formScroll)
    {
        setObjectName("bonusPlanningPanel");
        setStyleSheet(QStringLiteral("QWidget#bonusPlanningPanel{background:#FFFFFF;color:#163A5F;}"
            "QWidget#bonusFieldsHost,QWidget#smartTaxInputForm{background:#FFFFFF;}"
            "QLabel{color:#163A5F;font-size:14px;}QLabel#bonusHeading{color:#164B82;font-size:17px;font-weight:700;}"
            "QLabel#bonusIntro{color:#1768B3;font-size:14px;}QLabel#bonusNotice{color:#526D88;font-size:12px;}"
            "QLineEdit,QComboBox{background:#FFFFFF;color:#163A5F;border:1px solid #C7D9EE;border-radius:3px;"
            "min-height:27px;padding:0 6px;font-size:14px;}QLineEdit:focus,QComboBox:focus{border:2px solid #1768B3;padding:0 5px;}"
            "QLineEdit:read-only{background:#EDF4FB;}QRadioButton{color:#163A5F;font-size:13px;spacing:4px;}"
            "QPushButton{min-height:30px;border:1px solid #C7D9EE;border-radius:4px;padding:0 18px;color:#1768B3;background:#EEF5FC;}"
            "QPushButton#bonusCalculate,QPushButton#primaryButton{background:#1768B3;color:#FFFFFF;border-color:#1768B3;}"
            "QPushButton:disabled{background:#E1E5EA;color:#596572;}QPushButton:focus{border:2px solid #1768B3;}"
            "QPushButton:hover{border-color:#1768B3;}QToolButton{background:transparent;border:0;padding:0;}"
            "QToolButton:focus{border:1px solid #1768B3;}"
            "QTextBrowser#bonusResult,QTextBrowser#smartTaxResult{background:#F6FAFF;color:#163A5F;border:1px solid #8EC1EF;padding:4px;}"
            "QLabel#bonusError{color:#B4233F;font-size:12px;}"));
        auto layout=new QVBoxLayout(this);layout->setContentsMargins(12,6,12,6);layout->setSpacing(4);
        auto heading=Text(QStringLiteral("月工资固定，需在年度某个月内发放年终奖，相应年终奖方案设计"),"bonusHeading");
        heading->setAlignment(Qt::AlignHCenter);layout->addWidget(heading);
        auto intro=Text(QStringLiteral("输入月工资以及准备发放的年终奖金额，设计年终奖发放方案"),"bonusIntro");
        intro->setAlignment(Qt::AlignHCenter);layout->addWidget(intro);
        auto notice=Text(QStringLiteral("此测算仅考虑个人每月承担金额不变的情况；未发年终奖时可填“1元”试算。"),"bonusNotice");
        notice->setAlignment(Qt::AlignHCenter);layout->addWidget(notice);
        auto fieldsHost=new QWidget(this);auto fieldsLayout=new QVBoxLayout(fieldsHost);
        m_fieldsHost=fieldsHost;
        fieldsHost->setObjectName(formScroll?"smartTaxInputForm":"bonusFieldsHost");fieldsLayout->setAlignment(Qt::AlignTop);
        fieldsLayout->setContentsMargins(0,0,0,0);fieldsLayout->setSpacing(4);
        auto floorHost=new QWidget(this);auto floors=new QHBoxLayout(floorHost);
        floorHost->setObjectName("smartTaxField_salaryFloor");
        floors->setContentsMargins(0,0,0,0);floors->setSpacing(8);
        floors->addWidget(Text(QStringLiteral("最低月工资发放模式"),"bonusFloorLabel"));
        m_mode=new QComboBox(floorHost);m_mode->setObjectName("smartTaxInput_salaryFloor");
        const QStringList modes={QStringLiteral("个人社保公积金合计"),QStringLiteral("所在地区最低工资"),QStringLiteral("自定义下限")};
        for(int i=0;i<3;++i)m_mode->addItem(modes[i],i);m_mode->hide();m_inputs["salaryFloor"]=m_mode;
        m_minimum=new QLineEdit(floorHost);m_minimum->setObjectName("smartTaxInput_minimumSalary");
        m_minimum->setAccessibleName(QStringLiteral("最低月工资"));
        m_minimum->setText("0");m_minimum->hide();m_inputs["minimumSalary"]=m_minimum;
        const QStringList titles={QStringLiteral("只发员工个人承担的社保＋公积金"),QStringLiteral("当地要求的最低工资（待选择）"),QStringLiteral("自定义")};
        for(int i=0;i<3;++i) {
            m_radios[i]=new QRadioButton(titles[i],floorHost);m_radios[i]->setObjectName("bonusSalaryFloor_"+QString::number(i));
            floors->addWidget(m_radios[i]);
            connect(m_radios[i],&QRadioButton::clicked,this,[this,i](){SelectMode(i);});
            if(i==1) {m_minimumAction=Action("bonusMinimumWageEdit",QStringLiteral("选择最低工资地区"));floors->addWidget(m_minimumAction);
                connect(m_minimumAction,&QToolButton::clicked,this,[this](){OpenMinimum();});}
        }
        auto customHost=new QWidget(floorHost);customHost->setObjectName("smartTaxField_minimumSalary");
        auto customLayout=new QHBoxLayout(customHost);customLayout->setContentsMargins(0,0,0,0);customLayout->setSpacing(8);
        m_custom=new QLineEdit(customHost);m_custom->setObjectName("bonusCustomMinimum");m_custom->setFixedWidth(90);
        m_custom->setAccessibleName(QStringLiteral("自定义最低月工资"));customLayout->addWidget(m_custom);
        m_customUnit=Text(UnitName(),"bonusCustomUnit");customLayout->addWidget(m_customUnit);floors->addWidget(customHost);floors->addStretch();
        connect(m_custom,&QLineEdit::textChanged,this,[this](){if(m_mode->currentIndex()==2){SyncMinimum();Invalidate();}});
        connect(m_mode,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){SyncMode();Invalidate();});
        fieldsLayout->addWidget(floorHost);
        auto rows=new QVBoxLayout;rows->setContentsMargins(0,0,0,0);rows->setSpacing(3);
        const QStringList ids={"salary","months","bonus","social","fund","special"};
        const QStringList labels={QStringLiteral("税前月工资"),QStringLiteral("工资一年发放总月份数"),QStringLiteral("年终奖发放金额"),
            QStringLiteral("每月社保个人承担金额"),QStringLiteral("每月公积金个人承担金额"),QStringLiteral("每月专项附加扣除总额")};
        for(int row=0;row<ids.size();++row) {
            auto cell=new QWidget(fieldsHost);cell->setObjectName("smartTaxField_"+ids[row]);
            auto rowLayout=new QHBoxLayout(cell);rowLayout->setContentsMargins(0,0,0,0);rowLayout->setSpacing(6);
            const QString id=ids[row];auto label=Text((id=="salary" || id=="bonus"?QStringLiteral("* "):QString())+labels[row],"bonusLabel_"+id);
            label->setFixedWidth(195);rowLayout->addWidget(label);
            QWidget* input=nullptr;
            if(id=="months") {
                auto combo=new QComboBox(this);for(int month=1;month<=12;++month)combo->addItem(QString::number(month),month);
                combo->setCurrentIndex(11);input=combo;
                connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){Invalidate();});
            } else {
                auto edit=new QLineEdit(this);edit->setMaxLength(32);input=edit;
                connect(edit,&QLineEdit::textChanged,this,[this,id](){
                    if(!m_restoring) {
                        if(id=="social" || id=="fund")m_state.social=SocialContributionRules();
                        if(id=="special")m_state.deductions=DeductionSnapshot();
                    }
                    Invalidate();
                });
                connect(edit,&QLineEdit::returnPressed,this,[this](){Calculate();});
            }
            input->setObjectName("smartTaxInput_"+id);input->setAccessibleName(labels[row]);
            input->setMinimumWidth(100);label->setBuddy(input);m_inputs[id]=input;rowLayout->addWidget(input,1);
            auto suffix=Text(id=="months"?QStringLiteral("月"):UnitName(),"bonusUnit_"+id);
            suffix->setFixedWidth(30);rowLayout->addWidget(suffix);if(id!="months")m_units<<suffix;
            if(id=="social" || id=="special") {
                auto action=Action(id=="social"?"bonusSocialEdit":"bonusDeductionEdit",id=="social"?QStringLiteral("配置社保与公积金"):QStringLiteral("配置专项附加扣除"));
                rowLayout->addWidget(action);
                connect(action,&QToolButton::clicked,this,[this,id](){if(id=="social")OpenSocial();else OpenDeductions();});
            } else {auto slot=new QWidget(this);slot->setFixedWidth(28);rowLayout->addWidget(slot);}
            rows->addWidget(cell);
        }
        fieldsLayout->addLayout(rows);
        if(formScroll) {
            formScroll->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
            formScroll->setWidget(fieldsHost);formScroll->setFixedHeight(fieldsHost->sizeHint().height()+2);
            QTimer::singleShot(0,this,[this](){FitForm();});
            layout->addWidget(formScroll);formScroll->show();
        } else layout->addWidget(fieldsHost);
        auto actions=new QHBoxLayout;actions->addStretch();m_calculate=calculate?calculate:new QPushButton(this);
        m_calculate->setText(QStringLiteral("测 算"));
        if(!calculate)m_calculate->setObjectName("bonusCalculate");
        m_calculate->setFixedWidth(145);actions->addWidget(m_calculate);m_calculate->show();
        actions->addStretch();auto clear=new QPushButton(QStringLiteral("清空结果"),this);clear->setObjectName("bonusClearResult");
        clear->setFixedWidth(145);actions->addWidget(clear);actions->addStretch();layout->addLayout(actions);
        if(!calculate)connect(m_calculate,&QPushButton::clicked,this,[this](){Calculate();});
        connect(clear,&QPushButton::clicked,this,[this](){Invalidate();});
        m_error=Text(QString(),"bonusError");m_error->hide();layout->addWidget(m_error);
        layout->addWidget(Text(QStringLiteral("结果（税后年收入为扣掉社保、公积金、个税后到手的部分）："),"bonusResultLabel"));
        m_result=new QTextBrowser(this);m_result->setObjectName(formScroll?"smartTaxResult":"bonusResult");m_result->setOpenLinks(false);
        m_result->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);m_result->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        m_result->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
        QFont font=m_result->font();font.setPixelSize(14);m_result->setFont(font);m_result->setMinimumHeight(200);
        layout->addWidget(m_result);
        auto links=new QHBoxLayout;links->setSpacing(12);
        const QList<QPair<QString,QString>> articles={{QStringLiteral("年终奖发放5点注意事项"),QStringLiteral("article-1-8")},
            {QStringLiteral("年终奖合并与单独计税的区别"),QStringLiteral("article-1-7")},
            {QStringLiteral("年终奖何时应合并计税？"),QStringLiteral("article-1-7")},
            {QStringLiteral("工资发放波动太大有问题吗？"),QStringLiteral("article-1-13")}};
        for(const auto& article:articles) {
            auto link=new QPushButton(article.first,this);link->setObjectName("bonusArticleLink");link->setProperty("resourceId",article.second);
            link->setStyleSheet(QStringLiteral("QPushButton{background:transparent;border:0;color:#1768B3;font-size:12px;padding:0;min-height:24px;text-decoration:underline;}"
                "QPushButton:disabled{color:#526D88;text-decoration:none;}QPushButton:focus{border:1px solid #1768B3;}"));
            links->addWidget(link);connect(link,&QPushButton::clicked,this,[this,article](){if(articleRequested)articleRequested(article.second);});
        }
        layout->addLayout(links);layout->addStretch();
        SyncMode();Invalidate();
    }

    ~BonusPlanningPanel() override
    {
        if(m_worker) {disconnect(m_worker,nullptr,this,nullptr);m_worker->wait();delete m_worker;}
    }
    QMap<QString,QWidget*> Inputs() const {return m_inputs;}
    SmartTaxResult LastResult() const {return m_lastResult;}
    QVariantMap Draft() const
    {
        QVariantMap draft;draft["_unit"]=int(m_unit);draft["_custom"]=m_custom->text();
        for(auto it=m_inputs.constBegin();it!=m_inputs.constEnd();++it) {
            if(auto combo=qobject_cast<QComboBox*>(it.value()))draft[it.key()]=combo->currentData();
            else draft[it.key()]=qobject_cast<QLineEdit*>(it.value())->text();
        }
        return draft;
    }
    void Restore(const QVariantMap& draft)
    {
        m_restoring=true;
        for(auto it=m_inputs.constBegin();it!=m_inputs.constEnd();++it)if(draft.contains(it.key())) {
            const QSignalBlocker block(it.value());
            if(auto combo=qobject_cast<QComboBox*>(it.value()))combo->setCurrentIndex(combo->findData(draft[it.key()].toInt()));
            else qobject_cast<QLineEdit*>(it.value())->setText(draft[it.key()].toString());
        }
        {const QSignalBlocker block(m_custom);m_custom->setText(draft.value("_custom").toString());}
        SyncMode();m_restoring=false;Invalidate();
    }
    bool SetUnit(SmartTaxRequest::Unit unit)
    {
        if(unit==m_unit)return true;
        QList<QLineEdit*> amounts;
        for(const char* id:{"salary","bonus","social","fund","special"})amounts<<Edit(id);
        amounts<<m_custom;
        for(auto edit:amounts)if(!edit->text().trimmed().isEmpty()) {
            bool ok=false;const double value=edit->text().toDouble(&ok);
            const double cents=value*(m_unit==SmartTaxRequest::Yuan?100:1000000);
            if(!ok || !std::isfinite(cents) || value<0 || std::abs(cents-std::round(cents))>0.0001) {
                Error(QStringLiteral("请先填写精确到分的非负金额，再切换单位。"),edit);return false;
            }
        }
        m_restoring=true;
        for(auto edit:amounts)if(!edit->text().trimmed().isEmpty()) {
            const QSignalBlocker block(edit);edit->setText(QString::number(edit->text().toDouble()*(unit==SmartTaxRequest::Yuan?10000:0.0001),
                'f',unit==SmartTaxRequest::Yuan?2:6));
        }
        m_unit=unit;for(auto suffix:m_units)suffix->setText(UnitName());m_customUnit->setText(UnitName());
        SyncMinimum();m_restoring=false;Invalidate();return true;
    }
    void Invalidate()
    {
        if(m_restoring)return;
        ++m_revision;m_lastResult=SmartTaxResult();m_error->hide();m_result->clear();m_result->setFixedHeight(200);
        m_result->setAccessibleDescription(QStringLiteral("尚未测算，或参数已变更；请点击测算。"));
        if(invalidated)invalidated();
    }
    void Calculate()
    {
        if(m_worker || !Authorized())return;
        Invalidate();SmartTaxRequest request;request.scenarioId="bonus-planning";request.unit=m_unit;
        for(auto it=m_inputs.constBegin();it!=m_inputs.constEnd();++it) {
            if(auto combo=qobject_cast<QComboBox*>(it.value())) {request.values[it.key()]=combo->currentData().toDouble();continue;}
            auto edit=qobject_cast<QLineEdit*>(it.value());bool ok=false;const QString text=edit->text().trimmed();
            const double value=text.isEmpty() && (it.key()=="social" || it.key()=="fund" || it.key()=="special")?0:text.toDouble(&ok);
            if(text.isEmpty() && (it.key()=="social" || it.key()=="fund" || it.key()=="special"))ok=true;
            if(!ok || !std::isfinite(value) || value<0) {Error(QStringLiteral("请为“%1”填写有效的非负金额。").arg(edit->accessibleName()),edit);return;}
            request.values[it.key()]=value;
        }
        QString error;if(!ParametersCurrent(&error)){Error(error);return;}
        const quint64 revision=m_revision;
        m_worker=new BonusPlanningTask(request,this);m_calculate->setEnabled(false);m_calculate->setText(QStringLiteral("测算中…"));
        connect(m_worker,&QThread::finished,this,[this,revision](){
            const SmartTaxResult result=m_worker->result;m_worker->deleteLater();m_worker=nullptr;m_calculate->setEnabled(true);m_calculate->setText(QStringLiteral("测 算"));
            if(revision!=m_revision || !Authorized())return;
            QString error;if(!ParametersCurrent(&error)){Error(error);return;}
            if(!result.ok){Error(result.error,qobject_cast<QLineEdit*>(m_inputs.value(result.errorField)));return;}
            m_lastResult=result;m_result->setHtml(Preview(result.detailHtml));FitResult();
            if(completed)completed(result);
        });
        m_worker->start();
    }

    static QString Preview(QString html)
    {
        html.remove(QRegularExpression(QStringLiteral("<h3[^>]*>.*?</h3>"),QRegularExpression::DotMatchesEverythingOption));
        if (!html.isEmpty()) html += "<p>"+SourceHoverText::definition(QStringLiteral("工资部分应纳税所得额"),QStringLiteral("工资部分应纳税所得额，注意有可能出现负数"))
            +"　"+SourceHoverText::definition(QStringLiteral("年终奖应纳税所得额"),QStringLiteral("年终奖应纳税所得额，不可能为负数"))+"</p>";
        html.replace(QStringLiteral("<div style='background-color:#050f28;color:#F0F0F0;padding:18px;line-height:1.8'>"),
                     QStringLiteral("<div style='color:#163A5F'>"));
        html.remove(QStringLiteral("结果(注意税后年收入是扣掉社保/公积金/个税后到手的部分)："));
        for(const auto& pair:QList<QPair<QString,QString>>{{"#e8e810","#185FAF"},{"#fbf045","#185FAF"},{"#01c5e0","#1768B3"},
            {"#e3dfdc","#17212B"},{"#f4550c","#B44C0A"}})html.replace(pair.first,pair.second,Qt::CaseInsensitive);
        return QStringLiteral("<html><head><style>p{margin:1px 0;}body{color:#163A5F;font-size:14px;}</style></head><body>")+html+QStringLiteral("</body></html>");
    }
protected:
    void resizeEvent(QResizeEvent* event) override {QWidget::resizeEvent(event);QTimer::singleShot(0,this,[this](){FitForm();FitResult();});}
private:
    QLabel* Text(const QString& text,const QString& name)
    {auto label=new QLabel(text,this);label->setObjectName(name);label->setWordWrap(true);return label;}
    QLineEdit* Edit(const QString& id) const {return qobject_cast<QLineEdit*>(m_inputs.value(id));}
    QString UnitName() const {return m_unit==SmartTaxRequest::Yuan?QStringLiteral("元"):QStringLiteral("万元");}
    QToolButton* Action(const QString& name,const QString& title)
    {
        auto button=new QToolButton(this);button->setObjectName(name);button->setAccessibleName(title);button->setToolTip(title);
        QPixmap image(20,20);image.fill(Qt::transparent);QPainter painter(&image);painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(QPen(QColor("#1768B3"),1.5));painter.drawRoundedRect(QRectF(2,5,12,12),1,1);
        painter.drawLine(QPointF(7,13),QPointF(16,4));painter.drawLine(QPointF(14,3),QPointF(18,7));painter.end();
        button->setIcon(QIcon(image));button->setIconSize(QSize(20,20));button->setFixedSize(28,28);return button;
    }
    bool Authorized()
    {if(!allowed || allowed())return true;Error(QStringLiteral("智能算税权限已失效，请重新连接账号。"));return false;}
    void Error(const QString& text,QLineEdit* field=nullptr)
    {m_error->setText(text);m_error->show();if(field)field->setFocus();}
    void SetAmount(const QString& id,double yuan)
    {const QSignalBlocker block(Edit(id));Edit(id)->setText(QString::number(yuan/(m_unit==SmartTaxRequest::Yuan?1:10000),'f',m_unit==SmartTaxRequest::Yuan?2:6));}
    void SyncMinimum()
    {
        const QSignalBlocker block(m_minimum);
        m_minimum->setText(m_mode->currentIndex()==2?(m_custom->text().isEmpty()?QStringLiteral("0"):m_custom->text()):
            QString::number(m_mode->currentIndex()==1?m_state.minimum.yuan/(m_unit==SmartTaxRequest::Yuan?1:10000):0,'f',m_unit==SmartTaxRequest::Yuan?2:6));
    }
    void SyncMode()
    {
        for(int i=0;i<3;++i){const QSignalBlocker block(m_radios[i]);m_radios[i]->setChecked(m_mode->currentIndex()==i);}
        m_radios[1]->setText(m_state.minimum.yuan>0?QStringLiteral("当地要求的最低工资（%1元）").arg(m_state.minimum.yuan,0,'f',0):QStringLiteral("当地要求的最低工资（待选择）"));
        m_minimumAction->setVisible(m_mode->currentIndex()==1);m_custom->setReadOnly(m_mode->currentIndex()!=2);SyncMinimum();
    }
    void SelectMode(int mode)
    {
        if(mode==1 && m_state.minimum.regionId.isEmpty()) {if(!OpenMinimum())SyncMode();return;}
        m_mode->setCurrentIndex(mode);SyncMode();
    }
    bool OpenMinimum()
    {
        if(!Authorized())return false;const quint64 revision=m_revision;
        MinimumWageDialog dialog(m_state.minimum,this);if(dialog.exec()!=QDialog::Accepted)return false;
        if(revision!=m_revision || !Authorized())return false;
        m_state.minimum=dialog.Selection();{const QSignalBlocker block(m_mode);m_mode->setCurrentIndex(1);}
        SyncMode();Invalidate();return true;
    }
    void OpenSocial()
    {
        if(!Authorized())return;const quint64 revision=m_revision;
        SocialContributionDialog dialog(m_state.social,this);if(dialog.exec()!=QDialog::Accepted)return;
        if(revision!=m_revision || !Authorized())return;
        m_state.social=dialog.Selection();const auto amounts=SocialContribution::Calculate(m_state.social,0);
        SetAmount("social",amounts.employeeSocial/100.0);SetAmount("fund",amounts.employeeHousing/100.0);Invalidate();
    }
    void OpenDeductions()
    {
        if(!Authorized())return;const quint64 revision=m_revision;
        DeductionItemsDialog dialog(m_state.deductions,this);if(dialog.exec()!=QDialog::Accepted)return;
        if(revision!=m_revision || !Authorized())return;
        m_state.deductions=dialog.Selection();SetAmount("special",m_state.deductions.result.monthlySpecialCents/100.0);Invalidate();
    }
    bool ParametersCurrent(QString* error)
    {
        if(m_mode->currentIndex()==1 && !MinimumWageCatalog::IsCurrent(m_state.minimum,error))return false;
        if(!m_state.social.regionId.isEmpty() && !SocialContribution::IsCurrent(m_state.social,error))return false;
        if(m_state.deductions.confirmed && !DeductionItems::IsCurrent(m_state.deductions,error))return false;
        return true;
    }
    void FitForm()
    {
        if(!m_formScroll || !m_fieldsHost)return;
        m_fieldsHost->ensurePolished();
        const int height=m_fieldsHost->minimumSizeHint().height()+2;
        if(m_formScroll->height()!=height) {
            m_formScroll->setFixedHeight(height);layout()->invalidate();layout()->activate();
        }
    }
    void FitResult()
    {
        if(!m_lastResult.ok)return;
        m_result->document()->setTextWidth(qMax(1,m_result->viewport()->width()));
        const int height=qMax(200,int(std::ceil(m_result->document()->size().height()))+16);
        if(m_result->height()!=height)m_result->setFixedHeight(height);
        m_result->verticalScrollBar()->setValue(0);m_result->horizontalScrollBar()->setValue(0);
    }
    BonusPlanningState& m_state;
    SmartTaxRequest::Unit m_unit;
    QMap<QString,QWidget*> m_inputs;
    QComboBox* m_mode=nullptr;
    QRadioButton* m_radios[3]={};
    QLineEdit* m_minimum=nullptr;
    QLineEdit* m_custom=nullptr;
    QScrollArea* m_formScroll=nullptr;
    QWidget* m_fieldsHost=nullptr;
    QToolButton* m_minimumAction=nullptr;
    QLabel* m_customUnit=nullptr;
    QList<QLabel*> m_units;
    QPushButton* m_calculate=nullptr;
    QLabel* m_error=nullptr;
    QTextBrowser* m_result=nullptr;
    BonusPlanningTask* m_worker=nullptr;
    SmartTaxResult m_lastResult;
    quint64 m_revision=0;
    bool m_restoring=false;
};
