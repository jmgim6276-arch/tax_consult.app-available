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
#include <QProgressDialog>
#include <memory>

inline bool SyncWorkspaceContent(AccountClient& client,const QString& directory,QString* error,bool publicOnly=false)
{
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
        *error=QStringLiteral("无法核对后台资料，请检查网络后重新登录。");return false;
    }
    ContentCatalog::Snapshot candidate;
    if(!ContentCatalog::ParseManifest(manifest.body,&candidate)) {
        *error=QStringLiteral("后台资料清单无效，请联系客服。");return false;
    }
    candidate.directory=directory;
    qint64 total=0;
    for(auto it=candidate.entries.constBegin();it!=candidate.entries.constEnd();++it) {
        const auto entry=it.value();
        if(publicOnly && it.key()!="support-config" && it.key()!="support-qr" && it.key()!="support-logo") {
            *error=QStringLiteral("公开资料包含不支持的项目。");return false;
        }
        if(!ContentCatalog::Available(entry))continue;
        total+=entry.value("bytes").toInt();
        if(total>128*1024*1024) { *error=QStringLiteral("资料总量超过限制，请联系客服。");return false; }
        QFile cached(directory+"/"+entry.value("sha256").toString());
        bool valid=cached.open(QIODevice::ReadOnly) && cached.size()==entry.value("bytes").toInt()
            && QString::fromLatin1(QCryptographicHash::hash(cached.readAll(),QCryptographicHash::Sha256).toHex())==entry.value("sha256").toString();
        cached.close();
        if(valid)continue;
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
            *error=QStringLiteral("资料下载或校验失败：%1。请重新登录。").arg(entry.value("title").toString());return false;
        }
    }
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
    if(!schemaOk) {*error=QStringLiteral("发布资料与此客户端格式不兼容，请联系客服核对。");return false;}
    // Persist the exact verified manifest for reproducible support diagnostics.
    const QString manifestHash=QString::fromLatin1(QCryptographicHash::hash(manifest.body,QCryptographicHash::Sha256).toHex());
    QSaveFile saved(directory+"/manifest-"+manifestHash+".json");
    if(!QDir().mkpath(directory) || !saved.open(QIODevice::WriteOnly)
        || saved.write(manifest.body)!=manifest.body.size() || !saved.commit()) {
        *error=QStringLiteral("无法保存资料版本，请检查本机磁盘空间。");return false;
    }
    ContentCatalog::Current()=candidate;return true;
}
#endif
