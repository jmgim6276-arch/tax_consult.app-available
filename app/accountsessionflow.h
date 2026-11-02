#ifndef ACCOUNTSESSIONFLOW_H
#define ACCOUNTSESSIONFLOW_H
#include <QString>
#include <QUrl>
class QApplication;
// Owns an entire account/workspace lifetime. Each account starts with new state.
int RunAccountApplication(QApplication& application, const QUrl& origin,
                          const QString& stateDirectory, bool allowLoopback);
#endif
