#include "payslipaccountservice.h"
#include "accountclient.h"
#include "accountstore.h"

namespace {
QString Digest(const QByteArray& value){return QString::fromLatin1(QCryptographicHash::hash(value,QCryptographicHash::Sha256).toHex());}
bool Id(const QString& value){return !QUuid(value).isNull()&&QUuid(value).toString().mid(1,36)==value;}
QString NewId(){return QUuid::createUuid().toString().mid(1,36);}
const QStringList CountKeys{"awaitingUpload","uploaded","queued","sending","accepted","failed","cancelled","unknown"};
const QStringList ItemStates{"uploaded","queued","sending","accepted","failed","cancelled","unknown"};
}

PayslipAccountService::PayslipAccountService(AccountClient* client,const QUrl& origin,const QString& root,QObject* parent)
    :QObject(parent),m_client(client),m_origin(origin),m_root(root.isEmpty()?AccountClient::StateDirectory(origin)+"/payroll-mail":root) {
    // Identical interface to private client checkpoint 12841cd; no UI dependency.
    if(client)connect(client,&AccountClient::Changed,this,[this]{if(m_generation&&(!m_client||m_generation!=m_client->PayrollGeneration()||!Context()))Invalidate();});
    if(client)connect(client,&QObject::destroyed,this,[this]{Invalidate();});
}
PayslipAccountService::~PayslipAccountService(){if(m_transport){disconnect(m_transport,nullptr,this,nullptr);delete m_transport;}m_reply={};}

bool PayslipAccountService::Context()const {
    return m_client&&m_client->PayrollContextCurrent(m_generation)
        &&Digest(m_client->Info()["account_id"].toString().toUtf8())==m_owner;
}
void PayslipAccountService::Invalidate(){
    m_manifest=PayslipMailManifest();m_status={};
    if(m_transport){disconnect(m_transport,nullptr,this,nullptr);delete m_transport;m_transport=nullptr;}
    if(m_busy)Fail("session_context_changed",true);
}

bool PayslipAccountService::OpenRecord(QString* error){
    const auto owner=Digest(m_client->Info()["account_id"].toString().toUtf8());
    const auto directory=QDir(m_root).filePath(Digest(m_origin.toEncoded())+"/"+owner);
    if(directory!=m_directory){
        m_manifest=PayslipMailManifest();m_status={};m_snapshot={};m_record={};m_lock.reset();m_owner=owner;m_directory=directory;
        if(!QDir().mkpath(directory)){*error="recovery_storage_error";return false;}
        m_lock.reset(new QLockFile(QDir(directory).filePath("payroll.lock")));
        if(!m_lock->tryLock(0)){*error="recovery_in_use";return false;}
    }
    if(!m_lock||!m_lock->isLocked()||!AccountStore(directory).Read(&m_record)){*error="recovery_storage_error";return false;}
    if(m_record.isEmpty())return true;
    const QSet<QString> recordFields{"version","owner","origin","batchKey","batchId","payloadSha256","itemCount","createdAt","expiresAt","operation","revision"};
    for(const auto& key:m_record.keys())if(!recordFields.contains(key)){*error="recovery_record_invalid";return false;}
    const auto expires=QDateTime::fromString(m_record["expiresAt"].toString(),Qt::ISODate);
    const auto created=QDateTime::fromString(m_record["createdAt"].toString(),Qt::ISODate);
    if(m_record["version"].toDouble()!=1||m_record["owner"].toString()!=owner||m_record["origin"].toString()!=Digest(m_origin.toEncoded())
       ||!Id(m_record["batchKey"].toString())||(!m_record.value("batchId").toString().isEmpty()&&!Id(m_record.value("batchId").toString()))
       ||!QRegularExpression("^[a-f0-9]{64}$").match(m_record["payloadSha256"].toString()).hasMatch()
       ||m_record["itemCount"].toInt()<1||m_record["itemCount"].toInt()>1000||m_record["itemCount"].toDouble()!=m_record["itemCount"].toInt()||!expires.isValid()||!created.isValid()
       ||created>QDateTime::currentDateTimeUtc().addSecs(60)||expires<=created){*error="recovery_record_invalid";return false;}
    if(expires<=QDateTime::currentDateTimeUtc()){*error="recovery_record_expired";return false;}
    if((m_record.contains("operation")&&!m_record.value("operation").isObject())
       ||(m_record.contains("revision")&&!PayslipMailManifest::Revision(m_record["revision"].toString()))
       ||(m_record.contains("batchId")&&!m_record.value("batchId").isString())){*error="recovery_record_invalid";return false;}
    const auto pending=m_record.value("operation").toObject();
    if(!pending.isEmpty()){
        const auto action=pending["action"].toString();const auto data=pending["control"].toObject();
        if(!QStringList{"commit","cancel","retry"}.contains(action)||!Id(data["operationId"].toString())||!PayslipMailManifest::Revision(data["expectedRevision"].toString())){*error="recovery_record_invalid";return false;}
        QSet<QString> expected{"operationId","expectedRevision"};if(action=="commit")expected.insert("payloadSha256");if(action=="retry")expected.insert("sourceRows");
        if(QSet<QString>::fromList(data.keys())!=expected||QSet<QString>::fromList(pending.keys())!=QSet<QString>{"action","control"}
           ||(action=="commit"&&data["payloadSha256"]!=m_record["payloadSha256"])){*error="recovery_record_invalid";return false;}
        if(action=="retry"){
            const auto rows=data["sourceRows"].toArray();int previous=1;
            if(!data["sourceRows"].isArray()||rows.isEmpty()||rows.size()>1000){*error="recovery_record_invalid";return false;}
            for(const auto& row:rows){const int source=row.toInt();if(row.toDouble()!=source||source<=previous){*error="recovery_record_invalid";return false;}previous=source;}
        }
    }
    return true;
}
bool PayslipAccountService::SaveRecord(){return AccountStore(m_directory).Write(m_record);}
void PayslipAccountService::Finish(const QJsonObject& data,const QString& error){
    const auto callback=m_reply;m_reply={};m_busy=false;++m_serial;
    if(callback)callback(data,error);
}
QString PayslipAccountService::Message(const QString& code){
    if(code=="mail_unavailable")return QStringLiteral("系统发件邮箱尚未配置、未验证或当前账号无发信权限。");
    if(code.startsWith("session_")||code=="client_unavailable")return QStringLiteral("账号会话已变化，请恢复登录后查询原任务。");
    if(code.startsWith("recovery_"))return QStringLiteral("无法安全恢复原工资条任务，请保留当前记录并联系管理员核对，暂勿重新发送。（%1）").arg(code);
    if(code=="no_recovery_record")return QStringLiteral("当前账号没有可恢复的工资条任务。");
    if(code=="original_draft_required")return QStringLiteral("请重新导入原工资表，并预览确认同一批次后再重试。");
    if(code=="original_draft_mismatch")return QStringLiteral("当前原稿与上次任务不一致。请核对原批显示名称、发件版本、收件人、邮件内容和附件，原任务仍保留且不会重新发送。");
    if(code=="pending_operation")return QStringLiteral("上一次操作结果尚待核对，请先恢复原操作，不能创建替代重试。");
    if(code=="revision_conflict")return QStringLiteral("发送状态已变化，请刷新后重新核对并确认。");
    if(code=="recovery_budget_exhausted")return QStringLiteral("本次自动恢复已达到上限，原任务标识已保留，请稍后查询，暂勿重新发送。");
    return QStringLiteral("工资条操作未完成，请核对状态后处理。（%1）").arg(code);
}
void PayslipAccountService::Fail(const QString& code,bool query){
    Finish({{"queryRequired",query},{"recoveryRequired",!m_record.isEmpty()},{"definitiveFailure",!query}},Message(code));
}

void PayslipAccountService::Request(const QString& action,const QJsonObject& data,const Reply& reply){
    if(m_busy){reply({{"definitiveFailure",true}},QStringLiteral("正在处理工资条任务，请稍候。"));return;}
    m_reply=reply;m_busy=true;++m_serial;m_recoveries=0;m_pageRestarts=0;
    if(!m_client){Fail("client_unavailable");return;}m_generation=m_client->PayrollGeneration();
    if(!m_client->PayrollContextCurrent(m_generation)){Fail("session_context_changed");return;}
    QString error;if(!OpenRecord(&error)){Fail(error);return;}
    if(action=="status"){Status([this](bool){Finish(m_status);});return;}
    if(action=="submit"){Submit(data);return;}
    if(action=="bind-draft"){BindDraft(data);return;}
    if(action=="query"||action=="recover"){
        if(m_record.isEmpty()){Fail("no_recovery_record");return;}
        if(!data["id"].toString().isEmpty()&&data["id"].toString()!=m_record.value("batchId").toString()){Fail("invalid_request");return;}
        Query([this](const QJsonObject& result){Finish(Logical(result));});return;
    }
    if(action=="cancel"||action=="retry"){Action(action,data);return;}
    if(action=="close"){
        if(m_record.isEmpty()){Finish({});return;}
        if(!data["confirmed"].toBool()||!m_record.value("operation").toObject().isEmpty()){Fail("pending_operation",true);return;}
        Query([this](const QJsonObject& snapshot){
            if(!snapshot["complete"].toBool()||snapshot["counts"].toObject()["unknown"].toInt()>0){Fail("pending_operation",true);return;}
            m_record={};m_snapshot={};m_manifest=PayslipMailManifest();if(!SaveRecord()){Fail("recovery_storage_error");return;}Finish({{"closed",true}});
        });return;
    }
    Fail("invalid_request");
}

void PayslipAccountService::Exchange(PayslipWireRequest request,const Received& received){
    if(!Context()){Fail("session_context_changed",!m_record.isEmpty());return;}
    auto* transport=m_client->PayrollRequest(std::move(request),this);
    if(!transport){Fail("client_unavailable",!m_record.isEmpty());return;}m_transport=transport;const auto serial=m_serial;
    connect(transport,&PayslipMailTransport::Finished,this,[this,transport,serial,received]{
        if(!m_busy||serial!=m_serial)return;
        const auto wire=transport->Reply();m_transport=nullptr;transport->deleteLater();
        if(!Context()){Fail("session_context_changed",!m_record.isEmpty());return;}
        Response response;response.status=wire.status;response.retryAfter=wire.retryAfter;response.error=wire.error;
        if(response.error.isEmpty()){
            QJsonParseError parse;const auto document=QJsonDocument::fromJson(wire.body,&parse);
            if(parse.error!=QJsonParseError::NoError||!document.isObject())response.error="invalid_response";
            else response.data=document.object();
        }
        if(response.error.isEmpty()&&(wire.status<200||wire.status>=300)){
            const auto error=response.data["error"].toObject();response.error=error["code"].toString();
            if(!QRegularExpression("^[a-z_]{1,48}$").match(response.error).hasMatch())response.error="invalid_response";
            response.queryRequired=error["queryRequired"].toBool();response.retryable=error["retryable"].toBool();
        }
        if(wire.status>=500||(!wire.error.isEmpty()&&wire.error!="session_context_changed")||response.error=="invalid_response")response.queryRequired=true;
        received(response);
    });transport->Start();
}
void PayslipAccountService::Backoff(const Response& response,const std::function<void()>& next){
    if(!Context()){Fail("session_context_changed",true);return;}
    if(++m_recoveries>3){Fail("recovery_budget_exhausted",true);return;}
    const int seconds=qMax(response.retryAfter,1<<(m_recoveries-1));const auto serial=m_serial;
    QTimer::singleShot(qMin(seconds,3600)*1000+int(qHash(NewId())%251),this,[this,serial,next]{if(m_busy&&serial==m_serial){if(Context())next();else Fail("session_context_changed",true);}});
}
void PayslipAccountService::Status(const std::function<void(bool)>& next){
    Exchange(PayslipWireRequest(),[this,next](const Response& response){
        if(!response.Okay()){Fail(response.error,response.queryRequired);return;}
        const auto value=response.data;const bool limits=m_limits.Read(value["limits"].toObject());
        const bool ready=value["apiVersion"].toInt()==1&&value["available"].toBool()&&value["canSend"].toBool()
            &&value["senderState"].toString()=="ready"&&limits&&PayslipMailManifest::Email(value["senderAddress"].toString())&&PayslipMailManifest::Revision(value["senderRevision"].toString());
        m_status={{"available",ready},{"canSend",ready},{"sender",value["senderAddress"]},{"senderRevision",value["senderRevision"]},{"senderState",value["senderState"]},{"limits",value["limits"]},{"message",ready?QStringLiteral("连接可用"):Message("mail_unavailable")}};
        next(ready);
    });
}
void PayslipAccountService::Submit(const QJsonObject& draft){
    Status([this,draft](bool ready){
        if(!ready){Fail("mail_unavailable");return;}
        if(draft["senderRevision"]!=m_status["senderRevision"]||draft["sender"].toString()!=m_status["sender"].toString()){Fail("sender_revision_changed");return;}
        QString error;PayslipMailManifest manifest;if(!manifest.Build(draft,m_limits,&error)){Fail(error);return;}
        for(const auto& item:manifest.items){item.Decode(&error);if(!error.isEmpty()){Fail(error);return;}}
        if(!m_record.isEmpty()&&m_record["batchKey"].toString()!=manifest.batchKey){Fail("recovery_pending_batch",true);return;}
        m_manifest=std::move(manifest);
        if(m_record.isEmpty()){
            const auto retention=m_status["limits"].toObject()["idempotencyRetentionSeconds"].toDouble();
            if(!qIsFinite(retention)||retention<=0||retention>2147483647||std::floor(retention)!=retention){Fail("invalid_response");return;}
            const auto now=QDateTime::currentDateTimeUtc();m_record={{"version",1},{"owner",m_owner},{"origin",Digest(m_origin.toEncoded())},{"batchKey",m_manifest.batchKey},{"payloadSha256",m_manifest.payloadSha256},{"itemCount",m_manifest.items.size()},{"createdAt",now.toString(Qt::ISODate)},{"expiresAt",now.addSecs(qint64(retention)).toString(Qt::ISODate)}};
            if(!SaveRecord()){Fail("recovery_storage_error");return;}
        }
        Start();
    });
}
void PayslipAccountService::BindDraft(const QJsonObject& draft){
    if(m_record.isEmpty()){Fail("no_recovery_record");return;}
    Status([this,draft](bool){
        PayslipMailLimits limits;if(!limits.Read(m_status["limits"].toObject())){Fail("invalid_response",true);return;}
        if(draft["senderRevision"]!=m_status["senderRevision"]||draft["sender"].toString()!=m_status["sender"].toString()){Fail("sender_revision_changed",true);return;}
        QString error;PayslipMailManifest candidate;
        if(!candidate.Build(draft,limits,&error)){Fail(error,true);return;}
        for(const auto& item:candidate.items){item.Decode(&error);if(!error.isEmpty()){Fail(error,true);return;}}
        if(candidate.batchKey!=m_record["batchKey"].toString()||candidate.payloadSha256!=m_record["payloadSha256"].toString()||candidate.items.size()!=m_record["itemCount"].toInt()){
            Fail("original_draft_mismatch",true);return;
        }
        // The candidate matches the protected original key/digest; Query
        // verifies the current original batch. Binding only restores memory;
        // it never resumes an upload
        // or commit, including when a previous operation is still unknown.
        Query([this,candidate](const QJsonObject& snapshot){
            if(snapshot["senderRevision"].toString()!=candidate.senderRevision||snapshot["displayName"].toString()!=candidate.displayName){Fail("original_draft_mismatch",true);return;}
            m_manifest=candidate;Finish(Logical(snapshot));
        });
    });
}
void PayslipAccountService::Start(){
    PayslipWireRequest request;request.kind=PayslipWireRequest::StartBatch;request.control=m_manifest.StartControl();
    Exchange(request,[this](const Response& response){
        if(!response.Okay()){
            if(response.queryRequired||response.status==429){Backoff(response,[this]{
                PayslipWireRequest query;query.kind=PayslipWireRequest::QueryByKey;query.batchKey=m_record["batchKey"].toString();
                Exchange(query,[this](const Response& found){if(found.Okay())Query([this](const QJsonObject& snapshot){ContinueSubmit(snapshot);});else if(found.status==404)Start();else Fail(found.error,true);});
            });}else Fail(response.error,false);return;
        }
        if(!Id(response.data["batchId"].toString())||response.data["batchKey"].toString()!=m_record["batchKey"].toString()){Fail("invalid_response",true);return;}
        m_record["batchId"]=response.data["batchId"];if(!SaveRecord()){Fail("recovery_storage_error",true);return;}
        Query([this](const QJsonObject& snapshot){ContinueSubmit(snapshot);});
    });
}
void PayslipAccountService::ContinueSubmit(const QJsonObject& snapshot){
    const auto pending=m_record.value("operation").toObject();
    if(!pending.isEmpty()){
        if(pending["action"].toString()!="commit"){Fail("pending_operation",true);return;}
        if(snapshot["state"].toString()=="awaiting_upload"||snapshot["state"].toString()=="staged")Mutate("commit",pending["control"].toObject());
        else {m_record.remove("operation");if(!SaveRecord()){Fail("recovery_storage_error",true);return;}Finish(Logical(snapshot));}return;
    }
    const auto state=snapshot["state"].toString();
    if(state!="awaiting_upload"&&state!="staged"){Finish(Logical(snapshot));return;}
    Upload(0);
}
void PayslipAccountService::Upload(int index){
    QSet<int> uploaded;for(const auto& value:m_snapshot["items"].toArray())if(value.toObject()["state"].toString()=="uploaded")uploaded.insert(value.toObject()["sourceRow"].toInt());
    while(index<m_manifest.items.size()&&uploaded.contains(m_manifest.items[index].metadata["sourceRow"].toInt()))++index;
    if(index>=m_manifest.items.size()){Query([this](const QJsonObject& snapshot){Commit(snapshot);});return;}
    const auto& item=m_manifest.items[index];const int row=item.metadata["sourceRow"].toInt();
    QString error;PayslipWireRequest request;request.kind=PayslipWireRequest::Upload;request.batchId=m_record.value("batchId").toString();request.sourceRow=row;request.metadata=item.metadata;request.maxAttachmentBytes=m_limits.maxAttachmentBytes;request.attachment=item.Decode(&error);
    if(!error.isEmpty()){Fail(error);return;}
    Exchange(std::move(request),[this,index,row](const Response& response){
        if(!response.Okay()){
            if(response.queryRequired||response.status==429)Backoff(response,[this,index]{Query([this,index](const QJsonObject& snapshot){if(snapshot["state"].toString()=="awaiting_upload"||snapshot["state"].toString()=="staged")Upload(index);else Finish(Logical(snapshot));});});
            else Fail(response.error);return;
        }
        if(response.data["batchId"].toString()!=m_record.value("batchId").toString()||response.data["sourceRow"].toInt()!=row||response.data["itemState"].toString()!="uploaded"){Fail("invalid_response",true);return;}
        Upload(index+1);
    });
}
void PayslipAccountService::Commit(const QJsonObject& snapshot){
    const auto state=snapshot["state"].toString();if(state!="staged"){if(state=="awaiting_upload")Fail("attachments_incomplete");else Finish(Logical(snapshot));return;}
    Mutate("commit",{{"operationId",NewId()},{"expectedRevision",snapshot["revision"]},{"payloadSha256",m_record["payloadSha256"]}});
}

bool PayslipAccountService::ValidSnapshot(const QJsonObject& value)const{
    if(!Id(value["batchId"].toString())||value["batchKey"].toString()!=m_record["batchKey"].toString()
       ||(!m_record.value("batchId").toString().isEmpty()&&value["batchId"].toString()!=m_record.value("batchId").toString())
       ||!PayslipMailManifest::Revision(value["revision"].toString())||!PayslipMailManifest::Revision(value["senderRevision"].toString())||!value["displayName"].isString()||!PayslipMailManifest::Plain(value["displayName"].toString(),40,true,true)||!value["complete"].isBool()||!value["cancel_allowed"].isBool()
       ||!QStringList{"awaiting_upload","staged","queued","running","completed","cancelled","needs_review"}.contains(value["state"].toString())||!value["items"].isArray()||!value["counts"].isObject())return false;
    int total=0;const auto counts=value["counts"].toObject();for(const auto& key:CountKeys){const auto n=counts[key].toDouble(-1);if(n<0||n>1000||std::floor(n)!=n)return false;total+=int(n);}
    return total==m_record["itemCount"].toInt();
}
void PayslipAccountService::Query(const Snapshot& next){Page(QString(),QJsonObject(),QJsonArray(),QSet<int>(),QSet<QString>(),next);}
void PayslipAccountService::Page(const QString& cursor,QJsonObject header,QJsonArray items,QSet<int> rows,QSet<QString> cursors,const Snapshot& next){
    PayslipWireRequest request;request.kind=PayslipWireRequest::Query;request.batchId=m_record.value("batchId").toString();request.cursor=cursor;
    if(request.batchId.isEmpty()){request.kind=PayslipWireRequest::QueryByKey;request.batchKey=m_record["batchKey"].toString();}
    Exchange(request,[this,cursor,header,items,rows,cursors,next](const Response& response)mutable{
        if(!response.Okay()){
            if(response.error=="revision_conflict"&&++m_pageRestarts<=3){Backoff(response,[this,next]{Query(next);});return;}
            if(response.queryRequired||response.status==429){Backoff(response,[this,next]{Query(next);});return;}
            Fail(response.error,response.queryRequired);return;
        }
        const auto page=response.data;if(!ValidSnapshot(page)||page["items"].toArray().size()>50){Fail("invalid_response",true);return;}
        if(header.isEmpty())header=page;
        else if(page["revision"]!=header["revision"]||page["counts"]!=header["counts"]||page["complete"]!=header["complete"]||page["state"]!=header["state"]||page["senderRevision"]!=header["senderRevision"]||page["displayName"]!=header["displayName"]){
            if(++m_pageRestarts<=3){Response conflict;Backoff(conflict,[this,next]{Query(next);});}else Fail("revision_conflict",true);return;
        }
        int last=rows.isEmpty()?1:*std::max_element(rows.begin(),rows.end());
        for(const auto& value:page["items"].toArray()){
            const auto item=value.toObject();const auto row=item["sourceRow"].toInt();const auto state=item["state"].toString();
            if(item["sourceRow"].toDouble()!=row||row<=last||rows.contains(row)||!ItemStates.contains(state)||!item["retryAllowed"].isBool()||!item["cancel_allowed"].isBool()||(item["retryAllowed"].toBool()&&state!="failed")){Fail("invalid_response",true);return;}
            last=row;rows.insert(row);items.append(item);if(items.size()>m_record["itemCount"].toInt()){Fail("invalid_response",true);return;}
        }
        const QString following=page["nextCursor"].toString();
        if(!page["nextCursor"].isNull()&&(!page["nextCursor"].isString()||following.isEmpty())){Fail("invalid_response",true);return;}
        if(!following.isEmpty()){
            if(following.toUtf8().size()>2048||cursors.contains(following)||page["items"].toArray().isEmpty()||cursors.size()>1000){Fail("invalid_response",true);return;}
            cursors.insert(following);m_record["batchId"]=page["batchId"];Page(following,header,items,rows,cursors,next);return;
        }
        QMap<QString,int> actual;for(const auto& value:items)actual[value.toObject()["state"].toString()]++;
        const auto counts=header["counts"].toObject();const int missing=m_record["itemCount"].toInt()-items.size();
        if(missing<0||missing!=counts["awaitingUpload"].toInt()+(header["state"].toString()=="cancelled"?counts["cancelled"].toInt()-actual["cancelled"]:0)){Fail("invalid_response",true);return;}
        for(const auto& state:ItemStates)if(state!="cancelled"&&actual[state]!=counts[state].toInt()){Fail("invalid_response",true);return;}
        if(header["complete"].toBool()!=(counts["awaitingUpload"].toInt()+counts["uploaded"].toInt()+counts["queued"].toInt()+counts["sending"].toInt()==0)){Fail("invalid_response",true);return;}
        header["items"]=items;header["nextCursor"]=QJsonValue();m_snapshot=header;m_record["batchId"]=header["batchId"];m_record["revision"]=header["revision"];
        if(m_record.value("operation").toObject()["action"].toString()=="commit"&&header["state"].toString()!="awaiting_upload"&&header["state"].toString()!="staged")m_record.remove("operation");
        if(!SaveRecord()){Fail("recovery_storage_error",true);return;}next(header);
    });
}
QJsonObject PayslipAccountService::Logical(const QJsonObject& snapshot)const{
    auto result=snapshot;result["id"]=snapshot["batchId"];result["key"]=snapshot["batchKey"];result["recoveryRequired"]=!m_record.value("operation").toObject().isEmpty()||snapshot["counts"].toObject()["unknown"].toInt()>0;
    result["originalDraftLoaded"]=m_manifest.batchKey==m_record["batchKey"].toString();return result;
}
void PayslipAccountService::Action(const QString& action,const QJsonObject& data){
    if(m_record.isEmpty()){Fail("no_recovery_record");return;}
    if(action=="retry"&&m_manifest.batchKey!=m_record["batchKey"].toString()){Fail("original_draft_required");return;}
    const auto pending=m_record.value("operation").toObject();
    if(!pending.isEmpty()){
        if(action=="cancel"&&pending["action"].toString()=="commit"&&data["confirmed"].toBool()){
            Query([this,data](const QJsonObject& snapshot){
                if(data["expectedRevision"].toString()!=snapshot["revision"].toString()){Fail("revision_conflict");return;}
                if(!snapshot["cancel_allowed"].toBool()){Fail("not_cancellable");return;}
                Mutate("cancel",{{"operationId",NewId()},{"expectedRevision",snapshot["revision"]}});
            });return;
        }
        if(pending["action"].toString()!=action||(action=="retry"&&pending["control"].toObject()["sourceRows"]!=data["sourceRows"])){Fail("pending_operation",true);return;}
        if(!data["confirmed"].toBool()){Fail("confirmation_required");return;}
        Mutate(action,pending["control"].toObject());return;
    }
    if(!data["confirmed"].toBool()){Fail("confirmation_required");return;}
    Query([this,action,data](const QJsonObject& snapshot){
        if(data["expectedRevision"].toString()!=snapshot["revision"].toString()){Fail("revision_conflict");return;}
        QJsonObject control{{"operationId",NewId()},{"expectedRevision",snapshot["revision"]}};
        if(action=="cancel"){
            if(!snapshot["cancel_allowed"].toBool()){Fail("not_cancellable");return;}
        }else{
            if(m_manifest.batchKey!=m_record["batchKey"].toString()){Fail("original_draft_required");return;}
            const auto selected=data["sourceRows"].toArray();if(selected.isEmpty()){Fail("invalid_request");return;}int previous=1;
            for(const auto& value:selected){const int row=value.toInt();bool permitted=false;for(const auto& item:snapshot["items"].toArray())if(item.toObject()["sourceRow"].toInt()==row)permitted=item.toObject()["state"].toString()=="failed"&&item.toObject()["retryAllowed"].toBool();
                if(value.toDouble()!=row||row<=previous||!permitted){Fail("not_retryable");return;}previous=row;
            }control["sourceRows"]=selected;
        }
        Mutate(action,control);
    });
}
void PayslipAccountService::Mutate(const QString& action,const QJsonObject& control){
    m_record["operation"]=QJsonObject{{"action",action},{"control",control}};if(!SaveRecord()){Fail("recovery_storage_error",true);return;}
    PayslipWireRequest request;request.kind=action=="commit"?PayslipWireRequest::Commit:action=="cancel"?PayslipWireRequest::CancelBatch:PayslipWireRequest::Retry;request.batchId=m_record.value("batchId").toString();request.control=control;
    Exchange(request,[this,action,control](const Response& response){
        if(response.Okay()){
            if(!ValidSnapshot(response.data)){Fail("invalid_response",true);return;}
            m_record.remove("operation");if(!SaveRecord()){Fail("recovery_storage_error",true);return;}Query([this](const QJsonObject& result){Finish(Logical(result));});return;
        }
        if(response.queryRequired||response.status==429){Backoff(response,[this,action,control]{Query([this,action,control](const QJsonObject& snapshot){
            if(action=="commit"&&snapshot["state"].toString()!="awaiting_upload"&&snapshot["state"].toString()!="staged")Finish(Logical(snapshot));
            else Mutate(action,control);
        });});return;}
        // A definitive rejection is not a completed operation and must not lock
        // out an explicit refreshed confirmation. Never change its batch key.
        m_record.remove("operation");if(!SaveRecord()){Fail("recovery_storage_error",true);return;}Fail(response.error,false);
    });
}
