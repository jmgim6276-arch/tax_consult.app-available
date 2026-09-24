#include "qgqdlg.h"
#include "ui_qgqdlg.h"
#include "calculatordialogsession.h"
#include "sourceinfodialog.h"
#include <QDoubleValidator>
#include <QFontDatabase>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHideEvent>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRegularExpression>
#include <QScrollArea>
#include <QSignalBlocker>
#include <cmath>

namespace {
bool MoneyCents(const QString& text, qint64& cents)
{
    static const QRegularExpression money(QStringLiteral("^[0-9]+(?:\\.[0-9]{1,2})?$"));
    bool ok = false;
    const double value = text.trimmed().toDouble(&ok);
    if (!ok || !std::isfinite(value) || value > 1000000000000.0 || !money.match(text.trimmed()).hasMatch()) return false;
    cents = qRound64(value * 100.0);
    return true;
}
}

QGQDlg::QGQDlg(QWidget* parent) : QDialog(parent), ui(new Ui::QGQDlg)
{
    ui->setupUi(this);
    setObjectName("qgqDialog");
    ui->verticalLayout->setStretch(1, 1);
    setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 10));
    setStyleSheet(QStringLiteral(
        "QDialog#qgqDialog {background:#F3F5F7;color:#24313E;}"
        "QDialog#qgqDialog QTabWidget::pane,QWidget#calculatorPage_equity-income,QWidget#calculatorPage_dividend {background:#FFFFFF;}"
        "QDialog#qgqDialog QScrollArea,QWidget#equityInputForm {background:#FFFFFF;}"
        "QLabel {color:#24313E;} QLineEdit,QComboBox,QPlainTextEdit {background:#FFFFFF;color:#24313E;border:1px solid #BFC9D5;border-radius:5px;padding:4px 8px;}"
        "QLineEdit:focus,QComboBox:focus,QPlainTextEdit:focus {border-color:#4C8DD9;}"
        "QLineEdit:read-only {background:#F3F5F7;} QComboBox {padding-right:28px;}"
        "QPushButton {color:#185FAF;background:#FFFFFF;border:1px solid #BFC9D5;border-radius:5px;padding:6px 10px;}"
        "QPushButton:hover {background:#EFF6FF;} QPushButton:focus {border-color:#4C8DD9;}"
        "QPushButton[primary=\"true\"] {background:#1F6FEB;color:#FFFFFF;border-color:#1F6FEB;}"
        "QPushButton[primary=\"true\"]:hover {background:#195FC9;}"
        "QPushButton:disabled {color:#596572;background:#E1E5EA;border-color:#D6DCE3;}"));
    m_session = new CalculatorDialogSession(ui->tabs, {"equity-income", "dividend"}, this);
    auto dividendInfo = new QPushButton(QStringLiteral("混合持股分红汇总 · 原版说明"), this);
    dividendInfo->setObjectName("sourceInfo_qgqfhzrjsdlg");
    dividendInfo->setAccessibleName(QStringLiteral("查看原版混合持股分红汇总历史说明"));
    ui->footer->insertWidget(1, dividendInfo);
    connect(dividendInfo, &QPushButton::clicked, this, [this] {
        SourceInfoDialog dialog("qgqfhzrjsdlg", this); dialog.exec();
    });
    m_mode = findChild<QComboBox*>("calculatorInput_equity-income_mode");
    m_gross = findChild<QLineEdit*>("calculatorInput_equity-income_gross");
    for (auto scroll : ui->tabs->findChildren<QScrollArea*>()) scroll->widget()->setObjectName("equityInputForm");
    auto form = qobject_cast<QFormLayout*>(m_gross->parentWidget()->parentWidget()->layout());
    m_grossLabel = qobject_cast<QLabel*>(form->labelForField(m_gross->parentWidget()));
    form->insertRow(4, ui->transferDetails);
    ui->transferDetails->show();
    auto investor = findChild<QComboBox*>("calculatorInput_equity-income_investor");
    investor->setItemText(0, QStringLiteral("个人（自然人）"));
    investor->setItemText(1, QStringLiteral("企业（有限公司）"));
    investor->setItemText(2, QStringLiteral("企业（个人独资企业）"));
    investor->setItemText(3, QStringLiteral("企业（合伙企业）"));
    for (QLineEdit* edit : {ui->price, ui->cost}) {
        auto validator = new QDoubleValidator(0, 1000000000000.0, 2, edit);
        validator->setLocale(QLocale::c()); validator->setNotation(QDoubleValidator::StandardNotation);
        edit->setValidator(validator);
        edit->setToolTip(QStringLiteral("填写本次转让部分的金额，最多两位小数；没有投资成本请明确填 0。"));
    }
    auto shareValidator = new QDoubleValidator(0, 100, 4, ui->share);
    shareValidator->setLocale(QLocale::c()); shareValidator->setNotation(QDoubleValidator::StandardNotation);
    ui->share->setValidator(shareValidator);
    QFont outputFont = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    outputFont.setPixelSize(13); outputFont.setStyleHint(QFont::Monospace);
    for (auto output : findChildren<QPlainTextEdit*>()) {
        output->setFont(outputFont);
        output->document()->setDefaultFont(outputFont);
        output->setAccessibleName(QStringLiteral("股权所得计算过程"));
    }
    for (QLineEdit* edit : {ui->seller, ui->buyer, ui->price, ui->cost, ui->share}) {
        connect(edit, &QLineEdit::textChanged, this, &QGQDlg::UpdateTransfer);
        connect(edit, &QLineEdit::returnPressed, this, [this] {
            findChild<QPushButton*>("calculatorCalculate_equity-income")->click();
        });
    }
    connect(ui->relationship, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &QGQDlg::UpdateTransfer);
    connect(m_mode, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &QGQDlg::UpdateTransfer);
    m_session->SetPreflight("equity-income", [this] { return ValidateTransfer(); });
    connect(m_session, &CalculatorDialogSession::AccessDenied, this, [this] {
        for (QLineEdit* edit : {ui->seller, ui->buyer, ui->price, ui->cost, ui->share}) {
            const QSignalBlocker blocker(edit); edit->clear();
        }
        m_dividendAmount.clear();
        { const QSignalBlocker blocker(ui->relationship); ui->relationship->setCurrentIndex(0); }
        m_session->SetContext("equity-income", QStringList());
    });
    connect(ui->close, &QPushButton::clicked, this, &QDialog::close);
    m_mode->setCurrentIndex(m_mode->findData(1.0));
    UpdateTransfer();
}

QGQDlg::~QGQDlg() { delete m_session; delete ui; }
void QGQDlg::SetAuthorization(WorkAuthorization* authorization) { m_session->SetAuthorization(authorization); }
void QGQDlg::hideEvent(QHideEvent* event) { m_session->CancelPending(); QDialog::hideEvent(event); }

QString QGQDlg::ValidateTransfer() const
{
    if (!m_transfer) return QString();
    qint64 price = 0, cost = 0;
    if (!MoneyCents(ui->price->text(), price) || !MoneyCents(ui->cost->text(), cost))
        return QStringLiteral("请填写本次转让价格和对应实缴投资，使用非负金额，最多两位小数。没有投资成本请填 0。");
    if (price <= cost)
        return QStringLiteral("本工具当前只测算正溢价所得，暂不提供平价或亏损转让税额。");
    bool ok = false;
    const double share = ui->share->text().toDouble(&ok);
    if (!ok || !std::isfinite(share) || share <= 0 || share > 100)
        return QStringLiteral("请填写大于 0 且不超过 100 的本次转让持股比例（%）。");
    return QString();
}

void QGQDlg::UpdateTransfer()
{
    const bool transfer = m_mode->currentData().toDouble() == 1;
    if (transfer && !m_transfer) m_dividendAmount = m_gross->text();
    m_gross->setReadOnly(transfer);
    ui->transferDetails->setVisible(transfer);
    m_grossLabel->setText(transfer ? QStringLiteral("本次转让溢价所得（元）") : QStringLiteral("分红收入（元）"));
    m_gross->setAccessibleName(m_grossLabel->text());
    if (transfer) {
        qint64 price = 0, cost = 0;
        m_gross->setText(MoneyCents(ui->price->text(), price) && MoneyCents(ui->cost->text(), cost)
            ? QString::number((price - cost) / 100.0, 'f', 2) : QString());
        m_session->SetContext("equity-income", QStringList()
            << QStringLiteral("转让方：%1；受让方：%2").arg(ui->seller->text().isEmpty() ? QStringLiteral("未填写") : ui->seller->text(), ui->buyer->text().isEmpty() ? QStringLiteral("未填写") : ui->buyer->text())
            << QStringLiteral("本次转让价格：%1 元；对应原始实缴投资：%2 元").arg(ui->price->text(), ui->cost->text())
            << QStringLiteral("本次转让持股比例：%1%；金额已按本次转让部分填写，不再重复乘算。").arg(ui->share->text())
            << QStringLiteral("转让双方关联关系：%1（复核记录，不参与本模型税额计算）。").arg(ui->relationship->currentText()));
    } else {
        if (m_transfer) m_gross->setText(m_dividendAmount);
        m_session->SetContext("equity-income", QStringList());
    }
    m_transfer = transfer;
}
