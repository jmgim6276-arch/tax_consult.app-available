#ifndef ANALYSISWORKSPACE_H
#define ANALYSISWORKSPACE_H

#include "analysisparameters.h"
#include "analysisreview.h"
#include "moduledefinition.h"

#include <QWidget>

class FileSlotWidget;
class AnalysisParametersWidget;
class QLabel;
class QFrame;
class QPushButton;
class QPropertyAnimation;
class StepIndicator;
class QComboBox;
class QStackedWidget;
class AnalysisResultWidget;
class InlinePreviewWidget;
class QTableWidget;
class QTabWidget;
class QCheckBox;
class FinancialMetricCard;
class InvoiceProcessingAnalysisPanel;
class InvoiceProcessingPdfPanel;
class InvoiceTurnoverPanel;
class PayslipPanel;
class PayslipService;
class WorkAuthorization;

class AnalysisWorkspace : public QWidget
{
    Q_OBJECT

public:
    explicit AnalysisWorkspace(const AnalysisModuleDefinition& definition, QWidget* parent = 0);

    QString ModuleId() const;
    void FocusReportEntry(const QString& reportId);
    void SetAuthorization(WorkAuthorization* authorization);
    void SetPayslipService(PayslipService* service);
    QStringList SelectedFiles() const;
    AnalysisParameters SelectedParameters() const;
    void SetPreviewReadyState(const QStringList& fileNames);

public slots:
    void SetInvoiceImportResult(quint64 requestId, quint64 authorizationRevision, bool passed,
                                const QString& message, const InvoicePreviewData& preview);
    void SetValidationResult(quint64 requestId, bool passed, const QString& message);
    void SetGenerating(quint64 requestId, bool generating);
    void SetReportReady(quint64 requestId, const QString& reportPath);
    void SetModuleError(quint64 requestId, const QString& message);
    void SetAnalysisReady(quint64 requestId, const AnalysisSummary& summary);
    void SetExportReady(quint64 requestId, const QString& path);
    void SetInvoicePreview(quint64 requestId, const InvoicePreviewData& preview);
    void SetFinancialPreview(quint64 requestId, const FinancialPreviewData& preview);

signals:
    void InvoiceImportRequested(quint64 requestId, quint64 authorizationRevision, const QStringList& files);
    void ValidationRequested(const QString& moduleId,
                             quint64 requestId,
                             const QStringList& filePaths,
                             const AnalysisParameters& parameters);
    void GenerationRequested(const QString& moduleId,
                             quint64 requestId,
                             const QStringList& filePaths,
                             const AnalysisParameters& parameters);
    void ReviewRequested(const QString& moduleId, quint64 requestId, const QStringList& files,
                         const AnalysisParameters& parameters);
    void ExportRequested(const QString& moduleId, quint64 requestId, const AnalysisExportRequest& request);

private slots:
    void HandleFileChanged();
    void ApplyFinancialSelection(QStringList paths, bool supplement);
    void HandleParametersChanged();
    void HandleGenerateClicked();
    void HandleReportThemeChanged();
    void HandleExportClicked();
    void UpdateExportAppearance();
    void OpenGeneratedReport();

private:
    bool AllFilesSelected() const;
    bool ReportParametersReady() const;
    void InvalidateAnalysisState();
    void SetStatus(const QString& state, const QString& title, const QString& detail);
    void UpdateWorkflowState();
    void RefreshGenerateButton();
    void StartExport(bool inlinePreview);
    void UpdateInvoiceFileTable();
    void UpdateInvoicePreviewPage(int direction);
    void UpdateFinancialDashboard(const AnalysisSummary* summary);
    void UpdateFinancialIdentity();
    void ImportFinancialFiles();
    void UpdateImportedFiles();
    void RequestInvoiceImport();

private:
    AnalysisModuleDefinition m_definition;
    QList<FileSlotWidget*> m_fileSlots;
    AnalysisParametersWidget* m_parametersWidget;
    StepIndicator* m_stepIndicator;
    QFrame* m_statusBanner;
    QLabel* m_statusIcon;
    QLabel* m_statusTitle;
    QLabel* m_statusDetail;
    QPushButton* m_generateButton;
    QComboBox* m_htmlThemeCombo;
    QComboBox* m_taxHtmlThemeCombo;
    QComboBox* m_pptThemeCombo;
    QPropertyAnimation* m_statusAnimation;
    QPropertyAnimation* m_generateAnimation;
    bool m_validationPassed;
    bool m_generating;
    bool m_reportReady;
    bool m_freshParametersRequired;
    QStringList m_lastValidationRequest;
    AnalysisParameters m_lastValidationParameters;
    quint64 m_validationSequence;
    quint64 m_activeValidationRequest;
    quint64 m_generationSequence;
    quint64 m_activeGenerationRequest;
    QStackedWidget* m_pages;
    QWidget* m_uploadPage;
    QWidget* m_themesPanel;
    AnalysisResultWidget* m_resultPage;
    InlinePreviewWidget* m_inlinePreview;
    QTableWidget* m_invoiceFileTable = 0;
    QTableWidget* m_invoiceDetailTables[2] = {nullptr, nullptr};
    QLabel* m_invoiceCounts[2] = {nullptr, nullptr};
    QPushButton* m_invoicePrevious[2] = {nullptr, nullptr};
    QPushButton* m_invoiceNext[2] = {nullptr, nullptr};
    int m_invoicePages[2] = {0, 0};
    InvoicePreviewData m_invoicePreview;
    QTabWidget* m_invoiceTabs = 0;
    InvoiceProcessingAnalysisPanel* m_invoicePanel = nullptr;
    InvoiceProcessingPdfPanel* m_invoicePdfPanel = nullptr;
    PayslipPanel* m_payslipPanel = nullptr;
    InvoiceTurnoverPanel* m_invoiceTurnoverPanel = nullptr;
    WorkAuthorization* m_invoiceAuthorization = nullptr;
    quint64 m_invoiceImportSequence = 0;
    quint64 m_activeInvoiceImportRequest = 0;
    quint64 m_invoiceImportRevision = 0;
    QStringList m_invoiceImportFiles;
    InvoicePreviewData m_invoiceImportedPreview;
    QLabel* m_invoiceImportStatus = nullptr;
    QFrame* m_financialDashboard = 0;
    QLabel* m_financialCompany = 0;
    QLabel* m_financialPeriod = 0;
    QList<FinancialMetricCard*> m_metricCards;
    FinancialPreviewData m_financialPreview;
    QCheckBox* m_hideCompany = 0;
    QLabel* m_importedFiles = 0;
    QPushButton* m_supplement = nullptr;
    QString m_missingStatement;
    QString m_invoiceWarning;
    QString m_analysisId;
    QString m_generatedFile;
    QString m_pendingFormat;
    bool m_exporting;
    bool m_inlineExport;
    int m_uploadScrollPosition = 0;
};

#endif // ANALYSISWORKSPACE_H
