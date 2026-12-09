#ifndef CONTENTSYNC_H
#define CONTENTSYNC_H
#include "contentcatalog.h"
#include "accountclient.h"
#include "accounttransport.h"
#include "minimumwagecatalog.h"
#include "socialcontribution.h"
#include "deductionitems.h"
#include "taxparametercatalog.h"
#include <QBuffer>
#include <QImageReader>
#include <QEventLoop>
#include <QLockFile>
#include <QProgressDialog>
#include <memory>

inline bool PublicContentKeysOnly(const ContentCatalog::Snapshot& snapshot)
{
    for(auto it=snapshot.entries.constBegin();it!=snapshot.entries.constEnd();++it)
        if(it.key()!="support-config" && it.key()!="support-qr" && it.key()!="support-logo")return false;
    return true;
}

inline bool ValidateWorkspaceContent(const ContentCatalog::Snapshot& candidate)
{
    const auto previous=ContentCatalog::Current();
    ContentCatalog::Current()=candidate;
    bool schemaOk=true;
    for(auto it=candidate.entries.constBegin();it!=candidate.entries.constEnd();++it) {
        if(!ContentCatalog::Available(it.value()))continue;
        const QString kind=it.value().value("kind").toString();
        if(kind=="media") {
            QImageReader reader(ContentCatalog::Path(it.key()));const auto size=reader.size();
            if(size.width()<=0 || size.height()<=0 || size.width()>8192 || size.height()>8192
                || qint64(size.width())*size.height()>24000000 || reader.read().isNull())schemaOk=false;
        } else if(kind!="contract") {
            QFile file(ContentCatalog::Path(it.key()));QJsonParseError parse;
            if(!file.open(QIODevice::ReadOnly))schemaOk=false;
            else if(!QJsonDocument::fromJson(file.readAll(),&parse).isObject() || parse.error!=QJsonParseError::NoError)schemaOk=false;
        }
        if(it.key()=="minimum-wage") {MinimumWageCatalog catalog;if(!catalog.Load())schemaOk=false;}
        if(it.key()=="social-contribution") {QList<SocialContributionRules> rows;if(!SocialContribution::Load(&rows,nullptr))schemaOk=false;}
        if(it.key()=="deduction-items" && !DeductionItems::Load().IsValid())schemaOk=false;
        if(it.key()=="tax-parameters") {TaxParameterCatalog catalog;if(!catalog.Load())schemaOk=false;}
    }
    ContentCatalog::Current()=previous;
    return schemaOk;
}

inline bool SyncWorkspaceContent(AccountClient& client,const QString& directory,QString* error,bool publicOnly=false,
                                 const QString& previousDirectory=QString())
{
    error->clear();
    const QString scope=publicOnly?QStringLiteral("public"):client.ContentScope();
    const QString permissions=publicOnly?QString():client.ContentPermissions();
    const auto unavailable=[&](const QString& reason) {
        ContentCatalog::Snapshot blocked;blocked.allowBundledFallback=false;
        blocked.notice=reason+QStringLiteral(" 暂无可用资料，仅限制依赖这些资料的操作。请下次联网登录时重试。");
        ContentCatalog::Current()=blocked;*error=blocked.notice;return false;
    };
    if(!publicOnly && (!client.HasSession() || client.Info().value("account_id").toString().isEmpty()))
        return unavailable(QStringLiteral("尚未完成联网登录验证。"));
    // Routine manifest/cache verification is silent. Show activity only when
    // an authenticated workspace really needs new or repaired content.
    std::unique_ptr<QProgressDialog> progress;
    auto fetch=[&](const QString& path,AccountReply* reply) {
        for(int attempt=0;attempt<3;++attempt) {
            std::unique_ptr<AccountTransport> request(client.ContentRequest(path,nullptr));
            if(!request)return false;
            QEventLoop wait;
            QObject::connect(request.get(),&QThread::finished,&wait,&QEventLoop::quit);
            request->start();wait.exec();request->wait();*reply=request->reply;
            if(reply->status!=429)return reply->error.isEmpty() && reply->status==200 && !client.MustReopen();
            if(attempt==2 || client.MustReopen())return false;
            QEventLoop delay;QTimer::singleShot(qBound(1,reply->retryAfter,10)*1000,&delay,&QEventLoop::quit);delay.exec();
        }
        return false;
    };
    AccountReply manifest;
    if(!fetch(publicOnly?"/api/v2/content/public":"/api/v2/content/manifest",&manifest)) {
        ContentCatalog::Snapshot cached;
        // Explicit denial never authorizes cached server content.
        QString cacheDirectory=directory;
        if (!QFile::exists(ContentCatalog::CachePointer(directory,scope)) && !previousDirectory.isEmpty())
            cacheDirectory=previousDirectory;
        if(manifest.status!=401 && manifest.status!=403 && !client.MustReopen()
            && ContentCatalog::LoadVerifiedCache(cacheDirectory,scope,&cached,permissions)
            && (!publicOnly || PublicContentKeysOnly(cached)) && ValidateWorkspaceContent(cached)) {
            ContentCatalog::Current()=cached;
            ContentCatalog::Current().notice=QStringLiteral("资料同步暂不可用，正在使用已校验缓存，版本 %1；本次登录内保持不变。").arg(ContentCatalog::VersionId().left(12));
            return true;
        }
        return unavailable(QStringLiteral("资料同步失败。"));
    }
    ContentCatalog::Snapshot candidate;
    if(!ContentCatalog::ParseManifest(manifest.body,&candidate)) {
        return unavailable(QStringLiteral("后台资料清单无效。"));
    }
    candidate.directory=directory;
    if(publicOnly && !PublicContentKeysOnly(candidate))return unavailable(QStringLiteral("公开资料包含不支持的项目。"));
    // Record an observed manifest before downloads: an unavailable/new version
    // must never fall back to an older cached publication on the next login.
    if(!ContentCatalog::SaveManifest(directory,scope,manifest.body,permissions))
        return unavailable(QStringLiteral("无法保存资料版本，请检查本机磁盘空间。"));
    qint64 total=0;
    for(auto it=candidate.entries.constBegin();it!=candidate.entries.constEnd();++it) {
        const auto entry=it.value();
        if(!ContentCatalog::Available(entry,candidate.selectedOn))continue;
        total+=entry.value("bytes").toInt();
        if(total>128*1024*1024)return unavailable(QStringLiteral("资料总量超过限制。"));
        const QString digest=entry.value("sha256").toString();
        const auto verified=[&](const QString& source) {
            QFile file(source+"/"+digest);
            if (!file.open(QIODevice::ReadOnly) || file.size()!=entry.value("bytes").toInt()) return false;
            QCryptographicHash hash(QCryptographicHash::Sha256);
            return hash.addData(&file) && hash.result().toHex()==digest.toLatin1();
        };
        if (verified(directory)) continue;
        // Two windows may select different manifests. Serialize only one immutable blob, never the account session.
        QLockFile writer(directory+"/"+digest+".lock");
        QElapsedTimer pending; pending.start();
        while (!writer.tryLock(0)) {
            if (writer.error()!=QLockFile::LockFailedError || pending.elapsed()>=30000 || client.MustReopen())
                return unavailable(QStringLiteral("资料同步暂不可用。"));
            QEventLoop wait; QTimer::singleShot(100,&wait,&QEventLoop::quit); wait.exec();
        }
        if (verified(directory)) continue;
        // Import exact matching bytes from this window's old cache only after a current authorized manifest names them.
        if (!previousDirectory.isEmpty() && previousDirectory!=directory && verified(previousDirectory)) {
            QFile old(previousDirectory+"/"+digest);
            if (old.open(QIODevice::ReadOnly) && ContentCatalog::SavePayload(directory,entry,old.readAll())) continue;
        }
        if(!publicOnly && !progress) {
            progress.reset(new QProgressDialog(QStringLiteral("正在升级，请稍候…"),QString(),0,0));
            progress->setObjectName(QStringLiteral("contentUpgradeProgress"));
            progress->setWindowTitle(QStringLiteral("正在升级"));
            progress->setCancelButton(nullptr);
            progress->setMinimumDuration(0);
            progress->setMinimumWidth(360);
            progress->setWindowModality(Qt::ApplicationModal);
            progress->setWindowFlags(Qt::Dialog | Qt::CustomizeWindowHint | Qt::WindowTitleHint);
            progress->show();
        }
        AccountReply payload;
        if(!fetch(entry.value("url").toString(),&payload) || !ContentCatalog::SavePayload(directory,entry,payload.body)) {
            return unavailable(QStringLiteral("资料下载或校验失败：%1。").arg(entry.value("title").toString()));
        }
    }
    if(!ValidateWorkspaceContent(candidate))return unavailable(QStringLiteral("发布资料与此客户端格式不兼容。"));
    ContentCatalog::Current()=candidate;return true;
}
#endif
