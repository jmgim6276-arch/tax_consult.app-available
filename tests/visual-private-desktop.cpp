#define UNICODE
#include <windows.h>
#include <string>
#include <vector>

// Run UI event loops with a real Windows window station and an invisible
// desktop. The job owns child processes so a timed-out test leaves no UI.
int wmain(int argc, wchar_t** argv)
{
    if (argc < 2) return 2;
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    wchar_t desktopName[64];
    wsprintfW(desktopName, L"ScmVisualTest_%lu", GetCurrentProcessId());
    HDESK desktop = CreateDesktopW(desktopName, nullptr, nullptr, 0, GENERIC_ALL, nullptr);
    if (!desktop) return 3;
    HANDLE job = CreateJobObjectW(nullptr, nullptr);
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limit{};
    limit.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    if (!job || !SetInformationJobObject(job, JobObjectExtendedLimitInformation, &limit, sizeof(limit))) return 4;
    std::wstring command;
    for (int i = 1; i < argc; ++i) {
        if (wcschr(argv[i], L'"')) return 5;
        command += L"\"" + std::wstring(argv[i]) + L"\" ";
    }
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.lpDesktop = desktopName;
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    si.hStdError = GetStdHandle(STD_ERROR_HANDLE);
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    PROCESS_INFORMATION proc{};
    if (!CreateProcessW(argv[1], &command[0], nullptr, nullptr, TRUE, CREATE_SUSPENDED, nullptr, nullptr, &si, &proc)) return 6;
    if (!AssignProcessToJobObject(job, proc.hProcess)) {
        TerminateProcess(proc.hProcess, 7);
        return 7;
    }
    ResumeThread(proc.hThread);
    CloseHandle(proc.hThread);
    WaitForSingleObject(proc.hProcess, INFINITE);
    DWORD result = 1;
    GetExitCodeProcess(proc.hProcess, &result);
    CloseHandle(proc.hProcess);
    CloseHandle(job);
    CloseDesktop(desktop);
    return int(result);
}
