#pragma once
#include "smarttaxengine.h"
#include <QWidget>
#include <functional>

class QRadioButton;
class QLineEdit;
class QTableWidget;
class QPushButton;
class QLabel;
class QThread;
class QDialog;

// Owns only the capital-reduction page. Tax decisions remain in SmartTaxEngine.
class CapitalReductionPanel : public QWidget
{
    Q_OBJECT
public:
    explicit CapitalReductionPanel(QWidget* parent=nullptr);
    ~CapitalReductionPanel();
    void SetAuthorizationCheck(const std::function<bool()>& check) {m_authorized=check;}
    void SetRenderer(const std::function<QString(const SmartTaxResult&)>& render) {m_render=render;}
    void SetActive(bool active);
    void SetRecords(const QList<QMap<QString,double>>& records,const QStringList& names);
    bool StartImport(const QString& path);
    bool Calculate();
    void ClearResult();
    void ClearInputs();
    void ResetInputs();
    QString ResultHtml() const {return m_resultHtml;}
    bool SaveResult(const QString& path,QString* error=nullptr) const;
    SmartTaxRequest Request() const;
    int ShareholderCount() const {return m_records.size();}
    bool Busy() const {return m_calculation || m_import;}
    void EditShareholder(int row=-1);
signals:
    void ResultChanged();
    void FlowRequested();
protected:
    void resizeEvent(QResizeEvent* event) override;
    void hideEvent(QHideEvent* event) override;
private:
    bool Authorized() const;
    void Invalidate(const QString& message=QString());
    void Refresh();
    void FitColumns();
    void UpdateControls();
    void RemoveShareholder(int row);
    void ShowOriginalHelp(int index);
    static SmartTaxScenario Scenario();
    QRadioButton *m_equal,*m_unequal;
    QLineEdit *m_rate,*m_profit;
    QTableWidget* m_table;
    QLabel *m_count,*m_status;
    QPushButton *m_add,*m_clearInputs,*m_calculate,*m_export,*m_importMenu;
    QList<QMap<QString,double>> m_records;
    QStringList m_names;
    SmartTaxResult m_result;
    QString m_resultHtml;
    QThread *m_calculation=nullptr,*m_import=nullptr;
    QDialog* m_editor=nullptr;
    quint64 m_revision=0;
    bool m_active=false,m_refreshing=false;
    std::function<bool()> m_authorized;
    std::function<QString(const SmartTaxResult&)> m_render;
};
