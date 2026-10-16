#pragma once
#include <QMap>
#include <QStringList>
namespace HistoricalSmartTaxWorkers {
void IndividualCompany(const QMap<QString,double>& v,QStringList& out,QString& error);
void Intermediary(const QMap<QString,double>& v,QStringList& out,QString& error,QStringList* reportParts=nullptr);
void BossIncome(const QMap<QString,double>& v,QStringList& out,QString& error);
}
