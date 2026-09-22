#include "qgthdlg.h"
#include "ui_qgthdlg.h"
#include "calculatordialogsession.h"
#include "taxparameterdialog.h"
#include "workauthorization.h"
#include <QCloseEvent>
#include <QComboBox>
QGTHDlg::QGTHDlg(QWidget* parent):QDialog(parent),ui(new Ui::QGTHDlg)
{
    ui->setupUi(this);setObjectName("qgthDialog");ui->verticalLayout->setStretch(1,1);
    setFont(QFont(QStringLiteral("Microsoft YaHei"),10));
    setStyleSheet("QDialog {background:#f5f7fa;color:#24313e;} QLineEdit,QPlainTextEdit,QComboBox {background:white;color:#24313e;} QLabel {color:#24313e;} QPushButton {padding:6px 10px;} QPushButton[primary=\"true\"] {background:#2463eb;color:white;}");
    m_session=new CalculatorDialogSession(ui->tabs,{"individual-fixed","individual-profit","individual-levy","individual-books"},this);
    const QMap<QString,QString> names={
        {"calculatorInput_individual-fixed_gross","lineEdit_sr"},{"calculatorInput_individual-fixed_assessedMonthly","lineEdit_gshded"},
        {"calculatorInput_individual-fixed_exemptMonthly","lineEdit_gsmzed"},{"calculatorInput_individual-fixed_levyRate","lineEdit_sl"},
        {"calculatorInput_individual-fixed_region","comboBox_dq"},{"calculatorInput_individual-fixed_timing","comboBox_srqdfs"},
        {"calculatorCalculate_individual-fixed","pushButton_calcdqde"},{"calculatorCalculate_individual-profit","pushButton_calchdlrl"},
        {"calculatorCalculate_individual-levy","pushButton_calchdfzl"},{"calculatorCalculate_individual-books","pushButton_calcczzs"},
        {"calculatorInput_individual-profit_profitRate","lineEdit_lrl"},{"calculatorInput_individual-levy_levyRate","lineEdit_fzl"},
        {"calculatorInput_individual-books_cost","lineEdit_cbfy"},{"calculatorInput_individual-books_social","lineEdit_sb"},
        {"calculatorInput_individual-books_fund","lineEdit_gjj"},{"calculatorInput_individual-books_special","lineEdit_zxfjkc"}};
    for(auto it=names.begin();it!=names.end();++it)if(auto widget=findChild<QWidget*>(it.key()))widget->setObjectName(it.value());
    auto deduct=findChild<QComboBox*>("calculatorInput_individual-books_deduct");
    auto update=[this,deduct](){for(const char* name:{"lineEdit_sb","lineEdit_gjj","lineEdit_zxfjkc"})findChild<QWidget*>(name)->setEnabled(deduct->currentData().toDouble()==1);};
    connect(deduct,QOverload<int>::of(&QComboBox::currentIndexChanged),this,[update](){update();});update();
    connect(ui->parameters,&QPushButton::clicked,this,[this](){if(m_authorization && !m_authorization->Allows("smart-tax"))return;TaxParameterDialog dialog(this);dialog.exec();});
    connect(ui->close,&QPushButton::clicked,this,&QDialog::close);
}
QGTHDlg::~QGTHDlg(){delete m_session;delete ui;}
void QGTHDlg::SetAuthorization(WorkAuthorization* authorization){m_authorization=authorization;m_session->SetAuthorization(authorization);}
void QGTHDlg::closeEvent(QCloseEvent* event){m_session->CancelPending();QDialog::closeEvent(event);}
