#include "inlinepreviewwidget.h"
#include "analysisworkspace.h"
#include "analysisresultwidget.h"
#include "fileslotwidget.h"
#include <QApplication>
#include <QDesktopServices>
#include <QFile>
#include <QImage>
#include <QLabel>
#include <QPushButton>
#include <QSettings>
#include <QSignalSpy>
#include <QStackedWidget>
#include <QTemporaryDir>
#include <QTextBrowser>
#include <QToolButton>
#include <QTest>

class PreviewTests : public QObject
{
    Q_OBJECT
    QList<QUrl> opened;
public slots:
    void Capture(const QUrl& url) { opened.append(url); }
private slots:
    void init() { opened.clear(); QDesktopServices::setUrlHandler("file", this, "Capture"); }
    void cleanup() { QDesktopServices::unsetUrlHandler("file"); }
    void documentAndAnimation();
    void invoiceLifecycle();
};

void PreviewTests::documentAndAnimation()
{
    QTemporaryDir temp;
    QVERIFY(temp.isValid());
    QImage picture(32, 24, QImage::Format_RGB32);
    picture.fill(Qt::green);
    QVERIFY(picture.save(temp.path() + "/figure.png"));
    const QString path = temp.path() + QStringLiteral("/中文 报告.html");
    const QByteArray original = QStringLiteral(
        "<html><head><style>body { background: black; color: white; }</style>"
        "<script>unrenderedScript = 123;</script></head><body style='color: white'>"
        "<h1>合成企业 &amp; 期间</h1><table border='1'><tr><td>金额</td><td>-123.45</td></tr></table>"
        "<div class=\"chart-container\" id=\"chart_1\"></div><canvas>canvas fallback</canvas>"
        "<img src='figure.png'><p>原始正文</p></body></html>").toUtf8();
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    QCOMPARE(file.write(original), qint64(original.size()));
    file.close();
    InlinePreviewWidget preview;
    QVERIFY(preview.isHidden());
    preview.resize(740, 520);
    QString error;
    QVERIFY(preview.LoadReport(path, error));
    QVERIFY(error.isEmpty());
    QVERIFY(preview.IsExpanded());
    QTest::qWait(250);
    QTextBrowser* browser = preview.findChild<QTextBrowser*>("inlinePreviewBrowser");
    QVERIFY(browser->toPlainText().contains(QStringLiteral("合成企业 & 期间")));
    QVERIFY(browser->toPlainText().contains("-123.45"));
    QCOMPARE(browser->toPlainText().count(QStringLiteral("图表：请在浏览器中查看")), 2);
    QVERIFY(!browser->toPlainText().contains("unrenderedScript"));
    QVERIFY(!preview.PreviewHtml().contains("color: white"));
    const QVariant image = browser->document()->resource(QTextDocument::ImageResource, QUrl("figure.png"));
    QVERIFY(!qvariant_cast<QImage>(image).isNull() || !qvariant_cast<QPixmap>(image).isNull());
    QVERIFY(browser->height() >= 300 && browser->height() <= 500);
    QSignalSpy full(&preview, &InlinePreviewWidget::FullViewRequested);
    QSignalSpy open(&preview, &InlinePreviewWidget::OpenRequested);
    preview.findChild<QPushButton*>("inlinePreviewFullView")->click();
    preview.findChild<QPushButton*>("inlinePreviewOpen")->click();
    QCOMPARE(full.count(), 1);
    QCOMPARE(open.count(), 1);
    QToolButton* toggle = preview.findChild<QToolButton*>("inlinePreviewToggle");
    toggle->click();
    QTest::qWait(250);
    QVERIFY(!preview.IsExpanded());
    QVERIFY(preview.findChild<QWidget*>("inlinePreviewBody")->isHidden());
    QVERIFY(preview.minimumSizeHint().height() <= 75);
    toggle->click();
    QTest::qWait(60);
    toggle->click();
    QTest::qWait(60);
    toggle->click();
    QTest::qWait(250);
    QVERIFY(preview.IsExpanded() && !browser->isHidden());
    QCOMPARE(preview.ReportPath(), path);
    QVERIFY(file.open(QIODevice::ReadOnly));
    QCOMPARE(file.readAll(), original);
    file.close();
    QVERIFY(!preview.LoadReport(temp.path() + "/missing.html", error));
    QVERIFY(!error.isEmpty() && preview.isHidden() && browser->toPlainText().isEmpty());
    QVERIFY(file.open(QIODevice::WriteOnly | QIODevice::Truncate));
    file.close();
    QVERIFY(!preview.LoadReport(path, error));
    QVERIFY(preview.ReportPath().isEmpty());
}

void PreviewTests::invoiceLifecycle()
{
    QTemporaryDir temp;
    QVERIFY(temp.isValid());
    QList<FileRequirement> files;
    files << FileRequirement("purchase", QStringLiteral("合成进项"), QString(), QStringList() << "xlsx")
          << FileRequirement("sales", QStringLiteral("合成销项"), QString(), QStringList() << "xlsx");
    AnalysisWorkspace workspace(AnalysisModuleDefinition("purchase-sales-invoices", QStringLiteral("票据分析"), QString(), files));
    connect(&workspace, &AnalysisWorkspace::ValidationRequested, &workspace,
            [&](const QString&, quint64 id, const QStringList&, const AnalysisParameters&) { workspace.SetValidationResult(id, true, "valid"); });
    quint64 request = 0;
    connect(&workspace, &AnalysisWorkspace::GenerationRequested, &workspace,
            [&](const QString&, quint64 id, const QStringList&, const AnalysisParameters&) { request = id; });
    QSignalSpy reviews(&workspace, &AnalysisWorkspace::ReviewRequested);
    workspace.SetPreviewReadyState(QStringList() << "synthetic-purchase.xlsx" << "synthetic-sales.xlsx");
    workspace.findChild<QPushButton*>("primaryButton")->click();
    QVERIFY(request != 0);
    QCOMPARE(reviews.count(), 0);
    QFile file(temp.path() + QStringLiteral("/发票分析报告.html"));
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write("<h1>Invoice</h1><table><tr><td>321.09</td></tr></table>");
    file.close();
    InlinePreviewWidget* preview = workspace.findChild<InlinePreviewWidget*>();
    QStackedWidget* pages = workspace.findChild<QStackedWidget*>("analysisPages");
    workspace.SetReportReady(request + 1, temp.path());
    QVERIFY(preview->isHidden());
    workspace.SetReportReady(request, temp.path());
    QCOMPARE(opened.size(), 1);
    QCOMPARE(opened.first(), QUrl::fromLocalFile(file.fileName()));
    QVERIFY(preview->isHidden());
    QCOMPARE(pages->currentIndex(), 0);
    QVERIFY(!workspace.findChild<QPushButton*>("invoiceViewReport"));
    QVERIFY(file.open(QIODevice::ReadOnly));
    QVERIFY(file.readAll().contains("321.09"));
    file.close();
    workspace.findChild<FileSlotWidget*>()->SetFilePath("another-company.xlsx");
    QVERIFY(preview->isHidden() && preview->ReportPath().isEmpty());
    QCOMPARE(workspace.SelectedParameters().industry, QString("manufacturing"));
    workspace.SetReportReady(request, temp.path());
    QCOMPARE(opened.size(), 1);
}

int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    QTemporaryDir settings;
    app.setOrganizationName("CaishuiTests");
    app.setApplicationName("InlinePreview");
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::IniFormat, QSettings::UserScope, settings.path());
    QFile style(":/styles/styles.qss");
    if (!style.open(QIODevice::ReadOnly)) return 2;
    app.setStyleSheet(QString::fromUtf8(style.readAll()));
    PreviewTests tests;
    return QTest::qExec(&tests, argc, argv);
}
#include "inline-preview-test.moc"
