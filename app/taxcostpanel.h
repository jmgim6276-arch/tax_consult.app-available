#pragma once
#include "taxcostpresentation.h"
#include <QtWidgets>
#include <functional>
#include <cmath>

namespace TaxCost {
class IndustryDialog : public QDialog {
public:
    explicit IndustryDialog(bool income,int selected,QWidget* parent=nullptr):QDialog(parent),m_selected(selected) {
        setObjectName("taxCostIndustryDialog");
        setWindowTitle(income?QStringLiteral("各行业企业所得税税负率参考值"):QStringLiteral("各行业增值税税负率参考值"));
        auto root=new QVBoxLayout(this);auto grid=new QGridLayout;
        const auto entries=Industries(income);const int columns=income?5:2;
        auto group=new QButtonGroup(this);group->setExclusive(true);
        auto buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,this);
        auto ok=buttons->button(QDialogButtonBox::Ok);ok->setText(QStringLiteral("确认"));ok->setEnabled(selected>=0);
        buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));
        for(int i=0;i<entries.size();++i) {
            auto choice=new QPushButton(QStringLiteral("%1%  %2").arg(entries[i].rate).arg(entries[i].name),this);
            choice->setObjectName(QString("taxCostIndustry_%1").arg(i));choice->setCheckable(true);choice->setMinimumHeight(income?42:36);
            choice->setChecked(i==selected);group->addButton(choice,i);grid->addWidget(choice,i/columns,i%columns);
            connect(choice,&QPushButton::clicked,this,[this,i,ok](){m_selected=i;ok->setEnabled(true);});
        }
        root->addLayout(grid);root->addWidget(new QLabel(QStringLiteral("原版行业参考值，仅供测算参考。"),this));root->addWidget(buttons);
        connect(buttons,&QDialogButtonBox::accepted,this,&QDialog::accept);connect(buttons,&QDialogButtonBox::rejected,this,&QDialog::reject);
        resize(income?960:880,income?570:500);
        setStyleSheet(QStringLiteral("QDialog{background:#EDF4FB;color:#163A5F;font:14px 'Microsoft YaHei';}"
            "QPushButton{background:white;color:#164B82;border:1px solid #C7D9EE;padding:6px;}"
            "QPushButton:checked,QPushButton:focus{background:#DCEEFF;border:2px solid #1768B3;}"
            "QPushButton:disabled{color:#72859A;}"));
    }
    int Selected() const{return m_selected;}
private:int m_selected;
};

// Synchronous numerical engine work is queued with a generation token. No widget
// pointer is captured by a worker, and editing/leaving invalidates queued replies.
class Panel : public QWidget {
public:
    std::function<bool()> authorized;
    std::function<void()> changed;
    explicit Panel(QWidget* parent=nullptr):QWidget(parent) {
        setObjectName("taxCostPanel");
        setStyleSheet(QStringLiteral("QWidget#taxCostPanel{background:white;color:#163A5F;font:14px 'Microsoft YaHei';}"
            "QWidget#taxCostPanel QLabel,QWidget#taxCostPanel QRadioButton{color:#163A5F;font:14px 'Microsoft YaHei';}"
            "QWidget#taxCostPanel QLineEdit,QWidget#taxCostPanel QComboBox{background:white;color:#163A5F;border:1px solid #AFC8E2;min-height:28px;font:14px 'Microsoft YaHei';padding:0 5px;}"
            "QWidget#taxCostPanel QPushButton{background:#1768B3;color:white;border:1px solid #1768B3;padding:4px 12px;min-height:24px;font:14px 'Microsoft YaHei';}"
            "QWidget#taxCostPanel QPushButton:disabled{background:#E8EEF5;color:#526D88;}"
            "QWidget#taxCostPanel QTextBrowser{background:white;color:#163A5F;border:1px solid #C7D9EE;font:14px 'Microsoft YaHei';}"));
        auto root=new QVBoxLayout(this);root->setContentsMargins(4,4,4,4);root->setSpacing(3);
        auto title=new QLabel(QStringLiteral("根据一般纳税人企业的销售收入，以及税负率，测算企业“进项”以及“成本费用”的合理水平"),this);
        title->setWordWrap(true);root->addWidget(title);
        auto common=new QHBoxLayout;common->setSpacing(8);
        common->addWidget(new QLabel(QStringLiteral("企业含税销售收入"),this));m_gross=Edit("taxCostGross");common->addWidget(m_gross,1);
        common->addWidget(new QLabel(QStringLiteral("元"),this));
        common->addWidget(new QLabel(QStringLiteral("销项增值税税率"),this));m_output=Rate("taxCostOutputRate");common->addWidget(m_output);
        common->addSpacing(12);common->addWidget(new QLabel(QStringLiteral("进项增值税税率"),this));m_input=Rate("taxCostInputRate");common->addWidget(m_input);root->addLayout(common);
        for(int s=0;s<2;++s) {
            auto divider=new QFrame(this);divider->setFrameShape(QFrame::HLine);root->addWidget(divider);
            auto heading=new QLabel(s?QStringLiteral("场景二：通过企业所得税税负率倒算成本"):QStringLiteral("场景一：通过增值税税负率倒算进项"),this);
            heading->setStyleSheet("font: bold 15px 'Microsoft YaHei';color:#1768B3;");root->addWidget(heading);
            root->addWidget(new QLabel(s?QStringLiteral("场景描述：已知企业的销售收入、以及企业所在行业的“企业所得税税负率”，测算合理的成本费用水平"):
                QStringLiteral("场景描述：已知企业的销售收入、以及企业所在行业的“增值税税负率”，测算合理的进项或成本水平"),this));
            if(s) {
                auto types=new QHBoxLayout;types->addWidget(new QLabel(QStringLiteral("企业属性"),this));m_company=new QButtonGroup(this);
                const QStringList labels={QStringLiteral("一般企业（企业所得税25%）"),QStringLiteral("高新企业（15%）"),QStringLiteral("小微企业（5%）")};
                for(int i=0;i<3;++i){auto radio=new QRadioButton(labels[i],this);radio->setObjectName(QString("taxCostCompany_%1").arg(i));m_company->addButton(radio,i);types->addWidget(radio);connect(radio,&QRadioButton::toggled,this,[this](bool checked){if(checked)Invalidate(1);});}
                m_company->button(0)->setChecked(true);types->addStretch();root->addLayout(types);
            }
            auto row=new QHBoxLayout;
            row->addWidget(new QLabel(s?QStringLiteral("企业所得税税负率"):QStringLiteral("增值税税负率"),this));
            m_burden[s]=Edit(s?"taxCostIncomeBurden":"taxCostVatBurden");m_burden[s]->setText(s?"1":"3");m_burden[s]->setMaximumWidth(210);row->addWidget(m_burden[s]);
            row->addWidget(new QLabel("%",this));auto reference=new QPushButton(QString::fromUtf8("✎"),this);reference->setObjectName(QString("taxCostReference_%1").arg(s));
            reference->setAccessibleName(s?QStringLiteral("选择所得税行业参考税负率"):QStringLiteral("选择增值税行业参考税负率"));reference->setToolTip(reference->accessibleName());reference->setFixedWidth(36);row->addWidget(reference);row->addStretch();root->addLayout(row);
            connect(reference,&QPushButton::clicked,this,[this,s](){IndustryDialog dialog(s,m_selected[s],this);m_dialog=&dialog;if(dialog.exec()==QDialog::Accepted && m_active){const int selected=dialog.Selected();m_burden[s]->setText(QString::number(Industries(s)[selected].rate));m_selected[s]=selected;}m_dialog=nullptr;});
            auto actions=new QHBoxLayout;
            auto calculate=new QPushButton(s?QStringLiteral("计算成本费用水平"):QStringLiteral("计算进项抵扣成本"),this);calculate->setObjectName(QString("taxCostCalculate_%1").arg(s));
            auto clear=new QPushButton(QStringLiteral("清空内容"),this);clear->setObjectName(QString("taxCostClear_%1").arg(s));
            m_finish[s]=new QPushButton(QStringLiteral("显示全部"),this);m_finish[s]->setObjectName(QString("taxCostFinish_%1").arg(s));m_finish[s]->setEnabled(false);
            actions->addWidget(calculate);actions->addWidget(clear);actions->addWidget(m_finish[s]);actions->addStretch();root->addLayout(actions);
            m_result[s]=new QTextBrowser(this);m_result[s]->setObjectName(QString("taxCostResult_%1").arg(s));m_result[s]->setOpenLinks(false);
            m_result[s]->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Ignored);
            m_result[s]->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);m_result[s]->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            m_result[s]->document()->setDocumentMargin(7);m_result[s]->setMinimumHeight(s?112:136);root->addWidget(m_result[s],s?4:5);
            m_timer[s]=new QTimer(this);m_timer[s]->setInterval(100);
            connect(m_timer[s],&QTimer::timeout,this,[this,s](){if(++m_shown[s]>=m_lines[s].size())Finish(s);else m_result[s]->setHtml(Html(m_lines[s],m_shown[s]));});
            connect(calculate,&QPushButton::clicked,this,[this,s](){Calculate(s);});connect(clear,&QPushButton::clicked,this,[this,s](){Invalidate(s);});
            connect(m_finish[s],&QPushButton::clicked,this,[this,s](){Finish(s);});
            connect(m_burden[s],&QLineEdit::textChanged,this,[this,s](){m_selected[s]=-1;Invalidate(s);});
        }
        auto footer=new QHBoxLayout;
        for(int s=0;s<2;++s){auto help=new QPushButton(s?QStringLiteral("企业所得税税负率计算方式"):QStringLiteral("增值税税负率计算方式"),this);help->setObjectName(QString("taxCostMovie_%1").arg(s));footer->addWidget(help);connect(help,&QPushButton::clicked,this,[this,s](){ShowMovie(s);});}
        root->addLayout(footer);
        connect(m_gross,&QLineEdit::textChanged,this,[this](){Invalidate(0);Invalidate(1);});
        for(auto combo:{m_output,m_input})connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){Invalidate(0);Invalidate(1);});
    }
    void SetActive(bool active){m_active=active;if(!active){if(m_dialog)m_dialog->reject();for(int s=0;s<2;++s){++m_generation[s];Finish(s);}}}
    void Calculate(int s) {
        Invalidate(s);if(!m_active)return;
        if(authorized && !authorized()){m_result[s]->setPlainText(QStringLiteral("当前无智能税务测算权限。"));return;}
        SmartTaxRequest request;request.scenarioId=s?"income-cost":"vat-cost";
        bool grossOk=false,burdenOk=false;double gross=m_gross->text().toDouble(&grossOk),burden=m_burden[s]->text().toDouble(&burdenOk);
        if(!grossOk || !std::isfinite(gross)){m_result[s]->setPlainText(QStringLiteral("请填写有效的企业含税销售收入。"));m_gross->setFocus();return;}
        if(!burdenOk || !std::isfinite(burden)){m_result[s]->setPlainText(QStringLiteral("请填写有效的税负率。"));m_burden[s]->setFocus();return;}
        request.values={{"gross",gross},{"outputRate",m_output->currentData().toDouble()},{"inputRate",m_input->currentData().toDouble()},{"burden",burden}};
        if(s){const double rates[]={25,15,5};request.values.insert("incomeRate",rates[m_company->checkedId()]);}
        const quint64 generation=m_generation[s];
        QTimer::singleShot(0,this,[this,s,request,generation](){
            if(!m_active || generation!=m_generation[s])return;
            if(authorized && !authorized())return;
            const auto result=SmartTaxEngine::Calculate(request);
            if(!result.ok){m_result[s]->setPlainText(result.error);return;}
            m_lines[s]=Lines(request.scenarioId,result);m_html[s]=Html(m_lines[s]);m_last=s;m_shown[s]=0;
            m_result[s]->setHtml(Html(m_lines[s],0));m_finish[s]->setEnabled(true);m_timer[s]->start();if(changed)changed();
        });
    }
    void Invalidate(int s){++m_generation[s];m_html[s].clear();m_lines[s].clear();if(m_timer[s])m_timer[s]->stop();if(m_result[s])m_result[s]->clear();if(m_finish[s])m_finish[s]->setEnabled(false);if(changed)changed();}
    void Finish(int s){if(m_timer[s])m_timer[s]->stop();if(m_result[s] && !m_html[s].isEmpty())m_result[s]->setHtml(m_html[s]);if(m_finish[s])m_finish[s]->setEnabled(false);}
    QString ResultHtml() const{return m_html[m_last];}
    bool SaveResult(const QString& path,QString* error) const {QSaveFile file(path);if(ResultHtml().isEmpty()){if(error)*error=QStringLiteral("暂无可保存的结果。");return false;}if(!file.open(QIODevice::WriteOnly)){if(error)*error=file.errorString();return false;}const auto bytes=ResultHtml().toUtf8();if(file.write(bytes)!=bytes.size() || !file.commit()){if(error)*error=file.errorString();return false;}return true;}
protected:
    void hideEvent(QHideEvent* event) override {SetActive(false);QWidget::hideEvent(event);}
    void showEvent(QShowEvent* event) override {m_active=true;QWidget::showEvent(event);}
private:
    QLineEdit* Edit(const QString& name){auto field=new QLineEdit(this);field->setObjectName(name);field->setAccessibleName(name);return field;}
    QComboBox* Rate(const QString& name){auto combo=new QComboBox(this);combo->setObjectName(name);for(int rate:{13,9,6})combo->addItem(QString::number(rate)+"%",rate);return combo;}
    void ShowMovie(int s){
        QDialog dialog(this);dialog.setObjectName("taxCostMovieDialog");dialog.setWindowTitle(s?QStringLiteral("企业所得税税负率计算方式"):QStringLiteral("增值税税负率计算方式"));
        auto root=new QVBoxLayout(&dialog);auto image=new QLabel(&dialog);QMovie movie(ContentCatalog::Path(s?"animation-income-cost":"animation-vat-cost",s?":/tax-cost/sdssfl.gif":":/tax-cost/zzssfl.gif"));
        image->setMovie(&movie);root->addWidget(image);auto controls=new QDialogButtonBox(QDialogButtonBox::Close,&dialog);auto pause=controls->addButton(QStringLiteral("暂停"),QDialogButtonBox::ActionRole);
        controls->button(QDialogButtonBox::Close)->setText(QStringLiteral("关闭"));root->addWidget(controls);connect(controls,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
        connect(pause,&QPushButton::clicked,&dialog,[&](){bool paused=movie.state()!=QMovie::Paused;movie.setPaused(paused);pause->setText(paused?QStringLiteral("继续"):QStringLiteral("暂停"));});
        m_dialog=&dialog;if(movie.isValid())movie.start();else image->setText(QStringLiteral("原版动画资源无法读取。"));dialog.exec();movie.stop();m_dialog=nullptr;
    }
    QLineEdit *m_gross=nullptr,*m_burden[2]={nullptr,nullptr};QComboBox *m_output=nullptr,*m_input=nullptr;QButtonGroup* m_company=nullptr;
    QTextBrowser* m_result[2]={nullptr,nullptr};QPushButton* m_finish[2]={nullptr,nullptr};QTimer* m_timer[2]={nullptr,nullptr};
    QStringList m_lines[2];QString m_html[2];quint64 m_generation[2]={0,0};int m_shown[2]={0,0},m_selected[2]={-1,-1},m_last=0;bool m_active=false;QPointer<QDialog> m_dialog;
};
}
