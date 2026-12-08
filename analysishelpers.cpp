#include "analysishelpers.h"

#include <QLockFile>
#include <QProcessEnvironment>
#include <QStandardPaths>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QMutex>
#include <QMutexLocker>


namespace LegacyAnalysisHelpers
{
QString excelDateToString(int excelDate)
{
    if (excelDate >= 61)
        excelDate--;

    int year = 1900;
    int month = 1;
    int daysRemaining = excelDate;
    while (true)
    {
        const bool leapYear = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
        const int daysInYear = leapYear ? 366 : 365;
        if (daysRemaining <= daysInYear)
            break;
        daysRemaining -= daysInYear;
        year++;
    }

    static const int monthDays[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    while (true)
    {
        int daysInMonth = monthDays[month - 1];
        const bool leapYear = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
        if (month == 2 && leapYear)
            daysInMonth = 29;
        if (daysRemaining <= daysInMonth)
            break;
        daysRemaining -= daysInMonth;
        month++;
    }

    return QStringLiteral("%1%2%3")
        .arg(year, 4, 10, QLatin1Char('0'))
        .arg(month, 2, 10, QLatin1Char('0'))
        .arg(daysRemaining, 2, 10, QLatin1Char('0'));
}

bool isDigitStr(QString source)
{
    for (const QChar character : source)
    {
        if (!character.isDigit())
            return false;
    }
    return true;
}

bool isJEStr(QString& source)
{
    for (const QChar character : source)
    {
        if (!character.isDigit()
                && character != QLatin1Char('.')
                && character != QLatin1Char('-')
                && character != QChar(0x2014))
            return false;
    }
    return true;
}

void CutDoubleStringTailZero(QString& value)
{
    const int decimalIndex = value.indexOf(QLatin1Char('.'));
    if (decimalIndex < 0)
        return;

    while (value.endsWith(QLatin1Char('0')))
        value.chop(1);
    if (value.endsWith(QLatin1Char('.')))
        value.chop(1);
    if (value.isEmpty())
        value = QStringLiteral("0");
}

void WriteLog(ImportEvent event)
{
    static const char* const codes[] = {
        "balance_missing_issuer", "balance_missing_assets", "balance_missing_liabilities",
        "balance_missing_closing", "balance_missing_opening", "income_missing_amounts",
        "income_missing_heading", "annual_income", "interim_income", "income_missing_current",
        "income_missing_previous"
    };
    const unsigned index = static_cast<unsigned>(event);
    if (index >= sizeof(codes) / sizeof(codes[0]))
        return;

    static QMutex mutex;
    QMutexLocker guard(&mutex);
    QString root = QProcessEnvironment::systemEnvironment().value("LOCALAPPDATA");
    if (root.isEmpty())
        root = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation);
    if (!QDir::isAbsolutePath(root))
        return;
    QDir dir(QDir(root).filePath(QStringLiteral("税参谋2.0/日志/分析引擎")));
    if (!dir.mkpath("."))
        return;
    QLockFile lock(dir.filePath(QStringLiteral("analysis.lock")));
    if (!lock.tryLock(0))
        return;

    const QDateTime now = QDateTime::currentDateTime();
    const QString path = dir.filePath(now.toString(QStringLiteral("yyyyMMdd'_analysis.log'")));
    const QByteArray record = now.toString(Qt::ISODate).toUtf8() + " import " + codes[index] + '\n';
    const QDate firstDay = now.date().addDays(-13);
    const qint64 limit = 20LL * 1024 * 1024;
    QFileInfoList retained;
    qint64 bytes = 0;
    for (const QFileInfo& file : dir.entryInfoList({QStringLiteral("????????_analysis.log")},
                                                  QDir::Files | QDir::NoSymLinks, QDir::Name)) {
        const QDate day = QDate::fromString(file.fileName().left(8), "yyyyMMdd");
        if (!day.isValid())
            continue;
        if (day < firstDay && QFile::remove(file.absoluteFilePath()))
            continue;
        retained.append(file);
        bytes += file.size();
    }
    for (const QFileInfo& file : retained) {
        if (bytes + record.size() <= limit)
            break;
        if (QFile::remove(file.absoluteFilePath()))
            bytes -= file.size();
    }
    if (bytes + record.size() > limit || QFileInfo(path).isSymLink())
        return;
    QFile file(path);
    if (file.open(QIODevice::WriteOnly | QIODevice::Append))
        file.write(record);
}
}
