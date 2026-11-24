#pragma once
#include <QString>
#include <functional>
class QPushButton;
class QWidget;

namespace OriginalHelp {
using Permission = std::function<bool()>;
using Document = std::function<void(const QString&, QWidget*)>;
void Install(QWidget* scope, const Permission& allowed, const Document& document = {});
bool Available(const QString& id);
void Bind(QPushButton* button, const QString& id);
void Open(const QString& id, QWidget* parent);
}
