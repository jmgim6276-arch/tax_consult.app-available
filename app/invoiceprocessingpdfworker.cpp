// Isolated PDF batch worker. API contracts: PDFium public/fpdf_ppo.h,
// public/fpdf_save.h and public/fpdfview.h. Uses the existing packaged DLL.
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLibrary>
#include <QTemporaryFile>
#include <QSet>
#include <cstdio>

namespace {
struct PdfWrite {
    int version;
    int (*write)(PdfWrite*, const void*, unsigned long);
    QFile* file;
};
int Write(PdfWrite* writer, const void* bytes, unsigned long size)
{ return writer->file->write(static_cast<const char*>(bytes), size) == qint64(size); }

struct Api {
    QLibrary library;
    void (*init)() = nullptr;
    void (*destroy)() = nullptr;
    void* (*load)(const void*, size_t, const char*) = nullptr;
    void (*close)(void*) = nullptr;
    int (*count)(void*) = nullptr;
    void* (*create)() = nullptr;
    int (*importPages)(void*, void*, const char*, int) = nullptr;
    void* (*nup)(void*, float, float, size_t, size_t) = nullptr;
    int (*save)(void*, PdfWrite*, unsigned long) = nullptr;
    bool ready = false;
    explicit Api(const QString& path) : library(path) {}
    ~Api() { if (ready) destroy(); }
    bool Open() {
        if (!library.load()) return false;
#define RESOLVE(member, symbol) member = reinterpret_cast<decltype(member)>(library.resolve(symbol)); if (!member) return false
        RESOLVE(init, "FPDF_InitLibrary");
        RESOLVE(destroy, "FPDF_DestroyLibrary");
        RESOLVE(load, "FPDF_LoadMemDocument64");
        RESOLVE(close, "FPDF_CloseDocument");
        RESOLVE(count, "FPDF_GetPageCount");
        RESOLVE(create, "FPDF_CreateNewDocument");
        RESOLVE(importPages, "FPDF_ImportPages");
        RESOLVE(nup, "FPDF_ImportNPagesToOne");
        RESOLVE(save, "FPDF_SaveAsCopy");
#undef RESOLVE
        init(); ready = true; return true;
    }
};
struct Document {
    Api& api;
    void* value;
    Document(Api& owner, void* handle) : api(owner), value(handle) {}
    ~Document() { if (value) api.close(value); }
    Document(const Document&) = delete;
    Document& operator=(const Document&) = delete;
};
QJsonObject Error(const QString& message) {
    return QJsonObject{{"ok", false}, {"error", message}};
}

QJsonObject Process(const QJsonObject& request)
{
    const QString operation = request.value("operation").toString();
    if (request.value("schemaVersion").toInt() != 1 || (operation != "inspect" && operation != "merge"))
        return Error(QStringLiteral("不支持的票据处理请求"));
    const QJsonArray inputs = request.value("inputs").toArray();
    if (inputs.isEmpty() || inputs.size() > 100)
        return Error(QStringLiteral("请选择 1–100 个 PDF 文件"));
    const int perPage = request.value("pagesPerSheet").toInt(1);
    if (perPage != 1 && perPage != 2 && perPage != 4)
        return Error(QStringLiteral("每页仅支持 1、2 或 4 页票据"));
    const QString output = QFileInfo(request.value("output").toString()).absoluteFilePath();
    if (operation == "merge" && (request.value("output").toString().isEmpty()
            || QFileInfo::exists(output) || QFileInfo(output).suffix().compare("pdf", Qt::CaseInsensitive) != 0))
        return Error(QStringLiteral("请选择尚不存在的 PDF 输出文件，原文件不会覆盖"));
    QString dll = QString::fromLocal8Bit(qgetenv("SYY_PDFIUM_PATH"));
    if (dll.isEmpty()) dll = QDir(QCoreApplication::applicationDirPath()).filePath("pdfium.dll");
    Api api(dll);
    if (!api.Open()) return Error(QStringLiteral("PDF 处理组件缺失或版本不匹配"));
    Document merged(api, api.create());
    if (!merged.value) return Error(QStringLiteral("无法创建合并文档"));
    int pages = 0;
    qint64 bytesRead = 0;
    QSet<QString> seen;
    QJsonArray details;
    for (int index = 0; index < inputs.size(); ++index)
    {
        const QFileInfo info(inputs.at(index).toString());
        if (!info.isFile() || info.suffix().compare("pdf", Qt::CaseInsensitive) != 0)
            return Error(QStringLiteral("第 %1 项不是可读取的 PDF；OFD 需要原转换组件").arg(index + 1));
        const QString identity = info.canonicalFilePath().toCaseFolded();
        if (seen.contains(identity)) return Error(QStringLiteral("第 %1 项重复选择，请移除重复文件").arg(index + 1));
        seen.insert(identity);
        if (info.size() <= 0 || info.size() > 50 * 1024 * 1024 || bytesRead + info.size() > 100 * 1024 * 1024)
            return Error(QStringLiteral("单文件须小于 50 MB，一批总计不超过 100 MB"));
        QFile file(info.absoluteFilePath());
        if (!file.open(QIODevice::ReadOnly)) return Error(QStringLiteral("无法读取第 %1 个文件").arg(index + 1));
        const QByteArray bytes = file.read(50 * 1024 * 1024 + 1);
        if (bytes.isEmpty() || bytes.size() > 50 * 1024 * 1024 || !file.atEnd()
                || bytesRead + bytes.size() > 100 * 1024 * 1024)
            return Error(QStringLiteral("读取时文件内容超出处理上限"));
        bytesRead += bytes.size();
        Document source(api, api.load(bytes.constData(), size_t(bytes.size()), nullptr));
        if (!source.value) return Error(QStringLiteral("第 %1 个 PDF 损坏或需要打开密码").arg(index + 1));
        const int count = api.count(source.value);
        if (count <= 0 || count > 200 || pages + count > 200)
            return Error(QStringLiteral("一批最多处理 200 页，且文件须包含可读取页面"));
        if (operation == "merge" && !api.importPages(merged.value, source.value, nullptr, pages))
            return Error(QStringLiteral("第 %1 个 PDF 页面导入失败").arg(index + 1));
        details.append(QJsonObject{{"index", index}, {"pages", count}});
        pages += count;
    }
    if (operation == "inspect") return QJsonObject{{"ok", true}, {"pages", pages}, {"files", details}};
    const bool landscape = request.value("landscape").toBool(false);
    Document imposed(api, perPage == 1 ? nullptr : api.nup(merged.value,
        landscape ? 842.0f : 595.0f, landscape ? 595.0f : 842.0f,
        perPage == 4 || (perPage == 2 && landscape) ? 2 : 1,
        perPage == 4 || (perPage == 2 && !landscape) ? 2 : 1));
    void* result = perPage == 1 ? merged.value : imposed.value;
    if (!result) return Error(QStringLiteral("PDF 拼版失败"));
    const int expectedPages = (pages + perPage - 1) / perPage;
    if (api.count(result) != expectedPages) return Error(QStringLiteral("合并页数校验失败"));
    // Fail on an existing destination even if it appeared during processing.
    if (QFileInfo::exists(output)) return Error(QStringLiteral("输出文件已存在，请选择新文件名"));
    QTemporaryFile file(output + QStringLiteral(".XXXXXX"));
    if (!file.open()) return Error(QStringLiteral("输出目录不可写"));
    PdfWrite writer{1, Write, &file};
    if (!api.save(result, &writer, 0)) return Error(QStringLiteral("PDF 文件写入失败"));
    if (!file.flush()) return Error(QStringLiteral("PDF 文件写入失败"));
    file.close();
    if (!file.rename(output)) return Error(QStringLiteral("无法保存合并文件，目标可能已存在"));
    file.setAutoRemove(false);
    return QJsonObject{{"ok", true}, {"pages", expectedPages}, {"sourcePages", pages}, {"files", details}, {"output", output}};
}
}

int main(int argc, char** argv)
{
    QCoreApplication app(argc, argv);
    QFile input;
    input.open(stdin, QIODevice::ReadOnly);
    const QByteArray bytes = input.read(1024 * 1024 + 1);
    QJsonParseError parse;
    const QJsonDocument document = QJsonDocument::fromJson(bytes, &parse);
    QJsonObject result = bytes.size() > 1024 * 1024 || parse.error != QJsonParseError::NoError || !document.isObject()
        ? Error(QStringLiteral("票据处理请求格式无效")) : Process(document.object());
    result.insert("schemaVersion", 1);
    result.insert("requestId", document.object().value("requestId").toString());
    const QByteArray output = QJsonDocument(result).toJson(QJsonDocument::Compact);
    fwrite(output.constData(), 1, size_t(output.size()), stdout);
    fflush(stdout);
    return result.value("ok").toBool() ? 0 : 1;
}
