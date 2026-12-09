#ifndef WORDWORKERSESSION_H
#define WORDWORKERSESSION_H
#include "wordworkerprocess.h"
#include "wordexportdiagnostics.h"
#include <QCoreApplication>
#include <QElapsedTimer>
#include <QMutex>
#include <QRegularExpression>
#include <functional>

// One private host per running desktop window/process. Concurrent exports wait
// without sharing report directories. No global daemon, port or user token.
class WordWorkerSession {
    QMutex gate;
    WordWorkerProcess child;
    QString root;
    static WordWorkerSession& host()
    {
        static WordWorkerSession value;
        return value;
    }

public:
    ~WordWorkerSession() { child.finishRequests(); }
    static QString executable()
    {
        return QDir(QCoreApplication::applicationDirPath()).filePath("runtime/native64/word-export-worker.exe");
    }
    static bool supported()
    {
        SYSTEM_INFO info = {};
        GetNativeSystemInfo(&info);
        if (info.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64)
            return true;
        if (info.wProcessorArchitecture != 12)
            return false; // ARM64 may support only 32-bit x86 guests.
        using GuestSupport = HRESULT(WINAPI*)(USHORT, BOOL*);
        const auto check = reinterpret_cast<GuestSupport>(
            GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "IsWow64GuestMachineSupported"));
        BOOL available = FALSE;
        return check && SUCCEEDED(check(IMAGE_FILE_MACHINE_AMD64, &available)) && available;
    }
    static WordExportDiagnostics::Error exchange(const QString& tempRoot, const QByteArray& token,
        const std::function<bool()>& active, const std::function<bool(const QByteArray&)>& collect, int& reported)
    {
        namespace D = WordExportDiagnostics;
        auto& self = host();
        QElapsedTimer waited;
        waited.start();
        while (!self.gate.tryLock(100)) {
            if (!active())
                return D::Cancelled;
            if (waited.elapsed() > 300000)
                return D::Timeout;
        }
        struct Unlock {
            QMutex& m;
            ~Unlock() { m.unlock(); }
        } lock { self.gate };
        if (!active())
            return D::Cancelled;
        bool sent = false;
        for (int i = 0; i < 2 && !sent; ++i) {
            if (!self.child.running() || self.root != tempRoot) {
                if (!self.child.start(executable(), { "--word-export-session" }, tempRoot, false))
                    return D::WorkerStart;
                self.root = tempRoot;
            }
            sent = self.child.send(token);
            if (!sent)
                self.child.stop();
        }
        if (!sent)
            return D::WorkerStart;
        QByteArray control;
        int forwarded = 0;
        QElapsedTimer elapsed;
        elapsed.start();
        while (elapsed.elapsed() < 300000 && active()) {
            if (!self.child.receive(control, 100))
                break;
            if (control.size() > forwarded) {
                if (!collect(control.mid(forwarded))) {
                    self.child.stop();
                    return D::InvalidPackage;
                }
                forwarded = control.size();
            }
            const int line = control.indexOf('\n');
            if (line >= 0) {
                if (line != control.size() - 1) {
                    self.child.stop();
                    return D::InvalidPackage;
                }
                const auto error = QRegularExpression("\\A(?:RP|R)?E([1-9][0-9]?)\\r?\\n\\z")
                                       .match(QString::fromLatin1(control));
                reported = error.hasMatch() ? error.captured(1).toInt() : 0;
                return D::Ok;
            }
            Sleep(15);
        }
        self.child.stop();
        return !active() ? D::Cancelled : elapsed.elapsed() >= 300000 ? D::Timeout : D::WorkerExit;
    }
};
#endif
