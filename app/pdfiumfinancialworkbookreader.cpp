#include "pdfhelperpaths.h"
#include "pdfiumfinancialworkbookreader.h"

#include <QCoreApplication>
#include <QElapsedTimer>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include "wordrenderjob.h"
#include <memory>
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
    QVector<PdfSegment> parts;
    bool subjectText = false;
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

QVector<PdfRow> ClusterRows(QVector<PdfSegment> segments, bool mergeNumbers = true)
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
        if (mergeNumbers) MergeNumericFragments(row);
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

FinancialWorksheet BuildGenericWorksheet(const QString& pageText,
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

QString HeaderText(QString text)
{
    return text.remove(QRegExp(QStringLiteral("\\s")));
}

bool IsSubjectHeader(const QString& text)
{
    return text == QStringLiteral("资产") || text == QStringLiteral("项目")
        || text == QStringLiteral("科目") || text.startsWith(QStringLiteral("负债和所有者权益"))
        || text.startsWith(QStringLiteral("负债及所有者权益"));
}

bool IsAmountHeader(const QString& text)
{
    return QRegExp(QStringLiteral("^(期末|期初|年初|年末|本月|本年|本期|上期|上年|当期|年终|月末|季末).*(余额|金额|累计|发生额)$"))
        .exactMatch(text);
}

// A compact balance sheet can wrap the right-hand equity caption around
// the baseline of its row number. Reassemble the *printed caption* before
// expanding amount runs: a lone closing parenthesis must not be assigned to
// the preceding opening-balance column. Never concatenate amounts or guess
// a missing part from the row number or the values.
void JoinWrappedEquityCaptions(QVector<PdfSegment>& segments,
                              const QVector<PdfSegment>& headers, double headerMiddle)
{
    int column = -1;
    for (int i = 1; i + 1 < headers.size(); ++i) {
        const auto title = HeaderText(headers[i].text);
        if (IsSubjectHeader(title) && title.startsWith(QStringLiteral("负债"))
                && IsAmountHeader(HeaderText(headers[i-1].text))
                && HeaderText(headers[i+1].text) == QStringLiteral("行次")) {
            column = i;
            break;
        }
    }
    if (column < 0) return;

    const auto& subject = headers[column];
    const double em = qMax(1.0, subject.top - subject.bottom);
    const double left = qMax(headers[column-1].right, subject.left - 2*em);
    const double right = headers[column+1].left;
    const QRegExp caption(QStringLiteral(
        "^(?:实收资本[(]或股本[)]|(?:负债[和及])?所有者权益[(]或股东权益[)](?:合计|总计|[:：])?)$"));
    QVector<int> order;
    for (int i = 0; i < segments.size(); ++i) {
        const auto& s = segments[i];
        if (s.top < headerMiddle && s.left >= left && s.right <= right)
            order.append(i);
    }
    const auto middle = [](const PdfSegment& s) { return (s.top + s.bottom) / 2; };
    std::sort(order.begin(), order.end(), [&](int i, int j) {
        return middle(segments[i]) > middle(segments[j]);
    });
    QVector<bool> used(segments.size(), false);
    for (int i = 0; i + 1 < order.size(); ++i) {
        auto& head = segments[order[i]];
        QString text = HeaderText(head.text);
        int last = i;
        for (int j = i+1; j < order.size() && j <= i+2; ++j) {
            const auto& next = segments[order[j]];
            const double step = middle(segments[order[j-1]]) - middle(next);
            if (step < em * .55 || step > em * 1.6) break;
            text += HeaderText(next.text);
            QString normalized = text;
            normalized.replace("（", "(").replace("）", ")");
            if (caption.exactMatch(normalized)) last = j;
        }
        if (last == i) continue;
        const double y = (middle(head) + middle(segments[order[last]])) / 2;
        head.text = HeaderText(head.text);
        for (int j = i+1; j <= last; ++j) {
            const auto& piece = segments[order[j]];
            head.text += HeaderText(piece.text);
            head.left = qMin(head.left, piece.left);
            head.right = qMax(head.right, piece.right);
            used[order[j]] = true;
        }
        head.parts.clear();
        head.top = y + em/2;
        head.bottom = y - em/2;
        i = last;
    }
    QVector<PdfSegment> remaining;
    remaining.reserve(segments.size());
    for (int i = 0; i < segments.size(); ++i)
        if (!used[i]) remaining.append(segments[i]);
    segments.swap(remaining);
}

// Use the financial table's physical header columns, rather than treating each
// different subject-label width as a new column. Generic pages retain V1 layout.
FinancialWorksheet BuildWorksheet(const QString& pageText, int pageNumber,
                                  const QVector<PdfSegment>& segments)
{
    QVector<PdfSegment> layoutSegments = segments;
    bool splitAmounts = false;
    // Tax filing forms can center the period above “余额” in the same cell.
    // Reconstruct only a header band that also contains a subject heading.
    const auto bands = ClusterRows(segments, false);
    for (int row = 0; row < bands.size(); ++row)
    {
        const PdfRow& band = bands[row];
        bool hasSubject = false;
        for (const auto& s : band.segments) hasSubject |= IsSubjectHeader(HeaderText(s.text));
        if (!hasSubject) continue;
        QVector<PdfSegment> joined, used;
        for (int a = qMax(0, row-2); a <= qMin(row+2, bands.size()-1); ++a)
        for (const auto& prefix : bands[a].segments)
        {
            if (!IsAmountHeader(HeaderText(prefix.text) + QStringLiteral("余额"))) continue;
            for (int b = a+1; b <= qMin(row+2, bands.size()-1); ++b)
            for (const auto& suffix : bands[b].segments)
            {
                if (HeaderText(suffix.text) != QStringLiteral("余额")
                    || qAbs(prefix.left+prefix.right-suffix.left-suffix.right) > band.height
                    || prefix.bottom-suffix.top > band.height
                    || qAbs(band.middle-(prefix.top+suffix.bottom)/2) > band.height) continue;
                PdfSegment header = prefix;
                header.text = HeaderText(prefix.text) + QStringLiteral("余额");
                header.top = band.middle + band.height/2;
                header.bottom = band.middle - band.height/2;
                joined.append(header); used.append(prefix); used.append(suffix);
            }
        }
        if (joined.size() < 2) continue;
        for (const auto& part : used)
            layoutSegments.erase(std::remove_if(layoutSegments.begin(), layoutSegments.end(),
                [&](const PdfSegment& s){return s.left == part.left && s.bottom == part.bottom && s.text == part.text;}),
                layoutSegments.end());
        layoutSegments += joined;
        splitAmounts = true;
        break;
    }
    const QVector<PdfRow> originalRows = ClusterRows(layoutSegments);
    QVector<PdfSegment> headers;
    double headerMiddle = 0;
    for (const PdfRow& row : originalRows)
    {
        QVector<PdfSegment> candidate;
        int subjects = 0, amounts = 0;
        for (int i = 0; i < row.segments.count(); ++i)
        {
            PdfSegment s = row.segments[i];
            if (i + 1 < row.segments.count()
                && HeaderText(s.text).size() == 1 && HeaderText(row.segments[i + 1].text).size() == 1
                && IsSubjectHeader(HeaderText(s.text + row.segments[i + 1].text)))
            {
                const PdfSegment next = row.segments[++i];
                s.text += next.text; s.right = next.right;
            }
            const QString text = HeaderText(s.text);
            if (IsSubjectHeader(text)) ++subjects;
            else if (IsAmountHeader(text)) ++amounts;
            else if (text != QStringLiteral("行次")) continue;
            candidate.append(s);
        }
        if (subjects > 0 && amounts >= 2)
        {
            // A narrow row-index header is often printed vertically, above and
            // below the amount baseline. Join only the exact 行/次 pair in the
            // same physical column and within this header's font-height band.
            for (const PdfSegment& first : segments)
            {
                if (HeaderText(first.text) != QStringLiteral("行")) continue;
                const double height = qMax(row.height, first.top - first.bottom);
                if (qAbs((first.top + first.bottom) / 2 - row.middle) > height * 1.6) continue;
                for (const PdfSegment& second : segments)
                {
                    if (HeaderText(second.text) != QStringLiteral("次")
                        || first.bottom <= second.bottom
                        || first.bottom - second.bottom > height * 2
                        || qAbs(first.left + first.right - second.left - second.right) > height) continue;
                    PdfSegment joined = first; joined.text = QStringLiteral("行次");
                    joined.left = qMin(first.left, second.left); joined.right = qMax(first.right, second.right);
                    joined.bottom = qMin(first.bottom, second.bottom); joined.top = qMax(first.top, second.top);
                    candidate.append(joined);
                    break;
                }
            }
            std::sort(candidate.begin(), candidate.end(), [](const PdfSegment& a, const PdfSegment& b) { return a.left < b.left; });
            headers = candidate; headerMiddle = row.middle; break;
        }
    }
    FinancialWorksheet generic = BuildGenericWorksheet(pageText, pageNumber, layoutSegments);
    if (headers.isEmpty()) return generic;

    JoinWrappedEquityCaptions(layoutSegments, headers, headerMiddle);
    QVector<PdfSegment> expanded;
    for (const PdfSegment& s : layoutSegments)
    {
        bool consumedHeader = false;
        if (HeaderText(s.text) == QStringLiteral("行") || HeaderText(s.text) == QStringLiteral("次"))
            for (const PdfSegment& header : headers)
                if (HeaderText(header.text) == QStringLiteral("行次")
                    && s.left >= header.left - 1 && s.right <= header.right + 1
                    && s.bottom >= header.bottom - 1 && s.top <= header.top + 1) consumedHeader = true;
        if (consumedHeader) continue;
        if ((s.top + s.bottom) / 2 >= headerMiddle || s.parts.isEmpty()) expanded.append(s);
        else
        {
            bool subjectText = false;
            for (PdfSegment part : s.parts)
            {
                subjectText = subjectText || !IsNumericFragment(part.text);
                part.subjectText = subjectText;
                expanded.append(part);
            }
        }
    }
    QVector<PdfRow> rows = ClusterRows(expanded, splitAmounts);
    QVector<bool> numericRows;
    for (const PdfRow& row : rows)
    {
        bool hasNumber = false;
        for (const PdfSegment& s : row.segments)
        { double number; hasNumber = hasNumber || ParseNumericText(s.text, number); }
        numericRows.append(hasNumber);
    }
    // Wrapped subject lines sit above/below the amount's baseline. Attach only
    // text-only rows within one font height; ordinary table rows stay distinct.
    for (int r = 0; r < rows.count(); ++r)
    {
        if (numericRows[r] || rows[r].middle >= headerMiddle) continue;
        int target = -1;
        double best = 1e9;
        for (int n = qMax(0, r - 2); n < qMin(rows.count(), r + 3); ++n)
        {
            const double distance = qAbs(rows[r].middle - rows[n].middle);
            if (numericRows[n] && distance <= qMax(rows[r].height, rows[n].height) * 1.1 && distance < best)
            { target = n; best = distance; }
        }
        if (target >= 0) { rows[target].segments += rows[r].segments; rows[r].segments.clear(); }
    }

    FinancialWorksheet sheet(PageSheetName(pageText, pageNumber), rows.count(),
                             qMax(headers.count(), generic.lastColumn()));
    int outputRow = 0;
    for (const PdfRow& row : rows)
    {
        if (row.segments.isEmpty()) continue;
        if (row.middle > headerMiddle + 1)
        {
            // Metadata (company, date and unit) keeps the existing reconstruction.
            for (int r = 0; r < originalRows.count(); ++r)
            {
                if (qAbs(originalRows[r].middle - row.middle) > 1) continue;
                for (int c = 0; c < generic.lastColumn(); ++c)
                {
                    FinancialCell cell; cell.type = generic.cellType(r, c);
                    cell.text = generic.readText(r, c); cell.number = generic.readNumber(r, c);
                    sheet.SetCell(outputRow, c, cell);
                }
                break;
            }
            ++outputRow; continue;
        }
        if (qAbs(row.middle - headerMiddle) <= 1)
        {
            for (int c = 0; c < headers.count(); ++c)
            { FinancialCell cell; cell.type = FinancialCellText; cell.text = headers[c].text; sheet.SetCell(outputRow, c, cell); }
            ++outputRow; continue;
        }
        QVector<QVector<PdfSegment> > cells(headers.count());
        for (const PdfSegment& s : row.segments)
        {
            int column = 0;
            if (IsNumericFragment(s.text) && !s.subjectText)
            {
                double best = 1e9;
                for (int c = 0; c < headers.count(); ++c)
                {
                    if (IsSubjectHeader(HeaderText(headers[c].text))) continue;
                    const double distance = qAbs(s.right - (headers[c].left + headers[c].right) / 2);
                    if (distance < best) { best = distance; column = c; }
                }
                int subject = column;
                while (subject > 0 && !IsSubjectHeader(HeaderText(headers[subject].text))) --subject;
                if (subject + 1 < headers.count() && s.right < headers[subject + 1].left - 2) column = subject;
            }
            else
            {
                for (int c = 1; c < headers.count(); ++c)
                {
                    if (IsSubjectHeader(HeaderText(headers[c].text))
                        && s.left > (headers[c - 1].left + headers[c - 1].right) / 2) column = c;
                }
            }
            cells[column].append(s);
        }
        for (int c = 0; c < cells.count(); ++c)
        {
            auto fragments = cells[c];
            const bool subject = IsSubjectHeader(HeaderText(headers[c].text));
            std::sort(fragments.begin(), fragments.end(), [subject](const PdfSegment& a, const PdfSegment& b) {
                if (subject && qAbs((a.top + a.bottom - b.top - b.bottom) / 2) > qMax(a.top - a.bottom, b.top - b.bottom) * .45)
                    return a.top + a.bottom > b.top + b.bottom;
                return a.left < b.left;
            });
            QString text;
            for (const PdfSegment& s : fragments) text += s.text.trimmed();
            if (text.isEmpty()) continue;
            FinancialCell cell;
            if (!subject && ParseNumericText(text, cell.number)) cell.type = FinancialCellNumber;
            else { cell.type = FinancialCellText; cell.text = text; }
            sheet.SetCell(outputRow, c, cell);
        }
        ++outputRow;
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
    bool infrastructureFailure=false;
    return Read(filePath,workbook,errorMessage,QProcessEnvironment(),infrastructureFailure);
}

bool PdfiumFinancialWorkbookReader::Read(const QString& filePath, FinancialWorkbook& workbook,
                                         QString& errorMessage, const QProcessEnvironment& environment,
                                         bool& infrastructureFailure)
{
    infrastructureFailure=true;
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
    std::unique_ptr<WordRenderJob> tree;
    if (!environment.isEmpty()) {
        process.setProcessEnvironment(environment);
        process.setWorkingDirectory(environment.value("TEMP"));
        tree.reset(new WordRenderJob(process));
        if (!tree->Prepare(errorMessage)) return false;
    }
    process.setProgram(parserPath);
    process.setProcessChannelMode(QProcess::SeparateChannels);
    process.start(QIODevice::ReadWrite);
    if (!process.waitForStarted(kStartTimeoutMilliseconds))
    {
        errorMessage = QStringLiteral("PDF 解析组件无法启动");
        return false;
    }
    if (tree && !tree->AttachAndResume(errorMessage)) return false;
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
        infrastructureFailure=response.value(QStringLiteral("status")).toString()!=QStringLiteral("error");
        errorMessage = SafeParserError(response, QStringLiteral("PDF 解析失败"));
        return false;
    }

    infrastructureFailure=false;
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
            const QJsonArray parts = value.value(QStringLiteral("parts")).toArray();
            totalSegments += parts.count();
            if (totalSegments > kMaximumSegments)
            { errorMessage = QStringLiteral("PDF 文本片段超过安全上限"); return false; }
            for (const QJsonValue& partValue : parts)
            {
                const QJsonObject part = partValue.toObject();
                PdfSegment positioned;
                positioned.text = part.value(QStringLiteral("text")).toString().trimmed();
                if (positioned.text.isEmpty()
                    || !ReadFiniteNumber(part, "left", positioned.left) || !ReadFiniteNumber(part, "right", positioned.right)
                    || !ReadFiniteNumber(part, "bottom", positioned.bottom) || !ReadFiniteNumber(part, "top", positioned.top)) continue;
                segments.last().parts.append(positioned);
            }
        }
        if (!segments.isEmpty())
            workbook.AddSheet(BuildWorksheet(pageText, pageNumber, segments));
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
    return PdfHelperPaths::Directory(QDir(QCoreApplication::applicationDirPath())).filePath(QStringLiteral("pdf-parser.exe"));
}
