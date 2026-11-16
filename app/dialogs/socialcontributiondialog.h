#pragma once

#include "socialcontribution.h"
#include <QDialog>
#include <QList>

class QLabel;
class QLineEdit;
class QDoubleSpinBox;
class QPushButton;
class QFrame;
class QComboBox;

class SocialContributionDialog : public QDialog
{
    Q_OBJECT
public:
    explicit SocialContributionDialog(const SocialContributionRules& initial, QWidget* parent = nullptr);
    SocialContributionRules Selection() const { return m_draft; }
protected:
    void changeEvent(QEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;
private:
    void SelectRegion(QString id, const SocialContributionRules* saved = nullptr);
    void Refresh();
    bool ReadBases();
    bool AllowReplace();
    void SaveDefault();
    void LoadDefault();
    void Confirm();
    void Status(const QString& message);
    QList<SocialContributionRules> m_regions;
    SocialContributionRules m_draft;
    SocialContributionRules m_initial;
    QList<QPushButton*> m_regionButtons;
    QLineEdit* m_bases[2] = {};
    QLabel* m_reference = nullptr;
    bool m_dirty = false;
    bool m_loading = false;
    QLineEdit* m_amounts[7][2] = {};
    QComboBox* m_rateStates[7][2] = {};
    QDoubleSpinBox* m_rates[7][2] = {};
    QLabel* m_percents[7][2] = {};
    QLineEdit* m_totals[3] = {};
    QPushButton* m_confirm = nullptr;
    QLabel* m_status = nullptr;
    QFrame* m_header = nullptr;
    QPoint m_dragOffset;
    bool m_dragging = false;
};
