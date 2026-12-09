#include "footerreading.h"
#include "libraryworkspace.h"
#include "dialogs/contracttemplatedialog.h"

#include <QDesktopServices>
#include <QCoreApplication>
#include <QDir>
#include <QEvent>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFont>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QImage>
#include <QImageReader>
#include <QLabel>
#include <QLineEdit>
#include <QLibrary>
#include <QListWidget>
#include <QMap>
#include <QMessageBox>
#include <QPainter>
#include <QPixmap>
#include <QDateTime>
#include <cmath>
#include <QPushButton>
#include <QScrollBar>
#include <QScrollArea>
#include <QShowEvent>
#include <QSplitter>
#include <QStackedWidget>
#include <QStandardPaths>
#include <QStyle>
#include <QTextBrowser>
#include <QTextDocument>
#include <QTimer>
#include <QTreeWidget>
#include <QTreeWidgetItemIterator>
#include <QUrl>
#include <QVBoxLayout>

namespace {
QList<LibraryEntry> DownloadListing(const LibraryCatalog& catalog, const QString& collection)
{
    QList<LibraryEntry> listing, withPreview, withoutPreview;
    QList<int> otherPositions;
    for (const LibraryEntry& entry : catalog.Entries()) {
        if (entry.collection != collection) continue;
        if (collection == "contracts" && (entry.group == QStringLiteral("补充资料")
                || entry.group == QStringLiteral("原版模板") || entry.group == QStringLiteral("模板原版"))) continue;
        if (collection == "contracts" && entry.group == QStringLiteral("资料其他")) {
            otherPositions.append(listing.size());
            const QString path = catalog.FilePath(entry.preview);
            if (!path.isEmpty() && QImageReader(path).canRead()) withPreview.append(entry);
            else withoutPreview.append(entry);
        }
        listing.append(entry);
    }
    withPreview.append(withoutPreview);
    for (int i = 0; i < otherPositions.size(); ++i) listing[otherPositions.at(i)] = withPreview.at(i);
    return listing;
}

QPixmap ContractPicture(const LibraryCatalog& catalog, const LibraryEntry& entry,
                        QCache<QString, QPixmap>& cache)
{
    QString source = catalog.FilePath(entry.preview);
    if (source.isEmpty() && entry.group == QStringLiteral("资料其他"))
        source = catalog.FilePath("first-pages/" + entry.id + ".png");
    if (source.isEmpty()) return QPixmap();
    const QFileInfo info(source);
    const QString key = "scm-contract|" + source + "|" + QString::number(info.size())
            + "|" + QString::number(info.lastModified().toMSecsSinceEpoch());
    if (const auto* cached = cache.object(key)) return *cached;
    QImageReader reader(source);
    const QSize native = reader.size();
    if (native.width() > 264 || native.height() > 426)
        reader.setScaledSize(native.scaled(264, 426, Qt::KeepAspectRatio));
    const QPixmap picture = QPixmap::fromImage(reader.read());
    if (!picture.isNull()) {
        const int bytes = picture.width() * picture.height() * qMax(1, picture.depth() / 8);
        cache.insert(key, new QPixmap(picture), qMax(1, (bytes + 1023) / 1024));
    }
    return picture;
}

QString CategoryLabel(QString value)
{
    if (value.startsWith(QStringLiteral("【")) && value.contains(QStringLiteral("】")))
        value = value.mid(value.indexOf(QStringLiteral("】")) + 1);
    return value;
}

QLabel* Text(const QString& text, const char* name, QWidget* parent)
{
    QLabel* label = new QLabel(text, parent); label->setObjectName(name); label->setWordWrap(true);
    return label;
}

class LocalArticleBrowser : public QTextBrowser
{
public:
    explicit LocalArticleBrowser(QWidget* parent) : QTextBrowser(parent) {}
protected:
    QVariant loadResource(int type, const QUrl& name) override
    {
        // No remote image fetching while a local article is being read.
        if (!name.scheme().isEmpty() && !name.isLocalFile() && name.scheme() != "data") return QVariant();
        return QTextBrowser::loadResource(type, name);
    }
};



}  // namespace

class LibraryPdfReader
{
public:
    ~LibraryPdfReader()
    {
        if (document) closeDocument(document);
        if (initialized) destroy();
    }

    QImage render(const QString& path, int pageIndex, int targetWidth, int* pageCount, QString* error)
    {
        if (!initialize(error)) return QImage();
        const QFileInfo info(path);
        if (!info.isFile() || info.size() <= 0 || info.size() > 16 * 1024 * 1024) {
            if (error) *error = QStringLiteral("无法读取此原文，可用系统程序打开。");
            return QImage();
        }
        if (!document || path != currentPath || info.size() != bytes.size() || stamp != info.lastModified()) {
            if (document) closeDocument(document);
            document = nullptr;
            bytes.clear();
            QFile file(path);
            if (file.open(QIODevice::ReadOnly)) bytes = file.read(info.size() + 1);
            if (bytes.size() == info.size()) document = load(bytes.constData(), bytes.size(), nullptr);
            if (!document) {
                if (error) *error = QStringLiteral("原文无法在页面内显示，可用系统程序打开。");
                return QImage();
            }
            currentPath = path;
            stamp = info.lastModified();
        }
        const int total = count(document);
        if (pageCount) *pageCount = total;
        void* page = pageIndex >= 0 && pageIndex < total ? loadPage(document, pageIndex) : nullptr;
        QImage result;
        if (page) {
            const double pointsWide = pageWidth(page), pointsHigh = pageHeight(page);
            if (pointsWide > 0 && pointsHigh > 0) {
                const int width = qBound(200, targetWidth, 1200);
                const double scaledHeight = width * pointsHigh / pointsWide;
                const int height = std::isfinite(scaledHeight) && scaledHeight <= 2400 ? qRound(scaledHeight) : 0;
                if (height > 0 && height <= 2400) {
                    void* bitmap = create(width, height, 0);
                    if (bitmap) {
                        fill(bitmap, 0, 0, width, height, 0xFFFFFFFFUL);
                        renderPage(bitmap, page, 0, 0, width, height, 0, 1);
                        if (buffer(bitmap) && stride(bitmap) >= width * 4)
                            result = QImage(static_cast<const uchar*>(buffer(bitmap)), width, height,
                                            stride(bitmap), QImage::Format_RGB32).copy();
                        closeBitmap(bitmap);
                    }
                }
            }
            closePage(page);
        }
        if (result.isNull() && error) *error = QStringLiteral("原文此页无法显示，可用系统程序打开。");
        return result;
    }

private:
    typedef void (*VoidFunction)();
    typedef void* (*LoadDocument)(const void*, int, const char*);
    typedef int (*GetCount)(void*);
    typedef void* (*LoadPage)(void*, int);
    typedef double (*GetDimension)(void*);
    typedef void* (*CreateBitmap)(int, int, int);
    typedef void (*FillBitmap)(void*, int, int, int, int, unsigned long);
    typedef void (*RenderBitmap)(void*, void*, int, int, int, int, int, int);
    typedef void* (*GetBuffer)(void*);
    typedef int (*GetStride)(void*);
    typedef void (*CloseHandle)(void*);
    VoidFunction init = nullptr;
    VoidFunction destroy = nullptr;
    LoadDocument load = nullptr;
    GetCount count = nullptr;
    LoadPage loadPage = nullptr;
    GetDimension pageWidth = nullptr;
    GetDimension pageHeight = nullptr;
    CreateBitmap create = nullptr;
    FillBitmap fill = nullptr;
    RenderBitmap renderPage = nullptr;
    GetBuffer buffer = nullptr;
    GetStride stride = nullptr;
    CloseHandle closePage = nullptr;
    CloseHandle closeDocument = nullptr;
    CloseHandle closeBitmap = nullptr;
    QLibrary library;
    QByteArray bytes;
    QString currentPath;
    QDateTime stamp;
    void* document = nullptr;
    bool initialized = false;

    bool initialize(QString* error)
    {
        if (initialized) return true;
        QString dll = QString::fromLocal8Bit(qgetenv("SYY_PDFIUM_DLL_PATH"));
        if (dll.isEmpty()) dll = QDir(QCoreApplication::applicationDirPath()).filePath("pdfium.dll");
        if (!QFileInfo(dll).isFile()) dll = QDir(LibraryCatalog::DefaultDirectory()).filePath("../pdfium.dll");
        library.setFileName(dll);
        if (!library.load()) {
            if (error) *error = QStringLiteral("内嵌阅读组件不可用，可点击“阅读原文”用系统程序打开。");
            return false;
        }
        init = reinterpret_cast<VoidFunction>(library.resolve("FPDF_InitLibrary"));
        destroy = reinterpret_cast<VoidFunction>(library.resolve("FPDF_DestroyLibrary"));
        load = reinterpret_cast<LoadDocument>(library.resolve("FPDF_LoadMemDocument"));
        count = reinterpret_cast<GetCount>(library.resolve("FPDF_GetPageCount"));
        loadPage = reinterpret_cast<LoadPage>(library.resolve("FPDF_LoadPage"));
        pageWidth = reinterpret_cast<GetDimension>(library.resolve("FPDF_GetPageWidth"));
        pageHeight = reinterpret_cast<GetDimension>(library.resolve("FPDF_GetPageHeight"));
        create = reinterpret_cast<CreateBitmap>(library.resolve("FPDFBitmap_Create"));
        fill = reinterpret_cast<FillBitmap>(library.resolve("FPDFBitmap_FillRect"));
        renderPage = reinterpret_cast<RenderBitmap>(library.resolve("FPDF_RenderPageBitmap"));
        buffer = reinterpret_cast<GetBuffer>(library.resolve("FPDFBitmap_GetBuffer"));
        stride = reinterpret_cast<GetStride>(library.resolve("FPDFBitmap_GetStride"));
        closePage = reinterpret_cast<CloseHandle>(library.resolve("FPDF_ClosePage"));
        closeDocument = reinterpret_cast<CloseHandle>(library.resolve("FPDF_CloseDocument"));
        closeBitmap = reinterpret_cast<CloseHandle>(library.resolve("FPDFBitmap_Destroy"));
        if (!init || !destroy || !load || !count || !loadPage || !pageWidth || !pageHeight ||
            !create || !fill || !renderPage || !buffer || !stride || !closePage || !closeDocument || !closeBitmap) {
            library.unload();
            if (error) *error = QStringLiteral("内嵌阅读组件版本不匹配，可用系统程序打开原文。");
            return false;
        }
        init();
        initialized = true;
        return true;
    }
};

LibraryWorkspace::LibraryWorkspace(const QString& collection, QWidget* parent, bool deferListing)
    : QWidget(parent), m_collection(collection), m_listingPending(deferListing)
{
    setObjectName("libraryWorkspace");
    QVBoxLayout* root = new QVBoxLayout(this); root->setContentsMargins(14, 10, 14, 10); root->setSpacing(7);
    const bool articles = collection == "articles";
    m_catalog.Load(&m_loadError);
    m_listing = DownloadListing(m_catalog, collection);
    bool hasReadableArticle = false;
    if (articles) for (const LibraryEntry& entry : m_catalog.Entries())
        if (entry.collection == "articles" && m_catalog.IsAvailable(entry)) { hasReadableArticle = true; break; }
    QLabel* pageTitle = Text(articles ? QStringLiteral("财税文库") : QStringLiteral("合同下载"), "pageTitle", this);
    root->addWidget(pageTitle); pageTitle->hide();
    QLabel* pageDescription = Text(articles ? (!m_loadError.isEmpty() ? QStringLiteral("按原版分类查找财税文章。") :
                        hasReadableArticle ? QStringLiteral("按原版分类查找财税文章，选择已接入条目阅读正文。") :
                        QStringLiteral("原版分类目录已保存；文章正文待接入，暂不能阅读。")) :
                        QStringLiteral("合同、制度、股权与财务资料；用系统默认程序预览原文件，或下载工作副本。"), "pageDescription", this);
    root->addWidget(pageDescription); pageDescription->hide();

    QHBoxLayout* searchRow = new QHBoxLayout;
    QLabel* searchLabel = Text(QStringLiteral("搜索标题与分类"), "libraryFieldLabel", this);
    searchRow->addWidget(searchLabel); searchLabel->hide();
    m_search = new QLineEdit(this); m_search->setObjectName("librarySearch");
    m_search->setPlaceholderText(QStringLiteral("输入标题或分类关键词"));
    m_search->setAccessibleName(QStringLiteral("按标题与分类搜索资料，正文全文索引尚未接入")); m_search->setClearButtonEnabled(true);
    m_search->setMinimumHeight(36); searchRow->addWidget(m_search, 1);
    QPushButton* all = new QPushButton(QStringLiteral("查看全部"), this); all->setObjectName("secondaryButton");
    searchRow->addWidget(all); root->addLayout(searchRow);

    m_count = Text(QString(), "libraryCount", this); root->addWidget(m_count);
    QSplitter* split = new QSplitter(Qt::Horizontal, this); split->setObjectName("librarySplitter");
    split->setChildrenCollapsible(false);
    m_categories = new QTreeWidget(split); m_categories->setObjectName("libraryCategories");
    m_categories->setAccessibleName(QStringLiteral("资料分类")); m_categories->setHeaderHidden(true);
    m_categories->setMinimumWidth(165); m_categories->setMaximumWidth(310);
    m_categories->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_categories->setUniformRowHeights(true);
    QTreeWidgetItem* allItem = new QTreeWidgetItem(m_categories, QStringList(QStringLiteral("全部资料")));
    allItem->setData(0, Qt::UserRole, "all");
    QMap<QString, QTreeWidgetItem*> groups, categories;
    QMap<QString, int> categoryCounts, groupCounts;
    int total = 0;
    for (const LibraryEntry& entry : m_listing) {
        ++total; ++categoryCounts[entry.category]; ++groupCounts[entry.group];
        QTreeWidgetItem* group = 0;
        if (!articles) {
            if (!groups.contains(entry.group)) {
                group = new QTreeWidgetItem(m_categories, QStringList(entry.group));
                group->setData(0, Qt::UserRole, "group"); group->setData(0, Qt::UserRole + 1, entry.group);
                groups.insert(entry.group, group);
            }
            group = groups.value(entry.group);
        }
        if (!categories.contains(entry.category)) {
            QTreeWidgetItem* node = group ? new QTreeWidgetItem(group) : new QTreeWidgetItem(m_categories);
            node->setText(0, CategoryLabel(entry.category)); node->setToolTip(0, entry.category);
            node->setData(0, Qt::UserRole, "category"); node->setData(0, Qt::UserRole + 1, entry.category);
            categories.insert(entry.category, node);
        }
    }
    allItem->setText(0, QStringLiteral("全部资料（%1）").arg(total));
    for (auto it = categories.begin(); it != categories.end(); ++it)
        it.value()->setText(0, CategoryLabel(it.key()) + QStringLiteral("（%1）").arg(categoryCounts.value(it.key())));
    for (auto it = groups.begin(); it != groups.end(); ++it)
        it.value()->setText(0, it.key() + QStringLiteral("（%1）").arg(groupCounts.value(it.key())));
    if (articles) for (const LibraryEntry& entry : m_catalog.Entries()) {
        if (entry.collection != "articles") continue;
        QTreeWidgetItem* parent = categories.value(entry.category);
        if (!parent) continue;
        QTreeWidgetItem* article = new QTreeWidgetItem(parent, QStringList(entry.title));
        article->setData(0, Qt::UserRole, "article");
        article->setData(0, Qt::UserRole + 1, entry.id);
        article->setToolTip(0, entry.title);
    }

    m_pages = new QStackedWidget(split);
    QWidget* listPage = new QWidget(m_pages); QVBoxLayout* list = new QVBoxLayout(listPage);
    list->setContentsMargins(0, 0, 0, 0); list->setSpacing(12);
    m_files = new QTreeWidget(listPage); m_files->setObjectName("libraryFiles");
    m_files->setAccessibleName(QStringLiteral("资料列表，双击或按回车打开"));
    m_files->setRootIsDecorated(false); m_files->setUniformRowHeights(true);
    m_files->setHeaderLabels(QStringList() << QStringLiteral("资料名称") << (articles ? QStringLiteral("状态") : QStringLiteral("格式")));
    m_files->header()->setStretchLastSection(false);
    m_files->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_files->header()->setSectionResizeMode(1, QHeaderView::Fixed); m_files->setColumnWidth(1, 72);
    m_files->setMinimumHeight(220); m_files->setSelectionMode(QAbstractItemView::SingleSelection);
    m_files->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    QHBoxLayout* pageControls = nullptr;
    if (articles) {
        QHBoxLayout* reading = new QHBoxLayout;
        reading->setSpacing(7);
        m_files->setMaximumWidth(225);
        m_files->hide();
        reading->addWidget(m_files);
        QVBoxLayout* document = new QVBoxLayout;
        QHBoxLayout* pageBar = new QHBoxLayout;
        m_pdfStatus = Text(QStringLiteral("选择文章后显示原文"), "libraryPdfStatus", listPage);
        m_pdfPrevious = new QPushButton(QStringLiteral("上一页"), listPage);
        m_pdfPrevious->setObjectName("libraryPdfPrevious");
        m_pdfNext = new QPushButton(QStringLiteral("下一页"), listPage);
        m_pdfNext->setObjectName("libraryPdfNext");
        pageBar->addWidget(m_pdfStatus, 1);
        pageBar->addWidget(m_pdfPrevious);
        pageBar->addWidget(m_pdfNext);
        document->addLayout(pageBar);
        m_pdfScroll = new QScrollArea(listPage);
        m_pdfScroll->setObjectName("libraryPdfScroll");
        m_pdfScroll->setWidgetResizable(false);
        m_pdfScroll->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
        m_pdfScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        m_pdfPage = new QLabel;
        m_pdfPage->setObjectName("libraryPdfPage");
        m_pdfPage->setAlignment(Qt::AlignCenter);
        m_pdfPage->setText(QStringLiteral("从左侧列表选择文章，查看本地 PDF 原文。"));
        m_pdfPage->setMinimumSize(360, 470);
        m_pdfScroll->setWidget(m_pdfPage);
        document->addWidget(m_pdfScroll, 1);
        reading->addLayout(document, 1);
        list->addLayout(reading, 1);
        connect(m_pdfPrevious, &QPushButton::clicked, this, [this]() { --m_pdfPageIndex; RenderSelectedPdf(); });
        connect(m_pdfNext, &QPushButton::clicked, this, [this]() { ++m_pdfPageIndex; RenderSelectedPdf(); });
    } else {
        list->addWidget(m_files, 1);
        m_files->hide();
        m_contractGrid = new QListWidget(listPage);
        m_contractGrid->setObjectName("libraryContractGrid");
        m_contractGrid->setAccessibleName(QStringLiteral("合同缩略图列表；双击可用系统程序预览"));
        m_contractGrid->setViewMode(QListView::IconMode);
        m_contractGrid->setMovement(QListView::Static);
        m_contractGrid->setResizeMode(QListView::Adjust);
        m_contractGrid->setFlow(QListView::LeftToRight);
        m_contractGrid->setWrapping(true);
        m_contractGrid->setWordWrap(true);
        m_contractGrid->setTextElideMode(Qt::ElideRight);
        m_contractGrid->setIconSize(QSize(132, 188));
        m_contractGrid->setGridSize(QSize(148, 250));
        m_contractGrid->setSpacing(3);
        m_contractGrid->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        m_contractGrid->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
        m_contractGrid->viewport()->installEventFilter(this);
        list->addWidget(m_contractGrid, 1);
        pageControls = new QHBoxLayout;
        pageControls->addStretch();
        m_previousPage = new QPushButton(QStringLiteral("上一页"), listPage);
        m_previousPage->setObjectName("libraryPreviousPage");
        m_nextPage = new QPushButton(QStringLiteral("下一页"), listPage);
        m_nextPage->setObjectName("libraryNextPage");
        m_pageInfo = Text(QString(), "libraryPageInfo", listPage);
        m_pageInfo->setStyleSheet(FooterReading::secondaryCss());
        pageControls->addWidget(m_previousPage);
        pageControls->addWidget(m_pageInfo);
        pageControls->addWidget(m_nextPage);
        pageControls->addStretch();
    }
    QHBoxLayout* detail = new QHBoxLayout;
    m_preview = new QLabel(listPage); m_preview->setObjectName("libraryPreview");
    m_preview->setFixedSize(80, 92); m_preview->setAlignment(Qt::AlignCenter); m_preview->hide();
    detail->addWidget(m_preview);
    QVBoxLayout* actions = new QVBoxLayout;
    actions->setSpacing(8);
    m_note = Text(QStringLiteral("选择文件后查看说明。"), "libraryNote", listPage);
    m_note->setTextFormat(Qt::PlainText);
    m_note->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
    m_note->setTextInteractionFlags(Qt::TextSelectableByMouse); actions->addWidget(m_note);
    QHBoxLayout* buttons = new QHBoxLayout;
    m_open = new QPushButton(articles ? QStringLiteral("阅读原文") : QStringLiteral("系统程序预览"), listPage);
    m_open->setObjectName("primaryButton"); m_open->setMinimumWidth(118);
    m_save = new QPushButton(articles ? QStringLiteral("另存为…") : QStringLiteral("下载工作副本…"), listPage); m_save->setObjectName("secondaryButton");
    m_fill = new QPushButton(QStringLiteral("填写模板…"), listPage); m_fill->setObjectName("libraryFillTemplate");m_fill->setVisible(!articles);m_fill->setEnabled(false);
    buttons->addWidget(m_open); buttons->addWidget(m_save);buttons->addWidget(m_fill); buttons->addStretch();
    actions->addLayout(buttons); detail->addLayout(actions, 1); list->addLayout(detail);
    if (pageControls) list->addLayout(pageControls);
    m_pages->addWidget(listPage);

    QWidget* readerPage = new QWidget(m_pages); QVBoxLayout* readerLayout = new QVBoxLayout(readerPage);
    readerLayout->setContentsMargins(0, 0, 0, 0); readerLayout->setSpacing(12);
    QPushButton* back = new QPushButton(QStringLiteral("返回文章列表"), readerPage); back->setObjectName("secondaryButton");
    readerLayout->addWidget(back, 0, Qt::AlignLeft);
    m_readerTitle = Text(QString(), "libraryReaderTitle", readerPage); readerLayout->addWidget(m_readerTitle);
    m_reader = new LocalArticleBrowser(readerPage); m_reader->setObjectName("libraryReader");
    m_reader->setOpenLinks(false); m_reader->setOpenExternalLinks(false);
    m_reader->document()->setDefaultStyleSheet("body { font-size: 16px; color: #25313d; } p { margin-top: 8px; margin-bottom: 14px; }");
    readerLayout->addWidget(m_reader, 1); m_pages->addWidget(readerPage);
    split->addWidget(m_categories); split->addWidget(m_pages); split->setSizes(QList<int>() << 215 << 760);
    split->setStretchFactor(0, 0); split->setStretchFactor(1, 1); root->addWidget(split, 1);

    m_categories->setCurrentItem(allItem);
    auto* debounce = new QTimer(this);
    debounce->setSingleShot(true);
    debounce->setInterval(150);
    connect(debounce, &QTimer::timeout, this, &LibraryWorkspace::Filter);
    connect(m_search, &QLineEdit::textEdited, this, [debounce]() { debounce->start(); });
    connect(m_search, &QLineEdit::textChanged, this, [this, debounce]() {
        if (!debounce->isActive()) Filter();
    });
    connect(m_categories, &QTreeWidget::currentItemChanged, this, &LibraryWorkspace::Filter);
    connect(m_files, &QTreeWidget::currentItemChanged, this, &LibraryWorkspace::SelectEntry);
    connect(m_files, &QTreeWidget::itemActivated, this, &LibraryWorkspace::OpenEntry);
    if (m_contractGrid) {
        connect(m_contractGrid, &QListWidget::currentItemChanged, this,
                [this](QListWidgetItem* item) {
            if (!item) return;
            const QString id = item->data(Qt::UserRole).toString();
            for (int row = 0; row < m_files->topLevelItemCount(); ++row) {
                QTreeWidgetItem* file = m_files->topLevelItem(row);
                if (file->data(0, Qt::UserRole).toString() == id) {
                    m_files->setCurrentItem(file);
                    return;
                }
            }
        });
        connect(m_contractGrid, &QListWidget::itemActivated, this, &LibraryWorkspace::OpenEntry);
        connect(m_previousPage, &QPushButton::clicked, this, [this]() { --m_contractPage; ShowContractPage(); });
        connect(m_nextPage, &QPushButton::clicked, this, [this]() { ++m_contractPage; ShowContractPage(); });
    }
    connect(m_open, &QPushButton::clicked, this, &LibraryWorkspace::OpenEntry);
    connect(m_save, &QPushButton::clicked, this, &LibraryWorkspace::SaveEntry);
    connect(m_fill,&QPushButton::clicked,this,[this](){
        if(m_authorization && !m_authorization->Allows("contract-library"))return;
        const auto entry=SelectedEntry();if(!entry || !m_catalog.IsAvailable(*entry))return;
        m_contractDialogs.Open(m_catalog.FilePath(entry->path), m_catalog.Directory(), m_authorization, this);
    });
    connect(back, &QPushButton::clicked, this, &LibraryWorkspace::ShowList);
    connect(all, &QPushButton::clicked, this, [this, allItem]() { m_search->clear(); m_categories->setCurrentItem(allItem); ShowList(); });
    connect(m_reader, &QTextBrowser::anchorClicked, this, [this](const QUrl& url) {
        if (url.isRelative() && url.path().isEmpty()) m_reader->scrollToAnchor(url.fragment());
    });
    if (!m_listingPending) Filter();
}

void LibraryWorkspace::showEvent(QShowEvent* event)
{
    // Hidden sidebar pages need their full list only when the user opens them.
    if (m_listingPending) Filter();
    else SelectEntry();
    QWidget::showEvent(event);
    if (m_pdfPage && !m_pdfPath.isEmpty()) { m_pdfRenderedPage = -1; RenderSelectedPdf(); }
}

bool LibraryWorkspace::eventFilter(QObject* watched, QEvent* event)
{
    if (m_contractGrid && watched == m_contractGrid->viewport() && event->type() == QEvent::Resize) {
        // Coalesce resize notifications; never repopulate the page or reset
        // its selected contract while the user changes the window size.
        if(!m_contractGrid->property("thumbnailResizePending").toBool()) {
            m_contractGrid->setProperty("thumbnailResizePending",true);
            QTimer::singleShot(0,this,[this](){
                m_contractGrid->setProperty("thumbnailResizePending",false);
                UpdateContractGridGeometry();
            });
        }
    }
    return QWidget::eventFilter(watched, event);
}

void LibraryWorkspace::UpdateContractGridGeometry()
{
    if(!m_contractGrid)return;
    const QSize viewport=m_contractGrid->viewport()->size();
    // Keep room for the scrollbar even while it is hidden. Otherwise its
    // appearance can make the last column wrap and feed back into row sizing.
    const int cellWidth=qMax(104,(viewport.width()-8-m_contractGrid->verticalScrollBar()->sizeHint().width())/5);
    const int captionHeight=2*m_contractGrid->fontMetrics().height()+28;
    const int rowHeight=qMax(100,(viewport.height()-8)/2);
    const QSize bounds(qMax(64,cellWidth-16),qMax(188,rowHeight-captionHeight));
    const QSize iconSize=QSize(132,188).scaled(bounds,Qt::KeepAspectRatio);
    const QSize cellSize(cellWidth,iconSize.height()+captionHeight);
    if(m_contractGrid->gridSize()!=cellSize)m_contractGrid->setGridSize(cellSize);
    if(m_contractGrid->iconSize()!=iconSize)m_contractGrid->setIconSize(iconSize);
    for(int n=0;n<m_contractGrid->count();++n) {
        auto* item=m_contractGrid->item(n);
        if(item->sizeHint()!=cellSize)item->setSizeHint(cellSize);
        if(item->data(Qt::UserRole+2).toSize()==iconSize)continue;
        const QPixmap original=item->data(Qt::UserRole+1).value<QPixmap>();
        item->setIcon(QIcon(original.scaled(iconSize,Qt::KeepAspectRatio,Qt::SmoothTransformation)));
        item->setData(Qt::UserRole+2,iconSize);
    }
}

void LibraryWorkspace::Filter()
{
    m_listingPending = false;
    m_pages->setCurrentIndex(0); m_files->clear();
    QTreeWidgetItem* node = m_categories->currentItem();
    const QString mode = node ? node->data(0, Qt::UserRole).toString() : "all";
    const QString selected = node ? node->data(0, Qt::UserRole + 1).toString() : QString();
    const QString query = m_search->text().trimmed();
    if (m_pdfPage) m_files->setVisible(!query.isEmpty());
    int ready = 0;
    QList<LibraryEntry> matches;
    for (const LibraryEntry& entry : m_listing) {
        if ((mode == "category" && entry.category != selected) ||
            (mode == "group" && entry.group != selected) || (mode == "article" && entry.id != selected)) continue;
        if (!query.isEmpty() && !(entry.title + " " + entry.category).contains(query, Qt::CaseInsensitive)) continue;
        matches.append(entry);
    }
    const QSet<QString> available = m_catalog.AvailableIds(matches);
    if (m_contractGrid) { m_contractMatches = matches; m_contractPage = 0; }
    for (const LibraryEntry& entry : matches) {
        QTreeWidgetItem* row = new QTreeWidgetItem(m_files, QStringList() << entry.title <<
            (m_collection == "articles" ? (available.contains(entry.id) ? QStringLiteral("可阅读") : QStringLiteral("待接入")) : entry.format));
        row->setData(0, Qt::UserRole, entry.id); row->setToolTip(0, entry.title + "\n" + CategoryLabel(entry.category));
        row->setSizeHint(0, QSize(0, 38));
        row->setIcon(0, style()->standardIcon(entry.format == "ZIP" ? QStyle::SP_DirIcon : QStyle::SP_FileIcon));
        if (available.contains(entry.id)) ++ready;
    }
    const int count = m_files->topLevelItemCount();
    if (!m_loadError.isEmpty()) m_count->setText(m_loadError);
    else if (!count) m_count->setText(QStringLiteral("没有找到匹配资料。可缩短关键词，或点击“查看全部”。"));
    else if (ready < count) m_count->setText(QStringLiteral("%1 条资料 · %2 条可打开，%3 条原文待接入").arg(count).arg(ready).arg(count - ready));
    else m_count->setText(QStringLiteral("%1 份资料 · 已保存到本地，可离线打开").arg(count));
    if (m_contractGrid) ShowContractPage();
    else if (count) m_files->setCurrentItem(m_files->topLevelItem(0));
    SelectEntry();
}

void LibraryWorkspace::ShowContractPage()
{
    if (!m_contractGrid) return;
    const int pageSize = 10;
    const int pages = qMax(1, (m_contractMatches.size() + pageSize - 1) / pageSize);
    m_contractPage = qBound(0, m_contractPage, pages - 1);
    m_contractGrid->clear();
    const int first = m_contractPage * pageSize;
    for (int index = first; index < qMin(first + pageSize, m_contractMatches.size()); ++index) {
        const LibraryEntry& entry = m_contractMatches.at(index);
        QPixmap picture = ContractPicture(m_catalog, entry, m_contractPictures);
        if (picture.isNull()) {
            picture = QPixmap(132, 188);
            picture.fill(QColor("#F3F7FC"));
            QPainter painter(&picture);
            painter.setPen(QColor("#53708D"));
            painter.drawRect(picture.rect().adjusted(0, 0, -1, -1));
            painter.drawText(picture.rect(), Qt::AlignCenter, QStringLiteral("无预览\n%1").arg(entry.format));
        }
        QListWidgetItem* item = new QListWidgetItem(QIcon(picture), entry.title, m_contractGrid);
        item->setData(Qt::UserRole, entry.id);
        item->setData(Qt::UserRole+1,picture);
        item->setToolTip(entry.title + QStringLiteral("\n") + entry.format);
        if (!m_catalog.IsAvailable(entry)) item->setForeground(QColor("#69798A"));
    }
    UpdateContractGridGeometry();
    m_pageInfo->setText(QStringLiteral("%1 / %2").arg(m_contractPage + 1).arg(pages));
    m_previousPage->setEnabled(m_contractPage > 0);
    m_nextPage->setEnabled(m_contractPage + 1 < pages);
    if (m_contractGrid->count()) m_contractGrid->setCurrentRow(0);
}

const LibraryEntry* LibraryWorkspace::SelectedEntry() const
{
    const QTreeWidgetItem* row = m_files->currentItem();
    return row ? m_catalog.Find(row->data(0, Qt::UserRole).toString()) : 0;
}

void LibraryWorkspace::SelectEntry()
{
    const LibraryEntry* entry = SelectedEntry();
    const bool ready = entry && m_catalog.IsAvailable(*entry);
    const bool allowed = !m_authorization || m_authorization->Allows(m_collection == "articles" ? "tax-library" : "contract-library");
    m_open->setEnabled(ready && allowed); m_save->setEnabled(ready && allowed); m_preview->hide();
    m_fill->setEnabled(ready && allowed && m_collection=="contracts" && ContractTemplate::IsSupported(m_catalog.FilePath(entry->path)));
    if (!entry) {
        m_note->setText(QStringLiteral("选择文件后查看说明。"));
        if (m_pdfPage) {
            m_pdfPath.clear(); m_pdfPageCount = 0; m_pdfPageIndex = 0;
            m_pdfPage->setPixmap(QPixmap());
            m_pdfPage->setText(QStringLiteral("从左侧列表选择文章，查看本地 PDF 原文。"));
            m_pdfStatus->setText(QStringLiteral("选择文章后显示原文"));
            m_pdfPrevious->setEnabled(false); m_pdfNext->setEnabled(false);
        }
        return;
    }
    m_note->setText(entry->title + "\n" + CategoryLabel(entry->category) +
                    (entry->note.isEmpty() ? QString() : "\n" + entry->note));
    if (entry->status == "ready" && !ready) m_note->setText(m_note->text() + QStringLiteral("\n文件缺失，请重新复制完整资料包。"));
    else if (!ready) m_note->setText(m_note->text() + QStringLiteral("\n原文资源尚未接入，当前无法打开或下载。"));
    if (!allowed) m_note->setText(m_note->text() + QStringLiteral("\n当前账号无此资料权限，请在“我的”核对授权。"));
    if (m_pdfPage) {
        const QString path = ready && allowed && QFileInfo(entry->path).suffix().compare("pdf", Qt::CaseInsensitive) == 0
            ? m_catalog.FilePath(entry->path) : QString();
        if (path != m_pdfPath) {
            m_pdfPath = path; m_pdfPageIndex = 0; m_pdfPageCount = 0; m_pdfRenderedPage = -1;
        }
        if (path.isEmpty()) {
            m_pdfPage->setPixmap(QPixmap());
            m_pdfPage->setText(ready ? QStringLiteral("此格式请用系统程序打开原文。")
                                      : QStringLiteral("原文资源尚未接入。"));
            m_pdfStatus->setText(entry->title);
            m_pdfPrevious->setEnabled(false); m_pdfNext->setEnabled(false);
        } else RenderSelectedPdf();
    }
    const QPixmap picture = ContractPicture(m_catalog, *entry, m_contractPictures);
    if (!picture.isNull()) { m_preview->setPixmap(picture.scaled(m_preview->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation)); m_preview->show(); }
}

void LibraryWorkspace::RenderSelectedPdf()
{
    if (!m_pdfPage || m_pdfPath.isEmpty()) return;
    const int targetWidth = qMax(480, m_pdfScroll->viewport()->width() - 16);
    if (m_pdfRenderedPage != m_pdfPageIndex || m_pdfRenderedWidth != targetWidth) {
        QString error;
        // Release PDFium while the application and its dynamic loader are still alive.
        static std::weak_ptr<LibraryPdfReader> sharedReader;
        if (!m_pdfReader) {
            m_pdfReader = sharedReader.lock();
            if (!m_pdfReader) { m_pdfReader = std::make_shared<LibraryPdfReader>(); sharedReader = m_pdfReader; }
        }
        const QImage page = m_pdfReader->render(m_pdfPath, m_pdfPageIndex, targetWidth, &m_pdfPageCount, &error);
        m_pdfPage->setPixmap(QPixmap());
        if (page.isNull()) {
            m_pdfPage->setText(error);
            m_pdfPage->resize(qMax(360, targetWidth), 470);
        } else {
            m_pdfPage->setText(QString());
            m_pdfPage->setPixmap(QPixmap::fromImage(page));
            m_pdfPage->resize(page.size());
        }
        m_pdfRenderedPage = m_pdfPageIndex;
        m_pdfRenderedWidth = targetWidth;
        m_pdfScroll->verticalScrollBar()->setValue(0);
    }
    const LibraryEntry* entry = SelectedEntry();
    m_pdfStatus->setText(QStringLiteral("%1 · %2 / %3").arg(entry ? entry->title : QString())
                         .arg(m_pdfPageIndex + 1).arg(m_pdfPageCount));
    m_pdfPrevious->setEnabled(m_pdfPageIndex > 0);
    m_pdfNext->setEnabled(m_pdfPageIndex + 1 < m_pdfPageCount);
}

void LibraryWorkspace::OpenEntry()
{
    if (m_authorization && !m_authorization->Allows(m_collection == "articles" ? "tax-library" : "contract-library")) { SelectEntry(); return; }
    const LibraryEntry* entry = SelectedEntry();
    if (!entry || !m_catalog.IsAvailable(*entry)) return;
    const QString path = m_catalog.FilePath(entry->path);
    if (entry->collection == "articles" && QFileInfo(path).suffix().compare("html", Qt::CaseInsensitive) == 0) {
        m_readerTitle->setText(entry->title);
        m_reader->setSource(QUrl::fromLocalFile(path)); m_pages->setCurrentIndex(1);
        m_reader->setFocus(); m_reader->verticalScrollBar()->setValue(0);
    } else if (!QDesktopServices::openUrl(QUrl::fromLocalFile(path))) {
        m_note->setText(QStringLiteral("未能打开文件。请安装对应的 Office／WPS、PDF 阅读器或压缩工具后重试，也可先另存为副本。"));
    }
}

void LibraryWorkspace::SaveEntry()
{
    if (m_authorization && !m_authorization->Allows(m_collection == "articles" ? "tax-library" : "contract-library")) { SelectEntry(); return; }
    const LibraryEntry* entry = SelectedEntry();
    if (!entry || !m_catalog.IsAvailable(*entry)) return;
    const QString source = m_catalog.FilePath(entry->path);
    QString downloadName=QFileInfo(source).fileName();
    if(entry->path.startsWith("@content/")) {
        downloadName=entry->title;
        for(const QChar character:QString("<>:\"/\\|?*"))downloadName.replace(character,'_');
        downloadName=downloadName.left(100)+".docx";
    }
    const QString destination = QFileDialog::getSaveFileName(this, QStringLiteral("保存资料副本"),
        QDir(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).filePath(downloadName),
        entry->format + " (*." + QFileInfo(source).suffix() + ")");
    if (destination.isEmpty()) return;
    QString error;
    if (!LibraryCatalog::SaveCopy(source, destination, &error)) m_note->setText(error);
    else m_note->setText(QStringLiteral("副本已保存：") + QDir::toNativeSeparators(destination));
}

void LibraryWorkspace::ShowList()
{
    m_pages->setCurrentIndex(0); m_files->setFocus();
}

void LibraryWorkspace::ShowCategory(const QString& category)
{
    m_search->clear();
    QTreeWidgetItemIterator it(m_categories);
    while (*it) {
        if ((*it)->data(0, Qt::UserRole).toString() == "category" && (*it)->data(0, Qt::UserRole + 1).toString() == category) {
            if ((*it)->parent()) (*it)->parent()->setExpanded(true);
            m_categories->setCurrentItem(*it); m_categories->scrollToItem(*it); Filter(); return;
        }
        ++it;
    }
    m_categories->setCurrentItem(m_categories->topLevelItem(0)); Filter();
}

int LibraryWorkspace::VisibleEntryCount() const { return m_files->topLevelItemCount(); }

void LibraryWorkspace::SetAuthorization(WorkAuthorization* authorization)
{
    m_contractDialogs.SetAuthorization(authorization, this);
    m_authorization = authorization;
    if (!m_listingPending) SelectEntry();
}
