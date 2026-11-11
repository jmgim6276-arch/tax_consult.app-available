#include "payslipmailtransport.h"
#include <QBuffer>
#include <QCryptographicHash>
#include <QElapsedTimer>
#include <QJsonDocument>
#include <QMutex>
#include <QMutexLocker>
#include <QRegularExpression>
#include <QSet>
#include <QThread>
#include <QUrlQuery>
#include <QUuid>
#include <functional>
#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <winhttp.h>
#endif

namespace {
const int ControlLimit=16384;
const qint64 MemoryLimit=100LL*1024*1024;
QMutex budgetMutex;
int liveStates=0;
qint64 attachmentBytes=0;
bool Uuid(const QString& id) {return !QUuid(id).isNull()&&QUuid(id).toString().mid(1,36)==id;}
}

QString PayslipWireRequest::Path() const {
    const QString prefix="/api/v2/payroll-mail";
    if(kind==Status)return prefix+"/status";
    if(kind==StartBatch)return prefix+"/batches/start";
    if(kind==QueryByKey)return Uuid(batchKey)?prefix+"/batches/by-key/"+batchKey:QString();
    if(!Uuid(batchId))return {};
    const QString batch=prefix+"/batches/"+batchId;
    if(kind==Upload)return sourceRow>=2?batch+"/items/"+QString::number(sourceRow)+"/attachment":QString();
    if(kind==Commit)return batch+"/commit";
    if(kind==CancelBatch)return batch+"/cancel";
    if(kind==Retry)return batch+"/retry";
    if(kind==Query){QUrl url(batch);QUrlQuery query;query.addQueryItem("limit","50");if(!cursor.isEmpty())query.addQueryItem("cursor",cursor);url.setQuery(query);return url.toString(QUrl::FullyEncoded);}
    return {};
}

QString PayslipWireRequest::Validate() const {
    if(Path().isEmpty()||cursor.toUtf8().size()>2048)return "invalid_request";
    if(QJsonDocument(control).toJson(QJsonDocument::Compact).size()>ControlLimit)return "request_too_large";
    if(kind!=Upload)return attachment.isEmpty()?QString():QString("unexpected_attachment");
    const auto encoded=QJsonDocument(metadata).toJson(QJsonDocument::Compact);
    const QSet<QString> expected{"sourceRow","recipient","subject","body","filename","bytes","sha256"};
    const auto keys=metadata.keys();
    if(QSet<QString>::fromList(keys)!=expected||encoded.size()>ControlLimit)return "invalid_metadata";
    if(metadata["sourceRow"].toInt()!=sourceRow||metadata["bytes"].toDouble()!=attachment.size()
       ||attachment.isEmpty()||maxAttachmentBytes<=0||attachment.size()>qMin(MemoryLimit,maxAttachmentBytes))return "attachment_too_large_or_changed";
    const QString digest=QString::fromLatin1(QCryptographicHash::hash(attachment,QCryptographicHash::Sha256).toHex());
    if(metadata["sha256"].toString()!=digest)return "hash_mismatch";
    return {};
}

struct PayslipWireState {
    QUrl origin;
    PayslipWireRequest request;
    QByteArray access;
    QByteArray ioBuffer;
    QString wireHeaders;
    QElapsedTimer age;
    qint64 deadline=0;
    QAtomicInt cancelled{0};
    QMutex handleMutex;
    AccountReply reply;
    bool admitted=false;
#ifdef Q_OS_WIN
    HINTERNET handle=nullptr;
    HANDLE complete=CreateEventW(nullptr,FALSE,FALSE,nullptr);
    HANDLE closed=CreateEventW(nullptr,TRUE,FALSE,nullptr);
    QMutex completionMutex;
    DWORD completionStatus=0,completionBytes=0,completionError=0;
    // Released only by HANDLE_CLOSING, the last WinHTTP callback. No controller
    // or AccountClient is held by the worker or this context.
    QSharedPointer<PayslipWireState> callbackLifetime;
#endif
    ~PayslipWireState(){
        access.fill('\0');request.attachment.fill('\0');ioBuffer.fill('\0');wireHeaders.fill(QChar(0));
#ifdef Q_OS_WIN
        if(complete)CloseHandle(complete);if(closed)CloseHandle(closed);
#endif
        if(admitted){QMutexLocker lock(&budgetMutex);--liveStates;attachmentBytes-=request.attachment.size();}
    }
    bool Alive() const {return !cancelled.loadAcquire()&&age.elapsed()<deadline;}
    void Abort(){
        cancelled.storeRelease(1);
#ifdef Q_OS_WIN
        HINTERNET old=nullptr;{QMutexLocker lock(&handleMutex);old=handle;handle=nullptr;}
        // Requests are ASYNC: never close a synchronous request across threads.
        // The mutex excludes the brief API entry, then closure cancels pending I/O.
        if(old)WinHttpCloseHandle(old);
#endif
    }
};

#ifdef Q_OS_WIN
namespace {
void CALLBACK StatusCallback(HINTERNET,DWORD_PTR context,DWORD status,LPVOID data,DWORD length) {
    auto* state=reinterpret_cast<PayslipWireState*>(context);if(!state)return;
    if(status==WINHTTP_CALLBACK_STATUS_HANDLE_CLOSING){
        const auto keep=state->callbackLifetime;SetEvent(state->closed);state->callbackLifetime.clear();return;
    }
    if(status!=WINHTTP_CALLBACK_STATUS_SENDREQUEST_COMPLETE&&status!=WINHTTP_CALLBACK_STATUS_WRITE_COMPLETE
       &&status!=WINHTTP_CALLBACK_STATUS_HEADERS_AVAILABLE&&status!=WINHTTP_CALLBACK_STATUS_READ_COMPLETE
       &&status!=WINHTTP_CALLBACK_STATUS_REQUEST_ERROR)return;
    {QMutexLocker lock(&state->completionMutex);state->completionStatus=status;state->completionError=0;
        state->completionBytes=status==WINHTTP_CALLBACK_STATUS_READ_COMPLETE?length:0;
        if(status==WINHTTP_CALLBACK_STATUS_WRITE_COMPLETE&&length==sizeof(DWORD))state->completionBytes=*static_cast<DWORD*>(data);
        if(status==WINHTTP_CALLBACK_STATUS_REQUEST_ERROR&&length>=sizeof(WINHTTP_ASYNC_RESULT))state->completionError=static_cast<WINHTTP_ASYNC_RESULT*>(data)->dwError;
    }
    SetEvent(state->complete);
}

bool Step(const QSharedPointer<PayslipWireState>& state,DWORD expected,const std::function<BOOL(HINTERNET)>& operation) {
    {QMutexLocker lock(&state->handleMutex);if(!state->Alive()||!state->handle)return false;
        ResetEvent(state->complete);{QMutexLocker completion(&state->completionMutex);state->completionStatus=0;state->completionBytes=0;state->completionError=0;}
        if(!operation(state->handle)&&GetLastError()!=ERROR_IO_PENDING)return false;
    }
    while(state->Alive()){
        const DWORD result=WaitForSingleObject(state->complete,25);
        if(result==WAIT_OBJECT_0){QMutexLocker lock(&state->completionMutex);return state->completionStatus==expected&&!state->completionError;}
        if(result!=WAIT_TIMEOUT)return false;
    }
    return false;
}

struct InternetHandle {
    HINTERNET handle;
    explicit InternetHandle(HINTERNET value):handle(value){}
    ~InternetHandle(){if(handle)WinHttpCloseHandle(handle);}
};

void Exchange(const QSharedPointer<PayslipWireState>& state) {
    auto& reply=state->reply;reply.error="network_unknown";
    if(!state->admitted){reply.error="client_memory_budget";return;}
    const QString invalid=state->request.Validate();if(!invalid.isEmpty()){reply.error=invalid;return;}
    if(!state->Alive()){reply.error="session_context_expired";return;}
    if(!state->complete||!state->closed){reply.error="client_resource_unavailable";return;}
    const bool loopback=state->origin.scheme()=="http"&&state->origin.host()=="127.0.0.1";
    if(!AccountTransport::ValidOrigin(state->origin,loopback)){reply.error="invalid_origin";return;}
    InternetHandle session(WinHttpOpen(L"CaishuiPayroll/1",loopback?WINHTTP_ACCESS_TYPE_NO_PROXY:4,
        WINHTTP_NO_PROXY_NAME,WINHTTP_NO_PROXY_BYPASS,WINHTTP_FLAG_ASYNC));
    if(!session.handle||!WinHttpSetTimeouts(session.handle,10000,10000,10000,10000))return;
    InternetHandle connection(WinHttpConnect(session.handle,reinterpret_cast<LPCWSTR>(state->origin.host().utf16()),
        INTERNET_PORT(state->origin.port(loopback?80:443)),0));if(!connection.handle)return;
    const auto kind=state->request.kind;const bool get=kind==PayslipWireRequest::Status||kind==PayslipWireRequest::Query||kind==PayslipWireRequest::QueryByKey;
    const bool upload=kind==PayslipWireRequest::Upload;const QString path=state->request.Path();
    HINTERNET request=WinHttpOpenRequest(connection.handle,upload?L"PUT":get?L"GET":L"POST",reinterpret_cast<LPCWSTR>(path.utf16()),nullptr,
        WINHTTP_NO_REFERER,WINHTTP_DEFAULT_ACCEPT_TYPES,loopback?0:WINHTTP_FLAG_SECURE);
    if(!request)return;
    DWORD redirect=WINHTTP_OPTION_REDIRECT_POLICY_NEVER,disable=WINHTTP_DISABLE_COOKIES,autoLogon=WINHTTP_AUTOLOGON_SECURITY_LEVEL_HIGH;
    DWORD_PTR context=reinterpret_cast<DWORD_PTR>(state.data());
    if(!WinHttpSetOption(request,WINHTTP_OPTION_REDIRECT_POLICY,&redirect,sizeof(redirect))
       ||!WinHttpSetOption(request,WINHTTP_OPTION_DISABLE_FEATURE,&disable,sizeof(disable))
       ||!WinHttpSetOption(request,WINHTTP_OPTION_AUTOLOGON_POLICY,&autoLogon,sizeof(autoLogon))
       ||!WinHttpSetOption(request,WINHTTP_OPTION_CONTEXT_VALUE,&context,sizeof(context))
       ||WinHttpSetStatusCallback(request,StatusCallback,WINHTTP_CALLBACK_FLAG_ALL_COMPLETIONS|WINHTTP_CALLBACK_FLAG_HANDLES,0)==WINHTTP_INVALID_STATUS_CALLBACK){WinHttpCloseHandle(request);return;}
    state->callbackLifetime=state;
    {QMutexLocker lock(&state->handleMutex);state->handle=request;}
    // All async body buffers remain owned by this worker until completion/close.
    QByteArray prefix,suffix,control;
    QString contentType="application/json; charset=utf-8";
    if(upload){
        const QByteArray boundary="CaishuiPayroll"+QUuid::createUuid().toString().mid(1,36).remove('-').toLatin1();
        contentType="multipart/form-data; boundary="+QString::fromLatin1(boundary);
        prefix="--"+boundary+"\r\nContent-Disposition: form-data; name=\"metadata\"\r\nContent-Type: application/json; charset=utf-8\r\n\r\n"
            +QJsonDocument(state->request.metadata).toJson(QJsonDocument::Compact)+"\r\n--"+boundary
            +"\r\nContent-Disposition: form-data; name=\"attachment\"; filename=\"payslip.xlsx\"\r\nContent-Type: application/vnd.openxmlformats-officedocument.spreadsheetml.sheet\r\n\r\n";
        suffix="\r\n--"+boundary+"--\r\n";
    }else if(!get)control=QJsonDocument(state->request.control).toJson(QJsonDocument::Compact);
    const DWORD total=DWORD(upload?prefix.size()+state->request.attachment.size()+suffix.size():control.size());
    state->wireHeaders=QStringLiteral("Accept: application/json\r\nContent-Type: %1\r\nAuthorization: Bearer %2\r\n").arg(contentType,QString::fromLatin1(state->access));
    bool okay=Step(state,WINHTTP_CALLBACK_STATUS_SENDREQUEST_COMPLETE,[&](HINTERNET h){return WinHttpSendRequest(h,reinterpret_cast<LPCWSTR>(state->wireHeaders.utf16()),DWORD(state->wireHeaders.size()),WINHTTP_NO_REQUEST_DATA,0,total,context);});
    auto write=[&](const QByteArray& value){
        QBuffer buffer;buffer.setData(value);if(!buffer.open(QIODevice::ReadOnly))return false;
        while(!buffer.atEnd()){
            state->ioBuffer=buffer.read(65536);if(state->ioBuffer.isEmpty())return false;
            if(!Step(state,WINHTTP_CALLBACK_STATUS_WRITE_COMPLETE,[&](HINTERNET h){return WinHttpWriteData(h,state->ioBuffer.constData(),DWORD(state->ioBuffer.size()),nullptr);}))return false;
            QMutexLocker lock(&state->completionMutex);if(state->completionBytes!=DWORD(state->ioBuffer.size()))return false;
        }
        return true;
    };
    if(okay)okay=upload?(write(prefix)&&write(state->request.attachment)&&write(suffix)):write(control);
    if(okay)okay=Step(state,WINHTTP_CALLBACK_STATUS_HEADERS_AVAILABLE,[](HINTERNET h){return WinHttpReceiveResponse(h,nullptr);});
    if(okay){QMutexLocker lock(&state->handleMutex);DWORD status=0,size=sizeof(status);okay=state->handle&&state->Alive()
        &&WinHttpQueryHeaders(state->handle,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,WINHTTP_HEADER_NAME_BY_INDEX,&status,&size,WINHTTP_NO_HEADER_INDEX);
        if(okay){reply.status=int(status);WCHAR retry[32]={};size=sizeof(retry);if(WinHttpQueryHeaders(state->handle,WINHTTP_QUERY_CUSTOM,L"Retry-After",retry,&size,WINHTTP_NO_HEADER_INDEX))reply.retryAfter=qBound(1,QString::fromWCharArray(retry).toInt(),3600);}
    }
    if(okay&&reply.status>=300&&reply.status<400){reply.error="redirect_rejected";okay=false;}
    if(okay)state->ioBuffer=QByteArray(8192,'\0');
    while(okay){
        if(!Step(state,WINHTTP_CALLBACK_STATUS_READ_COMPLETE,[&](HINTERNET h){return WinHttpReadData(h,state->ioBuffer.data(),DWORD(state->ioBuffer.size()),nullptr);})){okay=false;break;}
        DWORD read=0;{QMutexLocker lock(&state->completionMutex);read=state->completionBytes;}
        if(!read)break;
        if(read>DWORD(state->ioBuffer.size())||reply.body.size()+int(read)>ControlLimit){reply.body.clear();reply.error="response_too_large";okay=false;break;}
        reply.body.append(state->ioBuffer.constData(),int(read));
    }
    if(okay)reply.error.clear();
    state->Abort();
    // UI deletion waits only briefly; callbackLifetime owns late callbacks.
    WaitForSingleObject(state->closed,1000);
}
}
#endif

class PayslipWireThread : public QThread {
public:
    explicit PayslipWireThread(QSharedPointer<PayslipWireState> value):state(std::move(value)){}
    QSharedPointer<PayslipWireState> state;
    void run() override {
#ifdef Q_OS_WIN
        Exchange(state);
#else
        state->reply.error="network_unavailable";
#endif
        state->access.fill('\0');
    }
};

PayslipMailTransport::PayslipMailTransport(const QUrl& origin,PayslipWireRequest request,QByteArray access,qint64 remaining,quint64 generation,QObject* parent)
    :QObject(parent),m_state(new PayslipWireState),m_generation(generation) {
    m_state->origin=origin;m_state->request=std::move(request);m_state->access=std::move(access);m_state->access.detach();
    m_state->deadline=qMin(qint64(60000),qMax(qint64(0),remaining));m_state->age.start();
    {QMutexLocker lock(&budgetMutex);const auto bytes=m_state->request.attachment.size();if(liveStates<4&&attachmentBytes+bytes<=MemoryLimit){m_state->admitted=true;++liveStates;attachmentBytes+=bytes;}else m_state->request.attachment.clear();}
    // Qt5.9 detach also copies fromRawData buffers. Owned, unique decoded blobs
    // transfer without a second full copy; borrowed/shared inputs become owned.
    if(m_state->admitted)m_state->request.attachment.detach();
}
PayslipMailTransport::~PayslipMailTransport(){Cancel();if(m_thread)m_thread->wait(50);}
void PayslipMailTransport::Start(){
    if(m_started)return;m_started=true;auto* worker=new PayslipWireThread(m_state);m_thread=worker;
    connect(worker,&QThread::finished,this,[this]{m_finished=true;emit Finished();});
    connect(worker,&QThread::finished,worker,&QObject::deleteLater);worker->start();
}
void PayslipMailTransport::Cancel(){m_state->Abort();}
bool PayslipMailTransport::IsFinished()const{return m_finished;}
AccountReply PayslipMailTransport::Reply()const{
    if(!m_finished)return AccountReply();
    if(!m_contextCurrent||!m_contextCurrent()){AccountReply invalid;invalid.error="session_context_changed";return invalid;}
    return m_state->reply;
}
int PayslipMailTransport::LiveStates(){QMutexLocker lock(&budgetMutex);return liveStates;}
qint64 PayslipMailTransport::AttachmentBytesInFlight(){QMutexLocker lock(&budgetMutex);return attachmentBytes;}
