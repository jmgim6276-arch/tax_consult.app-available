#pragma once
#include <QMap>
#include <QStringList>
namespace HistoricalSmartTaxFlows {
QStringList Industries();
void BusinessEntity(const QMap<QString,double>& v,QStringList& m_strList,QString& error);
void Procurement(const QMap<QString,double>& v,QList<QStringList>& table,int& bestColumn);
void CapitalReduction(const QMap<QString,double>& v,const QList<QMap<QString,double>>& records,QList<QStringList>& table,QString& error);
}
