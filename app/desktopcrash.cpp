#include "desktopcrash.h"
#include <QtGlobal>
#ifdef Q_OS_WIN
#include <qt_windows.h>
#include <dbghelp.h>
#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QProcessEnvironment>
#include <cstdio>
#include <process.h>
#include <exception>
#include <cstddef>
#include <cstring>

namespace {
wchar_t dumpPath[32768] = {}, summaryPath[32768] = {};
volatile LONG recording = 0;
QtMessageHandler previous = nullptr;

// Windows normally includes stack memory even with MiniDumpNormal and callback filters.
// Write only schema-defined fields. No heap, stack, register payloads, filenames or paths.
#pragma pack(push, 4)
struct PrivacyDump {
    MINIDUMP_HEADER header;
    MINIDUMP_DIRECTORY streams[4];
    MINIDUMP_SYSTEM_INFO system;
    MINIDUMP_EXCEPTION_STREAM exception;
    struct { DWORD count; MINIDUMP_THREAD item; } threads;
    struct { DWORD count; MINIDUMP_MODULE item; } modules;
    struct { ULONG32 length; wchar_t text[32]; } moduleName;
    ULONG32 emptyString;
    CONTEXT context;
};
#pragma pack(pop)
PrivacyDump diagnostic = {};
const BYTE* executableBase = nullptr;

template<class Header>
bool readImageHeader(const BYTE* address, Header& header)
{
    SIZE_T count = 0;
    return ReadProcessMemory(GetCurrentProcess(),address,&header,sizeof(header),&count)
            && count == sizeof(header);
}

void prepareDiagnostic()
{
    executableBase=reinterpret_cast<const BYTE*>(GetModuleHandleW(nullptr));
    diagnostic.header.Signature=MINIDUMP_SIGNATURE;
    diagnostic.header.Version=MINIDUMP_VERSION;
    diagnostic.header.NumberOfStreams=4;
    diagnostic.header.StreamDirectoryRva=offsetof(PrivacyDump,streams);
    diagnostic.streams[0]={SystemInfoStream,{sizeof(diagnostic.system),offsetof(PrivacyDump,system)}};
    diagnostic.streams[1]={ExceptionStream,{sizeof(diagnostic.exception),offsetof(PrivacyDump,exception)}};
    diagnostic.streams[2]={ThreadListStream,{sizeof(diagnostic.threads),offsetof(PrivacyDump,threads)}};
    diagnostic.streams[3]={ModuleListStream,{sizeof(ULONG32),offsetof(PrivacyDump,modules)}};
    diagnostic.system.CSDVersionRva=offsetof(PrivacyDump,emptyString);
    SYSTEM_INFO system={};
    GetSystemInfo(&system);
    diagnostic.system.ProcessorArchitecture=system.wProcessorArchitecture;
    diagnostic.system.NumberOfProcessors=static_cast<UCHAR>(qMin<DWORD>(system.dwNumberOfProcessors,255));
    diagnostic.system.PlatformId=VER_PLATFORM_WIN32_NT;
    diagnostic.threads.count=1;
    diagnostic.threads.item.ThreadContext={sizeof(CONTEXT),offsetof(PrivacyDump,context)};
    diagnostic.exception.ThreadContext=diagnostic.threads.item.ThreadContext;
}

void captureDiagnostic(EXCEPTION_POINTERS* exception)
{
    diagnostic.threads.item.ThreadId=diagnostic.exception.ThreadId=GetCurrentThreadId();
    const auto& fault=*exception->ExceptionRecord;
    diagnostic.exception.ExceptionRecord.ExceptionCode=fault.ExceptionCode;
    diagnostic.exception.ExceptionRecord.ExceptionAddress=reinterpret_cast<ULONG_PTR>(fault.ExceptionAddress);
    if(exception->ContextRecord) {
        diagnostic.context.ContextFlags=CONTEXT_CONTROL;
#if defined(_M_IX86) || defined(__i386__)
        diagnostic.context.Eip=exception->ContextRecord->Eip;
        diagnostic.context.Esp=exception->ContextRecord->Esp;
        diagnostic.context.Ebp=exception->ContextRecord->Ebp;
#elif defined(_M_X64) || defined(__x86_64__)
        diagnostic.context.Rip=exception->ContextRecord->Rip;
        diagnostic.context.Rsp=exception->ContextRecord->Rsp;
        diagnostic.context.Rbp=exception->ContextRecord->Rbp;
#endif
    }
    MEMORY_BASIC_INFORMATION memory={};
    if(!VirtualQuery(fault.ExceptionAddress,&memory,sizeof(memory)) || memory.Type!=MEM_IMAGE)return;
    const BYTE* base=static_cast<const BYTE*>(memory.AllocationBase);
    IMAGE_DOS_HEADER dos={};
    IMAGE_NT_HEADERS nt={};
    if(!readImageHeader(base,dos) || dos.e_magic!=IMAGE_DOS_SIGNATURE || dos.e_lfanew<0
            || dos.e_lfanew>1024*1024 || !readImageHeader(base+dos.e_lfanew,nt) || nt.Signature!=IMAGE_NT_SIGNATURE)return;
    diagnostic.modules.count=1;
    diagnostic.streams[3].Location.DataSize=sizeof(diagnostic.modules);
    diagnostic.modules.item.BaseOfImage=reinterpret_cast<ULONG_PTR>(base);
    diagnostic.modules.item.SizeOfImage=nt.OptionalHeader.SizeOfImage;
    diagnostic.modules.item.TimeDateStamp=nt.FileHeader.TimeDateStamp;
    diagnostic.modules.item.CheckSum=nt.OptionalHeader.CheckSum;
    diagnostic.modules.item.ModuleNameRva=offsetof(PrivacyDump,moduleName);
    const wchar_t* name=L"fault-module";
    // Fixed names only; no calls into the loader on the faulting thread.
    if(executableBase==base)name=L"caishui-ui-shell.exe";
    const size_t chars=wcslen(name);
    std::memcpy(diagnostic.moduleName.text,name,chars*sizeof(wchar_t));
    diagnostic.moduleName.length=static_cast<ULONG32>(chars*sizeof(wchar_t));
}

LONG WINAPI record(EXCEPTION_POINTERS* exception)
{
    if (!exception || !exception->ExceptionRecord || InterlockedCompareExchange(&recording,1,0))
        return EXCEPTION_EXECUTE_HANDLER;
    if (summaryPath[0]) {
        HANDLE log = CreateFileW(summaryPath,GENERIC_WRITE,FILE_SHARE_READ,nullptr,CREATE_NEW,
                                 FILE_ATTRIBUTE_NORMAL,nullptr);
        if (log != INVALID_HANDLE_VALUE) {
            char row[96];
            const int size = std::snprintf(row,sizeof(row),"{\"stage\":\"crash\",\"error_code\":\"%08lx\"}\n",
                                            static_cast<unsigned long>(exception->ExceptionRecord->ExceptionCode));
            DWORD written;
            if (size > 0 && size < int(sizeof(row))) WriteFile(log,row,DWORD(size),&written,nullptr);
            CloseHandle(log);
        }
    }
    if (!dumpPath[0]) return EXCEPTION_EXECUTE_HANDLER;
    HANDLE dump = CreateFileW(dumpPath,GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
    if (dump == INVALID_HANDLE_VALUE) return EXCEPTION_EXECUTE_HANDLER;
    captureDiagnostic(exception);
    DWORD written=0;
    const bool ok=WriteFile(dump,&diagnostic,sizeof(diagnostic),&written,nullptr) && written==sizeof(diagnostic);
    CloseHandle(dump);
    if(!ok)DeleteFileW(dumpPath);
    return EXCEPTION_EXECUTE_HANDLER;
}

void terminateHandler()
{
    RaiseException(0xe0534301,EXCEPTION_NONCONTINUABLE,0,nullptr);
    _exit(1);
}

void qtMessage(QtMsgType type,const QMessageLogContext& where,const QString& text)
{
    if (type == QtFatalMsg) {
        RaiseException(0xe0534302,EXCEPTION_NONCONTINUABLE,0,nullptr);
        return;
    }
    if(previous) previous(type,where,text);
}

void setPath(wchar_t* dest,const QString& src)
{
    if (src.size() >= 32767) return;
    const QString native=QDir::toNativeSeparators(src);
    native.toWCharArray(dest);
    dest[native.size()]=0;
}
}

void DesktopCrash::install()
{
    const auto root=QProcessEnvironment::systemEnvironment().value("LOCALAPPDATA");
    if (!QDir::isAbsolutePath(root)) return;
    QDir dir(QDir(root).filePath(QStringLiteral("税参谋2.0/日志/崩溃诊断")));
    if (!dir.mkpath(".")) return;
    const auto now=QDateTime::currentDateTimeUtc();
    const auto entries=dir.entryInfoList({"crash-*.dmp","crash-*.jsonl"},QDir::Files|QDir::NoSymLinks,QDir::Name|QDir::Reversed);
    qint64 kept=0;
    for(const QFileInfo& file:entries){
        if(file.lastModified().toUTC()<now.addDays(-14) || kept+file.size()>19LL*1024*1024){
            if(QFile::remove(file.absoluteFilePath()))continue;
        }
        kept+=file.size();
    }
    const auto name="crash-"+now.toString("yyyyMMdd-hhmmss-zzz")+"-"+QString::number(GetCurrentProcessId());
    setPath(summaryPath,dir.filePath(name+".jsonl"));
    setPath(dumpPath,dir.filePath(name+".dmp"));
    prepareDiagnostic();
    SetUnhandledExceptionFilter(record);
    std::set_terminate(terminateHandler);
    previous=qInstallMessageHandler(qtMessage);
}
#else
void DesktopCrash::install() {}
#endif
