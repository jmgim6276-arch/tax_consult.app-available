#ifndef SEVERANCEPANEL_H
#define SEVERANCEPANEL_H

#include <QAbstractTextDocumentLayout>
#include <QButtonGroup>
#include <QComboBox>
#include <QCoreApplication>
#include <QDateEdit>
#include <QDialog>
#include <QFrame>
#include <QHeaderView>
#include <QLabel>
#include <QLayout>
#include <QLineEdit>
#include <QMovie>
#include <QPointer>
#include <QPushButton>
#include <QRadioButton>
#include <QRegularExpression>
#include <QScrollArea>
#include <QScrollBar>
#include <QSignalBlocker>
#include <QSplitter>
#include <QTableWidget>
#include <QTextBrowser>
#include <QTextDocument>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>
#include <functional>
#include <cmath>

// Issue #60: presentation and the original annual-value input bridge only.
// The recovered Severance method and its oracle remain independent of this UI.
namespace SeveranceUi {
struct WageReference { const char* region; double monthly; };
inline QList<WageReference> Wages() {
    return {{"北京",11937},{"天津",8540},{"河北",6678},{"山西",6997},{"内蒙古",8179},
        {"辽宁",7264},{"吉林",7322},{"黑龙江",7570},{"上海",12434},{"江苏",8254},
        {"浙江",8432.83},{"安徽",7185},{"福建",7535},{"江西",6525},{"山东",7506},
        {"河南",6385},{"湖北",7496},{"湖南",6787},{"广东",8807},{"深圳",14553.33},
        {"广西",6905},{"海南",8188},{"重庆",7339},{"四川",7646},{"贵州",7324.5},
        {"云南",7263},{"西藏",11777},{"陕西",7750},{"甘肃",7338},{"青海",8816},
        {"宁夏",8258},{"新疆",8448}};
}
inline QStringList OriginalNotes()
{
    return {
        QString::fromUtf8(R"SEV(<p>主动辞职是员工基于自身意愿，<strong style="color:#e8e810;font-size:17px;">主动</strong>向用人单位表示解除劳动合同的行为</p>
<p></p>
<p>注意：</p>
<p>1）员工提前<strong style="color:#e8e810;font-size:17px;">30天</strong>以书面形式通知用人单位，可以解除劳动合同；</p>
<p>2）试用期内，员工提前<strong style="color:#e8e810;font-size:17px;">3天</strong>通知用人单位，可以解除劳动合同。</p>
<p></p>
<p>员工主动辞职的，单位<strong style="color:#f4550c;font-size:17px;">无需</strong>向其支付离职补偿金</p>)SEV"),
        QString::fromUtf8(R"SEV(<p>被动辞职是员工并非出于自己的意愿主动离开工作岗位，而是由于雇主的要求或外部因素<strong style="color:#e8e810;font-size:17px;">被迫</strong>离职</p>
<p></p>
<p>举例：</p>
<p>1）公司因业务调整裁员，员工所在部门被裁撤，员工就会<strong style="color:#e8e810;font-size:17px;">被动</strong>辞职；</p>
<p>2）员工达不到公司的业绩要求，经过多次警告等程序后被公司<strong style="color:#e8e810;font-size:17px;">辞退</strong>；</p>
<p>3）单位没有及时足额支付<strong style="color:#e8e810;font-size:17px;">工资</strong>；</p>
<p>4）单位没有依法缴纳<strong style="color:#e8e810;font-size:17px;">社会保险</strong>；</p>
<p>5）单位没有按照约定提供<strong style="color:#e8e810;font-size:17px;">劳动条件。</strong></p>
<p></p>
<p>员工被动辞职的，单位正常需向其<strong style="color:#f4550c;font-size:17px;">支付补偿金N</strong></p>)SEV"),
        QString::fromUtf8(R"SEV(<p>协商解除是指用人单位与员工在<strong style="color:#e8e810;font-size:17px;">平等自愿、协商一致</strong>的基础上，就解除劳动合同达成协议，从而终止劳动关系</p>
<p></p>
<p>单位提出协商解除分<strong style="color:#e8e810;font-size:17px;">3步走</strong>：</p>
<p>1）<strong style="color:#e8e810;font-size:17px;">发起协商</strong>：单位以合适的方式向员工提出解除劳动合同的意向，比如安排专门的面谈，在面谈中清晰、明确地说明协商解除的原因：如业务调整相关岗位无需保留等</p>
<p>2）<strong style="color:#e8e810;font-size:17px;">协商要点</strong>：与员工就解除劳动合同的相关事宜进行充分的讨论，包括解除的时间、经济补偿等关键问题</p>
<p>3）<strong style="color:#e8e810;font-size:17px;">达成协议</strong>：双方就解除劳动合同的各项条件达成一致后，需签订书面的协商解除劳动合同协议，明确双方的权力和义务</p>
<p></p>
<p>单位提出协商解除的，单位正常需向员工<strong style="color:#f4550c;font-size:17px;">支付补偿金N</strong></p>)SEV"),
        QString::fromUtf8(R"SEV(<p>由员工一方<strong style="color:#e8e810;font-size:17px;">主动</strong>提出协商解除劳动合同</p>
<p></p>
<p>协商解除分<strong style="color:#e8e810;font-size:17px;">2步走</strong>：</p>
<p>1）<strong style="color:#e8e810;font-size:17px;">明确意图</strong>：员工应以书面形式清晰、明确的向单位提出协商解除劳动合同的请求，注明原因、期望解除日期等信息</p>
<p>2）<strong style="color:#e8e810;font-size:17px;">有效沟通</strong>：单位与员工就解除劳动合同的相关事宜进行充分的交流，涵盖工作交接安排、未休假期(如年假、调休等)的处理、工资及福利待遇的结算支付等</p>
<p></p>
<p>员工提出协商解除的，单位正常<strong style="color:#f4550c;font-size:17px;">无需</strong>向其支付补偿金</p>)SEV"),
        QString::fromUtf8(R"SEV(<p>过错性辞退的<strong style="color:#e8e810;font-size:17px;">6种</strong>情况</p>
<p>1）<strong style="color:#e8e810;font-size:17px;">试用期内不符合录用条件</strong>，注意需明确录用条件，进行公平公正的考核，考核数据真实可靠，并需在试用期内作出决定，以书面形式向员工说明辞退理由</p>
<p>2）员工<strong style="color:#e8e810;font-size:17px;">严重违纪</strong>，如泄露公司机密、贪污受贿、旷工、多次违反规章制度、故意损害公司财物、从事与公司有竞争关系的业务</p>
<p>3）员工<strong style="color:#e8e810;font-size:17px;">严重失职、营私舞弊</strong>，给用人单位造成重大损害，如采购人员与供应商勾结，虚报采购价格，将差价收入囊中；销售人员私自降低售价，然后从客户处获取回扣</p>
<p>4）员工<strong style="color:#e8e810;font-size:17px;">兼职</strong>对本职工作有严重影响或经提出拒不改正的</p>
<p>5）员工以<strong style="color:#e8e810;font-size:17px;">欺诈胁迫手段</strong>或者<strong style="color:#e8e810;font-size:17px;">趁人之危</strong>订立劳动合同</p>
<p>6）员工被追究<strong style="color:#e8e810;font-size:17px;">刑事责任</strong></p>
<p></p>
<p>过错性辞退的，单位正常<strong style="color:#f4550c;font-size:17px;">无需</strong>向其支付补偿金</p>)SEV"),
        QString::fromUtf8(R"SEV(<p>非过错性辞退的<strong style="color:#e8e810;font-size:17px;">3种</strong>情况</p>
<p>1）患病或非因工负伤医疗期满<strong style="color:#e8e810;font-size:17px;">不能从事原工作</strong>，<strong style="color:#e8e810;font-size:17px;">也不能从事另行安排的工作</strong></p>
<p>2）员工<strong style="color:#e8e810;font-size:17px;">不能胜任工作</strong>，经培训或调岗后<strong style="color:#e8e810;font-size:17px;">仍无法胜任</strong>的。注意是否胜任工作需进行公平公正的考核，考核数据真实可可靠</p>
<p>3）劳动合同订立时所依据的客观情况发生重大变化，致使劳动合同无法履行，经单位与劳动者协商，<strong style="color:#e8e810;font-size:17px;">未能就变更劳动合同内容达成协议</strong>。例如因为政策原因，公司需整体迁往另一城市，但是员工不同意前往</p>
<p></p>
<p>非过错性辞退的，单位正常需向员工<strong style="color:#f4550c;font-size:17px;">支付补偿金N+1</strong></p>)SEV"),
        QString::fromUtf8(R"SEV(<p>经济性裁员的<strong style="color:#e8e810;font-size:17px;">4种</strong>情况</p>
<p>1）公司<strong style="color:#e8e810;font-size:17px;">破产</strong>         2）公司<strong style="color:#e8e810;font-size:17px;">经营困难</strong></p>
<p>3）转产、重大技术革新或者经营方式调整</p>
<p>4）客观情况发生重大变化导致劳动合同无法履行，履行法定程序后可裁员</p>
<p></p>
<p>经济性裁员的，单位正常需向员工<strong style="color:#f4550c;font-size:17px;">支付补偿金N</strong></p>
<p></p>
<p><strong style="color:#e3dfdc;">注意</strong>：</p>
<p><span style="font-size:14px;font-family:'微软雅黑';color:#01c5e0;">1）公司破产后，</span><span style="font-size:14px;font-family:'微软雅黑';color:#f4550c;">依然要</span><span style="font-size:14px;font-family:'微软雅黑';color:#01c5e0;">支付欠员工的工资、社保、法定补偿金等费用；</span></p>
<p><span style="font-size:14px;font-family:'微软雅黑';color:#01c5e0;">2）如果公司破产清算后，没有足够的财产，员工未得到清偿部分的</span></span><span style="font-size:14px;font-family:'微软雅黑';color:#f4550c;">可以不用偿还</span><span style="font-size:14px;font-family:'微软雅黑';color:#01c5e0;">；</span></p>
<p><span style="font-size:14px;font-family:'微软雅黑';color:#01c5e0;">3）如在破产清算过程中发现，股东出资不足、抽逃出资、滥用股东有限责任逃避债务；法人和董监高存在故意拖延或拒绝清偿、隐匿转移财产等，相应人员将被列为</span><span style="font-size:14px;font-family:'微软雅黑';color:#f4550c;">失信人</span><span style="font-size:14px;font-family:'微软雅黑';color:#01c5e0;">；</span></p>
<p><span style="font-size:14px;font-family:'微软雅黑';color:#01c5e0;">4）失信人会限制坐飞机、列车软卧、轮船二等以上舱位，不能在星级以上宾馆酒店消费，不能担任企业法人和董监高，难以获得银行贷款和信用卡审批，限制出境，子女不能就读高收费私立学校等</span></p>)SEV")
    };
}

inline QString Preview(QString html,int pixels,bool result)
{
    html.remove(QRegularExpression(QStringLiteral("^\\s*<h3[^>]*>原版计算过程与说明</h3>")));
    html.remove(QRegularExpression(QStringLiteral("(?:font-size|line-height|padding|background-color)\\s*:[^;\"']*;?"),QRegularExpression::CaseInsensitiveOption));
    const QMap<QString,QString> colors={
        {"#e8e810",result?"#FFD577":"#1768B3"},
        {"#f4550c",result?"#FFD577":"#A34B00"},
        {"#01c5e0",result?"#A8D7FF":"#1768B3"},
        {"#e3dfdc",result?"#F7FBFF":"#163A5F"},
        {"#F0F0F0",result?"#F7FBFF":"#163A5F"}};
    for(auto it=colors.constBegin();it!=colors.constEnd();++it)html.replace(it.key(),it.value(),Qt::CaseInsensitive);
    return QStringLiteral("<html><head><style>body{font-family:'Microsoft YaHei UI';font-size:%1px;color:%2;}"
        "p{margin:0 0 4px;}div{margin:0;}strong{font-weight:600;}</style></head><body>%3</body></html>")
        .arg(pixels).arg(result?QStringLiteral("#F7FBFF"):QStringLiteral("#163A5F"),html);
}

inline void Fit(QTextBrowser* browser,const QString& html,int maximumPixels,bool result)
{
    browser->setWordWrapMode(QTextOption::WrapAtWordBoundaryOrAnywhere);
    browser->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    browser->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    browser->document()->setDocumentMargin(6);
    for(int pixels=maximumPixels;pixels>=12;--pixels) {
        browser->setHtml(Preview(html,pixels,result));
        browser->document()->setTextWidth(browser->viewport()->width());
        const bool fits=browser->document()->size().height()<=browser->viewport()->height();
        browser->setProperty("fittedFontPixels",pixels);
        browser->setProperty("completeContentFits",fits);
        if(fits)break;
    }
    browser->verticalScrollBar()->setValue(0);browser->horizontalScrollBar()->setValue(0);
}

class NotesBrowser : public QTextBrowser {
public:
    explicit NotesBrowser(QWidget* parent):QTextBrowser(parent) {
        setObjectName("severanceExplanation");setMinimumSize(0,0);
        setStyleSheet(QStringLiteral("QTextBrowser#severanceExplanation{background:#FFFFFF;border:1px solid #C7D9EE;color:#163A5F;}"));
        setOpenLinks(false);setOpenExternalLinks(false);
    }
    void SetNotes(const QString& value) { m_html=value;Refit(); }
    void Refit() { if(!m_fitting){m_fitting=true;Fit(this,m_html,14,false);m_fitting=false;} }
protected:
    void resizeEvent(QResizeEvent* event) override { QTextBrowser::resizeEvent(event);Refit(); }
private:
    QString m_html;bool m_fitting=false;
};

// Restore only the widgets this page borrows, when its form is destroyed.
// Other scenarios continue to establish their own existing presentation.
class BorrowedState : public QWidget {
public:
    explicit BorrowedState(QWidget* parent):QWidget(parent) {setObjectName("severanceBorrowedState");hide();}
    void Save(QWidget* widget) {
        m_widgets<<Widget{widget,widget->font(),widget->styleSheet(),widget->minimumSize(),widget->maximumSize(),
            widget->sizePolicy(),!widget->isHidden(),widget->contextMenuPolicy(),widget->toolTip()};
        if(auto browser=qobject_cast<QTextBrowser*>(widget))m_browsers<<Browser{browser,browser->horizontalScrollBarPolicy(),
            browser->verticalScrollBarPolicy(),browser->wordWrapMode(),browser->document()->documentMargin()};
        if(auto scroll=qobject_cast<QScrollArea*>(widget))m_scrolls<<Scroll{scroll,scroll->horizontalScrollBarPolicy(),scroll->verticalScrollBarPolicy()};
    }
    void Save(QLayout* layout) {m_layouts<<Layout{layout,layout->contentsMargins(),layout->spacing(),layout->alignment()};}
    void Restore() {
        for(const Widget& saved:m_widgets)if(saved.widget){
            saved.widget->setFont(saved.font);saved.widget->setStyleSheet(saved.style);
            saved.widget->setMinimumSize(saved.minimum);saved.widget->setMaximumSize(saved.maximum);
            saved.widget->setSizePolicy(saved.policy);saved.widget->setVisible(saved.visible);saved.widget->setContextMenuPolicy(saved.menu);saved.widget->setToolTip(saved.tooltip);
        }
        for(const Browser& saved:m_browsers)if(saved.widget){
            saved.widget->setHorizontalScrollBarPolicy(saved.horizontal);saved.widget->setVerticalScrollBarPolicy(saved.vertical);
            saved.widget->setWordWrapMode(saved.wrap);saved.widget->document()->setDocumentMargin(saved.margin);
            saved.widget->setProperty("completeContentFits",QVariant());saved.widget->setProperty("fittedFontPixels",QVariant());
        }
        for(const Scroll& saved:m_scrolls)if(saved.widget){saved.widget->setHorizontalScrollBarPolicy(saved.horizontal);saved.widget->setVerticalScrollBarPolicy(saved.vertical);}
        for(const Layout& saved:m_layouts){saved.layout->setContentsMargins(saved.margins);saved.layout->setSpacing(saved.spacing);saved.layout->setAlignment(saved.alignment);}
    }
private:
    struct Widget {QPointer<QWidget> widget;QFont font;QString style;QSize minimum,maximum;QSizePolicy policy;bool visible;Qt::ContextMenuPolicy menu;QString tooltip;};
    struct Browser {QPointer<QTextBrowser> widget;Qt::ScrollBarPolicy horizontal,vertical;QTextOption::WrapMode wrap;qreal margin;};
    struct Scroll {QPointer<QScrollArea> widget;Qt::ScrollBarPolicy horizontal,vertical;};
    struct Layout {QLayout* layout;QMargins margins;int spacing;Qt::Alignment alignment;};
    QList<Widget> m_widgets;QList<Browser> m_browsers;QList<Scroll> m_scrolls;QList<Layout> m_layouts;
};

class Panel : public QWidget {
public:
    Panel(const QMap<QString,QWidget*>& cells,const QMap<QString,QWidget*>& inputs,
          const QMap<QString,QLabel*>& labels,int unit,QWidget* parent):QWidget(parent),m_inputs(inputs),m_labels(labels),m_factor(unit?10000.0:1.0)
    {
        setObjectName("severancePanel");
        for(QWidget* cell:cells){cell->setParent(this);cell->hide();}
        setProperty("inputUnit",unit);
        setStyleSheet(QStringLiteral("QWidget#severancePanel QLineEdit,QWidget#severancePanel QDateEdit,QWidget#severancePanel QComboBox{min-height:0;max-height:26px;padding:0 4px;font-size:13px;}"));
        auto root=new QVBoxLayout(this);root->setContentsMargins(0,0,0,0);root->setSpacing(4);
        auto heading=new QHBoxLayout;heading->setSpacing(8);
        auto title=new QLabel(QStringLiteral("请选择具体离职方式，填写员工相关信息，测算离职补偿金额度"),this);
        title->setStyleSheet("color:#164B82;font-size:15px;font-weight:600;");heading->addWidget(title,1);
        auto lookup=new QPushButton(QStringLiteral("查看各地平均工资（社平工资）"),this);lookup->setObjectName("severanceWageLookup");
        lookup->setFixedHeight(26);lookup->setStyleSheet("QPushButton{background:#EEF5FC;border:1px solid #C7D9EE;color:#1768B3;padding:0 6px;font-size:12px;}");
        heading->addWidget(lookup);root->addLayout(heading);
        connect(lookup,&QPushButton::clicked,this,[this](){if(!canOpen || canOpen())OpenWages();});
        auto notice=new QLabel(QStringLiteral("注意：标绿色的三种情形无需支付离职补偿，其余情形涉及离职补偿"),this);
        notice->setAlignment(Qt::AlignCenter);notice->setStyleSheet("color:#176B35;font-size:12px;");root->addWidget(notice);
        auto board=new QHBoxLayout;board->setContentsMargins(0,0,0,0);board->setSpacing(12);
        auto choices=new QWidget(this);choices->setFixedWidth(252);
        auto groups=new QVBoxLayout(choices);groups->setContentsMargins(0,0,0,0);groups->setSpacing(6);
        auto group=new QButtonGroup(this);group->setExclusive(true);
        const QStringList titles={QStringLiteral("辞职"),QStringLiteral("协商解除"),QStringLiteral("辞退")};
        const QList<QStringList> names={{QStringLiteral("主动辞职"),QStringLiteral("被动辞职")},
            {QStringLiteral("单位提出"),QStringLiteral("员工提出")},
            {QStringLiteral("过错性辞退"),QStringLiteral("非过错性辞退"),QStringLiteral("经济性裁员")}};
        auto departure=qobject_cast<QComboBox*>(inputs.value("departure"));int option=0;
        for(int index=0;index<3;++index) {
            auto box=new QFrame(choices);box->setObjectName("severanceChoiceGroup");
            box->setStyleSheet("QFrame#severanceChoiceGroup{background:#EDF4FB;border:1px solid #C7D9EE;border-radius:5px;}");
            auto row=new QHBoxLayout(box);row->setContentsMargins(10,5,8,5);row->setSpacing(8);
            QString vertical;for(const QChar c:titles[index]){if(!vertical.isEmpty())vertical+='\n';vertical+=c;}
            auto label=new QLabel(vertical,box);label->setAlignment(Qt::AlignCenter);label->setFixedWidth(22);
            label->setStyleSheet("color:#1768B3;font-size:16px;font-weight:600;");row->addWidget(label);
            QBoxLayout* items=index<2?static_cast<QBoxLayout*>(new QHBoxLayout):static_cast<QBoxLayout*>(new QVBoxLayout);
            items->setSpacing(2);items->setContentsMargins(0,0,0,0);
            for(const QString& name:names[index]) {
                auto radio=new QRadioButton(name,box);radio->setObjectName("severanceDeparture_"+QString::number(option));
                radio->setAutoExclusive(false);radio->setFixedHeight(24);
                radio->setStyleSheet(QStringLiteral("QRadioButton{font-size:14px;color:%1;}QRadioButton:focus{outline:1px solid #1768B3;}").arg(option==0||option==3||option==4?"#176B35":"#163A5F"));
                group->addButton(radio,option);items->addWidget(radio);
                const int value=option;radio->setChecked(departure->currentData().toInt()==value);
                connect(radio,&QRadioButton::clicked,departure,[departure,value](){departure->setCurrentIndex(departure->findData(value));});
                connect(departure,QOverload<int>::of(&QComboBox::currentIndexChanged),radio,[departure,radio,value](){radio->setChecked(departure->currentData().toInt()==value);});
                ++option;
            }
            row->addLayout(items,1);groups->addWidget(box,index==2?4:3);
        }
        m_notes=new NotesBrowser(this);board->addWidget(choices);board->addWidget(m_notes,1);root->addLayout(board,1);
        auto first=new QHBoxLayout;first->setContentsMargins(0,0,0,0);first->setSpacing(12);
        auto area=new QWidget(this);auto areaRow=new QHBoxLayout(area);areaRow->setContentsMargins(0,0,0,0);areaRow->setSpacing(4);
        areaRow->addWidget(new QLabel(QStringLiteral("所在地区"),area));m_region=new QComboBox(area);m_region->setObjectName("severanceRegion");
        for(const WageReference& wage:Wages())m_region->addItem(QString::fromUtf8(wage.region),wage.monthly);
        m_region->addItem(QStringLiteral("手工地区"),0);m_region->setFixedSize(100,26);areaRow->addWidget(m_region);first->addWidget(area);
        const QMap<QString,QString> shortLabels={{"employmentDate",QStringLiteral("入职日期")},{"averageSalary",QStringLiteral("过去12个月平均月工资")},
            {"asOfDate",QStringLiteral("测算日期")},{"lastSalary",QStringLiteral("员工上月工资")}};
        for(const QString& id:{QStringLiteral("employmentDate"),QStringLiteral("averageSalary"),QStringLiteral("asOfDate")}) {
            auto label=labels.value(id);label->setText(shortLabels.value(id));label->setWordWrap(false);
            label->setFixedWidth(id=="averageSalary"?151:56);
            auto cell=cells.value(id);cell->setFixedHeight(28);cell->layout()->setSpacing(0);
            for(auto help:cell->findChildren<QToolButton*>())help->hide();
            inputs.value(id)->setMinimumWidth(0);inputs.value(id)->setMaximumWidth(id=="averageSalary"?98:108);inputs.value(id)->setFixedHeight(26);
            if(id=="averageSalary") {
                auto suffix=new QLabel(m_factor==1?QStringLiteral("元"):QStringLiteral("万元"),cell);suffix->setObjectName("severanceAverageUnit");
                qobject_cast<QHBoxLayout*>(cell->layout()->itemAt(0)->layout())->addWidget(suffix);
            }
            first->addWidget(cell,id=="averageSalary"?2:1);cell->show();
        }
        root->addLayout(first);
        auto second=new QHBoxLayout;second->setSpacing(8);second->addWidget(new QLabel(QStringLiteral("地区月平均工资"),this));
        m_monthly=new QLineEdit(this);m_monthly->setObjectName("severanceMonthlyAverage");m_monthly->setFixedSize(95,26);
        m_monthly->setAccessibleName(QStringLiteral("地区月平均工资，单位元每月"));second->addWidget(m_monthly);
        second->addWidget(new QLabel(QStringLiteral("元/月"),this));m_origin=new QLabel(this);m_origin->setObjectName("severanceWageOrigin");
        m_origin->setStyleSheet("color:#526D88;font-size:12px;");second->addWidget(m_origin,1);
        auto last=cells.value("lastSalary");last->setFixedHeight(28);last->layout()->setSpacing(0);
        labels.value("lastSalary")->setText(shortLabels.value("lastSalary"));labels.value("lastSalary")->setFixedWidth(84);labels.value("lastSalary")->setWordWrap(false);
        for(auto help:last->findChildren<QToolButton*>())help->hide();
        inputs.value("lastSalary")->setFixedSize(90,26);last->setMaximumWidth(230);
        auto lastSuffix=new QLabel(m_factor==1?QStringLiteral("元"):QStringLiteral("万元"),last);lastSuffix->setObjectName("severanceLastUnit");
        qobject_cast<QHBoxLayout*>(last->layout()->itemAt(0)->layout())->addWidget(lastSuffix);
        second->addWidget(last);last->show();root->addLayout(second);
        m_annual=qobject_cast<QLineEdit*>(inputs.value("localAverage"));
        connect(m_monthly,&QLineEdit::textChanged,this,[this](){
            bool ok=false;const double amount=m_monthly->text().trimmed().toDouble(&ok);
            // Preserve the value for the engine's cent-precision check; never
            // round an invalid monthly input into a different valid annual one.
            m_annual->setText(ok&&std::isfinite(amount)?QString::number(amount*12.0/m_factor,'g',17):QString());
            UpdateOrigin();
        });
        connect(m_annual,&QLineEdit::textChanged,this,[this](){SyncAnnual();});
        connect(m_region,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this](){
            const double value=m_region->currentData().toDouble();
            if(value>0)m_monthly->setText(QString::number(value,'f',2));
            UpdateOrigin();
            if(onBasisChanged)onBasisChanged();
        });
        connect(departure,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[this,departure](){SetDeparture(departure->currentData().toInt());});
        if(m_annual->text().isEmpty() && m_region->currentData().toDouble()>0)
            m_monthly->setText(QString::number(m_region->currentData().toDouble(),'f',2));
        SyncAnnual();SetDeparture(departure->currentData().toInt());
    }
    void SetDeparture(int value) {
        for(int index=0;index<7;++index)if(auto radio=findChild<QRadioButton*>("severanceDeparture_"+QString::number(index)))radio->setChecked(index==value);
        m_notes->SetNotes(OriginalNotes().value(value));
    }
    void Refit() {m_notes->Refit();}
    void SetUnit(int unit) {
        setProperty("inputUnit",unit);
        m_factor=unit?10000.0:1.0;
        m_labels.value("averageSalary")->setText(QStringLiteral("过去12个月平均月工资"));
        m_labels.value("lastSalary")->setText(QStringLiteral("员工上月工资"));
        for(const QString& name:{QStringLiteral("severanceAverageUnit"),QStringLiteral("severanceLastUnit")})
            if(auto suffix=findChild<QLabel*>(name))suffix->setText(unit?QStringLiteral("万元"):QStringLiteral("元"));
        SyncAnnual();
    }
    QString Basis() const {return m_region->currentText()+QStringLiteral("；地区月平均工资 ")+m_monthly->text()+QStringLiteral(" 元/月；")+m_origin->text();}
    QString Region() const {return m_region->currentText();}
    int RegionIndex() const {return m_region->currentIndex();}
    void RestoreRegion(int index) {const QSignalBlocker blocker(m_region);m_region->setCurrentIndex(qBound(0,index,m_region->count()-1));SyncAnnual();}
    std::function<void()> onBasisChanged;
    std::function<bool()> canOpen;
    void SyncAnnual() {
        const QSignalBlocker blocker(m_monthly);bool ok=false;double annual=m_annual->text().toDouble(&ok);
        const double monthly=annual*m_factor/12.0;
        m_monthly->setText(ok?QString::number(monthly,'g',12):QString());UpdateOrigin();
    }
private:
    void UpdateOrigin() {
        const double reference=m_region->currentData().toDouble();bool ok=false;const double value=m_monthly->text().toDouble(&ok);
        m_origin->setText(reference>0&&ok&&std::abs(value-reference)<0.005?
            QStringLiteral("采用地区工资表数值"):QStringLiteral("采用手工地区基准"));
    }
    void OpenWages() {
        if(m_popup){m_popup->show();m_popup->raise();m_popup->activateWindow();return;}
        auto dialog=new QDialog(this);m_popup=dialog;dialog->setAttribute(Qt::WA_DeleteOnClose);
        dialog->setObjectName("severanceWageDialog");dialog->setWindowTitle(QStringLiteral("各地平均月工资"));
        auto layout=new QVBoxLayout(dialog);layout->setContentsMargins(12,12,12,12);layout->setSpacing(6);
        auto note=new QLabel(QStringLiteral("月平均工资，单位元/月；可在主页面填写实际地区基准。"),dialog);
        note->setWordWrap(true);note->setStyleSheet("color:#526D88;font-size:12px;");layout->addWidget(note);
        auto table=new QTableWidget(Wages().size(),2,dialog);table->setObjectName("severanceWageTable");
        table->setHorizontalHeaderLabels({QStringLiteral("地区"),QStringLiteral("月平均工资（元/月）")});
        table->setEditTriggers(QAbstractItemView::NoEditTriggers);table->setSelectionMode(QAbstractItemView::NoSelection);
        table->verticalHeader()->hide();table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        table->verticalHeader()->setMinimumSectionSize(18);table->verticalHeader()->setDefaultSectionSize(19);
        table->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);table->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        table->setAlternatingRowColors(true);table->setStyleSheet("QTableWidget{background:#FFFFFF;alternate-background-color:#F3F7FC;color:#163A5F;gridline-color:#C7D9EE;font-size:13px;}QHeaderView::section{background:#1768B3;color:white;font-size:13px;padding:2px;}");
        int row=0;for(const WageReference& wage:Wages()) {
            for(int col=0;col<2;++col){auto item=new QTableWidgetItem(col==0?QString::fromUtf8(wage.region):QString::number(wage.monthly,'f',2));item->setTextAlignment(Qt::AlignCenter);table->setItem(row,col,item);}++row;
        }
        table->setFixedHeight(Wages().size()*19+table->horizontalHeader()->sizeHint().height()+4);layout->addWidget(table);
        auto close=new QPushButton(QStringLiteral("关闭"),dialog);close->setObjectName("severanceWageClose");layout->addWidget(close,0,Qt::AlignRight);
        connect(close,&QPushButton::clicked,dialog,&QDialog::close);dialog->setFixedWidth(470);dialog->adjustSize();dialog->show();
    }
    QMap<QString,QWidget*> m_inputs;QMap<QString,QLabel*> m_labels;double m_factor;QComboBox* m_region;QLineEdit* m_monthly;QLineEdit* m_annual;
    QLabel* m_origin;NotesBrowser* m_notes;QPointer<QDialog> m_popup;
};

class HelpDialog : public QDialog {
public:
    explicit HelpDialog(int topic,QWidget* parent):QDialog(parent),m_topic(topic) {
        setObjectName("severanceHelpDialog");setAttribute(Qt::WA_DeleteOnClose);
        const QStringList titles={QStringLiteral("补偿金免个税?"),QStringLiteral("N和N+1指什么?"),
            QStringLiteral("合同到期要给补偿吗?"),QStringLiteral("辞退不给补偿金解除流程"),
            QStringLiteral("不胜任工作解除流程"),QStringLiteral("客观情况变化解除流程")};
        setWindowTitle(titles.value(topic));setProperty("topic",topic);
        auto root=new QVBoxLayout(this);root->setContentsMargins(12,12,12,12);root->setSpacing(8);
        auto title=new QLabel(titles.value(topic),this);title->setStyleSheet("color:#164B82;font-size:17px;font-weight:600;");root->addWidget(title);
        auto display=new QLabel(this);display->setObjectName("severanceAnimation");display->setAlignment(Qt::AlignCenter);display->setStyleSheet("background:white;");
        const QStringList files={"bcjmgs.gif","norn1.gif","ldhtdq.gif","nobc.gif"};
        if(topic<4) {
            QString directory=QString::fromLocal8Bit(qgetenv("SYY_SEVERANCE_HELP_PATH"));
            if(directory.isEmpty())directory=QCoreApplication::applicationDirPath()+QStringLiteral("/severance-help");
            m_movie=new QMovie(directory+"/"+files.value(topic),QByteArray(),this);m_movie->setObjectName("severanceOriginalMovie");
            if(m_movie->isValid()) {
                m_movie->jumpToFrame(0);QSize size=m_movie->currentImage().size();size.scale(QSize(964,580),Qt::KeepAspectRatio);
                m_movie->setScaledSize(size);display->setFixedSize(size);display->setMovie(m_movie);
                root->addWidget(display,0,Qt::AlignCenter);setProperty("animationReady",true);
            } else {display->setText(QStringLiteral("动画资源缺失，请使用完整运行包。"));root->addWidget(display);setProperty("animationReady",false);}
        } else {
            delete display;
            auto note=new QLabel(QStringLiteral("根据原版离职说明分步演示"),this);note->setStyleSheet("color:#526D88;font-size:13px;");root->addWidget(note);
            const QStringList steps=topic==4?QStringList{QStringLiteral("不能胜任工作"),QStringLiteral("经培训或调岗"),
                QStringLiteral("仍无法胜任"),QStringLiteral("非过错性辞退"),QStringLiteral("测算 N+1 补偿")}:
                QStringList{QStringLiteral("客观情况发生重大变化"),QStringLiteral("劳动合同无法履行"),
                    QStringLiteral("单位与员工协商"),QStringLiteral("未能就变更内容达成协议"),QStringLiteral("测算 N+1 补偿")};
            for(int index=0;index<steps.size();++index) {
                auto label=new QLabel(QString::number(index+1)+QStringLiteral("　")+steps[index],this);label->setObjectName("severanceHelpStep_"+QString::number(index));
                label->setMinimumHeight(42);m_steps<<label;root->addWidget(label);
            }
            const QString context=topic==4?
                QStringLiteral("原说明：是否胜任工作需进行公平公正的考核，考核数据真实可靠。"):
                QStringLiteral("原说明举例：因为政策原因，公司需整体迁往另一城市，但是员工不同意前往。");
            auto explanation=new QLabel(context+QStringLiteral("\n原版测算同时展示提前30天通知时的补偿金额。"),this);
            explanation->setWordWrap(true);explanation->setStyleSheet("color:#163A5F;font-size:13px;");root->addWidget(explanation);
            m_timer=new QTimer(this);m_timer->setInterval(1200);connect(m_timer,&QTimer::timeout,this,[this](){Advance();});
            UpdateStep();setProperty("animationReady",true);
        }
        auto controls=new QHBoxLayout;controls->setSpacing(8);
        auto play=new QPushButton(QStringLiteral("播放"),this);play->setObjectName("severanceHelpPlay");controls->addWidget(play);
        auto restart=new QPushButton(QStringLiteral("从头播放"),this);restart->setObjectName("severanceHelpRestart");controls->addWidget(restart);
        auto next=new QPushButton(QStringLiteral("下一步"),this);next->setObjectName("severanceHelpNext");controls->addWidget(next);
        auto close=new QPushButton(QStringLiteral("关闭"),this);close->setObjectName("severanceHelpClose");controls->addStretch();controls->addWidget(close);root->addLayout(controls);
        play->setEnabled(property("animationReady").toBool());restart->setEnabled(play->isEnabled());next->setEnabled(play->isEnabled());
        connect(play,&QPushButton::clicked,this,[this,play](){
            if(m_movie) {if(m_movie->state()==QMovie::Running){m_movie->setPaused(true);play->setText(QStringLiteral("播放"));}
                else {m_movie->setPaused(false);m_movie->start();play->setText(QStringLiteral("暂停"));}}
            else if(m_timer){if(m_timer->isActive()){m_timer->stop();play->setText(QStringLiteral("播放"));}else{m_timer->start();play->setText(QStringLiteral("暂停"));}}
        });
        connect(restart,&QPushButton::clicked,this,[this,play](){
            if(m_movie){m_movie->stop();m_movie->start();}else{m_current=-1;Advance();m_timer->start();}play->setText(QStringLiteral("暂停"));
        });
        connect(next,&QPushButton::clicked,this,[this,play](){
            if(m_movie){m_movie->setPaused(true);m_movie->jumpToFrame((m_movie->currentFrameNumber()+1)%qMax(1,m_movie->frameCount()));}
            else{m_timer->stop();Advance();}play->setText(QStringLiteral("播放"));
        });
        connect(close,&QPushButton::clicked,this,&QDialog::close);
        if(topic>=4)setFixedWidth(630);adjustSize();setFixedSize(sizeHint());
    }
private:
    void Advance(){m_current=(m_current+1)%m_steps.size();UpdateStep();}
    void UpdateStep(){setProperty("currentStep",m_current);for(int index=0;index<m_steps.size();++index)m_steps[index]->setStyleSheet(index==m_current?
        "QLabel{background:#1768B3;color:white;font-size:15px;font-weight:600;padding:4px 12px;}":
        "QLabel{background:#EDF4FB;color:#163A5F;font-size:15px;padding:4px 12px;}");}
    int m_topic,m_current=0;QMovie* m_movie=nullptr;QTimer* m_timer=nullptr;QList<QLabel*> m_steps;
};

} // namespace SeveranceUi
#endif
