#pragma once
#include "../deductionitems.h"
#include <QDialog>
#include <QMap>

class QLabel;
class QCheckBox;
class QLineEdit;
class QSpinBox;
class QComboBox;
class QWidget;

class DeductionItemsDialog : public QDialog
{
    Q_OBJECT
public:
    explicit DeductionItemsDialog(const DeductionSnapshot& initial, QWidget* parent = nullptr);
    DeductionSnapshot Selection() const { return m_selection; }
private:
    void Build();
    void ReadState();
    void Refresh();
    void SetGroupEnabled(const QString& id, bool enabled);
    QCheckBox* Group(const QString& id,const QString& title,QWidget* row);
    QLineEdit* Amount(const QString& name,QWidget* row,int x,int y,int width,bool fixed);
    QCheckBox* Check(const QString& name,const QString& title,QWidget* row,int x,int y,int width);
    QLabel* Text(const QString& title,QWidget* row,int x,int y,int width,int height,const QString& color);
    DeductionRules m_rules;
    DeductionSnapshot m_selection;
    QJsonObject m_state;
    QMap<QString,QWidget*> m_rows;
    QMap<QString,QCheckBox*> m_checks;
    QMap<QString,QLineEdit*> m_amounts;
    QSpinBox* m_babyCount = nullptr;
    QSpinBox* m_childCount = nullptr;
    QComboBox* m_rentTier = nullptr;
    QLabel* m_total = nullptr;
    QLabel* m_status = nullptr;
    bool m_building = true;
};
