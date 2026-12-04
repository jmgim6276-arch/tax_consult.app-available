#include "accountwidget.h"
#include "accountclient.h"
#include "accountpresentation.h"
#include <QDateTime>
#include <QDesktopServices>
#include <QFileDialog>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QInputDialog>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QStyle>
#include <QUuid>
#include <QVBoxLayout>

using AccountPresentation::Text;
AccountWidget::AccountWidget(AccountClient* client, QWidget* parent, bool supportView) : QWidget(parent), m_client(client)
{
    setObjectName(supportView ? "accountHelpWorkspace" : "accountWorkspace");
    AccountPresentation::Style(this);
    auto* outer = new QVBoxLayout(this); outer->setContentsMargins(0,0,0,0);
    auto* scroll = new QScrollArea(this); scroll->setWidgetResizable(true); outer->addWidget(scroll);
    auto* content = new QWidget(scroll); scroll->setWidget(content);
    auto* layout = new QVBoxLayout(content); layout->setContentsMargins(supportView ? 24 : 40,24,supportView ? 24 : 40,24); layout->setSpacing(12);
    if (supportView) layout->addWidget(Text(QStringLiteral("账号与客服"),"accountHeading",content));
    auto* facts = new QGridLayout(); facts->setHorizontalSpacing(24); facts->setVerticalSpacing(8);
    const QStringList labels {QStringLiteral("当前账号"),QStringLiteral("用户状态"),QStringLiteral("有效期至"),QStringLiteral("版本")};
    for (int i=0; i<4; ++i) {
        const int column=i, row=0;
        facts->addWidget(Text(labels.at(i),"accountFactLabel",content),row,column);
        m_facts[i]=Text(QStringLiteral("—"),"accountFactValue",content);
        m_facts[i]->setAccessibleName(labels.at(i)); m_facts[i]->setTextInteractionFlags(Qt::TextSelectableByMouse);
        facts->addWidget(m_facts[i],row+1,column); facts->setColumnStretch(column,1);
    }
    layout->addLayout(facts);
    m_status=Text(client->Message(),"accountStatus",content); m_status->setAccessibleName(QStringLiteral("账号状态说明")); layout->addWidget(m_status);
    auto* divider=new QFrame(content); divider->setObjectName("accountDivider"); divider->setFixedHeight(1); layout->addWidget(divider);
    auto* heading=new QHBoxLayout(); heading->addWidget(Text(QStringLiteral("意见与建议"),"accountSectionTitle",content)); heading->addStretch();
    m_counter=Text(QStringLiteral("0 / 200字"),"accountCounter",content); heading->addWidget(m_counter); layout->addLayout(heading);
    auto* feedback=new AccountPresentation::HintTextEdit(content); m_feedback=feedback; m_feedback->setObjectName("accountFeedback"); m_feedback->setAccessibleName(QStringLiteral("意见与建议，最多200字"));
    feedback->SetHint(QStringLiteral("请填写使用软件时的意见或建议，客服将在后台查看。"));
    m_feedback->setMinimumHeight(116); m_feedback->setMaximumHeight(supportView ? 116 : 160); m_feedback->setTabChangesFocus(true); layout->addWidget(m_feedback);
    auto* feedbackActions=new QHBoxLayout();
    m_result=Text(QString(),"accountFeedbackResult",content); feedbackActions->addWidget(m_result,1);
    m_submit=new QPushButton(QStringLiteral("提交"),content); m_submit->setObjectName("accountPrimary"); m_submit->setAccessibleName(QStringLiteral("提交意见反馈")); m_submit->setMinimumWidth(112);
    feedbackActions->addWidget(m_submit); layout->addLayout(feedbackActions);
    auto* contact=new QHBoxLayout(); contact->setSpacing(24);
    auto* contactText=new QVBoxLayout(); contactText->addStretch();
    contactText->addWidget(Text(QStringLiteral("售后联系方式"),"accountSectionTitle",content));
    const auto support=ContentCatalog::Document("support-config");
    QStringList contactLines;
    if(ContentCatalog::Managed("support-config")) {
        for(const QString& key:{QString("contactText"),QString("phone"),QString("serviceHours"),QString("notice")})
            if(!support.value(key).toString().isEmpty())contactLines<<support.value(key).toString();
        if(contactLines.isEmpty())contactLines<<QStringLiteral("客服信息暂不可用，请联系软件提供方。");
    } else contactLines<<QStringLiteral("扫码联系客服\n开通、续期、换机及账号问题均可咨询。");
    contactText->addWidget(Text(contactLines.join("\n"),"accountDescription",content));
    m_devices=Text(QString(),"accountDescription",content); m_devices->setVisible(supportView); contactText->addWidget(m_devices); contactText->addStretch();
    contact->addLayout(contactText,1); contact->addWidget(new AccountPresentation::Image(true,content)); contact->addStretch(); layout->addLayout(contact);
    auto* actions=new QHBoxLayout();
    m_retry=new QPushButton(QStringLiteral("刷新账号状态"),content); m_retry->setObjectName("accountSecondary"); m_retry->setVisible(!supportView); actions->addWidget(m_retry);
    auto* files=new QPushButton(QStringLiteral("打开本地文件…"),content); files->setObjectName("accountSecondary"); files->setVisible(!supportView); actions->addWidget(files); actions->addStretch();
    m_logout=new QPushButton(supportView ? QStringLiteral("返回登录") : QStringLiteral("退出登录"),content); m_logout->setObjectName("accountLogout"); actions->addWidget(m_logout);
    if (supportView) { actions->setContentsMargins(24,8,24,12); outer->addLayout(actions); }
    else layout->addLayout(actions);
    layout->addStretch();
    connect(client,&AccountClient::Changed,this,&AccountWidget::Update);
    connect(m_feedback,&QPlainTextEdit::textChanged,this,[this] { m_submissionId=QUuid::createUuid().toString().mid(1,36); m_result->clear(); UpdateFeedback(); });
    connect(m_submit,&QPushButton::clicked,this,[this] { m_client->SubmitFeedback(m_submissionId,m_feedback->toPlainText()); });
    connect(client,&AccountClient::FeedbackFinished,this,[this](bool success,const QString& message) { if (success) m_feedback->clear(); m_result->setText(message); UpdateFeedback(); });
    auto* online=new QPushButton(QStringLiteral("重新验证联网身份"),content);
    online->setObjectName("accountOnlineLogin"); actions->insertWidget(0,online);
    const auto updateOnline=[client,online] {
        online->setVisible(client->HasLocalWork());
        online->setEnabled(!client->Busy() && client->CanRetryNow());
        online->setText(client->NeedsVerification() ? QStringLiteral("重试验证") : QStringLiteral("重新验证联网身份"));
    };
    connect(client,&AccountClient::Changed,this,updateOnline); updateOnline();
    connect(online,&QPushButton::clicked,this,[this] {
        if (m_client->NeedsVerification()) { m_client->RetryVerification(); return; }
        bool accepted=false;
        const QString password=QInputDialog::getText(this,QStringLiteral("重新验证联网身份"),
            QStringLiteral("为当前账号输入密码，以恢复反馈、邮件等联网操作。本次本地功能仍可使用。"),
            QLineEdit::Password,QString(),&accepted);
        if(accepted && !password.isEmpty()) m_client->Login(m_client->Username(),password,QStringLiteral("税参谋2.0桌面客户端"));
    });
    connect(m_retry,&QPushButton::clicked,this,[client] {
        if (client->NeedsVerification()) client->RetryVerification();
        else client->Check();
    });
    connect(m_logout,&QPushButton::clicked,this,[this,supportView] {
        if (supportView || QMessageBox::question(this,QStringLiteral("退出登录"),QStringLiteral("请先保存需要保留的结果。退出后将清空本轮未保存的输入和结果，并返回登录窗口；设备登记保留。是否退出？"),QMessageBox::Yes|QMessageBox::No,QMessageBox::No)==QMessageBox::Yes) m_client->Logout();
    });
    connect(files,&QPushButton::clicked,this,[this] {
        const QString path=QFileDialog::getOpenFileName(this,QStringLiteral("打开本机已有报告或资料"),QString(),QStringLiteral("报告与资料 (*.html *.htm *.pdf *.pptx *.docx *.xlsx *.xls *.csv)"));
        if (!path.isEmpty() && !QDesktopServices::openUrl(QUrl::fromLocalFile(path))) m_status->setText(QStringLiteral("文件未能打开，请检查本机对应的文档阅读软件。"));
    });
    Update();
}

void AccountWidget::UpdateFeedback()
{
    const int count=m_feedback->toPlainText().toUcs4().size();
    m_counter->setText(QStringLiteral("%1 / 200字").arg(count)); m_counter->setProperty("overLimit",count>200);
    m_counter->style()->unpolish(m_counter); m_counter->style()->polish(m_counter);
    m_submit->setEnabled(!m_client->Busy() && !m_client->NeedsVerification() && (m_client->HasSession() || m_client->HasSupport()) && count<=200 && !m_feedback->toPlainText().trimmed().isEmpty());
    m_feedback->setReadOnly(m_client->Busy());
}

void AccountWidget::Update()
{
    const auto info=m_client->Info(); const QString status=info.value("status").toString();
    const QMap<QString,QString> statuses {{"active",QStringLiteral("正常使用")},{"expired",QStringLiteral("已到期")},{"pending_review",QStringLiteral("待核实")},{"pending",QStringLiteral("待开通")},{"not_started",QStringLiteral("尚未生效")},{"disabled",QStringLiteral("已停用")}};
    m_facts[0]->setText(m_client->Username().isEmpty() ? QStringLiteral("—") : m_client->Username());
    m_facts[1]->setText(statuses.value(status,QStringLiteral("未登录")));
    const QDateTime expiry=QDateTime::fromString(info.value("entitlement").toObject().value("expires_at").toString(),Qt::ISODate);
    m_facts[2]->setText(expiry.isValid() ? expiry.toLocalTime().toString("yyyy-MM-dd HH:mm") : QStringLiteral("请咨询客服"));
    const int modules=info.value("entitlement").toObject().value("modules").toArray().size();
    m_facts[3]->setText(info.isEmpty() ? QStringLiteral("—") : modules>0 && modules<5 ? QStringLiteral("按授权开通") : QStringLiteral("全功能版"));
    m_status->setText(m_client->Message());
    QStringList devices;
    for (const auto item : info.value("devices").toArray()) { const auto device=item.toObject(); devices << device.value("name").toString()+(device.value("id").toString()==m_client->DeviceId() ? QStringLiteral("（本机）") : QString()); }
    m_devices->setText(devices.isEmpty() ? QStringLiteral("一个账号固定登记两台设备，可同时使用。需要换机请联系客服。") : QStringLiteral("已登记 %1 / 2 台：%2。退出不会释放登记，换机请联系客服。").arg(devices.size()).arg(devices.join(QStringLiteral("、"))));
    m_logout->setEnabled(!m_client->Busy() && (m_client->HasLocalWork() || m_client->HasSession() || m_client->HasSupport()));
    m_retry->setVisible(!m_client->HasLocalWork());
    m_retry->setEnabled(!m_client->Busy() && m_client->CanRetryNow() && m_client->HasSession());
    UpdateFeedback();
}
