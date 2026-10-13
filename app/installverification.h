#ifndef INSTALLVERIFICATION_H
#define INSTALLVERIFICATION_H
#include <QStringList>
// Explicit command-line verification; normal application startup is unchanged.
int RunInstallVerification(const QStringList& arguments);
#endif
