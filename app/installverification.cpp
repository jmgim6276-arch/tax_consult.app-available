#include "installverification.h"
#include "legacybusinessanalysisadapter.h"
#include "legacypresentationrenderer.h"
#include "librarycatalog.h"
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>

int RunInstallVerification(const QStringList& arguments)
{
    const int flag = arguments.indexOf("--verify-install");
    if (flag < 0 || arguments.size() != flag + 3) return 64;
    const QString workbook = QFileInfo(arguments.at(flag + 1)).absoluteFilePath();
    const QString evidence = QFileInfo(arguments.at(flag + 2)).absoluteFilePath();
    if (!QFileInfo(workbook).isFile() || QFileInfo::exists(evidence)) return 65;
    QJsonObject result;
    QJsonArray reports;
    result["schemaVersion"] = 1;
    result["status"] = "running";
    const auto save = [&]() {
        QSaveFile file(evidence);
        const QByteArray data = QJsonDocument(result).toJson();
        return file.open(QIODevice::WriteOnly) && file.write(data) == data.size() && file.commit();
    };
    const auto fail = [&](const QString& step, const QString& message) {
        result["status"] = "failed"; result["step"] = step; result["message"] = message;
        save(); return 1;
    };
    if (!save()) return 66;
    const QString root = QDir(QCoreApplication::applicationDirPath()).canonicalPath() + "/";
    const auto inside = [&](const QString& path) {
        return QFileInfo(path).canonicalFilePath().startsWith(root, Qt::CaseInsensitive);
    };
    LegacyPresentationOptions ppt;
    bool enabled = false;
    QString error;
    if (!LegacyPresentationRenderer::ReadConfiguration(ppt, enabled, error) || !enabled
            || !inside(ppt.pythonPath) || !inside(ppt.templateDirectory))
        return fail("runtime", QStringLiteral("PPT 运行环境必须完整安装在本程序目录内"));
    result["bundledPptRuntime"] = true;
    LibraryCatalog library;
    if (!library.Load(&error) || !inside(library.Directory())) return fail("library", error);
    int articles = 0, contracts = 0;
    for (const LibraryEntry& entry : library.Entries()) {
        if (!library.IsAvailable(entry)) return fail("library", QStringLiteral("资料文件缺失"));
        if (entry.collection == "articles") ++articles;
        if (entry.collection == "contracts") ++contracts;
    }
    if (articles != 149 || contracts != 1506) return fail("library", QStringLiteral("资料数量不符合本版本清单"));
    result["articles"] = articles; result["contracts"] = contracts;
    save();
    LegacyBusinessAnalysisAdapter adapter;
    AnalysisParameters parameters;
    parameters.industry = "manufacturing"; parameters.taxpayerType = "general";
    parameters.enterpriseSize = "small-micro"; parameters.region = "urban";
    const QStringList files = QStringList() << workbook;
    const AnalysisValidationResult validation = adapter.Validate("financial-statements", files, parameters);
    if (!validation.passed) return fail("excel-validation", validation.message);
    const AnalysisReviewResult review = adapter.Review("financial-statements", files, parameters);
    if (!review.succeeded || review.summary.analysisId.isEmpty()) return fail("analysis", review.message);
    result["analysis"] = true;
    result["taxScore"] = review.summary.taxScore;
    save();
    const QStringList formats = QStringList() << "html" << "pptx";
    const QStringList types = QStringList() << "financial" << "tax";
    for (const QString& format : formats) {
        for (const QString& type : types) {
            result["step"] = type + "-" + format; save();
            AnalysisExportRequest request;
            request.analysisId = review.summary.analysisId;
            request.reportType = type; request.format = format;
            request.appearance.financialHtmlTheme = "official";
            request.appearance.taxHtmlTheme = "official";
            request.appearance.financialPptTheme = "color";
            request.appearance.taxPptTheme = "color";
            const AnalysisGenerationResult exported = adapter.Export("financial-statements", request);
            if (!exported.succeeded) return fail(type + "-" + format, exported.message);
            QFile output(exported.reportPath);
            if (!output.open(QIODevice::ReadOnly) || output.size() < 1024)
                return fail(type + "-" + format, QStringLiteral("报告不存在或为空"));
            if (format == "pptx" && output.read(4) != QByteArray("PK\003\004", 4))
                return fail(type + "-" + format, QStringLiteral("PPTX 不是有效压缩包"));
            QJsonObject report;
            report["type"] = type; report["format"] = format; report["path"] = exported.reportPath;
            reports.append(report); result["reports"] = reports; save();
        }
    }
    result["status"] = "passed"; result["step"] = "complete";
    return save() ? 0 : 66;
}
