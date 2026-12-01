#include "footerreading.h"
#pragma once

#include "dialogs/socialcontributiondialog.h"
#include "dialogs/deductionitemsdialog.h"
#include <QBoxLayout>
#include <QButtonGroup>
#include <QComboBox>
#include <QEvent>
#include <QLabel>
#include <QLineEdit>
#include <QPointer>
#include <QPushButton>
#include <QRadioButton>
#include <QRegularExpression>
#include <QSignalBlocker>
#include <QTextBrowser>
#include <QTextDocument>
#include <QToolButton>
#include <functional>
#include <cmath>

struct IndividualCompanyState {
    SocialContributionRules social;
    DeductionSnapshot deductions;
};

// Presentation only: the original field objects still feed the historical worker.
class IndividualCompanyPanel : public QWidget {
public:
    static QVariantMap YuanDraft(QVariantMap draft) {
        if(draft.value("_unit").toInt()==1) {
            for(const QString& id:QStringList{"gross","cost","salary","bonus","social","fund","special"}) {
                if(!draft.contains(id))continue;
                bool ok=false;const double value=draft.value(id).toString().toDouble(&ok);
                if(ok && std::isfinite(value))draft[id]=QString::number(value*10000.0,'f',2);
            }
        }
        draft["_unit"]=0;return draft;
    }
    IndividualCompanyPanel(const QMap<QString,QWidget*>& fields,IndividualCompanyState& state,
        const QIcon& editIcon,QWidget* parent=nullptr)
        : QWidget(parent),m_fields(fields),m_state(state) {
        setObjectName("individualCompanyPanel");
        setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
        setStyleSheet(QStringLiteral(
            "#individualCompanyPanel{background:#FFFFFF;color:#164B82;}"
            "#individualCompanyPanel QLabel,#individualCompanyPanel QRadioButton{color:#164B82;font-size:14px;background:transparent;}"
            "#individualCompanyPanel QLineEdit,#individualCompanyPanel QComboBox{color:#173B63;background:#FFFFFF;"
            "border:1px solid #B8CEE5;border-radius:3px;padding:1px 5px;min-height:0;font-size:14px;}"
            "#individualCompanyPanel QLineEdit:focus,#individualCompanyPanel QComboBox:focus{border:1px solid #1768B3;}"
            "#individualCompanyPanel QLineEdit[inputError=true]{border:1px solid #B4233F;}"
            "#individualCompanyPanel QToolButton{background:transparent;border:0;padding:0;}"
            "#individualCompanyPanel QToolButton:focus{border:1px solid #1768B3;}"));
        m_layout=new QVBoxLayout(this);m_layout->setContentsMargins(0,0,0,0);m_layout->setSpacing(6);
        auto payment=qobject_cast<QComboBox*>(m_fields.value("payment"));
        payment->setItemText(payment->findData(0),QStringLiteral("一次性取得"));
        payment->setItemText(payment->findData(1),QStringLiteral("按季度分批取得"));
        auto first=new QHBoxLayout;first->setSpacing(8);
        AddInline(first,"gross",QStringLiteral("一年总收入"),140);
        first->addSpacing(12);AddInline(first,"payment",QStringLiteral("收入取得方式"),155);
        first->addSpacing(12);AddInline(first,"region",QStringLiteral("所在地区"),110);
        first->addStretch();m_layout->addLayout(first);
        auto cost=new QHBoxLayout;cost->setSpacing(8);
        AddInline(cost,"cost",QStringLiteral("一年总成本费用（不含老板工资、年终奖及社保公积金的个人和公司承担部分）"),130);
        cost->addStretch();m_layout->addLayout(cost);
        AddOptions("individualSocial",QStringLiteral("个体户老板社保、公积金缴纳方式"),{
            QStringLiteral("老板没有在其他单位上班，在个体户缴纳社保和公积金，其实就是以灵活就业形式缴纳"),
            QStringLiteral("老板没有在其他单位上班，但自己不交社保和公积金"),
            QStringLiteral("老板在其他单位上班，在其他单位领工资，交了社保和公积金")});
        AddOptions("companySalary",QStringLiteral("公司老板工资发放方式，以及社保、公积金缴纳方式"),{
            QStringLiteral("在本单位发放固定工资＋年终奖，在本单位交社保和公积金，没有在其他单位上班"),
            QStringLiteral("由程序自动测算在本单位最合适的工资＋年终奖，在本单位交社保和公积金，没有在其他单位上班"),
            QStringLiteral("由程序自动测算在本单位最合适的工资＋年终奖，同时还在其他单位上班领工资，在其他单位已经交了社保和公积金")});
        auto payroll=new QHBoxLayout;payroll->setSpacing(10);
        const QStringList ids={"salary","bonus","social","fund","special"};
        const QStringList captions={QStringLiteral("月工资"),QStringLiteral("年终奖"),QStringLiteral("个人每月交社保"),
            QStringLiteral("个人每月交公积金"),QStringLiteral("每月专项附加扣除")};
        for(int i=0;i<ids.size();++i) {
            const QString id=ids[i];auto cell=new QWidget(this);auto column=new QVBoxLayout(cell);
            column->setContentsMargins(0,0,0,0);column->setSpacing(3);
            auto label=Label(id,captions[i]);column->addWidget(label);
            auto row=new QHBoxLayout;row->setSpacing(3);auto input=Input(id,0);
            input->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);row->addWidget(input,1);
            if(id=="social" || id=="special") {
                auto edit=new QToolButton(cell);edit->setObjectName("individualCompanyEdit_"+id);
                edit->setIcon(editIcon);edit->setIconSize(QSize(18,18));edit->setFixedSize(24,24);
                edit->setAccessibleName(id=="social"?QStringLiteral("编辑社保和公积金"):QStringLiteral("编辑专项附加扣除"));
                edit->setToolTip(edit->accessibleName());row->addWidget(edit);
                connect(edit,&QToolButton::clicked,this,[this,id](){if(id=="social")OpenSocial();else OpenDeductions();});
            }
            column->addLayout(row);payroll->addWidget(cell,1);
        }
        m_layout->addLayout(payroll);
        for(const QString& id:QStringList{"social","fund","special"})
            connect(qobject_cast<QLineEdit*>(m_fields.value(id)),&QLineEdit::textChanged,this,[this,id](){
                if(id=="special")m_state.deductions=DeductionSnapshot();else m_state.social=SocialContributionRules();
            });
    }

    // These shared controls must be returned before the scenario panel is deleted.
    void Adopt(QWidget* actions,QTextBrowser* result) {
        Remember(actions);Remember(result);m_result=result;
        for(QWidget* child:actions->findChildren<QWidget*>())Remember(child);
        m_actionLayout=qobject_cast<QBoxLayout*>(actions->layout());
        if(m_actionLayout)for(int i=0;i<m_actionLayout->count();++i)m_stretches<<m_actionLayout->stretch(i);
        m_documentStyle=result->document()->defaultStyleSheet();m_documentMargin=result->document()->documentMargin();
        m_vertical=result->verticalScrollBarPolicy();m_horizontal=result->horizontalScrollBarPolicy();m_wrap=result->wordWrapMode();
        actions->setParent(this);m_layout->addWidget(actions);actions->show();
        result->setParent(this);result->setMinimumSize(0,120);result->setMaximumSize(QWIDGETSIZE_MAX,QWIDGETSIZE_MAX);
        result->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
        result->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);result->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        result->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
        result->document()->setDocumentMargin(4);
        result->document()->setDefaultStyleSheet(QStringLiteral("p{margin-top:0px;margin-bottom:3px;}"));
        result->setStyleSheet(ResultStyle());
        result->viewport()->installEventFilter(this);m_layout->addWidget(result,1);result->show();
    }
    void Release() {
        if(m_released)return;m_released=true;
        if(m_result) {
            m_result->viewport()->removeEventFilter(this);
            m_result->document()->setDefaultStyleSheet(m_documentStyle);m_result->document()->setDocumentMargin(m_documentMargin);
            m_result->setVerticalScrollBarPolicy(m_vertical);m_result->setHorizontalScrollBarPolicy(m_horizontal);m_result->setWordWrapMode(m_wrap);
        }
        for(const auto& saved:m_borrowed)if(saved.widget && saved.parent) {
            QWidget* w=saved.widget;
            if(w->parentWidget()!=saved.parent) {
                w->setParent(saved.parent);
                if(auto box=qobject_cast<QBoxLayout*>(saved.parent->layout()))box->insertWidget(saved.index,w,saved.stretch);
            }
            w->setMinimumSize(saved.minimum);w->setMaximumSize(saved.maximum);w->setSizePolicy(saved.policy);
            w->setStyleSheet(saved.style);w->setToolTip(saved.tooltip);w->setVisible(!saved.hidden);
            if(auto button=qobject_cast<QAbstractButton*>(w))button->setText(saved.text);
        }
        if(m_actionLayout)for(int i=0;i<m_stretches.size();++i)m_actionLayout->setStretch(i,m_stretches[i]);
    }
    QMap<QString,QLabel*> Labels() const {return m_labels;}
    void AddMaterials(const QList<QPair<QString,QString>>& entries,
        std::function<bool(const QString&)> available,std::function<void(const QString&)> open) {
        auto links=new FooterReading::Row;links->setSpacing(12);
        for(const auto& entry:entries) {
            auto button=new QPushButton(entry.first,this);button->setObjectName("individualCompanyMaterial");FooterReading::styleLink(button);
            if (entry.second.startsWith("original:")) button->setProperty("originalHelpId",entry.second.mid(9));
            button->setProperty("resourceId",entry.second);button->setEnabled(available(entry.second));
            button->setStyleSheet(QStringLiteral("QPushButton{color:#1768B3;background:transparent;border:0;padding:2px 0;"
                "min-height:0;font-size:13px;font-weight:600;text-decoration:underline;}QPushButton:disabled{color:#526D88;}"));
            button->setCursor(Qt::PointingHandCursor);
            connect(button,&QPushButton::clicked,this,[open,entry](){open(entry.second);});links->addWidget(button);
        }
        links->addStretch();m_layout->addLayout(links);
    }
    bool VerifySelections(QString* error,QString* field) const {
        if(!m_state.social.regionId.isEmpty() && !SocialContribution::IsCurrent(m_state.social,error)) {
            if(field)*field="social";return false;
        }
        if(m_state.deductions.confirmed && !DeductionItems::IsCurrent(m_state.deductions,error)) {
            if(field)*field="special";return false;
        }
        return true;
    }
    bool OpenSocial() {
        if(!Allowed())return false;
        const quint64 before=revision?revision():0;QPointer<IndividualCompanyPanel> guard(this);
        SocialContributionDialog dialog(m_state.social,window());
        if(dialog.exec()!=QDialog::Accepted || !guard)return false;
        if(!Allowed() || (revision && revision()!=before))return false;
        QString error;const auto selected=dialog.Selection();
        if(!SocialContribution::IsCurrent(selected,&error)){Fail(error,"social");return false;}
        const auto amounts=SocialContribution::Calculate(selected,0);
        SetMoney("social",amounts.employeeSocial);SetMoney("fund",amounts.employeeHousing);
        m_state.social=selected;if(changed)changed();return true;
    }
    bool OpenDeductions() {
        if(!Allowed())return false;
        const quint64 before=revision?revision():0;QPointer<IndividualCompanyPanel> guard(this);
        DeductionItemsDialog dialog(m_state.deductions,window());
        if(dialog.exec()!=QDialog::Accepted || !guard)return false;
        if(!Allowed() || (revision && revision()!=before))return false;
        QString error;const auto selected=dialog.Selection();
        if(!DeductionItems::IsCurrent(selected,&error)){Fail(error,"special");return false;}
        SetMoney("special",selected.result.monthlySpecialCents);m_state.deductions=selected;
        if(changed)changed();return true;
    }
    void ClearResult() {
        m_detail.clear();
        if(m_result) {
            m_result->setStyleSheet(ResultStyle());
            m_result->clear();m_result->setProperty("individualCompanyPreviewFits",QVariant());
            m_result->setProperty("individualCompanyFontPixels",QVariant());
        }
    }
    void ShowResult(const QString& detail) {m_detail=detail;m_result->setStyleSheet(ResultStyle());FitResult();}
    void FitResult() {
        if(!m_result || m_released || m_fitting || m_detail.isEmpty())return;
        m_fitting=true;
        int size=14;
        for(;size>=13;--size) {
            m_result->setHtml(PreviewHtml(m_detail,size));
            m_result->document()->setTextWidth(m_result->viewport()->width());
            if(m_result->document()->size().height()<=m_result->viewport()->height())break;
        }
        m_result->setProperty("individualCompanyFontPixels",qMax(13,size));
        m_result->setProperty("individualCompanyPreviewFits",m_result->document()->size().height()<=m_result->viewport()->height());
        m_fitting=false;
    }
    static QString PreviewHtml(QString html,int pixels=14) {
        // Remove only the generic wrapper heading; every historical result paragraph remains verbatim.
        html.remove(QRegularExpression(QStringLiteral("^\\s*<h3[^>]*>原版计算过程与说明</h3>")));
        html.replace(QRegularExpression(QStringLiteral("<div\\s+style=['\"][^'\"]*['\"]>")),QStringLiteral("<div>"));
        const QPair<const char*,const char*> colors[]={{"#e8e810","#9A5800"},{"#f4550c","#B4233F"},
            {"#01c5e0","#1768B3"},{"#e3dfdc","#164B82"},{"#d87819","#9A5800"},{"#F0F0F0","#164B82"}};
        for(const auto& color:colors)html.replace(QLatin1String(color.first),QLatin1String(color.second),Qt::CaseInsensitive);
        html.replace(QRegularExpression(QStringLiteral("font-size:\\s*[0-9]+px")),QStringLiteral("font-size:%1px").arg(pixels));
        return QStringLiteral("<div style='color:#164B82;font-size:%1px'>%2</div>").arg(pixels).arg(html);
    }
    std::function<void()> changed;
    std::function<bool()> canEdit;
    std::function<quint64()> revision;
    std::function<void(const QString&,const QString&)> errorReported;
protected:
    bool eventFilter(QObject* watched,QEvent* event) override {
        if(m_result && watched==m_result->viewport() && event->type()==QEvent::Resize)FitResult();
        return QWidget::eventFilter(watched,event);
    }
private:
    static QString ResultStyle() {
        return QStringLiteral("QTextBrowser{background:#F7FBFF;color:#164B82;border:1px solid #B8CEE5;padding:4px;font-size:14px;}");
    }
    struct Borrowed {
        QPointer<QWidget> widget,parent;QSize minimum,maximum;QSizePolicy policy;QString style,text,tooltip;bool hidden;int index,stretch;
    };
    void Remember(QWidget* widget) {
        auto parent=widget->parentWidget();auto layout=parent?parent->layout():nullptr;
        const int index=layout?layout->indexOf(widget):-1;auto box=qobject_cast<QBoxLayout*>(layout);
        auto button=qobject_cast<QAbstractButton*>(widget);
        m_borrowed.append({widget,parent,widget->minimumSize(),widget->maximumSize(),widget->sizePolicy(),widget->styleSheet(),
            button?button->text():QString(),widget->toolTip(),widget->isHidden(),index,box && index>=0?box->stretch(index):0});
    }
    QWidget* Input(const QString& id,int width) {
        QWidget* input=m_fields.value(id);input->setParent(this);input->setMinimumWidth(width);
        input->setMaximumWidth(width>0?width:QWIDGETSIZE_MAX);input->setFixedHeight(26);input->show();return input;
    }
    QLabel* Label(const QString& id,const QString& text) {
        auto label=new QLabel(text,this);label->setBuddy(m_fields.value(id));m_labels[id]=label;
        label->setObjectName("individualCompanyLabel_"+id);m_fields.value(id)->setAccessibleName(text);return label;
    }
    void AddInline(QHBoxLayout* row,const QString& id,const QString& text,int width) {
        row->addWidget(Label(id,text));row->addWidget(Input(id,width));
        if(qobject_cast<QLineEdit*>(m_fields.value(id)))row->addWidget(new QLabel(QStringLiteral("元"),this));
    }
    void AddOptions(const QString& id,const QString& title,const QStringList& choices) {
        auto headingRow=new QWidget(this);headingRow->setObjectName("individualCompanyChoiceHeading_"+id);
        auto headingLayout=new QHBoxLayout(headingRow);headingLayout->setContentsMargins(0,0,0,0);headingLayout->setSpacing(8);
        auto heading=Label(id,title);heading->setObjectName("individualCompanyGroupTitle_"+id);
        heading->setStyleSheet(QStringLiteral("font-weight:600;padding-top:3px;"));
        heading->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Preferred);heading->setWordWrap(true);
        auto hint=new QLabel(QStringLiteral("按实际情况选择一项"),headingRow);
        hint->setObjectName("individualCompanyChoiceHint_"+id);
        hint->setStyleSheet(QStringLiteral("color:#53779B;font-size:12px;font-weight:400;"));
        hint->setAlignment(Qt::AlignRight|Qt::AlignVCenter);hint->setAccessibleName(hint->text());
        headingLayout->addWidget(heading,1);headingLayout->addWidget(hint);m_layout->addWidget(headingRow);
        auto combo=qobject_cast<QComboBox*>(m_fields.value(id));combo->setParent(this);combo->hide();
        auto group=new QButtonGroup(this);group->setObjectName("individualCompanyOptions_"+id);
        for(int i=0;i<choices.size();++i) {
            auto button=new QRadioButton(choices[i],this);button->setObjectName("individualCompanyOption_"+id+QString::number(i));
            button->setChecked(combo->currentData().toInt()==i);group->addButton(button,i);m_layout->addWidget(button);
            connect(button,&QRadioButton::clicked,this,[combo,i](){combo->setCurrentIndex(combo->findData(i));});
        }
        heading->setBuddy(group->button(0));
        connect(combo,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[group,combo](){
            if(auto button=group->button(combo->currentData().toInt()))button->setChecked(true);
        });
    }
    bool Allowed() const {return !canEdit || canEdit();}
    void Fail(const QString& error,const QString& field) {if(errorReported)errorReported(error,field);}
    void SetMoney(const QString& id,qint64 cents) {
        auto edit=qobject_cast<QLineEdit*>(m_fields.value(id));const QSignalBlocker blocker(edit);
        edit->setText(QString::number(cents/100.0,'f',2));
    }
    QMap<QString,QWidget*> m_fields;QMap<QString,QLabel*> m_labels;IndividualCompanyState& m_state;
    QVBoxLayout* m_layout=nullptr;QPointer<QTextBrowser> m_result;QPointer<QBoxLayout> m_actionLayout;
    QList<Borrowed> m_borrowed;QList<int> m_stretches;QString m_documentStyle,m_detail; qreal m_documentMargin=0;
    Qt::ScrollBarPolicy m_vertical=Qt::ScrollBarAsNeeded,m_horizontal=Qt::ScrollBarAsNeeded;
    QTextOption::WrapMode m_wrap=QTextOption::WrapAtWordBoundaryOrAnywhere;bool m_released=false,m_fitting=false;
};
