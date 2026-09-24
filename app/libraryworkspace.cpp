#include "libraryworkspace.h"
#include "dialogs/contracttemplatedialog.h"

#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFont>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMap>
#include <QMessageBox>
#include <QPixmap>
#include <QPushButton>
#include <QScrollBar>
#include <QShowEvent>
#include <QSplitter>
#include <QStackedWidget>
#include <QStandardPaths>
#include <QStyle>
#include <QTextBrowser>
#include <QTextDocument>
#include <QTreeWidget>
#include <QTreeWidgetItemIterator>
#include <QUrl>
#include <QVBoxLayout>

namespace {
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
}

LibraryWorkspace::LibraryWorkspace(const QString& collection, QWidget* parent, bool deferListing)
    : QWidget(parent), m_collection(collection), m_listingPending(deferListing)
{
    setObjectName("libraryWorkspace");
    QVBoxLayout* root = new QVBoxLayout(this); root->setContentsMargins(32, 28, 32, 24); root->setSpacing(16);
    const bool articles = collection == "articles";
    m_catalog.Load(&m_loadError);
    bool hasReadableArticle = false;
    if (articles) for (const LibraryEntry& entry : m_catalog.Entries())
        if (entry.collection == "articles" && m_catalog.IsAvailable(entry)) { hasReadableArticle = true; break; }
    root->addWidget(Text(articles ? QStringLiteral("财税文库") : QStringLiteral("合同下载"), "pageTitle", this));
    root->addWidget(Text(articles ? (!m_loadError.isEmpty() ? QStringLiteral("按原版分类查找财税文章。") :
                        hasReadableArticle ? QStringLiteral("按原版分类查找财税文章，选择已接入条目阅读正文。") :
                        QStringLiteral("原版分类目录已保存；文章正文待接入，暂不能阅读。")) :
                        QStringLiteral("合同、制度、股权与财务资料；用系统默认程序预览原文件，或下载工作副本。"), "pageDescription", this));

    QHBoxLayout* searchRow = new QHBoxLayout;
    searchRow->addWidget(Text(QStringLiteral("搜索标题与分类"), "libraryFieldLabel", this));
    m_search = new QLineEdit(this); m_search->setObjectName("librarySearch");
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
    for (const LibraryEntry& entry : m_catalog.Entries()) {
        if (entry.collection != collection) continue;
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
    list->addWidget(m_files, 1);
    QHBoxLayout* detail = new QHBoxLayout;
    m_preview = new QLabel(listPage); m_preview->setObjectName("libraryPreview");
    m_preview->setFixedSize(114, 138); m_preview->setAlignment(Qt::AlignCenter); m_preview->hide();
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
    connect(m_search, &QLineEdit::textChanged, this, &LibraryWorkspace::Filter);
    connect(m_categories, &QTreeWidget::currentItemChanged, this, &LibraryWorkspace::Filter);
    connect(m_files, &QTreeWidget::currentItemChanged, this, &LibraryWorkspace::SelectEntry);
    connect(m_files, &QTreeWidget::itemActivated, this, &LibraryWorkspace::OpenEntry);
    connect(m_open, &QPushButton::clicked, this, &LibraryWorkspace::OpenEntry);
    connect(m_save, &QPushButton::clicked, this, &LibraryWorkspace::SaveEntry);
    connect(m_fill,&QPushButton::clicked,this,[this](){
        if(m_authorization && !m_authorization->Allows("contract-library"))return;
        const auto entry=SelectedEntry();if(!entry || !m_catalog.IsAvailable(*entry))return;
        const auto path=m_catalog.FilePath(entry->path);auto& dialog=m_contractDialogs[path];
        if(dialog && !dialog->SourceCurrent()){delete dialog;dialog=nullptr;}
        if(!dialog)dialog=new ContractTemplateDialog(path,m_catalog.Directory(),m_authorization,this);
        dialog->SetAuthorization(m_authorization);dialog->exec();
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
}

void LibraryWorkspace::Filter()
{
    m_listingPending = false;
    m_pages->setCurrentIndex(0); m_files->clear();
    QTreeWidgetItem* node = m_categories->currentItem();
    const QString mode = node ? node->data(0, Qt::UserRole).toString() : "all";
    const QString selected = node ? node->data(0, Qt::UserRole + 1).toString() : QString();
    const QString query = m_search->text().trimmed();
    int ready = 0;
    QList<LibraryEntry> matches;
    for (const LibraryEntry& entry : m_catalog.Entries()) {
        if (entry.collection != m_collection || (mode == "category" && entry.category != selected) ||
            (mode == "group" && entry.group != selected)) continue;
        if (!query.isEmpty() && !(entry.title + " " + entry.category).contains(query, Qt::CaseInsensitive)) continue;
        matches.append(entry);
    }
    const QSet<QString> available = m_catalog.AvailableIds(matches);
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
    SelectEntry();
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
    if (!entry) { m_note->setText(QStringLiteral("选择文件后查看说明。")); return; }
    m_note->setText(entry->title + "\n" + CategoryLabel(entry->category) +
                    (entry->note.isEmpty() ? QString() : "\n" + entry->note));
    if (entry->status == "ready" && !ready) m_note->setText(m_note->text() + QStringLiteral("\n文件缺失，请重新复制完整资料包。"));
    else if (!ready) m_note->setText(m_note->text() + QStringLiteral("\n原文资源尚未接入，当前无法打开或下载。"));
    if (!allowed) m_note->setText(m_note->text() + QStringLiteral("\n当前账号无此资料权限，请在“我的”核对授权。"));
    const QString preview = m_catalog.FilePath(entry->preview);
    if (!preview.isEmpty()) {
        const QPixmap picture(preview);
        if (!picture.isNull()) { m_preview->setPixmap(picture.scaled(m_preview->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation)); m_preview->show(); }
    }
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
    const QString destination = QFileDialog::getSaveFileName(this, QStringLiteral("保存资料副本"),
        QDir(QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)).filePath(QFileInfo(source).fileName()),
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
    m_authorization = authorization;
    if (!m_listingPending) SelectEntry();
}
