#ifndef FINANCIALWORKBOOK_H
#define FINANCIALWORKBOOK_H

#include <QHash>
#include <QList>
#include <QString>

#include <memory>

enum FinancialCellType
{
    FinancialCellEmpty,
    FinancialCellText,
    FinancialCellNumber,
    FinancialCellBoolean,
    FinancialCellError
};

struct FinancialCell
{
    FinancialCellType type;
    QString text;
    double number;
    bool boolean;
    QString location;

    FinancialCell()
        : type(FinancialCellEmpty),
          number(0.0),
          boolean(false)
    {
    }
};

class FinancialWorksheet
{
public:
    FinancialWorksheet();
    FinancialWorksheet(const QString& name, int rowCount, int columnCount);

    QString Name() const;
    int lastRow() const;
    int lastColumn() const;
    FinancialCellType cellType(int row, int column) const;
    QString readText(int row, int column) const;
    double readNumber(int row, int column) const;
    QString Location(int row, int column) const;
    void SetSource(const QString& fileName, bool excelCells);
    QString SourceFileName() const;
    void SetCell(int row, int column, const FinancialCell& cell);

private:
    static quint64 CellKey(int row, int column);
    const FinancialCell* CellAt(int row, int column) const;

private:
    QString m_name;
    int m_rowCount;
    int m_columnCount;
    QHash<quint64, FinancialCell> m_cells;
    QString m_sourceFileName;
    bool m_excelCells = false;
};

class FinancialWorkbook
{
public:
    int SheetCount() const;
    const FinancialWorksheet* SheetAt(int index) const;
    void AddSheet(const FinancialWorksheet& sheet);

private:
    QList<FinancialWorksheet> m_sheets;
};

class FinancialWorkbookReader
{
public:
    virtual ~FinancialWorkbookReader();

    // Blocking Interface. Callers must keep this work off the UI thread.
    virtual bool Read(const QString& filePath,
                      FinancialWorkbook& workbook,
                      QString& errorMessage) = 0;
};

std::unique_ptr<FinancialWorkbookReader> CreateDefaultFinancialWorkbookReader();

#endif // FINANCIALWORKBOOK_H
