// Read-only verification against a manifest compiled into this installer helper.
#define _WIN32_WINNT 0x0601
#include <windows.h>
#include <wincrypt.h>
#include <shobjidl.h>
#include <string>
#include <cstdio>
#include <clocale>
#include <cstring>
#include <memory>
struct Entry { const wchar_t* path; unsigned long long bytes; const char* sha; };
#include "installer-files.h"
// Resolve the stored target only. Never launch the shortcut or ask Shell to repair it.
static bool samePath(const std::wstring& a, const std::wstring& b) {
    return CompareStringOrdinal(a.c_str(), -1, b.c_str(), -1, TRUE) == CSTR_EQUAL;
}
static bool ownedGuideName(const std::wstring& path, const std::wstring& root, const std::wstring& name) {
    if (samePath(path, root + name)) return true;
    const std::wstring prefix = root + L"\\versions\\";
    if (path.size() <= prefix.size() + name.size() || !samePath(path.substr(0, prefix.size()), prefix)
            || !samePath(path.substr(path.size() - name.size()), name)) return false;
    const auto id = path.substr(prefix.size(), path.size() - prefix.size() - name.size());
    return id.size() <= 48 && id.find_first_not_of(L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_-") == std::wstring::npos;
}
static bool ownedGuide(const std::wstring& path, const std::wstring& root) {
    return ownedGuideName(path, root, L"\\测试说明.txt") || ownedGuideName(path, root, L"\\使用说明.txt");
}
static int shortcutPointsTo(const wchar_t* linkPath, const wchar_t* expected, bool guide) {
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(hr)) return 1;
    IShellLinkW* link = nullptr;
    IPersistFile* file = nullptr;
    hr = CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&link));
    if (SUCCEEDED(hr)) hr = link->QueryInterface(IID_PPV_ARGS(&file));
    if (SUCCEEDED(hr)) hr = file->Load(linkPath, STGM_READ);
    wchar_t target[32768] = {};
    if (SUCCEEDED(hr)) hr = link->GetPath(target, 32768, nullptr, SLGP_RAWPATH);
    bool matches = SUCCEEDED(hr) && (guide ? ownedGuide(target, expected) : samePath(target, expected));
    if (file) file->Release();
    if (link) link->Release();
    CoUninitialize();
    return matches ? 0 : 1;
}
#include "installer-shell-links.h"
// Exit zero only after both files have been read to the same end. On any
// difference or read error the uninstaller preserves the user's guide.
static int compareFiles(const wchar_t* leftPath, const wchar_t* rightPath) {
    using File = std::unique_ptr<FILE, decltype(&std::fclose)>;
    File left(_wfopen(leftPath, L"rb"), &std::fclose);
    File right(_wfopen(rightPath, L"rb"), &std::fclose);
    if (!left || !right) return 2;
    unsigned char a[16384], b[sizeof a];
    for (;;) {
        size_t n = std::fread(a, 1, sizeof a, left.get());
        size_t m = std::fread(b, 1, sizeof b, right.get());
        if (std::ferror(left.get()) || std::ferror(right.get())) return 2;
        if (n != m || std::memcmp(a, b, n) != 0) return 1;
        if (!n) return 0;
    }
}
int wmain(int argc, wchar_t** argv) {
    std::setlocale(LC_CTYPE, "");
    if (argc == 4 && std::wstring(argv[1]) == L"--compare-file") return compareFiles(argv[2], argv[3]);
    if (argc > 1 && (std::wstring(argv[1]) == L"--install-links" ||
                     std::wstring(argv[1]) == L"--remove-links" || std::wstring(argv[1]) == L"--repair-links")) {
        if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) return 1;
        int rc=1;
        try {rc=shell_entries::process(argc,argv);}
        catch(const std::exception&){std::fputs("shortcut-failed",stderr);}
        CoUninitialize();return rc;
    }
    if (argc == 4 && std::wstring(argv[1]) == L"--shortcut-points") return shortcutPointsTo(argv[2], argv[3], false);
    if (argc == 4 && std::wstring(argv[1]) == L"--guide-in-root") return shortcutPointsTo(argv[2], argv[3], true);
    if(argc!=2 || !argv[1][0]) return 2;
    HCRYPTPROV provider=0;
    if(!CryptAcquireContextW(&provider,nullptr,nullptr,PROV_RSA_AES,CRYPT_VERIFYCONTEXT)) return 3;
    for(const auto& entry: entries) {
        std::wstring path=std::wstring(argv[1])+L"\\"+entry.path;
        HANDLE file = INVALID_HANDLE_VALUE;
        for (unsigned attempt = 0; attempt < 4; ++attempt) {
            file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                               FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
            if (file != INVALID_HANDLE_VALUE) break;
            const DWORD error = GetLastError();
            if (attempt == 3 || (error != ERROR_SHARING_VIOLATION && error != ERROR_LOCK_VIOLATION)) {
                // Emit only a fixed category. Never include file names, paths or OS errors.
                const char* reason = "file-read";
                if (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND) reason = "file-missing";
                else if (error == ERROR_SHARING_VIOLATION || error == ERROR_LOCK_VIOLATION) reason = "file-locked";
                else if (error == ERROR_ACCESS_DENIED) reason = "file-access";
                std::fputs(reason, stdout);
                CryptReleaseContext(provider,0);
                return 1;
            }
            Sleep(200);
        }
        LARGE_INTEGER size;
        HCRYPTHASH hash = 0;
        const char* failure = nullptr;
        if (!GetFileSizeEx(file, &size)) failure = "file-read";
        else if (static_cast<unsigned long long>(size.QuadPart) != entry.bytes) failure = "file-mismatch";
        else if (!CryptCreateHash(provider, CALG_SHA_256, 0, 0, &hash)) failure = "verify-failed";
        BYTE buffer[65536], digest[32];
        DWORD count = 0, length = sizeof(digest);
        while (!failure) {
            if (!ReadFile(file, buffer, sizeof(buffer), &count, nullptr)) failure = "file-read";
            else if (!count) break;
            else if (!CryptHashData(hash, buffer, count, 0)) failure = "verify-failed";
        }
        if (!failure && (!CryptGetHashParam(hash, HP_HASHVAL, digest, &length, 0) || length != sizeof(digest)))
            failure = "verify-failed";
        if (hash) CryptDestroyHash(hash);
        CloseHandle(file);
        if (!failure) {
            const char* hex = "0123456789abcdef";
            for (unsigned i = 0; i < sizeof(digest); ++i) {
                if (hex[digest[i] >> 4] != entry.sha[i * 2] || hex[digest[i] & 15] != entry.sha[i * 2 + 1]) {
                    failure = "file-mismatch";
                    break;
                }
            }
        }
        if (failure) {
            std::fputs(failure, stdout);
            CryptReleaseContext(provider,0);
            return 1;
        }
    }
    CryptReleaseContext(provider,0);return 0;
}
