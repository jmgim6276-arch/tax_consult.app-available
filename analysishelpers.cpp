#include "analysishelpers.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QMutex>
#include <QMutexLocker>
#include <QTextStream>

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

void WriteLog(const char* message)
{
    static QMutex mutex;
    QMutexLocker locker(&mutex);

    QDir logDirectory(QCoreApplication::applicationDirPath());
    if (!logDirectory.mkpath(QStringLiteral("syylog")))
        return;
    if (!logDirectory.cd(QStringLiteral("syylog")))
        return;

    const QDateTime now = QDateTime::currentDateTime();
    const QString fileName = now.toString(QStringLiteral("yyyyMMdd'_bsyycw.log'"));
    QFile file(logDirectory.filePath(fileName));
    if (!file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text))
        return;

    QTextStream stream(&file);
    stream.setCodec("UTF-8");
    stream << now.toString(QStringLiteral("[HH:mm:ss]"))
           << QString::fromUtf8(message) << "\r\n";
}
}
