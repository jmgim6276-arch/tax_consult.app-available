#pragma once

#include <QByteArray>
#include <QList>
#include <QMap>
#include <QStringList>

struct ContractField { QString id, label, context; };

// Issue #36: fills reviewed placeholders only; never calculates or rewrites clauses.
class ContractTemplate
{
public:
    static bool IsSupported(const QString& path);
    bool Load(const QString& path, QString& error);
    const QList<ContractField>& Fields() const { return m_fields; }
    QString Title() const { return m_title; }
    QString Source() const { return m_source; }
    QByteArray SourceHash() const { return m_hash; }
    bool SourceCurrent() const;
    bool Fill(const QMap<QString,QString>& values, QByteArray& package,
              QStringList& paragraphs, QString& error) const;
    bool Save(const QByteArray& package, const QString& destination,
              const QString& libraryRoot, QString& error) const;
    static bool FillXml(const QByteArray& xml, const QMap<QString,QString>& values,
                        QByteArray& filled, QStringList& paragraphs, QString& error);
private:
    QString m_source, m_title;
    QByteArray m_hash;
    QMap<QString,QByteArray> m_parts;
    QList<ContractField> m_fields;
};
