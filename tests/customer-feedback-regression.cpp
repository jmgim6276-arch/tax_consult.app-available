// Issues #10 / #13: exercise customer failures through the real release objects.
#include "app/legacypresentationrenderer.h"
#include "app/historicalfinancialrenderer.h"
#include "app/equityreportsection.h"
#include "app/legacyfinancialanalysisengine.h"
#include "app/businessworkbookreader.h"
#include "app/calamineprocessworkbookreader.h"
#include "parsecwtj.h"
#include "swtjzb.h"
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QTemporaryDir>
#include <QTextCodec>
#include <QTextStream>

namespace {
int failures = 0;
void Check(bool ok, const QString& name, const QString& detail = QString()) {
    QTextStream(stdout) << (ok ? "PASS " : "FAIL ") << name << " " << detail << endl;
    if (!ok) ++failures;
}
void Write(const QString& path, const QByteArray& data) {
    QDir().mkpath(QFileInfo(path).absolutePath());
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly) || file.write(data) != data.size()) qFatal("fixture write failed");
}
void Configuration() {
    QTemporaryDir fixture(QDir::tempPath() + QStringLiteral("/财税 配置-XXXXXX"));
    const QString dir = fixture.path();
    Write(dir + "/runtime/python/python.exe", "preflight stub only");
    QDir().mkpath(dir + "/templates/ppt");
    const QString ini = dir + "/legacy-ppt.ini";
    qputenv("SYY_LEGACY_PPT_CONFIG", ini.toLocal8Bit());
    LegacyPresentationOptions options; bool enabled = false; QString error;
    Write(ini, ("[runtime]\npythonPath=" + dir + "/runtime/python/python.exe\ntemplateDirectory="
          + dir + "/templates/ppt\n[themes]\nfinancial=color\ntax=color\n").toUtf8());
    Check(LegacyPresentationRenderer::ReadConfiguration(options, enabled, error), "UTF-8 absolute config", error);
    Write(ini, "[runtime]\npythonPath=runtime/python/python.exe\ntemplateDirectory=templates/ppt\n[themes]\nfinancial=color\ntax=color\n");
    error.clear();
    Check(LegacyPresentationRenderer::ReadConfiguration(options, enabled, error)
          && QFileInfo(options.pythonPath).absoluteFilePath() == dir + "/runtime/python/python.exe",
          "relative config in Chinese directory, independent working directory", error);
    Write(ini, "[runtime]\npythonPath=missing.exe\ntemplateDirectory=templates/ppt\n");
    error.clear();
    Check(!LegacyPresentationRenderer::ReadConfiguration(options, enabled, error) && !error.isEmpty(), "missing runtime rejected");
    Write(ini, ("[runtime]\npythonPath=" + dir + "/runtime/python/python.exe\ntemplateDirectory="
          + dir + "/templates/ppt\n[themes]\nfinancial=unknown\ntax=color\n").toUtf8());
    error.clear();
    Check(!LegacyPresentationRenderer::ReadConfiguration(options, enabled, error), "invalid explicit theme rejected");
    qunsetenv("SYY_LEGACY_PPT_CONFIG");
    // Exercise the default configuration path in an isolated copy of this test.
    const QString child = dir + "/config-test.exe";
    Check(QFile::copy(QCoreApplication::applicationFilePath(), child), "isolated configuration executable");
    Write(ini, QTextCodec::codecForName("GBK")->fromUnicode(
          "[runtime]\npythonPath=" + dir + "/runtime/python/python.exe\ntemplateDirectory=" + dir + "/templates/ppt\n"));
    QProcess process; process.start(child, QStringList() << "config-local");
    const bool finished = process.waitForFinished(20000);
    if (!finished) { process.kill(); process.waitForFinished(); }
    Check(finished && process.exitCode() == 0, "legacy GBK default config repaired from bundled paths",
          QString::fromUtf8(process.readAllStandardOutput()));
}
}

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    const QStringList args = app.arguments();
    if (args.size() < 2) return 64;
    if (args[1] == "config-local") {
        LegacyPresentationOptions options; bool enabled = false; QString error;
        const QString base = QCoreApplication::applicationDirPath();
        Check(LegacyPresentationRenderer::ReadConfiguration(options, enabled, error)
              && options.pythonPath == base + "/runtime/python/python.exe"
              && options.templateDirectory == base + "/templates/ppt", "bundled default paths", error);
        return failures ? 1 : 0;
    }
    if (args[1] == "config") { Configuration(); return failures ? 1 : 0; }
    // <mode> <synthetic workbook> <excel worker> <output> [python] [templates]
    if (args.size() < 5) return 64;
    const QString output = args[4]; QDir().mkpath(output);
    qputenv("SYY_EXCEL_PARSER_PATH", args[3].toLocal8Bit());
    BusinessWorkbookReader reader; std::vector<CWBB> reports;
    std::vector<QString> paths(1, args[2]); QString error;
    if (!ParseCWTJ::ParseSelectFiles(paths, reports, error, reader) || reports.size() != 1) {
        Check(false, "synthetic input", error); return 2;
    }
    const CWBB original = reports.front();
    const QStringList cases = QStringList() << "normal" << "summary-only" << "zero" << "alias" << "negative" << "absent";
    for (const QString& scenario : cases) {
        if (args.size() >= 8 && args[7] != "all" && args[7] != scenario) continue;
        CWBB report = original;
        if (scenario == "absent") {
            for (auto it = report.zcfzb.vecItem.begin(); it != report.zcfzb.vecItem.end();) {
                if (it->strName.contains(QStringLiteral("所有者权益"))) it = report.zcfzb.vecItem.erase(it);
                else ++it;
            }
        }
        for (ZCFZB_Item& group : report.zcfzb.vecItem) {
            if (!group.strName.contains(QStringLiteral("所有者权益")) || group.strName.contains(QStringLiteral("负债"))) continue;
            if (scenario == "summary-only") group.vecSubItem.clear();
            if (scenario == "zero") {
                group.dqc = group.dqm = 0;
                for (ZCFZB_Item& item : group.vecSubItem) item.dqc = item.dqm = 0;
            }
            if (scenario == "alias") group.strName.replace(QStringLiteral("所有者权益"), QStringLiteral("股东权益"));
            if (scenario == "negative") {
                group.dqc = group.dqm = 0;
                for (ZCFZB_Item& item : group.vecSubItem) { item.dqc = -qAbs(item.dqc); item.dqm = -qAbs(item.dqm); group.dqc += item.dqc; group.dqm += item.dqm; }
            }
        }
        CWZT_RESULT financial; SWFX_RESULT tax; error.clear();
        if (scenario == "summary-only") {
            ZCFZB_New wan = report.zcfzb;
            wan.strDW = QStringLiteral("万元");
            for (ZCFZB_Item& group : wan.vecItem) { group.dqc /= 10000.0; group.dqm /= 10000.0; }
            Check(EquityReportSection::Summary(wan) == EquityReportSection::Summary(report.zcfzb), "yuan and wan-yuan totals agree");
        }
        if (!LegacyFinancialAnalysisEngine::Analyze(report, ehy_ZZY, financial, error)) {
            Check(false, scenario + " analysis", error); continue;
        }
        SWTJ_ZB rules; rules.GetZHFXZB(report, tax, ehy_ZZY, eqylx_ybnsr, eqysx_xwqy, edq_sq);
        if (args[1] == "html") {
            QString html;
            const bool ok = HistoricalFinancialRenderer::Build(report, financial, ehy_ZZY, etheme_official, html, error);
            Check(ok, scenario + " full HTML", error);
            if (ok) {
                const bool needsNote = scenario == "summary-only" || scenario == "zero" || scenario == "absent";
                Check(html.contains(QStringLiteral("权益明细说明")) == needsNote, scenario + " missing-data note");
                if (scenario == "summary-only") Check(html.contains(QStringLiteral("期末 50")), "recognized equity total retained");
                if (scenario == "absent") Check(!html.contains(QStringLiteral("已识别的权益合计")), "absent total is not invented");
                Check(!html.contains("{grid_syzqy_html}") && html.contains(QStringLiteral("利润")), scenario + " complete template");
                Write(output + "/" + scenario + ".html", html.toUtf8());
            }
        } else if (args[1] == "ppt" && args.size() >= 7) {
            LegacyPresentationOptions options; options.pythonPath = args[5]; options.templateDirectory = args[6];
            options.financialTheme = etheme_ppt_commercial; options.taxTheme = etheme_ppt_commercial;
            if (args.size() >= 9) {
                const QStringList themes = QStringList() << "commercial" << "dark" << "red" << "green" << "white" << "color";
                const int index = themes.indexOf(args[8]); if (index < 0) return 64;
                options.financialTheme = static_cast<ENUM_Report_Theme>(etheme_ppt_commercial + index);
            }
            const bool ok = LegacyPresentationRenderer::Render(report, financial, tax, ehy_ZZY, eqylx_ybnsr, eqysx_xwqy,
                      edq_sq, options, output + "/" + scenario + ".pptx", QString(), error);
            Check(ok, scenario + " full PPTX", error);
        } else return 64;
    }
    if (args[1] == "html") Check(HistoricalFinancialRenderer::WriteAssets(output, error), "offline HTML assets", error);
    return failures ? 1 : 0;
}
