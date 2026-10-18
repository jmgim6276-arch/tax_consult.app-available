#ifndef BUSINESSANALYSISCONTROLLER_H
#define BUSINESSANALYSISCONTROLLER_H

#include <QObject>
#include <QThread>

#include "businessanalysisadapter.h"
#include "workauthorization.h"

class MainWindow;

class BusinessAnalysisWorker : public QObject
{
    Q_OBJECT

public:
    explicit BusinessAnalysisWorker(BusinessAnalysisAdapter* adapter,
                                    QObject* parent = 0);
    ~BusinessAnalysisWorker();
    void SetAuthorization(WorkAuthorization* authorization) { m_authorization = authorization; }

public slots:
    void PreviewInvoices(quint64 requestId, quint64 authorizationRevision, const QStringList& files);
    void Validate(const QString& moduleId,
                  quint64 requestId,
                  const QStringList& filePaths,
                  const AnalysisParameters& parameters);
    void Generate(const QString& moduleId,
                  quint64 requestId,
                  const QStringList& filePaths,
                  const AnalysisParameters& parameters);
    void Review(const QString& moduleId, quint64 requestId, const QStringList& files,
                const AnalysisParameters& parameters);
    void Export(const QString& moduleId, quint64 requestId, const AnalysisExportRequest& request);

signals:
    void InvoiceImportFinished(quint64 requestId, quint64 authorizationRevision, bool passed,
                               const QString& message, const InvoicePreviewData& preview);
    void ValidationFinished(const QString& moduleId,
                            quint64 requestId,
                            bool passed,
                            const QString& message);
    void InvoicePreviewReady(const QString& moduleId, quint64 requestId,
                             const InvoicePreviewData& preview);
    void FinancialPreviewReady(const QString& moduleId, quint64 requestId,
                               const FinancialPreviewData& preview);
    void ReportReady(const QString& moduleId,
                     quint64 requestId,
                     const QString& reportPath);
    void GenerationFailed(const QString& moduleId,
                          quint64 requestId,
                          const QString& message);
    void AnalysisReady(const QString& moduleId, quint64 requestId, const AnalysisSummary& summary);
    void ExportReady(const QString& moduleId, quint64 requestId, const QString& path);

private:
    BusinessAnalysisAdapter* m_adapter;
    WorkAuthorization* m_authorization = nullptr;
};

class BusinessAnalysisController : public QObject
{
public:
    BusinessAnalysisController(MainWindow* window,
                               BusinessAnalysisAdapter* adapter,
                               QObject* parent = 0);
    ~BusinessAnalysisController();

private:
    QThread m_workerThread;
    BusinessAnalysisWorker* m_worker;
};

#endif // BUSINESSANALYSISCONTROLLER_H
