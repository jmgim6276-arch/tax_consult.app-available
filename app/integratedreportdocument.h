#ifndef INTEGRATEDREPORTDOCUMENT_H
#define INTEGRATEDREPORTDOCUMENT_H

#include "analysisparameters.h"
#include "analysisreview.h"
#include "smarttaxengine.h"
#include "workauthorization.h"
#include <QDateTime>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QMimeDatabase>
#include <QRegularExpression>
#include <QSaveFile>
#include <atomic>
#include <memory>

struct IntegratedReportRequest {
    QStringList financialFiles;
    QStringList invoiceFiles = QStringList{QString(), QString()};
    AnalysisParameters parameters;
    QString company;
    bool hideCompany = true;
    bool includeEquity = false;
    int targetType = 0;
    QList<SmartTaxRequest::Shareholder> shareholders;
    QList<bool> turnoverOptions = QList<bool>{true,true,true,true,true,true};
    QString runtimeRoot;
    WorkAuthorization* authorization = nullptr;
    quint64 authorizationRevision = 0;
};

struct IntegratedReportSection {
    QString id, title, module;
    QString company, period, html, message;
    QString status = QStringLiteral("missing");
};

struct IntegratedReportDraft {
    QList<IntegratedReportSection> sections;
    QString company, context, document, error, fingerprint, inputToken;
    QStringList confirmationReasons, checkedFiles, allowedModules;
    quint64 authorizationRevision = 0;
    WorkAuthorization* authorizationIdentity = nullptr;
    bool hideCompany = true;
    int ReadyCount() const {
        int count = 0;
        for (const auto& section : sections) if (section.status == "ready") ++count;
        return count;
    }
};

// Each original report keeps its own document, style rules, scripts and chart IDs.
// Only local, shipped chart/font assets are embedded; no customer path is read here.
class IntegratedReportDocument {
    static QString Mime(const QString& path) {
        if (path.endsWith(".js")) return "application/javascript";
        if (path.endsWith(".css")) return "text/css";
        return QMimeDatabase().mimeTypeForFile(path).name();
    }
    static QString Resource(const QString& url, const QString& base) {
        const QString path = url.section('?', 0, 0).section('#', 0, 0);
        if (path.startsWith("assets/historical/")) {
            const QString resolved=QDir::cleanPath(":/historical/"+path.mid(QString("assets/historical/").size()));
            return resolved.startsWith(":/historical/")?resolved:QString();
        }
        if (path.contains(":") || path.startsWith('/')) return QString();
        const QString resolved = QDir::cleanPath(QFileInfo(base).path() + '/' + path);
        return resolved.startsWith(":/historical/") ? resolved : QString();
    }
    static bool Data(const QString& url, const QString& base, QString& value, QString& error) {
        if (url.startsWith("data:")) { value = url; return true; }
        const QString path = Resource(url, base);
        QFile file(path);
        if (path.isEmpty() || !file.open(QIODevice::ReadOnly)) {
            error = QStringLiteral("报告依赖资源不可用：%1").arg(url.left(160)); return false;
        }
        QByteArray bytes = file.readAll();
        if (path.endsWith(".css")) {
            QString css = QString::fromUtf8(bytes);
            const QRegularExpression pattern("url\\(\\s*['\"]?([^)'\"\\s]+)['\"]?\\s*\\)");
            auto matches = pattern.globalMatch(css);
            while (matches.hasNext()) {
                const auto match = matches.next();
                const QString child = match.captured(1);
                if (child.startsWith("data:") || child.startsWith('#')) continue;
                QString embedded;
                if (!Data(child, path, embedded, error)) return false;
                css.replace(match.captured(0), "url(\"" + embedded + "\")");
            }
            bytes = css.toUtf8();
        }
        value = "data:" + Mime(path) + ";base64," + QString::fromLatin1(bytes.toBase64());
        return true;
    }
public:
    static bool EmbedAssets(QString& html, QString& error) {
        const QRegularExpression tags("<(?:script|link|img)\\b[^>]*\\b(?:src|href)\\s*=\\s*([\"'])([^\"']+)\\1[^>]*>",
                                     QRegularExpression::CaseInsensitiveOption);
        auto matches = tags.globalMatch(html);
        while (matches.hasNext()) {
            const auto match = matches.next();
            const QString url = match.captured(2);
            if (url.startsWith("data:")) continue;
            QString embedded;
            if (!Data(url, ":/historical/report.html", embedded, error)) return false;
            QString tag = match.captured(0);
            tag.replace(match.capturedStart(2) - match.capturedStart(0), url.size(), embedded);
            html.replace(match.captured(0), tag);
        }
        return true;
    }
    static QString Status(const QString& status) {
        if (status == "ready") return QStringLiteral("已生成");
        if (status == "denied") return QStringLiteral("未获授权");
        if (status == "error") return QStringLiteral("生成失败");
        if (status == "inapplicable") return QStringLiteral("不适用");
        return QStringLiteral("缺少资料");
    }
    static bool Build(IntegratedReportDraft& draft, QString& error) {
        for (auto& section : draft.sections) {
            if (section.status != "ready") continue;
            QString resourceError;
            if (!EmbedAssets(section.html, resourceError)) {
                section.status = "error"; section.message = resourceError; section.html.clear();
            }
        }
        if (!draft.ReadyCount()) {
            error = QStringLiteral("没有可生成的章节，请补充有效资料或检查组件。");
            for(const auto& section:draft.sections)if(section.status!="missing")error+='\n'+section.title+QStringLiteral("：")+section.message;
            return false;
        }
        QString html = QStringLiteral("<!doctype html><html lang='zh-CN'><head><meta charset='utf-8'>"
            "<meta name='viewport' content='width=device-width,initial-scale=1'><title>企业综合分析报告</title>"
            "<style>html{scroll-behavior:smooth}body{margin:0;background:#F3F5F7;color:#1F2933;font:15px/1.7 'Microsoft YaHei UI',sans-serif}"
            "header,main,footer{max-width:1240px;margin:auto;padding:28px 32px}header{background:#fff}h1{color:#17212B;margin:0 0 12px;font-size:30px}"
            "h2{color:#174A7A;margin:0 0 12px}p{margin:8px 0}nav{display:flex;flex-wrap:wrap;gap:8px 24px;margin-top:20px}a{color:#185FAF;text-underline-offset:3px}"
            "a:focus-visible{outline:2px solid #4C8DD9;outline-offset:4px}::selection{background:#C9DEFF}section.chapter{padding:24px 0;border-bottom:1px solid #DDE2E8;scroll-margin-top:16px}"
            "iframe{display:block;width:100%;border:0;background:#fff;min-height:120px}small,.context{color:#596572}"
            ".notice{padding:16px;background:#fff}.chapter-head{display:flex;gap:16px;align-items:baseline;flex-wrap:wrap}.chapter-head span{font-size:14px;color:#596572}"
            "footer{font-size:13px}pre{white-space:pre-wrap;overflow-wrap:anywhere}@media(max-width:700px){header,main,footer{padding:20px 12px}h1{font-size:25px}}"
            "@media(prefers-reduced-motion:reduce){html{scroll-behavior:auto}}</style></head><body><header><h1>企业综合分析报告</h1>");
        html += "<p>" + draft.company.toHtmlEscaped() + "</p><p class='context'>" + draft.context.toHtmlEscaped() + "</p>";
        html += QStringLiteral("<p class='context'>生成时间：%1 · 已生成 %2 / 6 个章节。各章保留自身资料期间与适用口径。</p>")
            .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm")).arg(draft.ReadyCount());
        html += "<nav aria-label='报告目录'>";
        for (const auto& section : draft.sections)
            html += "<a href='#chapter-" + section.id + "'>" + section.title.toHtmlEscaped() + " · " + Status(section.status) + "</a>";
        html += "</nav></header><main>";
        for (auto& section : draft.sections) {
            html += "<section class='chapter' id='chapter-" + section.id + "' data-report-key='" + section.id
                + "' data-status='" + section.status + "'><div class='chapter-head'><h2>" + section.title.toHtmlEscaped()
                + "</h2><span>" + Status(section.status) + "</span></div><p class='context'>企业："
                + (section.company.isEmpty()?QStringLiteral("未提供／未识别"):AnalysisDisplayCompany(section.company,draft.hideCompany).toHtmlEscaped())
                + QStringLiteral(" · 资料期间：")
                + (section.period.isEmpty() ? QStringLiteral("未提供／未识别") : section.period.toHtmlEscaped()) + "</p>";
            if (!section.message.isEmpty()) html += "<p class='notice'>" + section.message.toHtmlEscaped() + "</p>";
            if (section.status == "ready")
                html += "<iframe title='" + section.title.toHtmlEscaped() + "' srcdoc=\"" + section.html.toHtmlEscaped() + "\"></iframe>";
            html += "</section>";
        }
        html += QStringLiteral("</main><footer><p>本报告按所提供资料分别生成各章节。缺失、失败或不适用的章节不代表没有风险；"
            "财务、税务、注销及股权建议保留原报告的适用范围和免责声明，不作为纳税申报或最终应缴税额凭证。</p>"
            "<details><summary>图表与字体资源许可</summary>");
        QDirIterator licenses(":/historical/licenses", QDir::Files, QDirIterator::Subdirectories);
        while (licenses.hasNext()) {
            QFile file(licenses.next());
            if (file.open(QIODevice::ReadOnly)) html += "<pre>" + QString::fromUtf8(file.readAll()).toHtmlEscaped() + "</pre>";
        }
        html += QStringLiteral("</details></footer><script>(function(){document.querySelectorAll('iframe').forEach(function(frame){"
            "function fit(){try{var doc=frame.contentDocument;if(!doc)return;var height=Math.max(doc.body?doc.body.scrollHeight:0,doc.documentElement.scrollHeight);"
            "frame.style.height=Math.max(120,height)+'px';}catch(e){}}frame.addEventListener('load',function(){fit();"
            "if(window.ResizeObserver&&frame.contentDocument.body)new ResizeObserver(fit).observe(frame.contentDocument.body);"
            "setTimeout(fit,300);setTimeout(fit,1200);setTimeout(fit,3000);});window.addEventListener('resize',fit);"
            "if(frame.contentDocument&&frame.contentDocument.readyState==='complete')fit();});document.documentElement.dataset.integratedReportReady='true';})();</script></body></html>");
        draft.document = html;
        return true;
    }
};
#endif
