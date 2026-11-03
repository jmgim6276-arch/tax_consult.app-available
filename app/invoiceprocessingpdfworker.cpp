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
#include <QHash>
#include <QCryptographicHash>
#include <cstdio>
#include <cmath>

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
    void* (*loadPage)(void*, int) = nullptr;
    void (*closePage)(void*) = nullptr;
    int (*rotation)(void*) = nullptr;
    int (*annotationCount)(void*) = nullptr;
    int (*objectCount)(void*) = nullptr;
    void* (*object)(void*, int) = nullptr;
    int (*bounds)(void*, float*, float*, float*, float*) = nullptr;
    int (*mediaBox)(void*, float*, float*, float*, float*) = nullptr;
    int (*cropBox)(void*, float*, float*, float*, float*) = nullptr;
    void (*setMediaBox)(void*, float, float, float, float) = nullptr;
    void (*setCropBox)(void*, float, float, float, float) = nullptr;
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
        RESOLVE(loadPage, "FPDF_LoadPage");
        RESOLVE(closePage, "FPDF_ClosePage");
        RESOLVE(rotation, "FPDFPage_GetRotation");
        RESOLVE(annotationCount, "FPDFPage_GetAnnotCount");
        RESOLVE(objectCount, "FPDFPage_CountObjects");
        RESOLVE(object, "FPDFPage_GetObject");
        RESOLVE(bounds, "FPDFPageObj_GetBounds");
        RESOLVE(mediaBox, "FPDFPage_GetMediaBox");
        RESOLVE(cropBox, "FPDFPage_GetCropBox");
        RESOLVE(setMediaBox, "FPDFPage_SetMediaBox");
        RESOLVE(setCropBox, "FPDFPage_SetCropBox");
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
QJsonObject FileError(const QString& message, int index, int page = 0) {
    QJsonObject result = Error(message);
    result.insert("fileIndex", index);
    if (page > 0) result.insert("page", page);
    return result;
}

// Retain every page object, including stamps, images and separate tickets.
// Never infer the invoice rectangle from text or remove "unimportant" content.
// Coordinates and unsupported pages fall back explicitly to the original page.
QString CropPage(Api& api, void* document, int index)
{
    void* page = api.loadPage(document, index);
    if (!page) return QStringLiteral("页面无法检查，保留原页");
    struct ClosePage { Api& api; void* page; ~ClosePage() { api.closePage(page); } } close{api, page};
    if (api.rotation(page) != 0 || api.annotationCount(page) != 0)
        return QStringLiteral("含旋转或批注，保留原页");
    float ml, mb, mr, mt;
    if (!api.mediaBox(page, &ml, &mb, &mr, &mt)) return QStringLiteral("页面边界不明，保留原页");
    float cl, cb, cr, ct;
    if (api.cropBox(page, &cl, &cb, &cr, &ct)) { ml = qMax(ml, cl); mb = qMax(mb, cb); mr = qMin(mr, cr); mt = qMin(mt, ct); }
    if (!std::isfinite(ml) || !std::isfinite(mb) || !std::isfinite(mr) || !std::isfinite(mt) || mr <= ml || mt <= mb)
        return QStringLiteral("页面边界异常，保留原页");
    const int count = api.objectCount(page);
    if (count <= 0 || count > 100000) return QStringLiteral("无法可靠确定内容边界，保留原页");
    float left = mr, bottom = mt, right = ml, top = mb;
    for (int i = 0; i < count; ++i) {
        void* object = api.object(page, i);
        float l, b, r, t;
        if (!object || !api.bounds(object, &l, &b, &r, &t) || !std::isfinite(l) || !std::isfinite(b)
            || !std::isfinite(r) || !std::isfinite(t) || l > r || b > t || l < ml || b < mb || r > mr || t > mt)
            return QStringLiteral("内容边界不确定，保留原页");
        left = qMin(left, l); bottom = qMin(bottom, b); right = qMax(right, r); top = qMax(top, t);
    }
    // Twelve PDF points of padding on every side, with a minimum meaningful trim.
    left = qMax(ml, left - 12); bottom = qMax(mb, bottom - 12);
    right = qMin(mr, right + 12); top = qMin(mt, top + 12);
    if (right <= left || top <= bottom || (right - left) * (top - bottom) > .95 * (mr - ml) * (mt - mb))
        return QStringLiteral("无明显空白可裁，保留原页");
    api.setMediaBox(page, left, bottom, right, top);
    api.setCropBox(page, left, bottom, right, top);
    return QStringLiteral("已裁去外围空白，保留全部内容边界");
}

void Progress(const QJsonObject& request, int completed, int total)
{
    if (!request.value("progress").toBool() && request.value("operation").toString() != "inspectBatch") return;
    const QByteArray line = QJsonDocument(QJsonObject{{"requestId", request.value("requestId")},
        {"event", "progress"}, {"completed", completed}, {"total", total}}).toJson(QJsonDocument::Compact) + '\n';
    fwrite(line.constData(), 1, size_t(line.size()), stderr);
    fflush(stderr);
}

QJsonObject Process(const QJsonObject& request);

QJsonObject InspectBatch(const QJsonObject& request)
{
    const QJsonArray inputs = request.value("inputs").toArray();
    if (inputs.isEmpty() || inputs.size() > 100) return Error(QStringLiteral("请选择 1–100 个 PDF 文件"));
    QJsonArray rows;
    QHash<QString, int> fingerprints;
    int pages = 0;
    qint64 bytes = 0;
    qint64 inspectedBytes = 0;
    bool sizeLimit = false;
    for (int index = 0; index < inputs.size(); ++index) {
        QJsonObject single = request;
        single.insert("operation", "inspect");
        single.insert("inputs", QJsonArray{inputs.at(index)});
        single.insert("progress", false);
        single.remove("expectedHashes");
        const QFileInfo info(inputs.at(index).toString());
        const qint64 size = info.isFile() ? info.size() : 0;
        const bool withinBudget = size <= 50 * 1024 * 1024 && inspectedBytes + size <= 100 * 1024 * 1024;
        if (withinBudget && size > 0) inspectedBytes += size;
        if (!withinBudget) sizeLimit = true;
        const QJsonObject result = withinBudget ? Process(single) : Error(QStringLiteral("超过单文件 50 MB 或整批 100 MB 检查上限，请移除或缩小批次后重试。"));
        QJsonObject row{{"index", index}, {"ok", result.value("ok")}, {"pages", result.value("pages").toInt()},
            {"error", result.value("error").toString()}};
        if (result.value("ok").toBool()) {
            const QJsonObject details = result.value("files").toArray().at(0).toObject();
            const QString fingerprint = details.value("sha256").toString();
            row.insert("sha256", fingerprint);
            row.insert("bytes", details.value("bytes"));
            if (fingerprints.contains(fingerprint)) row.insert("duplicateOf", fingerprints.value(fingerprint));
            else fingerprints.insert(fingerprint, index);
            pages += result.value("pages").toInt();
            bytes += qint64(details.value("bytes").toDouble());
        }
        rows.append(row);
        Progress(request, index + 1, inputs.size());
    }
    QString batchError;
    if (pages > 200) batchError = QStringLiteral("所选可用文件超过200页，请移除部分文件后重新检查。");
    if (sizeLimit) batchError = QStringLiteral("所选文件超过大小检查上限，请移除部分文件后重新检查。");
    return QJsonObject{{"ok", true}, {"files", rows}, {"pages", pages}, {"bytes", double(bytes)}, {"batchError", batchError}};
}

QJsonObject Process(const QJsonObject& request)
{
    const QString operation = request.value("operation").toString();
    if (request.value("schemaVersion").toInt() == 1 && operation == "inspectBatch") return InspectBatch(request);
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
    QJsonArray cropResults;
    const QJsonArray expectedHashes = request.value("expectedHashes").toArray();
    if (request.contains("expectedHashes") && expectedHashes.size() != inputs.size())
        return Error(QStringLiteral("文件检查凭证不完整，请重新检查。"));
    for (int index = 0; index < inputs.size(); ++index)
    {
        const QFileInfo info(inputs.at(index).toString());
        if (!info.isFile() || info.suffix().compare("pdf", Qt::CaseInsensitive) != 0)
            return FileError(QStringLiteral("不是可读取的 PDF；OFD 需要原转换组件"), index);
        const QString identity = info.canonicalFilePath().toCaseFolded();
        if (seen.contains(identity) && !request.value("allowDuplicates").toBool())
            return FileError(QStringLiteral("重复选择，请移除重复文件"), index);
        seen.insert(identity);
        if (info.size() <= 0 || info.size() > 50 * 1024 * 1024 || bytesRead + info.size() > 100 * 1024 * 1024)
            return FileError(QStringLiteral("单文件不超过 50 MB，一批总计不超过 100 MB"), index);
        QFile file(info.absoluteFilePath());
        if (!file.open(QIODevice::ReadOnly)) return FileError(QStringLiteral("无法读取文件"), index);
        const QByteArray bytes = file.read(50 * 1024 * 1024 + 1);
        if (bytes.isEmpty() || bytes.size() > 50 * 1024 * 1024 || !file.atEnd()
                || bytesRead + bytes.size() > 100 * 1024 * 1024)
            return FileError(QStringLiteral("读取时文件内容超出处理上限"), index);
        bytesRead += bytes.size();
        const QString fingerprint = QString::fromLatin1(QCryptographicHash::hash(bytes, QCryptographicHash::Sha256).toHex());
        if (request.contains("expectedHashes") && expectedHashes.at(index).toString() != fingerprint)
            return FileError(QStringLiteral("文件检查后已变化，请重新检查。"), index);
        Document source(api, api.load(bytes.constData(), size_t(bytes.size()), nullptr));
        if (!source.value) return FileError(QStringLiteral("PDF 损坏或需要打开密码"), index);
        const int count = api.count(source.value);
        if (count <= 0 || count > 200 || pages + count > 200)
            return FileError(QStringLiteral("一批最多处理 200 页，且文件须包含可读取页面"), index);
        if (operation == "merge" && perPage > 1) {
            for (int pageIndex = 0; pageIndex < count; ++pageIndex) {
                void* page = api.loadPage(source.value, pageIndex);
                if (!page) return FileError(QStringLiteral("页面无法检查，请使用原页模式。"), index, pageIndex + 1);
                const int annotations = api.annotationCount(page);
                api.closePage(page);
                if (annotations != 0)
                    return FileError(QStringLiteral("含批注、印章或表单，当前拼版无法保证外观完整；请选择保留原页模式。"), index, pageIndex + 1);
            }
        }
        if (operation == "merge" && request.value("smartCrop").toBool()) {
            for (int page = 0; page < count; ++page)
                cropResults.append(QJsonObject{{"fileIndex", index}, {"page", page + 1}, {"message", CropPage(api, source.value, page)}});
        }
        if (operation == "merge" && !api.importPages(merged.value, source.value, nullptr, pages))
            return FileError(QStringLiteral("PDF 页面导入失败"), index);
        details.append(QJsonObject{{"index", index}, {"pages", count}, {"sha256", fingerprint}, {"bytes", bytes.size()}});
        pages += count;
        Progress(request, index + 1, inputs.size());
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
    return QJsonObject{{"ok", true}, {"pages", expectedPages}, {"sourcePages", pages}, {"files", details}, {"cropResults", cropResults}, {"output", output}};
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
