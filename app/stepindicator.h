#ifndef STEPINDICATOR_H
#define STEPINDICATOR_H

#include <QWidget>

class StepIndicator : public QWidget
{
    Q_OBJECT

public:
    explicit StepIndicator(QWidget* parent = 0);

    void SetStage(int stage);
    int Stage() const;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    int m_stage;
};

#endif // STEPINDICATOR_H
