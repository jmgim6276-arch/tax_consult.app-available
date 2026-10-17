#include "qgqdlg.h"
#include "ui_qgqdlg.h"
#include "calculatordialogsession.h"
#include <QButtonGroup>
#include <QComboBox>
#include <QDoubleValidator>
#include <QGridLayout>
#include <QHideEvent>
#include <QLineEdit>
#include <QPainter>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QRegularExpression>
#include <QScrollArea>
#include <QStyle>
#include <QTabBar>
#include <QTextBlock>
#include <QTextCursor>
#include <QToolButton>
#include <QVariantAnimation>
#include <cmath>

namespace {
// Original pictures are already embedded. The diagram describes the selection,
// not a calculated result; its short arrow animation stops when hidden.
class InvestmentDiagram : public QWidget
{
public:
    explicit InvestmentDiagram(QWidget* parent) : QWidget(parent), m_animation(this) {
        setObjectName("equityInvestmentDiagram");
        setMinimumSize(360, 132); setMaximumWidth(440);
        m_animation.setDuration(220); m_animation.setStartValue(0.35); m_animation.setEndValue(1.0);
        m_animation.setEasingCurve(QEasingCurve::OutCubic);
        connect(&m_animation, &QVariantAnimation::valueChanged, this, [this](const QVariant& value) {
            m_progress = value.toReal(); update();
        });
    }
    void SetSelection(int investor, int target) {
        m_investor = investor;
        const QStringList investors = {QStringLiteral("个人股东"), QStringLiteral("有限公司股东"),
            QStringLiteral("个人独资企业股东"), QStringLiteral("合伙企业股东")};
        const QStringList targets = {QStringLiteral("有限公司"), QStringLiteral("合伙企业"), QStringLiteral("个人独资企业")};
        m_investorText = investors.value(investor, QStringLiteral("请选择投资者"));
        m_targetText = targets.value(target, QStringLiteral("请选择被投资者"));
        setAccessibleName(m_investorText + QStringLiteral("投资") + m_targetText);
        m_animation.stop(); m_progress = 1.0;
        if (isVisible() && style()->styleHint(QStyle::SH_Widget_Animate, nullptr, this)) m_animation.start();
        update();
    }
protected:
    void hideEvent(QHideEvent* event) override {
        m_animation.stop(); m_progress = 1.0; QWidget::hideEvent(event);
    }
    void paintEvent(QPaintEvent*) override {
        QPainter p(this); p.setRenderHint(QPainter::Antialiasing);
        p.setPen(QPen(QColor("#BFC9D5"), 1)); p.setBrush(QColor("#F3F7FC"));
        p.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 10, 10);
        const QStringList icons = {"equity-natural", "equity-limited", "equity-sole", "equity-partnership"};
        const QPixmap icon(":/smart-tax/" + icons.value(m_investor));
        const int center = width() / 2;
        if (!icon.isNull()) p.drawPixmap(center - 94, 10, 44, 44, icon);
        QFont textFont = font(); textFont.setPixelSize(15); p.setFont(textFont);
        p.setPen(QColor("#24313E"));
        p.drawText(QRect(center - 42, 10, 235, 44), Qt::AlignVCenter | Qt::AlignLeft, m_investorText);
        p.setPen(QColor("#185FAF")); p.drawText(QRect(center - 75, 55, 58, 30), Qt::AlignCenter, QStringLiteral("投资"));
        const int tip = 63 + qRound(22 * m_progress);
        p.setPen(QPen(QColor("#1F6FEB"), 3)); p.drawLine(center, 57, center, tip);
        p.setBrush(QColor("#1F6FEB"));
        QPolygon arrow; arrow << QPoint(center - 5, tip - 6) << QPoint(center + 5, tip - 6) << QPoint(center, tip);
        p.drawPolygon(arrow);
        p.setPen(Qt::NoPen); p.setBrush(QColor("#E8F1FF"));
        p.drawRoundedRect(QRect(center - 120, 93, 240, 30), 6, 6);
        p.setPen(QColor("#185FAF")); textFont.setBold(true); p.setFont(textFont);
        p.drawText(QRect(center - 120, 93, 240, 30), Qt::AlignCenter, m_targetText);
    }
private:
    QVariantAnimation m_animation;
    int m_investor = 0;
    qreal m_progress = 1.0;
    QString m_investorText, m_targetText;
};

QWidget* ChoiceRow(QComboBox* model, const QStringList& names, QWidget* parent)
{
    auto row = new QWidget(parent);
    auto layout = new QHBoxLayout(row); layout->setContentsMargins(0, 0, 0, 0); layout->setSpacing(18);
    auto group = new QButtonGroup(row);
    model->setParent(row); model->hide(); // Preserve the session value/invalidation boundary.
    for (int i = 0; i < model->count(); ++i) {
        auto choice = new QRadioButton(names.value(i, model->itemText(i)), row);
        choice->setObjectName(model->objectName() + "_choice_" + QString::number(i));
        choice->setMinimumHeight(28); choice->setToolTip(model->toolTip());
        choice->setChecked(i == model->currentIndex()); group->addButton(choice, i); layout->addWidget(choice);
    }
    layout->addStretch();
    QObject::connect(group, QOverload<int>::of(&QButtonGroup::buttonClicked), model, &QComboBox::setCurrentIndex);
    QObject::connect(model, QOverload<int>::of(&QComboBox::currentIndexChanged), row, [group](int index) {
        group->setExclusive(false);
        for (auto button : group->buttons()) button->setChecked(group->id(button) == index);
        group->setExclusive(true);
    });
    return row;
}
}

QGQDlg::QGQDlg(QWidget* parent) : QDialog(parent), ui(new Ui::QGQDlg)
{
    ui->setupUi(this); setObjectName("qgqDialog");
    ui->verticalLayout->setStretch(1, 1);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 10));
    setStyleSheet(QStringLiteral(
        "QDialog#qgqDialog {background:#F3F5F7;color:#24313E;}"
        "QDialog#qgqDialog QTabWidget::pane,QWidget#calculatorPage_equity-income,QWidget#calculatorPage_dividend {background:#FFFFFF;}"
        "QDialog#qgqDialog QScrollArea,QWidget#equityInputForm {background:#FFFFFF;}"
        "QLabel,QRadioButton {color:#24313E;} QLineEdit,QComboBox,QPlainTextEdit {background:#FFFFFF;color:#24313E;border:1px solid #BFC9D5;border-radius:5px;padding:4px 8px;}"
        "QLineEdit:focus,QComboBox:focus,QPlainTextEdit:focus {border-color:#4C8DD9;}"
        "QPushButton {color:#185FAF;background:#FFFFFF;border:1px solid #BFC9D5;border-radius:5px;padding:6px 10px;}"
        "QPushButton:hover {background:#EFF6FF;} QPushButton:focus {border-color:#4C8DD9;}"
        "QPushButton[primary=\"true\"] {background:#1F6FEB;color:#FFFFFF;border-color:#1F6FEB;}"
        "QPushButton[primary=\"true\"]:hover {background:#195FC9;}"
        "QPushButton:disabled {color:#596572;background:#E1E5EA;border-color:#D6DCE3;}"));
    m_session = new CalculatorDialogSession(ui->tabs, {"equity-income"}, this);
    ui->tabs->tabBar()->hide();
    m_mode = findChild<QComboBox*>("calculatorInput_equity-income_mode");
    m_gross = findChild<QLineEdit*>("calculatorInput_equity-income_gross");
    BuildReferenceLayout();
    auto validator = new QDoubleValidator(0, 1000000000000.0, 2, m_gross);
    validator->setLocale(QLocale::c()); validator->setNotation(QDoubleValidator::StandardNotation);
    m_gross->setValidator(validator); m_gross->setMaxLength(18);
    m_gross->setToolTip(QStringLiteral("直接填写本次分红收入或股权转让的溢价所得，单位为元，最多两位小数。"));
    m_session->SetPreflight("equity-income", [this] { return ValidateAmount(); });
    // Results are available in full immediately; no second report/window or
    // character-by-character wait is needed to read or save the result.
    connect(m_session, &CalculatorDialogSession::CalculationShown, this, [this](const QString& id) {
        findChild<QPushButton*>("calculatorShowAll_" + id)->click();
        auto output = findChild<QPlainTextEdit*>("calculatorOutput_" + id);
        QString text = output->toPlainText();
        const int parameters = text.lastIndexOf(QStringLiteral("\n本次参数（金额：元）"));
        if (parameters >= 0) text.truncate(parameters);
        output->setPlainText(text);
        // Presentation only: keep the session's complete original export HTML.
        for (QTextBlock block = output->document()->begin(); block.isValid(); block = block.next()) {
            QTextCursor cursor(block); cursor.select(QTextCursor::BlockUnderCursor);
            QTextCharFormat format;
            if (block.blockNumber() == 0 || block.text() == QStringLiteral("原版计算过程与说明")) {
                format.setForeground(QColor("#185FAF")); format.setFontWeight(QFont::Bold);
                if (block.blockNumber() == 0) format.setFontPointSize(14);
            } else if (block.blockNumber() == 1) {
                format.setForeground(QColor("#52667A"));
            } else continue;
            cursor.mergeCharFormat(format);
        }
        static const QRegularExpression numbers(QStringLiteral("[0-9]+(?:\\.[0-9]+)?(?:%|‰)?"));
        auto matches = numbers.globalMatch(text);
        while (matches.hasNext()) {
            const auto match = matches.next();
            QTextCursor cursor(output->document()); cursor.setPosition(match.capturedStart());
            cursor.setPosition(match.capturedEnd(), QTextCursor::KeepAnchor);
            QTextCharFormat format; format.setForeground(QColor("#087F5B")); format.setFontWeight(QFont::DemiBold);
            cursor.mergeCharFormat(format);
        }
        output->moveCursor(QTextCursor::Start);
        auto page = findChild<QWidget*>("calculatorPage_" + id);
        for (auto label : page->findChildren<QLabel*>(QString(), Qt::FindDirectChildrenOnly))
            if (label->text().startsWith(QStringLiteral("计算完成"))) label->setText(QStringLiteral("计算完成。"));
    });
    connect(m_mode, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &QGQDlg::UpdatePresentation);
    for (const QString& field : {QString("investor"), QString("target")})
        connect(findChild<QComboBox*>("calculatorInput_equity-income_" + field),
            QOverload<int>::of(&QComboBox::currentIndexChanged), this, &QGQDlg::UpdatePresentation);
    m_mode->setCurrentIndex(m_mode->findData(1.0)); UpdatePresentation();
}

void QGQDlg::BuildReferenceLayout()
{
    ui->intro->setText(QStringLiteral("股权分红 / 转让缴税计算"));
    QFont titleFont = font(); titleFont.setPixelSize(18); titleFont.setBold(true); ui->intro->setFont(titleFont);
    ui->intro->setAlignment(Qt::AlignCenter);
    ui->scope->setText(QStringLiteral("金额单位：元。转让模式直接填写本次股权转让溢价所得。"));
    auto page = findChild<QWidget*>("calculatorPage_equity-income");
    auto scroll = page->findChild<QScrollArea*>(); QWidget* oldForm = scroll->takeWidget();
    auto form = new QWidget(scroll); form->setObjectName("equityInputForm");
    auto grid = new QGridLayout(form); grid->setContentsMargins(14, 8, 14, 8);
    grid->setHorizontalSpacing(18); grid->setVerticalSpacing(6);
    // takeWidget removes the old form from this dialog's child tree.
    auto investor = oldForm->findChild<QComboBox*>("calculatorInput_equity-income_investor");
    auto target = oldForm->findChild<QComboBox*>("calculatorInput_equity-income_target");
    auto rate = oldForm->findChild<QComboBox*>("calculatorInput_equity-income_incomeRate");
    auto label = [form](const QString& text) { auto value = new QLabel(text, form); value->setMinimumWidth(112); return value; };
    grid->addWidget(label(QStringLiteral("模式选择：")), 0, 0);
    grid->addWidget(ChoiceRow(m_mode, {QStringLiteral("分红"), QStringLiteral("股权转让")}, form), 0, 1);
    auto amountRow = new QWidget(form); auto amountLayout = new QHBoxLayout(amountRow); amountLayout->setContentsMargins(0, 0, 0, 0);
    m_grossLabel = new QLabel(amountRow); m_grossLabel->setBuddy(m_gross);
    amountLayout->addWidget(m_grossLabel); amountLayout->addWidget(m_gross); amountLayout->addWidget(new QLabel(QStringLiteral("元"), amountRow));
    m_gross->setMinimumWidth(120); grid->addWidget(amountRow, 0, 2);
    grid->addWidget(label(QStringLiteral("投资者身份：")), 1, 0);
    grid->addWidget(ChoiceRow(investor, {QStringLiteral("个人"), QStringLiteral("有限公司"), QStringLiteral("个人独资企业"), QStringLiteral("合伙企业")}, form), 1, 1, 1, 2);
    m_rateRow = new QWidget(form); auto rateLayout = new QHBoxLayout(m_rateRow); rateLayout->setContentsMargins(0, 0, 0, 0); rateLayout->setSpacing(18);
    rateLayout->addWidget(label(QStringLiteral("投资者公司性质：")));
    rateLayout->addWidget(ChoiceRow(rate, {}, m_rateRow), 1); grid->addWidget(m_rateRow, 2, 0, 1, 3);
    grid->addWidget(label(QStringLiteral("被投资者身份：")), 3, 0);
    grid->addWidget(ChoiceRow(target, {QStringLiteral("有限公司"), QStringLiteral("合伙企业"), QStringLiteral("个人独资企业（仅自然人）")}, form), 3, 1, 1, 2);
    m_diagram = new InvestmentDiagram(form); grid->addWidget(m_diagram, 4, 0, 1, 3, Qt::AlignHCenter);
    grid->setColumnStretch(2, 1); scroll->setWidget(form);
    scroll->setMinimumHeight(290); scroll->setMaximumHeight(310);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    delete oldForm; // Every session field has been moved; discard obsolete labels and help rows.
    for (auto help : findChildren<QToolButton*>()) if (help->objectName().startsWith("calculatorFieldHelp_")) help->hide();
    for (auto help : findChildren<QPushButton*>()) if (help->objectName().startsWith("calculatorHelp_")) help->hide();
    for (auto button : findChildren<QPushButton*>()) if (button->objectName().startsWith("calculatorShowAll_")) button->hide();
    QFont outputFont(QStringLiteral("Microsoft YaHei UI"));
    outputFont.setPixelSize(16);
    for (auto output : findChildren<QPlainTextEdit*>()) {
        output->setFont(outputFont); output->document()->setDefaultFont(outputFont);
        output->setAccessibleName(QStringLiteral("股权所得完整计算结果")); output->setMinimumHeight(180);
        auto layout = qobject_cast<QVBoxLayout*>(output->parentWidget()->layout());
        layout->insertWidget(layout->indexOf(output), new QLabel(QStringLiteral("结果"), output->parentWidget()));
    }
    for (auto button : findChildren<QPushButton*>()) { button->setAutoDefault(false); button->setDefault(false); }
}

QGQDlg::~QGQDlg() { delete m_session; delete ui; }
void QGQDlg::SetAuthorization(WorkAuthorization* authorization) { m_session->SetAuthorization(authorization); }
void QGQDlg::SetEmbedded() { m_embedded = true; setWindowFlags(Qt::Widget); setMinimumSize(0, 0); }
void QGQDlg::reject() { if (m_embedded) { m_session->CancelPending(); emit BackRequested(); } else QDialog::reject(); }
void QGQDlg::hideEvent(QHideEvent* event) { m_session->CancelPending(); QDialog::hideEvent(event); }

QString QGQDlg::ValidateAmount() const
{
    static const QRegularExpression money(QStringLiteral("^[0-9]+(?:\\.[0-9]{1,2})?$"));
    bool ok = false; const QString text = m_gross->text().trimmed(); const double amount = text.toDouble(&ok);
    if (!ok || !std::isfinite(amount) || amount <= 0 || amount > 1000000000000.0 || !money.match(text).hasMatch())
        return QStringLiteral("请填写大于 0 且不超过一万亿元的金额，最多两位小数；转让模式填写溢价所得。");
    return QString();
}

void QGQDlg::UpdatePresentation()
{
    const bool transfer = m_mode->currentData().toDouble() == 1;
    m_grossLabel->setText(transfer ? QStringLiteral("股权转让溢价所得") : QStringLiteral("股份分红收入"));
    m_gross->setAccessibleName(m_grossLabel->text() + QStringLiteral("（元）"));
    auto investor = findChild<QComboBox*>("calculatorInput_equity-income_investor");
    auto target = findChild<QComboBox*>("calculatorInput_equity-income_target");
    m_rateRow->setVisible(investor->currentIndex() == 1);
    auto sole = findChild<QRadioButton*>("calculatorInput_equity-income_target_choice_2");
    sole->setVisible(investor->currentIndex() == 0);
    if (investor->currentIndex() != 0 && target->currentIndex() == 2) target->setCurrentIndex(-1);
    static_cast<InvestmentDiagram*>(m_diagram)->SetSelection(investor->currentIndex(), target->currentIndex());
}
