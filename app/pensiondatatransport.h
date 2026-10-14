#pragma once

#include "retirementpensiondata.h"
#include <QElapsedTimer>
#include <QThread>
#include <QUrl>
#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <winhttp.h>
#endif

namespace RetirementUi {
class DataTransport : public QThread {
public:
    explicit DataTransport(const QUrl& origin,QObject* parent=nullptr):QThread(parent),m_origin(origin) {}
    QByteArray bytes;QString error;int status=0;
    static bool ValidOrigin(const QUrl& origin)
    {
        return origin.isValid() && !origin.host().isEmpty() && origin.userInfo().isEmpty() && !origin.hasQuery() && !origin.hasFragment() &&
            (origin.path().isEmpty() || origin.path()=="/") && (origin.scheme()=="https" || (origin.scheme()=="http" && origin.host()=="127.0.0.1"));
    }
protected:
    void run() override
    {
        error=QStringLiteral("更新连接失败，已保留原地区数据。");
        if(!ValidOrigin(m_origin))return;
#ifdef Q_OS_WIN
        struct Handle {HINTERNET value;explicit Handle(HINTERNET handle):value(handle){}~Handle(){if(value)WinHttpCloseHandle(value);}};
        const DWORD proxy=m_origin.host()=="127.0.0.1"?WINHTTP_ACCESS_TYPE_NO_PROXY:4;
        Handle session(WinHttpOpen(L"CaishuiPensionData/1",proxy,WINHTTP_NO_PROXY_NAME,WINHTTP_NO_PROXY_BYPASS,0));
        if(!session.value || !WinHttpSetTimeouts(session.value,5000,5000,5000,5000))return;
        Handle connection(WinHttpConnect(session.value,reinterpret_cast<LPCWSTR>(m_origin.host().utf16()),INTERNET_PORT(m_origin.port(m_origin.scheme()=="https"?443:80)),0));
        if(!connection.value)return;
        Handle request(WinHttpOpenRequest(connection.value,L"GET",L"/api/v1/pension/latest/",nullptr,WINHTTP_NO_REFERER,WINHTTP_DEFAULT_ACCEPT_TYPES,m_origin.scheme()=="https"?WINHTTP_FLAG_SECURE:0));
        if(!request.value)return;
        DWORD redirects=WINHTTP_OPTION_REDIRECT_POLICY_NEVER,cookies=WINHTTP_DISABLE_COOKIES,logon=WINHTTP_AUTOLOGON_SECURITY_LEVEL_HIGH;
        if(!WinHttpSetOption(request.value,WINHTTP_OPTION_REDIRECT_POLICY,&redirects,sizeof(redirects)) ||
            !WinHttpSetOption(request.value,WINHTTP_OPTION_DISABLE_FEATURE,&cookies,sizeof(cookies)) ||
            !WinHttpSetOption(request.value,WINHTTP_OPTION_AUTOLOGON_POLICY,&logon,sizeof(logon)))return;
        if(isInterruptionRequested() || !WinHttpSendRequest(request.value,L"Accept: application/json\r\n",DWORD(-1),WINHTTP_NO_REQUEST_DATA,0,0,0) || !WinHttpReceiveResponse(request.value,nullptr))return;
        DWORD response=0,size=sizeof(response);
        if(!WinHttpQueryHeaders(request.value,WINHTTP_QUERY_STATUS_CODE|WINHTTP_QUERY_FLAG_NUMBER,WINHTTP_HEADER_NAME_BY_INDEX,&response,&size,WINHTTP_NO_HEADER_INDEX))return;
        status=int(response);if(status!=200){error=status==404?QStringLiteral("后台尚未发布数据，已保留原版本。"):QStringLiteral("后台返回错误（%1），已保留原版本。").arg(status);return;}
        QElapsedTimer timer;timer.start();
        while(!isInterruptionRequested()) {
            char buffer[8192];DWORD read=0;if(!WinHttpReadData(request.value,buffer,sizeof(buffer),&read))return;
            if(!read){error.clear();return;}
            if(bytes.size()+int(read)>BaseCatalog::MaximumBytes || timer.elapsed()>20000){bytes.clear();error=QStringLiteral("更新数据过大或超时，已保留原版本。");return;}
            bytes.append(buffer,int(read));
        }
#endif
    }
private:
    QUrl m_origin;
};
}
