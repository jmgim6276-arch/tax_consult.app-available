#pragma once
#include "contracttemplate.h"
#include <QDialog>
#include <QPointer>
#include <QVector>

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
protected:
    void hideEvent(QHideEvent* event) override;
private:
    friend class ContractDialogCache;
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

// Retain at most two inactive editors. Eviction keeps only typed fields in memory.
class ContractDialogCache
{
public:
    void SetAuthorization(WorkAuthorization* authorization, QWidget* owner);
    void Open(const QString& path, const QString& library, WorkAuthorization* authorization, QWidget* owner);
private:
    struct Draft {
        QByteArray sourceHash;
        QVector<QPair<QString, bool>> fields;
    };
    void Trim();
    void ClearDrafts();
    QMap<QString, Draft> m_drafts;
    QList<QPointer<ContractTemplateDialog>> m_recent;
    WorkAuthorization* m_authorization = nullptr;
    QMetaObject::Connection m_changed;
};
