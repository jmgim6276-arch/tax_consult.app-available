#pragma once
#include "sourcehovertext.h"

#include "dialogs/socialcontributiondialog.h"
#include "dialogs/deductionitemsdialog.h"
#include "smarttaxengine.h"
#include <QComboBox>
#include <QAbstractButton>
#include <QBoxLayout>
#include <QPointer>
#include <QScrollArea>
#include <QEvent>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QRegularExpression>
#include <QSignalBlocker>
#include <QTextBrowser>
#include <QTextDocument>
#include <QToolButton>
#include <QVBoxLayout>
#include <QtMath>
#include <functional>

// Configuration belongs to this scenario; annual planning keeps its own snapshots.
struct SalaryRaiseState {
    SocialContributionRules social;
    DeductionSnapshot deductions;
};

class SalaryRaisePanel : public QWidget
{
public:
    SalaryRaisePanel(QMap<QString,QWidget*> fields, SalaryRaiseState* state,
        QWidget* actions, QTextBrowser* result,
        std::function<void()> invalidate, QWidget* parent = nullptr)
        : QWidget(parent), m_fields(fields), m_state(state), m_result(result),
          m_invalidate(invalidate), m_documentStyle(result->document()->defaultStyleSheet()),
          m_resultWrap(result->wordWrapMode()),m_verticalPolicy(result->verticalScrollBarPolicy()),
          m_horizontalPolicy(result->horizontalScrollBarPolicy()),m_actionsLayout(qobject_cast<QBoxLayout*>(actions->layout()))
    {
        Remember(result);Remember(actions);
        for(QWidget* widget:actions->findChildren<QWidget*>())Remember(widget);
        if(m_actionsLayout) {
            m_actionsSpacing=m_actionsLayout->spacing();
            for(int i=0;i<m_actionsLayout->count();++i)m_actionsStretch<<m_actionsLayout->stretch(i);
        }
        setObjectName("salaryRaisePanel");
        setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Maximum);
        setStyleSheet(QStringLiteral(
            "QWidget#salaryRaisePanel{background:#FFFFFF;color:#164B82;}"
            "QWidget#salaryRaisePanel QWidget#salaryRaiseFields{background:#FFFFFF;}"
            "QWidget#salaryRaisePanel QLabel{background:transparent;border:0;color:#164B82;}"
            "QLabel[raiseFieldText=true]{font-size:14px;}"
            "QWidget#salaryRaisePanel QLineEdit,QWidget#salaryRaisePanel QComboBox{"
            "background:#FFFFFF;color:#173B63;border:1px solid #B8CEE5;border-radius:3px;"
            "padding:2px 7px;min-height:0;font-size:14px;}"
            "QWidget#salaryRaisePanel QLineEdit:focus,QWidget#salaryRaisePanel QComboBox:focus{border:1px solid #1768B3;}"
            "QWidget#salaryRaisePanel QLineEdit[inputError=true],QWidget#salaryRaisePanel QComboBox[inputError=true]{border:1px solid #B4233F;}"
            "QWidget#salaryRaisePanel QToolButton{background:transparent;border:0;padding:0;}"
            "QWidget#salaryRaisePanel QToolButton:focus{border:1px solid #1768B3;}"
            "QWidget#salaryRaisePanel QPushButton#primaryButton{min-height:0;padding:0;font-size:14px;}"));
        auto layout=new QVBoxLayout(this);
        layout->setContentsMargins(12,12,12,12);layout->setSpacing(8);
        m_fieldsHost=new QWidget(this);m_fieldsHost->setObjectName("salaryRaiseFields");
        auto fieldsLayout=new QVBoxLayout(m_fieldsHost);
        fieldsLayout->setContentsMargins(0,0,0,0);fieldsLayout->setSpacing(8);layout->addWidget(m_fieldsHost);
        auto title=new QLabel(QStringLiteral("年中计划涨薪，并且年终奖还未发放的情况下，涨薪调薪方案设计"),this);
        title->setObjectName("salaryRaiseTitle");title->setWordWrap(true);title->setAlignment(Qt::AlignCenter);
        title->setProperty("workspaceTextRole","sectionTitle");
        fieldsLayout->addWidget(title);
        auto description=new QLabel(QStringLiteral("选择具体涨薪月份以及涨薪金额，填写工资和年终奖发放金额，测算相应的合理涨薪额度"),this);
        description->setWordWrap(true);description->setAlignment(Qt::AlignCenter);
        description->setProperty("workspaceTextRole","hint");
        description->setStyleSheet(QStringLiteral("color:#1768B3;"));fieldsLayout->addWidget(description);
        auto note=new QLabel(QStringLiteral("注意：此测算仅考虑社保、公积金个人每月承担金额不变的情况，暂不考虑随工资浮动变化的情形"),this);
        note->setWordWrap(true);note->setProperty("workspaceTextRole","hint");
        note->setStyleSheet(QStringLiteral("color:#526D88;"));fieldsLayout->addWidget(note);

        const QStringList ids={"raiseMonth","raise","salary","bonus","social","fund","special"};
        const QStringList labels={QStringLiteral("计划从哪个月开始涨薪"),QStringLiteral("计划涨薪幅度"),
            QStringLiteral("涨薪前月工资（税前）"),QStringLiteral("年终奖预计发放金额"),
            QStringLiteral("每月社保个人承担金额"),QStringLiteral("每月公积金个人承担金额"),
            QStringLiteral("每月专项附加扣除总额")};
        // Reserve identical unit and action columns for every row, including the month.
        auto grid=new QGridLayout;grid->setContentsMargins(0,4,0,0);
        grid->setHorizontalSpacing(8);grid->setVerticalSpacing(8);
        grid->setColumnMinimumWidth(0,210);grid->setColumnStretch(1,1);
        grid->setColumnMinimumWidth(2,44);grid->setColumnMinimumWidth(3,24);
        auto oldMonth=qobject_cast<QLineEdit*>(m_fields.value("raiseMonth"));
        const int selected=oldMonth?oldMonth->text().toInt():7;
        auto month=new QComboBox(this);month->setObjectName("smartTaxInput_raiseMonth");
        for(int i=2;i<=12;++i)month->addItem(QStringLiteral("%1月").arg(i),i);
        month->setCurrentIndex(month->findData(qBound(2,selected,12)));
        m_fields["raiseMonth"]=month;
        if(oldMonth)delete oldMonth;
        connect(month,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){Changed();});
        for(int i=0;i<ids.size();++i) {
            const QString id=ids[i];QWidget* input=m_fields.value(id);
            auto label=new QLabel((i>=1 && i<=3?QStringLiteral("<span style='color:#B4233F'>* </span>"):QString())+labels[i],this);
            label->setProperty("raiseFieldText",true);label->setObjectName("salaryRaiseLabel_"+id);label->setBuddy(input);
            m_labels[id]=label;grid->addWidget(label,i,0);
            input->setParent(this);input->setMinimumWidth(180);input->setMaximumWidth(QWIDGETSIZE_MAX);
            input->setFixedHeight(30);input->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
            input->setAccessibleName(labels[i]);input->show();grid->addWidget(input,i,1);
            auto unit=new QLabel(i==0?QString():i==1?QStringLiteral("元/月"):QStringLiteral("元"),this);
            unit->setProperty("raiseFieldText",true);unit->setObjectName("salaryRaiseUnit_"+id);m_units[id]=unit;grid->addWidget(unit,i,2);
            if(id=="social" || id=="special") {
                auto edit=new QToolButton(this);edit->setObjectName("smartTaxFieldHelp_"+id);
                edit->setIcon(EditIcon());edit->setIconSize(QSize(18,18));edit->setFixedSize(24,24);
                edit->setAccessibleName(id=="social"?QStringLiteral("编辑社保和公积金"):QStringLiteral("编辑专项附加扣除"));
                edit->setToolTip(edit->accessibleName());grid->addWidget(edit,i,3);
                if(id=="social")connect(edit,&QToolButton::clicked,this,[this](){OpenSocial();});
                else connect(edit,&QToolButton::clicked,this,[this](){OpenDeductions();});
            }
        }
        fieldsLayout->addLayout(grid);
        actions->setParent(this);layout->addWidget(actions);actions->show();
        auto heading=new QLabel(QStringLiteral("结果（税后年收入是扣掉社保、公积金、个税后到手的部分）："),this);
        heading->setProperty("raiseFieldText",true);heading->setObjectName("salaryRaiseResultHeading");heading->setWordWrap(true);layout->addWidget(heading);
        result->setParent(this);result->setMinimumWidth(0);result->setMaximumWidth(QWIDGETSIZE_MAX);
        result->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
        result->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        result->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        result->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
        result->document()->setDefaultStyleSheet(QStringLiteral("p{margin-top:0px;margin-bottom:3px;}"));
        result->installEventFilter(this);result->viewport()->installEventFilter(this);
        connect(result->document(),&QTextDocument::contentsChanged,this,[this](){FitResult();});
        layout->addWidget(result);result->show();FitResult();
        for(const QString& id:QStringList{"social","fund","special"})
            connect(qobject_cast<QLineEdit*>(m_fields.value(id)),&QLineEdit::textChanged,this,[this,id](){
                if(id=="special")m_state->deductions=DeductionSnapshot();
                else m_state->social=SocialContributionRules();
            });
    }

    ~SalaryRaisePanel() override {
        // Scenario changes return borrowed widgets before deleting this panel.
        // During host destruction keep its children in place: reparenting then
        // would traverse an ancestor's partially destroyed Qt 5.9 focus chain.
        if(m_result && m_result->parentWidget()!=this)ReleaseBorrowedWidgets();
    }

    void AdoptFieldsScroll(QScrollArea* scroll) {
        Remember(scroll);m_fieldsScroll=scroll;m_originalForm=scroll->takeWidget();
        m_originalForm->setParent(parentWidget());m_originalForm->hide();
        layout()->removeWidget(m_fieldsHost);
        scroll->setParent(this);scroll->setWidget(m_fieldsHost);
        scroll->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
        scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        qobject_cast<QVBoxLayout*>(layout())->insertWidget(0,scroll);
        scroll->viewport()->installEventFilter(this);FitFields();scroll->show();
    }
    void ReleaseBorrowedWidgets() {
        if(m_released)return;m_released=true;
        if(m_fieldsScroll) {
            m_fieldsScroll->viewport()->removeEventFilter(this);
            m_fieldsScroll->takeWidget();m_fieldsHost->setParent(this);
            if(m_originalForm){m_fieldsScroll->setWidget(m_originalForm);m_originalForm->show();}
            m_fieldsScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        }
        m_result->removeEventFilter(this);m_result->viewport()->removeEventFilter(this);
        m_result->document()->setDefaultStyleSheet(m_documentStyle);
        m_result->setWordWrapMode(m_resultWrap);
        m_result->setVerticalScrollBarPolicy(m_verticalPolicy);m_result->setHorizontalScrollBarPolicy(m_horizontalPolicy);
        for(const auto& state:m_borrowed)if(QWidget* widget=state.widget.data()) {
            if(state.parent && widget->parentWidget()!=state.parent.data()) {
                widget->setParent(state.parent);
                if(auto box=qobject_cast<QBoxLayout*>(state.parent->layout()))
                    box->insertWidget(state.layoutIndex,widget,state.layoutStretch,state.alignment);
            }
            widget->setMinimumSize(state.minimum);widget->setMaximumSize(state.maximum);
            widget->setSizePolicy(state.policy);widget->setStyleSheet(state.style);widget->setFont(state.font);
            widget->setVisible(!state.hidden);
            if(auto button=qobject_cast<QAbstractButton*>(widget))button->setText(state.text);
        }
        if(m_actionsLayout) {
            m_actionsLayout->setSpacing(m_actionsSpacing);
            for(int i=0;i<m_actionsStretch.size() && i<m_actionsLayout->count();++i)m_actionsLayout->setStretch(i,m_actionsStretch[i]);
        }
    }

    QMap<QString,QWidget*> Fields() const {return m_fields;}
    QMap<QString,QLabel*> Labels() const {return m_labels;}
    void SetUnit(SmartTaxRequest::Unit unit) {
        m_unit=unit;
        for(auto it=m_units.constBegin();it!=m_units.constEnd();++it)
            it.value()->setText(it.key()=="raiseMonth"?QString():
                (unit==SmartTaxRequest::Yuan?QStringLiteral("元"):QStringLiteral("万元"))+
                (it.key()=="raise"?QStringLiteral("/月"):QString()));
    }
    void SetAllowed(std::function<bool()> allowed) {m_allowed=allowed;}
    bool VerifySelections(QString* error,QString* field) const {
        if(!m_state->social.regionId.isEmpty() && !SocialContribution::IsCurrent(m_state->social,error)) {
            if(field)*field="social";return false;
        }
        if(m_state->deductions.confirmed && !DeductionItems::IsCurrent(m_state->deductions,error)) {
            if(field)*field="special";return false;
        }
        return true;
    }
    void OpenSocial() {
        if(!Allowed())return;
        SocialContributionDialog dialog(m_state->social,this);
        if(dialog.exec()!=QDialog::Accepted || !Allowed())return;
        const auto selected=dialog.Selection();QString error;
        if(!SocialContribution::IsCurrent(selected,&error)){Notice(error);return;}
        // This is exactly the amount shown in the shared dialog, fixed for the year.
        const auto displayed=SocialContribution::Calculate(selected,0);
        SetMoney("social",displayed.employeeSocial);SetMoney("fund",displayed.employeeHousing);
        m_state->social=selected;Changed();
    }
    void OpenDeductions() {
        if(!Allowed())return;
        DeductionItemsDialog dialog(m_state->deductions,this);
        if(dialog.exec()!=QDialog::Accepted || !Allowed())return;
        const auto selected=dialog.Selection();QString error;
        if(!DeductionItems::IsCurrent(selected,&error)){Notice(error);return;}
        SetMoney("special",selected.result.monthlySpecialCents);
        m_state->deductions=selected;Changed();
    }
    void ShowResult(const SmartTaxResult& result) {
        m_result->setStyleSheet(QStringLiteral("QTextBrowser{background:#F7FBFF;color:#164B82;border:1px solid #B8CEE5;padding:6px;font-size:14px;}"));
        m_result->setHtml(PreviewHtml(result.detailHtml));FitResult();
    }
    void FitResult() {
        if(m_released || m_fitting)return;m_fitting=true;
        m_result->document()->setTextWidth(qMax(80,m_result->viewport()->width()));
        // CSS border/padding belong to the frame, outside the text viewport.
        m_result->setFixedHeight(qMax(190,qCeil(m_result->document()->size().height())+24));
        m_fitting=false;
    }
    static QString PreviewHtml(QString detail) {
        if (!detail.isEmpty()) detail += "<p>"+SourceHoverText::definition(QStringLiteral("工资部分应纳税所得额"),QStringLiteral("工资部分应纳税所得额，注意有可能出现负数"))+"</p>";
        detail.remove(QRegularExpression(QStringLiteral("^\\s*<h3[^>]*>.*?</h3>"),
            QRegularExpression::DotMatchesEverythingOption|QRegularExpression::CaseInsensitiveOption));
        detail.replace(QRegularExpression(QStringLiteral("<div\\s+style=['\"][^'\"]*['\"]>")),QStringLiteral("<div>"));
        const QPair<const char*,const char*> colors[]={
            {"#e8e810","#9A5800"},{"#f4550c","#B4233F"},
            {"#01c5e0","#1768B3"},{"#e3dfdc","#164B82"},{"#F0F0F0","#164B82"}};
        for(const auto& color:colors)detail.replace(QLatin1String(color.first),QLatin1String(color.second),Qt::CaseInsensitive);
        return QStringLiteral("<div style='color:#164B82;background-color:#F7FBFF;font-size:14px'>%1</div>").arg(detail);
    }

protected:
    bool eventFilter(QObject* watched,QEvent* event) override {
        if(!m_released && m_fieldsScroll && watched==m_fieldsScroll->viewport() && event->type()==QEvent::Resize)FitFields();
        if(event->type()==QEvent::Resize && (watched==m_result || watched==m_result->viewport()))FitResult();
        return QWidget::eventFilter(watched,event);
    }

private:
    struct BorrowedWidget {
        QPointer<QWidget> widget;QSize minimum,maximum;QSizePolicy policy;
        QString style,text;QFont font;bool hidden;
        QPointer<QWidget> parent;int layoutIndex,layoutStretch;Qt::Alignment alignment;
    };
    void Remember(QWidget* widget) {
        auto button=qobject_cast<QAbstractButton*>(widget);
        auto parentLayout=widget->parentWidget()?widget->parentWidget()->layout():nullptr;
        const int index=parentLayout?parentLayout->indexOf(widget):-1;
        auto box=qobject_cast<QBoxLayout*>(parentLayout);
        m_borrowed.append({widget,widget->minimumSize(),widget->maximumSize(),widget->sizePolicy(),
            widget->styleSheet(),button?button->text():QString(),widget->font(),widget->isHidden(),widget->parentWidget(),
            index,box && index>=0?box->stretch(index):0,index>=0?parentLayout->itemAt(index)->alignment():Qt::Alignment()});
    }
    void FitFields() {
        const int width=qMax(100,m_fieldsScroll->viewport()->width());auto fields=m_fieldsHost->layout();
        const int height=fields->hasHeightForWidth()?fields->heightForWidth(width):fields->sizeHint().height();
        m_fieldsScroll->setFixedHeight(height+2*m_fieldsScroll->frameWidth());
    }
    static QIcon EditIcon() {
        QPixmap pixmap(18,18);pixmap.fill(Qt::transparent);
        QPainter painter(&pixmap);painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(QPen(QColor("#1768B3"),1.4));
        painter.drawLine(3,5,3,15);painter.drawLine(3,15,14,15);
        QPolygonF outline;outline<<QPointF(6,12)<<QPointF(7,8)<<QPointF(13,2)<<QPointF(16,5)<<QPointF(10,11)<<QPointF(6,12);
        painter.drawPolyline(outline);
        painter.drawLine(12,3,15,6);return QIcon(pixmap);
    }
    bool Allowed() const {return !m_allowed || m_allowed();}
    void Changed() {if(m_invalidate)m_invalidate();}
    void Notice(const QString& text) {
        Changed();
        m_result->setHtml(QStringLiteral("<p style='color:#B4233F'>%1</p>").arg(text.toHtmlEscaped()));FitResult();
    }
    void SetMoney(const QString& id,qint64 cents) {
        auto edit=qobject_cast<QLineEdit*>(m_fields.value(id));const QSignalBlocker blocker(edit);
        edit->setText(QString::number(cents/(m_unit==SmartTaxRequest::Yuan?100.0:1000000.0),'f',m_unit==SmartTaxRequest::Yuan?2:6));
    }
    QMap<QString,QWidget*> m_fields;
    QMap<QString,QLabel*> m_labels,m_units;
    SalaryRaiseState* m_state;
    QPointer<QTextBrowser> m_result;
    SmartTaxRequest::Unit m_unit=SmartTaxRequest::Yuan;
    std::function<void()> m_invalidate;
    std::function<bool()> m_allowed;
    QString m_documentStyle;
    QTextOption::WrapMode m_resultWrap;
    Qt::ScrollBarPolicy m_verticalPolicy,m_horizontalPolicy;
    QBoxLayout* m_actionsLayout=nullptr;
    QList<int> m_actionsStretch;
    int m_actionsSpacing=0;
    QList<BorrowedWidget> m_borrowed;
    QWidget* m_fieldsHost=nullptr;
    QPointer<QScrollArea> m_fieldsScroll;
    QPointer<QWidget> m_originalForm;
    bool m_released=false;
    bool m_fitting=false;
};
