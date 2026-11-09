#pragma once
#include <QJsonObject>
#include <QString>
#include <functional>

// A server acknowledges a task, never the employee's receipt/read status.
class PayslipService {
public:
    using Reply = std::function<void(const QJsonObject&, const QString&)>;
    virtual ~PayslipService() {}
    virtual void Request(const QString& action, const QJsonObject& data, const Reply& reply) = 0;
};
