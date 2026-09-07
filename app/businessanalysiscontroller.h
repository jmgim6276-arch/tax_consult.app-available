#ifndef BUSINESSANALYSISCONTROLLER_H
#define BUSINESSANALYSISCONTROLLER_H

#include <QObject>
#include <QThread>

#include "businessanalysisadapter.h"

class MainWindow;

class BusinessAnalysisWorker : public QObject
{
    Q_OBJECT

public:
    explicit BusinessAnalysisWorker(BusinessAnalysisAdapter* adapter,
                                    QObject* parent = 0);
    ~BusinessAnalysisWorker();

public slots:
    void Validate(const QString& moduleId,
                  quint64 requestId,
                  const QStringList& filePaths,
                  const AnalysisParameters& parameters);
    void Generate(const QString& moduleId,
                  quint64 requestId,
                  const QStringList& filePaths,
                  const AnalysisParameters& parameters);

signals:
    void ValidationFinished(const QString& moduleId,
                            quint64 requestId,
                            bool passed,
                            const QString& message);
    void ReportReady(const QString& moduleId,
                     quint64 requestId,
                     const QString& reportPath);
    void GenerationFailed(const QString& moduleId,
                          quint64 requestId,
                          const QString& message);

private:
    BusinessAnalysisAdapter* m_adapter;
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
