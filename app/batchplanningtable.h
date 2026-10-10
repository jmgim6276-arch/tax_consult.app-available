#pragma once
#include "smarttaxengine.h"
#include <QTableWidget>

class QVariantAnimation;

// Logical input columns stay compatible with request/draft/import contracts;
// the header moves optional name (4) before gross (0) for the user's ten-column view.
class BatchPlanningTable : public QTableWidget
{
public:
    explicit BatchPlanningTable(QWidget* parent = nullptr);
    void ClearResults();
    void SetResults(const QList<BatchPlanningRowResult>& rows);
    void FitColumns();
    qreal RevealProgress() const { return m_progress; }
protected:
    void resizeEvent(QResizeEvent* event) override;
private:
    QVariantAnimation* m_animation;
    qreal m_progress = 1;
};
