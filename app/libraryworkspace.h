#ifndef LIBRARYWORKSPACE_H
#define LIBRARYWORKSPACE_H

#include "librarycatalog.h"
#include "workauthorization.h"
#include <QWidget>
#include <QMap>

class QLabel;
class QLineEdit;
class QPushButton;
class QStackedWidget;
class QTextBrowser;
class QTreeWidget;
class ContractTemplateDialog;

class LibraryWorkspace : public QWidget
{
    Q_OBJECT
public:
    explicit LibraryWorkspace(const QString& collection, QWidget* parent = 0, bool deferListing = false);
    void ShowCategory(const QString& category);
    int VisibleEntryCount() const;
    void SetAuthorization(WorkAuthorization* authorization) { m_authorization = authorization; }

protected:
    void showEvent(QShowEvent* event) override;

private slots:
    void Filter();
    void SelectEntry();
    void OpenEntry();
    void SaveEntry();
    void ShowList();

private:
    const LibraryEntry* SelectedEntry() const;
    LibraryCatalog m_catalog;
    QString m_collection;
    QString m_loadError;
    bool m_listingPending;
    QTreeWidget *m_categories, *m_files;
    QLineEdit* m_search;
    QLabel *m_count, *m_note, *m_preview, *m_readerTitle;
    QPushButton *m_open, *m_save, *m_fill;
    QStackedWidget* m_pages;
    QTextBrowser* m_reader;
    WorkAuthorization* m_authorization = nullptr;
    QMap<QString,ContractTemplateDialog*> m_contractDialogs;
};
#endif
