#include "librarycatalog.h"
#include "contentcatalog.h"
#include "contracttemplate.h"
#include <QScopedValueRollback>
#include "libraryworkspace.h"

#include <QtTest>
#include <QApplication>
#include <QCryptographicHash>
#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QImage>
#include <QImageReader>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QTemporaryDir>
#include <QTextBrowser>
#include <QTextDocument>
#include <QTreeWidget>
#include <QTreeWidgetItemIterator>
#include <QUrl>

class OpenRecorder : public QObject
{
    Q_OBJECT
public:
    QUrl opened;
public slots:
    void Capture(const QUrl& value) { opened = value; }
};

class LibraryTest : public QObject
{
    Q_OBJECT
private slots:
    void fullMigrationIntegrity();
    void decodeContractPreviews();
    void safePathsAndCopy();
    void availabilityRefreshesAfterFileChanges();
    void deferredListingLoadsOnFirstShow();
    void missingAndInvalidCatalog();
    void loadErrorSurvivesFiltering_data();
    void loadErrorSurvivesFiltering();
    void readableArticleNavigation();
    void pdfArticleOpenAndCopy();
    void browseSearchAndOpen();
    void syncedTemplatesStayInternal();
    void otherMaterialPreviews();
};

class LibraryPathOverride
{
public:
    explicit LibraryPathOverride(const QString& path)
        : previous(qgetenv("SYY_LIBRARY_PATH")), wasSet(qEnvironmentVariableIsSet("SYY_LIBRARY_PATH"))
    { qputenv("SYY_LIBRARY_PATH", path.toLocal8Bit()); }
    ~LibraryPathOverride()
    { if (wasSet) qputenv("SYY_LIBRARY_PATH", previous); else qunsetenv("SYY_LIBRARY_PATH"); }
private:
    QByteArray previous;
    bool wasSet;
};

void LibraryTest::fullMigrationIntegrity()
{
    LibraryCatalog catalog; QString error; QVERIFY2(catalog.Load(&error), qPrintable(error));
    QFile index(QDir(catalog.Directory()).filePath("index.json")); QVERIFY(index.open(QIODevice::ReadOnly));
    const QJsonObject root = QJsonDocument::fromJson(index.readAll()).object();
    const QJsonObject files = root.value("files").toObject();
    int contracts = 0, articles = 0, templates = 0;
    for (const LibraryEntry& entry : catalog.Entries()) {
        if (entry.collection == "contracts") { ++contracts; QVERIFY2(catalog.IsAvailable(entry), qPrintable(entry.title)); }
        else { ++articles; QCOMPARE(catalog.IsAvailable(entry), entry.status == "ready"); }
        if (entry.group == QStringLiteral("内置模板")) ++templates;
    }
    QCOMPARE(contracts, 1506); QCOMPARE(articles, 149); QCOMPARE(templates, 64);
    for (auto it = files.begin(); it != files.end(); ++it) {
        const QString path = catalog.FilePath(it.key()); QVERIFY2(!path.isEmpty(), qPrintable(it.key()));
        QFile file(path); QVERIFY(file.open(QIODevice::ReadOnly));
        QCryptographicHash hash(QCryptographicHash::Sha256); QVERIFY(hash.addData(&file));
        QCOMPARE(QString::fromLatin1(hash.result().toHex()), it.value().toString());
    }
    qInfo() << "Verified" << files.size() << "source document and image hashes";
    const QStringList linkedScenarios = QStringList() << "loan-personal" << "property-rental" << "vehicle-rental" << "capital-reduction" << "batch-planning";
    for (const QString& scenario : linkedScenarios) {
        QVERIFY(!catalog.Related(scenario).isEmpty());
        for (const LibraryEntry& entry : catalog.Related(scenario)) QVERIFY(catalog.IsAvailable(entry));
    }
}

void LibraryTest::decodeContractPreviews()
{
    LibraryCatalog catalog;
    QVERIFY(catalog.Load());
    int previews = 0;
    for (const LibraryEntry& entry : catalog.Entries()) {
        if (entry.collection != "contracts" || entry.preview.isEmpty()) continue;
        ++previews;
        const QString path = catalog.FilePath(entry.preview);
        QImageReader reader(path);
        const QByteArray format = reader.format().toLower();
        const QImage image = reader.read();
        QVERIFY2(!image.isNull(), qPrintable(entry.preview));
        if (entry.preview.startsWith("contract-previews/")) {
            QCOMPARE(format, QByteArray("jpeg"));
            QVERIFY(image.width() <= 264);
            QVERIFY(image.height() <= 426);
        }
        QVERIFY(entry.preview != entry.path);
    }
    QCOMPARE(previews, 1307);
}

void LibraryTest::safePathsAndCopy()
{
    LibraryCatalog catalog; QVERIFY(catalog.Load());
    QVERIFY(catalog.FilePath("../outside.docx").isEmpty());
    QVERIFY(catalog.FilePath("C:/outside.docx").isEmpty());
    QVERIFY(catalog.FilePath("contracts\\outside.docx").isEmpty());
    QVERIFY(catalog.FilePath("file:///outside.docx").isEmpty());
    QVERIFY(catalog.FilePath("not-present.docx").isEmpty());
    const LibraryEntry item = catalog.Related("loan-personal").first();
    const QString source = catalog.FilePath(item.path);
    QString error; QVERIFY(!LibraryCatalog::SaveCopy(source, source, &error)); QVERIFY(!error.isEmpty());
    QTemporaryDir temporary; QVERIFY(temporary.isValid());
    const QString destination = QDir(temporary.path()).filePath(QStringLiteral("借款合同副本.docx"));
    QVERIFY(LibraryCatalog::SaveCopy(source, destination, &error));
    QFile original(source), copy(destination); QVERIFY(original.open(QIODevice::ReadOnly)); QVERIFY(copy.open(QIODevice::ReadOnly));
    QCOMPARE(copy.readAll(), original.readAll());
    LibraryEntry unsafe = item; unsafe.path = "tool.exe"; QVERIFY(!catalog.IsAvailable(unsafe));
}

void LibraryTest::availabilityRefreshesAfterFileChanges()
{
    QTemporaryDir directory; QVERIFY(directory.isValid());
    LibraryCatalog catalog(directory.path());
    const QString path = QDir(directory.path()).filePath("sample.pdf");
    QFile file(path); QVERIFY(file.open(QIODevice::WriteOnly)); file.write("synthetic fixture"); file.close();
    LibraryEntry valid; valid.id = "valid"; valid.path = "sample.pdf"; valid.status = "ready";
    LibraryEntry missing = valid; missing.id = "missing"; missing.path = "absent.pdf";
    LibraryEntry escape = valid; escape.id = "escape"; escape.path = "../outside.pdf";
    LibraryEntry pending = valid; pending.id = "pending"; pending.status = "legacy-archive";
    const QList<LibraryEntry> entries = {valid, missing, escape, pending};
    for (const LibraryEntry& entry : entries)
        QCOMPARE(catalog.AvailableIds(entries).contains(entry.id), catalog.IsAvailable(entry));
    QCOMPARE(catalog.AvailableIds(entries), QSet<QString>() << "valid");
    QVERIFY(QFile::remove(path));
    QVERIFY(catalog.AvailableIds(entries).isEmpty()); QVERIFY(!catalog.IsAvailable(valid));
    QVERIFY(file.open(QIODevice::WriteOnly)); file.write("replacement fixture"); file.close();
    QVERIFY(catalog.AvailableIds(entries).contains("valid"));
}

void LibraryTest::deferredListingLoadsOnFirstShow()
{
    LibraryWorkspace contracts("contracts", nullptr, true);
    QCOMPARE(contracts.VisibleEntryCount(), 0);
    contracts.show();
    QCOMPARE(contracts.VisibleEntryCount(), 1358);
    contracts.ShowCategory(QStringLiteral("【资料其他】相关资料"));
    QCOMPARE(contracts.VisibleEntryCount(), 102);
    contracts.hide(); contracts.show();
    QCOMPARE(contracts.VisibleEntryCount(), 102);

    LibraryWorkspace articles("articles", nullptr, true);
    QCOMPARE(articles.VisibleEntryCount(), 0);
    articles.show();
    QCOMPARE(articles.VisibleEntryCount(), 149);

    LibraryWorkspace related("contracts", nullptr, true);
    related.ShowCategory(QStringLiteral("【资料其他】相关资料"));
    QCOMPARE(related.VisibleEntryCount(), 102);
    related.show();
    QCOMPARE(related.VisibleEntryCount(), 102);
}

void LibraryTest::missingAndInvalidCatalog()
{
    QTemporaryDir temporary; QVERIFY(temporary.isValid()); LibraryCatalog catalog(temporary.path());
    QString error; QVERIFY(!catalog.Load(&error)); QVERIFY(!error.isEmpty());
    QFile index(QDir(temporary.path()).filePath("index.json")); QVERIFY(index.open(QIODevice::WriteOnly)); index.write("{broken"); index.close();
    QVERIFY(!catalog.Load(&error)); QVERIFY(catalog.Entries().isEmpty());
    QVERIFY(index.open(QIODevice::WriteOnly));
    index.write("{\"schemaVersion\":1,\"entries\":[{\"id\":\"same\",\"title\":\"A\",\"collection\":\"contracts\"},{\"id\":\"same\",\"title\":\"B\",\"collection\":\"contracts\"}]}"); index.close();
    QVERIFY(!catalog.Load(&error)); QVERIFY(catalog.Entries().isEmpty());
}

void LibraryTest::loadErrorSurvivesFiltering_data()
{
    QTest::addColumn<QString>("collection");
    QTest::addColumn<QByteArray>("indexBytes");
    const QStringList collections = QStringList() << "contracts" << "articles";
    for (const QString& collection : collections) {
        QTest::newRow(qPrintable(collection + "-missing")) << collection << QByteArray();
        QTest::newRow(qPrintable(collection + "-broken")) << collection << QByteArray("{broken");
        QTest::newRow(qPrintable(collection + "-duplicate")) << collection << QByteArray(
            "{\"schemaVersion\":1,\"entries\":[{\"id\":\"same\",\"title\":\"A\",\"collection\":\"contracts\"},"
            "{\"id\":\"same\",\"title\":\"B\",\"collection\":\"contracts\"}]}");
    }
}

void LibraryTest::loadErrorSurvivesFiltering()
{
    QFETCH(QString, collection);
    QFETCH(QByteArray, indexBytes);
    QTemporaryDir temporary; QVERIFY(temporary.isValid());
    if (!indexBytes.isEmpty()) {
        QFile index(QDir(temporary.path()).filePath("index.json"));
        QVERIFY(index.open(QIODevice::WriteOnly)); QCOMPARE(index.write(indexBytes), qint64(indexBytes.size()));
    }
    const LibraryPathOverride configured(temporary.path());
    LibraryCatalog catalog; QString expected;
    QVERIFY(!catalog.Load(&expected)); QVERIFY(!expected.isEmpty());
    LibraryWorkspace workspace(collection);
    QLabel* count = workspace.findChild<QLabel*>("libraryCount"); QVERIFY(count);
    QLineEdit* search = workspace.findChild<QLineEdit*>("librarySearch"); QVERIFY(search);
    QCOMPARE(count->text(), expected);
    search->setText(QStringLiteral("合同"));
    QCOMPARE(count->text(), expected);
    search->clear();
    QCOMPARE(count->text(), expected);
    search->setText(QStringLiteral("不存在的资料"));
    QPushButton* all = 0;
    for (QPushButton* button : workspace.findChildren<QPushButton*>())
        if (button->text() == QStringLiteral("查看全部")) all = button;
    QVERIFY(all); all->click();
    QVERIFY(search->text().isEmpty()); QCOMPARE(count->text(), expected);
    workspace.ShowCategory(QStringLiteral("不存在的分类"));
    QCOMPARE(count->text(), expected); QCOMPARE(workspace.VisibleEntryCount(), 0);
    for (QPushButton* button : workspace.findChildren<QPushButton*>())
        if (button->text() == QStringLiteral("系统程序预览") || button->text() == QStringLiteral("阅读原文") ||
            button->text() == QStringLiteral("另存为…") || button->text() == QStringLiteral("下载工作副本…")) QVERIFY(!button->isEnabled());
}

void LibraryTest::readableArticleNavigation()
{
    QTemporaryDir temporary; QVERIFY(temporary.isValid());
    const LibraryPathOverride configured(temporary.path());
    const QString articleDirectory = QDir(temporary.path()).filePath("articles/sample");
    QVERIFY(QDir().mkpath(articleDirectory));
    QImage picture(4, 4, QImage::Format_RGB32); picture.fill(Qt::blue);
    QVERIFY(picture.save(QDir(articleDirectory).filePath("figure.png")));
    QFile html(QDir(articleDirectory).filePath("index.html")); QVERIFY(html.open(QIODevice::WriteOnly));
    html.write(QStringLiteral("<html><head><meta charset=\"utf-8\"></head><body><h1>合成阅读样例</h1>"
                              "<p>仅用于正文与本地图片的导航回归。</p><img src=\"figure.png\"></body></html>").toUtf8());
    html.close();
    QJsonObject item; item["id"] = "article-sample"; item["title"] = QStringLiteral("合成阅读样例");
    item["collection"] = "articles"; item["category"] = QStringLiteral("测试分类");
    item["path"] = "articles/sample/index.html"; item["format"] = "HTML"; item["status"] = "ready";
    QJsonArray entries; entries.append(item);
    QJsonObject root; root["schemaVersion"] = 1; root["entries"] = entries;
    QFile index(QDir(temporary.path()).filePath("index.json")); QVERIFY(index.open(QIODevice::WriteOnly));
    index.write(QJsonDocument(root).toJson()); index.close();
    LibraryWorkspace workspace("articles");
    workspace.ShowCategory(QStringLiteral("测试分类"));
    QLineEdit* search = workspace.findChild<QLineEdit*>("librarySearch"); QVERIFY(search);
    search->setText(QStringLiteral("合成")); QCOMPARE(workspace.VisibleEntryCount(), 1);
    search->setText(QStringLiteral("测试分类")); QCOMPARE(workspace.VisibleEntryCount(), 1);
    search->setText(QStringLiteral("仅用于正文")); QCOMPARE(workspace.VisibleEntryCount(), 0);
    search->clear(); QCOMPARE(workspace.VisibleEntryCount(), 1);
    search->setText(QStringLiteral("合成")); QCOMPARE(workspace.VisibleEntryCount(), 1);
    QTreeWidget* files = workspace.findChild<QTreeWidget*>("libraryFiles"); QVERIFY(files);
    files->setCurrentItem(files->topLevelItem(0));
    QPushButton* open = workspace.findChild<QPushButton*>("primaryButton"); QVERIFY(open); QVERIFY(open->isEnabled());
    open->click();
    QTextBrowser* reader = workspace.findChild<QTextBrowser*>("libraryReader"); QVERIFY(reader);
    QVERIFY(reader->isVisibleTo(&workspace));
    QCOMPARE(reader->source(), QUrl::fromLocalFile(html.fileName()));
    QVERIFY(reader->toPlainText().contains(QStringLiteral("仅用于正文与本地图片的导航回归。")));
    QVERIFY(!reader->document()->resource(QTextDocument::ImageResource, QUrl("figure.png")).isNull());
    QPushButton* back = 0;
    for (QPushButton* button : workspace.findChildren<QPushButton*>())
        if (button->text() == QStringLiteral("返回文章列表")) back = button;
    QVERIFY(back); back->click();
    QVERIFY(files->isVisibleTo(&workspace));
    QCOMPARE(search->text(), QStringLiteral("合成")); QCOMPARE(workspace.VisibleEntryCount(), 1);
    QCOMPARE(files->currentItem()->data(0, Qt::UserRole).toString(), QString("article-sample"));
    WorkAuthorization denied;
    workspace.SetAuthorization(&denied);
    QVERIFY(!open->isEnabled());
    QVERIFY(workspace.findChild<QLabel*>("libraryNote")->text().contains(QStringLiteral("无此资料权限")));
    denied.Grant(QSet<QString>() << "tax-library", 60000);
    workspace.SetAuthorization(&denied);
    QVERIFY(open->isEnabled());
}

void LibraryTest::pdfArticleOpenAndCopy()
{
    QTemporaryDir temporary; QVERIFY(temporary.isValid());
    const LibraryPathOverride configured(temporary.path());
    QFile pdf(QDir(temporary.path()).filePath("sample.pdf")); QVERIFY(pdf.open(QIODevice::WriteOnly));
    // This fixture verifies routing and byte preservation, not PDF rendering.
    const QByteArray bytes("%PDF-1.4\n% synthetic routing fixture\n");
    QCOMPARE(pdf.write(bytes), qint64(bytes.size())); pdf.close();
    QJsonObject item; item["id"] = "article-pdf"; item["title"] = QStringLiteral("合成 PDF 正文");
    item["collection"] = "articles"; item["path"] = "sample.pdf"; item["format"] = "PDF"; item["status"] = "ready";
    QJsonArray entries; entries.append(item);
    QJsonObject root; root["schemaVersion"] = 1; root["entries"] = entries;
    QFile index(QDir(temporary.path()).filePath("index.json")); QVERIFY(index.open(QIODevice::WriteOnly));
    index.write(QJsonDocument(root).toJson()); index.close();
    LibraryWorkspace workspace("articles");
    QTreeWidget* files = workspace.findChild<QTreeWidget*>("libraryFiles"); QVERIFY(files);
    QCOMPARE(files->topLevelItemCount(), 1); files->setCurrentItem(files->topLevelItem(0));
    OpenRecorder recorder; QDesktopServices::setUrlHandler("file", &recorder, "Capture");
    workspace.findChild<QPushButton*>("primaryButton")->click();
    QDesktopServices::unsetUrlHandler("file");
    QCOMPARE(recorder.opened, QUrl::fromLocalFile(pdf.fileName()));
    QVERIFY(files->isHidden());
    const QString destination = QDir(temporary.path()).filePath(QStringLiteral("正文副本.pdf"));
    QString error; QVERIFY2(LibraryCatalog::SaveCopy(pdf.fileName(), destination, &error), qPrintable(error));
    QFile copy(destination); QVERIFY(copy.open(QIODevice::ReadOnly)); QCOMPARE(copy.readAll(), bytes);
}

void LibraryTest::otherMaterialPreviews()
{
    LibraryCatalog catalog;
    QVERIFY(catalog.Load());
    LibraryWorkspace workspace("contracts");
    workspace.show();
    workspace.ShowCategory(QStringLiteral("【资料其他】相关资料"));
    auto grid = workspace.findChild<QListWidget*>("libraryContractGrid");
    auto next = workspace.findChild<QPushButton*>("libraryNextPage");
    QVERIFY(grid && next);
    QList<QString> originals, generated;
    for (const auto& entry : catalog.Entries()) {
        if (entry.group != QStringLiteral("资料其他")) continue;
        (entry.preview.isEmpty() ? generated : originals).append(entry.id);
    }
    QCOMPARE(originals.size(), 58);
    QCOMPARE(generated.size(), 44);
    const auto order = originals + generated;
    int index = 0;
    do {
        for (int row = 0; row < grid->count(); ++row) {
            const auto item = grid->item(row);
            QVERIFY(index < order.size());
            QCOMPARE(item->data(Qt::UserRole).toString(), order.at(index));
            const auto entry = catalog.Find(order.at(index++));
            const QString relative = entry->preview.isEmpty() ? "first-pages/"+entry->id+".png" : entry->preview;
            QImageReader reference(catalog.FilePath(relative));
            const QSize native = reference.size();
            QVERIFY2(native.isValid(), qPrintable(relative));
            const QSize bounded = native.boundedTo(QSize(264,426));
            const QSize expectedSize = native == bounded ? native : native.scaled(bounded, Qt::KeepAspectRatio);
            const QImage actual = item->data(Qt::UserRole+1).value<QPixmap>().toImage();
            QCOMPARE(actual.size(), expectedSize);
            if (native != expectedSize) reference.setScaledSize(expectedSize);
            const QPixmap expected = QPixmap::fromImage(reference.read());
            QVERIFY2(!expected.isNull(), qPrintable(relative));
            QCOMPARE(actual, expected.toImage());
        }
        if (!next->isEnabled()) break;
        next->click();
    } while (true);
    QCOMPARE(index, order.size());
}

void LibraryTest::syncedTemplatesStayInternal()
{
    QScopedValueRollback<ContentCatalog::Snapshot> restore(ContentCatalog::Current());
    ContentCatalog::Reset();
    QTemporaryDir cache;
    QVERIFY(cache.isValid());
    auto visibleIds = [](LibraryWorkspace& view) {
        QStringList ids;
        auto files = view.findChild<QTreeWidget*>("libraryFiles");
        if (files) for (int i = 0; i < files->topLevelItemCount(); ++i)
            ids << files->topLevelItem(i)->data(0, Qt::UserRole).toString();
        return ids;
    };
    LibraryWorkspace local("contracts");
    const auto expected = visibleIds(local);
    QCOMPARE(expected.size(), 1358);

    // Match the post-login replacements by document ID, not by a translated category name.
    LibraryCatalog bundled;
    QVERIFY(bundled.Load());
    QFile definitions(":/contracts/templates.json");
    QVERIFY(definitions.open(QIODevice::ReadOnly));
    QMap<QString,QJsonObject> forms;
    for (const auto& value : QJsonDocument::fromJson(definitions.readAll()).array())
        forms.insert(value.toObject().value("sha256").toString(), value.toObject());
    auto& snapshot = ContentCatalog::Current();
    snapshot.directory = cache.path();
    for (const auto& file : bundled.Entries()) {
        if (!file.path.startsWith("templates/") || !file.path.endsWith(".docx")) continue;
        QFile source(bundled.FilePath(file.path));
        QVERIFY(source.open(QIODevice::ReadOnly));
        const auto bytes = source.readAll();
        const QString hash = QString::fromLatin1(QCryptographicHash::hash(bytes, QCryptographicHash::Sha256).toHex());
        if (!forms.contains(hash)) continue;
        const auto form = forms.value(hash);
        const QString key = "template-" + form.value("id").toString();
        const QJsonObject catalog{{"replacesId",file.id},{"group",QStringLiteral("原版模板")},
            {"category",QStringLiteral("原版合同与报表模板")},{"fields",form.value("fields")},
            {"scenarios",QJsonArray::fromStringList(file.scenarios)}};
        const QJsonObject item{{"kind","contract"},{"state","published"},{"sha256",hash},
            {"title",file.title},{"bytes",bytes.size()},{"catalog",catalog}};
        QVERIFY(ContentCatalog::SavePayload(snapshot.directory, item, bytes));
        snapshot.entries.insert(key, item);
    }
    QCOMPARE(snapshot.entries.size(), 9);
    LibraryWorkspace synced("contracts", nullptr, true);
    synced.resize(1120, 800);
    synced.show();
    QTest::qWait(50);
    if (qEnvironmentVariableIntValue("SYY_CAPTURE"))
        QVERIFY(synced.grab().save("contract-download.png"));
    QCOMPARE(synced.VisibleEntryCount(), expected.size());
    QCOMPARE(visibleIds(synced), expected);
    auto categories = synced.findChild<QTreeWidget*>("libraryCategories");
    auto search = synced.findChild<QLineEdit*>("librarySearch");
    QVERIFY(categories && search);
    QVERIFY(categories->findItems(QStringLiteral("原版"), Qt::MatchContains | Qt::MatchRecursive).isEmpty());
    search->setText(QStringLiteral("原版合同与报表模板"));
    QCOMPARE(synced.VisibleEntryCount(), 0);
    search->clear();
    QCOMPARE(visibleIds(synced), expected);

    // Keep the synced payload, bindings and filled output available to the business flows.
    LibraryCatalog active;
    QVERIFY(active.Load());
    for (auto it = snapshot.entries.cbegin(); it != snapshot.entries.cend(); ++it) {
        const auto entry = active.Find("published-" + it.key());
        QVERIFY(entry && active.IsAvailable(*entry));
        QVERIFY(!entry->scenarios.isEmpty());
        for (const auto& scenario : entry->scenarios) {
            bool found = false;
            for (const auto& link : active.Related(scenario)) if (link.id == entry->id) found = true;
            QVERIFY(found);
        }
        ContractTemplate document;
        QString error;
        QVERIFY(document.Load(active.FilePath(entry->path), error));
        QMap<QString,QString> values;
        for (const auto& field : document.Fields()) values.insert(field.id, QStringLiteral("示例"));
        QByteArray output;
        QStringList text;
        QVERIFY(document.Fill(values, output, text, error));
        QVERIFY(output.startsWith("PK") && text.join("").contains(QStringLiteral("示例")));
    }
    // An unrelated, newly published download remains visible, even if it also uses @content/.
    QJsonObject other = snapshot.entries.first();
    other.insert("catalog", QJsonObject{{"group","public"},{"category","examples"}});
    snapshot.entries.insert("public-example", other);
    LibraryWorkspace extended("contracts");
    const auto extra = visibleIds(extended);
    QCOMPARE(extra.size(), expected.size() + 1);
    QVERIFY(extra.contains("published-public-example"));
}

void LibraryTest::browseSearchAndOpen()
{
    const bool captureImages = !qEnvironmentVariableIntValue("SYY_SKIP_CAPTURE");
    if (captureImages) QDir().mkpath("capture");
    LibraryWorkspace contracts("contracts"); contracts.resize(1112, 860); contracts.show(); QTest::qWait(150);
    QCOMPARE(contracts.VisibleEntryCount(), 1358);
    QListWidget* grid = contracts.findChild<QListWidget*>("libraryContractGrid"); QVERIFY(grid);
    QCOMPARE(grid->count(), 10);
    const QString firstId = grid->item(0)->data(Qt::UserRole).toString();
    QPushButton* next = contracts.findChild<QPushButton*>("libraryNextPage"); QVERIFY(next && next->isEnabled());
    next->click(); QCOMPARE(grid->count(), 10);
    QVERIFY(grid->item(0)->data(Qt::UserRole).toString() != firstId);
    QPushButton* previous = contracts.findChild<QPushButton*>("libraryPreviousPage"); QVERIFY(previous);
    previous->click(); QCOMPARE(grid->item(0)->data(Qt::UserRole).toString(), firstId);
    if (captureImages) QVERIFY(contracts.grab().save("capture/contracts-1360.png"));
    contracts.ShowCategory(QStringLiteral("【合同协议】借款协议")); QVERIFY(contracts.VisibleEntryCount() >= 15);
    QLineEdit* search = contracts.findChild<QLineEdit*>("librarySearch"); QVERIFY(search);
    search->setText(QStringLiteral("公司向个人借款")); QCOMPARE(contracts.VisibleEntryCount(), 1); QCOMPARE(grid->count(), 1);
    QTreeWidget* files = contracts.findChild<QTreeWidget*>("libraryFiles"); QVERIFY(files);
    files->setCurrentItem(files->topLevelItem(0));
    QCOMPARE(contracts.findChild<QPushButton*>("primaryButton")->text(), QStringLiteral("系统程序预览"));
    bool saveFound = false;
    for (QPushButton* button : contracts.findChildren<QPushButton*>())
        if (button->text() == QStringLiteral("下载工作副本…")) saveFound = button->isEnabled();
    QVERIFY(saveFound);
    OpenRecorder recorder; QDesktopServices::setUrlHandler("file", &recorder, "Capture");
    contracts.findChild<QPushButton*>("primaryButton")->click();
    QVERIFY(recorder.opened.isLocalFile()); QVERIFY(recorder.opened.toLocalFile().endsWith(QStringLiteral("公司向个人借款合同.docx")));
    QDesktopServices::unsetUrlHandler("file");
    contracts.resize(872, 720); QTest::qWait(120); if (captureImages) QVERIFY(contracts.grab().save("capture/contracts-loan-1120.png"));
    search->setText(QStringLiteral("不存在的资料关键词")); QCOMPARE(contracts.VisibleEntryCount(), 0); QCOMPARE(grid->count(), 0);
    QTest::qWait(100);
    QVERIFY(!contracts.findChild<QPushButton*>("primaryButton")->isEnabled());
    if (captureImages) QVERIFY(contracts.grab().save("capture/contracts-empty-1120.png"));
    search->setText(QStringLiteral("合同与报表模板")); QCOMPARE(contracts.VisibleEntryCount(), 0);
    auto categoriesTree = contracts.findChild<QTreeWidget*>("libraryCategories");
    QVERIFY(categoriesTree);
    for (const auto& group : {QStringLiteral("补充资料"), QStringLiteral("内置模板")})
        QVERIFY(categoriesTree->findItems(group, Qt::MatchContains | Qt::MatchRecursive).isEmpty());
    contracts.ShowCategory(QStringLiteral("【资料其他】相关资料")); QCOMPARE(contracts.VisibleEntryCount(), 102);
    QCOMPARE(grid->count(), 10);
    QTest::qWait(100);
    if (captureImages) QVERIFY(contracts.grab().save("capture/other-materials-1120.png"));

    LibraryWorkspace articles("articles"); articles.resize(872, 720); articles.show(); QTest::qWait(120);
    QCOMPARE(articles.VisibleEntryCount(), 149);
    QTreeWidget* articleFiles = articles.findChild<QTreeWidget*>("libraryFiles"); QVERIFY(articleFiles);
    articleFiles->setCurrentItem(articleFiles->topLevelItem(0));
    QTest::qWait(100);
    QLabel* pdfPage = articles.findChild<QLabel*>("libraryPdfPage"); QVERIFY(pdfPage);
    QVERIFY2(pdfPage->pixmap() && !pdfPage->pixmap()->isNull(), "Bundled PDFium did not render the actual article PDF");
    QPushButton* nextPdf = articles.findChild<QPushButton*>("libraryPdfNext"); QVERIFY(nextPdf);
    if (nextPdf->isEnabled()) {
        const QImage firstPage = pdfPage->pixmap()->toImage();
        nextPdf->click();
        QVERIFY(pdfPage->pixmap() && !pdfPage->pixmap()->isNull());
        QVERIFY(pdfPage->pixmap()->toImage() != firstPage);
    }
    QVERIFY(articleFiles->isHidden());
    LibraryCatalog catalog; QVERIFY(catalog.Load()); const LibraryEntry* first = catalog.Find(articleFiles->topLevelItem(0)->data(0,Qt::UserRole).toString()); QVERIFY(first);
    QCOMPARE(articles.findChild<QPushButton*>("primaryButton")->isEnabled(), first->status == "ready");
    QLabel* note = articles.findChild<QLabel*>("libraryNote"); QVERIFY(note);
    QVERIFY(note->text().contains(first->note));
    QVERIFY(note->height() >= note->heightForWidth(note->width()));
    QCOMPARE(articleFiles->columnWidth(1), 72);
    QTreeWidget* categories = articles.findChild<QTreeWidget*>("libraryCategories"); QVERIFY(categories);
    QTreeWidgetItemIterator item(categories);
    while (*item && (*item)->data(0, Qt::UserRole).toString() != "article") ++item;
    QVERIFY(*item);
    categories->setCurrentItem(*item);
    QCOMPARE(articles.VisibleEntryCount(), 1);
    QVERIFY(pdfPage->pixmap() && !pdfPage->pixmap()->isNull());
    if (captureImages) QVERIFY(articles.grab().save("capture/articles-1120.png"));
}

int main(int argc, char** argv)
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication app(argc, argv); app.setStyle("Fusion"); app.setFont(QFont(QStringLiteral("Microsoft YaHei UI"), 10));
    QFile style(":/styles/styles.qss"); if (style.open(QIODevice::ReadOnly)) app.setStyleSheet(QString::fromUtf8(style.readAll()));
    LibraryTest test; return QTest::qExec(&test, argc, argv);
}
#include "library-test.moc"
