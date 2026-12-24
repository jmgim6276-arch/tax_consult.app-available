#ifndef INTEGRATEDREPORTDOCUMENT_H
#define INTEGRATEDREPORTDOCUMENT_H

#include "analysisparameters.h"
#include "customermessage.h"
#include "reportinvoicedetails.h"
#include "analysisreview.h"
#include "smarttaxengine.h"
#include "workauthorization.h"
#include <QDateTime>
#include <QCryptographicHash>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QMimeDatabase>
#include <QJsonArray>
#include <QJsonObject>
#include <QRegularExpression>
#include <QSaveFile>
#include <QTemporaryDir>
#include <atomic>
#include <memory>

struct IntegratedReportAttachment {
    QString path, name, module, originalPath, snapshotHash;
    QStringList originalPaths;
    bool invoice = false;
    qint64 invoiceAppendixCells = 0;
};

struct IntegratedReportRequest {
    // Keep imported snapshots alive across background analysis and publication.
    std::shared_ptr<QTemporaryDir> inputStorage;
    QList<IntegratedReportAttachment> attachments;
    QMap<QString,QString> sourceFingerprints;
    QStringList sourceCompanies;
    QJsonArray analysisSources, invoiceTableNotices;
    QJsonArray sourceIdentities;
    QStringList financialFiles;
    QStringList invoiceFiles = QStringList{QString(), QString()};
    QStringList purchaseFiles, salesFiles;
    AnalysisParameters parameters;
    QString company;
    bool hideCompany = true;
    bool includeFinancial = true, includeTax = true, includeInvoices = true, includeClosure = true;
    bool includeEquity = false;
    int targetType = 0;
    QList<SmartTaxRequest::Shareholder> shareholders;
    QString runtimeRoot;
    QString format = QStringLiteral("html");
    WorkAuthorization* authorization = nullptr;
    quint64 authorizationRevision = 0;
};

struct IntegratedReportSection {
    QString id, title, module;
    QString company, period, html, message;
    QString status = QStringLiteral("missing");
    QJsonArray nativeWordBlocks;
};

struct IntegratedReportDraft {
    QList<IntegratedReportSection> sections;
    QString company, context, document, error, fingerprint, inputToken;
    QStringList confirmationReasons, checkedFiles, allowedModules;
    quint64 authorizationRevision = 0;
    WorkAuthorization* authorizationIdentity = nullptr;
    bool hideCompany = true;
    QJsonArray presentationChanges;
    std::shared_ptr<QTemporaryDir> detailStorage;
    QList<ReportInvoiceFile> details;
    bool missingAttachments = false;
    int ReadyCount() const {
        int count = 0;
        for (const auto& section : sections) if (section.status == "ready" || section.status == "partial") ++count;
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
            error = QStringLiteral("报告所需的图片或样式无法加载，请重新生成报告。"); return false;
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
    // Report-center presentation copy only; standalone source reports are intact.
    static QString AudienceCopy(const QString& id,QString html,QJsonArray* changes=nullptr){
        const auto record=[&](const QString& kind,const QString& removed){
            if(changes)changes->append(QJsonObject{{"section",id},{"kind",kind},{"characters",removed.size()},
                {"sha256",QString::fromLatin1(QCryptographicHash::hash(removed.toUtf8(),QCryptographicHash::Sha256).toHex())}});
        };
        if(id=="equity"){
            const QRegularExpression context("<section\\b[^>]*\\bid\\s*=\\s*(['\"])smart-tax-context\\1[^>]*>[\\s\\S]*?</section\\s*>",QRegularExpression::CaseInsensitiveOption);
            auto match=context.match(html);
            while(match.hasMatch()){record("requested-equity-parameter-panel",match.captured(0));html.remove(match.capturedStart(),match.capturedLength());match=context.match(html);}
        }else if(id=="closure"){
            // Older generated reports carry this internal annotation. Keep
            // policy references, business text and the current review reminder.
            const QRegularExpression source(QStringLiteral(
                "<p>来源：cwtjzx\\.cpp::GenerateReport / qzxnewdlg\\.cpp::on_pushButton_calc_clicked。"
                "保留[^<>。；]*报告逻辑和措辞；未据此核准现行政策或个案适用性。</p>"));
            const auto match=source.match(html);
            if(match.hasMatch()){record("requested-closure-source-note",match.captured());html.remove(match.captured());}
        }
        return html;
    }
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
        if (status == "template") return QStringLiteral("填写模板");
        if (status == "partial") return QStringLiteral("部分资料已展示");
        if (status == "ready") return QStringLiteral("已生成");
        if (status == "denied") return QStringLiteral("未获授权");
        if (status == "error") return QStringLiteral("生成失败");
        if (status == "inapplicable") return QStringLiteral("不适用");
        return QStringLiteral("缺少资料");
    }
    static bool Build(IntegratedReportDraft& draft, QString& error) {
        draft.presentationChanges=QJsonArray();
        for (auto& section : draft.sections) {
            if (section.html.isEmpty()) continue;
            section.html=AudienceCopy(section.id,section.html,&draft.presentationChanges);
            QString resourceError;
            if (!EmbedAssets(section.html, resourceError)) {
                section.status = "error"; section.message = CustomerError::Safe(resourceError); section.html.clear();
            }
        }
        bool hasTemplate=false;for(const auto& section:draft.sections)hasTemplate=hasTemplate||section.status=="template";
        if (!draft.ReadyCount()&&!hasTemplate) {
            error = QStringLiteral("没有可生成的章节，请补充有效资料或检查组件。");
            for(const auto& section:draft.sections)if(section.status!="missing")error+='\n'+section.title+QStringLiteral("：")+section.message;
            return false;
        }
        QFile css(":/report-center/document.css"), outline(":/report-center/outline.js");
        if(!css.open(QIODevice::ReadOnly)||!outline.open(QIODevice::ReadOnly)){error=QStringLiteral("报告排版资源缺失。");return false;}
        QStringList scope;const QMap<QString,QString> labels{{"financial",QStringLiteral("财务分析")},{"tax",QStringLiteral("税务分析")},
            {"invoices",QStringLiteral("进销项分析")},{"closure",QStringLiteral("科目建议")},{"equity",QStringLiteral("股权结构")},
            {"appendix",QStringLiteral("上传资料附件")},{"exchange",QStringLiteral("客户日常交流")}};
        for(const auto& section:draft.sections)if(labels.contains(section.id))scope<<labels.value(section.id);
        QString html = QStringLiteral("<!doctype html><html lang='zh-CN'><head><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'><title>企业综合分析报告</title><style>")
            +QString::fromUtf8(css.readAll())+"</style></head><body><header class='cover'><div><h1>企业综合<br>分析报告</h1><p class='company'>"+draft.company.toHtmlEscaped()
            +QStringLiteral("</p><p class='subtitle'>")+scope.join(QStringLiteral(" · ")).toHtmlEscaped()+"</p><dl>";
        QString financialPeriod,invoicePeriod;
        bool showFinancial=false,showInvoices=false;
        for(const auto& section:draft.sections){if(section.id=="financial"||section.id=="tax"||section.id=="closure"){showFinancial=true;if(financialPeriod.isEmpty())financialPeriod=section.period;}if(section.id=="invoices"){showInvoices=true;invoicePeriod=section.period;}}
        if(showFinancial)html+="<div><dt>财务资料期间</dt><dd>"+(financialPeriod.isEmpty()?QStringLiteral("未提供／未识别"):financialPeriod.toHtmlEscaped())+"</dd></div>";
        if(showInvoices)html+="<div><dt>发票资料期间</dt><dd>"+(invoicePeriod.isEmpty()?QStringLiteral("未提供／未识别"):invoicePeriod.toHtmlEscaped())+"</dd></div>";
        html+=QStringLiteral("<div><dt>出具日期</dt><dd>%1</dd></div></dl></div><div class='cover-foot'>本报告依据所提供资料生成，各章节保留自身资料期间与适用口径。</div></header>").arg(QDate::currentDate().toString("yyyy年MM月dd日"));
        html+=QStringLiteral("<div class='report-actions'><button type='button' id='report-save-copy'>另存完整报告</button><span id='report-save-status' role='status'>交流内容可填写；修改后请另存。</span></div><nav class='toc' id='report-toc' aria-label='报告目录'><h2>目录</h2><p>点击章节或子项目查看内容 · 目录列至二级</p><ol>");
        const QStringList numbers{QStringLiteral("一"),QStringLiteral("二"),QStringLiteral("三"),QStringLiteral("四"),QStringLiteral("五"),QStringLiteral("六"),QStringLiteral("七"),QStringLiteral("八"),QStringLiteral("九")};
        for(int index=0;index<draft.sections.size();++index){
            const auto& section=draft.sections[index];
            html+="<li><a href='#chapter-"+section.id+"'>"+numbers.value(index,QString::number(index+1))+QStringLiteral("、")+section.title.toHtmlEscaped()
                +"<span class='toc-status'>"+Status(section.status)+"</span></a><ol data-toc-children='"+section.id+"'></ol></li>";
        }
        html+="</ol></nav><main><p class='context'>"+draft.context.toHtmlEscaped()+"</p>";
        int chapterIndex=0;
        for (auto& section : draft.sections) {
            html += "<section class='chapter' id='chapter-" + section.id + "' data-report-key='" + section.id
                + "' data-status='" + section.status + "'><div class='chapter-head'><h2>" + numbers.value(chapterIndex,QString::number(chapterIndex+1))+QStringLiteral("、")+section.title.toHtmlEscaped()
                + "</h2><span>" + Status(section.status) + "</span><a href='#report-toc'>返回目录</a></div><p class='context'>企业："
                + (section.company.isEmpty()?QStringLiteral("未提供／未识别"):AnalysisDisplayCompany(section.company,draft.hideCompany).toHtmlEscaped())
                + QStringLiteral(" · 资料期间：")
                + (section.period.isEmpty() ? QStringLiteral("未提供／未识别") : section.period.toHtmlEscaped()) + "</p>";
            if (!section.message.isEmpty()) html += "<p class='notice'>" + section.message.toHtmlEscaped() + "</p>";
            if (!section.html.isEmpty())
                html += "<iframe title='" + section.title.toHtmlEscaped() + "' srcdoc=\"" + section.html.toHtmlEscaped() + "\"></iframe>";
            html += "</section>";++chapterIndex;
        }
        html += QStringLiteral("</main><footer><p>本报告按所提供资料分别生成各章节。缺失、失败或不适用的章节不代表没有风险；"
            "财务、税务、注销及股权建议保留原报告的适用范围和免责声明，不作为纳税申报或最终应缴税额凭证。</p>"
            "<details><summary>图表与字体资源许可</summary>");
        QDirIterator licenses(":/historical/licenses", QDir::Files, QDirIterator::Subdirectories);
        while (licenses.hasNext()) {
            QFile file(licenses.next());
            if (file.open(QIODevice::ReadOnly)) html += "<pre>" + QString::fromUtf8(file.readAll()).toHtmlEscaped() + "</pre>";
        }
        QFile exchange(":/report-center/exchange.js");if(!exchange.open(QIODevice::ReadOnly)){error=QStringLiteral("报告另存组件缺失。");return false;}
        html += "</details></footer><script>"+QString::fromUtf8(outline.readAll())+"</script><script>"+QString::fromUtf8(exchange.readAll())+"</script></body></html>";
        draft.document = html;
        return true;
    }
};
#endif
