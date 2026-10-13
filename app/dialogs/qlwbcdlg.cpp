#include "qlwbcdlg.h"
#include "ui_qlwbcdlg.h"
#include "calculatordialogsession.h"
#include "taxparameterdialog.h"
#include "workauthorization.h"
#include <QCloseEvent>
QLWBCDlg::QLWBCDlg(QWidget* parent):QDialog(parent),ui(new Ui::QLWBCDlg)
{
    ui->setupUi(this);setObjectName("qlwbcDialog");
    ui->verticalLayout->setStretch(1,1);
    setFont(QFont(QStringLiteral("Microsoft YaHei"),10));
    setStyleSheet("QDialog {background:#f5f7fa;color:#24313e;} QLineEdit,QPlainTextEdit,QComboBox {background:white;color:#24313e;} QLabel {color:#24313e;} QPushButton {padding:6px 10px;} QPushButton[primary=\"true\"] {background:#2463eb;color:white;}");
    m_session=new CalculatorDialogSession(ui->tabs,{"labor-payments","labor-net","labor-settlement","personal-business","personal-business-net"},this);
    const QMap<QString,QString> names={
        {"calculatorInput_labor-payments_gross","lineEdit_dbzfje"},{"calculatorInput_labor-payments_payments","lineEdit_dbbs"},
        {"calculatorInput_labor-payments_region","comboBox_dq"},{"calculatorCalculate_labor-payments","pushButton_dcjs"},
        {"calculatorOutput_labor-payments","plainTextEdit_dcjs"},{"calculatorInput_labor-net_net","lineEdit_dcds"},
        {"calculatorCalculate_labor-net","pushButton_dcsqje"},{"calculatorOutput_labor-net","plainTextEdit_dcsqje"},
        {"calculatorInput_labor-settlement_gross","lineEdit_lwbc"},{"calculatorInput_labor-settlement_salaryAnnual","lineEdit_gz"},
        {"calculatorInput_labor-settlement_social","lineEdit_sb"},{"calculatorInput_labor-settlement_fund","lineEdit_gjj"},
        {"calculatorInput_labor-settlement_special","lineEdit_zxfjkc"},{"calculatorCalculate_labor-settlement","pushButton_hsqj"},
        {"calculatorOutput_labor-settlement","plainTextEdit_hsqj"},{"calculatorInput_personal-business_gross","lineEdit_jysdsrords"},
        {"calculatorInput_personal-business_costOrProfitRate","lineEdit_lrlorbqcb"},{"calculatorInput_personal-business_prepaid","lineEdit_qqgs"},
        {"calculatorCalculate_personal-business","pushButton_jysd"},{"calculatorOutput_personal-business","plainTextEdit_jysd"}};
    for(auto it=names.begin();it!=names.end();++it)if(auto widget=findChild<QWidget*>(it.key()))widget->setObjectName(it.value());
    connect(ui->parameters,&QPushButton::clicked,this,[this](){if(m_authorization && !m_authorization->Allows("smart-tax"))return;TaxParameterDialog dialog(this);dialog.exec();});
    connect(ui->close,&QPushButton::clicked,this,&QDialog::close);
}
QLWBCDlg::~QLWBCDlg(){delete m_session;delete ui;}
void QLWBCDlg::SetAuthorization(WorkAuthorization* authorization){m_authorization=authorization;m_session->SetAuthorization(authorization);}
void QLWBCDlg::closeEvent(QCloseEvent* event){m_session->CancelPending();QDialog::closeEvent(event);}
