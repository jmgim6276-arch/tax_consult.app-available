#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#include <windows.h>
#include <shellapi.h>
#include <string>
#include <vector>
#include "launcher-version.h"

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR arguments, int)
{
    int count = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &count);
    if (!argv) return 2;
    const bool check = count == 2 && std::wstring(argv[1]) == L"--launcher-health-check";
    LocalFree(argv);
    std::vector<wchar_t> path(32768);
    const DWORD length=GetModuleFileNameW(nullptr,path.data(),DWORD(path.size()));
    if (!length || length>=path.size()) return 2;
    std::wstring directory(path.data(),length);
    directory=directory.substr(0,directory.find_last_of(L"\\/"));
    const std::wstring program=directory+L"\\program";
    const std::wstring executable=program+L"\\caishui-ui-shell.exe";
    const DWORD attributes=GetFileAttributesW(executable.c_str());
    if (attributes==INVALID_FILE_ATTRIBUTES || (attributes&FILE_ATTRIBUTE_DIRECTORY)) {
        if (!check) MessageBoxW(nullptr,L"程序文件不完整。请重新安装，或完整解压运行包后再打开税参谋2.0。",L"税参谋2.0",MB_OK|MB_ICONERROR);
        return 3;
    }
    // Isolate only this child from another Qt application's plugin settings.
    SetEnvironmentVariableW(L"QT_PLUGIN_PATH",nullptr);
    SetEnvironmentVariableW(L"QT_QPA_PLATFORM_PLUGIN_PATH",nullptr);
    std::wstring command=L"\""+executable+L"\"";
    if (check) command+=L" --update-health-check " CAISHUI_LAUNCHER_VERSION;
    else if (arguments && *arguments) command+=L" "+std::wstring(arguments);
    std::vector<wchar_t> mutableCommand(command.begin(),command.end());mutableCommand.push_back(0);
    STARTUPINFOW startup={};startup.cb=sizeof(startup);
    PROCESS_INFORMATION child={};
    if (!CreateProcessW(executable.c_str(),mutableCommand.data(),nullptr,nullptr,FALSE,
                        CREATE_UNICODE_ENVIRONMENT,nullptr,program.c_str(),&startup,&child)) {
        if (!check) MessageBoxW(nullptr,L"未能启动税参谋2.0。请关闭已打开的软件后重试；仍失败时请重新安装完整版本。",L"税参谋2.0",MB_OK|MB_ICONERROR);
        return 4;
    }
    CloseHandle(child.hThread);
    DWORD result=0;
    if (check) {
        if (WaitForSingleObject(child.hProcess,60000)!=WAIT_OBJECT_0) {
            // Only this diagnostic's own child is terminated; ordinary launches
            // never terminate another process or alter customer data.
            TerminateProcess(child.hProcess,30);result=30;
        } else GetExitCodeProcess(child.hProcess,&result);
    }
    CloseHandle(child.hProcess);
    return int(result);
}
