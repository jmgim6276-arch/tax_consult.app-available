#include "footerreading.h"
#include "accountlogindialog.h"
#include "accountclient.h"
#include "accountpresentation.h"
#include "accountwidget.h"
#include "adaptivewindow.h"
#include <QCheckBox>
#include <QApplication>
#include <QAbstractButton>
#include <QPainterPath>
#include <QResizeEvent>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QRegularExpressionValidator>
#include <QScreen>
#include <QGuiApplication>
#include <QStackedWidget>
#include <QTimer>
#include <QVBoxLayout>
#include <limits>

namespace {
// Reserve text space even when the cursor is at the end of a long password.
class PasswordEye final : public QAbstractButton {
public:
    explicit PasswordEye(QLineEdit* parent) : QAbstractButton(parent) {
        setObjectName("accountPasswordEye");
        setCheckable(true);
        setCursor(Qt::PointingHandCursor);
        setFocusPolicy(Qt::TabFocus);
        auto label=[this](bool shown) {
            const QString text=shown ? QStringLiteral("隐藏密码") : QStringLiteral("显示密码");
            setToolTip(text);
            setAccessibleName(text);
            update();
        };
        connect(this,&QAbstractButton::toggled,this,label);
        label(false);
    }
protected:
    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.translate(rect().center()+QPointF(.5,.5));
        if (underMouse() || hasFocus()) {
            p.setBrush(QColor("#EFF6FF"));
            p.setPen(hasFocus() ? QPen(QColor("#3274C6"),1) : QPen(Qt::NoPen));
            p.drawRoundedRect(QRectF(-15,-15,30,30),6,6);
        }
        QPen pen(isChecked() ? QColor("#1768B3") : QColor("#526477"),1.7,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin);
        p.setPen(pen); p.setBrush(Qt::NoBrush);
        QPainterPath shape;
        shape.moveTo(-10,0); shape.cubicTo(-5,-8.5,5,-8.5,10,0);
        shape.cubicTo(5,8.5,-5,8.5,-10,0);
        p.drawPath(shape); p.drawEllipse(QPointF(0,0),3,3);
        if (!isChecked()) {
            p.setPen(QPen(palette().color(QPalette::Base),4.2,Qt::SolidLine,Qt::RoundCap));
            p.drawLine(-7,-8,8,7);
            p.setPen(pen); p.drawLine(-8,-7,7,8);
        }
    }
};

class PasswordEdit final : public QLineEdit {
public:
    explicit PasswordEdit(QWidget* parent) : QLineEdit(parent), eye(new PasswordEye(this)) {
        setEchoMode(QLineEdit::Password);
        setInputMethodHints(Qt::ImhHiddenText|Qt::ImhNoPredictiveText|Qt::ImhSensitiveData);
        setTextMargins(0,0,38,0);
        hideTimer.setSingleShot(true);
        connect(eye,&QAbstractButton::toggled,this,[this](bool shown){
            setEchoMode(shown ? QLineEdit::Normal : QLineEdit::Password);
            if (shown) hideTimer.start(10000);
            else hideTimer.stop();
        });
        connect(&hideTimer,&QTimer::timeout,this,[this]{ eye->setChecked(false); });
        connect(this,&QLineEdit::textChanged,this,[this](const QString& value){
            if(value.isEmpty()) eye->setChecked(false);
        });
        connect(qApp,&QApplication::focusChanged,this,[this](QWidget*,QWidget* next){
            if(next!=this && next!=eye) eye->setChecked(false);
        });
    }
protected:
    void resizeEvent(QResizeEvent* event) override {
        QLineEdit::resizeEvent(event);
        eye->setGeometry(width()-42,(height()-36)/2,36,36);
    }
    bool event(QEvent* e) override {
        if(e->type()==QEvent::WindowDeactivate || e->type()==QEvent::Hide ||
                (e->type()==QEvent::EnabledChange && !isEnabled())) eye->setChecked(false);
        return QLineEdit::event(e);
    }
private:
    PasswordEye* eye;
    QTimer hideTimer;
};
QLineEdit* Field(QWidget* parent, QFormLayout* form, const QString& label, const char* name, bool password) {
    QLineEdit* field=nullptr;
    if(password) field=new PasswordEdit(parent);
    else {
        auto* input=new AccountPresentation::HintLineEdit(parent);
        input->SetHint(QStringLiteral("请输入11位手机号"));
        input->setInputMethodHints(Qt::ImhDigitsOnly);
        input->setValidator(new QRegularExpressionValidator(QRegularExpression("1[3-9][0-9]{9}"),input));
        field=input;
    }
    field->setObjectName(name); field->setAccessibleName(label); field->setMinimumHeight(42);
    field->setMaxLength(password ? std::numeric_limits<int>::max() : 11);
    form->addRow(label,field); return field;
}
}

AccountLoginDialog::AccountLoginDialog(AccountClient* client, QWidget* parent) : QDialog(parent),m_client(client)
{
    setObjectName("accountLoginDialog"); setWindowTitle(QStringLiteral("税参谋2.0 · 登录"));
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint); setModal(true); AccountPresentation::Style(this);
    auto* formContent=new QWidget(this); formContent->setObjectName("accountFormContent");
    auto* outer=new QVBoxLayout(formContent); outer->setContentsMargins(32,24,32,20); outer->setSpacing(16);
    auto* shell=new QVBoxLayout(this); shell->setContentsMargins(0,0,0,0);
    shell->addWidget(AdaptiveWindow::Viewport(formContent,this,"accountFormViewport"));
    m_pages=new QStackedWidget(this); m_pages->setObjectName("accountLoginPages"); outer->addWidget(m_pages,1);
    m_loginPage=new QWidget(m_pages); m_pages->addWidget(m_loginPage);
    auto* login=new QVBoxLayout(m_loginPage); login->setContentsMargins(0,0,0,0); login->setSpacing(16);
    login->addWidget(new AccountPresentation::Image(false,m_loginPage),0,Qt::AlignHCenter);
    login->addWidget(AccountPresentation::Text(QStringLiteral("登录税参谋2.0"),"accountHeading",m_loginPage),0,Qt::AlignHCenter);
    auto* loginForm=new QFormLayout(); loginForm->setRowWrapPolicy(QFormLayout::WrapAllRows); loginForm->setVerticalSpacing(8);
    m_phone=Field(m_loginPage,loginForm,QStringLiteral("手机号（+86）"),"accountPhone",false);
    m_password=Field(m_loginPage,loginForm,QStringLiteral("密码"),"accountPassword",true); login->addLayout(loginForm);
    m_phone->setText(client->RememberedPhone());
    m_remember=new QCheckBox(QStringLiteral("记住密码"),m_loginPage); m_remember->setObjectName("accountRememberPassword"); m_remember->setChecked(client->RememberPassword());
    m_remember->setToolTip(QStringLiteral("勾选后，下次启动自动验证登录，无需再次输入密码。")); auto* options=new QHBoxLayout();
    m_forgot=new QPushButton(QStringLiteral("忘记密码"),m_loginPage); m_forgot->setObjectName("accountForgotPassword");
    options->addWidget(m_remember); options->addStretch(); options->addWidget(m_forgot); login->addLayout(options);
    auto* buttons=new QHBoxLayout(); m_login=new QPushButton(QStringLiteral("登录"),m_loginPage); m_login->setObjectName("accountPrimary"); m_login->setDefault(true);
    auto* cancel=new QPushButton(QStringLiteral("取消"),m_loginPage); buttons->addWidget(m_login,1); buttons->addWidget(cancel,1); login->addLayout(buttons);
    auto* links=new QHBoxLayout();
    m_registerLink=new QPushButton(QStringLiteral("首次使用？注册账号"),m_loginPage); m_registerLink->setObjectName("accountLink"); m_registerLink->setAccessibleName(QStringLiteral("注册账号")); links->addWidget(m_registerLink,1);
    auto* contact=new QPushButton(QStringLiteral("联系客服"),m_loginPage); contact->setObjectName("accountLink"); contact->setProperty("accountContact",true); links->addWidget(contact); login->addLayout(links);
    login->addWidget(AccountPresentation::Text(QStringLiteral("遇到账号使用问题？请联系客服。"),"accountDescription",m_loginPage)); login->addStretch();
    connect(contact,&QPushButton::clicked,this,[this] {
        QDialog dialog(this); dialog.setObjectName("accountContactDialog"); dialog.setWindowTitle(QStringLiteral("售后联系方式")); dialog.setWindowFlags(dialog.windowFlags() & ~Qt::WindowContextHelpButtonHint);
        auto* content=new QVBoxLayout(&dialog); content->setContentsMargins(24,24,24,24); content->setSpacing(16);
        content->addWidget(AccountPresentation::Text(QStringLiteral("联系客服"),"accountSectionTitle",&dialog));
        content->addWidget(new AccountPresentation::Image(true,&dialog),0,Qt::AlignHCenter);
        content->addWidget(AccountPresentation::Text(QStringLiteral("扫码咨询开通、续期、忘记密码或账号使用问题。"),"accountDescription",&dialog));
        auto* back=new QPushButton(m_pages->currentIndex()==3 ? QStringLiteral("返回") : QStringLiteral("返回登录"),&dialog); back->setObjectName("accountContactBack"); content->addWidget(back);
        connect(back,&QPushButton::clicked,&dialog,&QDialog::reject); dialog.setFixedSize(360,420); dialog.exec();
    });
    m_registerPage=new QWidget(m_pages); m_pages->addWidget(m_registerPage);
    auto* registration=new QVBoxLayout(m_registerPage); registration->setContentsMargins(0,0,0,0); registration->setSpacing(16);
    registration->addWidget(AccountPresentation::Text(QStringLiteral("注册账号"),"accountHeading",m_registerPage));
    registration->addWidget(AccountPresentation::Text(QStringLiteral("首次注册可试用24小时，正式开通与续期请联系客服。"),"accountDescription",m_registerPage));
    auto* registerForm=new QFormLayout(); registerForm->setRowWrapPolicy(QFormLayout::WrapAllRows); registerForm->setVerticalSpacing(8);
    m_registerPhone=Field(m_registerPage,registerForm,QStringLiteral("手机号（+86）"),"accountRegisterPhone",false);
    m_registerPassword=Field(m_registerPage,registerForm,QStringLiteral("设置密码"),"accountRegisterPassword",true);
    m_confirm=Field(m_registerPage,registerForm,QStringLiteral("确认密码"),"accountRegisterConfirm",true); registration->addLayout(registerForm);
    registration->addWidget(AccountPresentation::Text(QStringLiteral("密码必填，两次输入须一致。重新注册不会重新赠送试用。"),"accountDescription",m_registerPage));
    m_register=new QPushButton(QStringLiteral("确认注册"),m_registerPage); m_register->setObjectName("accountPrimary"); registration->addWidget(m_register);
    m_back=new QPushButton(QStringLiteral("返回登录"),m_registerPage); m_back->setObjectName("accountLink"); registration->addWidget(m_back); registration->addStretch();
    m_helpPage=new AccountWidget(client,m_pages,true); m_pages->addWidget(m_helpPage);
    m_resetPage=new QWidget(m_pages); m_pages->addWidget(m_resetPage);
    auto* resetLayout=new QVBoxLayout(m_resetPage);
    resetLayout->setContentsMargins(0,0,0,0); resetLayout->setSpacing(14);
    resetLayout->addWidget(AccountPresentation::Text(QStringLiteral("重置密码"),"accountHeading",m_resetPage));
    m_resetForm=new QWidget(m_resetPage);
    auto* fields=new QVBoxLayout(m_resetForm);
    fields->setContentsMargins(0,0,0,0); fields->setSpacing(14);
    fields->addWidget(AccountPresentation::Text(QStringLiteral("在已登记的电脑上验证通过后，新密码立即生效。"),"accountDescription",m_resetForm));
    auto* form=new QFormLayout();
    form->setRowWrapPolicy(QFormLayout::WrapAllRows); form->setVerticalSpacing(8);
    m_resetPhone=Field(m_resetForm,form,QStringLiteral("注册手机号（+86）"),"accountResetPhone",false);
    m_resetPassword=Field(m_resetForm,form,QStringLiteral("新密码"),"accountResetPassword",true);
    m_resetConfirm=Field(m_resetForm,form,QStringLiteral("确认新密码"),"accountResetConfirm",true);
    fields->addLayout(form);
    m_resetSubmit=new QPushButton(QStringLiteral("确认重置密码"),m_resetForm);
    m_resetSubmit->setObjectName("accountResetSubmit"); fields->addWidget(m_resetSubmit);
    m_resetReview=new QPushButton(QStringLiteral("提交客服审核"),m_resetForm);
    m_resetReview->setObjectName("accountResetReview"); m_resetReview->setAutoDefault(false);
    m_resetReview->hide(); fields->addWidget(m_resetReview);
    resetLayout->addWidget(m_resetForm);
    m_resetNotice=AccountPresentation::Text(QString(),"accountResetNotice",m_resetPage);
    m_resetNotice->hide(); resetLayout->addWidget(m_resetNotice);
    auto* resetLinks=new QHBoxLayout();
    auto* resetBack=new QPushButton(QStringLiteral("返回登录"),m_resetPage);
    resetBack->setObjectName("accountResetBack"); resetLinks->addWidget(resetBack);
    auto* resetContact=new QPushButton(QStringLiteral("联系客服"),m_resetPage);
    resetContact->setObjectName("accountLink"); resetLinks->addWidget(resetContact);
    resetLayout->addLayout(resetLinks); resetLayout->addStretch();
    connect(resetContact,&QPushButton::clicked,contact,&QPushButton::click);
    connect(m_forgot,&QPushButton::clicked,this,[this]{
        m_resetPhone->setText(m_phone->text().trimmed());
        ShowForm(3);
        if (m_resetPhone->hasAcceptableInput()) m_resetPassword->setFocus();
        else m_resetPhone->setFocus();
    });
    connect(resetBack,&QPushButton::clicked,this,[this]{
        if(m_resetPhone->hasAcceptableInput()) m_phone->setText(m_resetPhone->text());
        m_resetPhone->clear(); ShowForm(0); m_status->clear();
        m_password->setFocus();
    });
    connect(m_resetConfirm,&QLineEdit::returnPressed,m_resetSubmit,&QPushButton::click);
    // Never turn the device button or a pending Return key into an approval
    // request. Review can be chosen only for the exact form which was checked.
    for (auto* input : {m_resetPhone,m_resetPassword,m_resetConfirm}) {
        connect(input,&QLineEdit::textChanged,this,[this]{
            if (m_resetReview->isHidden()) return;
            m_resetReview->hide(); m_resetSubmit->setEnabled(true);
            m_status->clear();
        });
    }
    const auto submitReset=[this](AccountClient::ResetMethod method){
        if (m_client->Busy() || m_pages->currentIndex()!=3 || m_resetForm->isHidden()) return;
        const bool reviewOffered=!m_resetReview->isHidden();
        if ((method==AccountClient::ResetMethod::CustomerService)!=reviewOffered) return;
        if (!m_resetPhone->hasAcceptableInput()) {
            m_status->setText(QStringLiteral("请输入 11 位中国大陆手机号。")); m_resetPhone->setFocus(); return;
        }
        if (m_resetPassword->text().isEmpty()) {
            m_status->setText(QStringLiteral("请输入新密码。")); m_resetPassword->setFocus(); return;
        }
        if (m_resetPassword->text()!=m_resetConfirm->text()) {
            m_status->setText(QStringLiteral("两次密码不一致，请重新确认。")); m_resetConfirm->setFocus(); return;
        }
        m_client->RequestPasswordReset(m_resetPhone->text(),m_resetPassword->text(),method);
    };
    connect(m_resetSubmit,&QPushButton::clicked,this,[submitReset]{submitReset(AccountClient::ResetMethod::Device);});
    connect(m_resetReview,&QPushButton::clicked,this,[submitReset]{submitReset(AccountClient::ResetMethod::CustomerService);});
    connect(client,&AccountClient::PasswordResetFinished,this,[this](AccountClient::ResetResult result){
        if (m_pages->currentIndex()!=3) return;
        // At high DPI the message can be below the fold. Let the stack
        // settle after switching forms before bringing the outcome into view.
        QTimer::singleShot(0,this,[this,result] {
            QWidget* target=result==AccountClient::ResetResult::Pending ? m_resetNotice : m_status;
            auto* view=findChild<QScrollArea*>("accountFormViewport");
            if (view && target->isVisible()) view->ensureWidgetVisible(target,0,12);
        });
        if (result==AccountClient::ResetResult::OfferReview) {
            m_resetSubmit->setEnabled(false);
            m_resetReview->show();
            return;
        }
        m_resetReview->hide(); m_resetSubmit->setEnabled(true);
        m_resetPassword->clear(); m_resetConfirm->clear();
        if (result==AccountClient::ResetResult::Reset) {
            m_phone->setText(m_resetPhone->text()); m_resetPhone->clear();
            ShowForm(0); m_password->setFocus();
            return;
        }
        if (result!=AccountClient::ResetResult::Pending) return;
        m_resetForm->hide(); m_resetSubmit->setDefault(false);
        m_resetNotice->setText(QStringLiteral("申请已提交，24 小时内有效。\n\n请把注册手机号发给客服核实。请勿提供密码。"));
        m_resetNotice->show();
    });
    m_status=AccountPresentation::Text(client->Message(),"accountStatus",this); m_status->setAccessibleName(QStringLiteral("登录操作结果")); outer->addWidget(m_status);
    for (auto* link : {m_registerLink, contact, m_back, m_forgot, resetBack, resetContact}) FooterReading::styleLink(link);
    connect(cancel,&QPushButton::clicked,this,&QDialog::reject);
    connect(m_registerLink,&QPushButton::clicked,this,[this] { m_registerPhone->setText(m_phone->text()); ShowForm(1); });
    connect(m_back,&QPushButton::clicked,this,[this] { ShowForm(0); });
    connect(m_remember,&QCheckBox::toggled,client,&AccountClient::SetRememberPassword);
    connect(m_login,&QPushButton::clicked,this,[this] {
        if (m_client->NeedsVerification()) m_client->RetryVerification();
        else m_client->Login(m_phone->text().trimmed(),m_password->text(),QStringLiteral("我的电脑"));
    });
    connect(m_password,&QLineEdit::returnPressed,m_login,&QPushButton::click);
    connect(m_register,&QPushButton::clicked,this,[this] {
        if (m_registerPassword->text()!=m_confirm->text()) { m_status->setText(QStringLiteral("两次密码不一致，请重新确认。")); m_confirm->setFocus(); return; }
        const QString phone=m_registerPhone->text().trimmed(),password=m_registerPassword->text(); m_registerPassword->clear(); m_confirm->clear(); m_client->Register(phone,password);
    });
    connect(m_confirm,&QLineEdit::returnPressed,m_register,&QPushButton::click);
    connect(client,&AccountClient::Registered,this,[this](const QString& phone) { m_phone->setText(phone); ShowForm(0); m_password->setFocus(); });
    connect(client,&AccountClient::Changed,this,&AccountLoginDialog::Update);
    ShowForm(0); Update();
}

void AccountLoginDialog::RefreshPublicContent()
{
    m_helpPage->RefreshSupportContact();
    for (auto* widget : findChildren<QWidget*>())
        if (auto* image=dynamic_cast<AccountPresentation::Image*>(widget)) image->Reload();
}

void AccountLoginDialog::ShowForm(int index)
{
    findChild<QWidget*>("accountFormContent")->layout()->setContentsMargins(index==2 ? 16 : 32,index==2 ? 12 : 24,index==2 ? 16 : 32,index==2 ? 12 : 20);
    m_status->setVisible(index!=2);
    m_password->clear(); m_registerPassword->clear(); m_confirm->clear(); m_pages->setCurrentIndex(index);
    m_resetReview->hide(); m_resetSubmit->setEnabled(true);
    m_resetPassword->clear(); m_resetConfirm->clear(); m_resetNotice->clear();
    m_resetNotice->hide(); m_resetForm->show(); m_resetSubmit->setDefault(index==3);
    if(index==3) m_status->clear();
    m_login->setDefault(index==0); m_register->setDefault(index==1);
    AdaptiveWindow::Fit(this,index==2 ? QSize(620,760) : QSize(460,600));
    setWindowTitle(index==3 ? QStringLiteral("税参谋2.0 · 重置密码") : index==2 ? QStringLiteral("税参谋2.0 · 账号与客服") : index==1 ? QStringLiteral("税参谋2.0 · 注册") : QStringLiteral("税参谋2.0 · 登录"));
}

void AccountLoginDialog::Update()
{
    m_status->setText(m_client->Message());
    const bool busy=m_client->Busy(); m_loginPage->setEnabled(!busy); m_registerPage->setEnabled(!busy);
    const bool verifying=m_client->NeedsVerification();
    m_login->setText(verifying ? QStringLiteral("重试验证") : QStringLiteral("登录"));
    m_login->setEnabled(m_client->CanRetryNow());
    m_phone->setReadOnly(verifying); m_password->setReadOnly(verifying);
    m_registerLink->setEnabled(!verifying);
    m_forgot->setEnabled(!verifying && !m_client->HasSession());
    m_resetPage->setEnabled(!busy);
    if (m_client->MustReopen()) { QTimer::singleShot(0,this,&QDialog::reject); return; }
    const bool help=m_client->HasSupport() || (!busy && !verifying && m_client->HasSession() && !m_client->Info().isEmpty() && !m_client->Info().value("can_start_work").toBool());
    if (help) { if (m_pages->currentIndex()!=2) ShowForm(2); }
    else if (m_pages->currentIndex()==2) ShowForm(0);
    if (!busy && !verifying && m_client->HasSession() && m_client->Info().value("status").toString()=="active" && m_client->Info().value("can_start_work").toBool() && !m_acceptQueued) {
        m_acceptQueued=true; QTimer::singleShot(0,this,[this] {
            if (m_client->HasSession() && !m_client->NeedsVerification() && !m_client->Busy() && !m_client->MustReopen()) {
                m_password->clear(); accept();
            } else m_acceptQueued=false;
        });
    }
}
