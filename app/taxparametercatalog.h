#pragma once
#include <QDate>
#include <QList>
#include <QString>

struct TaxParameterVersion
{
    QString id, label, region, unit, conditions, sourceTitle, sourceUrl;
    QDate effectiveFrom, effectiveTo, coveredThrough, checkedOn;
    double value = 0;
};

class TaxParameterCatalog
{
public:
    bool Load(const QString& path = QStringLiteral(":/smart-tax/parameters.json"));
    const QList<TaxParameterVersion>& Versions() const { return m_versions; }
    QString Error() const { return m_error; }
    // A missing lookup clears the output; never substitutes another region/date or zero.
    bool Find(const QString& id, const QString& region, const QDate& date, TaxParameterVersion& output) const;
private:
    QList<TaxParameterVersion> m_versions;
    QString m_error;
};
