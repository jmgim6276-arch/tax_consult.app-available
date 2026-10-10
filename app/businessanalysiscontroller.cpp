#include "businessanalysiscontroller.h"

#include "mainwindow.h"

BusinessAnalysisWorker::BusinessAnalysisWorker(BusinessAnalysisAdapter* adapter,
                                               QObject* parent)
    : QObject(parent),
      m_adapter(adapter)
{
}

BusinessAnalysisWorker::~BusinessAnalysisWorker()
{
    delete m_adapter;
}

void BusinessAnalysisWorker::Validate(const QString& moduleId,
                                      quint64 requestId,
                                      const QStringList& filePaths,
                                      const AnalysisParameters& parameters)
{
    if (m_authorization && !m_authorization->Allows(moduleId)) {
        emit ValidationFinished(moduleId, requestId, false, QStringLiteral("请先在“账号与设备”中登录并开通此模块。")); return;
    }
    const AnalysisValidationResult result = m_adapter->Validate(
        moduleId,
        filePaths,
        parameters);
    if (result.passed && moduleId == QStringLiteral("purchase-sales-invoices"))
        emit InvoicePreviewReady(moduleId, requestId, result.invoicePreview);
    if (result.passed && moduleId == QStringLiteral("financial-statements"))
        emit FinancialPreviewReady(moduleId, requestId, result.financialPreview);
    emit ValidationFinished(moduleId, requestId, result.passed, result.message);
}

void BusinessAnalysisWorker::Generate(const QString& moduleId,
                                      quint64 requestId,
                                      const QStringList& filePaths,
                                      const AnalysisParameters& parameters)
{
    if (m_authorization && !m_authorization->Allows(moduleId)) {
        emit GenerationFailed(moduleId, requestId, QStringLiteral("此模块当前无有效权限，请重新连接账号服务。")); return;
    }
    const AnalysisGenerationResult result = m_adapter->Generate(
        moduleId,
        filePaths,
        parameters);
    if (result.succeeded)
        emit ReportReady(moduleId, requestId, result.reportPath);
    else
        emit GenerationFailed(moduleId, requestId, result.message);
}

void BusinessAnalysisWorker::Review(const QString& moduleId, quint64 requestId,
                                    const QStringList& files, const AnalysisParameters& parameters)
{
    if (m_authorization && !m_authorization->Allows(moduleId)) {
        emit GenerationFailed(moduleId, requestId, QStringLiteral("此模块当前无有效权限，请重新连接账号服务。")); return;
    }
    const AnalysisReviewResult result = m_adapter->Review(moduleId, files, parameters);
    if (result.succeeded) emit AnalysisReady(moduleId, requestId, result.summary);
    else emit GenerationFailed(moduleId, requestId, result.message);
}

void BusinessAnalysisWorker::Export(const QString& moduleId, quint64 requestId,
                                    const AnalysisExportRequest& request)
{
    if (m_authorization && !m_authorization->Allows(moduleId)) {
        emit GenerationFailed(moduleId, requestId, QStringLiteral("此模块当前无有效权限，请重新连接账号服务。")); return;
    }
    const AnalysisGenerationResult result = m_adapter->Export(moduleId, request);
    if (result.succeeded) emit ExportReady(moduleId, requestId, result.reportPath);
    else emit GenerationFailed(moduleId, requestId, result.message);
}

BusinessAnalysisController::BusinessAnalysisController(MainWindow* window,
                                                       BusinessAnalysisAdapter* adapter,
                                                       QObject* parent)
    : QObject(parent),
      m_worker(new BusinessAnalysisWorker(adapter))
{
    qRegisterMetaType<AnalysisSummary>("AnalysisSummary");
    qRegisterMetaType<InvoicePreviewData>("InvoicePreviewData");
    qRegisterMetaType<FinancialPreviewData>("FinancialPreviewData");
    m_worker->SetAuthorization(window->Authorization());
    qRegisterMetaType<AnalysisExportRequest>("AnalysisExportRequest");
    m_worker->moveToThread(&m_workerThread);

    connect(&m_workerThread, &QThread::finished,
            m_worker, &QObject::deleteLater);
    connect(window, &MainWindow::ValidationRequested,
            m_worker, &BusinessAnalysisWorker::Validate,
            Qt::QueuedConnection);
    connect(window, &MainWindow::GenerationRequested,
            m_worker, &BusinessAnalysisWorker::Generate,
            Qt::QueuedConnection);
    connect(window, &MainWindow::ReviewRequested, m_worker, &BusinessAnalysisWorker::Review, Qt::QueuedConnection);
    connect(window, &MainWindow::ExportRequested, m_worker, &BusinessAnalysisWorker::Export, Qt::QueuedConnection);
    connect(m_worker, &BusinessAnalysisWorker::AnalysisReady, window, &MainWindow::SetAnalysisReady, Qt::QueuedConnection);
    connect(m_worker, &BusinessAnalysisWorker::ExportReady, window, &MainWindow::SetExportReady, Qt::QueuedConnection);
    connect(m_worker, &BusinessAnalysisWorker::ValidationFinished,
            window, &MainWindow::SetValidationResult,
            Qt::QueuedConnection);
    connect(m_worker, &BusinessAnalysisWorker::InvoicePreviewReady,
            window, &MainWindow::SetInvoicePreview, Qt::QueuedConnection);
    connect(m_worker, &BusinessAnalysisWorker::FinancialPreviewReady,
            window, &MainWindow::SetFinancialPreview, Qt::QueuedConnection);
    connect(m_worker, &BusinessAnalysisWorker::ReportReady,
            window, &MainWindow::SetReportReady,
            Qt::QueuedConnection);
    connect(m_worker, &BusinessAnalysisWorker::GenerationFailed,
            window, &MainWindow::SetModuleError,
            Qt::QueuedConnection);

    m_workerThread.start();
}

BusinessAnalysisController::~BusinessAnalysisController()
{
    m_workerThread.quit();
    m_workerThread.wait();
}
