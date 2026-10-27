#ifndef INTEGRATEDWORDRENDERER_H
#define INTEGRATEDWORDRENDERER_H
#include <QByteArray>
#include <QJsonObject>
#include <QJsonArray>
#include <QString>
#include <functional>

class IntegratedWordRenderer {
public:
    // Discovery is explicit: Word needs a supported installed Microsoft Edge.
    // HTML never calls this path. The run owns a new profile and process tree.
    static bool Browser(QString& path, QJsonObject& identity, QString& error);
    static bool Build(const QString& html, QByteArray& package, QString& error,
                      const std::function<bool()>& active, QJsonObject* evidence=nullptr,
                      QJsonObject* collectedSnapshot=nullptr,const QJsonArray* nativeAppendix=nullptr);
};
#endif
