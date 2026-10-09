#ifndef ANALYSISRESULTWIDGET_H
#define ANALYSISRESULTWIDGET_H

#include "analysisreview.h"
#include <QWidget>

class QLabel;
class QComboBox;
class QPushButton;
class QTextBrowser;
class ReadingView;
class QFrame;

class AnalysisResultWidget : public QWidget
{
    Q_OBJECT
public:
    explicit AnalysisResultWidget(QWidget* appearancePanel, QWidget* parent = 0);
    void SetSummary(const AnalysisSummary& summary);
    void SetDocument(const QString& html, const QString& path);
    void SetBusy(bool busy);
    void SetExportStatus(const QString& message, bool canOpen);
    QString ReportType() const;
    QString Format() const;

signals:
    ExportClicked();
    BackClicked();
    OpenClicked();
    SelectionChanged();

protected:
    void showEvent(QShowEvent* event) override;

private:
    QLabel* m_company;
    QLabel* m_context;
    QFrame* m_dashboard;
    QTextBrowser* m_summary;
    ReadingView* m_reading;
    QComboBox* m_reportType;
    QComboBox* m_format;
    QWidget* m_appearancePanel;
    QLabel* m_exportStatus;
    QPushButton* m_generate;
    QPushButton* m_back;
    QPushButton* m_open;
    int m_readingPosition = 0;
    bool m_restoreReadingPosition = false;
};
#endif
