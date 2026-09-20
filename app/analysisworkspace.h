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

class AnalysisWorkspace : public QWidget
{
    Q_OBJECT

public:
    explicit AnalysisWorkspace(const AnalysisModuleDefinition& definition, QWidget* parent = 0);

    QString ModuleId() const;
    QStringList SelectedFiles() const;
    AnalysisParameters SelectedParameters() const;
    void SetPreviewReadyState(const QStringList& fileNames);

public slots:
    void SetValidationResult(quint64 requestId, bool passed, const QString& message);
    void SetGenerating(quint64 requestId, bool generating);
    void SetReportReady(quint64 requestId, const QString& reportPath);
    void SetModuleError(quint64 requestId, const QString& message);
    void SetAnalysisReady(quint64 requestId, const AnalysisSummary& summary);
    void SetExportReady(quint64 requestId, const QString& path);
    void ClearSession();

signals:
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
    void HandleParametersChanged();
    void HandleGenerateClicked();
    void HandleReportThemeChanged();
    void HandleExportClicked();
    void UpdateExportAppearance();
    void OpenGeneratedReport();
    void OpenReportFolder();
    void CancelCurrentTask();

private:
    bool AllFilesSelected() const;
    void InvalidateAnalysisState();
    void SetStatus(const QString& state, const QString& title, const QString& detail);
    void UpdateWorkflowState();
    void RefreshGenerateButton();
    void UpdateRecentOverview();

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
    QComboBox* m_financialPptThemeCombo;
    QComboBox* m_taxPptThemeCombo;
    QPropertyAnimation* m_statusAnimation;
    QPropertyAnimation* m_generateAnimation;
    bool m_validationPassed;
    bool m_generating;
    bool m_reportReady;
    bool m_freshParametersRequired;
    QStringList m_lastValidationRequest;
    AnalysisParameters m_lastValidationParameters;
    AnalysisParameters m_completedReportParameters;
    quint64 m_validationSequence;
    quint64 m_activeValidationRequest;
    quint64 m_generationSequence;
    quint64 m_activeGenerationRequest;
    QStackedWidget* m_pages;
    QWidget* m_uploadPage;
    QWidget* m_themesPanel;
    AnalysisResultWidget* m_resultPage;
    QString m_analysisId;
    QString m_generatedFile;
    QString m_pendingFormat;
    bool m_exporting;
    AnalysisSummary m_recentSummary;
    QFrame* m_recentPanel = nullptr;
    QLabel* m_recentMetadata = nullptr;
    QLabel* m_recentMetrics = nullptr;
    QPushButton* m_recentButton = nullptr;
    QPushButton* m_cancelButton = nullptr;
};

#endif // ANALYSISWORKSPACE_H
