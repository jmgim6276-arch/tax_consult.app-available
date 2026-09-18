#ifndef ACCOUNTSTORE_H
#define ACCOUNTSTORE_H
#include <QJsonObject>
#include <QString>

class AccountStore {
public:
    explicit AccountStore(const QString& directory) : m_directory(directory) {}
    bool Read(QJsonObject* value) const;
    bool Write(const QJsonObject& value) const;
    static QString RandomSecret();
private:
    QString m_directory;
};
#endif
