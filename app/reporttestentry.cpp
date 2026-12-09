#include "pdfhelperpaths.h"
#include "reporttestentry.h"
#include "mainwindow.h"
#include "analysisworkspace.h"
#include "analysisresultwidget.h"
#include "businessanalysiscontroller.h"
#include "legacybusinessanalysisadapter.h"
#include "fileslotwidget.h"
#include <QApplication>
#include <QComboBox>
#include <QCryptographicHash>
#include <QDesktopServices>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QSaveFile>
#include <QStackedWidget>
#include <QThread>
#include <QTimer>
#include <QUrl>
#include <functional>

// Only compiled into CONFIG+=report_test_entry, never the normal product.
class ReportTestUrls : public QObject
{
    Q_OBJECT
public:
    QList<QUrl> opened;
public slots:
    void Capture(const QUrl& url) { opened.append(url); }
};

namespace {
bool Wait(QApplication& app, const std::function<bool()>& ready)
{
    QElapsedTimer timer; timer.start();
    while (!ready() && timer.elapsed() < 120000) {
        app.processEvents(QEventLoop::AllEvents, 50);
        QThread::msleep(10);
    }
    return ready();
}

int Verify(QApplication& app, MainWindow& window, const QString& workbook,
           const QString& evidence, const QString& outputRoot)
{
    QJsonObject result{{"status", "failed"}, {"singleReportWorkspace", false}};
    QJsonArray outputs;
    const auto save = [&](const QString& message, int code) {
        result["message"] = message; result["exports"] = outputs;
        QSaveFile file(evidence);
        if (!file.open(QIODevice::WriteOnly)) return 65;
        file.write(QJsonDocument(result).toJson());
        return file.commit() ? code : 65;
    };
    const auto workspaces = window.findChildren<AnalysisWorkspace*>();
    if (workspaces.size() != 1 || workspaces[0]->ModuleId() != "financial-statements"
            || !window.findChild<QWidget*>("sidebar")->isHidden()
            || window.findChild<QListWidget*>("moduleList")->count() != 1)
        return save("Unexpected module or navigation in report-only entry", 1);
    result["singleReportWorkspace"] = true;
    AnalysisWorkspace* workspace = workspaces[0];
    QPushButton* analyze = workspace->findChild<QPushButton*>("primaryButton");
    AnalysisResultWidget* summary = workspace->findChild<AnalysisResultWidget*>();
    QStackedWidget* pages = workspace->findChild<QStackedWidget*>("analysisPages");
    FileSlotWidget* input = workspace->findChild<FileSlotWidget*>();
    if (!analyze || !summary || !pages || !input || !QFileInfo(workbook).isFile())
        return save("Missing controls or synthetic input workbook", 2);
    input->SetFilePath(workbook);
    if (!Wait(app, [&]{ return analyze->isEnabled(); }))
        return save("Workbook validation did not enable analysis", 3);
    // Let the existing dashboard amount animation settle before visual capture.
    bool settled = false;
    QTimer::singleShot(1600, &window, [&settled]{ settled = true; });
    Wait(app, [&]{ return settled; });
    window.grab().save(QFileInfo(evidence).dir().filePath("report-test-upload.png"));
    analyze->click();
    if (!Wait(app, [&]{ return pages->currentWidget() == summary; }))
        return save("Actual analysis did not reach report selection", 4);
    window.grab().save(QFileInfo(evidence).dir().filePath("report-test-summary.png"));
    ReportTestUrls urls;
    QDesktopServices::setUrlHandler("file", &urls, "Capture");
    QComboBox* format = summary->findChild<QComboBox*>("reportFormatSelect");
    for (int mode = 0; mode < 2; ++mode) {
        format->setCurrentIndex(mode);
        for (int type = 0; type < 2; ++type) {
            QPushButton* exportButton = summary->findChild<QPushButton*>(type ? "exportTaxReportButton" : "exportReportButton");
            if (!exportButton || !exportButton->isEnabled())
                return save("Selected report export is unavailable", 5);
            const int previous = urls.opened.size();
            exportButton->click();
            if (!Wait(app, [&]{ return urls.opened.size() > previous; }))
                return save("Report export did not open its actual output", 6);
            const QString path = urls.opened.last().toLocalFile();
            QFile file(path);
            const QString name = (type ? QStringLiteral("税务风险评估报告") : QStringLiteral("财务状况分析报告"))
                    + (mode ? QStringLiteral(".pptx") : QStringLiteral(".html"));
            if (QFileInfo(path).fileName() != name
                    || !QFileInfo(path).absoluteFilePath().startsWith(QDir(outputRoot).absolutePath()+"/", Qt::CaseInsensitive)
                    || !file.open(QIODevice::ReadOnly) || file.size() < 1024)
                return save("Incorrect report name, output ownership or empty output", 7);
            const QByteArray data = file.readAll();
            if (mode && !data.startsWith(QByteArray("PK\003\004", 4)))
                return save("PPTX is not a real OOXML package", 8);
            outputs.append(QJsonObject{{"name",name},{"path",path},{"bytes",data.size()},
                {"sha256",QString::fromLatin1(QCryptographicHash::hash(data,QCryptographicHash::Sha256).toHex())}});
        }
    }
    QDesktopServices::unsetUrlHandler("file");
    result["status"] = "passed";
    return save("PASS: isolated report UI, real workbook validation/analysis and four explicit exports", 0);
}
}

int RunReportTestEntry(QApplication& application)
{
    application.setApplicationName(QStringLiteral("财税报告临时测试"));
    const int flag = application.arguments().indexOf("--verify-report-test");
    if (flag >= 0 && application.arguments().size() != flag+3) return 64;
    const QDir program(QCoreApplication::applicationDirPath());
    // Bind this temporary test to the bundled engines, independent of developer env vars.
    qputenv("SYY_EXCEL_PARSER_PATH", program.filePath("excel-parser.exe").toLocal8Bit());
    qputenv("SYY_PDF_PARSER_PATH", PdfHelperPaths::Directory(program).filePath("pdf-parser.exe").toLocal8Bit());
    qputenv("SYY_LEGACY_PPT_CONFIG", program.filePath("legacy-ppt.ini").toLocal8Bit());
    const QString outputRoot = flag < 0
            ? QDir::cleanPath(program.absoluteFilePath(QStringLiteral("../报告输出")))
            : QFileInfo(application.arguments()[flag+2]).dir().absoluteFilePath(QStringLiteral("报告输出"));
    if (!QDir().mkpath(outputRoot)) {
        QMessageBox::warning(nullptr, QStringLiteral("报告输出目录"), QStringLiteral("无法创建报告输出目录，请将测试包放到可写文件夹后重试。"));
        return 1;
    }
    MainWindow window(nullptr, nullptr, true);
    BusinessAnalysisController controller(&window, new LegacyBusinessAnalysisAdapter(outputRoot));
    window.show();
    if (flag >= 0) {
        const QString input = QFileInfo(application.arguments()[flag+1]).absoluteFilePath();
        const QString evidence = QFileInfo(application.arguments()[flag+2]).absoluteFilePath();
        if (QFileInfo::exists(evidence)) return 66;
        QTimer::singleShot(0, &window, [&, input, evidence]{
            application.exit(Verify(application, window, input, evidence, outputRoot));
        });
    }
    return application.exec();
}

#include "reporttestentry.moc"
