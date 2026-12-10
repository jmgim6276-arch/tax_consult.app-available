#pragma once

#include <QLayout>
#include <QList>

// Reflow from four to two or one equal column using the actual fonts, value
// strings and units of all eight cards. Single-line values must remain intact.
class FinancialMetricLayout : public QLayout
{
public:
    FinancialMetricLayout()
    {
        setContentsMargins(0, 0, 0, 0);
        setSpacing(6);
    }

    ~FinancialMetricLayout() override
    {
        while (auto* item = takeAt(0)) delete item;
    }

    void addItem(QLayoutItem* item) override
    {
        m_items.append(item);
        invalidate();
    }

    int count() const override { return m_items.size(); }
    QLayoutItem* itemAt(int i) const override { return m_items.value(i); }
    QLayoutItem* takeAt(int i) override { return i >= 0 && i < count() ? m_items.takeAt(i) : nullptr; }
    bool hasHeightForWidth() const override { return true; }
    Qt::Orientations expandingDirections() const override { return Qt::Horizontal | Qt::Vertical; }

    QSize minimumSize() const override
    {
        return QSize(cellSize().width(), heightForRows(rowCount(4)));
    }

    QSize sizeHint() const override
    {
        return QSize(4 * cellSize().width() + 3 * spacing(), minimumSize().height());
    }

    int heightForWidth(int width) const override
    {
        return heightForRows(rowCount(columnCount(width)));
    }

    void setGeometry(const QRect& area) override
    {
        QLayout::setGeometry(area);
        const int columns = columnCount(area.width());
        const int rows = rowCount(columns);
        if (!rows) return;
        const int usableWidth = qMax(0, area.width() - (columns - 1) * spacing());
        const int usableHeight = qMax(rows * cellSize().height(), area.height() - (rows - 1) * spacing());
        for (int i = 0; i < count(); ++i) {
            const int column = i % columns;
            const int row = i / columns;
            const int left = usableWidth * column / columns;
            const int top = usableHeight * row / rows;
            const QSize size(usableWidth * (column + 1) / columns - left,
                             usableHeight * (row + 1) / rows - top);
            const QPoint offset(left + column * spacing(), top + row * spacing());
            m_items[i]->setGeometry(QRect(area.topLeft() + offset, size));
        }
    }

private:
    QSize cellSize() const
    {
        QSize size(156, 92);
        for (auto* item : m_items) size = size.expandedTo(item->minimumSize());
        return size;
    }

    int columnCount(int width) const
    {
        const int cellWidth = cellSize().width();
        if (width >= 4 * cellWidth + 3 * spacing()) return 4;
        if (width >= 2 * cellWidth + spacing()) return 2;
        return 1;
    }

    int rowCount(int columns) const { return (count() + columns - 1) / columns; }

    int heightForRows(int rows) const
    {
        return rows * cellSize().height() + qMax(0, rows - 1) * spacing();
    }

    QList<QLayoutItem*> m_items;
};
