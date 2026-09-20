#ifndef ANALYSISRESULTWIDGET_H
#define ANALYSISRESULTWIDGET_H

#include "analysisreview.h"
#include <QWidget>

class QLabel;
class QComboBox;
class QPushButton;
class QTextBrowser;
class ReadingView;

class AnalysisResultWidget : public QWidget
{
    Q_OBJECT
public:
    explicit AnalysisResultWidget(QWidget* appearancePanel, QWidget* parent = 0);
    void SetSummary(const AnalysisSummary& summary);
    void SetBusy(bool busy);
    void SetExportStatus(const QString& message, bool canOpen);
    QString ReportType() const;
    QString Format() const;
    static QString MetricsHtml(const QVector<AnalysisDisplayMetric>& metrics, bool details);

signals:
    ExportClicked();
    BackClicked();
    OpenClicked();
    OpenFolderClicked();
    CancelClicked();
    SelectionChanged();

private:
    QLabel* m_company;
    QLabel* m_context;
    QTextBrowser* m_summary;
    ReadingView* m_reading;
    QComboBox* m_reportType;
    QComboBox* m_format;
    QWidget* m_appearancePanel;
    QLabel* m_exportStatus;
    QPushButton* m_generate;
    QPushButton* m_back;
    QPushButton* m_open;
    QPushButton* m_folder;
    QPushButton* m_cancel;
};
#endif
