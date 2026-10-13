#include "qkpjsdlg.h"
#include "ui_qkpjsdlg.h"
#include "calculatordialogsession.h"
#include <QCloseEvent>
QKPJSDlg::QKPJSDlg(QWidget* parent):QDialog(parent),ui(new Ui::QKPJSDlg)
{
    ui->setupUi(this);setObjectName("qkpjsDialog");ui->verticalLayout->setStretch(1,1);
    setFont(QFont(QStringLiteral("Microsoft YaHei"),10));
    setStyleSheet("QDialog {background:#f5f7fa;color:#24313e;} QLineEdit,QPlainTextEdit,QComboBox {background:white;color:#24313e;} QLabel {color:#24313e;} QPushButton {padding:6px 10px;} QPushButton[primary=\"true\"] {background:#2463eb;color:white;}");
    m_session=new CalculatorDialogSession(ui->tabs,{"invoice-general","invoice-small"},this);
    const QMap<QString,QString> names={
        {"calculatorInput_invoice-general_gross","lineEdit_kphsje"},{"calculatorInput_invoice-general_cost","lineEdit_cbhsje"},
        {"calculatorInput_invoice-general_expenses","lineEdit_fy"},{"calculatorInput_invoice-general_region","comboBox_dq"},
        {"calculatorInput_invoice-general_outputRate","comboBox_xx"},{"calculatorInput_invoice-general_inputType","comboBox_jx"},
        {"calculatorCalculate_invoice-general","pushButton_calc"},{"calculatorClear_invoice-general","pushButton_reset"}};
    for(auto it=names.begin();it!=names.end();++it)if(auto widget=findChild<QWidget*>(it.key()))widget->setObjectName(it.value());
    connect(ui->close,&QPushButton::clicked,this,&QDialog::close);
}
QKPJSDlg::~QKPJSDlg(){delete m_session;delete ui;}
void QKPJSDlg::SetAuthorization(WorkAuthorization* authorization){m_session->SetAuthorization(authorization);}
void QKPJSDlg::closeEvent(QCloseEvent* event){m_session->CancelPending();QDialog::closeEvent(event);}
