#include "financialworkbook.h"

FinancialWorksheet::FinancialWorksheet()
    : m_rowCount(0),
      m_columnCount(0)
{
}

FinancialWorksheet::FinancialWorksheet(const QString& name, int rowCount, int columnCount)
    : m_name(name),
      m_rowCount(rowCount),
      m_columnCount(columnCount)
{
}

QString FinancialWorksheet::Name() const
{
    return m_name;
}

int FinancialWorksheet::lastRow() const
{
    return m_rowCount;
}

int FinancialWorksheet::lastColumn() const
{
    return m_columnCount;
}

FinancialCellType FinancialWorksheet::cellType(int row, int column) const
{
    const FinancialCell* cell = CellAt(row, column);
    return cell ? cell->type : FinancialCellEmpty;
}

QString FinancialWorksheet::readText(int row, int column) const
{
    const FinancialCell* cell = CellAt(row, column);
    if (!cell)
        return QString();
    if (cell->type == FinancialCellText || cell->type == FinancialCellError)
        return cell->text;
    if (cell->type == FinancialCellBoolean)
        return cell->boolean ? QStringLiteral("TRUE") : QStringLiteral("FALSE");
    if (cell->type == FinancialCellNumber)
        return QString::number(cell->number, 'g', 15);
    return QString();
}

double FinancialWorksheet::readNumber(int row, int column) const
{
    const FinancialCell* cell = CellAt(row, column);
    return cell && cell->type == FinancialCellNumber ? cell->number : 0.0;
}

void FinancialWorksheet::SetCell(int row, int column, const FinancialCell& cell)
{
    if (row < 0 || column < 0 || row >= m_rowCount || column >= m_columnCount)
        return;
    m_cells.insert(CellKey(row, column), cell);
}

void FinancialWorksheet::SetSource(const QString& fileName, bool excelCells)
{
    m_sourceFileName = fileName;
    m_excelCells = excelCells;
}

QString FinancialWorksheet::SourceFileName() const { return m_sourceFileName; }

QString FinancialWorksheet::Location(int row, int column) const
{
    if (row < 0 || column < 0 || row >= m_rowCount || column >= m_columnCount) return QString();
    if (m_excelCells) {
        QString letters;
        for (int n = column + 1; n > 0; n = (n-1)/26)
            letters.prepend(QChar('A' + (n-1)%26));
        return letters + QString::number(row+1);
    }
    const auto* cell = CellAt(row, column);
    return cell ? cell->location : QString();
}

quint64 FinancialWorksheet::CellKey(int row, int column)
{
    return (quint64(quint32(row)) << 32) | quint32(column);
}

const FinancialCell* FinancialWorksheet::CellAt(int row, int column) const
{
    if (row < 0 || column < 0 || row >= m_rowCount || column >= m_columnCount)
        return 0;
    const QHash<quint64, FinancialCell>::const_iterator found = m_cells.constFind(CellKey(row, column));
    return found == m_cells.constEnd() ? 0 : &found.value();
}

int FinancialWorkbook::SheetCount() const
{
    return m_sheets.count();
}

const FinancialWorksheet* FinancialWorkbook::SheetAt(int index) const
{
    return index >= 0 && index < m_sheets.count() ? &m_sheets.at(index) : 0;
}

void FinancialWorkbook::AddSheet(const FinancialWorksheet& sheet)
{
    m_sheets.append(sheet);
}

FinancialWorkbookReader::~FinancialWorkbookReader()
{
}
