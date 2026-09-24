#ifndef STEPINDICATOR_H
#define STEPINDICATOR_H

#include <QWidget>
#include <QStringList>

class StepIndicator : public QWidget
{
    Q_OBJECT

public:
    explicit StepIndicator(QWidget* parent = 0);

    void SetStage(int stage);
    void SetLabels(const QStringList& labels);
    int Stage() const;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    int m_stage;
    QStringList m_labels;
};

#endif // STEPINDICATOR_H
