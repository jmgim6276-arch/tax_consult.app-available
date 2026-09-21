#include "cwtjbase.h"
#include <QCoreApplication>
#include <QLocale>
#include <QTextStream>

QDateTime g_timeStart = QDateTime::currentDateTime();

int main(int argc, char** argv)
{
    QCoreApplication app(argc, argv);
    struct Case { double value; const char* expected; };
    const Case cases[] = {
        {0, "0.00"}, {120, "120.00"}, {-1234567890.12, "-1,234,567,890.12"},
        {9876543210.98, "9,876,543,210.98"}, {10000, "10,000.00"},
        {0.125, "0.13"}, {-0.125, "-0.13"}, {1.2, "1.20"}
    };
    int failures = 0;
    for (const char* name : {"zh_CN", "en_US", "de_DE", "ar_EG"})
    {
        QLocale::setDefault(QLocale(name));
        for (const Case& item : cases)
        {
            const QString actual = CWTJ_Base::GetLocaleDouble(item.value);
            if (actual != QLatin1String(item.expected))
            {
                QStringList points;
                for (const QChar c : actual) points << QString::number(c.unicode(), 16);
                QTextStream(stderr) << "FAIL " << name << " expected " << item.expected
                    << " codepoints=" << points.join(',') << '\n';
                ++failures;
            }
        }
    }
    if (failures) return 1;
    QTextStream(stdout) << "PASS 32 report amount cases: ASCII digits, grouping, sign, rounding and fixed precision\n";
    return 0;
}
