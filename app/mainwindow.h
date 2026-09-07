#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "analysisparameters.h"
#include "moduledefinition.h"

#include <QMainWindow>
#include <QMap>

class AnalysisWorkspace;
class QListWidget;
class QStackedWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = 0);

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
    void ActivateModule(int row);

private:
    AnalysisWorkspace* FindWorkspace(const QString& moduleId) const;

private:
    QListWidget* m_moduleList;
    QStackedWidget* m_workspaceStack;
    QMap<QString, AnalysisWorkspace*> m_workspaces;
    QMap<QString, QWidget*> m_workspacePages;
};

#endif // MAINWINDOW_H
