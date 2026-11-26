#pragma once
#include <QMap>
#include <QStringList>
namespace HistoricalSmartTaxDialogs {
void Equity(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void InvoiceUplift(const QMap<QString,double>& v, QStringList& m_strList, QString& error, double* contractRate=nullptr);
void PersonalLoan(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void CorporateLoan(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void VehicleRental(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void LaborNet(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void PersonalBusinessGross(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void PersonalBusinessActualNet(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void PersonalBusinessAssessedNet(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void Retirement(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void Pension(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void PropertySale(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void SalaryRaise(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void Severance(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void BonusPlanning(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void MultiSourceIncome(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void FormsSalary(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void FormsLabor(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void FormsFixed(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void FormsBooks(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void InternetSettlement(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
void Capital(const QMap<QString,double>& v, QStringList& m_strList, QString& error);
}
