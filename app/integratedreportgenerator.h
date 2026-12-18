#ifndef INTEGRATEDREPORTGENERATOR_H
#define INTEGRATEDREPORTGENERATOR_H

#include "integratedreportdocument.h"
#include "wordinvoiceappendix.h"
#include "integratedreportblocks.h"
#include "reportappendixlayout.h"
#include "historicalreportblocks.h"
#include "analysisreview.h"
#include "integratedwordrenderer.h"
#include "wordexporthandoff.h"
#include "wordexportworkspace.h"
#include "wordrenderjob.h"
#include "wordrenderlocation.h"
#include <QCryptographicHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QTemporaryDir>
#include <QTemporaryFile>
#include <QUuid>
#include <QTime>
#include <functional>
#include <algorithm>
#ifdef CAISHUI_BUSINESS_ENGINE
#include "legacybusinessanalysisadapter.h"
#include "businessworkbookreader.h"
#include "pdfiumfinancialworkbookreader.h"
#include "closurebalanceimport.h"
#include "historicalinvoicerenderer.h"
#include "invoiceimportcontroller.h"
#include "reportinvoicebatch.h"
#include "parsecwtj.h"
#endif

class IntegratedReportGenerator {
    static void Fail(IntegratedReportSection& section, const QString& message, const QString& status = "error") {
        section.status = status; section.message = message; section.html.clear();
    }
    static void Ready(IntegratedReportSection& section, const QString& html, const QString& company, const QString& period) {
        section.status = "ready"; section.html = html; section.company = company; section.period = period; section.message.clear();
    }
    static QString KnownCompany(const QString& company) {
        const QString value=company.trimmed();
        return QStringList{QStringLiteral("未知企业"),QStringLiteral("企业名称未识别"),QStringLiteral("未识别企业"),QStringLiteral("未知有限公司"),"***","****公司"}.contains(value)?QString():value;
    }
    static bool Permitted(const IntegratedReportRequest& request, const QString& module) {
        return request.authorization && request.authorization->Allows(module);
    }
    static bool Active(const IntegratedReportRequest& request, const IntegratedReportDraft& draft, const std::shared_ptr<std::atomic<bool>>& cancelled) {
        if (cancelled && cancelled->load()) return false;
        if (!request.authorization || request.authorization!=draft.authorizationIdentity || request.authorization->Revision() != draft.authorizationRevision) return false;
        for (const QString& module : draft.allowedModules) if (!Permitted(request, module)) return false;
        return true;
    }
    static QString Fingerprint(const QStringList& files, QMap<QString,QString>* unavailable=nullptr) {
        QCryptographicHash hash(QCryptographicHash::Sha256);
        for (const QString& path : files) {
            QFile file(path); QFileInfo info(path);
            hash.addData(info.absoluteFilePath().toUtf8()); hash.addData("\0",1);
            hash.addData(info.canonicalFilePath().toUtf8()); hash.addData("\0",1);
            QCryptographicHash content(QCryptographicHash::Sha256);
            const bool opened=info.isFile() && file.open(QIODevice::ReadOnly);
            bool readable=opened;
            while (readable && !file.atEnd()) {
                const QByteArray chunk=file.read(1024*1024);
                if(chunk.isEmpty() && file.error()!=QFile::NoError)readable=false;
                else content.addData(chunk);
            }
            if(readable){hash.addData("readable\0",9);hash.addData(content.result());}
            else{
                // Initial failures are stable snapshot states, not a global
                // abort. Appearance/removal/permission/content changes still
                // change the snapshot and invalidate the whole in-flight job.
                const QString state=!info.exists()?"missing":!info.isFile()?"not-file":opened?"read-failed":"unreadable";
                hash.addData(state.toUtf8());hash.addData(QByteArray::number(info.size()));
                hash.addData(QByteArray::number(info.lastModified().toMSecsSinceEpoch()));
                if(unavailable)(*unavailable)[path]=QStringLiteral("所选资料在生成开始时不存在或无法读取，请重新选择。");
            }
            hash.addData("\0",1);
        }
        return QString::fromLatin1(hash.result().toHex());
    }
    static QString InitialFailure(const QStringList& files,const QMap<QString,QString>& unavailable){
        for(const QString& path:files)if(unavailable.contains(path))return unavailable.value(path);
        return QString();
    }
    static QString ReadHtml(const QString& path) {
        QFile file(path);
        return file.open(QIODevice::ReadOnly) ? QString::fromUtf8(file.readAll()) : QString();
    }
    static QString RequestToken(const IntegratedReportRequest& request) {
        QJsonObject fields{{"financialFiles",QJsonArray::fromStringList(request.financialFiles)},
            {"invoiceFiles",QJsonArray::fromStringList(request.invoiceFiles)},{"company",request.company},{"hideCompany",request.hideCompany},
            {"equity",request.includeEquity},{"target",request.targetType},{"industry",request.parameters.industry},
            {"financial",request.includeFinancial},{"tax",request.includeTax},{"invoices",request.includeInvoices},{"closure",request.includeClosure},
            {"sourceCompanies",QJsonArray::fromStringList(request.sourceCompanies)},
            {"analysisSources",request.analysisSources},{"invoiceTableNotices",request.invoiceTableNotices},
            {"sourceIdentities",request.sourceIdentities},
            {"taxpayer",request.parameters.taxpayerType},{"size",request.parameters.enterpriseSize},{"region",request.parameters.region},
            {"financialTheme",request.parameters.reportAppearance.financialHtmlTheme},{"taxTheme",request.parameters.reportAppearance.taxHtmlTheme},
            {"runtime",request.runtimeRoot},{"format",request.format}};
        QJsonArray owners;
        for(const auto& owner:request.shareholders)owners.append(QJsonObject{{"type",owner.type},{"share",owner.share},{"gp",owner.generalPartner},{"slot",owner.slotIndex}});
        fields["owners"]=owners;
        fields["purchaseFiles"]=QJsonArray::fromStringList(request.purchaseFiles);fields["salesFiles"]=QJsonArray::fromStringList(request.salesFiles);
        QJsonArray attachments;for(const auto& item:request.attachments)attachments.append(QJsonObject{{"path",item.path},{"name",item.name},{"module",item.module},{"original",item.originalPath},{"originalPaths",QJsonArray::fromStringList(item.originalPaths)},{"invoice",item.invoice},{"invoiceAppendixCells",double(item.invoiceAppendixCells)},{"snapshotHash",item.snapshotHash}});
        fields["attachments"]=attachments;QJsonObject sources;for(auto it=request.sourceFingerprints.begin();it!=request.sourceFingerprints.end();++it)sources[it.key()]=it.value();fields["sourceFingerprints"]=sources;
        return QString::fromLatin1(QCryptographicHash::hash(QJsonDocument(fields).toJson(QJsonDocument::Compact),QCryptographicHash::Sha256).toHex());
    }
    static void StopProcess(QProcess& process) {
#ifdef Q_OS_WIN
        if (process.state() != QProcess::NotRunning && process.processId() > 0) {
            QProcess terminator;
            terminator.start(QDir(QString::fromLocal8Bit(qgetenv("SystemRoot"))).filePath("System32/taskkill.exe"),
                             {"/PID",QString::number(process.processId()),"/T","/F"});
            terminator.waitForFinished(3000);
        }
#endif
        process.kill(); process.waitForFinished(1000);
    }
    static bool ReadAppendix(const IntegratedReportRequest& request, const IntegratedReportDraft& draft,
                         const std::shared_ptr<std::atomic<bool>>& cancelled, const QString& path, const QString& company,
                         const QProcessEnvironment& environment, QString& html, QJsonArray& nativeBlocks,
                         QString& error, bool& infrastructureFailure, ReportInvoiceFile* detail,
                         int previewRows) {
        const bool word = request.format == "docx";
        infrastructureFailure = word;
        // Word uses a leased directory even while building the source draft. The packaged
        // Python cannot open a long script path, irrespective of its own TEMP setting.
        std::unique_ptr<QTemporaryDir> htmlStage;
        if (!word) htmlStage.reset(new QTemporaryDir);
        const QString root = word ? environment.value("TEMP") : htmlStage->path();
        QFile resource(":/report-center/appendix.py"), script(QDir(root).filePath("appendix.py"));
        if (root.isEmpty() || (!word && !htmlStage->isValid()) || !resource.open(QIODevice::ReadOnly)
                || !script.open(QIODevice::WriteOnly) || script.write(resource.readAll()) != resource.size()
                || !script.flush()) { error = QStringLiteral("综合报告附件组件缺失。"); return false; }
        script.close();
        const QDir runtime(request.runtimeRoot);
        const QString python = runtime.filePath("runtime/python/python.exe");
        const QString configuredParser = QString::fromLocal8Bit(qgetenv("SYY_EXCEL_PARSER_PATH"));
        const QString parser = configuredParser.isEmpty() ? runtime.filePath("excel-parser.exe") : configuredParser;
        if (!QFileInfo::exists(python) || !QFileInfo::exists(parser)) {
            error = QStringLiteral("附件运行组件不完整，请使用配套业务包。"); return false;
        }
        const QString id = QUuid::createUuid().toString();
        bool invoice=request.invoiceFiles.contains(path);for(const auto& item:request.attachments)if(item.path==path)invoice=item.invoice;
        const QJsonObject input{{"requestId",id},{"parser",parser},{"path",path},{"invoiceProjection",invoice},
            {"largeInvoice",detail!=nullptr},{"detailPath",detail?detail->path:QString()},
            {"previewRows",previewRows},{"progress",detail!=nullptr},
            {"company",company},{"hideCompany",request.hideCompany},{"includeNative",request.format=="docx"}};
        QProcess process;
        std::unique_ptr<WordRenderJob> tree;
        if (word) {
            process.setProcessEnvironment(environment);
            process.setWorkingDirectory(root);
            tree.reset(new WordRenderJob(process));
            if (!tree->Prepare(error)) return false;
        }
        if (!word && detail) {
            auto env=QProcessEnvironment::systemEnvironment();
            env.insert("TEMP",root);env.insert("TMP",root);
            process.setProcessEnvironment(env);
        }
        process.start(python,{"-I","-B","-S",script.fileName()});
        if (!process.waitForStarted(5000)) { error = QStringLiteral("无法启动附件组件。"); return false; }
        if (tree && !tree->AttachAndResume(error)) return false;
        process.write(QJsonDocument(input).toJson(QJsonDocument::Compact) + '\n'); process.closeWriteChannel();
        QElapsedTimer timer; timer.start(); QByteArray bytes;
        auto receive=[&] {
            bytes += process.readAllStandardOutput(); process.readAllStandardError();
            if (!detail) return;
            int end;
            while ((end=bytes.indexOf('\n'))>=0 && end<256) {
                const auto msg=QJsonDocument::fromJson(bytes.left(end)).object();
                if (msg.value("requestId").toString()!=id || msg.value("progress").toInt()<=0) break;
                bytes.remove(0,end+1);
                timer.restart();
            }
        };
        while (process.state() != QProcess::NotRunning) {
            process.waitForFinished(100); receive();
            if (!Active(request,draft,cancelled) || timer.elapsed()>(detail?300000:90000) || bytes.size()>128*1024*1024) {
                if (tree) tree->Stop(); else StopProcess(process);
                error = QStringLiteral("附件已取消、超时或输出超过上限。"); return false;
            }
        }
        receive();
        if (bytes.size()>128*1024*1024) {error=QStringLiteral("附件内容过多，请拆分后重试。");return false;}
        const QJsonObject result = QJsonDocument::fromJson(bytes).object();
        if (process.exitStatus()!=QProcess::NormalExit || process.exitCode()!=0 || result.value("status").toString()!="ok" || result.value("requestId").toString()!=id) {
            if (process.exitStatus()==QProcess::NormalExit && process.exitCode()==1 &&
                    result.value("requestId").toString()==id && result.value("failureKind").toString()=="source")
                infrastructureFailure=false;
            error = result.value("message").toString(QStringLiteral("附件生成失败。")); return false;
        }
        if (detail) {
            detail->rows=qint64(result.value("detailRows").toDouble());
            detail->sha=result.value("detailSha256").toString().toLatin1();
            if (detail->rows<1 || detail->sha.size()!=64 || !QFileInfo(detail->path).isFile()) {
                error=QStringLiteral("未生成完整发票明细，请重新尝试。");return false;
            }
        }
        html = result.value("html").toString();
        if(request.format=="docx"){
            if(result.value("nativeBlocks").toArray().isEmpty()){error=QStringLiteral("附件原表模型缺失，未使用HTML转写替代。");return false;}
            nativeBlocks=result.value("nativeBlocks").toArray();
        }
        if (!html.isEmpty()) infrastructureFailure=false;
        return !html.isEmpty();
    }
#ifdef CAISHUI_BUSINESS_ENGINE
    static bool NamedClosureSheet(const FinancialWorksheet& sheet){
        const auto key=[](QString text){return text.normalized(QString::NormalizationForm_KC).remove(QRegularExpression(QStringLiteral("[\\s：:（）()]")));};
        const QString name=key(sheet.Name());
        if(name.contains(QStringLiteral("利润表"))||name.contains(QStringLiteral("现金流量")))return false;
        if(name.contains(QStringLiteral("资产负债")))return true;
        for(int row=0;row<qMin(15,sheet.lastRow());++row)for(int col=0;col<sheet.lastColumn();++col)
            if(key(sheet.readText(row,col)).contains(QStringLiteral("资产负债表")))return true;
        return false;
    }
    static QList<QPair<QString,QString>> ClosureIdentities(const FinancialWorkbook& workbook){
        QList<QPair<QString,QString>> sources;
        bool hasNamed=false;for(int i=0;i<workbook.SheetCount();++i)hasNamed=hasNamed||NamedClosureSheet(*workbook.SheetAt(i));
        for(int i=0;i<workbook.SheetCount();++i){
            // Match Extract's named-balance precedence: an unnamed fallback
            // table ignored by the combined import cannot supply its identity.
            if(hasNamed&&!NamedClosureSheet(*workbook.SheetAt(i)))continue;
            // Ask the original closure reader which individual sheets can
            // supply balances; metadata never depends on financial Review.
            FinancialWorkbook single;single.AddSheet(*workbook.SheetAt(i));QMap<QString,double> values;QString error;
            if(!ClosureBalanceImport::Extract(single,values,error))continue;
            CWBB parsed;ParseCWTJ::GetZCFZB_Content(workbook.SheetAt(i),parsed.zcfzb,error);
            const QDate date=parsed.zcfzb.dateSSQEnd.isValid()?parsed.zcfzb.dateSSQEnd:parsed.zcfzb.dateBSRQ;
            sources.append(qMakePair(KnownCompany(parsed.zcfzb.strGS),date.toString(Qt::ISODate)));
        }
        return sources;
    }
    static QString InvoicePeriod(const InvoiceAnalysisResult& invoices) {
        QStringList dates; bool unknown = false;
        for (const auto& records : {invoices.purchaseRecords,invoices.salesRecords}) for (const auto& row : records) {
            QString text = row.issueDate.trimmed(); text.replace('/', '-'); text.replace('.', '-');
            text.replace(QStringLiteral("年"),"-"); text.replace(QStringLiteral("月"),"-"); text.remove(QStringLiteral("日"));
            // Exported invoice dates may include a local time. Accept the
            // complete timestamp only; never truncate junk or shift its day.
            const auto timestamp = QRegularExpression(QStringLiteral("^([0-9]{4}-[0-9]{1,2}-[0-9]{1,2})[ T]([0-9]{2}):([0-9]{2}):([0-9]{2})$")).match(text);
            if (timestamp.hasMatch() && QTime(timestamp.captured(2).toInt(), timestamp.captured(3).toInt(), timestamp.captured(4).toInt()).isValid())
                text = timestamp.captured(1);
            QDate date;
            for (const auto& format : {"yyyy-MM-dd","yyyy-M-d","yyyyMMdd"}) {
                date = QDate::fromString(text, format); if (date.isValid()) break;
            }
            if (date.isValid()) dates << date.toString("yyyy-MM-dd"); else unknown = true;
        }
        if (dates.isEmpty()) return QStringLiteral("未识别开票期间");
        std::sort(dates.begin(), dates.end());
        return dates.first()+QStringLiteral(" 至 ")+dates.last()+(unknown?QStringLiteral("（部分开票日期未识别）"):QString());
    }
    static ENUM_CWTJ_HY Industry(const QString& value) {
        const QMap<QString,ENUM_CWTJ_HY> options{{"consumer-retail",ehy_KXP_LSY},{"manufacturing",ehy_ZZY},
            {"real-estate",ehy_FDC},{"construction",ehy_JZGC},{"software-internet",ehy_RJ_HLW},{"life-services",ehy_SHFW},
            {"modern-services",ehy_XDFW},{"medical",ehy_YL},{"finance",ehy_JR},{"other",ehy_QT}};
        return options.value(value,ehy_QT);
    }
#endif
public:
    static QString NormalizeCompany(QString value) {
        value.remove(QRegularExpression(QStringLiteral("[\\s()（）]"))); return value.toLower();
    }
    static bool SamePeriod(const QString& financial, const QString& invoice) {
        if(financial.startsWith(QStringLiteral("多个期间")))return false;
        const auto match = QRegularExpression(QStringLiteral("(20[0-9]{2})[年/-]([0-9]{1,2})")).match(financial);
        if (!match.hasMatch()) return false;
        const QString month = match.captured(1) + '-' + QString("%1").arg(match.captured(2).toInt(),2,10,QLatin1Char('0'));
        return invoice.startsWith(month) && invoice.section(QStringLiteral(" 至 "),1,1).startsWith(month)
            && !invoice.contains(QStringLiteral("未识别"));
    }
    static IntegratedReportDraft Build(const IntegratedReportRequest& request,
            const std::shared_ptr<std::atomic<bool>>& cancelled = {}, const std::function<void(int)>& progress = {},
            WordExportDiagnostics::Error* prepareError=nullptr) {
        IntegratedReportDraft draft; draft.authorizationRevision = request.authorizationRevision;
        draft.authorizationIdentity=request.authorization;draft.inputToken=RequestToken(request);
        draft.hideCompany=request.hideCompany;
        if(request.format!="html"&&request.format!="docx"){draft.error=QStringLiteral("不支持的报告格式，请选择HTML或Word。");return draft;}
        QSet<QString> identityScopes;QSet<int> identityGroups;bool identityUnknown=false;
        for(const auto& value:request.sourceIdentities){const auto identity=value.toObject();const QString scope=identity.value("scope").toString(),direction=identity.value("direction").toString();const auto group=identity.value("group");
            if(scope.isEmpty()||(direction!="purchase"&&direction!="sales")||(!group.isNull()&&(!group.isDouble()||group.toDouble()!=group.toInt()||group.toInt()<0))){draft.error=QStringLiteral("资料主体核验记录无效，请重新导入完整资料。");return draft;}
            if(identity.value("conflict").toBool()){draft.error=QStringLiteral("上传资料存在不同本方企业税号，不能生成同一企业的综合报告。");return draft;}
            identityScopes.insert(scope);if(!group.isNull())identityGroups.insert(group.toInt());identityUnknown=identityUnknown||identity.value("unknown").toBool();
        }
        if(identityScopes.size()>1||identityGroups.size()>1){draft.error=QStringLiteral("资料身份批次或本方企业税号存在冲突，请重新核对完整资料；取消正文勾选不能跳过此核验。");return draft;}
        if(identityUnknown)draft.confirmationReasons<<QStringLiteral("部分上传发票缺少本方税号，主体尚未完全核验。请确认这些资料属于同一家企业。");
        const QStringList ids{"financial","tax","invoices","closure","equity"};
        const QStringList titles{QStringLiteral("财务状况分析报告"),QStringLiteral("税务风险评估报告"),QStringLiteral("进销项分析报告"),
            QStringLiteral("企业科目建议报告"),QStringLiteral("股权结构评估报告")};
        for (int i=0; i<5; ++i) {
            IntegratedReportSection section; section.id=ids[i]; section.title=titles[i];
            section.module=i<2?"financial-statements":i<3?"purchase-sales-invoices":"smart-tax";
            section.message=i<2||i==3?QStringLiteral("未上传可用财务报表。"):i<3?QStringLiteral("未上传进项或销项明细。"):QStringLiteral("未填写股权结构。");
            draft.sections << section;
        }
        QStringList financial; for (const QString& file : request.financialFiles) if (!file.isEmpty()) financial << file;
        const QStringList purchase=request.purchaseFiles.isEmpty()?QStringList{request.invoiceFiles.value(0)}:request.purchaseFiles;
        const QStringList sales=request.salesFiles.isEmpty()?QStringList{request.invoiceFiles.value(1)}:request.salesFiles;
        QStringList invoiceSources;for(const auto& path:purchase+sales)if(!path.isEmpty())invoiceSources<<path;
        const bool hasInvoices=!invoiceSources.isEmpty();
        for (const QString& module : QStringList{"financial-statements","purchase-sales-invoices","smart-tax"}) {
            bool used=module=="financial-statements"?!financial.isEmpty():module=="purchase-sales-invoices"?hasInvoices:(!financial.isEmpty()||request.includeEquity);
            for(const auto& item:request.attachments)used=used||item.module==module;
            if (used && Permitted(request,module)) draft.allowedModules << module;
        }
        if (!financial.isEmpty() && (Permitted(request,"financial-statements")||Permitted(request,"smart-tax"))) draft.checkedFiles += financial;
        if (hasInvoices && Permitted(request,"purchase-sales-invoices"))
            for (const QString& file : invoiceSources) if (!file.isEmpty()) draft.checkedFiles << file;
        for(const auto& item:request.attachments)if(Permitted(request,item.module)){
            if(!draft.checkedFiles.contains(item.path))draft.checkedFiles<<item.path;
            if(!item.originalPath.isEmpty()&&!draft.checkedFiles.contains(item.originalPath))draft.checkedFiles<<item.originalPath;
            for(const auto& path:item.originalPaths)if(!path.isEmpty()&&!draft.checkedFiles.contains(path))draft.checkedFiles<<path;
        }
        for(const auto& value:request.analysisSources){const auto mapping=value.toObject();if(!draft.checkedFiles.contains(mapping.value("path").toString()))continue;
            for(const auto& keys:QList<QPair<QString,QString>>{{"sourcePath","sourceSha256"},{"path","sha256"}}){const QString path=mapping.value(keys.first).toString(),expected=mapping.value(keys.second).toString();QFile file(path);QCryptographicHash hash(QCryptographicHash::Sha256);
                if(expected.size()!=64||!file.open(QIODevice::ReadOnly)||!hash.addData(&file)||QString::fromLatin1(hash.result().toHex())!=expected){draft.error=QStringLiteral("原资料或工作表分析副本已改变，请重新导入并核对。");return draft;}if(!draft.checkedFiles.contains(path))draft.checkedFiles<<path;
            }
        }
        if (!Active(request,draft,cancelled)) { draft.error=QStringLiteral("资料或授权已失效，请重新生成。"); return draft; }
        for(const auto& item:request.attachments)if(draft.checkedFiles.contains(item.path)&&!item.snapshotHash.isEmpty()){
            QFile file(item.path);QCryptographicHash hash(QCryptographicHash::Sha256);
            if(!file.open(QIODevice::ReadOnly)||!hash.addData(&file)||QString::fromLatin1(hash.result().toHex())!=item.snapshotHash){
                draft.error=QStringLiteral("导入资料的冻结副本已改变，请重新导入。");return draft;
            }
        }
        for(auto it=request.sourceFingerprints.begin();it!=request.sourceFingerprints.end();++it)if(draft.checkedFiles.contains(it.key())){
            QFile source(it.key());QCryptographicHash hash(QCryptographicHash::Sha256);
            if(!source.open(QIODevice::ReadOnly)||!hash.addData(&source)||QString::fromLatin1(hash.result().toHex())!=it.value()){
                draft.error=QStringLiteral("导入后的原资料已改变，请重新导入并核对。");return draft;
            }
        }
        QMap<QString,QString> unavailable;
        draft.fingerprint=Fingerprint(draft.checkedFiles,&unavailable);
        if (!Active(request,draft,cancelled)) { draft.error=QStringLiteral("资料或授权已失效，请重新生成。"); return draft; }
        const bool useFinancial=request.includeFinancial||request.includeTax;
        const bool needsParameters=(!financial.isEmpty()&&(useFinancial||request.includeClosure))||(hasInvoices&&request.includeInvoices);
        if (needsParameters && !request.parameters.IsComplete()) { draft.error=QStringLiteral("请完整核对分析参数。"); return draft; }
        draft.context=needsParameters?request.parameters.Summary():QStringLiteral("按本次选择的内容生成；上传资料保留在附件。");
        QString financialCompany, financialPeriod, invoiceCompany, invoicePeriod;
        QList<QPair<QString,QString>> closureSources;
        QTemporaryDir staging;
        if (!staging.isValid()) { draft.error=QStringLiteral("无法创建报告临时目录。"); return draft; }
        if (progress) progress(0);
        if (!financial.isEmpty()&&useFinancial) {
            if (!Permitted(request,"financial-statements")) {
                for (int i=0;i<2;++i) Fail(draft.sections[i],QStringLiteral("当前账号未授权财税体检。"),"denied");
            } else if(!InitialFailure(financial,unavailable).isEmpty()){
                for(int i=0;i<2;++i)Fail(draft.sections[i],InitialFailure(financial,unavailable));
            } else {
#ifdef CAISHUI_BUSINESS_ENGINE
                LegacyBusinessAnalysisAdapter adapter(staging.path());
                const AnalysisReviewResult review=adapter.Review("financial-statements",financial,request.parameters);
                if (!review.succeeded) for (int i=0;i<2;++i) Fail(draft.sections[i],review.message);
                else {
                    financialCompany=KnownCompany(review.summary.company); financialPeriod=review.summary.period;
                    for (int i=0;i<2;++i) {
                        if((i==0&&!request.includeFinancial)||(i==1&&!request.includeTax))continue;
                        if (!Active(request,draft,cancelled)) break;
                        AnalysisExportRequest output; output.analysisId=review.summary.analysisId;
                        output.reportType=ids[i]; output.format="html"; output.appearance=request.parameters.reportAppearance; output.hideCompanyName=request.hideCompany;
                        HistoricalReportBlocks::Scope blocks;
                        const auto result=adapter.Export("financial-statements",output);
                        const QString html=result.succeeded?ReadHtml(result.reportPath):QString();
                        if (!html.isEmpty()) Ready(draft.sections[i],html,financialCompany,financialPeriod);
                        else Fail(draft.sections[i],result.message.isEmpty()?QStringLiteral("无法读取生成的HTML。"):result.message);
                    }
                }
#else
                for (int i=0;i<2;++i) Fail(draft.sections[i],QStringLiteral("当前UI壳未启用财务报表引擎，请使用完整业务版。"));
#endif
            }
        }
        if (progress) progress(2);
        if (hasInvoices&&request.includeInvoices) {
            if (!Permitted(request,"purchase-sales-invoices")) for (int i=2;i<3;++i) Fail(draft.sections[i],QStringLiteral("当前账号未授权票据处理。"),"denied");
            else if(!InitialFailure(invoiceSources,unavailable).isEmpty())for(int i=2;i<3;++i)Fail(draft.sections[i],InitialFailure(invoiceSources,unavailable));
            else {
#ifdef CAISHUI_BUSINESS_ENGINE
                InvoiceAnalysisResult invoices; InvoiceImportController importer; QString error;
                const bool batch=!request.purchaseFiles.isEmpty()||!request.salesFiles.isEmpty();
                const bool imported=batch?ReportInvoiceBatch::Read(purchase,sales,request.parameters.Summary(),[&]{return Active(request,draft,cancelled);},invoices,error)
                    :importer.ImportAndAnalyze(request.invoiceFiles.value(0),request.invoiceFiles.value(1),request.parameters.Summary(),invoices,error);
                if (!imported) {
                    for (int i=2;i<3;++i) Fail(draft.sections[i],error);
                } else {
                    invoiceCompany=KnownCompany(invoices.companyName); invoicePeriod=InvoicePeriod(invoices);
                    if (request.hideCompany && !invoiceCompany.isEmpty()) {
                        const QString masked=AnalysisDisplayCompany(invoiceCompany,true); invoices.companyName=masked;
                        for (auto* records : {&invoices.purchaseRecords,&invoices.salesRecords}) for (auto& row : *records) {
                            if (NormalizeCompany(row.buyerName)==NormalizeCompany(invoiceCompany)) row.buyerName=masked;
                            if (NormalizeCompany(row.sellerName)==NormalizeCompany(invoiceCompany)) row.sellerName=masked;
                        }
                    }
                    QString html;
                    if (HistoricalInvoiceRenderer::Build(invoices,Industry(request.parameters.industry),html,error)) Ready(draft.sections[2],html,invoiceCompany,invoicePeriod);
                    else Fail(draft.sections[2],error);

                }
#else
                for (int i=2;i<3;++i) Fail(draft.sections[i],QStringLiteral("当前UI壳未启用票据引擎，请使用完整业务版。"));
#endif
            }
        }
        if (progress) progress(4);
        if (!financial.isEmpty()&&request.includeClosure) {
            if (!Permitted(request,"smart-tax")) Fail(draft.sections[3],QStringLiteral("当前账号未授权智能算税。"),"denied");
            else if(!InitialFailure(financial,unavailable).isEmpty())Fail(draft.sections[3],InitialFailure(financial,unavailable));
            else {
#ifdef CAISHUI_BUSINESS_ENGINE
                BusinessWorkbookReader reader; FinancialWorkbook combined; QString error; bool valid=true;
                for (const QString& path : financial) {
                    FinancialWorkbook workbook;
                    if (!Active(request,draft,cancelled) || !reader.Read(path,workbook,error)) { valid=false; break; }
                    for(int i=0;i<workbook.SheetCount();++i) combined.AddSheet(*workbook.SheetAt(i));
                }
                SmartTaxRequest closure; closure.scenarioId="company-closure";
                if (valid) valid=ClosureBalanceImport::Extract(combined,closure.values,error);
                if (valid) {
                    closureSources=ClosureIdentities(combined);
                    QStringList companies,periods;bool unknownCompany=closureSources.isEmpty(),unknownPeriod=closureSources.isEmpty();
                    for(const auto& source:closureSources){
                        if(source.first.isEmpty())unknownCompany=true;else if(!companies.contains(source.first))companies<<source.first;
                        if(source.second.isEmpty())unknownPeriod=true;else if(!periods.contains(source.second))periods<<source.second;
                    }
                    const QString closureCompany=unknownCompany||companies.size()!=1?QString():companies.first();
                    const QString closurePeriod=unknownPeriod?QStringLiteral("资产负债表期末（期间未识别）"):periods.size()==1?periods.first():QStringLiteral("多个期间：")+periods.join(QStringLiteral("、"));
                    closure.values["taxpayer"]=request.parameters.taxpayerType=="general"?1:0;
                    closure.values["enterprise"]=request.parameters.enterpriseSize=="high-tech"?1:request.parameters.enterpriseSize=="general"?2:0;
                    closure.values["region"]=request.parameters.region=="urban"?0:request.parameters.region=="town"?1:2;
                    const auto result=SmartTaxEngine::Calculate(closure);
                    if (result.ok) Ready(draft.sections[3],result.reportHtml,closureCompany,closurePeriod);
                    else Fail(draft.sections[3],result.error,result.errorField=="totalAssets"||result.errorField=="totalLiabilities"?"inapplicable":"error");
                } else Fail(draft.sections[3],error.isEmpty()?QStringLiteral("无法提取注销期末余额。"):error);
#else
                Fail(draft.sections[3],QStringLiteral("当前UI壳未启用财报读取组件，请使用完整业务版。"));
#endif
            }
        }
        QString company=request.company.trimmed();QStringList identifiedCompanies{financialCompany,invoiceCompany};identifiedCompanies<<request.sourceCompanies;
        for(const auto& source:closureSources)identifiedCompanies<<source.first;
        for(const QString& identified:identifiedCompanies)if(!identified.isEmpty()){
            if(!company.isEmpty() && NormalizeCompany(company)!=NormalizeCompany(identified)){
                draft.error=QStringLiteral("财务报表、发票或填写的企业名称不一致，不能合并为同一企业报告。");return draft;
            }
            company=identified;
        }
        if (progress) progress(5);
        const bool hasFinancialChapter=draft.sections[0].status=="ready"||draft.sections[1].status=="ready"||draft.sections[3].status=="ready";
        const bool hasInvoiceChapter=draft.sections[2].status=="ready";
        if(hasFinancialChapter&&hasInvoiceChapter){
            bool unknownCompany=invoiceCompany.isEmpty();QStringList mismatchedPeriods;
            for(int i:{0,1,3})if(draft.sections[i].status=="ready"){
                const auto& section=draft.sections[i];unknownCompany=unknownCompany||section.company.isEmpty();
                if(!SamePeriod(section.period,invoicePeriod) && !mismatchedPeriods.contains(section.period))mismatchedPeriods<<section.period;
            }
            if(unknownCompany)draft.confirmationReasons<<QStringLiteral("部分资料未能识别企业名称，请确认这些资料属于同一家企业。");
            for(const QString& period:mismatchedPeriods)draft.confirmationReasons<<QStringLiteral("财报／注销期间：%1；发票期间：%2。请确认这些不同期间／口径的资料用于同一份综合报告。")
                .arg(period.isEmpty()?QStringLiteral("未识别"):period,invoicePeriod.isEmpty()?QStringLiteral("未识别"):invoicePeriod);
        }
        if (request.includeEquity) {
            if (!Permitted(request,"smart-tax")) Fail(draft.sections[4],QStringLiteral("当前账号未授权智能算税。"),"denied");
            else {
                SmartTaxRequest equity; equity.scenarioId="equity-structure"; equity.values["targetType"]=request.targetType; equity.shareholders=request.shareholders;
                const auto result=SmartTaxEngine::Calculate(equity);
                if (result.ok) Ready(draft.sections[4],result.reportHtml,company,QStringLiteral("本次手工填写的股权结构"));
                else Fail(draft.sections[4],result.error);
            }
        }
        if (!Active(request,draft,cancelled) || Fingerprint(draft.checkedFiles)!=draft.fingerprint) {
            draft.error=QStringLiteral("输入文件或授权已改变，本次结果作废，请重新生成。"); return draft;
        }
        draft.company=company.isEmpty()?QStringLiteral("企业名称未提供／未识别"):AnalysisDisplayCompany(company,request.hideCompany);
        for(auto& section:draft.sections){
            for(const QString& file:request.financialFiles+request.invoiceFiles)if(!file.isEmpty()){
                for(const QString& path:{file,QFileInfo(file).absoluteFilePath(),QDir::toNativeSeparators(QFileInfo(file).absoluteFilePath())})
                    section.message.replace(path,QStringLiteral("所选资料"));
            }
            section.message.replace(staging.path(),QStringLiteral("报告临时目录"));
            section.message.replace(QDir::toNativeSeparators(staging.path()),QStringLiteral("报告临时目录"));
        }
        IntegratedReportSection summary=draft.sections[0], score=draft.sections[1];
        summary.id="summary";summary.title=QStringLiteral("经营优势与亮点");
        score.id="health";score.title=QStringLiteral("税务健康度得分");
        for(int index=0;index<2;++index){
            auto& moved=index==0?summary:score;auto& original=draft.sections[index];
            if(original.status=="ready"){
                QString remainder,fragment,error;
                if(!IntegratedReportBlocks::Split(original.html,index==0?"financial-summary":"tax-score",remainder,fragment,error)){
                    draft.error=error;return draft;
                }
                original.html=remainder;moved.html=fragment;
            }
        }
        auto& closure=draft.sections[3];
        // Title replacements are scoped to this report-center copy only.
        closure.html.replace(QStringLiteral("企业注销清账分析报告"),QStringLiteral("企业科目建议报告"));
        draft.sections.prepend(score);draft.sections.prepend(summary);
        if (progress) progress(6);
        IntegratedReportSection appendix;appendix.id="appendix";appendix.title=QStringLiteral("附件：上传资料与数据表");
        appendix.company=company;appendix.period=QStringLiteral("各上传文件原资料期间，见所属分析章节");
        QString attachment=QStringLiteral("<!doctype html><html lang='zh-CN'><head><meta charset='utf-8'><style>body{margin:24px;font:14px/1.35 'Microsoft YaHei',sans-serif;color:#17212b}h1,h2{color:#163a5f}section{margin:24px 0}.source-table{overflow:auto;max-width:100%}table{border-collapse:collapse;font-variant-numeric:tabular-nums}td,th{border:1px solid #c7d9ee;padding:3px 5px;min-width:54px;vertical-align:top;white-space:pre-wrap}th{background:#edf4fb}td:first-child,th:first-child{min-width:24px;width:36px;padding:3px;text-align:center}td{max-width:420px;overflow-wrap:anywhere}.cell-format{display:block;font-size:11px;color:#596572}code{white-space:pre-wrap}a:focus-visible,.source-table:focus-visible{outline:2px solid #1768b3}@media print{.source-table{overflow:visible}thead{display:table-header-group}tr{break-inside:avoid}}</style></head><body>");
        QStringList allFiles;
        if(request.attachments.isEmpty()){for(const QString& path:request.financialFiles+request.invoiceFiles)if(!path.isEmpty()&&!allFiles.contains(path))allFiles<<path;}
        else for(const auto& item:request.attachments)if(!item.path.isEmpty()&&!allFiles.contains(item.path))allFiles<<item.path;
        int goodFiles=0,failedFiles=0;
        const bool word=request.format=="docx";
        WordInvoiceAppendix::Budget invoiceBudget(word?50000:200000);
        const auto detailId=QUuid::createUuid().toString().remove('-').mid(1,16);
        if (hasInvoiceChapter && request.includeInvoices) {
            for (const auto& item : request.invoiceTableNotices) {
                const auto reason=item.toObject().value("reason").toString();
                if (reason.isEmpty()) continue;
                draft.confirmationReasons<<reason;
                attachment+="<p>"+reason.toHtmlEscaped()+"</p>";
                if (word) appendix.nativeWordBlocks.append(QJsonObject{{"kind","paragraph"},{"text",reason}});
            }
        }
        std::unique_ptr<WordRenderLocation> wordLocation;
        std::unique_ptr<WordExportWorkspace> wordWorkspace;
        QProcessEnvironment wordEnvironment;
        for(int fileIndex=0;fileIndex<allFiles.size();++fileIndex){
            if(!Active(request,draft,cancelled)){draft.error=QStringLiteral("附件读取已取消或授权失效。");return draft;}
            const QString path=allFiles[fileIndex];
            QString role=request.financialFiles.contains(path)?QStringLiteral("财务资料"):QStringLiteral("发票资料");QString originalName=QFileInfo(path).fileName();
            for(const auto& item:request.attachments)if(item.path==path){role=item.invoice?QStringLiteral("发票资料"):QStringLiteral("财务资料");originalName=item.name;}
            const QString name=request.hideCompany?role+QString::number(fileIndex+1):originalName;
            attachment+="<section class='source-file'><h1>"+name.toHtmlEscaped()+"</h1><p>"+role+"</p>";
            if(request.format=="docx"){
                appendix.nativeWordBlocks.append(QJsonObject{{"kind","heading"},{"level",2},{"text",name},{"anchor",""}});
                appendix.nativeWordBlocks.append(QJsonObject{{"kind","paragraph"},{"text",role}});
            }
            // Oversized invoice tables get bounded previews. Their complete
            // projected values remain private until the user confirms delivery.
            ReportInvoiceFile detail;
            bool split=false;
            if (draft.checkedFiles.contains(path) && !unavailable.contains(path)) {
                for (const auto& item : request.attachments) {
                    if (item.path==path && item.invoice && !invoiceBudget.include(item.invoiceAppendixCells)) {
                        split=true;
                        break;
                    }
                }
            }
            if (split) {
                if (!draft.detailStorage) draft.detailStorage=std::make_shared<QTemporaryDir>();
                if (!draft.detailStorage->isValid()) {
                    if (prepareError) *prepareError=WordExportDiagnostics::Storage;
                    draft.error=QStringLiteral("无法准备发票明细，请检查临时目录和可用空间。");return draft;
                }
                detail.name=QStringLiteral("发票明细_%1_%2.xlsx").arg(detailId).arg(fileIndex+1);
                detail.path=draft.detailStorage->filePath(detail.name);
            }
            if (request.format=="docx" && !wordWorkspace && draft.checkedFiles.contains(path) && !unavailable.contains(path)) {
                wordLocation.reset(new WordRenderLocation);
                if (!wordLocation->path().isEmpty()) {
                    for (const auto& previous : wordLocation->alternateCleanupRoots()) WordExportWorkspace::Reap(QDir(previous));
                    wordWorkspace.reset(new WordExportWorkspace(wordLocation->path()));
                }
                if (!wordWorkspace || !wordWorkspace->isValid()) {
                    if (prepareError) *prepareError=WordExportDiagnostics::Storage;
                    draft.error=WordExportDiagnostics::RetryMessage();
                    return draft;
                }
                wordEnvironment=QProcessEnvironment::systemEnvironment();
                wordEnvironment.insert("TEMP",wordWorkspace->path());
                wordEnvironment.insert("TMP",wordWorkspace->path());
            }
            QString content,error;QJsonArray nativeContent;bool ok=false,infrastructureFailure=false;
            if(!draft.checkedFiles.contains(path))error=QStringLiteral("未获资料所属模块授权，未读取此文件。");
            else if(unavailable.contains(path))error=unavailable.value(path);
            else if(QFileInfo(path).suffix().compare("pdf",Qt::CaseInsensitive)==0){
#ifdef CAISHUI_BUSINESS_ENGINE
                PdfiumFinancialWorkbookReader reader;FinancialWorkbook workbook;
                if(reader.Read(path,workbook,error,wordEnvironment,infrastructureFailure)){
                    content.clear();
                    for(int sheetIndex=0;sheetIndex<workbook.SheetCount();++sheetIndex){
                        const auto* sheet=workbook.SheetAt(sheetIndex);
                        QString sheetName=sheet->Name();if(request.hideCompany&&!company.isEmpty())sheetName.replace(company,QStringLiteral("****公司"));
                        content+="<h2>"+sheetName.toHtmlEscaped()+"</h2><div class='source-table' tabindex='0'><table data-business-header='true'>";
                        const int tableHeaderPosition=content.size();
                        if(request.format=="docx")nativeContent.append(QJsonObject{{"kind","heading"},{"level",3},{"text",sheetName},{"anchor",""}});
                        QJsonArray nativeRows;
                        for(int row=0;row<sheet->lastRow();++row){
                            content+="<tr><th>"+QString::number(row+1)+"</th>";
                            QJsonArray nativeRow;nativeRow.append(QJsonObject{{"text",QString::number(row+1)},{"header",true}});
                            for(int col=0;col<sheet->lastColumn();++col){
                                QString value=sheet->cellType(row,col)==FinancialCellNumber?ReportAppendixLayout::Number(sheet->readNumber(row,col)):sheet->readText(row,col);
                                if(request.hideCompany&&!company.isEmpty())value.replace(company,QStringLiteral("****公司"));
                                content+="<td>"+value.toHtmlEscaped()+"</td>";
                                nativeRow.append(QJsonObject{{"text",value}});
                            }
                            content+="</tr>";
                            nativeRows.append(nativeRow);
                            if(content.size()>40*1024*1024 || !Active(request,draft,cancelled)){error=QStringLiteral("PDF附件超过范围或已取消，未截断展示。");break;}
                        }
                        const auto headers=ReportAppendixLayout::RepeatHeaders(nativeRows);QString header="<thead>";
                        for(const auto& row:headers){header+="<tr>";for(const auto& label:row.toArray())header+="<th>"+label.toObject().value("text").toString().toHtmlEscaped()+"</th>";header+="</tr>";}
                        header+="</thead>";content.insert(tableHeaderPosition,header);
                        for(int row=headers.size()-1;row>=0;--row)nativeRows.prepend(headers[row]);
                        content+="</table></div>";if(!error.isEmpty())break;
                        if(request.format=="docx")nativeContent.append(QJsonObject{{"kind","table"},{"rows",nativeRows},{"sourceAppendix",true},{"repeatHeaderRows",headers.size()}});
                    }
                    ok=error.isEmpty();
                }
#else
                error=QStringLiteral("当前UI壳未启用PDF资料读取。");
#endif
            }else ok=ReadAppendix(request,draft,cancelled,path,company,wordEnvironment,content,nativeContent,error,
                                   infrastructureFailure,split?&detail:nullptr,draft.details.size()<8?10:0);
            if (split && ok) {
                draft.details.append(detail);
                const auto notice=QStringLiteral("本文件的发票明细共 %1 行。报告仅展示预览，全部明细按报告的 11 列另存到同目录的 %2。").arg(detail.rows).arg(detail.name);
                attachment+="<p>"+notice.toHtmlEscaped()+"</p>";
                if (word) appendix.nativeWordBlocks.append(QJsonObject{{"kind","paragraph"},{"text",notice}});
            }
            if (split && !ok && !word && error.isEmpty()) error=QStringLiteral("发票明细保存失败，请重新尝试。");
            if (request.format=="docx" && infrastructureFailure) {
                if (prepareError) *prepareError=WordExportDiagnostics::Conversion;
                draft.error=WordExportDiagnostics::RetryMessage();
                return draft;
            }
            if(ok){attachment+=content;++goodFiles;if(request.format=="docx")for(const auto& block:nativeContent)appendix.nativeWordBlocks.append(block);}
            else{attachment+="<p class='source-error'>"+error.toHtmlEscaped()+"</p>";++failedFiles;if(request.format=="docx")appendix.nativeWordBlocks.append(QJsonObject{{"kind","paragraph"},{"text",error}});}
            attachment+="</section>";
            if(attachment.size()>60*1024*1024){draft.error=QStringLiteral("完整附件超过支持范围，请缩小明细范围后重试。");return draft;}
        }
        if (!draft.details.isEmpty()) {
            draft.confirmationReasons<<QStringLiteral("有 %1 份发票明细较大。报告中显示预览，按报告的 11 列另存 Excel 到报告所在文件夹。分析范围不变。明细可能包含发票号码和税号，请妥善保管。").arg(draft.details.size());
        }
        draft.missingAttachments=failedFiles>0;
        if (failedFiles && !request.attachments.isEmpty()) {
            draft.confirmationReasons<<QStringLiteral("有 %1 份附件无法完整展示。继续将只保留可用部分，如需完整资料，请取消并检查原文件。").arg(failedFiles);
        }
        attachment+="</body></html>";
        if(!allFiles.isEmpty()){
            appendix.html=attachment;
            appendix.status=goodFiles?(failedFiles?"partial":"ready"):"error";
            appendix.message=QStringLiteral("完整读取 %1 / %2 个文件；%3 个文件未能展示，原因列于附件。").arg(goodFiles).arg(allFiles.size()).arg(failedFiles);
            if (!draft.details.isEmpty()) appendix.message+=QStringLiteral("其中 %1 份发票明细另存为 Excel。").arg(draft.details.size());
        }else appendix.message=QStringLiteral("本次未上传数据文件，股权信息为手工填写。");
        if(!allFiles.isEmpty())draft.sections<<appendix;
        const QMap<QString,bool> selected{{"summary",request.includeFinancial},{"financial",request.includeFinancial},
            {"health",request.includeTax},{"tax",request.includeTax},{"invoices",request.includeInvoices},
            {"closure",request.includeClosure},{"equity",request.includeEquity}};
        for(int i=draft.sections.size()-1;i>=0;--i)if(selected.contains(draft.sections[i].id)&&!selected.value(draft.sections[i].id))draft.sections.removeAt(i);
        IntegratedReportSection exchange;exchange.id="exchange";exchange.title=QStringLiteral("客户日常交流");exchange.status="template";
        exchange.company=company;exchange.period=QStringLiteral("由用户填写");
        QFile exchangeTemplate(":/report-center/exchange.html");
        if(!exchangeTemplate.open(QIODevice::ReadOnly)){draft.error=QStringLiteral("客户交流模板缺失。");return draft;}
        exchange.html=QString::fromUtf8(exchangeTemplate.readAll());draft.sections<<exchange;
        if(!Active(request,draft,cancelled)||Fingerprint(draft.checkedFiles)!=draft.fingerprint){draft.error=QStringLiteral("输入文件或授权已改变，本次结果作废。");return draft;}
        IntegratedReportDocument::Build(draft,draft.error);
        if (!WordExportHandoff::HtmlFits(draft.document)) { draft.document.clear(); draft.error=QStringLiteral("综合报告超过128MB，请缩小明细范围后重试。"); }
        return draft;
    }
    static bool Publish(const IntegratedReportRequest& request, const IntegratedReportDraft& draft, const QString& destination,
                        const std::shared_ptr<std::atomic<bool>>& cancelled, QString& error, bool confirmed=false) {
        QElapsedTimer elapsed;elapsed.start();
        auto log=[&](WordExportDiagnostics::Error code){if(request.format=="docx")WordExportDiagnostics::Record(WordExportDiagnostics::Prepare,elapsed.elapsed(),code);};
        if(!draft.confirmationReasons.isEmpty()&&!confirmed){log(WordExportDiagnostics::Input);error=QStringLiteral("尚未确认企业及资料期间，未保存报告。");return false;}
        if (!draft.error.isEmpty() || draft.document.isEmpty() || RequestToken(request)!=draft.inputToken || !Active(request,draft,cancelled) || Fingerprint(draft.checkedFiles)!=draft.fingerprint) {
            log(WordExportDiagnostics::Input);error=QStringLiteral("结果、文件或授权已失效，未保存报告。"); return false;
        }
        if (QFileInfo::exists(destination) || !QDir().mkpath(QFileInfo(destination).absolutePath())) { log(WordExportDiagnostics::Storage);error=QStringLiteral("报告目标已存在或目录不可写。"); return false; }
        const auto valid=[&] {return Active(request,draft,cancelled);};
        const auto mayCommit=[&] {
            return valid() && Fingerprint(draft.checkedFiles)==draft.fingerprint && valid();
        };
        const auto prepareDetails=[&](ReportInvoiceOutput& output,const QDir* job) {
            return output.prepare(draft.details,destination,valid,job);
        };
        QByteArray bytes;
        if(request.format=="docx"){
            const QJsonArray* sourceTables=nullptr;for(const auto& section:draft.sections)if(section.id=="appendix")sourceTables=&section.nativeWordBlocks;
            bool hasSource=!request.attachments.isEmpty();for(const auto& path:request.financialFiles+request.invoiceFiles+request.purchaseFiles+request.salesFiles)hasSource=hasSource||!path.isEmpty();
            if(hasSource&&!sourceTables){log(WordExportDiagnostics::Input);error=QStringLiteral("Word附件章节缺失，未保存不完整报告。");return false;}
            const auto active=[&]{return Active(request,draft,cancelled);};
            if(IntegratedWordRenderer::Publish(draft.document,sourceTables,destination,active,mayCommit,
                        draft.details.isEmpty()?IntegratedWordRenderer::PrepareDetails{}:IntegratedWordRenderer::PrepareDetails(prepareDetails))){
                return true;
            }
            error=WordExportDiagnostics::RetryMessage();return false;
        }else if(request.format=="html")bytes=draft.document.toUtf8();
        else{error=QStringLiteral("不支持的报告格式。");return false;}
        if(!Active(request,draft,cancelled)||Fingerprint(draft.checkedFiles)!=draft.fingerprint){error=QStringLiteral("输入或授权已改变，未发布报告。");return false;}
        QTemporaryFile output(destination+".XXXXXX");
        if (!output.open()) { error=QStringLiteral("无法创建报告文件。"); return false; }
        for (int offset=0;offset<bytes.size();offset+=256*1024) {
            const int length=qMin(256*1024,bytes.size()-offset);
            if (!Active(request,draft,cancelled) || output.write(bytes.constData()+offset,length)!=length) {
                error=QStringLiteral("已取消或报告写入失败，未发布报告。"); return false;
            }
        }
        if (!output.flush() || !Active(request,draft,cancelled) || Fingerprint(draft.checkedFiles)!=draft.fingerprint) { error=QStringLiteral("输入或授权已改变，未发布报告。"); return false; }
        output.close();
        ReportInvoiceOutput outputDetails;
        if (!mayCommit() || !prepareDetails(outputDetails,nullptr) || (!draft.details.isEmpty() && !mayCommit()) || !output.rename(destination)) { error=QStringLiteral("无法保存完整报告及附件，请检查目标目录、文件占用和剩余空间。"); return false; }
        outputDetails.retain();
        output.setAutoRemove(false); return true;
    }
};
#endif
