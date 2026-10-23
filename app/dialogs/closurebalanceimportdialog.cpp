#include "closurebalanceimportdialog.h"
#include "closurebalanceimport.h"
#include "businessworkbookreader.h"
#include "smarttaxengine.h"
#include "workauthorization.h"
#include <QThread>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QProgressBar>
#include <QPushButton>
#include <QTimer>

class ClosureBalanceReadThread : public QThread {
public:
    QString path,error;FinancialWorkbook workbook;bool ok=false;
    void run() override {BusinessWorkbookReader reader;ok=reader.Read(path,workbook,error);}
};
ClosureBalanceImportDialog::ClosureBalanceImportDialog(QWidget* parent):QDialog(parent)
{
    setObjectName("closureBalanceImport");setWindowTitle(QStringLiteral("导入资产负债表"));
    setMinimumWidth(360);
    auto layout=new QVBoxLayout(this);
    m_status=new QLabel(QStringLiteral("正在识别期末余额，完成后自动回填（元）…"),this);
    m_status->setObjectName("closureImportStatus");m_status->setWordWrap(true);layout->addWidget(m_status);
    auto progress=new QProgressBar(this);progress->setRange(0,0);
    progress->setAccessibleName(QStringLiteral("正在识别财报"));layout->addWidget(progress);
    auto footer=new QHBoxLayout;footer->addStretch();layout->addLayout(footer);
    auto cancel=new QPushButton(QStringLiteral("取消导入"),this);cancel->setObjectName("closureCancelImport");
    cancel->setAutoDefault(false);footer->addWidget(cancel);
    connect(cancel,&QPushButton::clicked,this,&QDialog::reject);
    auto timer=new QTimer(this);
    connect(timer,&QTimer::timeout,this,[this](){
        if(!AuthorizationCurrent()){m_values.clear();reject();}
    });timer->start(100);
}
bool ClosureBalanceImportDialog::AuthorizationCurrent() const
{
    if(m_hasAuthorizationSnapshot && (m_authorization!=m_readAuthorization ||
        (m_authorization && m_authorization->Revision()!=m_readAuthorizationRevision)))return false;
    return !m_authorization || m_authorization->Allows("smart-tax");
}
bool ClosureBalanceImportDialog::Start(const QString& path)
{
    if(m_worker || path.isEmpty() || (m_authorization && !m_authorization->Allows("smart-tax")))return false;
    m_values.clear();m_error.clear();
    m_readAuthorization=m_authorization;
    m_readAuthorizationRevision=m_authorization?m_authorization->Revision():0;
    m_hasAuthorizationSnapshot=true;
    auto worker=new ClosureBalanceReadThread;worker->path=path;m_worker=worker;
    // The bounded reader owns no dialog state; cancel safely detaches it.
    connect(worker,&QThread::finished,this,[this,worker](){
        m_worker=nullptr;
        if(!AuthorizationCurrent()){m_values.clear();reject();return;}
        if(worker->ok)SetWorkbook(worker->workbook,QString());
        else {m_values.clear();m_error=QStringLiteral("导入失败：")+worker->error;reject();}
    });
    connect(worker,&QThread::finished,worker,&QObject::deleteLater);worker->start();return true;
}
void ClosureBalanceImportDialog::SetWorkbook(const FinancialWorkbook& workbook,const QString& source)
{
    Q_UNUSED(source);
    m_values.clear();m_error.clear();
    if(!AuthorizationCurrent()){reject();return;}
    QMap<QString,double> values;
    if(!ClosureBalanceImport::Extract(workbook,values,m_error)){reject();return;}
    for(const auto& scenario:SmartTaxEngine::Scenarios())if(scenario.id=="company-closure")
        for(const auto& field:scenario.fields)if(field.kind==SmartTaxField::Money &&
            (values.value(field.id)<field.minimum || values.value(field.id)>field.maximum)) {
            m_error=field.label+QStringLiteral("超出该科目允许范围，未回填本次数据。");reject();return;
        }
    m_values=values;accept();
}
