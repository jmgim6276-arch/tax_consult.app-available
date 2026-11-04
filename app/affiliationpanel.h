#include "contentcatalog.h"
#pragma once

#include "smarttaxengine.h"
#include <QApplication>
#include <QClipboard>
#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QFile>
#include <QFileDialog>
#include <QGridLayout>
#include <QHideEvent>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPointer>
#include <QPushButton>
#include <QSaveFile>
#include <QShowEvent>
#include <QStyle>
#include <QTextDocument>
#include <QThread>
#include <QTimer>
#include <QVBoxLayout>
#include <cmath>
#include <functional>

// Issue 85: a presentation-only page. All arithmetic and validation belong to
// SmartTaxEngine; original rows (including full precision) remain untouched.
class AffiliationCalculation : public QThread
{
public:
    explicit AffiliationCalculation(const SmartTaxRequest& value,QObject* parent)
        :QThread(parent),request(value) {}
    SmartTaxRequest request;
    SmartTaxResult result;
protected:
    void run() override { result=SmartTaxEngine::Calculate(request); }
};

class AffiliationPanel : public QWidget
{
public:
    explicit AffiliationPanel(QWidget* parent=nullptr):QWidget(parent)
    {
        setObjectName("affiliationPanel");
        setStyleSheet(QStringLiteral(
            "QWidget#affiliationPanel{background:#FFFFFF;color:#164B82;}"
            "QLabel{color:#164B82;background:transparent;font-size:14px;border:0;}"
            "QLineEdit,QComboBox{background:#FFFFFF;color:#163A5F;border:1px solid #B8CEE5;"
            "border-radius:3px;padding:2px 6px;min-height:0;font-size:14px;}"
            "QLineEdit:focus,QComboBox:focus{border:1px solid #1F6FEB;}"
            "QLineEdit[readOnly=true]{background:#EDF4FB;color:#164B82;border-color:#D4E3F2;}"
            "QLineEdit[inputError=true],QComboBox[inputError=true]{border:1px solid #B4233F;}"
            "QLineEdit[emphasis=true]{font-weight:700;color:#185FAF;}"
            "QLineEdit[reveal=true]{background:#DDEEFF;}"
            "QPushButton{background:white;color:#1768B3;border:1px solid #B8CEE5;"
            "border-radius:4px;padding:4px 12px;min-height:0;font-size:14px;}"
            "QPushButton:hover{background:#E8F1FF;}QPushButton:focus{border:1px solid #1F6FEB;}"
            "QPushButton#affiliationCalculate{background:#1F6FEB;color:white;border-color:#1F6FEB;}"
            "QPushButton#affiliationCalculate:hover{background:#195FC9;}"
            "QPushButton:disabled{background:#EEF2F6;color:#596572;border-color:#D3DDE7;}"
            "QPushButton[helpLink=true]{border:0;text-decoration:underline;padding:0 8px;}"));
        for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id=="affiliation")m_scenario=scenario;
        auto root=new QVBoxLayout(this);root->setContentsMargins(16,8,16,8);root->setSpacing(8);
        auto title=new QLabel(QStringLiteral("建筑业挂靠算税"),this);
        title->setObjectName("affiliationTitle");title->setAlignment(Qt::AlignCenter);
        title->setStyleSheet("font-size:20px;font-weight:700;color:#164B82;");root->addWidget(title);
        auto description=new QLabel(QStringLiteral("填写合同金额，以及相关其他信息，测算建筑行业挂靠费用"),this);
        description->setAlignment(Qt::AlignCenter);root->addWidget(description);
        auto links=new QHBoxLayout;links->addStretch();
        const QStringList helpTitles={QStringLiteral("场景说明"),QStringLiteral("什么叫“挂靠方”"),QStringLiteral("什么叫“被挂靠方”")};
        for(int i=0;i<helpTitles.size();++i) {
            auto button=new QPushButton(helpTitles[i],this);button->setObjectName("affiliationHelp_"+QString::number(i));
            button->setProperty("helpLink",true);links->addWidget(button);
            connect(button,&QPushButton::clicked,this,[this,i,helpTitles](){OpenHelp(i,helpTitles[i]);});
        }
        links->addStretch();root->addLayout(links);
        for(const auto& field:m_scenario.fields) {
            if(field.kind==SmartTaxField::Choice) {
                auto combo=new QComboBox(this);
                for(int i=0;i<field.options.size();++i)combo->addItem(field.options[i],field.optionValues[i]);
                combo->setCurrentIndex(combo->findData(field.defaultValue));m_fields[field.id]=combo;
                connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){Invalidate();});
            } else {
                auto edit=new QLineEdit(this);edit->setPlaceholderText(field.id=="other"?QStringLiteral("选填，默认0"):QStringLiteral("必填"));
                if(field.hasDefault)edit->setText(QString::number(field.defaultValue,'g',15));
                m_fields[field.id]=edit;
                connect(edit,&QLineEdit::textChanged,this,[this](){Invalidate();});
                connect(edit,&QLineEdit::returnPressed,this,[this](){Calculate();});
            }
            auto input=m_fields[field.id];input->setObjectName("affiliationInput_"+field.id);
            input->setAccessibleName(field.label);input->setMinimumWidth(100);input->setFixedHeight(28);
        }
        auto upper=new QHBoxLayout;upper->setSpacing(24);
        auto left=Grid();auto right=Grid();upper->addLayout(left,1);upper->addLayout(right,1);
        Input(left,0,"gross",QStringLiteral("(1) 合同含税金额"),QStringLiteral("元"));
        Input(left,1,"outputRate",QStringLiteral("(2) 合同税率"),QString());
        Output(left,2,"sales",QStringLiteral("(3) 不含税金额"));
        Output(left,3,"outputVat",QStringLiteral("(4) 销项税额"));
        Input(right,0,"feeRate",QStringLiteral("(5) 挂靠费比例"),QStringLiteral("%"));
        Input(right,1,"burden",QStringLiteral("(6) 增值税税负率"),QStringLiteral("%"));
        Input(right,2,"incomeBurden",QStringLiteral("(7) 所得税税负率"),QStringLiteral("%"));
        root->addLayout(upper);
        auto actions=new QHBoxLayout;actions->addStretch();
        m_calculate=new QPushButton(QStringLiteral("计 算"),this);m_calculate->setObjectName("affiliationCalculate");
        m_calculate->setFixedSize(150,32);actions->addWidget(m_calculate);actions->addSpacing(80);
        auto reset=new QPushButton(QStringLiteral("重 置"),this);reset->setObjectName("affiliationReset");reset->setFixedSize(150,32);
        actions->addWidget(reset);actions->addStretch();root->addLayout(actions);
        connect(m_calculate,&QPushButton::clicked,this,[this](){Calculate();});
        connect(reset,&QPushButton::clicked,this,[this](){Reset();});
        m_status=new QLabel(QStringLiteral("填写合同含税金额后计算，所有金额均为万元。"),this);
        m_status->setObjectName("affiliationStatus");m_status->setWordWrap(true);root->addWidget(m_status);
        auto results=new QHBoxLayout;results->setSpacing(24);
        auto deductions=Grid();auto costs=Grid();results->addLayout(deductions,1);results->addLayout(costs,1);
        Output(deductions,0,"fee",QStringLiteral("(8) 挂靠费"));
        Output(deductions,1,"vat",QStringLiteral("(9) 应交增值税"));
        Output(deductions,2,"surcharge",QStringLiteral("(10) 应交附加税"));
        Output(deductions,3,"incomeTax",QStringLiteral("(11) 应交所得税"));
        Output(deductions,4,"stamp",QStringLiteral("(12) 印花税"));
        Input(deductions,5,"other",QStringLiteral("(13) 应交其他税费（选填）"),QStringLiteral("元"));
        Output(deductions,6,"deduction",QStringLiteral("(14) 被挂靠方合计扣款"),false,true);
        Output(costs,0,"credit",QStringLiteral("(15) 需要的进项税"));
        Output(costs,1,"profit",QStringLiteral("(16) 项目账面利润总额"));
        Output(costs,2,"costExcludingVat",QStringLiteral("(17) 需成本费用发票(不含税)"));
        Output(costs,3,"cost",QStringLiteral("(18) 需成本费用发票(含税)"));
        Output(costs,4,"feeRatio",QStringLiteral("(19) 收取费用与合同含税价比率"),true);
        Output(costs,5,"creditRatio",QStringLiteral("(20) 进项税与合同含税价比率"),true);
        Output(costs,6,"costRatio",QStringLiteral("(21) 含税成本费用与合同含税价比率"),true);
        Output(costs,7,"net",QStringLiteral("(22) 挂靠方要拿回的工程款"));
        Output(costs,8,"providedCost",QStringLiteral("(23) 提供的成本费用发票含税金额"));
        Output(costs,9,"difference",QStringLiteral("(24) 差额"),false,true);
        for(int i=0;i<7;++i)deductions->setRowStretch(i,1);
        for(int i=0;i<10;++i)costs->setRowStretch(i,1);
        root->addLayout(results,1);
        auto footer=new QHBoxLayout;
        auto reduceMotion=new QCheckBox(QStringLiteral("减少动态效果"),this);reduceMotion->setObjectName("affiliationReduceMotion");
        footer->addWidget(reduceMotion);footer->addStretch();
        connect(reduceMotion,&QCheckBox::toggled,this,[this](bool checked){
            m_reduceMotion=checked;
            if(checked&&m_animation){m_animation->stop();for(auto field:m_outputs){field->setProperty("reveal",false);Restyle(field);}setProperty("animationFinished",true);}
        });
        m_copy=new QPushButton(QStringLiteral("复制结果"),this);m_copy->setObjectName("affiliationCopy");footer->addWidget(m_copy);
        m_save=new QPushButton(QStringLiteral("保存测算单"),this);m_save->setObjectName("affiliationSave");footer->addWidget(m_save);
        root->addLayout(footer);m_copy->setEnabled(false);m_save->setEnabled(false);
        connect(m_copy,&QPushButton::clicked,this,[this](){if(!m_html.isEmpty()) {
            QTextDocument document;document.setHtml(m_html);QApplication::clipboard()->setText(document.toPlainText());
        }});
        connect(m_save,&QPushButton::clicked,this,[this](){
            const QString snapshot=m_html;if(snapshot.isEmpty())return;
            const QString path=QFileDialog::getSaveFileName(this,QStringLiteral("保存测算单"),QStringLiteral("建筑业挂靠测算.html"),QStringLiteral("HTML (*.html)"));
            if(path.isEmpty())return;
            QSaveFile file(path);const QByteArray bytes=snapshot.toUtf8();
            if(!file.open(QIODevice::WriteOnly)||file.write(bytes)!=bytes.size()||!file.commit())
                m_status->setText(QStringLiteral("保存失败：")+file.errorString());
        });
        m_animation=new QTimer(this);m_animation->setInterval(45);
        connect(m_animation,&QTimer::timeout,this,[this](){
            for(auto edit:m_outputs){edit->setProperty("reveal",false);Restyle(edit);}
            if(m_animationStep>=m_outputOrder.size()){m_animation->stop();setProperty("animationFinished",true);return;}
            auto edit=m_outputs.value(m_outputOrder[m_animationStep++]);edit->setProperty("reveal",true);Restyle(edit);
        });
        // Keep keyboard order on editable values, then actions; output remains selectable.
        const QStringList order={"gross","outputRate","feeRate","burden","incomeBurden","other"};
        for(int i=1;i<order.size();++i)setTabOrder(m_fields[order[i-1]],m_fields[order[i]]);
        setTabOrder(m_fields["other"],m_calculate);setTabOrder(m_calculate,reset);
    }
    ~AffiliationPanel() override { if(m_worker)m_worker->wait(); }
    std::function<bool()> authorized;
    std::function<QString(const SmartTaxResult&)> renderResult;
    std::function<void(const QString&)> resultChanged;
    QMap<QString,QWidget*> Fields() const { return m_fields; }
    QString ResultHtml() const { return m_html; }
    SmartTaxResult Result() const { return m_result; }
    void SetActive(bool active) {
        if(m_active==active)return;m_active=active;
        if(!active){for(auto dialog:findChildren<QDialog*>("affiliationHelpDialog"))dialog->close();Invalidate();}
    }
    void Invalidate()
    {
        ++m_revision;m_html.clear();m_result=SmartTaxResult();setProperty("animationFinished",false);
        if(m_animation)m_animation->stop();
        for(auto edit:m_outputs){edit->clear();edit->setProperty("reveal",false);Restyle(edit);}
        for(auto field:m_fields){field->setProperty("inputError",false);Restyle(field);}
        if(m_copy)m_copy->setEnabled(false);if(m_save)m_save->setEnabled(false);
        if(m_status){m_status->setText(QStringLiteral("参数已更新，请计算。"));m_status->setStyleSheet(QString());}
        if(resultChanged)resultChanged(QString());
    }
    void Calculate()
    {
        if(!m_active || m_worker)return;
        Invalidate();
        if(authorized&&!authorized()){m_status->setText(QStringLiteral("当前功能未获授权，请先登录并确认权限。"));return;}
        SmartTaxRequest request;request.scenarioId="affiliation";request.unit=SmartTaxRequest::TenThousandYuan;
        for(const auto& field:m_scenario.fields) {
            if(auto combo=qobject_cast<QComboBox*>(m_fields.value(field.id))) {
                if(combo->currentIndex()>=0)request.values[field.id]=combo->currentData().toDouble();
            } else if(auto edit=qobject_cast<QLineEdit*>(m_fields.value(field.id))) {
                if(field.id=="other"&&edit->text().trimmed().isEmpty()){request.values[field.id]=0;continue;}
                bool ok=false;const double value=edit->text().trimmed().toDouble(&ok);
                if(ok)request.values[field.id]=value;
            }
        }
        const quint64 revision=m_revision;
        auto worker=new AffiliationCalculation(request,this);m_worker=worker;
        m_calculate->setEnabled(false);m_status->setText(QStringLiteral("正在计算…"));
        connect(worker,&QThread::finished,this,[this,worker,revision](){
            m_worker=nullptr;m_calculate->setEnabled(true);
            const auto result=worker->result;worker->deleteLater();
            if(revision!=m_revision||!m_active)return;
            if(authorized&&!authorized()){Invalidate();m_status->setText(QStringLiteral("权限已变化，请重新确认后计算。"));return;}
            if(!result.ok) {
                QString error=result.error;
                const QRegularExpression range(QStringLiteral("允许\\s*([0-9.]+)\\s*至\\s*([0-9.]+)\\s*元"));
                const auto match=range.match(error);
                if(match.hasMatch())error.replace(match.captured(0),QStringLiteral("允许 %1 至 %2 万")
                    .arg(match.captured(1).toDouble()/10000.0,0,'f',6)
                    .arg(match.captured(2).toDouble()/10000.0,0,'f',6));
                error.replace(QStringLiteral("元最多 2 位小数，万元最多 6 位小数"),QStringLiteral("万元最多 6 位小数"));
                m_status->setText(error);m_status->setStyleSheet("color:#B4233F;");
                if(auto field=m_fields.value(result.errorField)){field->setProperty("inputError",true);Restyle(field);field->setFocus();}
                return;
            }
            m_result=result;
            for(const auto& row:result.rows)if(m_outputs.contains(row.id))m_outputs[row.id]->setText(
                QString::number(row.value/(row.percent?1.0:10000.0),'f',2));
            // Original source-help qgkdlg item 25: item 23 equals item 18.
            m_outputs["providedCost"]->setText(m_outputs["cost"]->text());
            for(const auto& id:QStringList{"feeRatio","creditRatio","costRatio"})
                if(m_outputs[id]->text().isEmpty())m_outputs[id]->setText(QStringLiteral("不适用"));
            m_html=renderResult?renderResult(result):QString();
            m_copy->setEnabled(!m_html.isEmpty());m_save->setEnabled(!m_html.isEmpty());
            m_status->setText(QStringLiteral("计算完成，所有金额均为万元；费率仍为百分比，结果沿用原版测算口径。"));
            if(resultChanged)resultChanged(m_html);
            m_animationStep=0;setProperty("animationFinished",m_reduceMotion);if(!m_reduceMotion)m_animation->start();
        });
        worker->start();
    }
protected:
    void hideEvent(QHideEvent* event) override {SetActive(false);QWidget::hideEvent(event);}
    void showEvent(QShowEvent* event) override {SetActive(true);QWidget::showEvent(event);}
private:
    static void Restyle(QWidget* widget){widget->style()->unpolish(widget);widget->style()->polish(widget);widget->update();}
    QGridLayout* Grid() {
        auto grid=new QGridLayout;grid->setContentsMargins(0,0,0,0);grid->setHorizontalSpacing(6);grid->setVerticalSpacing(6);
        grid->setColumnStretch(1,1);return grid;
    }
    void Cell(QGridLayout* grid,int row,QWidget* field,const QString& text,const QString& unit) {
        auto label=new QLabel(text,this);label->setObjectName("affiliationLabel_"+field->objectName());label->setBuddy(field);
        grid->addWidget(label,row,0,Qt::AlignRight|Qt::AlignVCenter);grid->addWidget(field,row,1);
        auto suffix=new QLabel(unit,this);suffix->setObjectName("affiliationUnit_"+field->objectName());grid->addWidget(suffix,row,2);
    }
    void Input(QGridLayout* grid,int row,const QString& id,const QString& label,const QString& unit) {
        Cell(grid,row,m_fields[id],label,unit==QStringLiteral("元")?QStringLiteral("万"):unit);
    }
    void Output(QGridLayout* grid,int row,const QString& id,const QString& label,bool percent=false,bool emphasis=false) {
        auto field=new QLineEdit(this);field->setObjectName("affiliationOutput_"+id);field->setReadOnly(true);
        field->setAccessibleName(label);field->setAlignment(Qt::AlignRight);field->setMinimumWidth(100);field->setFixedHeight(26);
        field->setProperty("emphasis",emphasis);m_outputs[id]=field;m_outputOrder<<id;
        Cell(grid,row,field,label,percent?QStringLiteral("%"):QStringLiteral("万"));
    }
    void Reset() {
        if(QMessageBox::question(this,QStringLiteral("重置本页"),QStringLiteral("恢复本页默认输入并清空结果？"),
                QMessageBox::Yes|QMessageBox::No,QMessageBox::No)!=QMessageBox::Yes)return;
        Invalidate();
        for(const auto& field:m_scenario.fields) {
            if(auto combo=qobject_cast<QComboBox*>(m_fields[field.id]))combo->setCurrentIndex(combo->findData(field.defaultValue));
            else static_cast<QLineEdit*>(m_fields[field.id])->setText(field.hasDefault?QString::number(field.defaultValue,'g',15):QString());
        }
        m_fields["gross"]->setFocus();
    }
    void OpenHelp(int index,const QString& title) {
        QFile file(ContentCatalog::Path("source-help",":/smart-tax/source-help.json"));QString source;
        if(file.open(QIODevice::ReadOnly)) {
            const auto notes=QJsonDocument::fromJson(file.readAll()).object().value("qgkdlg").toArray();
            if(index>=0 && index<notes.size())source=notes.at(index).toString();
        }
        auto dialog=new QDialog(this);dialog->setObjectName("affiliationHelpDialog");dialog->setAttribute(Qt::WA_DeleteOnClose);
        dialog->setWindowTitle(title);dialog->setWindowModality(Qt::WindowModal);
        auto layout=new QVBoxLayout(dialog);layout->setContentsMargins(20,16,20,16);layout->setSpacing(12);
        const QStringList paragraphs=source.split("\n\n",QString::SkipEmptyParts);
        QList<QLabel*> steps;
        for(const auto& paragraph:paragraphs) {
            auto label=new QLabel(paragraph,dialog);label->setWordWrap(true);label->setTextInteractionFlags(Qt::TextSelectableByMouse);
            label->setObjectName("affiliationHelpParagraph");layout->addWidget(label);steps<<label;
        }
        if(source.isEmpty())layout->addWidget(new QLabel(QStringLiteral("原版说明缺失，暂不可演示。"),dialog));
        auto controls=new QHBoxLayout;auto play=new QPushButton(QStringLiteral("播放说明"),dialog);
        play->setObjectName("affiliationHelpPlay");play->setEnabled(!steps.isEmpty()&&!m_reduceMotion);controls->addWidget(play);controls->addStretch();
        auto close=new QPushButton(QStringLiteral("关闭"),dialog);close->setObjectName("affiliationHelpClose");controls->addWidget(close);layout->addLayout(controls);
        auto timer=new QTimer(dialog);timer->setInterval(1000);dialog->setProperty("currentStep",-1);
        connect(timer,&QTimer::timeout,dialog,[dialog,steps](){
            const int current=(dialog->property("currentStep").toInt()+1)%steps.size();dialog->setProperty("currentStep",current);
            for(int i=0;i<steps.size();++i)steps[i]->setStyleSheet(i==current?"background:#E8F1FF;color:#164B82;font-size:14px;padding:6px;":"color:#164B82;font-size:14px;padding:6px;");
        });
        connect(play,&QPushButton::clicked,dialog,[timer,play](){if(timer->isActive()){timer->stop();play->setText(QStringLiteral("播放说明"));}
            else{timer->start();play->setText(QStringLiteral("暂停"));}});
        connect(close,&QPushButton::clicked,dialog,&QDialog::close);
        dialog->setFixedWidth(560);dialog->adjustSize();dialog->show();
    }
    SmartTaxScenario m_scenario;
    QMap<QString,QWidget*> m_fields;
    QMap<QString,QLineEdit*> m_outputs;
    QStringList m_outputOrder;
    SmartTaxResult m_result;
    QString m_html;
    QLabel* m_status=nullptr;
    QPushButton *m_calculate=nullptr,*m_copy=nullptr,*m_save=nullptr;
    QTimer* m_animation=nullptr;
    QPointer<AffiliationCalculation> m_worker;
    quint64 m_revision=0;
    bool m_active=true;
    bool m_reduceMotion=false;
    int m_animationStep=0;
};
