#pragma once
#include "contracttemplate.h"
#include <QDialog>

class WorkAuthorization;
class QTableWidget;
class QPlainTextEdit;
class QLabel;
class QPushButton;

class ContractTemplateDialog : public QDialog
{
    Q_OBJECT
public:
    ContractTemplateDialog(const QString& path,const QString& libraryRoot,
                           WorkAuthorization* authorization,QWidget* parent=nullptr);
    bool SaveTo(const QString& path,QString& error);
    void SetAuthorization(WorkAuthorization* authorization);
    bool SourceCurrent() const { return m_template.SourceCurrent(); }
    bool Preview();
    void Clear();
private:
    void Invalidate();
    bool Allowed() const;
    ContractTemplate m_template;
    QString m_libraryRoot;
    QMetaObject::Connection m_authorizationChanged;
    WorkAuthorization* m_authorization;
    QTableWidget* m_fields;
    QPlainTextEdit* m_preview;
    QLabel *m_context,*m_status;
    QPushButton *m_generate,*m_save;
    QByteArray m_package;
};
