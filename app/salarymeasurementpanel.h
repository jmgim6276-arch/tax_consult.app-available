#pragma once

#include "salarymeasurement.h"
#include "computedfieldstyle.h"
#include "dialogs/deductionitemsdialog.h"
#include "dialogs/socialcontributiondialog.h"
#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QFrame>
#include <QGridLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMap>
#include <QPainter>
#include <QPointer>
#include <QPushButton>
#include <QRadioButton>
#include <QSignalBlocker>
#include <QTableWidget>
#include <QTextBrowser>
#include <QTextDocument>
#include <QToolButton>
#include <QVBoxLayout>
#include <functional>

inline QIcon SalaryMeasurementFieldIcon(bool edit)
{
    QPixmap pixmap(40,40);pixmap.setDevicePixelRatio(2);pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);painter.setRenderHint(QPainter::Antialiasing);
    // QPainter already applies the pixmap's device pixel ratio.
    painter.setPen(QPen(QColor("#37668F"),1.5,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));
    if(edit) {
        painter.drawRoundedRect(QRectF(2.5,2.5,11,14),1.5,1.5);
        painter.drawLine(QPointF(5,6),QPointF(10,6));painter.drawLine(QPointF(5,9),QPointF(8,9));
        painter.drawLine(QPointF(10,15),QPointF(17,8));
        painter.drawLine(QPointF(11.5,16.5),QPointF(18.5,9.5));
        painter.drawLine(QPointF(10,15),QPointF(11.5,16.5));
    } else {
        painter.drawEllipse(QRectF(2.5,2.5,15,15));
        QFont font=painter.font();font.setPixelSize(13);font.setBold(true);painter.setFont(font);
        painter.drawText(QRectF(2.5,2,15,16),Qt::AlignCenter,QStringLiteral("?"));
    }
    return QIcon(pixmap);
}

// One persistent, module-private page. It owns its drafts, confirmations and
// independent results; the application shell only supplies authorization/articles.
class SalaryMeasurementPanel : public QWidget
{
public:
    explicit SalaryMeasurementPanel(QWidget* parent=nullptr):QWidget(parent)
    {
        setObjectName("salaryMeasurementPanel");
        setStyleSheet(QStringLiteral(
            "QWidget#salaryMeasurementPanel{background:#FFFFFF;color:#163A5F;}"
            "QLabel,QRadioButton,QCheckBox{color:#163A5F;font-size:14px;}"
            "QLineEdit,QComboBox{background:white;color:#163A5F;border:1px solid #C7D9EE;"
            "border-radius:3px;min-height:25px;padding:0 5px;font-size:14px;}"
            "QLineEdit:focus,QComboBox:focus{border:2px solid #1768B3;padding:0 4px;}"
            "QPushButton{background:#1768B3;color:white;border:1px solid #1768B3;"
            "border-radius:3px;padding:3px 8px;font-size:14px;}"
            "QPushButton:hover{background:#125DA6;}"
            "QPushButton:focus{border:2px solid #4C8DD9;}"
            "QPushButton#salaryClearResults{background:white;color:#1768B3;border:1px solid #C7D9EE;}"
            "QPushButton#salaryArticle{background:transparent;color:#1768B3;border:0;"
            "text-decoration:underline;padding:0;font-size:13px;}"
            "QPushButton:disabled{background:#EAF0F6;color:#596572;border-color:#D3DDE7;}"
            "QPushButton#salaryArticle:disabled{background:transparent;color:#596572;}"
            "QToolButton{background:transparent;border:0;padding:0;}"));
        auto root=new QVBoxLayout(this);root->setContentsMargins(14,8,14,6);root->setSpacing(7);
        auto heading=new QHBoxLayout;heading->setContentsMargins(0,0,0,0);heading->setSpacing(18);
        heading->addStretch();
        auto title=new QLabel(QStringLiteral("计算工资和年终奖要缴纳多少个税"),this);
        title->setObjectName("salaryMeasurementTitle");
        title->setStyleSheet(QStringLiteral("color:#164B82;font-size:18px;font-weight:700;"));
        heading->addWidget(title);
        auto clear=new QPushButton(QStringLiteral("清空以下结果"),this);
        clear->setObjectName("salaryClearResults");clear->setFixedSize(112,26);heading->addWidget(clear);
        heading->addStretch();root->addLayout(heading);
        auto description=new QLabel(QStringLiteral("既可以计算工资和年终奖分别单独计税的缴税情况，也可以计算两者合并计税后的缴税情况"),this);
        description->setObjectName("salaryMeasurementDescription");description->setAlignment(Qt::AlignCenter);
        description->setStyleSheet(QStringLiteral("color:#1768B3;font-size:13px;"));root->addWidget(description);
        auto modes=new QHBoxLayout;modes->setContentsMargins(28,0,0,0);modes->setSpacing(22);
        m_socialMode=new QCheckBox(QStringLiteral("社保缴费基数以实际月工资为准的模式"),this);
        m_bothMode=new QCheckBox(QStringLiteral("社保、公积金缴费基数都以实际月工资为准的模式"),this);
        m_socialMode->setObjectName("salaryLinkedSocial");m_bothMode->setObjectName("salaryLinkedBoth");
        modes->addWidget(m_socialMode);modes->addWidget(m_bothMode);modes->addStretch();root->addLayout(modes);
        connect(m_socialMode,&QCheckBox::clicked,this,[this](bool checked){SelectMode(checked?1:0);});
        connect(m_bothMode,&QCheckBox::clicked,this,[this](bool checked){SelectMode(checked?2:0);});
        auto wageGrid=new QGridLayout;wageGrid->setContentsMargins(0,0,0,0);
        wageGrid->setHorizontalSpacing(5);wageGrid->setVerticalSpacing(4);
        wageGrid->setColumnMinimumWidth(0,270);wageGrid->setColumnStretch(1,1);
        auto incomeChoices=new QWidget(this);auto choices=new QHBoxLayout(incomeChoices);
        choices->setContentsMargins(0,0,0,0);choices->setSpacing(5);
        auto required=new QLabel(QStringLiteral("*"),incomeChoices);required->setStyleSheet("color:#B4233F;");choices->addWidget(required);
        m_monthly=new QRadioButton(QStringLiteral("税前月平均工资"),incomeChoices);
        m_annual=new QRadioButton(QStringLiteral("全年总收入"),incomeChoices);
        m_monthly->setObjectName("salaryIncomeMonthly");m_annual->setObjectName("salaryIncomeAnnual");m_annual->setChecked(true);
        choices->addWidget(m_monthly);choices->addWidget(m_annual);choices->addStretch();
        m_inputs["salary"]=MoneyField("salary",QStringLiteral("全年工资总收入（不含另填的年终奖）"));
        AddRow(wageGrid,0,incomeChoices,m_inputs["salary"],"salary",false);
        for(const auto& field:QList<QPair<QString,QString>>{
                {"social",QStringLiteral("每月社保个人承担金额")},
                {"fund",QStringLiteral("每月公积金个人承担金额")},
                {"special",QStringLiteral("每月专项附加扣除总额")}}) {
            auto label=new QLabel(field.second,this);label->setContentsMargins(24,0,0,0);
            auto input=MoneyField(field.first,field.second);m_inputs[field.first]=input;label->setBuddy(input);
            AddRow(wageGrid,field.first=="social"?1:field.first=="fund"?2:3,label,input,field.first,field.first!="fund");
            if(field.first=="fund")input->setToolTip(QStringLiteral("选填，留空按 0；双联动模式由程序计算。"));
        }
        m_monthsRow=new QWidget(this);auto monthLayout=new QHBoxLayout(m_monthsRow);
        monthLayout->setContentsMargins(0,0,0,0);monthLayout->setSpacing(5);
        auto monthLabel=new QLabel(QStringLiteral("工资一年发放总月份数"),m_monthsRow);
        monthLabel->setContentsMargins(24,0,0,0);monthLabel->setFixedWidth(270);monthLayout->addWidget(monthLabel);
        auto months=new QComboBox(m_monthsRow);months->setObjectName("smartTaxInput_months");
        months->setAccessibleName(monthLabel->text());for(int month=1;month<=12;++month)months->addItem(QString::number(month),month);
        months->setCurrentIndex(11);m_inputs["months"]=months;monthLayout->addWidget(months,1);
        auto monthUnit=new QLabel(QStringLiteral("月"),m_monthsRow);monthUnit->setFixedWidth(24);monthLayout->addWidget(monthUnit);
        auto monthAction=new QWidget(m_monthsRow);monthAction->setFixedWidth(24);monthLayout->addWidget(monthAction);
        wageGrid->addWidget(m_monthsRow,4,0,1,4);m_monthsRow->hide();root->addLayout(wageGrid);
        auto wageArea=new QHBoxLayout;wageArea->setSpacing(5);
        auto wageActions=new QWidget(this);wageActions->setFixedWidth(270);
        auto wageActionLayout=new QVBoxLayout(wageActions);wageActionLayout->setContentsMargins(18,2,18,2);wageActionLayout->setSpacing(4);
        auto wageButton=new QPushButton(QStringLiteral("工资单独计税个税测算"),wageActions);wageButton->setObjectName("salaryCalculateWage");
        wageActionLayout->addWidget(wageButton);wageActionLayout->addWidget(Article(QStringLiteral("工资个税如何计算"),"article-1-5",wageActions));
        m_monthTable=new QPushButton(QStringLiteral("查看逐月缴税情况"),wageActions);m_monthTable->setObjectName("salaryMonthlyDetails");
        m_monthTable->setStyleSheet(QStringLiteral("background:transparent;color:#1768B3;border:0;text-decoration:underline;padding:0;font-size:13px;"));
        m_monthTable->setEnabled(false);wageActionLayout->addWidget(m_monthTable);wageArea->addWidget(wageActions);
        m_wageBrowser=Result("salaryWageResult",92);wageArea->addWidget(m_wageBrowser,1);root->addLayout(wageArea);
        root->addWidget(Divider());
        auto bonusGrid=new QGridLayout;bonusGrid->setContentsMargins(0,0,0,0);bonusGrid->setHorizontalSpacing(5);
        bonusGrid->setColumnMinimumWidth(0,270);bonusGrid->setColumnStretch(1,1);
        auto bonusLabel=new QLabel(QStringLiteral("* 年终奖发放金额"),this);bonusLabel->setContentsMargins(0,0,0,0);
        m_inputs["bonus"]=MoneyField("bonus",QStringLiteral("全年一次性奖金发放金额"));bonusLabel->setBuddy(m_inputs["bonus"]);
        AddRow(bonusGrid,0,bonusLabel,m_inputs["bonus"],"bonus",false);root->addLayout(bonusGrid);
        auto bonusArea=new QHBoxLayout;bonusArea->setSpacing(5);
        auto bonusActions=new QWidget(this);bonusActions->setFixedWidth(270);
        auto bonusActionLayout=new QVBoxLayout(bonusActions);bonusActionLayout->setContentsMargins(18,2,18,2);bonusActionLayout->setSpacing(4);
        auto bonusButton=new QPushButton(QStringLiteral("年终奖单独计税个税测算"),bonusActions);bonusButton->setObjectName("salaryCalculateBonus");
        bonusActionLayout->addWidget(bonusButton);bonusActionLayout->addWidget(Article(QStringLiteral("年终奖个税如何计算"),"article-1-6",bonusActions));
        bonusActionLayout->addWidget(Article(QStringLiteral("年终奖“雷区”是什么"),"article-1-8",bonusActions));bonusArea->addWidget(bonusActions);
        m_bonusBrowser=Result("salaryBonusResult",92);bonusArea->addWidget(m_bonusBrowser,1);root->addLayout(bonusArea);
        root->addWidget(Divider());
        auto comparisonButton=new QPushButton(QStringLiteral("以上工资＋年终奖采取合并计税测算"),this);
        comparisonButton->setObjectName("salaryCalculateCombined");comparisonButton->setFixedHeight(30);root->addWidget(comparisonButton);
        m_comparisonBrowser=Result("salaryCombinedResult",102);root->addWidget(m_comparisonBrowser,1);
        auto footer=new QHBoxLayout;footer->setSpacing(10);
        for(const auto& article:QList<QPair<QString,QString>>{
                {QStringLiteral("年终奖合并与单独计税的区别"),"article-1-7"},
                {QStringLiteral("年终奖何时应“合并计税”？"),"article-1-7"},
                {QStringLiteral("年终奖如何单独计税？"),"article-1-6"},
                {QStringLiteral("汇算清缴退个税？"),"article-1-4"},
                {QStringLiteral("汇算清缴补个税？"),"article-1-3"}})
            footer->addWidget(Article(article.first,article.second,this),1);
        root->addLayout(footer);
        m_error=new QLabel(this);m_error->setObjectName("salaryMeasurementError");m_error->setWordWrap(true);
        m_error->setStyleSheet(QStringLiteral("color:#B4233F;font-size:13px;"));m_error->hide();root->addWidget(m_error);
        connect(clear,&QPushButton::clicked,this,[this](){ClearResults();});
        connect(wageButton,&QPushButton::clicked,this,[this](){CalculateWage();});
        connect(bonusButton,&QPushButton::clicked,this,[this](){CalculateBonus();});
        connect(comparisonButton,&QPushButton::clicked,this,[this](){CalculateCombined();});
        connect(m_monthTable,&QPushButton::clicked,this,[this](){OpenMonthlyDetails();});
        connect(m_monthly,&QRadioButton::clicked,this,[this](){IncomeModeChanged();});
        connect(m_annual,&QRadioButton::clicked,this,[this](){IncomeModeChanged();});
        connect(months,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){InvalidateWage();});
        for(const QString& key:QStringList{"salary","social","fund","special","bonus"}) {
            auto input=qobject_cast<QLineEdit*>(m_inputs[key]);
            connect(input,&QLineEdit::textChanged,this,[this,key](){
                if(key=="bonus"){m_bonus=SalaryMeasurement::Bonus();Empty(m_bonusBrowser);InvalidateComparison();Publish();}
                else {
                    if(key=="special") {
                        m_deductions=DeductionSnapshot();ComputedFieldStyle::Manual(qobject_cast<QLineEdit*>(m_inputs["special"]));
                    }
                    InvalidateWage();if(key=="salary")RefreshComputed();
                }
            });
            connect(input,&QLineEdit::returnPressed,this,[this,key](){key=="bonus"?CalculateBonus():CalculateWage();});
        }
        RefreshComputed();
    }

    std::function<bool()> authorized;
    std::function<void(const QString&)> openArticle;
    std::function<bool(const QString&)> hasArticle;
    std::function<void(const QString&)> resultChanged;
    QMap<QString,QWidget*> Inputs() const { return m_inputs; }
    void RefreshArticleAvailability()
    {
        for(auto item=m_articles.constBegin();item!=m_articles.constEnd();++item) {
            const bool available=hasArticle && hasArticle(item.value());item.key()->setEnabled(available);
            item.key()->setToolTip(available?QStringLiteral("打开文库中的对应文章"):QStringLiteral("当前资料包未提供此文章。"));
        }
    }
    void ClearResults()
    {
        m_wage=SalaryMeasurement::Wage();m_bonus=SalaryMeasurement::Bonus();m_comparison=SalaryMeasurement::Comparison();
        Empty(m_wageBrowser);Empty(m_bonusBrowser);Empty(m_comparisonBrowser);m_monthTable->setEnabled(false);
        m_error->hide();if(m_monthDialog)m_monthDialog->close();Publish();
    }
    void ResetInputs()
    {
        ClearResults();m_linked=0;m_socialRules=SocialContributionRules();m_deductions=DeductionSnapshot();
        for(const QString& key:QStringList{"salary","social","fund","special","bonus"}) {
            auto edit=qobject_cast<QLineEdit*>(m_inputs[key]);const QSignalBlocker blocker(edit);edit->clear();
        }
        auto months=qobject_cast<QComboBox*>(m_inputs["months"]);
        {const QSignalBlocker blocker(months);months->setCurrentIndex(11);}
        m_wan=false;for(auto unit:m_moneyUnits)unit->setText(QStringLiteral("元"));
        ComputedFieldStyle::Manual(qobject_cast<QLineEdit*>(m_inputs["special"]));
        m_annual->setChecked(true);RestoreModeChecks();IncomeModeChanged();
    }
    bool ChangeUnit(bool wan,QString* error=nullptr)
    {
        if(wan==m_wan)return true;
        QMap<QString,qint64> values;
        for(const QString& key:QStringList{"salary","social","fund","special","bonus"}) {
            const auto edit=qobject_cast<QLineEdit*>(m_inputs[key]);if(edit->text().trimmed().isEmpty())continue;
            qint64 value=0;if(!SalaryMeasurement::ParseMoney(edit->text(),m_wan,false,&value)) {
                if(error)*error=QStringLiteral("请先修正金额并精确到分，再切换单位。");return false;
            }
            values[key]=value;
        }
        m_wan=wan;
        for(auto item=values.constBegin();item!=values.constEnd();++item)SetMoney(item.key(),item.value());
        for(auto label:m_moneyUnits)label->setText(wan?QStringLiteral("万元"):QStringLiteral("元"));
        ClearResults();RefreshComputed();return true;
    }
    void CalculateWage()
    {
        if(!Allowed())return;InvalidateWage();SalaryMeasurement::Input input;if(!ReadWage(&input))return;
        const auto result=SalaryMeasurement::CalculateWage(input);
        if(!result.ok){Fail(result.error,result.field);return;}
        SetWage(result);Publish();
    }
    void CalculateBonus()
    {
        if(!Allowed())return;m_bonus=SalaryMeasurement::Bonus();Empty(m_bonusBrowser);InvalidateComparison();Publish();
        qint64 bonus=0;if(!ReadMoney("bonus",false,&bonus))return;
        const auto result=SalaryMeasurement::CalculateBonus(bonus);
        if(!result.ok){Fail(result.error,"bonus");return;}
        SetBonus(result);Publish();
    }
    void CalculateCombined()
    {
        if(!Allowed())return;ClearResults();SalaryMeasurement::Input input;
        if(!ReadWage(&input) || !ReadMoney("bonus",false,&input.bonus))return;
        const auto result=SalaryMeasurement::CalculateComparison(input);
        if(!result.ok){Fail(result.error,result.field);return;}
        SetWage(result.wage);SetBonus(result.bonus);m_comparison=result;
        const qint64 difference=result.mergedTax-result.separateTax;
        const QString conclusion=difference==0?
            QStringLiteral("【合并计税】与【单独计税】的个税相同（精确到分）"):
            QStringLiteral("<b class=\"separate\">【%1】</b>的个税比<b>【%2】</b>省：<b class=\"net\">%3</b>元")
                .arg(difference>0?QStringLiteral("单独计税"):QStringLiteral("合并计税"),
                     difference>0?QStringLiteral("合并计税"):QStringLiteral("单独计税"),Money(qAbs(difference)));
        Show(m_comparisonBrowser,QStringLiteral("<p><b>【合并计税】</b>的个税：<b>%1</b>元，税负率：<b class=\"rate\">%2%</b>，最终到手：<b>%3</b>元</p>"
            "<p>工资和年终奖分别<b>【单独计税】</b>的个税相加为：<b>%4</b>元<span class=\"detail\">(=%5+%6)</span>，最终到手：<b>%7</b>元</p><p>%8</p>")
            .arg(Money(result.mergedTax),Rate(result.mergedTax,result.wage.gross+result.bonus.gross),Money(result.mergedNet),
                 Money(result.separateTax),Money(result.wage.tax),Money(result.bonus.tax),Money(result.separateNet),conclusion));
        Publish();
    }
    QString ResultHtml() const
    {
        QStringList sections;
        if(m_wage.ok)sections<<QStringLiteral("<h2>工资单独计税</h2>")+m_wageBrowser->property("resultBody").toString();
        if(m_bonus.ok)sections<<QStringLiteral("<h2>年终奖单独计税</h2>")+m_bonusBrowser->property("resultBody").toString();
        if(m_comparison.ok)sections<<QStringLiteral("<h2>工资与年终奖比较</h2>")+m_comparisonBrowser->property("resultBody").toString();
        if(sections.isEmpty())return QString();
        return QStringLiteral("<!doctype html><html><head><meta charset=\"utf-8\"><style>body{font-family:'Microsoft YaHei UI';"
            "color:#163A5F;background:white;}h2{color:#164B82;}p{line-height:1.6;}</style></head><body>")+
            sections.join(QStringLiteral("\n"))+QStringLiteral("</body></html>");
    }

private:
    QLineEdit* MoneyField(const QString& key,const QString& name)
    {
        auto field=new QLineEdit(this);field->setObjectName("smartTaxInput_"+key);
        field->setAccessibleName(name);field->setMaxLength(32);field->setMinimumWidth(140);field->setFixedHeight(28);return field;
    }
    void AddRow(QGridLayout* grid,int row,QWidget* label,QWidget* input,const QString& key,bool edit)
    {
        grid->addWidget(label,row,0);grid->addWidget(input,row,1);
        auto unit=new QLabel(QStringLiteral("元"),this);unit->setObjectName("salaryUnit_"+key);unit->setFixedWidth(24);
        m_moneyUnits<<unit;grid->addWidget(unit,row,2);
        auto actionSlot=new QWidget(this);actionSlot->setObjectName("salaryActionSlot_"+key);actionSlot->setFixedWidth(24);
        auto actionLayout=new QHBoxLayout(actionSlot);actionLayout->setContentsMargins(0,0,0,0);actionLayout->setSpacing(0);
        if(edit || key=="salary") {
            auto action=new QToolButton(actionSlot);action->setObjectName("salaryFieldHelp_"+key);
            action->setIcon(SalaryMeasurementFieldIcon(edit));action->setIconSize(QSize(20,20));action->setFixedSize(24,28);
            action->setAccessibleName(key=="social"?QStringLiteral("编辑社保公积金缴纳设置"):
                key=="special"?QStringLiteral("编辑扣除项"):QStringLiteral("查看工资收入口径"));
            action->setToolTip(action->accessibleName());actionLayout->addWidget(action);
            connect(action,&QToolButton::clicked,this,[this,key](){
                if(key=="social")ConfigureSocial(m_linked);else if(key=="special")ConfigureDeductions();
                else if(Allowed() && openArticle)openArticle("article-1-5");
            });
        }
        grid->addWidget(actionSlot,row,3);
    }
    QPushButton* Article(const QString& title,const QString& id,QWidget* parent)
    {
        auto button=new QPushButton(title,parent);button->setObjectName("salaryArticle");button->setProperty("resourceId",id);
        button->setCursor(Qt::PointingHandCursor);button->setFixedHeight(22);button->setEnabled(false);m_articles[button]=id;
        connect(button,&QPushButton::clicked,this,[this,id](){if(Allowed() && openArticle)openArticle(id);});return button;
    }
    QTextBrowser* Result(const QString& name,int height)
    {
        auto browser=new QTextBrowser(this);browser->setObjectName(name);browser->setAccessibleName(name=="salaryWageResult"?
            QStringLiteral("工资单独计税结果"):name=="salaryBonusResult"?QStringLiteral("年终奖单独计税结果"):QStringLiteral("合并计税与分别计税比较结果"));
        browser->setMinimumHeight(height);browser->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);
        browser->setOpenExternalLinks(false);browser->setFrameShape(QFrame::NoFrame);browser->document()->setDocumentMargin(7);
        Empty(browser);return browser;
    }
    QWidget* Divider()
    {
        auto line=new QFrame(this);line->setFixedHeight(1);line->setStyleSheet("background:#C7D9EE;border:0;");return line;
    }
    static QString Money(qint64 cents) { return QString::number(double(cents)/100.0,'f',2); }
    static QString Rate(qint64 tax,qint64 gross) { return QString::number(gross?double(tax)/gross*100.0:0,'f',2); }
    static void Empty(QTextBrowser* browser)
    {
        browser->clear();browser->setProperty("resultBody",QString());
        browser->setStyleSheet(QStringLiteral("QTextBrowser{background:white;color:#163A5F;border:1px solid #8FBCEB;font-size:14px;}"));
    }
    static void Show(QTextBrowser* browser,const QString& html)
    {
        browser->setProperty("resultBody",html);
        browser->setStyleSheet(QStringLiteral("QTextBrowser{background:#103D6B;color:#FFFFFF;border:1px solid #1768B3;font-size:14px;}"));
        browser->setHtml(QStringLiteral("<html><head><style>body{color:#fff;font-family:'Microsoft YaHei UI';font-size:14px;}"
            "p{margin:2px 0;}b{color:#FFE08A;}b.rate{color:#FFC18C;}b.net{color:#FFFFFF;}"
            "b.separate,span.detail{color:#8CCFFF;}</style></head><body>")+html+QStringLiteral("</body></html>"));
        browser->moveCursor(QTextCursor::Start);
    }
    void SetWage(const SalaryMeasurement::Wage& wage)
    {
        m_wage=wage;m_error->hide();m_monthTable->setEnabled(true);
        if(m_linked>0)SetMoney("social",wage.social);if(m_linked==2)SetMoney("fund",wage.fund);
        Show(m_wageBrowser,QStringLiteral("<p>总个税：<b>%1</b>元<span class=\"detail\">(应纳税所得额：%2元)</span>，税负率：<b class=\"rate\">%3%</b></p>"
            "<p>总到手：<b class=\"net\">%4</b>元</p><p>平均每月个税：<span class=\"detail\">%5</span>元，平均每月到手：<b class=\"net\">%6</b>元</p>")
            .arg(Money(wage.tax),Money(wage.taxable),Rate(wage.tax,wage.gross),Money(wage.net),
                QString::number(double(wage.tax)/100/wage.months,'f',2),QString::number(double(wage.net)/100/wage.months,'f',2)));
    }
    void SetBonus(const SalaryMeasurement::Bonus& bonus)
    {
        m_bonus=bonus;m_error->hide();
        const QString note=bonus.comparisonBonus>0?
            QStringLiteral("年终奖处于原版标记的“雷区”；可比较发放 %1 元时的税后金额。<br>该金额的税后奖金：%2 元。")
                .arg(Money(bonus.comparisonBonus),Money(SalaryMeasurement::CalculateBonus(bonus.comparisonBonus).net)):
            QStringLiteral("年终奖发放金额未踩中“雷区”<br>可直接发放");
        Show(m_bonusBrowser,QStringLiteral("<p>个税：<b>%1</b>元，税负率：<b class=\"rate\">%2%</b>，到手：<b class=\"net\">%3</b>元</p><p>%4</p>")
            .arg(Money(bonus.tax),Rate(bonus.tax,bonus.gross),Money(bonus.net),note));
    }
    bool Allowed()
    {
        if(!authorized || authorized())return true;
        Fail(QStringLiteral("智能算税当前无有效权限，请重新连接账号。"),QString());return false;
    }
    void Fail(const QString& error,const QString& field)
    {
        m_error->setText(error);m_error->show();if(m_inputs.value(field))m_inputs[field]->setFocus();
    }
    bool ReadMoney(const QString& key,bool optional,qint64* value)
    {
        if(SalaryMeasurement::ParseMoney(qobject_cast<QLineEdit*>(m_inputs[key])->text(),m_wan,optional,value))return true;
        Fail(QStringLiteral("%1请填写有效非负金额并精确到分（元 2 位／万元 6 位小数）。").arg(m_inputs[key]->accessibleName()),key);return false;
    }
    bool ReadWage(SalaryMeasurement::Input* input)
    {
        if(!ReadMoney("salary",false,&input->income) || !ReadMoney("social",true,&input->social) ||
           !ReadMoney("fund",true,&input->fund) || !ReadMoney("special",true,&input->special))return false;
        input->annual=m_annual->isChecked();input->months=qobject_cast<QComboBox*>(m_inputs["months"])->currentData().toInt();
        input->linked=m_linked;input->socialRules=m_socialRules;input->deductions=m_deductions;return true;
    }
    void SetMoney(const QString& key,qint64 cents)
    {
        auto field=qobject_cast<QLineEdit*>(m_inputs[key]);const QSignalBlocker blocker(field);
        field->setText(QString::number(double(cents)/(m_wan?1000000.0:100.0),'f',m_wan?6:2));
    }
    void InvalidateComparison() { m_comparison=SalaryMeasurement::Comparison();Empty(m_comparisonBrowser);m_error->hide(); }
    void InvalidateWage()
    {
        m_wage=SalaryMeasurement::Wage();Empty(m_wageBrowser);m_monthTable->setEnabled(false);
        if(m_monthDialog)m_monthDialog->close();InvalidateComparison();Publish();
    }
    void Publish() { if(resultChanged)resultChanged(ResultHtml()); }
    void IncomeModeChanged()
    {
        m_monthsRow->setVisible(m_monthly->isChecked());m_inputs["salary"]->setAccessibleName(m_monthly->isChecked()?
            QStringLiteral("税前月平均工资"):QStringLiteral("全年工资总收入（不含另填的年终奖）"));
        m_inputs["salary"]->setToolTip(m_inputs["salary"]->accessibleName());InvalidateWage();RefreshComputed();
    }
    void RestoreModeChecks()
    {
        const QSignalBlocker social(m_socialMode),both(m_bothMode);
        m_socialMode->setChecked(m_linked==1);m_bothMode->setChecked(m_linked==2);
    }
    void SelectMode(int mode)
    {
        if(!Allowed()){RestoreModeChecks();return;}
        if(mode>0){ConfigureSocial(mode);return;}
        m_linked=0;RestoreModeChecks();InvalidateWage();RefreshComputed();
    }
    void ConfigureSocial(int requestedMode)
    {
        if(!Allowed()){RestoreModeChecks();return;}
        SocialContributionDialog dialog(m_socialRules,this);
        if(dialog.exec()!=QDialog::Accepted){RestoreModeChecks();return;}
        m_socialRules=dialog.Selection();
        if(requestedMode==0) {
            const auto preview=SocialContribution::Calculate(m_socialRules,0);
            SetMoney("social",preview.employeeSocial);SetMoney("fund",preview.employeeHousing);
        }
        if(requestedMode==1 && m_linked==2)qobject_cast<QLineEdit*>(m_inputs["fund"])->clear();
        m_linked=requestedMode;RestoreModeChecks();InvalidateWage();RefreshComputed();
    }
    void RefreshComputed()
    {
        auto social=qobject_cast<QLineEdit*>(m_inputs["social"]);auto fund=qobject_cast<QLineEdit*>(m_inputs["fund"]);
        if(m_linked==0) {
            ComputedFieldStyle::Manual(social);ComputedFieldStyle::Manual(fund);
            social->setAccessibleDescription(QStringLiteral("个人每月社保，留空按 0"));
            fund->setAccessibleDescription(QStringLiteral("个人每月公积金，留空按 0"));return;
        }
        QString error;const bool configured=m_socialRules.IsValid() && SocialContribution::IsCurrent(m_socialRules,&error);
        qint64 income=0;const bool hasIncome=SalaryMeasurement::ParseMoney(qobject_cast<QLineEdit*>(m_inputs["salary"])->text(),m_wan,false,&income) && income>0;
        const auto state=!configured?ComputedFieldStyle::Missing:hasIncome?ComputedFieldStyle::Calculated:ComputedFieldStyle::Ready;
        ComputedFieldStyle::Apply(social,state);if(m_linked==2)ComputedFieldStyle::Apply(fund,state);else ComputedFieldStyle::Manual(fund);
        if(configured && hasIncome) {
            const auto result=SocialContribution::Calculate(m_socialRules,double(income)/(m_annual->isChecked()?1200.0:100.0));
            SetMoney("social",result.employeeSocial);if(m_linked==2)SetMoney("fund",result.employeeHousing);
        } else {
            const QSignalBlocker socialBlock(social),fundBlock(fund);social->clear();if(m_linked==2)fund->clear();
        }
        social->setPlaceholderText(QString());fund->setPlaceholderText(QString());
        social->setAccessibleDescription(QStringLiteral("由已确认地区规则与本页月工资计算，只读"));
        fund->setAccessibleDescription(m_linked==2?QStringLiteral("由已确认地区规则与本页月工资计算，只读"):QStringLiteral("选填，留空按 0"));
    }
    void ConfigureDeductions()
    {
        if(!Allowed())return;DeductionItemsDialog dialog(m_deductions,this);
        if(dialog.exec()!=QDialog::Accepted)return;
        m_deductions=dialog.Selection();SetMoney("special",m_deductions.result.monthlySpecialCents);
        InvalidateWage();ComputedFieldStyle::Apply(qobject_cast<QLineEdit*>(m_inputs["special"]),ComputedFieldStyle::Ready,false);
    }
    void OpenMonthlyDetails()
    {
        if(!Allowed() || !m_wage.ok)return;
        const auto details=SalaryMeasurement::MonthlyDetails(m_wage);
        if(!details.ok){Fail(details.error,QString());return;}
        if(m_monthDialog){m_monthDialog->show();m_monthDialog->raise();return;}
        auto dialog=new QDialog(this);m_monthDialog=dialog;dialog->setObjectName("salaryMonthlyDialog");
        dialog->setAttribute(Qt::WA_DeleteOnClose);dialog->setWindowTitle(QStringLiteral("本页工资方案的逐月累计预扣明细"));dialog->resize(920,555);
        auto layout=new QVBoxLayout(dialog);
        auto note=new QLabel(QStringLiteral("按本页工资方案等额发薪，年收入的余分在末月调平；仅显示居民个人同一单位累计预扣，不含年终奖。"),dialog);
        note->setWordWrap(true);layout->addWidget(note);
        if(m_wage.annualCertificate>0) {
            auto certificate=new QLabel(QStringLiteral("本方案有年度一次性证书扣除，但尚未指定其申报月份；本月表暂不分配该扣除，年度测算与预扣合计可能不同。"),dialog);
            certificate->setWordWrap(true);layout->addWidget(certificate);
        }
        if(m_wage.hasAnnualMedical) {
            auto medical=new QLabel(QStringLiteral("本方案含年度大病医疗扣除，仅在年度测算中扣除，不计入工资月度预扣；二者税额可能不同。"),dialog);
            medical->setWordWrap(true);layout->addWidget(medical);
        }
        auto table=new QTableWidget(details.rows.size(),8,dialog);table->setObjectName("salaryMonthlyTable");
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);table->verticalHeader()->hide();
        table->setHorizontalHeaderLabels({QStringLiteral("月份"),QStringLiteral("税前工资"),QStringLiteral("个人社保"),QStringLiteral("个人公积金"),
            QStringLiteral("累计应税所得"),QStringLiteral("本月预扣税"),QStringLiteral("累计预扣税"),QStringLiteral("税后到手")});
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        for(int index=0;index<details.rows.size();++index) {
            const auto row=details.rows[index];const QStringList cells={QString::number(row.month),Money(row.gross),Money(m_wage.social),Money(m_wage.fund),
                Money(row.taxable),Money(row.tax),Money(row.cumulativePaid),Money(row.net)};
            for(int column=0;column<cells.size();++column)table->setItem(index,column,new QTableWidgetItem(cells[column]));
        }
        layout->addWidget(table,1);
        auto summary=new QLabel(QStringLiteral("工资合计：%1 元　累计预扣：%2 元　税后到手：%3 元")
            .arg(Money(details.totals.gross),Money(details.totals.paid),Money(details.totals.gross-details.totals.social-details.totals.paid)),dialog);
        layout->addWidget(summary);auto close=new QPushButton(QStringLiteral("关闭"),dialog);layout->addWidget(close,0,Qt::AlignRight);
        connect(close,&QPushButton::clicked,dialog,&QDialog::close);dialog->show();
    }

    QMap<QString,QWidget*> m_inputs;
    QMap<QPushButton*,QString> m_articles;
    QList<QLabel*> m_moneyUnits;
    QCheckBox *m_socialMode,*m_bothMode;
    QRadioButton *m_monthly,*m_annual;
    QWidget* m_monthsRow;
    QTextBrowser *m_wageBrowser,*m_bonusBrowser,*m_comparisonBrowser;
    QPushButton* m_monthTable;
    QLabel* m_error;
    QPointer<QDialog> m_monthDialog;
    int m_linked=0;
    bool m_wan=false;
    SocialContributionRules m_socialRules;
    DeductionSnapshot m_deductions;
    SalaryMeasurement::Wage m_wage;
    SalaryMeasurement::Bonus m_bonus;
    SalaryMeasurement::Comparison m_comparison;
};
