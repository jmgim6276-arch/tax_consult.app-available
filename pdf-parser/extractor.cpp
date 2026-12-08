#include "extractor.h"
#include <cstdio>
#include <QCoreApplication>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLibrary>
#include <QTextStream>
#include <QVector>
#include <QtGlobal>

#include <algorithm>

namespace
{
const int kSchemaVersion = 1;
const qint64 kMaximumRequestBytes = 1024 * 1024;
const qint64 kMaximumInputBytes = 50 * 1024 * 1024;
const int kMaximumPages = 200;
const int kMaximumCharacters = 2000000;
const int kMaximumSegments = 200000;
const int kMaximumResponseBytes = 32 * 1024 * 1024;

typedef void* FPDF_DOCUMENT;
typedef void* FPDF_PAGE;
typedef void* FPDF_TEXTPAGE;

typedef void (*FPDF_InitLibrary_Function)();
typedef void (*FPDF_DestroyLibrary_Function)();
typedef FPDF_DOCUMENT (*FPDF_LoadMemDocument64_Function)(const void*, size_t, const char*);
typedef unsigned long (*FPDF_GetLastError_Function)();
typedef int (*FPDF_GetPageCount_Function)(FPDF_DOCUMENT);
typedef FPDF_PAGE (*FPDF_LoadPage_Function)(FPDF_DOCUMENT, int);
typedef void (*FPDF_ClosePage_Function)(FPDF_PAGE);
typedef void (*FPDF_CloseDocument_Function)(FPDF_DOCUMENT);
typedef float (*FPDF_GetPageWidthF_Function)(FPDF_PAGE);
typedef float (*FPDF_GetPageHeightF_Function)(FPDF_PAGE);
typedef FPDF_TEXTPAGE (*FPDFText_LoadPage_Function)(FPDF_PAGE);
typedef void (*FPDFText_ClosePage_Function)(FPDF_TEXTPAGE);
typedef int (*FPDFText_CountChars_Function)(FPDF_TEXTPAGE);
typedef unsigned int (*FPDFText_GetUnicode_Function)(FPDF_TEXTPAGE, int);
typedef int (*FPDFText_GetCharBox_Function)(FPDF_TEXTPAGE, int, double*, double*, double*, double*);

struct PdfiumApi
{
    QLibrary library;
    FPDF_InitLibrary_Function initLibrary;
    FPDF_DestroyLibrary_Function destroyLibrary;
    FPDF_LoadMemDocument64_Function loadMemDocument64;
    FPDF_GetLastError_Function getLastError;
    FPDF_GetPageCount_Function getPageCount;
    FPDF_LoadPage_Function loadPage;
    FPDF_ClosePage_Function closePage;
    FPDF_CloseDocument_Function closeDocument;
    FPDF_GetPageWidthF_Function getPageWidth;
    FPDF_GetPageHeightF_Function getPageHeight;
    FPDFText_LoadPage_Function loadTextPage;
    FPDFText_ClosePage_Function closeTextPage;
    FPDFText_CountChars_Function countChars;
    FPDFText_GetUnicode_Function getUnicode;
    FPDFText_GetCharBox_Function getCharBox;

    PdfiumApi()
        : initLibrary(0), destroyLibrary(0), loadMemDocument64(0), getLastError(0),
          getPageCount(0), loadPage(0), closePage(0), closeDocument(0),
          getPageWidth(0), getPageHeight(0), loadTextPage(0), closeTextPage(0),
          countChars(0), getUnicode(0), getCharBox(0)
    {
    }
};

struct TextGlyph
{
    QChar character;
    double left;
    double right;
    double bottom;
    double top;
};

struct TextSegment
{
    QString text;
    double left;
    double right;
    double bottom;
    double top;
    QVector<TextGlyph> glyphs;
};

template <typename FunctionType>
bool ResolveFunction(QLibrary& library, const char* name, FunctionType& function)
{
    function = reinterpret_cast<FunctionType>(library.resolve(name));
    return function != 0;
}

QJsonObject ErrorResponse(const QString& requestId,
                          const QString& code,
                          const QString& message)
{
    QJsonObject error;
    error.insert(QStringLiteral("code"), code);
    error.insert(QStringLiteral("message"), message);

    QJsonObject response;
    response.insert(QStringLiteral("schemaVersion"), kSchemaVersion);
    response.insert(QStringLiteral("requestId"), requestId);
    response.insert(QStringLiteral("status"), QStringLiteral("error"));
    response.insert(QStringLiteral("error"), error);
    return response;
}

QString ResolvePdfiumPath()
{
    const QByteArray configured = qgetenv("SYY_PDFIUM_PATH");
    if (!configured.isEmpty() && QFileInfo(QString::fromLocal8Bit(configured)).isFile())
        return QFileInfo(QString::fromLocal8Bit(configured)).absoluteFilePath();
    return QCoreApplication::applicationDirPath() + QStringLiteral("/pdfium.dll");
}

bool LoadPdfium(PdfiumApi& api, QString& errorMessage)
{
    api.library.setFileName(ResolvePdfiumPath());
    if (!api.library.load())
    {
        errorMessage = QStringLiteral("缺少或无法加载 pdfium.dll");
        return false;
    }

    const bool complete =
        ResolveFunction(api.library, "FPDF_InitLibrary", api.initLibrary)
        && ResolveFunction(api.library, "FPDF_DestroyLibrary", api.destroyLibrary)
        && ResolveFunction(api.library, "FPDF_LoadMemDocument64", api.loadMemDocument64)
        && ResolveFunction(api.library, "FPDF_GetLastError", api.getLastError)
        && ResolveFunction(api.library, "FPDF_GetPageCount", api.getPageCount)
        && ResolveFunction(api.library, "FPDF_LoadPage", api.loadPage)
        && ResolveFunction(api.library, "FPDF_ClosePage", api.closePage)
        && ResolveFunction(api.library, "FPDF_CloseDocument", api.closeDocument)
        && ResolveFunction(api.library, "FPDF_GetPageWidthF", api.getPageWidth)
        && ResolveFunction(api.library, "FPDF_GetPageHeightF", api.getPageHeight)
        && ResolveFunction(api.library, "FPDFText_LoadPage", api.loadTextPage)
        && ResolveFunction(api.library, "FPDFText_ClosePage", api.closeTextPage)
        && ResolveFunction(api.library, "FPDFText_CountChars", api.countChars)
        && ResolveFunction(api.library, "FPDFText_GetUnicode", api.getUnicode)
        && ResolveFunction(api.library, "FPDFText_GetCharBox", api.getCharBox);
    if (!complete)
    {
        errorMessage = QStringLiteral("pdfium.dll 缺少必需的文本提取接口");
        api.library.unload();
        return false;
    }
    return true;
}

bool IsLineBreak(const QChar character)
{
    return character == QLatin1Char('\r') || character == QLatin1Char('\n');
}

bool ShouldJoin(const TextSegment& segment, const TextGlyph& glyph)
{
    const double segmentMiddle = (segment.top + segment.bottom) / 2.0;
    const double glyphMiddle = (glyph.top + glyph.bottom) / 2.0;
    const double height = qMax(segment.top - segment.bottom, glyph.top - glyph.bottom);
    const double gap = glyph.left - segment.right;
    return qAbs(segmentMiddle - glyphMiddle) <= qMax(2.0, height * 0.35)
        && gap >= -qMax(1.0, height * 0.2)
        && gap <= qMax(4.0, height * 0.9);
}

QVector<TextSegment> BuildSegments(const QVector<TextGlyph>& glyphs)
{
    QVector<TextSegment> segments;
    TextSegment current;
    bool haveCurrent = false;
    for (const TextGlyph& glyph : glyphs)
    {
        if (glyph.character.isNull() || IsLineBreak(glyph.character))
        {
            if (haveCurrent && !current.text.trimmed().isEmpty())
                segments.append(current);
            haveCurrent = false;
            continue;
        }
        if (glyph.character.isSpace())
        {
            if (haveCurrent && !current.text.endsWith(QLatin1Char(' ')))
                current.text.append(QLatin1Char(' '));
            continue;
        }

        if (!haveCurrent || !ShouldJoin(current, glyph))
        {
            if (haveCurrent && !current.text.trimmed().isEmpty())
                segments.append(current);
            current.text = QString(glyph.character);
            current.left = glyph.left;
            current.right = glyph.right;
            current.bottom = glyph.bottom;
            current.top = glyph.top;
            current.glyphs.clear();
            current.glyphs.append(glyph);
            haveCurrent = true;
        }
        else
        {
            current.text.append(glyph.character);
            current.right = qMax(current.right, glyph.right);
            current.left = qMin(current.left, glyph.left);
            current.bottom = qMin(current.bottom, glyph.bottom);
            current.top = qMax(current.top, glyph.top);
            current.glyphs.append(glyph);
        }
    }
    if (haveCurrent && !current.text.trimmed().isEmpty())
        segments.append(current);
    return segments;
}

bool IsAmountCharacter(QChar c)
{
    return c.isDigit() || QStringLiteral(",，.+-()（）").contains(c);
}

QJsonObject SegmentValue(const TextSegment& segment, bool includeParts = true)
{
    QJsonObject value{{"text", segment.text.trimmed()}, {"left", segment.left},
        {"right", segment.right}, {"bottom", segment.bottom}, {"top", segment.top}};
    // Preserve the V1 segment and page text. Optional positioned runs let table
    // readers separate touching amount/subject cells without guessing digits.
    if (includeParts && !segment.glyphs.isEmpty())
    {
        QJsonArray parts;
        TextSegment part;
        bool havePart = false;
        bool numeric = false;
        for (const TextGlyph& glyph : segment.glyphs)
        {
            const bool nextNumeric = IsAmountCharacter(glyph.character);
            if (!havePart || numeric != nextNumeric)
            {
                if (havePart) parts.append(SegmentValue(part, false));
                part.text = QString(glyph.character);
                part.left = glyph.left; part.right = glyph.right;
                part.bottom = glyph.bottom; part.top = glyph.top;
                numeric = nextNumeric; havePart = true;
            }
            else
            {
                part.text.append(glyph.character);
                part.left = qMin(part.left, glyph.left); part.right = qMax(part.right, glyph.right);
                part.bottom = qMin(part.bottom, glyph.bottom); part.top = qMax(part.top, glyph.top);
            }
        }
        if (havePart) parts.append(SegmentValue(part, false));
        if (parts.count() > 1) value.insert(QStringLiteral("parts"), parts);
    }
    return value;
}

struct PdfRuntime
{
    PdfiumApi api;
    bool initialized = false;

    bool initialize(QString& message)
    {
        if (initialized)
            return true;
        if (!LoadPdfium(api, message))
            return false;
        api.initLibrary();
        initialized = true;
        return true;
    }

    ~PdfRuntime()
    {
        if (initialized)
            api.destroyLibrary();
    }
};

QJsonObject ParsePdf(const QJsonObject& request, PdfRuntime& runtime)
{
    const QString requestId = request.value(QStringLiteral("requestId")).toString();
    if (request.value(QStringLiteral("schemaVersion")).toInt(-1) != kSchemaVersion)
        return ErrorResponse(requestId, QStringLiteral("UNSUPPORTED_SCHEMA"), QStringLiteral("不支持的解析契约版本"));
    if (requestId.isEmpty() || requestId.size() > 128)
        return ErrorResponse(QString(), QStringLiteral("INVALID_REQUEST"), QStringLiteral("requestId 不合法"));

    const QString filePath = request.value(QStringLiteral("path")).toString();
    const QFileInfo fileInfo(filePath);
    if (!fileInfo.isFile())
        return ErrorResponse(requestId, QStringLiteral("FILE_NOT_FOUND"), QStringLiteral("找不到待解析的 PDF 文件"));
    if (fileInfo.suffix().compare(QStringLiteral("pdf"), Qt::CaseInsensitive) != 0)
        return ErrorResponse(requestId, QStringLiteral("UNSUPPORTED_FORMAT"), QStringLiteral("当前 PDF 解析器仅支持 PDF"));
    if (fileInfo.size() <= 0)
        return ErrorResponse(requestId, QStringLiteral("INVALID_PDF"), QStringLiteral("PDF 文件内容为空"));
    if (fileInfo.size() > kMaximumInputBytes)
        return ErrorResponse(requestId, QStringLiteral("RESOURCE_LIMIT"), QStringLiteral("PDF 超过 50 MB 首版解析上限"));

    QFile file(fileInfo.absoluteFilePath());
    if (!file.open(QIODevice::ReadOnly))
        return ErrorResponse(requestId, QStringLiteral("INVALID_PDF"), QStringLiteral("无法读取 PDF 文件"));
    const QByteArray bytes = file.readAll();

    PdfiumApi& api = runtime.api;
    QString loadError;
    if (!runtime.initialize(loadError))
        return ErrorResponse(requestId, QStringLiteral("PDFIUM_NOT_FOUND"), loadError);

    FPDF_DOCUMENT document = api.loadMemDocument64(bytes.constData(), size_t(bytes.size()), 0);
    if (!document)
    {
        const unsigned long lastError = api.getLastError();
        if (lastError == 4)
            return ErrorResponse(requestId, QStringLiteral("ENCRYPTED_PDF"), QStringLiteral("检测到加密 PDF，请先取消打开密码"));
        return ErrorResponse(requestId, QStringLiteral("INVALID_PDF"), QStringLiteral("无法识别或打开 PDF 文件"));
    }

    const int pageCount = api.getPageCount(document);
    if (pageCount <= 0 || pageCount > kMaximumPages)
    {
        api.closeDocument(document);
        const QString code = pageCount > kMaximumPages ? QStringLiteral("RESOURCE_LIMIT") : QStringLiteral("INVALID_PDF");
        const QString message = pageCount > kMaximumPages
            ? QStringLiteral("PDF 页数超过 200 页上限")
            : QStringLiteral("PDF 不包含页面");
        return ErrorResponse(requestId, code, message);
    }

    QJsonArray pages;
    int totalCharacters = 0;
    int totalSegments = 0;
    bool haveText = false;
    QString parseErrorCode;
    QString parseErrorMessage;
    for (int pageIndex = 0; pageIndex < pageCount; ++pageIndex)
    {
        FPDF_PAGE page = api.loadPage(document, pageIndex);
        if (!page)
        {
            parseErrorCode = QStringLiteral("INVALID_PDF");
            parseErrorMessage = QStringLiteral("PDF 页面加载失败");
            break;
        }
        FPDF_TEXTPAGE textPage = api.loadTextPage(page);
        if (!textPage)
        {
            api.closePage(page);
            parseErrorCode = QStringLiteral("INVALID_PDF");
            parseErrorMessage = QStringLiteral("PDF 页面文本读取失败");
            break;
        }

        const int characterCount = api.countChars(textPage);
        totalCharacters += qMax(0, characterCount);
        if (totalCharacters > kMaximumCharacters)
        {
            api.closeTextPage(textPage);
            api.closePage(page);
            parseErrorCode = QStringLiteral("RESOURCE_LIMIT");
            parseErrorMessage = QStringLiteral("PDF 文本内容超过安全上限");
            break;
        }

        QVector<TextGlyph> glyphs;
        glyphs.reserve(qMax(0, characterCount));
        QString pageText;
        pageText.reserve(qMax(0, characterCount));
        for (int characterIndex = 0; characterIndex < characterCount; ++characterIndex)
        {
            const unsigned int codePoint = api.getUnicode(textPage, characterIndex);
            if (codePoint == 0 || codePoint > 0xffff)
                continue;
            const QChar character = QChar(static_cast<ushort>(codePoint));
            pageText.append(character);
            double left = 0.0;
            double right = 0.0;
            double bottom = 0.0;
            double top = 0.0;
            if (!api.getCharBox(textPage, characterIndex, &left, &right, &bottom, &top))
                continue;
            TextGlyph glyph;
            glyph.character = character;
            glyph.left = left;
            glyph.right = right;
            glyph.bottom = bottom;
            glyph.top = top;
            glyphs.append(glyph);
        }

        const QVector<TextSegment> segments = BuildSegments(glyphs);
        totalSegments += segments.count();
        if (totalSegments > kMaximumSegments)
        {
            api.closeTextPage(textPage);
            api.closePage(page);
            parseErrorCode = QStringLiteral("RESOURCE_LIMIT");
            parseErrorMessage = QStringLiteral("PDF 文本片段超过安全上限");
            break;
        }

        QJsonArray segmentArray;
        for (const TextSegment& segment : segments)
        {
            segmentArray.append(SegmentValue(segment));
        }
        haveText = haveText || !pageText.trimmed().isEmpty();

        QJsonObject pageValue;
        pageValue.insert(QStringLiteral("number"), pageIndex + 1);
        pageValue.insert(QStringLiteral("width"), api.getPageWidth(page));
        pageValue.insert(QStringLiteral("height"), api.getPageHeight(page));
        pageValue.insert(QStringLiteral("text"), pageText);
        pageValue.insert(QStringLiteral("segments"), segmentArray);
        pages.append(pageValue);

        api.closeTextPage(textPage);
        api.closePage(page);
    }

    api.closeDocument(document);

    if (!parseErrorCode.isEmpty())
        return ErrorResponse(requestId, parseErrorCode, parseErrorMessage);
    if (!haveText)
    {
        return ErrorResponse(
            requestId,
            QStringLiteral("OCR_REQUIRED"),
            QStringLiteral("PDF 未包含可提取文字；首版不含 OCR，请从记账软件重新导出文本型 PDF"));
    }

    QJsonObject documentValue;
    documentValue.insert(QStringLiteral("pages"), pages);
    QJsonObject response;
    response.insert(QStringLiteral("schemaVersion"), kSchemaVersion);
    response.insert(QStringLiteral("requestId"), requestId);
    response.insert(QStringLiteral("status"), QStringLiteral("ok"));
    response.insert(QStringLiteral("document"), documentValue);
    if (QJsonDocument(response).toJson(QJsonDocument::Compact).size() > kMaximumResponseBytes)
        return ErrorResponse(requestId, QStringLiteral("RESOURCE_LIMIT"), QStringLiteral("PDF 解析结果超过安全上限"));
    return response;
}
}

int ReadInvoicePdfStream(bool batch)
{
    QFile standardInput;
    QFile standardOutput;
    if (!standardInput.open(stdin, QIODevice::ReadOnly)
        || !standardOutput.open(stdout, QIODevice::WriteOnly))
        return 2;
    PdfRuntime runtime;
    for (int n = 0; n < (batch ? 100 : 1); ++n)
    {
        QByteArray input;
        if (batch)
        {
            // A buffered QFile may read ahead and then block on a live pipe.
            char part[4096];
            while (std::fgets(part, sizeof(part), stdin))
            {
                input.append(part);
                if (input.endsWith('\n') || input.size() > kMaximumRequestBytes)
                    break;
            }
            if (input.isEmpty())
                return std::ferror(stdin) ? 2 : 0;
        }
        else
            input = standardInput.read(kMaximumRequestBytes + 1);

        QJsonObject response;
        if (input.size() > kMaximumRequestBytes)
            response = ErrorResponse(QString(), QStringLiteral("INVALID_REQUEST"), QStringLiteral("解析请求过大"));
        else
        {
            QJsonParseError error;
            const QJsonDocument request = QJsonDocument::fromJson(input, &error);
            response = error.error == QJsonParseError::NoError && request.isObject()
                ? ParsePdf(request.object(), runtime)
                : ErrorResponse(QString(), QStringLiteral("INVALID_REQUEST"), QStringLiteral("解析请求不符合 JSON 契约"));
        }
        const QByteArray encoded = QJsonDocument(response).toJson(QJsonDocument::Compact) + '\n';
        if (standardOutput.write(encoded) != encoded.size() || !standardOutput.flush())
            return 2;
        if (input.size() > kMaximumRequestBytes)
            break;
    }
    return 0;
}
