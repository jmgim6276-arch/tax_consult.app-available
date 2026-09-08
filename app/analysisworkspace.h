#ifndef ANALYSISWORKSPACE_H
#define ANALYSISWORKSPACE_H

#include "analysisparameters.h"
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

signals:
    void ValidationRequested(const QString& moduleId,
                             quint64 requestId,
                             const QStringList& filePaths,
                             const AnalysisParameters& parameters);
    void GenerationRequested(const QString& moduleId,
                             quint64 requestId,
                             const QStringList& filePaths,
                             const AnalysisParameters& parameters);

private slots:
    void HandleFileChanged();
    void HandleParametersChanged();
    void HandleGenerateClicked();
    void HandleReportThemeChanged();

private:
    bool AllFilesSelected() const;
    void InvalidateAnalysisState();
    void SetStatus(const QString& state, const QString& title, const QString& detail);
    void UpdateWorkflowState();
    void RefreshGenerateButton();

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
};

#endif // ANALYSISWORKSPACE_H
