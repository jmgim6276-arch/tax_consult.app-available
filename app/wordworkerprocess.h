#ifndef WORDWORKERPROCESS_H
#define WORDWORKERPROCESS_H
#include <QByteArray>
#include <QDir>
#include <QFileInfo>
#include "wordedgeenvironment.h"
#include <QStringList>
#include <QVector>
#include <windows.h>

// Single-owner process tree with exactly two private, anonymous IPC directions.
// Compatible with both the desktop process and the independently built x64 worker.
class WordWorkerProcess {
    struct Handle {
        HANDLE h = nullptr;
        ~Handle() { clear(); }
        void clear()
        {
            if (h && h != INVALID_HANDLE_VALUE)
                CloseHandle(h);
            h = nullptr;
        }
    } job, process, input, output;
    Q_DISABLE_COPY(WordWorkerProcess)

    static QString quote(const QString& s)
    {
        QString result(1, '"');
        int slashes = 0;
        for (QChar c : s) {
            if (c == '\\') {
                ++slashes;
                continue;
            }
            if (c == '"')
                result += QString(2 * slashes + 1, '\\');
            else
                result += QString(slashes, '\\');
            result += c;
            slashes = 0;
        }
        return result + QString(2 * slashes, '\\') + '"';
    }

public:
    WordWorkerProcess() = default;
    ~WordWorkerProcess() { stop(); }
    bool running() const { return process.h && WaitForSingleObject(process.h, 0) == WAIT_TIMEOUT; }
    void finishRequests()
    {
        input.clear();
        if (process.h)
            WaitForSingleObject(process.h, 1500);
    }
    bool stop()
    {
        bool ok = true;
        if (job.h) {
            TerminateJobObject(job.h, 1);
            const ULONGLONG until = GetTickCount64() + 5000;
            JOBOBJECT_BASIC_ACCOUNTING_INFORMATION counts = {};
            do {
                if (!QueryInformationJobObject(
                        job.h, JobObjectBasicAccountingInformation, &counts, sizeof(counts), nullptr)) {
                    ok = false;
                    break;
                }
                if (!counts.ActiveProcesses)
                    break;
                Sleep(10);
            } while (GetTickCount64() < until);
            ok = ok && !counts.ActiveProcesses;
        }
        job.clear();
        process.clear();
        input.clear();
        output.clear();
        return ok;
    }
    bool start(const QString& program, QStringList arguments, const QString& tempRoot, bool devtools)
    {
        if (!stop())
            return false;
        SECURITY_ATTRIBUTES sa = { sizeof(sa), nullptr, TRUE };
        Handle childIn, childOut, nul;
        if (!CreatePipe(&childIn.h, &input.h, &sa, 65536) || !CreatePipe(&output.h, &childOut.h, &sa, 65536))
            return false;
        if (!SetHandleInformation(input.h, HANDLE_FLAG_INHERIT, 0)
            || !SetHandleInformation(output.h, HANDLE_FLAG_INHERIT, 0))
            return false;
        nul.h = CreateFileW(L"NUL", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa,
            OPEN_EXISTING, 0, nullptr);
        if (nul.h == INVALID_HANDLE_VALUE)
            return false;
        if (devtools)
            arguments
                << QString("--remote-debugging-io-pipes=%1,%2").arg(quintptr(childIn.h)).arg(quintptr(childOut.h));
        HANDLE inherited[] = { childIn.h, childOut.h, nul.h };
        SIZE_T bytes = 0;
        InitializeProcThreadAttributeList(nullptr, 1, 0, &bytes);
        if (!bytes || bytes > 65536)
            return false;
        QByteArray attributes(int(bytes), 0);
        STARTUPINFOEXW startup = {};
        startup.StartupInfo.cb = sizeof(startup);
        startup.lpAttributeList = reinterpret_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(attributes.data());
        if (!InitializeProcThreadAttributeList(startup.lpAttributeList, 1, 0, &bytes))
            return false;
        struct Attributes {
            LPPROC_THREAD_ATTRIBUTE_LIST p;
            ~Attributes() { DeleteProcThreadAttributeList(p); }
        } scope { startup.lpAttributeList };
        if (!UpdateProcThreadAttribute(startup.lpAttributeList, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, inherited,
                sizeof(inherited), nullptr, nullptr))
            return false;
        startup.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
        startup.StartupInfo.hStdInput = devtools ? nul.h : childIn.h;
        startup.StartupInfo.hStdOutput = devtools ? nul.h : childOut.h;
        startup.StartupInfo.hStdError = nul.h;
        job.h = CreateJobObjectW(nullptr, nullptr);
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits = {};
        limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        if (!job.h || !SetInformationJobObject(job.h, JobObjectExtendedLimitInformation, &limits, sizeof(limits)))
            return false;
        QStringList parts { quote(QDir::toNativeSeparators(program)) };
        for (const auto& a : arguments)
            parts << quote(a);
        auto command = parts.join(' ').toStdWString();
        auto env = devtools ? WordEdgeEnvironment() : QProcessEnvironment::systemEnvironment();
        env.insert("TEMP", tempRoot);
        env.insert("TMP", tempRoot);
        auto entries = env.toStringList();
        entries.sort(Qt::CaseInsensitive);
        auto block = (entries.join(QChar(0)) + QChar(0)).toStdWString();
        PROCESS_INFORMATION pi = {};
        const auto work = QDir::toNativeSeparators(QFileInfo(program).absolutePath());
        if (!CreateProcessW(reinterpret_cast<LPCWSTR>(program.utf16()), &command[0], nullptr, nullptr, TRUE,
                CREATE_NO_WINDOW | CREATE_SUSPENDED | CREATE_UNICODE_ENVIRONMENT | EXTENDED_STARTUPINFO_PRESENT,
                &block[0], reinterpret_cast<LPCWSTR>(work.utf16()), &startup.StartupInfo, &pi))
            return false;
        process.h = pi.hProcess;
        Handle thread;
        thread.h = pi.hThread;
        if (!AssignProcessToJobObject(job.h, process.h) || ResumeThread(thread.h) == DWORD(-1)) {
            TerminateProcess(process.h, 1);
            WaitForSingleObject(process.h, 5000);
            stop();
            return false;
        }
        return true;
    }
    bool send(const QByteArray& data)
    {
        if (!running() || data.isEmpty() || data.size() > 32768)
            return false;
        DWORD written = 0;
        return WriteFile(input.h, data.constData(), DWORD(data.size()), &written, nullptr)
            && written == DWORD(data.size());
    }
    bool receive(QByteArray& data, int maximum)
    {
        DWORD available = 0;
        if (!output.h || !PeekNamedPipe(output.h, nullptr, 0, nullptr, &available, nullptr))
            return false;
        if (!available)
            return running();
        const int capacity = maximum - data.size();
        if (capacity <= 0)
            return false;
        const int n = qMin<int>(qMin<DWORD>(available, 32768), capacity);
        QByteArray b(n, '\0');
        DWORD got = 0;
        if (!ReadFile(output.h, b.data(), DWORD(n), &got, nullptr) || !got)
            return false;
        data.append(b.constData(), int(got));
        return true;
    }
};
#endif
