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

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = 0, WorkAuthorization* authorization = nullptr);
    WorkAuthorization* Authorization() const { return m_authorization; }
#ifdef CAISHUI_ACCOUNT_CLIENT
    void SetAccountClient(class AccountClient* client);
#endif

    void RegisterModule(const AnalysisModuleDefinition& definition);
    void ShowPreviewReadyState();

public slots:
    void SetValidationResult(const QString& moduleId,
                             quint64 requestId,
                             bool passed,
                             const QString& message);
    void SetGenerating(const QString& moduleId, quint64 requestId, bool generating);
    void SetReportReady(const QString& moduleId,
                        quint64 requestId,
                        const QString& reportPath);
    void SetModuleError(const QString& moduleId,
                        quint64 requestId,
                        const QString& message);
    void SetAnalysisReady(const QString& moduleId, quint64 requestId, const AnalysisSummary& summary);
    void SetExportReady(const QString& moduleId, quint64 requestId, const QString& path);
    void ClearAnalysisSession();

signals:
    void AnalysisSessionCleared();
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
    void ActivateModule(int row);

private:
    AnalysisWorkspace* FindWorkspace(const QString& moduleId) const;
    void ShowAccountPage();

private:
    QListWidget* m_moduleList;
    QStackedWidget* m_workspaceStack;
    QMap<QString, AnalysisWorkspace*> m_workspaces;
    QMap<QString, QWidget*> m_workspacePages;
    WorkAuthorization* m_authorization;
    QWidget* m_accountPage = nullptr;
    QPushButton* m_accountButton = nullptr;
    QString m_analysisSessionAccount;
};

#endif // MAINWINDOW_H
