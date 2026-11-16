#include "qgzchdlg.h"
#include "ui_qgzchdlg.h"
#include "annualplanningcontroller.h"
#include "stepplaintext.h"
#include "taxparameterdialog.h"
#include "scenariohelpdialog.h"
#include "socialcontributiondialog.h"
#include "../computedfieldstyle.h"
#include "deductionitemsdialog.h"
#include "workauthorization.h"
#include <QCloseEvent>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QSignalBlocker>
#include <QRegularExpression>
#include <QTextDocument>
#include <QTextTable>
#include <QTimer>
#include <limits>

QGZCHDlg::QGZCHDlg(QWidget* parent) : QDialog(parent), ui(new Ui::QGZCHDlg),
    m_controller(new AnnualPlanningController(this)), m_timer(new QTimer(this))
{
    ui->setupUi(this);
    ui->inputForm->removeWidget(ui->lineEdit_sb);
    auto socialRow=new QHBoxLayout;
    socialRow->setContentsMargins(0,0,0,0);
    socialRow->addWidget(ui->lineEdit_sb);
    auto socialEdit=new QPushButton(QStringLiteral("编辑"),this);
    socialEdit->setObjectName("socialContributionEdit");
    socialEdit->setToolTip(QStringLiteral("配置地区社保与公积金"));
    socialRow->addWidget(socialEdit);
    ui->inputForm->setLayout(1,QFormLayout::FieldRole,socialRow);
    connect(socialEdit,&QPushButton::clicked,this,&QGZCHDlg::OpenSocialContribution);
    ui->inputForm->removeWidget(ui->lineEdit_zxfjkc);
    auto deductionRow=new QHBoxLayout;
    deductionRow->setContentsMargins(0,0,0,0);
    deductionRow->addWidget(ui->lineEdit_zxfjkc);
    auto deductionEdit=new QPushButton(QStringLiteral("编辑"),this);
    deductionEdit->setObjectName("deductionItemsEdit");
    deductionEdit->setToolTip(QStringLiteral("配置扣除项明细"));
    deductionRow->addWidget(deductionEdit);
    ui->inputForm->setLayout(3,QFormLayout::FieldRole,deductionRow);
    connect(deductionEdit,&QPushButton::clicked,this,&QGZCHDlg::OpenDeductionItems);
    QPushButton* monthly=new QPushButton(QStringLiteral("打开逐月工资（另填月度数据）"),this);
    monthly->setObjectName("pushButton_month");
    ui->verticalLayout->addWidget(monthly);
    connect(monthly,&QPushButton::clicked,this,&QGZCHDlg::MonthlyPayrollRequested);
    auto parameterQuery=new QPushButton(QStringLiteral("查询扣除标准与地区参数"),this);
    parameterQuery->setObjectName("pushButton_parameters");ui->verticalLayout->addWidget(parameterQuery);
    connect(parameterQuery,&QPushButton::clicked,this,[this](){
        if(m_authorization && !m_authorization->Allows("smart-tax"))return;
        TaxParameterDialog dialog(this);dialog.exec();
    });
    auto help=new QPushButton(QStringLiteral("操作与计税帮助"),this);help->setObjectName("calculatorHelp_annual-planning");help->setAutoDefault(false);ui->verticalLayout->addWidget(help);
    connect(help,&QPushButton::clicked,this,[this](){
        if(m_authorization && !m_authorization->Allows("smart-tax"))return;
        auto dialog=findChild<ScenarioHelpDialog*>("scenarioHelp_annual-planning");
        if(!dialog)for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id=="annual-planning")dialog=new ScenarioHelpDialog(scenario,this);
        if(dialog)dialog->Open();
    });
    setObjectName("qgzchDialog");
    setStyleSheet("QDialog {background:#f5f7fa;color:#24313e;} QLineEdit,QPlainTextEdit,QTableWidget {background:white;color:#24313e;} QLabel {color:#24313e;} QPushButton {padding:7px 14px;}");
    m_fields.insert("gross",ui->lineEdit_zsr);
    m_fields.insert("social",ui->lineEdit_sb);
    m_fields.insert("fund",ui->lineEdit_gjj);
    m_fields.insert("special",ui->lineEdit_zxfjkc);
    const char* parameters[] = {"socialMin","socialMax","pensionRate","medicalRate","unemploymentRate","fundMin","fundMax","fundRate","extraFundRate"};
    for (const char* id : parameters) m_fields.insert(id,findChild<QLineEdit*>("lineEdit_"+QString::fromLatin1(id)));
    for (int month=1;month<=12;++month) ui->comboBox->addItem(QString::number(month));
    ui->comboBox->setCurrentIndex(11);
    for (auto it=m_fields.begin();it!=m_fields.end();++it) {
        it.value()->setMaxLength(20);
        if (it.key()!="gross" && it.key()!="social" && it.key()!="fund") it.value()->setText("0");
        connect(it.value(),&QLineEdit::textChanged,this,&QGZCHDlg::Invalidate);
    }
    connect(ui->lineEdit_zxfjkc,&QLineEdit::textChanged,this,[this](){if(!m_updating){m_deductions=DeductionSnapshot();ComputedFieldStyle::Manual(ui->lineEdit_zxfjkc);}});
    ui->lineEdit_zsr->setToolTip(QStringLiteral("全年税前总收入，包括工资、年终奖及计入个税的提成、福利。最高支持 500 万元。"));
    ui->lineEdit_sb->setToolTip(QStringLiteral("每月个人承担的社保金额，不含单位承担部分。"));
    ui->lineEdit_gjj->setToolTip(QStringLiteral("每月个人承担的公积金金额，不含单位承担部分。"));
    ui->lineEdit_zxfjkc->setToolTip(QStringLiteral("每月专项附加扣除总额。"));
    connect(ui->comboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),this,&QGZCHDlg::Invalidate);
    connect(ui->pushButton_showAll,&QPushButton::clicked,this,&QGZCHDlg::ShowAll);
    connect(m_timer,&QTimer::timeout,this,&QGZCHDlg::AdvanceText);
    connect(m_controller,&AnnualPlanningController::Completed,this,&QGZCHDlg::ShowResult);
    connect(m_controller,&AnnualPlanningController::BusyChanged,this,[this](bool busy) {
        ui->pushButton_calc->setEnabled(!busy);
        if (busy) ui->status->setText(QStringLiteral("正在测算…"));
    });
    ui->tableWidget->verticalHeader()->hide();
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tableWidget->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    QTimer* authorizationTimer = new QTimer(this);
    connect(authorizationTimer,&QTimer::timeout,this,[this]() {
        if (m_authorization && !m_authorization->Allows("smart-tax")) {
            m_updating=true;
            for (QLineEdit* field:m_fields) field->clear();
            ui->checkBox_sb_change->setChecked(false);
            ui->checkBox_sbgjj_change->setChecked(false);
            ui->comboBox->setCurrentIndex(11);
            m_updating=false;
            Invalidate(); UpdateMode();
            if (isVisible()) close();
        }
    });
    authorizationTimer->start(250);
    UpdateMode();
    Invalidate();
    UpdateComputedFields();
}
QGZCHDlg::~QGZCHDlg() { delete ui; }
void QGZCHDlg::SetAuthorization(WorkAuthorization* authorization)
{
    m_authorization=authorization;
    m_controller->SetAuthorization(authorization);
}
QMap<QString,double> QGZCHDlg::Values() const
{
    QMap<QString,double> values;
    for (auto it=m_fields.begin();it!=m_fields.end();++it) {
        bool valid=false;
        const QString text=it.value()->text().trimmed();
        const double amount=text.toDouble(&valid);
        // Original optional deduction boxes may be blank. Malformed values must not become zero.
        values[it.key()]=valid ? amount : (text.isEmpty() && it.key()!="gross" ? 0 : std::numeric_limits<double>::quiet_NaN());
    }
    values["months"]=ui->comboBox->currentIndex()+1;
    values["linked"]=ui->checkBox_sbgjj_change->isChecked()?2:ui->checkBox_sb_change->isChecked()?1:0;
    return values;
}
void QGZCHDlg::SetValues(const QMap<QString,double>& values)
{
    m_socialRules=SocialContributionRules();
    m_acceptedMode=0;
    m_deductions=DeductionSnapshot();
    m_updating=true;
    for (auto it=m_fields.begin();it!=m_fields.end();++it)
        if (values.contains(it.key())) it.value()->setText(QString::number(values[it.key()],'g',15));
    if (values.contains("months")) ui->comboBox->setCurrentIndex(int(values["months"])-1);
    ui->checkBox_sb_change->setChecked(values.value("linked")==1);
    ui->checkBox_sbgjj_change->setChecked(values.value("linked")==2);
    m_updating=false;
    UpdateMode();
    Invalidate();
    UpdateComputedFields();
}
QString QGZCHDlg::ResultText() const { return ui->plainTextEdit->toPlainText(); }
void QGZCHDlg::Invalidate()
{
    if (m_updating) return;
    m_updating=true;
    ui->lineEdit_sb->clear();
    if(!ui->checkBox_sb_change->isChecked())ui->lineEdit_gjj->clear();
    m_updating=false;
    m_controller->Invalidate(); m_timer->stop(); m_text.clear(); m_line=0; m_character=0;
    ui->plainTextEdit->clear(); ui->tableWidget->clear(); ui->tableWidget->hide();
    ui->pushButton_showAll->setEnabled(false);
    ui->status->clear();
    UpdateComputedFields();
}
void QGZCHDlg::on_pushButton_reset_clicked() { Invalidate(); }
void QGZCHDlg::on_pushButton_calc_clicked()
{
    if (m_controller->IsBusy()) return;
    Invalidate();
    const bool linked=ui->checkBox_sb_change->isChecked() || ui->checkBox_sbgjj_change->isChecked();
    if(!linked || m_socialRules.regionId.isEmpty()) {ui->status->setText(QStringLiteral("请选择社保缴费模式并确认社保配置。"));return;}
    QString error;
    if(!SocialContribution::IsCurrent(m_socialRules,&error)) {ui->status->setText(error);return;}
    if(ui->checkBox_sb_change->isChecked() && ui->lineEdit_gjj->text().trimmed().isEmpty()) {
        ui->status->setText(QStringLiteral("请填写每月个人承担的公积金金额。"));return;
    }
    if(m_deductions.confirmed) {
        QString error;
        if(!DeductionItems::IsCurrent(m_deductions,&error)){ui->status->setText(error);return;}
    }
    if (!m_controller->Start(Values(),&m_socialRules,
        m_deductions.confirmed?&m_deductions:nullptr))
        ui->status->setText(QStringLiteral("当前账号无智能算税权限。"));
}

void QGZCHDlg::OpenSocialContribution()
{
    ConfigureSocialContribution(ui->checkBox_sb_change->isChecked()?1:ui->checkBox_sbgjj_change->isChecked()?2:0);
}
bool QGZCHDlg::ConfigureSocialContribution(int requestedMode)
{
    if(m_authorization && !m_authorization->Allows("smart-tax"))return false;
    const int previousMode=m_acceptedMode;
    SocialContributionDialog dialog(m_socialRules,this);
    if(dialog.exec()!=QDialog::Accepted) {
        ui->checkBox_sb_change->setChecked(previousMode==1);
        ui->checkBox_sbgjj_change->setChecked(previousMode==2);
        return false;
    }
    m_socialRules=dialog.Selection();
    m_acceptedMode=requestedMode;
    ui->checkBox_sb_change->setChecked(requestedMode==1);
    ui->checkBox_sbgjj_change->setChecked(requestedMode==2);
    m_updating=true;
    if(requestedMode==1 && previousMode!=1)ui->lineEdit_gjj->clear();
    const auto set=[this](const char* id,double value){m_fields[QString::fromLatin1(id)]->setText(QString::number(value,'f',2));};
    set("socialMin",(m_socialRules.useActualBases?m_socialRules.actualSocialBase:m_socialRules.socialMin));set("socialMax",(m_socialRules.useActualBases?m_socialRules.actualSocialBase:m_socialRules.socialMax));
    set("pensionRate",m_socialRules.rates[0].employee);set("medicalRate",m_socialRules.rates[1].employee);
    set("unemploymentRate",m_socialRules.rates[2].employee);
    set("fundMin",(m_socialRules.useActualBases?m_socialRules.actualHousingBase:m_socialRules.housingMin));set("fundMax",(m_socialRules.useActualBases?m_socialRules.actualHousingBase:m_socialRules.housingMax));
    set("fundRate",m_socialRules.rates[5].employee);set("extraFundRate",m_socialRules.rates[6].employee);
    m_updating=false;
    Invalidate();
    UpdateMode();
    ui->status->setText(QStringLiteral("已确认 %1 参数 v%2；测算后按方案月工资填写个人缴费。")
        .arg(m_socialRules.regionName).arg(m_socialRules.version));
    return true;
}
void QGZCHDlg::OpenDeductionItems()
{
    if(m_authorization && !m_authorization->Allows("smart-tax"))return;
    DeductionItemsDialog dialog(m_deductions,this);
    if(dialog.exec()!=QDialog::Accepted)return;
    m_deductions=dialog.Selection();
    m_updating=true;
    ui->lineEdit_zxfjkc->setText(QString::number(m_deductions.result.monthlySpecialCents/100.0,'f',2));
    m_updating=false;
    Invalidate();
    ComputedFieldStyle::Apply(ui->lineEdit_zxfjkc,ComputedFieldStyle::Ready,false);
    ui->status->setText(QStringLiteral("已确认扣除项 v%1：专项附加 %2 元/月；面板月均 %3 元，年度项目按年计一次。")
        .arg(m_deductions.rules.version)
        .arg(m_deductions.result.monthlySpecialCents/100.0,0,'f',2)
        .arg(m_deductions.result.previewMonthlyCents/100.0,0,'f',2));
}
void QGZCHDlg::on_checkBox_sb_change_clicked()
{
    if(ui->checkBox_sb_change->isChecked())ConfigureSocialContribution(1);
    else {m_acceptedMode=0;UpdateMode();Invalidate();}
}
void QGZCHDlg::on_checkBox_sbgjj_change_clicked()
{
    if(ui->checkBox_sbgjj_change->isChecked())ConfigureSocialContribution(2);
    else {m_acceptedMode=0;UpdateMode();Invalidate();}
}
void QGZCHDlg::UpdateMode()
{
    ui->linkedParameters->hide();
    UpdateComputedFields();
}
void QGZCHDlg::UpdateComputedFields()
{
    const bool configured=!m_socialRules.regionId.isEmpty() &&
        (ui->checkBox_sb_change->isChecked() || ui->checkBox_sbgjj_change->isChecked());
    ComputedFieldStyle::Apply(ui->lineEdit_sb,!configured?ComputedFieldStyle::Missing:
        ui->lineEdit_sb->text().isEmpty()?ComputedFieldStyle::Ready:ComputedFieldStyle::Calculated);
    if(ui->checkBox_sb_change->isChecked())ComputedFieldStyle::Manual(ui->lineEdit_gjj);
    else ComputedFieldStyle::Apply(ui->lineEdit_gjj,!configured?ComputedFieldStyle::Missing:
        ui->lineEdit_gjj->text().isEmpty()?ComputedFieldStyle::Ready:ComputedFieldStyle::Calculated);
}
void QGZCHDlg::ShowResult(const SmartTaxResult& result)
{
    if(result.ok && result.contributionVersion>0) {
        QString error;
        if(!SocialContribution::IsCurrent(m_socialRules,&error)) {ui->status->setText(error);return;}
    }
    if(result.ok && result.deductionVersion>0) {
        QString error;
        if(!DeductionItems::IsCurrent(m_deductions,&error)) {ui->status->setText(error);return;}
    }
    if (!result.ok) {
        ui->status->setText(result.error);
        if (m_fields.contains(result.errorField)) m_fields[result.errorField]->setFocus();
        return;
    }
    // Parse only the existing renderer's presentation; no tax formulas in the dialog.
    const int container=result.detailHtml.indexOf("<div ");
    const int begin=result.detailHtml.indexOf('>',container)+1;
    const QString narrative=result.detailHtml.mid(begin,result.detailHtml.indexOf("</div>",begin)-begin);
    const QRegularExpression paragraphs("<p>.*?</p>",QRegularExpression::DotMatchesEverythingOption);
    auto matches=paragraphs.globalMatch(narrative);
    int end=0;
    while (matches.hasNext()) {
        const auto match=matches.next();
        QString paragraph=match.captured();
        paragraph.remove(QRegularExpression(" style=\"[^\"]*\""));
        m_text.append(paragraph);
        end=match.capturedEnd();
    }
    // The original label_tip1/2/3 are unwrapped text after the five result paragraphs.
    const QString labels=narrative.mid(end).trimmed();
    if (!labels.isEmpty()) m_text.append("<p>"+labels+"</p>");
    QTextDocument document;
    document.setHtml(result.detailHtml);
    for (QTextFrame* frame:document.rootFrame()->childFrames()) {
        QTextTable* table=qobject_cast<QTextTable*>(frame);
        if (!table) continue;
        ui->tableWidget->setColumnCount(table->columns());
        ui->tableWidget->setRowCount(table->rows()-1);
        for (int row=0;row<table->rows();++row) for (int column=0;column<table->columns();++column) {
            const QTextTableCell cell=table->cellAt(row,column);
            QTextCursor cursor=cell.firstCursorPosition();
            cursor.setPosition(cell.lastCursorPosition().position(),QTextCursor::KeepAnchor);
            const QString text=cursor.selectedText().replace(QChar::ParagraphSeparator,'\n');
            if (row==0) ui->tableWidget->setHorizontalHeaderItem(column,new QTableWidgetItem(text));
            else ui->tableWidget->setItem(row-1,column,new QTableWidgetItem(text));
        }
        ui->tableWidget->resizeRowsToContents();
    }
    m_updating=true;
    for (const SmartTaxRow& row:result.rows) {
        if (row.id=="adjustedSocial") ui->lineEdit_sb->setText(QString::number(row.value,'f',2));
        if (row.id=="adjustedFund") ui->lineEdit_gjj->setText(QString::number(row.value,'f',2));
    }
    m_updating=false;
    UpdateComputedFields();
    ui->status->setText(QStringLiteral("测算完成，正在逐字展示。原版计算口径未作政策更新。"));
    ui->pushButton_showAll->setEnabled(true);
    m_timer->start(20);
    emit CalculationShown();
}
void QGZCHDlg::AdvanceText()
{
    if (StepShowPlainText(m_line,m_character,ui->plainTextEdit,m_text)) ShowAll();
}
void QGZCHDlg::ShowAll()
{
    m_timer->stop(); ui->plainTextEdit->clear();
    for (const QString& paragraph:m_text) ui->plainTextEdit->appendHtml(paragraph);
    ui->plainTextEdit->moveCursor(QTextCursor::Start);
    ui->tableWidget->setVisible(!m_text.isEmpty());
    ui->pushButton_showAll->setEnabled(false);
    if (!m_text.isEmpty()) ui->status->setText(QStringLiteral("测算完成。清除结果会保留本次输入。"));
}
void QGZCHDlg::closeEvent(QCloseEvent* event)
{
    Invalidate();
    QDialog::closeEvent(event);
}
