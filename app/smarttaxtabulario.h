#pragma once
#include "smarttaxengine.h"
namespace SmartTaxTabularIo {
// File reads may invoke an isolated Excel parser; call from a worker thread.
bool Read(const QString& path,const SmartTaxScenario& scenario,QList<QMap<QString,double>>& records,QStringList& names,QString& error);
QByteArray Template(const SmartTaxScenario& scenario);
QByteArray ResultCsv(const QString& html);
}
