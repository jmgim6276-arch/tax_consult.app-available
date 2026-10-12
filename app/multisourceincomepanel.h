#pragma once

#include "smarttaxengine.h"
#include "dialogs/socialcontributiondialog.h"
#include "dialogs/deductionitemsdialog.h"
#include <QButtonGroup>
#include <QComboBox>
#include <QGridLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPointer>
#include <QRadioButton>
#include <QRegularExpression>
#include <QSignalBlocker>
#include <QTextDocument>
#include <QTextBrowser>
#include <QScrollBar>
#include <QToolButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <functional>
#include <cmath>

// Original UI snapshot supplied by the user on 2026-10-12 (140222 / 140232).
// These are source-parity values, not a claim of current statutory rates.
// Provenance and screenshot fingerprints: docs/ui-redesign/MULTI_SOURCE_INCOME_QT.md.
class MultiSourceMinimumWageDialog : public QDialog
{
public:
    struct RegionRow { QString region; int tiers[4]; };
    static const QList<RegionRow>& Rows()
    {
        static const QList<RegionRow> rows={
            {QStringLiteral("北京"),{2540,0,0,0}},
            {QStringLiteral("天津"),{2510,0,0,0}},
            {QStringLiteral("河北"),{2200,2000,1800,0}},
            {QStringLiteral("山西"),{2150,2050,1950,0}},
            {QStringLiteral("内蒙古"),{2270,2200,2140,0}},
            {QStringLiteral("辽宁"),{2100,1900,1700,0}},
            {QStringLiteral("吉林"),{2120,1920,1780,0}},
            {QStringLiteral("黑龙江"),{2080,1850,1750,0}},
            {QStringLiteral("上海"),{2740,0,0,0}},
            {QStringLiteral("江苏"),{2490,2260,2010,0}},
            {QStringLiteral("浙江"),{2490,2260,2010,0}},
            {QStringLiteral("安徽"),{2320,2170,2100,2000}},
            {QStringLiteral("福建"),{2265,2195,2045,1895}},
            {QStringLiteral("江西"),{2000,1870,1740,0}},
            {QStringLiteral("山东"),{2400,2210,2020,0}},
            {QStringLiteral("河南"),{2100,2000,1800,0}},
            {QStringLiteral("湖北"),{2210,1950,1800,0}},
            {QStringLiteral("湖南"),{2200,2000,1800,0}},
            {QStringLiteral("广东"),{2500,2080,1850,1750}},
            {QStringLiteral("深圳"),{2520,0,0,0}},
            {QStringLiteral("广西"),{2200,2040,1870,0}},
            {QStringLiteral("海南"),{2010,1850,0,0}},
            {QStringLiteral("重庆"),{2330,2200,0,0}},
            {QStringLiteral("四川"),{2330,2200,0,0}},
            {QStringLiteral("贵州"),{2130,1980,1890,0}},
            {QStringLiteral("云南"),{2170,2020,1870,0}},
            {QStringLiteral("西藏"),{2100,0,0,0}},
            {QStringLiteral("陕西"),{2160,2050,1950,0}},
            {QStringLiteral("甘肃"),{2020,1960,1910,1850}},
            {QStringLiteral("青海"),{2080,0,0,0}},
            {QStringLiteral("宁夏"),{2335,2080,0,0}},
            {QStringLiteral("新疆"),{2070,1890,1750,0}}
        };
        return rows;
    }

    explicit MultiSourceMinimumWageDialog(const QString& selectedRegion,QWidget* parent=nullptr)
        : QDialog(parent)
    {
        setObjectName("multiSourceMinimumWageDialog");
        setWindowTitle(QStringLiteral("各地最低月工资标准，请选择所在地区"));
        resize(860,619);setMinimumSize(600,400);
        setStyleSheet(QStringLiteral(
            "QDialog#multiSourceMinimumWageDialog{background:#F7FBFF;}"
            "QLabel{color:#163A5F;background:transparent;font-size:14px;}"
            "QTableWidget{background:white;alternate-background-color:#EDF4FB;"
            "color:#163A5F;gridline-color:#C7D9EE;border:1px solid #C7D9EE;font-size:16px;}"
            "QTableWidget::item:selected{background:#1768B3;color:white;}"
            "QHeaderView::section{background:#164B82;color:white;border:1px solid #C7D9EE;"
            "padding:3px;font-size:16px;}"));
        auto layout=new QVBoxLayout(this);layout->setContentsMargins(8,8,8,8);layout->setSpacing(8);
        m_selected=new QLabel(this);m_selected->setObjectName("multiSourceMinimumRegion");
        m_selected->setTextFormat(Qt::PlainText);layout->addWidget(m_selected);
        auto notice=new QLabel(QStringLiteral("注意：直接在某条记录上双击，即表示选择为该地区，最低工资将以此地的“第一档”最低月工资为准（单位：元）"),this);
        notice->setWordWrap(true);layout->addWidget(notice);
        m_table=new QTableWidget(Rows().size(),5,this);m_table->setObjectName("multiSourceMinimumTable");
        m_table->setHorizontalHeaderLabels({QStringLiteral("地区"),QStringLiteral("第一档"),
            QStringLiteral("第二档"),QStringLiteral("第三档"),QStringLiteral("第四档")});
        m_table->verticalHeader()->hide();m_table->verticalHeader()->setDefaultSectionSize(25);
        m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        m_table->horizontalHeader()->setSectionsClickable(false);
        m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
        m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
        m_table->setSelectionMode(QAbstractItemView::SingleSelection);
        m_table->setAlternatingRowColors(true);m_table->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        int initial=-1;
        for(int row=0;row<Rows().size();++row) {
            const RegionRow& record=Rows()[row];
            if(record.region==selectedRegion)initial=row;
            for(int column=0;column<5;++column) {
                const QString text=column==0?record.region:record.tiers[column-1]>0?QString::number(record.tiers[column-1]):QString();
                auto item=new QTableWidgetItem(text);item->setTextAlignment(Qt::AlignCenter);m_table->setItem(row,column,item);
            }
        }
        layout->addWidget(m_table,1);
        connect(m_table,&QTableWidget::currentCellChanged,this,[this](int row,int,int,int){ShowRegion(row);});
        connect(m_table,&QTableWidget::cellDoubleClicked,this,[this](int row,int){
            if(row<0 || row>=Rows().size())return;
            m_confirmedRow=row;ShowRegion(row);accept();
        });
        if(initial>=0) {m_table->setCurrentCell(initial,0);m_table->scrollToItem(m_table->item(initial,0));}
        else ShowRegion(-1);
    }
    QString SelectedRegion() const { return m_confirmedRow<0?QString():Rows()[m_confirmedRow].region; }
    double SelectedMinimumYuan() const { return m_confirmedRow<0?0:Rows()[m_confirmedRow].tiers[0]; }
private:
    void ShowRegion(int row)
    {
        m_selected->setText(QStringLiteral("您选择的地区是： ")+
            (row>=0 && row<Rows().size()?Rows()[row].region:QStringLiteral("未选择")));
    }
    QLabel* m_selected=nullptr;
    QTableWidget* m_table=nullptr;
    int m_confirmedRow=-1;
};

// Scene-owned state: rebuilding the form must not borrow the annual planner's
// confirmed rules or deductions. The workspace owns this across scene switches.
struct MultiSourceIncomeState
{
    SocialContributionRules social;
    DeductionSnapshot deductions;
    QString customMinimumText;
    SmartTaxRequest::Unit customUnit = SmartTaxRequest::Yuan;
    double localMinimumYuan = 0;
    QString localMinimumRegion;
    bool localMinimumConfirmed = false;
};

class MultiSourceIncomePanel : public QWidget
{
public:
    MultiSourceIncomePanel(const QMap<QString,QWidget*>& inputs,
                           MultiSourceIncomeState& state,
                           const QIcon& editIcon,
                           QWidget* parent = nullptr)
        : QWidget(parent), m_inputs(inputs), m_state(state)
    {
        setObjectName("smartTaxMultiSourceFields");
        setMinimumHeight(226);
        setStyleSheet(QStringLiteral(
            "QWidget#smartTaxMultiSourceFields{background:transparent;}"
            "QLineEdit,QComboBox{min-height:0;max-height:26px;padding:0 6px;"
            "background:white;color:#163A5F;border:1px solid #C7D9EE;border-radius:5px;}"
            "QLineEdit:focus,QComboBox:focus{border:1px solid #1768B3;}"
            "QLineEdit:disabled{background:#EDF4FB;color:#596572;}"
            "QLabel,QRadioButton{background:transparent;color:#163A5F;font-size:13px;}"
            "QRadioButton{spacing:4px;}"
            "QRadioButton::indicator{width:12px;height:12px;border:2px solid #1768B3;border-radius:8px;background:white;}"
            "QRadioButton::indicator:checked{background:#1768B3;}"
            "QRadioButton::indicator:hover{border-color:#103D6B;}"
            "QRadioButton:focus{outline:1px solid #1768B3;}"
            "QToolButton{background:transparent;border:0;padding:0;min-width:20px;min-height:20px;}"));
        auto grid=new QGridLayout(this);
        grid->setContentsMargins(0,0,0,0);
        grid->setHorizontalSpacing(0);
        grid->setVerticalSpacing(6);
        auto floor=qobject_cast<QComboBox*>(m_inputs.value("salaryFloor"));
        auto minimum=qobject_cast<QLineEdit*>(m_inputs.value("minimumSalary"));
        floor->setParent(this);floor->hide();
        minimum->setParent(this);minimum->hide();
        auto modeCell=new QWidget(this);
        auto modeLayout=new QVBoxLayout(modeCell);
        modeLayout->setContentsMargins(0,0,0,0);modeLayout->setSpacing(0);
        auto modeRow=new QHBoxLayout;
        modeRow->setContentsMargins(0,0,0,0);modeRow->setSpacing(6);
        auto modeLabel=Label(QStringLiteral("最低月工资发放模式"),modeCell);
        modeLabel->setFixedWidth(180);
        modeLayout->addLayout(modeRow);
        modeRow->addWidget(modeLabel);
        m_group=new QButtonGroup(modeCell);m_group->setExclusive(true);
        const QStringList modes={QStringLiteral("只发员工个人承担的社保+公积金"),
            QStringLiteral("当地要求的最低工资"),QStringLiteral("自定义")};
        for(int index=0;index<modes.size();++index) {
            auto radio=new QRadioButton(modes[index],modeCell);
            radio->setObjectName(QString("multiSourceSalaryFloor_%1").arg(index));
            radio->setProperty("fieldValue",index);
            radio->setSizePolicy(QSizePolicy::Maximum,QSizePolicy::Fixed);
            radio->setFixedHeight(26);
            m_group->addButton(radio,index);modeRow->addWidget(radio);
            connect(radio,&QRadioButton::clicked,this,[this,floor,index](){
                m_previousFloor=floor->currentData().toInt();
                QPointer<MultiSourceIncomePanel> guard(this);
                const bool confirmed=index!=1 || (localMinimumRequested?localMinimumRequested():OpenMinimum());
                if(!guard)return;
                if(!confirmed) {
                    if(auto previous=m_group->button(m_previousFloor))previous->setChecked(true);
                    UpdateMode();return;
                }
                floor->setCurrentIndex(floor->findData(index));
                UpdateMode();
            });
            if(index==1) {
                auto action=new QToolButton(modeCell);action->setObjectName("multiSourceEditMinimum");
                action->setFixedSize(20,24);action->setIcon(editIcon);action->setIconSize(QSize(18,18));
                action->setAccessibleName(QStringLiteral("选择当地最低工资地区"));
                action->setToolTip(action->accessibleName());modeRow->addWidget(action);
                connect(action,&QToolButton::clicked,radio,&QRadioButton::click);
            }
        }
        m_custom=new QLineEdit(modeCell);
        m_custom->setObjectName("multiSourceCustomMinimum");
        m_custom->setAccessibleName(QStringLiteral("自定义最低月工资"));
        m_custom->setFixedWidth(110);
        m_custom->setFixedHeight(26);
        modeRow->addWidget(m_custom);
        auto modeUnit=Label(QStringLiteral("元"),modeCell);
        modeUnit->setObjectName("multiSourceMinimumUnit");modeUnit->setFixedWidth(20);
        modeRow->addWidget(modeUnit);modeRow->addStretch(1);
        m_labels.insert("salaryFloor",modeLabel);
        m_cells.insert("salaryFloor",modeCell);m_cells.insert("minimumSalary",modeCell);
        auto minimumLabel=Label(QStringLiteral("最低月工资"),modeCell);minimumLabel->hide();
        m_labels.insert("minimumSalary",minimumLabel);
        for(const QString& id:{QStringLiteral("salaryFloor"),QStringLiteral("minimumSalary")}) {
            auto error=Label(QString(),modeCell);error->setObjectName("smartTaxInlineError");
            error->hide();modeLayout->addWidget(error);m_errors.insert(id,error);
        }
        grid->addWidget(modeCell,0,0);
        const QStringList ids={"gross","social","fund","special","region","laborPayment"};
        const QStringList labels={QStringLiteral("多家公司税前年收入总额"),
            QStringLiteral("每月社保个人承担金额"),QStringLiteral("每月公积金个人承担金额"),
            QStringLiteral("每月专项附加扣除总额"),QStringLiteral("所在地区"),QStringLiteral("劳务报酬发放方式")};
        for(int row=0;row<ids.size();++row) {
            const QString id=ids[row];
            auto cell=new QWidget(this);
            auto column=new QVBoxLayout(cell);column->setContentsMargins(0,0,0,0);column->setSpacing(0);
            auto line=new QHBoxLayout;line->setContentsMargins(0,0,0,0);line->setSpacing(4);
            auto label=Label(labels[row],cell);label->setFixedWidth(230);
            line->addWidget(label);
            QWidget* input=m_inputs.value(id);input->setParent(cell);input->setFixedHeight(26);
            input->setAccessibleName(labels[row]);line->addWidget(input,1);
            auto unit=Label(row<4?QStringLiteral("元"):QString(),cell);
            unit->setObjectName("multiSourceUnit_"+id);unit->setFixedWidth(20);line->addWidget(unit);
            auto slot=new QWidget(cell);slot->setFixedSize(20,26);
            if(id=="social" || id=="special") {
                auto action=new QToolButton(slot);action->setObjectName("smartTaxFieldHelp_"+id);
                action->setFixedSize(20,24);action->setIcon(editIcon);action->setIconSize(QSize(18,18));
                action->setAccessibleName(id=="social"?QStringLiteral("配置社保公积金"):QStringLiteral("配置专项附加扣除"));
                action->setToolTip(action->accessibleName());
                connect(action,&QToolButton::clicked,this,[this,id](){
                    if(id=="social") {if(socialRequested)socialRequested();else OpenSocial();}
                    if(id=="special") {if(deductionsRequested)deductionsRequested();else OpenDeductions();}
                });
            }
            line->addWidget(slot);column->addLayout(line);
            auto error=Label(QString(),cell);error->setObjectName("smartTaxInlineError");
            error->hide();column->addWidget(error);
            m_cells.insert(id,cell);m_labels.insert(id,label);m_errors.insert(id,error);
            grid->addWidget(cell,row+1,0);
            input->show();
            if(auto edit=qobject_cast<QLineEdit*>(input)) {
                if(id=="social" || id=="fund")connect(edit,&QLineEdit::textEdited,this,[this](){m_state.social=SocialContributionRules();});
                if(id=="special")connect(edit,&QLineEdit::textEdited,this,[this](){m_state.deductions=DeductionSnapshot();});
            }
        }
        connect(floor,static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
            this,[this](){UpdateMode();});
        connect(m_custom,&QLineEdit::textEdited,this,[this,minimum](const QString& value){
            m_state.customMinimumText=value;
            m_state.customUnit=m_unit;
            minimum->setText(value);
        });
        UpdateMode();
    }

    QMap<QString,QWidget*> Cells() const { return m_cells; }
    QMap<QString,QLabel*> Labels() const { return m_labels; }
    QMap<QString,QLabel*> Errors() const { return m_errors; }
    void SetUnit(SmartTaxRequest::Unit unit)
    {
        if(m_state.customUnit!=unit && !m_state.customMinimumText.isEmpty()) {
            bool ok=false;double value=m_state.customMinimumText.toDouble(&ok);
            if(ok && std::isfinite(value)) {
                value*=m_state.customUnit==SmartTaxRequest::Yuan?1.0:10000.0;
                m_state.customMinimumText=QString::number(value/(unit==SmartTaxRequest::Yuan?1.0:10000.0),'f',unit==SmartTaxRequest::Yuan?2:6);
            }
        }
        m_state.customUnit=unit;
        m_unit=unit;
        for(const QString& id:{QStringLiteral("gross"),QStringLiteral("social"),QStringLiteral("fund"),QStringLiteral("special")})
            findChild<QLabel*>("multiSourceUnit_"+id)->setText(unit==SmartTaxRequest::Yuan?QStringLiteral("元"):QStringLiteral("万元"));
        findChild<QLabel*>("multiSourceMinimumUnit")->setText(unit==SmartTaxRequest::Yuan?QStringLiteral("元"):QStringLiteral("万元"));
        UpdateMode();
    }
    void UpdateMode()
    {
        const auto floor=qobject_cast<QComboBox*>(m_inputs.value("salaryFloor"));
        const int mode=floor->currentData().toInt();
        if(auto radio=m_group->button(mode)) {
            const QSignalBlocker blocker(radio);radio->setChecked(true);
        }
        m_custom->setEnabled(mode==2);
        const QSignalBlocker blocker(m_custom);
        const QString value=mode==2?m_state.customMinimumText:
            mode==1 && m_state.localMinimumConfirmed?Money(m_state.localMinimumYuan):QString();
        m_custom->setText(mode==2?value:QString());
        auto local=m_group->button(1);
        local->setText(QStringLiteral("当地要求的最低工资")+(m_state.localMinimumConfirmed?
            QStringLiteral("(%1元)").arg(QString::number(m_state.localMinimumYuan,'g',12)):QString()));
        const QString localTip=m_state.localMinimumConfirmed?
            QStringLiteral("%1：第一档最低月工资 %2 元").arg(m_state.localMinimumRegion).arg(m_state.localMinimumYuan,0,'f',2):
            QStringLiteral("点击选项或编辑按钮，在最低工资窗口双击地区确认第一档金额。");
        local->setToolTip(localTip);
        findChild<QToolButton*>("multiSourceEditMinimum")->setToolTip(localTip);
        m_custom->setToolTip(QStringLiteral("选择“自定义”后填写最低月工资。"));
        auto minimum=qobject_cast<QLineEdit*>(m_inputs.value("minimumSalary"));
        const QSignalBlocker blockMinimum(minimum);
        minimum->setText(mode==0?QStringLiteral("0"):value);
    }

    bool OpenSocial()
    {
        if(canEdit && !canEdit())return false;
        const quint64 before=revision?revision():0;
        QPointer<MultiSourceIncomePanel> guard(this);
        SocialContributionDialog dialog(m_state.social,window());
        if(dialog.exec()!=QDialog::Accepted || !guard)return false;
        if((canEdit && !canEdit()) || (revision && revision()!=before))return false;
        QString error;const auto selected=dialog.Selection();
        if(!SocialContribution::IsCurrent(selected,&error))return Fail("social",error);
        const auto amounts=SocialContribution::Calculate(selected,0);
        m_state.social=selected;
        SetMoney("social",amounts.employeeSocial/100.0);
        SetMoney("fund",amounts.employeeHousing/100.0);
        if(changed)changed();
        return true;
    }

    bool OpenDeductions()
    {
        if(canEdit && !canEdit())return false;
        const quint64 before=revision?revision():0;
        QPointer<MultiSourceIncomePanel> guard(this);
        DeductionItemsDialog dialog(m_state.deductions,window());
        if(dialog.exec()!=QDialog::Accepted || !guard)return false;
        if((canEdit && !canEdit()) || (revision && revision()!=before))return false;
        QString error;const auto selected=dialog.Selection();
        if(!DeductionItems::IsCurrent(selected,&error))return Fail("special",error);
        m_state.deductions=selected;
        SetMoney("special",selected.result.monthlySpecialCents/100.0);
        if(changed)changed();
        return true;
    }

    bool OpenMinimum()
    {
        if(canEdit && !canEdit())return false;
        const quint64 before=revision?revision():0;
        QPointer<MultiSourceIncomePanel> guard(this);
        MultiSourceMinimumWageDialog dialog(m_state.localMinimumRegion,window());
        if(dialog.exec()!=QDialog::Accepted || !guard)return false;
        if((canEdit && !canEdit()) || (revision && revision()!=before))return false;
        return ConfirmLocalMinimum(dialog.SelectedMinimumYuan(),dialog.SelectedRegion());
    }

    bool ConfirmLocalMinimum(double yuan,const QString& region=QString())
    {
        if(!std::isfinite(yuan) || yuan<=0 || yuan>1000000000.0)
            return Fail("minimumSalary",QStringLiteral("请在最低工资窗口确认有效的月工资金额。"));
        m_state.localMinimumYuan=yuan;m_state.localMinimumRegion=region;m_state.localMinimumConfirmed=true;
        UpdateMode();if(changed)changed();return true;
    }
    void CancelLocalMinimum()
    {
        auto floor=qobject_cast<QComboBox*>(m_inputs.value("salaryFloor"));
        floor->setCurrentIndex(floor->findData(m_previousFloor));UpdateMode();
    }
    bool Validate(QString* field,QString* error) const
    {
        const int mode=qobject_cast<QComboBox*>(m_inputs.value("salaryFloor"))->currentData().toInt();
        if(mode==1 && !m_state.localMinimumConfirmed) {
            *field="minimumSalary";*error=QStringLiteral("请先在最低工资窗口选定并确认最低工资。默认参数不代表当地标准。");return false;
        }
        if(mode==2) {
            bool ok=false;const double amount=m_state.customMinimumText.toDouble(&ok);
            if(!ok || !std::isfinite(amount) || amount<0) {
                *field="minimumSalary";*error=QStringLiteral("请填写有效的自定义最低月工资。");return false;
            }
        }
        if(!m_state.social.regionId.isEmpty() && !SocialContribution::IsCurrent(m_state.social,error)) {*field="social";return false;}
        if(m_state.deductions.confirmed && !DeductionItems::IsCurrent(m_state.deductions,error)) {*field="special";return false;}
        return true;
    }

    static bool FitResult(QTextBrowser* browser,const QString& original)
    {
        browser->setProperty("multiSourceOriginalHtml",original);
        browser->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        browser->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        const QString preview=PreviewHtml(original);
        const int width=qMax(1,browser->viewport()->width());
        const int height=qMax(1,browser->viewport()->height()-4);
        bool fits=false;int size=14;
        for(;size>=8;--size) {
            QString scaled=preview;
            scaled.replace(QRegularExpression("font-size\\s*:\\s*[0-9.]+px",QRegularExpression::CaseInsensitiveOption),
                           QString("font-size:%1px").arg(size));
            scaled.replace("margin:4px 0",size<12?QStringLiteral("margin:2px 0"):QStringLiteral("margin:4px 0"));
            browser->setHtml(scaled);
            browser->document()->setTextWidth(width);
            if(std::ceil(browser->document()->size().height())<=height) {fits=true;break;}
        }
        browser->setProperty("multiSourcePreviewFontPixels",qMax(8,size));
        browser->setProperty("multiSourcePreviewFits",fits);
        browser->verticalScrollBar()->setValue(0);browser->horizontalScrollBar()->setValue(0);
        return fits;
    }

    static QString PreviewHtml(QString original)
    {
        // The user removed this UI heading only; narrative and export remain intact.
        original.remove(QRegularExpression(QStringLiteral("^\\s*<h3\\b[^>]*>\\s*原版计算过程与说明\\s*</h3>\\s*"),
            QRegularExpression::CaseInsensitiveOption));
        const QPair<const char*,const char*> colors[]={
            {"#050f28","#103D6B"},{"#F0F0F0","#F7FBFF"},{"#ef63fc","#8EC9FF"},
            {"#e8e810","#A8D7FF"},{"#01c5e0","#C9E4FF"},{"#f4550c","#A8D7FF"},
            {"#e3dfdc","#F7FBFF"}};
        for(const auto& color:colors)original.replace(QString::fromLatin1(color.first),QString::fromLatin1(color.second),Qt::CaseInsensitive);
        // Qt interprets a unitless CSS line-height as a percentage; removing the
        // legacy web value prevents consecutive lines from painting on each other.
        original.replace("padding:18px;line-height:1.8","padding:8px",Qt::CaseInsensitive);
        return QStringLiteral("<html><head><style>body{font-family:'Microsoft YaHei UI';font-size:14px;color:#F7FBFF;}"
            "h3{font-size:14px;margin:0 0 8px;color:#F7FBFF;}p{margin:4px 0;}"
            "strong{font-weight:600;}</style></head><body>")+original+QStringLiteral("</body></html>");
    }

    std::function<void()> socialRequested;
    std::function<void()> deductionsRequested;
    std::function<bool()> localMinimumRequested;
    std::function<void()> changed;
    std::function<bool()> canEdit;
    std::function<quint64()> revision;
    std::function<void(const QString&,const QString&)> errorReported;

private:
    QString Money(double yuan) const
    {
        return QString::number(yuan/(m_unit==SmartTaxRequest::Yuan?1.0:10000.0),'f',m_unit==SmartTaxRequest::Yuan?2:6);
    }
    void SetMoney(const QString& id,double yuan)
    {
        auto edit=qobject_cast<QLineEdit*>(m_inputs.value(id));
        const QSignalBlocker blocker(edit);edit->setText(Money(yuan));
    }
    bool Fail(const QString& field,const QString& error)
    {
        if(errorReported)errorReported(error,field);return false;
    }
    static QLabel* Label(const QString& text,QWidget* parent)
    {
        auto label=new QLabel(text,parent);label->setWordWrap(false);return label;
    }
    QMap<QString,QWidget*> m_inputs,m_cells;
    QMap<QString,QLabel*> m_labels,m_errors;
    MultiSourceIncomeState& m_state;
    QButtonGroup* m_group = nullptr;
    QLineEdit* m_custom = nullptr;
    SmartTaxRequest::Unit m_unit = SmartTaxRequest::Yuan;
    int m_previousFloor = 0;
};
