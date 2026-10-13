#pragma once
#include "financialworkbook.h"
#include <QDialog>
#include <QMap>
#include <QPoint>
class QTableWidget;
class QComboBox;
class QLabel;
class QCheckBox;
class QPushButton;
class ClosureBalanceReadThread;
class WorkAuthorization;
class ClosureBalanceImportDialog : public QDialog {
    Q_OBJECT
public:
    explicit ClosureBalanceImportDialog(QWidget* parent = nullptr);
    void SetAuthorization(WorkAuthorization* authorization){m_authorization=authorization;}
    bool Start(const QString& path);
    void SetWorkbook(const FinancialWorkbook& workbook,const QString& source);
    QMap<QString,double> Values() const {return m_values;}
private:
    void ChangeSheet();
    void Refresh();
    void Confirm();
    FinancialWorkbook m_workbook;
    QMap<QString,QPoint> m_mapping;
    QMap<QString,double> m_values;
    QStringList m_fields;
    QTableWidget *m_source,*m_preview;
    QComboBox *m_sheet,*m_unit;
    QLabel *m_status,*m_path,*m_cellText;
    QCheckBox* m_confirm;
    QPushButton *m_apply,*m_open;
    ClosureBalanceReadThread* m_worker = nullptr;
    WorkAuthorization* m_authorization = nullptr;
};
