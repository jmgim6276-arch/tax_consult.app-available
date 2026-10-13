#pragma once
#include "monthlyemployeeio.h"
#include <QWidget>
#include <functional>

class QTableWidget;
class QPushButton;
class QLabel;
class QThread;
class MonthlyPayrollPanel : public QWidget
{
    Q_OBJECT
public:
    explicit MonthlyPayrollPanel(MonthlyEmployeePayroll::BasicMode mode,bool allowPagination,QWidget* parent=nullptr);
    ~MonthlyPayrollPanel();
    void SetAuthorizationCheck(const std::function<bool()>& check) {m_authorized=check;}
    void SetActive(bool active);
    bool StartImport(const QString& path);
    void SetInputs(const QList<MonthlyEmployeePayroll::Input>& inputs);
    QString ResultHtml() const;
    bool SaveResult(const QString& path,QString* error=nullptr) const;
    bool Calculate();
    void AddEmployee();
    void ClearResult() {Invalidate();Refresh();}
    void ClearInputs() {ClearAll();}
    int EmployeeCount() const {return m_cells.size();}
    bool ImportRunning() const {return m_import!=nullptr;}
signals:
    void ResultChanged();
protected:
    void resizeEvent(QResizeEvent* event) override;
    void showEvent(QShowEvent* event) override;
    void hideEvent(QHideEvent* event) override;
    bool eventFilter(QObject* object,QEvent* event) override;
private:
    bool Authorized() const;
    void Refresh();
    void Changed(int row,int column);
    void Invalidate(const QString& message=QString());
    bool Inputs(QList<MonthlyEmployeePayroll::Input>& inputs,QString& error) const;
    void ClearColumn(int column);
    void ClearAll();
    MonthlyEmployeePayroll::BasicMode m_mode;
    QList<QStringList> m_cells;
    QList<bool> m_netInput;
    MonthlyEmployeePayroll::Result m_result;
    QTableWidget* m_table;
    QLabel *m_status,*m_summary,*m_pageLabel;
    QPushButton *m_importButton,*m_calculate,*m_export,*m_previous,*m_next;
    QThread* m_import=nullptr;
    std::function<bool()> m_authorized;
    int m_page=0,m_pageSize=10;
    quint64 m_revision=0;
    bool m_active=false,m_refreshing=false,m_allowPagination=false;
};
