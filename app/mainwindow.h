#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "analysisparameters.h"
#include "analysisreview.h"
#include "moduledefinition.h"
#include "workauthorization.h"

#include <QMainWindow>
#include <QMap>

class AnalysisWorkspace;
class QListWidget;
class QStackedWidget;
class QPushButton;
class QFrame;
class QLabel;
class QLineEdit;
class SmartTaxWorkspace;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = 0, WorkAuthorization* authorization = nullptr,
                        bool reportTestOnly = false, bool accountFirst = false);
    WorkAuthorization* Authorization() const { return m_authorization; }
#ifdef CAISHUI_ACCOUNT_CLIENT
    void SetAccountClient(class AccountClient* client, class PayslipService* payslipService = nullptr);
#endif

    void RegisterModule(const AnalysisModuleDefinition& definition);
    void ShowPreviewReadyState();

public slots:
    void SetInvoiceImportResult(quint64 requestId, quint64 authorizationRevision, bool passed,
                                const QString& message, const InvoicePreviewData& preview);
    void SetValidationResult(const QString& moduleId,
                             quint64 requestId,
                             bool passed,
                             const QString& message);
    void SetInvoicePreview(const QString& moduleId, quint64 requestId,
                           const InvoicePreviewData& preview);
    void SetFinancialPreview(const QString& moduleId, quint64 requestId,
                             const FinancialPreviewData& preview);
    void SetGenerating(const QString& moduleId, quint64 requestId, bool generating);
    void SetReportReady(const QString& moduleId,
                        quint64 requestId,
                        const QString& reportPath);
    void SetModuleError(const QString& moduleId,
                        quint64 requestId,
                        const QString& message);
    void SetAnalysisReady(const QString& moduleId, quint64 requestId, const AnalysisSummary& summary);
    void SetExportReady(const QString& moduleId, quint64 requestId, const QString& path);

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

protected:
    void changeEvent(QEvent* event) override;

private slots:
    void ActivateModule(int row);
    void ShowReportCenterPage();

private:
    AnalysisWorkspace* FindWorkspace(const QString& moduleId) const;
    QWidget* EnsureModulePage(const QString& moduleId);
    void ShowAccountPage();
    void OpenReportEntry(const QString& moduleId, const QString& reportId);
    void SetSidebarCollapsed(bool collapsed);
    void UpdateSidebarResources(const QString& scenarioId);
    void ApplyReadabilityScale(qreal factor);

private:
    QListWidget* m_moduleList;
    QStackedWidget* m_workspaceStack;
    QFrame* m_sidebar = nullptr;
    QWidget* m_sidebarResources = nullptr;
    bool m_sidebarCollapsed = false;
    QString m_sidebarScenarioId;
    QLabel* m_headerTitle = nullptr;
    QLineEdit* m_headerSearch = nullptr;
    SmartTaxWorkspace* m_smartTax = nullptr;
    QPushButton* m_sidebarToggle = nullptr;
    QPushButton* m_reportCenterButton = nullptr;
    QWidget* m_reportCenterPage = nullptr;
    QMap<QString, AnalysisWorkspace*> m_workspaces;
    QMap<QString, QWidget*> m_workspacePages;
    QMap<QString, AnalysisModuleDefinition> m_definitions;
#ifdef CAISHUI_ACCOUNT_CLIENT
    class PayslipService* m_payslipService = nullptr;
#endif
    WorkAuthorization* m_authorization;
    QWidget* m_accountPage = nullptr;
    QPushButton* m_accountButton = nullptr;
};

#endif // MAINWINDOW_H
