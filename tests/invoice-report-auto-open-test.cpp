#include "analysisworkspace.h"
#include "fileslotwidget.h"
#include "inlinepreviewwidget.h"
#include "workauthorization.h"
#include <QtTest>
#include <QDesktopServices>
#include <QFile>
#include <QLabel>
#include <QPushButton>
#include <QStackedWidget>
#include <QTemporaryDir>

class InvoiceReportAutoOpenTest : public QObject
{
    Q_OBJECT
    QList<QUrl> opened;
    AnalysisModuleDefinition Definition() const {
        return AnalysisModuleDefinition("purchase-sales-invoices", QStringLiteral("票据处理"), QString(),
            {FileRequirement("purchase", "purchase", QString(), {"xlsx"}),
             FileRequirement("sales", "sales", QString(), {"xlsx"})});
    }
    quint64 Generate(AnalysisWorkspace& workspace) {
        QSignalSpy requests(&workspace, &AnalysisWorkspace::GenerationRequested);
        workspace.SetPreviewReadyState({"purchase.xlsx", "sales.xlsx"});
        workspace.findChild<QPushButton*>("primaryButton")->click();
        return requests.isEmpty() ? 0 : requests.last().at(1).toULongLong();
    }
public slots:
    void Capture(const QUrl& url) { opened.append(url); }
private slots:
    void init() { opened.clear(); QDesktopServices::setUrlHandler("file", this, "Capture"); }
    void cleanup() { QDesktopServices::unsetUrlHandler("file"); }
    void validHtmlOpensOnce_data() {
        QTest::addColumn<bool>("directoryResult");
        QTest::newRow("report-directory") << true;
        QTest::newRow("direct-html") << false;
    }
    void validHtmlOpensOnce() {
        QFETCH(bool, directoryResult);
        QTemporaryDir output(QDir::tempPath() + QStringLiteral("/匿名 报告-XXXXXX"));
        QVERIFY(output.isValid());
        QFile html(output.filePath(QStringLiteral("发票分析报告.html")));
        QVERIFY(html.open(QIODevice::WriteOnly));
        const QByteArray bytes("<html><body><h1>Invoice</h1><script>var amount=321.09;</script></body></html>");
        QCOMPARE(html.write(bytes), qint64(bytes.size())); html.close();
        AnalysisWorkspace workspace(Definition());
        const quint64 request = Generate(workspace); QVERIFY(request);
        const QString result = directoryResult ? output.path() : html.fileName();
        workspace.SetReportReady(request + 1, result);
        QVERIFY(opened.isEmpty());
        workspace.SetReportReady(request, result);
        QCOMPARE(opened.size(), 1);
        QCOMPARE(opened.first(), QUrl::fromLocalFile(html.fileName()));
        QVERIFY(!workspace.findChild<QPushButton*>("invoiceViewReport"));
        QVERIFY(workspace.findChild<InlinePreviewWidget*>()->isHidden());
        QCOMPARE(workspace.findChild<QStackedWidget*>("analysisPages")->currentIndex(), 0);
        QVERIFY(!QApplication::activeModalWidget());
        workspace.SetReportReady(request, result);
        QCOMPARE(opened.size(), 1);
        QVERIFY(html.open(QIODevice::ReadOnly)); QCOMPARE(html.readAll(), bytes);
    }
    void invalidOutputDoesNotOpen_data() {
        QTest::addColumn<QString>("name");
        QTest::addColumn<QByteArray>("content");
        QTest::newRow("missing") << QString("missing.html") << QByteArray();
        QTest::newRow("empty") << QString("empty.html") << QByteArray("");
        QTest::newRow("whitespace") << QString("whitespace.html") << QByteArray(" \n\t");
        QTest::newRow("wrong-format") << QString("report.pptx") << QByteArray("not html");
    }
    void invalidOutputDoesNotOpen() {
        QFETCH(QString, name); QFETCH(QByteArray, content);
        QTemporaryDir output; QVERIFY(output.isValid());
        if (name != "missing.html") {
            QFile file(output.filePath(name)); QVERIFY(file.open(QIODevice::WriteOnly));
            file.write(content);
        }
        AnalysisWorkspace workspace(Definition());
        const quint64 request = Generate(workspace); QVERIFY(request);
        workspace.SetReportReady(request, output.filePath(name));
        QVERIFY(opened.isEmpty());
        auto* upload = workspace.findChild<QStackedWidget*>("analysisPages")->widget(0);
        QCOMPARE(upload->findChild<QLabel*>("statusTitle")->text(), QStringLiteral("报告文件不可用"));
        QVERIFY(workspace.findChild<QPushButton*>("primaryButton")->isEnabled());
    }
    void invalidatedAndFailedRequestsDoNotOpen() {
        QTemporaryDir output; QVERIFY(output.isValid());
        QFile html(output.filePath(QStringLiteral("发票分析报告.html")));
        QVERIFY(html.open(QIODevice::WriteOnly)); html.write("<html>Invoice</html>"); html.close();
        AnalysisWorkspace workspace(Definition());
        quint64 request = Generate(workspace); QVERIFY(request);
        workspace.findChild<FileSlotWidget*>()->SetFilePath("different.xlsx");
        workspace.SetReportReady(request, output.path());
        QVERIFY(opened.isEmpty());
        request = Generate(workspace); QVERIFY(request);
        workspace.SetModuleError(request, QStringLiteral("合成生成失败"));
        workspace.SetReportReady(request, output.path());
        QVERIFY(opened.isEmpty());
    }
    void revokedAuthorizationDoesNotOpen() {
        QTemporaryDir output; QVERIFY(output.isValid());
        QFile html(output.filePath(QStringLiteral("发票分析报告.html")));
        QVERIFY(html.open(QIODevice::WriteOnly)); html.write("<html>Invoice</html>"); html.close();
        WorkAuthorization authorization;
        authorization.Grant({"purchase-sales-invoices"}, 60000);
        AnalysisWorkspace workspace(Definition());
        workspace.SetAuthorization(&authorization);
        const quint64 request = Generate(workspace); QVERIFY(request);
        authorization.Deny();
        workspace.SetReportReady(request, output.path());
        QVERIFY(opened.isEmpty());
        authorization.Grant({"purchase-sales-invoices"}, 60000);
        workspace.SetReportReady(request, output.path());
        QVERIFY(opened.isEmpty()); // A rejected completion cannot be revived.
    }
    void unavailableBrowserKeepsReportAndShowsPath() {
        QCOMPARE(QApplication::platformName(), QString("offscreen"));
        QDesktopServices::unsetUrlHandler("file"); // Offscreen has no desktop URL service.
        QTemporaryDir output; QVERIFY(output.isValid());
        QFile html(output.filePath(QStringLiteral("发票分析报告.html")));
        QVERIFY(html.open(QIODevice::WriteOnly)); html.write("<html>Invoice</html>"); html.close();
        AnalysisWorkspace workspace(Definition());
        const quint64 request = Generate(workspace); QVERIFY(request);
        workspace.SetReportReady(request, output.path());
        auto* upload = workspace.findChild<QStackedWidget*>("analysisPages")->widget(0);
        QCOMPARE(upload->findChild<QLabel*>("statusTitle")->text(), QStringLiteral("报告已生成，未能打开浏览器"));
        QVERIFY(upload->findChild<QLabel*>("statusDetail")->text().contains(html.fileName()));
        QVERIFY(QFileInfo(html).isFile());
        QVERIFY(workspace.findChild<QPushButton*>("primaryButton")->isEnabled());
    }
};
int main(int argc, char** argv)
{
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    InvoiceReportAutoOpenTest test;
    return QTest::qExec(&test, argc, argv);
}
#include "invoice-report-auto-open-test.moc"
