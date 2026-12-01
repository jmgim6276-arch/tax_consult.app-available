#include "footerreading.h"
#pragma once
#include "contentcatalog.h"

#include <QDialog>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QProgressBar>
#include <QPushButton>
#include <QTimeLine>
#include <QVBoxLayout>
#include <QVector>

// Issue80-R1: newly authored explanatory animations, not recovered original media.
// This read-only presentation never writes calculator parameters or tax results.
namespace LoanInterestAnimation {
struct Step { QString title, text, left, right, flow; };
struct Lesson { QString title, sources; QVector<Step> steps; };
inline Lesson Content(int topic)
{
    const QString key="loan-interest-lesson-"+QString::number(topic);
    if(ContentCatalog::Managed(key)) {
        const auto doc=ContentCatalog::Document(key);
        Lesson lesson;lesson.title=doc.value("title").toString();lesson.sources=doc.value("sources").toString();
        for(const auto value:doc.value("steps").toArray()) {
            const auto step=value.toObject();lesson.steps.append({step.value("title").toString(),step.value("text").toString(),
                step.value("left").toString(),step.value("right").toString(),step.value("flow").toString()});
        }
        if(lesson.steps.isEmpty()) {lesson.title=QStringLiteral("说明资料暂不可用");lesson.steps.append({QStringLiteral("请联系客服"),QStringLiteral("资料已撤回或超过适用期。"),QString(),QString(),QString()});}
        return lesson;
    }
    const QString natural=QStringLiteral("<a href='https://liaoning.chinatax.gov.cn/art/2020/10/30/art_99_51832.html'>国税函〔2009〕777号</a>");
    const QString related=QStringLiteral("<a href='https://fgk.chinatax.gov.cn/zcfgk/c102416/c5203296/content.html'>财税〔2008〕121号</a>");
    const QString rates=QStringLiteral("<a href='https://shanghai.chinatax.gov.cn/zcfw/zcfgk/qysds/201106/t306342.html'>税务总局公告2011年第34号</a>");
    if(topic==0)return {QStringLiteral("个人借款：年利率怎样约定"),natural+" · "+rates,{
        {QStringLiteral("先确认借款关系"),QStringLiteral("个人把资金借给企业，先分清出借人是否为股东或其他关联方。非关联自然人借款，还需核实借款真实、合法、有效，并签订借款合同。"),QStringLiteral("个人"),QStringLiteral("借款企业"),QStringLiteral("借出本金")},
        {QStringLiteral("约定利率与扣除标准分别核对"),QStringLiteral("非关联自然人借款，符合条件的利息支出按金融企业同期同类贷款利率标准核对扣除范围。不能只凭一个统一百分比认定“最合适”。"),QStringLiteral("合同年利率"),QStringLiteral("同期同类利率"),QStringLiteral("比较条件与金额")},
        {QStringLiteral("把实际约定填回测算页"),QStringLiteral("填写双方实际约定的年利率和付息周期。本页的 LPR 是原算法沿用的测算参数，不自动等同于税法要求的同期同类贷款利率证明；股东等关联借款还需单独核对关联方规则。"),QStringLiteral("借款合同"),QStringLiteral("本次测算"),QStringLiteral("按实际参数填写")}
    }};
    if(topic==1)return {QStringLiteral("企业借款：年利率怎样约定"),rates+" · "+related,{
        {QStringLiteral("先区分出借方与关联关系"),QStringLiteral("企业之间借款，应先区分金融企业与非金融企业，并确认双方是否关联。本说明聚焦非金融企业之间借款，不以纳税人规模替代借款关系判断。"),QStringLiteral("出借企业"),QStringLiteral("借款企业"),QStringLiteral("借出本金")},
        {QStringLiteral("准备可比利率资料"),QStringLiteral("非金融企业向非金融企业借款，利息扣除需核对金融企业同期同类贷款利率。首次付息并税前扣除时，应提供相应利率情况说明，比较期限、金额、担保和信誉等条件。"),QStringLiteral("本次借款条件"),QStringLiteral("金融企业可比利率"),QStringLiteral("核对同期同类")},
        {QStringLiteral("关联借款再核对额外条件"),QStringLiteral("关联方借款还涉及债权性投资与权益性投资比例、独立交易原则等条件及适用例外。测算页保留原数字逻辑，动画不会替你确定合同利率或自动认定可全额扣除。"),QStringLiteral("合同利息"),QStringLiteral("可扣除范围"),QStringLiteral("核对关联方规则")}
    }};
    if(topic==2)return {QStringLiteral("未实缴出资如何影响利息扣除"),QStringLiteral("<a href='https://fgk.chinatax.gov.cn/zcfgk/c100012/c5194060/content.html'>国税函〔2009〕312号</a>"),{
        {QStringLiteral("先看出资期限是否已到"),QStringLiteral("核对规定期限内应缴资本与实际缴纳资本。该规则针对规定期限内未缴足应缴资本的情形，不能仅凭“认缴但未实缴”就判断全部借款利息不得扣除。"),QStringLiteral("期限内应缴资本"),QStringLiteral("实际已缴资本"),QStringLiteral("核对到期差额")},
        {QStringLiteral("识别差额对应的借款利息"),QStringLiteral("企业对外借款中，相当于到期未缴资本差额应计付的利息，应由投资者负担，不能作为企业合理支出在企业所得税前扣除。"),QStringLiteral("到期未缴资本"),QStringLiteral("对应借款利息"),QStringLiteral("识别对应部分")},
        {QStringLiteral("按期间核算并保留依据"),QStringLiteral("借款余额和未缴资本余额变化时，需要按相关期间核对。测算页保留原版简化模型；实际扣除应结合出资期限、余额变动和利息凭据，不能只看年末一个余额。"),QStringLiteral("各期余额与利息"),QStringLiteral("企业所得税扣除"),QStringLiteral("分期间核对")}
    }};
    if(topic==3)return {QStringLiteral("老板从公司借款：哪些条件要核对"),QStringLiteral("<a href='https://fgk.chinatax.gov.cn/zcfgk/c102416/c5202842/content.html'>财税〔2003〕158号第二条</a>"),{
        {QStringLiteral("确认是投资者向所投资企业借款"),QStringLiteral("先确认借款人的投资者身份和资金流向。财税〔2003〕158号第二条讨论个人投资者从其投资企业借款，个人独资企业和合伙企业不适用这一条的相同处理。"),QStringLiteral("公司"),QStringLiteral("个人投资者"),QStringLiteral("公司借出资金")},
        {QStringLiteral("同时核对归还情况与用途"),QStringLiteral("到该纳税年度终了后，重点核对是否仍未归还，以及是否未用于企业生产经营。不能把所有老板借款，或者仅跨年这一个条件，都直接认定为分红。"),QStringLiteral("借款及还款记录"),QStringLiteral("实际资金用途"),QStringLiteral("核对两个条件")},
        {QStringLiteral("条件成立时关注分红征税风险"),QStringLiteral("符合该条规定的未归还借款，可按企业对个人投资者的红利分配，依利息、股息、红利所得计征个人所得税。保留借款、还款和经营用途的真实证据，不把形式上的周转当作自动免税。"),QStringLiteral("符合规定的未还款"),QStringLiteral("个人所得税"),QStringLiteral("关注红利分配处理")}
    }};
    return {QStringLiteral("老板借钱给公司：利息与扣除分开看"),natural+" · "+related,{
        {QStringLiteral("确认资金是借款还是出资"),QStringLiteral("资金由老板流入公司时，先明确合同约定及实际性质，记录本金、借款期限和是否收息。借款与履行出资义务不能仅靠改一个名称相互替代。"),QStringLiteral("老板／股东"),QStringLiteral("公司"),QStringLiteral("资金流入公司")},
        {QStringLiteral("股东借款适用关联方核对"),QStringLiteral("企业向股东或其他关联自然人借款，利息扣除需核对企业所得税关联方规则，包括债资比例、独立交易原则及适用例外。支付了利息，并不当然代表可以全额税前扣除。"),QStringLiteral("关联方借款利息"),QStringLiteral("企业税前扣除"),QStringLiteral("核对关联方条件")},
        {QStringLiteral("收息与企业扣除分别处理"),QStringLiteral("分别核对个人收息涉及的税务处理与企业扣除条件，并留存真实合同、资金往来和相关凭据。回到本页按真实条件测算；无息、收息与不同期间不能混用同一个结论。"),QStringLiteral("个人收息"),QStringLiteral("企业利息支出"),QStringLiteral("分别核对税务处理")}
    }};
}

class Diagram : public QWidget {
public:
    Step step;double progress=0;
    explicit Diagram(QWidget* parent):QWidget(parent){setObjectName("loanAnimationDiagram");setMinimumHeight(140);setAccessibleName(QStringLiteral("借款关系与核对步骤动画"));}
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);p.setRenderHint(QPainter::Antialiasing);auto font=p.font();font.setPixelSize(15);p.setFont(font);
        const QRectF left(12,38,230,70),right(width()-242,38,230,70);
        p.setPen(QPen(QColor("#A5C8F0"),1));p.setBrush(QColor("#EDF5FF"));p.drawRoundedRect(left,10,10);p.drawRoundedRect(right,10,10);
        p.setPen(QColor("#164B82"));p.drawText(left,Qt::AlignCenter|Qt::TextWordWrap,step.left);p.drawText(right,Qt::AlignCenter|Qt::TextWordWrap,step.right);
        const double from=left.right()+15,to=right.left()-15,y=73;
        p.setPen(QPen(QColor("#7DADD9"),2));p.drawLine(QPointF(from,y),QPointF(to,y));
        QPolygonF arrow;arrow<<QPointF(to-8,y-5)<<QPointF(to,y)<<QPointF(to-8,y+5);p.drawPolyline(arrow);
        p.setPen(Qt::NoPen);p.setBrush(QColor("#1F6FEB"));p.drawEllipse(QPointF(from+(to-from)*progress,y),7,7);
        p.setPen(QColor("#164B82"));font.setPixelSize(14);p.setFont(font);p.drawText(QRectF(from,95,to-from,42),Qt::AlignCenter|Qt::TextWordWrap,step.flow);
    }
};
class Dialog : public QDialog {
public:
    explicit Dialog(int topic,QWidget* parent=nullptr):QDialog(parent),m_lesson(Content(topic)) {
        setObjectName("loanAnimationDialog");setWindowTitle(m_lesson.title);setMinimumSize(800,510);resize(840,540);
        setStyleSheet("QDialog{background:white;color:#164B82;}QLabel{color:#164B82;font-size:15px;}QPushButton{font-size:14px;padding:6px 12px;}QProgressBar{border:0;background:#EAF2FC;max-height:5px;}QProgressBar::chunk{background:#1F6FEB;}");
        auto root=new QVBoxLayout(this);root->setContentsMargins(24,20,24,20);root->setSpacing(12);
        auto title=new QLabel(m_lesson.title,this);title->setStyleSheet("font-size:21px;font-weight:600;");root->addWidget(title);
        auto intro=new QLabel(QStringLiteral("动画说明 · 可暂停、逐步查看；不会改变测算输入和结果"),this);intro->setStyleSheet("font-size:13px;color:#5A7188;");root->addWidget(intro);
        m_heading=new QLabel(this);m_heading->setObjectName("loanAnimationStep");m_heading->setStyleSheet("font-size:17px;font-weight:600;");root->addWidget(m_heading);
        m_diagram=new Diagram(this);root->addWidget(m_diagram,1);
        m_text=new QLabel(this);m_text->setObjectName("loanAnimationText");m_text->setWordWrap(true);m_text->setMinimumHeight(100);m_text->setTextInteractionFlags(Qt::TextSelectableByMouse);root->addWidget(m_text);
        auto sources=new QLabel(QStringLiteral("依据：")+m_lesson.sources,this);sources->setObjectName("loanAnimationSources");sources->setWordWrap(true);sources->setOpenExternalLinks(true);sources->setStyleSheet(FooterReading::secondaryCss());
        sources->setTextInteractionFlags(Qt::LinksAccessibleByMouse | Qt::LinksAccessibleByKeyboard);
        sources->setFocusPolicy(Qt::StrongFocus);
        QString citations=m_lesson.sources;
        citations.replace("<a ",QStringLiteral("<a style=\"%1\" ").arg(FooterReading::linkCss(1)));
        sources->setText(QStringLiteral("依据：")+citations);root->addWidget(sources);
        m_progress=new QProgressBar(this);m_progress->setRange(0,1000);m_progress->setTextVisible(false);root->addWidget(m_progress);
        auto actions=new QHBoxLayout;root->addLayout(actions);
        const auto button=[&](const QString& text,const char* name){auto b=new QPushButton(text,this);b->setObjectName(name);actions->addWidget(b);return b;};
        m_previous=button(QStringLiteral("上一步"),"loanAnimationPrevious");m_play=button(QStringLiteral("暂停"),"loanAnimationPlay");m_next=button(QStringLiteral("下一步"),"loanAnimationNext");
        auto replay=button(QStringLiteral("重播"),"loanAnimationReplay");actions->addStretch();auto close=button(QStringLiteral("返回测算"),"loanAnimationClose");
        m_clock=new QTimeLine(8000,this);m_clock->setCurveShape(QTimeLine::LinearCurve);m_clock->setUpdateInterval(30);
        connect(m_clock,&QTimeLine::valueChanged,this,[this](qreal value){m_diagram->progress=value;m_diagram->update();m_progress->setValue(int(value*1000));setProperty("animationProgress",value);});
        connect(m_clock,&QTimeLine::finished,this,[this](){if(m_index+1<m_lesson.steps.size())ShowStep(m_index+1,true);else{m_play->setText(QStringLiteral("播放"));setProperty("animationPlaying",false);}});
        connect(m_previous,&QPushButton::clicked,this,[this](){ShowStep(m_index-1,false);});
        connect(m_next,&QPushButton::clicked,this,[this](){ShowStep(m_index+1,false);});
        connect(replay,&QPushButton::clicked,this,[this](){ShowStep(0,true);});
        connect(close,&QPushButton::clicked,this,&QDialog::reject);
        connect(m_play,&QPushButton::clicked,this,[this](){
            if(m_clock->state()==QTimeLine::Running){m_clock->setPaused(true);m_play->setText(QStringLiteral("播放"));setProperty("animationPlaying",false);}
            else if(m_clock->state()==QTimeLine::Paused){m_clock->setPaused(false);m_play->setText(QStringLiteral("暂停"));setProperty("animationPlaying",true);}
            else ShowStep(m_index,true);
        });
        ShowStep(0,true);
    }
    void ShowStep(int index,bool play) {
        m_clock->stop();m_index=qBound(0,index,m_lesson.steps.size()-1);const auto step=m_lesson.steps[m_index];
        setProperty("animationStep",m_index);setProperty("animationPlaying",play);setProperty("animationProgress",0.);
        m_heading->setText(QStringLiteral("%1 / %2  %3").arg(m_index+1).arg(m_lesson.steps.size()).arg(step.title));m_text->setText(step.text);
        m_diagram->step=step;m_diagram->progress=0;m_diagram->update();m_progress->setValue(0);
        m_previous->setEnabled(m_index>0);m_next->setEnabled(m_index+1<m_lesson.steps.size());m_play->setText(play?QStringLiteral("暂停"):QStringLiteral("播放"));
        if(play)m_clock->start();
    }
private:
    Lesson m_lesson;int m_index=0;QTimeLine* m_clock=nullptr;Diagram* m_diagram=nullptr;
    QLabel *m_heading=nullptr,*m_text=nullptr;QProgressBar* m_progress=nullptr;
    QPushButton *m_previous=nullptr,*m_play=nullptr,*m_next=nullptr;
};
}
