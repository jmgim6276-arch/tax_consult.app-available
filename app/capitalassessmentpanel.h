#ifndef CAPITALASSESSMENTPANEL_H
#define CAPITALASSESSMENTPANEL_H

#include <QButtonGroup>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QRegularExpression>
#include <QScrollBar>
#include <QScrollArea>
#include <QResizeEvent>
#include <QStyle>
#include <QTextBrowser>
#include <QTextDocument>
#include <QVBoxLayout>

// Presentation only. The workspace retains the request, draft and worker contract.
class CapitalAssessmentPanel : public QWidget
{
public:
    explicit CapitalAssessmentPanel(QWidget* parent=nullptr) : QWidget(parent)
    {
        setObjectName("capitalAssessmentPanel");
        setStyleSheet(QStringLiteral(
            "QWidget#capitalAssessmentPanel{background:#FFFFFF;color:#163A5F;}"
            "QLabel,QRadioButton{color:#163A5F;font-size:15px;}"
            "QRadioButton{spacing:6px;}"
            "QLineEdit{background:#FFFFFF;color:#163A5F;border:1px solid #88AFE0;"
            "border-radius:4px;padding:4px 10px;font-size:15px;}"
            "QLineEdit[inputError=true]{border:1px solid #B4233F;}"
            "QPushButton{padding:0 16px;font-size:15px;border-radius:4px;}"));
        auto page=new QVBoxLayout(this);
        page->setContentsMargins(0,0,0,0);
        page->setSpacing(2);
        auto scroll=new QScrollArea(this);
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setWidgetResizable(true);
        scroll->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Ignored);
        auto content=new QWidget(scroll);
        scroll->setWidget(content);
        page->addWidget(scroll,1);
        m_formLayout=new QVBoxLayout(content);
        auto root=m_formLayout;
        root->setContentsMargins(28,16,28,14);root->setSpacing(10);
        auto title=new QLabel(QStringLiteral("不同的个人实缴出资方式，测算需要缴纳的税费"),this);
        title->setObjectName("capitalAssessmentTitle");
        title->setAlignment(Qt::AlignCenter);
        title->setStyleSheet(QStringLiteral("color:#164B82;font-size:18px;font-weight:700;"));
        root->addWidget(title);
        root->addWidget(new QLabel(QStringLiteral("请选择出资方式："),this));

        m_kinds=new QButtonGroup(this);m_kinds->setExclusive(true);
        auto money=new QHBoxLayout;money->setSpacing(10);
        money->addWidget(Choice(QStringLiteral("货币出资"),0));
        money->addWidget(new QLabel(QStringLiteral("股东直接打款到公司账户的方式"),this));
        money->addSpacing(18);
        money->addWidget(Choice(QStringLiteral("债权出资"),1));
        money->addWidget(new QLabel(QStringLiteral("公司欠个人的借款，直接转为个人的股份"),this));
        money->addStretch();root->addLayout(money);
        const QStringList physical={QStringLiteral("房子"),QStringLiteral("车子"),QStringLiteral("厂房"),
            QStringLiteral("生产设备"),QStringLiteral("原材料"),QStringLiteral("产成品")};
        root->addLayout(ChoiceRow(QStringLiteral("实物出资："),physical,2));
        const QStringList intangible={QStringLiteral("商标"),QStringLiteral("专利"),QStringLiteral("软件著作权"),
            QStringLiteral("特许经营权"),QStringLiteral("非专利技术"),QStringLiteral("集成电路布图设计权")};
        root->addLayout(ChoiceRow(QStringLiteral("无形资产："),intangible,8));
        root->addLayout(ChoiceRow(QString(),{QStringLiteral("植物新品种权"),QStringLiteral("生物医药新品种")},14));

        auto amountRow=new QHBoxLayout;amountRow->setSpacing(10);
        auto amountLabel=new QLabel(QStringLiteral("请输入出资价值："),this);
        m_amount=new QLineEdit(this);m_amount->setObjectName("capitalAssessmentValue");
        m_amount->setFixedSize(200,34);
        m_amount->setAccessibleName(QStringLiteral("出资价值，元"));amountLabel->setBuddy(m_amount);
        amountRow->addWidget(amountLabel);amountRow->addWidget(m_amount);
        amountRow->addWidget(new QLabel(QStringLiteral("元"),this));amountRow->addStretch();
        root->addLayout(amountRow);
        m_actions=new QWidget(this);
        auto actions=new QBoxLayout(QBoxLayout::LeftToRight,m_actions);
        actions->setContentsMargins(0,2,0,2);actions->setSpacing(12);
        actions->setAlignment(Qt::AlignCenter);
        m_calculate=new QPushButton(QStringLiteral("计 算"),this);
        m_calculate->setObjectName("capitalAssessmentCalculate");m_calculate->setFixedSize(145,36);
        m_calculate->setStyleSheet(QStringLiteral("background:#1768B3;color:#FFFFFF;border:1px solid #1768B3;"));
        m_clear=new QPushButton(QStringLiteral("清空结果"),this);
        m_clear->setObjectName("capitalAssessmentClear");m_clear->setFixedSize(145,36);
        m_clear->setStyleSheet(QStringLiteral("background:#FFFFFF;color:#164B82;border:1px solid #88AFE0;"));
        actions->addWidget(m_calculate);actions->addWidget(m_clear);
        root->addWidget(m_actions);
        m_result=new QTextBrowser(this);m_result->setObjectName("capitalAssessmentResult");
        m_result->setAccessibleName(QStringLiteral("出资方式完整计算结果"));
        m_result->setOpenLinks(false);m_result->setOpenExternalLinks(false);
        m_result->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        m_result->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        m_result->setMinimumHeight(330);
        QFont font(QStringLiteral("Microsoft YaHei UI"));font.setPixelSize(15);m_result->setFont(font);
        m_result->document()->setDocumentMargin(14);
        root->addWidget(m_result,1);
        m_material=new QPushButton(QStringLiteral("注册资金出资方式以及实缴、认缴的风险"),this);
        m_material->setObjectName("capitalAssessmentMaterial");
        m_material->setStyleSheet(QStringLiteral("background:transparent;color:#1768B3;text-decoration:underline;"
            "border:0;font-size:13px;padding:0;"));
        m_material->setCursor(Qt::PointingHandCursor);m_material->hide();
        ClearResult();
    }

    QButtonGroup* Kinds() const {return m_kinds;}
    QLineEdit* Amount() const {return m_amount;}
    QPushButton* CalculateButton() const {return m_calculate;}
    QPushButton* ClearButton() const {return m_clear;}
    QPushButton* MaterialButton() const {return m_material;}
    void SetKind(int kind) {if(auto button=m_kinds->button(kind))button->setChecked(true);}
    void SetBusy(bool busy)
    {
        // Disabling a focused button advances focus to the next form field.
        // Qt scrolls all enclosing views to follow it, hiding the action row.
        if(busy && m_calculate->hasFocus())m_actions->setFocus(Qt::OtherFocusReason);
        m_calculate->setEnabled(!busy);
        if(!busy && m_actions->hasFocus())m_calculate->setFocus(Qt::OtherFocusReason);
    }
    void ClearResult()
    {
        m_result->clear();m_result->setProperty("capitalOriginalHtml",QVariant());m_clear->setEnabled(false);
        m_result->setStyleSheet(QStringLiteral("background:#F2F7FD;color:#163A5F;border:1px solid #88AFE0;border-radius:4px;"));
        m_amount->setProperty("inputError",false);m_amount->style()->unpolish(m_amount);m_amount->style()->polish(m_amount);
    }
    void SetResult(QString preview,const QString& original)
    {
        // Remove the renderer's wrapper, retaining all original paragraphs and numbers.
        const int start=preview.indexOf(QStringLiteral("<div"),0,Qt::CaseInsensitive);
        if(start>=0) {
            const int end=preview.indexOf('>',start);
            const int close=preview.lastIndexOf(QStringLiteral("</div>"),-1,Qt::CaseInsensitive);
            if(end>=0 && close>end)preview=preview.mid(end+1,close-end-1);
        }
        preview.remove(QRegularExpression(QStringLiteral("font-size\\s*:[^;\"']+;?"),QRegularExpression::CaseInsensitiveOption));
        m_result->setStyleSheet(QStringLiteral("background:#103D6B;color:#F7FBFF;border:1px solid #1768B3;border-radius:4px;"));
        m_result->setHtml(QStringLiteral("<html><head><style>body{font-family:'Microsoft YaHei UI';font-size:15px;color:#F7FBFF;}"
            "p{margin:0px 0px 3px 0px;line-height:115%;}</style></head><body>%1</body></html>").arg(preview));
        m_result->setProperty("capitalOriginalHtml",original);m_clear->setEnabled(true);
    }
    void SetError(const QString& message,bool amountError)
    {
        ClearResult();m_result->setTextColor(QColor("#B4233F"));m_result->setPlainText(message);
        if(amountError) {
            m_amount->setProperty("inputError",true);m_amount->style()->unpolish(m_amount);m_amount->style()->polish(m_amount);
            m_amount->setFocus();
        }
    }
protected:
    void resizeEvent(QResizeEvent* event) override
    {
        QWidget::resizeEvent(event);
        // On a short screen the application itself can scroll. Keep actions above
        // the form so reaching them never depends on the outer scrollbar.
        auto page=static_cast<QVBoxLayout*>(layout());
        auto row=static_cast<QBoxLayout*>(m_actions->layout());
        const bool docked=page->indexOf(m_actions)>=0;
        const QSize inner=m_formLayout->minimumSize();
        const int inlineHeight=inner.height()+(docked?m_actions->sizeHint().height()+m_formLayout->spacing():0);
        const bool compact=width()<inner.width() || height()<inlineHeight;
        row->setDirection(compact && width()<m_calculate->width()+m_clear->width()+row->spacing()
            ? QBoxLayout::TopToBottom : QBoxLayout::LeftToRight);
        if(compact && !docked)
            page->insertWidget(0,m_actions);
        else if(!compact && docked)
            m_formLayout->insertWidget(m_formLayout->indexOf(m_result),m_actions);
    }
private:
    QVBoxLayout* m_formLayout;
    QWidget* m_actions;
    QRadioButton* Choice(const QString& text,int id)
    {
        auto radio=new QRadioButton(text,this);radio->setObjectName("capitalAssessmentKind_"+QString::number(id));
        m_kinds->addButton(radio,id);return radio;
    }
    QHBoxLayout* ChoiceRow(const QString& group,const QStringList& names,int first)
    {
        auto row=new QHBoxLayout;row->setSpacing(18);
        auto label=new QLabel(group,this);label->setFixedWidth(86);row->addWidget(label);
        for(int i=0;i<names.size();++i)row->addWidget(Choice(names[i],first+i));
        row->addStretch();return row;
    }
    QButtonGroup* m_kinds;
    QLineEdit* m_amount;
    QPushButton *m_calculate,*m_clear,*m_material;
    QTextBrowser* m_result;
};
#endif
