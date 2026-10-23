#pragma once
#include "financialworkbook.h"
#include <QDialog>
#include <QMap>
class QLabel;
class ClosureBalanceReadThread;
class WorkAuthorization;
class ClosureBalanceImportDialog : public QDialog {
    Q_OBJECT
public:
    explicit ClosureBalanceImportDialog(QWidget* parent = nullptr);
    void SetAuthorization(WorkAuthorization* authorization){m_authorization=authorization;}
    bool Start(const QString& path);
    void SetWorkbook(const FinancialWorkbook& workbook,const QString& source);
    QMap<QString,double> Values() const {return m_values;}
    QString Error() const {return m_error;}
private:
    bool AuthorizationCurrent() const;
    QMap<QString,double> m_values;
    QString m_error;
    QLabel* m_status;
    ClosureBalanceReadThread* m_worker = nullptr;
    WorkAuthorization* m_authorization = nullptr;
    WorkAuthorization* m_readAuthorization = nullptr;
    quint64 m_readAuthorizationRevision = 0;
    bool m_hasAuthorizationSnapshot = false;
};
