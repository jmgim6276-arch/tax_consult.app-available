#include "calamineprocessworkbookreader.h"

#include <QCoreApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QUuid>

namespace
{
const int kSchemaVersion = 1;
const int kStartTimeoutMilliseconds = 5000;
const int kParseTimeoutMilliseconds = 30000;
const int kMaximumResponseBytes = 64 * 1024 * 1024;
const int kMaximumSheets = 64;
const int kMaximumRows = 200000;
const int kMaximumColumns = 512;
const int kMaximumCells = 500000;

bool ReadInteger(const QJsonObject& object,
                 const QString& key,
                 int minimum,
                 int maximum,
                 int& value)
{
    const QJsonValue jsonValue = object.value(key);
    if (!jsonValue.isDouble())
        return false;
    const double number = jsonValue.toDouble();
    const int integer = int(number);
    if (number != double(integer) || integer < minimum || integer > maximum)
        return false;
    value = integer;
    return true;
}
}

CalamineProcessWorkbookReader::CalamineProcessWorkbookReader(const QString& parserPath)
    : m_parserPath(parserPath)
{
}

bool CalamineProcessWorkbookReader::Read(const QString& filePath,
                                         FinancialWorkbook& workbook,
                                         QString& errorMessage)
{
    m_resourceLimited = false;
    workbook = FinancialWorkbook();
    errorMessage.clear();

    const QString parserPath = ResolveParserPath();
    if (!QFileInfo(parserPath).isFile())
    {
        errorMessage = QStringLiteral("未找到 Excel 解析组件 excel-parser.exe，请重新安装完整业务版");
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
        errorMessage = QStringLiteral("Excel 解析组件无法启动");
        return false;
    }
    if (process.write(requestBytes) != requestBytes.size())
    {
        process.kill();
        process.waitForFinished();
        errorMessage = QStringLiteral("无法向 Excel 解析组件发送请求");
        return false;
    }
    process.closeWriteChannel();

    // Drain both pipes while the worker is running. Waiting for process exit before
    // reading can deadlock when a valid workbook produces more than a pipe buffer.
    QByteArray responseBytes;
    QElapsedTimer parseTimer;
    parseTimer.start();
    while (process.state() != QProcess::NotRunning)
    {
        const int remaining = kParseTimeoutMilliseconds - int(parseTimer.elapsed());
        if (remaining <= 0)
        {
            process.kill();
            process.waitForFinished();
            errorMessage = QStringLiteral("Excel 解析超过 30 秒已终止，请检查文件是否损坏或过大");
            return false;
        }

        process.waitForReadyRead(qMin(remaining, 100));
        responseBytes += process.readAllStandardOutput();
        process.readAllStandardError();
        if (responseBytes.size() > kMaximumResponseBytes)
        {
            process.kill();
            process.waitForFinished();
            m_resourceLimited = true;
            errorMessage = QStringLiteral("Excel 解析组件返回结果超过安全上限");
            return false;
        }
    }

    responseBytes += process.readAllStandardOutput();
    process.readAllStandardError();
    if (process.exitStatus() != QProcess::NormalExit || process.exitCode() != 0)
    {
        errorMessage = QStringLiteral("Excel 解析组件异常退出，未使用该文件的部分结果");
        return false;
    }
    if (responseBytes.isEmpty() || responseBytes.size() > kMaximumResponseBytes)
    {
        m_resourceLimited = responseBytes.size() > kMaximumResponseBytes;
        errorMessage = QStringLiteral("Excel 解析组件返回了空结果或超限结果");
        return false;
    }

    QJsonParseError jsonError;
    const QJsonDocument responseDocument = QJsonDocument::fromJson(responseBytes, &jsonError);
    if (jsonError.error != QJsonParseError::NoError || !responseDocument.isObject())
    {
        errorMessage = QStringLiteral("Excel 解析组件返回了无效响应");
        return false;
    }
    const QJsonObject response = responseDocument.object();
    if (response.value(QStringLiteral("schemaVersion")).toInt(-1) != kSchemaVersion
            || response.value(QStringLiteral("requestId")).toString() != requestId)
    {
        errorMessage = QStringLiteral("Excel 解析响应版本或请求标识不匹配");
        return false;
    }
    if (response.value(QStringLiteral("status")).toString() != QStringLiteral("ok"))
    {
        const QJsonObject error = response.value(QStringLiteral("error")).toObject();
        m_resourceLimited = error.value(QStringLiteral("code")).toString() == QStringLiteral("RESOURCE_LIMIT");
        const QString message = error.value(QStringLiteral("message")).toString();
        errorMessage = message.isEmpty() ? QStringLiteral("Excel 工作簿解析失败") : message;
        return false;
    }

    const QJsonArray sheets = response.value(QStringLiteral("workbook"))
        .toObject().value(QStringLiteral("sheets")).toArray();
    if (sheets.isEmpty() || sheets.count() > kMaximumSheets)
    {
        errorMessage = QStringLiteral("Excel 工作簿数量为空或超过上限");
        return false;
    }

    int totalCells = 0;
    for (const QJsonValue& sheetValue : sheets)
    {
        if (!sheetValue.isObject())
        {
            errorMessage = QStringLiteral("Excel 工作表结构无效");
            return false;
        }
        const QJsonObject sheetObject = sheetValue.toObject();
        const QString name = sheetObject.value(QStringLiteral("name")).toString();
        int rowCount = 0;
        int columnCount = 0;
        if (name.isEmpty()
                || !ReadInteger(sheetObject, QStringLiteral("lastRow"), 0, kMaximumRows, rowCount)
                || !ReadInteger(sheetObject, QStringLiteral("lastColumn"), 0, kMaximumColumns, columnCount))
        {
            errorMessage = QStringLiteral("Excel 工作表名称或行列范围无效");
            return false;
        }

        FinancialWorksheet sheet(name, rowCount, columnCount);
        const QJsonArray cells = sheetObject.value(QStringLiteral("cells")).toArray();
        totalCells += cells.count();
        if (totalCells > kMaximumCells)
        {
            errorMessage = QStringLiteral("Excel 工作簿非空单元格超过上限");
            return false;
        }
        for (const QJsonValue& cellValue : cells)
        {
            const QJsonObject cellObject = cellValue.toObject();
            int oneBasedRow = 0;
            int oneBasedColumn = 0;
            if (cellObject.isEmpty()
                    || !ReadInteger(cellObject, QStringLiteral("row"), 1, rowCount, oneBasedRow)
                    || !ReadInteger(cellObject, QStringLiteral("column"), 1, columnCount, oneBasedColumn))
            {
                errorMessage = QStringLiteral("Excel 单元格坐标无效");
                return false;
            }

            FinancialCell cell;
            const QString type = cellObject.value(QStringLiteral("type")).toString();
            if (type == QStringLiteral("text"))
            {
                cell.type = FinancialCellText;
                cell.text = cellObject.value(QStringLiteral("text")).toString();
            }
            else if (type == QStringLiteral("number"))
            {
                const QJsonValue number = cellObject.value(QStringLiteral("number"));
                if (!number.isDouble())
                {
                    errorMessage = QStringLiteral("Excel 单元格数值无效");
                    return false;
                }
                cell.type = FinancialCellNumber;
                cell.number = number.toDouble();
            }
            else if (type == QStringLiteral("boolean"))
            {
                const QJsonValue boolean = cellObject.value(QStringLiteral("boolean"));
                if (!boolean.isBool())
                {
                    errorMessage = QStringLiteral("Excel 单元格布尔值无效");
                    return false;
                }
                cell.type = FinancialCellBoolean;
                cell.boolean = boolean.toBool();
            }
            else if (type == QStringLiteral("error"))
            {
                cell.type = FinancialCellError;
                cell.text = cellObject.value(QStringLiteral("text")).toString();
            }
            else
            {
                errorMessage = QStringLiteral("Excel 单元格类型无效");
                return false;
            }
            sheet.SetCell(oneBasedRow - 1, oneBasedColumn - 1, cell);
        }
        workbook.AddSheet(sheet);
    }
    return true;
}

QString CalamineProcessWorkbookReader::ResolveParserPath() const
{
    if (!m_parserPath.isEmpty())
        return QFileInfo(m_parserPath).absoluteFilePath();
    const QByteArray configured = qgetenv("SYY_EXCEL_PARSER_PATH");
    if (!configured.isEmpty())
        return QFileInfo(QString::fromLocal8Bit(configured)).absoluteFilePath();
    return QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("excel-parser.exe"));
}

std::unique_ptr<FinancialWorkbookReader> CreateDefaultFinancialWorkbookReader()
{
    return std::unique_ptr<FinancialWorkbookReader>(new CalamineProcessWorkbookReader());
}
