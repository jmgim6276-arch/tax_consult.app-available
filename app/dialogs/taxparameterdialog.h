#pragma once
#include "taxparametercatalog.h"
#include <QDialog>
class QComboBox;
class QDateEdit;
class QLineEdit;
class QTextBrowser;
class TaxParameterDialog : public QDialog
{
    Q_OBJECT
public:
    explicit TaxParameterDialog(QWidget* parent = nullptr);
private:
    void Refresh();
    TaxParameterCatalog m_catalog;
    QComboBox* m_parameter;
    QComboBox* m_region;
    QDateEdit* m_date;
    QTextBrowser* m_result;
};
