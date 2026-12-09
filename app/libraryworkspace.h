#ifndef LIBRARYWORKSPACE_H
#define LIBRARYWORKSPACE_H

#include "librarycatalog.h"
#include "dialogs/contracttemplatedialog.h"
#include "workauthorization.h"
#include <QWidget>
#include <QCache>
#include <QPixmap>
#include <QMap>
#include <memory>
class LibraryPdfReader;

class QLabel;
class QLineEdit;
class QListWidget;
class QScrollArea;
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
    void SetAuthorization(WorkAuthorization* authorization);

protected:
    void showEvent(QShowEvent* event) override;
    bool eventFilter(QObject* watched, QEvent* event) override;

private slots:
    void Filter();
    void SelectEntry();
    void OpenEntry();
    void SaveEntry();
    void ShowList();
    void ShowContractPage();
    void RenderSelectedPdf();

private:
    const LibraryEntry* SelectedEntry() const;
    void UpdateContractGridGeometry();
    LibraryCatalog m_catalog;
    QList<LibraryEntry> m_listing;
    QString m_collection;
    QString m_loadError;
    bool m_listingPending;
    QTreeWidget *m_categories, *m_files;
    QListWidget* m_contractGrid = nullptr;
    QPushButton *m_previousPage = nullptr, *m_nextPage = nullptr;
    QLabel* m_pageInfo = nullptr;
    QList<LibraryEntry> m_contractMatches;
    QCache<QString, QPixmap> m_contractPictures{8192}; // KiB of decoded covers.
    int m_contractPage = 0;
    QLabel *m_pdfPage = nullptr, *m_pdfStatus = nullptr;
    QPushButton *m_pdfPrevious = nullptr, *m_pdfNext = nullptr;
    QScrollArea* m_pdfScroll = nullptr;
    std::shared_ptr<LibraryPdfReader> m_pdfReader;
    QString m_pdfPath;
    int m_pdfPageIndex = 0, m_pdfPageCount = 0, m_pdfRenderedPage = -1, m_pdfRenderedWidth = 0;
    QLineEdit* m_search;
    QLabel *m_count, *m_note, *m_preview, *m_readerTitle;
    QPushButton *m_open, *m_save, *m_fill;
    QStackedWidget* m_pages;
    QTextBrowser* m_reader;
    WorkAuthorization* m_authorization = nullptr;
    ContractDialogCache m_contractDialogs;
};
#endif
