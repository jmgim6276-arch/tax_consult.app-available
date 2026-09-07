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
    const AnalysisValidationResult result = m_adapter->Validate(
        moduleId,
        filePaths,
        parameters);
    emit ValidationFinished(moduleId, requestId, result.passed, result.message);
}

void BusinessAnalysisWorker::Generate(const QString& moduleId,
                                      quint64 requestId,
                                      const QStringList& filePaths,
                                      const AnalysisParameters& parameters)
{
    const AnalysisGenerationResult result = m_adapter->Generate(
        moduleId,
        filePaths,
        parameters);
    if (result.succeeded)
        emit ReportReady(moduleId, requestId, result.reportPath);
    else
        emit GenerationFailed(moduleId, requestId, result.message);
}

BusinessAnalysisController::BusinessAnalysisController(MainWindow* window,
                                                       BusinessAnalysisAdapter* adapter,
                                                       QObject* parent)
    : QObject(parent),
      m_worker(new BusinessAnalysisWorker(adapter))
{
    m_worker->moveToThread(&m_workerThread);

    connect(&m_workerThread, &QThread::finished,
            m_worker, &QObject::deleteLater);
    connect(window, &MainWindow::ValidationRequested,
            m_worker, &BusinessAnalysisWorker::Validate,
            Qt::QueuedConnection);
    connect(window, &MainWindow::GenerationRequested,
            m_worker, &BusinessAnalysisWorker::Generate,
            Qt::QueuedConnection);
    connect(m_worker, &BusinessAnalysisWorker::ValidationFinished,
            window, &MainWindow::SetValidationResult,
            Qt::QueuedConnection);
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
