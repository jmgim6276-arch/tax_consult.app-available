// Read-only verification against a manifest compiled into this installer helper.
#include <windows.h>
#include <wincrypt.h>
#include <string>
struct Entry { const wchar_t* path; unsigned long long bytes; const char* sha; };
#include "installer-files.h"
int wmain(int argc, wchar_t** argv) {
    if(argc!=2 || !argv[1][0]) return 2;
    HCRYPTPROV provider=0;
    if(!CryptAcquireContextW(&provider,nullptr,nullptr,PROV_RSA_AES,CRYPT_VERIFYCONTEXT)) return 3;
    for(const auto& entry: entries) {
        std::wstring path=std::wstring(argv[1])+L"\\"+entry.path;
        HANDLE file=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_SEQUENTIAL_SCAN,nullptr);
        if(file==INVALID_HANDLE_VALUE){CryptReleaseContext(provider,0);return 1;}
        LARGE_INTEGER size;HCRYPTHASH hash=0;
        bool ok=GetFileSizeEx(file,&size) && static_cast<unsigned long long>(size.QuadPart)==entry.bytes
            && CryptCreateHash(provider,CALG_SHA_256,0,0,&hash);
        BYTE buffer[65536];DWORD count=0;
        while(ok){if(!ReadFile(file,buffer,sizeof(buffer),&count,nullptr)){ok=false;break;}if(!count)break;ok=CryptHashData(hash,buffer,count,0)!=0;}
        BYTE digest[32];DWORD length=sizeof(digest);
        ok=ok && CryptGetHashParam(hash,HP_HASHVAL,digest,&length,0) && length==32;
        if(hash)CryptDestroyHash(hash);CloseHandle(file);
        if(ok){const char* hex="0123456789abcdef";for(unsigned i=0;i<32;++i)if(hex[digest[i]>>4]!=entry.sha[i*2] || hex[digest[i]&15]!=entry.sha[i*2+1]){ok=false;break;}}
        if(!ok){CryptReleaseContext(provider,0);return 1;}
    }
    CryptReleaseContext(provider,0);return 0;
}
