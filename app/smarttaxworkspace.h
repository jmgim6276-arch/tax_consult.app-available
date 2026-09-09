#ifndef SMARTTAXWORKSPACE_H
#define SMARTTAXWORKSPACE_H

#include "smarttaxengine.h"
#include <QWidget>

class QComboBox;
class QFormLayout;
class QLabel;
class QLineEdit;
class QPushButton;
class QTextBrowser;
class SmartTaxCalculationThread;
class SmartTaxRecordImportThread;
class QTableWidget;
class QTemporaryDir;
class QScrollArea;
class QGridLayout;
class QResizeEvent;

class SmartTaxWorkspace : public QWidget
{
    Q_OBJECT
public:
    explicit SmartTaxWorkspace(QWidget* parent = 0);
    ~SmartTaxWorkspace();
    QString ResultHtml() const;
    bool SaveResult(const QString& path, QString* error = 0) const;
    bool StartRecordImport(const QString& path);
    bool OpenScenario(const QString& id);

protected:
    void resizeEvent(QResizeEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private slots:
    void ChangeScenario();
    void ChangeUnit(int index);
    void Invalidate();
    void Calculate();
    void CalculationFinished();
    void Reset();
    void Export();
    void OpenReport();
    void AddShareholder();
    void UpdateShareholderRoles();
    void UpdateConditionalFields();
    void AddRecord();
    void ShowCategories();
    void FilterCategories();

private:
    SmartTaxScenario CurrentScenario() const;
    QString RenderResult(const SmartTaxResult& result) const;
    void ShowError(const QString& message, const QString& field = QString());
    void OpenCategory(int index);
    void ScrollToTop();

    QWidget *m_home, *m_detail, *m_categoryGrid;
    QLineEdit* m_search;
    QLabel *m_catalogStatus, *m_categoryTitle;
    QGridLayout* m_grid;
    QList<QPushButton*> m_categoryButtons;
    int m_categoryIndex = -1;
    int m_gridColumns = 4;

    QList<SmartTaxScenario> m_scenarios;
    QComboBox *m_scenario, *m_unit;
    QLabel *m_description, *m_basis, *m_status;
    QFormLayout* m_form;
    QMap<QString,QWidget*> m_inputs;
    QTextBrowser* m_result;
    QPushButton *m_calculate, *m_export, *m_copy, *m_openReport;
    QTableWidget* m_shareholders;
    QTableWidget* m_records;
    QLabel* m_shareTotal;
    QTemporaryDir* m_previewDirectory;
    QScrollArea* m_inputScroll;
    SmartTaxCalculationThread* m_worker;
    SmartTaxRecordImportThread* m_importWorker = nullptr;
    QPushButton* m_recordImport = nullptr;
    QPushButton* m_sourceHelp = nullptr;
    quint64 m_revision, m_runningRevision;
    SmartTaxRequest::Unit m_currentUnit;
    QString m_resultHtml;
};
#endif
