#ifndef ANALYSISPARAMETERSWIDGET_H
#define ANALYSISPARAMETERSWIDGET_H

#include "analysisparameters.h"

#include <QFrame>

class QComboBox;
class QLabel;
class QToolButton;
class QWidget;

class AnalysisParametersWidget : public QFrame
{
    Q_OBJECT

public:
    explicit AnalysisParametersWidget(QWidget* parent = 0);

    AnalysisParameters Parameters() const;
    bool IsComplete() const;
    void SetParameters(const AnalysisParameters& parameters);
    void Clear();
    void UseFinancialOverviewLayout();

signals:
    void ParametersChanged();

private slots:
    void HandleSelectionChanged();
    void ToggleExpanded(bool expanded);

private:
    void AddOptions(QComboBox* comboBox,
                    const QList<AnalysisParameterOption>& options);
    void SetComboValue(QComboBox* comboBox, const QString& value);
    void UpdateSummary();

private:
    QToolButton* m_toggleButton;
    QLabel* m_summaryLabel;
    QWidget* m_body;
    QWidget* m_financialBody = 0;
    QComboBox* m_industryCombo;
    QComboBox* m_taxpayerTypeCombo;
    QComboBox* m_enterpriseSizeCombo;
    QComboBox* m_regionCombo;
    bool m_updating;
};

#endif // ANALYSISPARAMETERSWIDGET_H
