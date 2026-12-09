#define _WIN32_WINNT 0x0601
#include "../integratedwordrenderer.h"
#include <QCoreApplication>
#include <cstdio>
#include <thread>
#include <windows.h>

static_assert(sizeof(void*) == 8, "The dedicated Word packager must be 64-bit");

namespace {
bool waitRequest(QByteArray& message)
{
    const HANDLE input = GetStdHandle(STD_INPUT_HANDLE);
    if (input == INVALID_HANDLE_VALUE || GetFileType(input) != FILE_TYPE_PIPE)
        return false;
    HANDLE done = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!done)
        return false;
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ready) {
        CloseHandle(done);
        return false;
    }
    HANDLE readerThread = nullptr;
    bool valid = false;
    std::thread reader([&] {
        // A MinGW std::thread native handle may be a pthread rather than a Windows thread.
        const BOOL captured = DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(),
            &readerThread, 0, FALSE, DUPLICATE_SAME_ACCESS);
        SetEvent(ready);
        if (!captured) {
            SetEvent(done);
            return;
        }
        char chunk[128];
        DWORD got = 0;
        while (message.size() < 128 && ReadFile(input, chunk, DWORD(128 - message.size()), &got, nullptr) && got) {
            message.append(chunk, int(got));
            int line = message.indexOf('\n');
            if (line >= 0) {
                valid = line == message.size() - 1;
                break;
            }
        }
        SetEvent(done);
    });
    WaitForSingleObject(ready, INFINITE);
    const bool arrived = WaitForSingleObject(done, 300000) == WAIT_OBJECT_0;
    if (!arrived) {
        while (WaitForSingleObject(done, 0) != WAIT_OBJECT_0) {
            CancelSynchronousIo(readerThread);
            WaitForSingleObject(done, 20);
        }
    }
    reader.join();
    if (readerThread)
        CloseHandle(readerThread);
    CloseHandle(ready);
    CloseHandle(done);
    return arrived && valid;
}
}
int main(int argc, char** argv)
{
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    QCoreApplication app(argc, argv);
    if (app.arguments().mid(1) == QStringList { "--word-export-worker" }) {
        const int code = IntegratedWordRenderer::RunWorker();
        IntegratedWordRenderer::CloseSession();
        return code;
    }
    if (app.arguments().mid(1) != QStringList { "--word-export-session" })
        return WordExportDiagnostics::Input;
    for (;;) {
        QByteArray request;
        if (!waitRequest(request))
            break;
        IntegratedWordRenderer::ReplyWorker(request);
    }
    IntegratedWordRenderer::CloseSession();
    return 0;
}
