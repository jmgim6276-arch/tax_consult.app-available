#include "pdfiumfinancialworkbookreader.h"

#include <QCoreApplication>
#include <QElapsedTimer>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QRegExp>
#include <QUuid>
#include <QVector>
#include <QtGlobal>

#include <algorithm>

namespace
{
const int kSchemaVersion = 1;
const int kStartTimeoutMilliseconds = 3000;
const int kReadTimeoutMilliseconds = 15000;
const int kMaximumResponseBytes = 32 * 1024 * 1024;
const int kMaximumPages = 200;
const int kMaximumSegments = 200000;
const int kMaximumRows = 200000;
const int kMaximumColumns = 512;

struct PdfSegment
{
    QString text;
    double left;
    double bottom;
    double right;
    double top;
};

struct PdfRow
{
    double middle;
    double height;
    QVector<PdfSegment> segments;
};

struct PdfColumn
{
    double coordinate;
    int samples;
};

QString SafeParserError(const QJsonObject& response, const QString& fallback)
{
    const QJsonObject error = response.value(QStringLiteral("error")).toObject();
    const QString code = error.value(QStringLiteral("code")).toString();
    const QString message = error.value(QStringLiteral("message")).toString();
    if (code == QStringLiteral("OCR_REQUIRED"))
        return message;
    if (code == QStringLiteral("ENCRYPTED_PDF"))
        return message;
    if (code == QStringLiteral("RESOURCE_LIMIT"))
        return message;
    if (code == QStringLiteral("PDFIUM_NOT_FOUND"))
        return message;
    return message.isEmpty() ? fallback : message;
}

bool ReadFiniteNumber(const QJsonObject& object, const QString& name, double& value)
{
    const QJsonValue candidate = object.value(name);
    if (!candidate.isDouble())
        return false;
    value = candidate.toDouble();
    return qIsFinite(value);
}

bool ParseNumericText(const QString& text, double& value)
{
    QString normalized = text.trimmed();
    if (normalized.isEmpty() || normalized == QStringLiteral("-")
            || normalized == QStringLiteral("—"))
    {
        return false;
    }
    bool negative = false;
    if ((normalized.startsWith(QLatin1Char('(')) && normalized.endsWith(QLatin1Char(')')))
            || (normalized.startsWith(QStringLiteral("（")) && normalized.endsWith(QStringLiteral("）"))))
    {
        negative = true;
        normalized = normalized.mid(1, normalized.size() - 2).trimmed();
    }
    normalized.remove(QLatin1Char(','));
    normalized.remove(QStringLiteral("，"));
    normalized.remove(QLatin1Char(' '));
    const QRegExp numericPattern(QStringLiteral("^[+-]?([0-9]+(\\.[0-9]+)?|\\.[0-9]+)$"));
    if (!numericPattern.exactMatch(normalized))
        return false;
    bool ok = false;
    value = normalized.toDouble(&ok);
    if (!ok || !qIsFinite(value))
        return false;
    if (negative)
        value = -qAbs(value);
    return true;
}

bool IsNumericFragment(const QString& text)
{
    const QString normalized = text.trimmed();
    if (normalized.isEmpty())
        return false;
    for (const QChar character : normalized)
    {
        if (character.isDigit() || character == QLatin1Char(',')
                || character == QStringLiteral("，").at(0)
                || character == QLatin1Char('.') || character == QLatin1Char('+')
                || character == QLatin1Char('-') || character == QLatin1Char('(')
                || character == QLatin1Char(')') || character == QStringLiteral("（").at(0)
                || character == QStringLiteral("）").at(0))
        {
            continue;
        }
        return false;
    }
    return true;
}

void MergeNumericFragments(PdfRow& row)
{
    if (row.segments.count() < 2)
        return;

    QVector<PdfSegment> merged;
    const double maximumGap = qMax(5.0, row.height * 1.1);
    for (const PdfSegment& segment : row.segments)
    {
        if (!merged.isEmpty())
        {
            PdfSegment& previous = merged.last();
            const double gap = segment.left - previous.right;
            if (IsNumericFragment(previous.text) && IsNumericFragment(segment.text)
                    && gap >= -1.0 && gap <= maximumGap)
            {
                previous.text += segment.text.trimmed();
                previous.left = qMin(previous.left, segment.left);
                previous.right = qMax(previous.right, segment.right);
                previous.bottom = qMin(previous.bottom, segment.bottom);
                previous.top = qMax(previous.top, segment.top);
                continue;
            }
        }
        merged.append(segment);
    }
    row.segments = merged;
}

double ColumnCoordinate(const PdfSegment& segment)
{
    double ignored = 0.0;
    if (ParseNumericText(segment.text, ignored))
        return (segment.left + segment.right) / 2.0;
    return segment.right;
}

QVector<PdfRow> ClusterRows(QVector<PdfSegment> segments)
{
    std::sort(segments.begin(), segments.end(), [](const PdfSegment& left, const PdfSegment& right) {
        const double leftMiddle = (left.top + left.bottom) / 2.0;
        const double rightMiddle = (right.top + right.bottom) / 2.0;
        if (qAbs(leftMiddle - rightMiddle) > 1.0)
            return leftMiddle > rightMiddle;
        return left.left < right.left;
    });

    QVector<PdfRow> rows;
    for (const PdfSegment& segment : segments)
    {
        const double middle = (segment.top + segment.bottom) / 2.0;
        const double height = qMax(1.0, segment.top - segment.bottom);
        int bestRow = -1;
        double bestDistance = 1e9;
        for (int index = qMax(0, rows.count() - 4); index < rows.count(); ++index)
        {
            const double tolerance = qMax(2.5, qMax(rows.at(index).height, height) * 0.45);
            const double distance = qAbs(rows.at(index).middle - middle);
            if (distance <= tolerance && distance < bestDistance)
            {
                bestRow = index;
                bestDistance = distance;
            }
        }
        if (bestRow < 0)
        {
            PdfRow row;
            row.middle = middle;
            row.height = height;
            row.segments.append(segment);
            rows.append(row);
        }
        else
        {
            PdfRow& row = rows[bestRow];
            const int count = row.segments.count();
            row.middle = (row.middle * count + middle) / (count + 1);
            row.height = qMax(row.height, height);
            row.segments.append(segment);
        }
    }

    std::sort(rows.begin(), rows.end(), [](const PdfRow& left, const PdfRow& right) {
        return left.middle > right.middle;
    });
    for (PdfRow& row : rows)
    {
        std::sort(row.segments.begin(), row.segments.end(), [](const PdfSegment& left, const PdfSegment& right) {
            return left.left < right.left;
        });
        MergeNumericFragments(row);
    }
    return rows;
}

QString PageSheetName(const QString& pageText, int pageNumber)
{
    if (pageText.contains(QStringLiteral("资产负债表")))
        return QStringLiteral("资产负债表-PDF-%1").arg(pageNumber);
    if (pageText.contains(QStringLiteral("利润表")) || pageText.contains(QStringLiteral("损益表")))
        return QStringLiteral("利润表-PDF-%1").arg(pageNumber);
    if (pageText.contains(QStringLiteral("现金流量表")))
        return QStringLiteral("现金流量表-PDF-%1").arg(pageNumber);
    return QStringLiteral("PDF第%1页").arg(pageNumber);
}

FinancialWorksheet BuildWorksheet(const QString& pageText,
                                  int pageNumber,
                                  const QVector<PdfSegment>& segments)
{
    const QVector<PdfRow> rows = ClusterRows(segments);
    if (rows.isEmpty() || rows.count() > kMaximumRows)
        return FinancialWorksheet();

    QVector<double> coordinates;
    for (const PdfRow& row : rows)
    {
        for (const PdfSegment& segment : row.segments)
            coordinates.append(ColumnCoordinate(segment));
    }
    std::sort(coordinates.begin(), coordinates.end());
    QVector<PdfColumn> columns;
    for (double coordinate : coordinates)
    {
        if (columns.isEmpty() || qAbs(columns.last().coordinate - coordinate) > 16.0)
        {
            PdfColumn column;
            column.coordinate = coordinate;
            column.samples = 1;
            columns.append(column);
        }
        else
        {
            PdfColumn& column = columns.last();
            column.coordinate = (column.coordinate * column.samples + coordinate) / (column.samples + 1);
            ++column.samples;
        }
    }
    if (columns.isEmpty() || columns.count() > kMaximumColumns)
        return FinancialWorksheet();

    FinancialWorksheet sheet(PageSheetName(pageText, pageNumber), rows.count(), columns.count());
    for (int rowIndex = 0; rowIndex < rows.count(); ++rowIndex)
    {
        const QVector<PdfSegment>& rowSegments = rows.at(rowIndex).segments;
        for (const PdfSegment& segment : rowSegments)
        {
            const QString text = segment.text.trimmed();
            if (text.isEmpty())
                continue;
            FinancialCell cell;
            cell.location = QStringLiteral("PDF 第 %1 页，文本框 (%2, %3)-(%4, %5)")
                .arg(pageNumber).arg(segment.left,0,'f',2).arg(segment.bottom,0,'f',2)
                .arg(segment.right,0,'f',2).arg(segment.top,0,'f',2);
            double number = 0.0;
            const bool numeric = ParseNumericText(text, number);
            if (numeric)
            {
                cell.type = FinancialCellNumber;
                cell.number = number;
            }
            else
            {
                cell.type = FinancialCellText;
                cell.text = text;
            }
            const double coordinate = ColumnCoordinate(segment);
            int columnIndex = 0;
            double nearest = qAbs(columns.first().coordinate - coordinate);
            for (int index = 1; index < columns.count(); ++index)
            {
                const double distance = qAbs(columns.at(index).coordinate - coordinate);
                if (distance < nearest)
                {
                    nearest = distance;
                    columnIndex = index;
                }
            }
            sheet.SetCell(rowIndex, columnIndex, cell);
        }
    }
    return sheet;
}
}

PdfiumFinancialWorkbookReader::PdfiumFinancialWorkbookReader(const QString& parserPath)
    : m_parserPath(parserPath)
{
}

bool PdfiumFinancialWorkbookReader::Read(const QString& filePath,
                                         FinancialWorkbook& workbook,
                                         QString& errorMessage)
{
    workbook = FinancialWorkbook();
    errorMessage.clear();

    const QString parserPath = ResolveParserPath();
    if (!QFileInfo(parserPath).isFile())
    {
        errorMessage = QStringLiteral("PDF 解析组件不存在，请重新安装完整业务版");
        return false;
    }

    QString requestId = QUuid::createUuid().toString();
    requestId.remove(QLatin1Char('{'));
    requestId.remove(QLatin1Char('}'));
    QJsonObject request;
    request.insert(QStringLiteral("schemaVersion"), kSchemaVersion);
    request.insert(QStringLiteral("requestId"), requestId);
    request.insert(QStringLiteral("path"), QFileInfo(filePath).absoluteFilePath());
    const QByteArray requestBytes = QJsonDocument(request).toJson(QJsonDocument::Compact) + '\n';

    QProcess process;
    process.setProgram(parserPath);
    process.setProcessChannelMode(QProcess::SeparateChannels);
    process.start(QIODevice::ReadWrite);
    if (!process.waitForStarted(kStartTimeoutMilliseconds))
    {
        errorMessage = QStringLiteral("PDF 解析组件无法启动");
        return false;
    }
    process.write(requestBytes);
    process.closeWriteChannel();

    QByteArray responseBytes;
    QElapsedTimer timer;
    timer.start();
    while (process.state() != QProcess::NotRunning)
    {
        const int remaining = kReadTimeoutMilliseconds - int(timer.elapsed());
        if (remaining <= 0)
        {
            process.kill();
            process.waitForFinished();
            errorMessage = QStringLiteral("PDF 解析超时，已终止本次请求");
            return false;
        }
        process.waitForReadyRead(qMin(remaining, 100));
        responseBytes += process.readAllStandardOutput();
        process.readAllStandardError();
        if (responseBytes.size() > kMaximumResponseBytes)
        {
            process.kill();
            process.waitForFinished();
            errorMessage = QStringLiteral("PDF 解析组件返回结果超过安全上限");
            return false;
        }
    }
    responseBytes += process.readAllStandardOutput();
    if (process.exitStatus() != QProcess::NormalExit || process.exitCode() != 0)
    {
        errorMessage = QStringLiteral("PDF 解析组件异常退出");
        return false;
    }

    QJsonParseError jsonError;
    const QJsonDocument responseDocument = QJsonDocument::fromJson(responseBytes, &jsonError);
    if (jsonError.error != QJsonParseError::NoError || !responseDocument.isObject())
    {
        errorMessage = QStringLiteral("PDF 解析组件返回了无效响应");
        return false;
    }
    const QJsonObject response = responseDocument.object();
    if (response.value(QStringLiteral("schemaVersion")).toInt(-1) != kSchemaVersion
            || response.value(QStringLiteral("requestId")).toString() != requestId)
    {
        errorMessage = QStringLiteral("PDF 解析响应版本或请求标识不匹配");
        return false;
    }
    if (response.value(QStringLiteral("status")).toString() != QStringLiteral("ok"))
    {
        errorMessage = SafeParserError(response, QStringLiteral("PDF 解析失败"));
        return false;
    }

    const QJsonArray pages = response.value(QStringLiteral("document"))
        .toObject().value(QStringLiteral("pages")).toArray();
    if (pages.isEmpty() || pages.count() > kMaximumPages)
    {
        errorMessage = QStringLiteral("PDF 页数为空或超过安全上限");
        return false;
    }

    int totalSegments = 0;
    for (const QJsonValue& pageValue : pages)
    {
        const QJsonObject page = pageValue.toObject();
        const int pageNumber = page.value(QStringLiteral("number")).toInt(0);
        const QString pageText = page.value(QStringLiteral("text")).toString();
        const QJsonArray segmentValues = page.value(QStringLiteral("segments")).toArray();
        if (pageNumber <= 0 || pageNumber > kMaximumPages || segmentValues.isEmpty())
            continue;
        totalSegments += segmentValues.count();
        if (totalSegments > kMaximumSegments)
        {
            errorMessage = QStringLiteral("PDF 文本片段超过安全上限");
            return false;
        }

        QVector<PdfSegment> segments;
        segments.reserve(segmentValues.count());
        for (const QJsonValue& segmentValue : segmentValues)
        {
            const QJsonObject value = segmentValue.toObject();
            PdfSegment segment;
            segment.text = value.value(QStringLiteral("text")).toString().trimmed();
            if (segment.text.isEmpty()
                    || !ReadFiniteNumber(value, QStringLiteral("left"), segment.left)
                    || !ReadFiniteNumber(value, QStringLiteral("right"), segment.right)
                    || !ReadFiniteNumber(value, QStringLiteral("bottom"), segment.bottom)
                    || !ReadFiniteNumber(value, QStringLiteral("top"), segment.top))
            {
                continue;
            }
            segments.append(segment);
        }
        if (!segments.isEmpty()) {
            auto sheet = BuildWorksheet(pageText, pageNumber, segments);
            sheet.SetSource(QFileInfo(filePath).fileName(), false);
            workbook.AddSheet(sheet);
        }
    }

    if (workbook.SheetCount() == 0)
    {
        errorMessage = QStringLiteral("PDF 未解析出可识别的文本表格");
        return false;
    }
    return true;
}

QString PdfiumFinancialWorkbookReader::ResolveParserPath() const
{
    if (!m_parserPath.isEmpty())
        return QFileInfo(m_parserPath).absoluteFilePath();
    const QByteArray configured = qgetenv("SYY_PDF_PARSER_PATH");
    if (!configured.isEmpty())
        return QFileInfo(QString::fromLocal8Bit(configured)).absoluteFilePath();
    return QCoreApplication::applicationDirPath() + QStringLiteral("/pdf-parser.exe");
}
