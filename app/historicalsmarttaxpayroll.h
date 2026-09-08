#pragma once
#include <QMap>
#include <QStringList>
namespace HistoricalSmartTaxPayroll {
void Annual(const QMap<QString,double>& v,const QList<QMap<QString,double>>& records,QList<QStringList>& table,QStringList& text,QMap<QString,double>& adjusted,QString& error);
void People(const QMap<QString,double>& v,const QList<QMap<QString,double>>& records,QList<QStringList>& table,QStringList& text,QMap<QString,double>& adjusted,QString& error);
bool Batch(double dzsr,double dsb,double dgjj,double dckx,double& dygz,double& dnzj,double& dgs,double& dsfl,double& dshsr);
}
