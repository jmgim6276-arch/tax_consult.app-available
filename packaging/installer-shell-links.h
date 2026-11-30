// Per-user Shell link history. The product registration and each visible link
// have independent owners. Stored links are data; never resolve or execute them.
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <memory>
#include <cwchar>
#include <shlobj.h>

namespace shell_entries {
using Text = std::wstring;
using Bytes = std::vector<unsigned char>;
const Text arp = L"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\";
const Text start = L"税参谋2.0.exe", remove = L"卸载测试版.exe", guide = L"测试说明.txt";
struct Failure : std::runtime_error {
    using std::runtime_error::runtime_error;
};
static void check(bool ok, const char *why) {
    if (!ok)
        throw Failure(why);
}
static Text path(const Text &a, const Text &b) { return a + L"\\" + b; }
static Text parent(const Text &p) {
    auto n = p.rfind(L'\\');
    return n == Text::npos ? Text() : p.substr(0, n);
}
static bool leaf(const Text &s) {
    return !s.empty() && s != L"." && s != L".." && s.find_first_of(L"/\\:*?\"<>|") == Text::npos;
}
static bool present(const Text &p) {
    DWORD a = GetFileAttributesW(p.c_str());
    if (a == INVALID_FILE_ATTRIBUTES) {
        DWORD e = GetLastError();
        check(e == ERROR_FILE_NOT_FOUND || e == ERROR_PATH_NOT_FOUND, "cannot inspect path");
        return false;
    }
    return true;
}
static bool regular(const Text &p) {
    DWORD a = GetFileAttributesW(p.c_str());
    return a != INVALID_FILE_ATTRIBUTES &&
           !(a & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT));
}
static bool directory(const Text &p) {
    bool created = CreateDirectoryW(p.c_str(), nullptr) != FALSE;
    if (!created)
        check(GetLastError() == ERROR_ALREADY_EXISTS, "cannot create shell folder");
    DWORD a = GetFileAttributesW(p.c_str());
    check(a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY) &&
              !(a & FILE_ATTRIBUTE_REPARSE_POINT),
          "unexpected shell folder");
    return created;
}
struct Reg {
    HKEY h = nullptr;
    explicit Reg(const Text &name, bool create = false) {
        LONG e = create
                     ? RegCreateKeyExW(HKEY_CURRENT_USER, name.c_str(), 0, nullptr, 0,
                                       KEY_READ | KEY_WRITE | KEY_WOW64_32KEY, nullptr, &h, nullptr)
                     : RegOpenKeyExW(HKEY_CURRENT_USER, name.c_str(), 0, KEY_READ | KEY_WOW64_32KEY, &h);
        if (e != ERROR_FILE_NOT_FOUND && e != ERROR_PATH_NOT_FOUND)
            check(e == ERROR_SUCCESS, "cannot open shell record");
    }
    ~Reg() {
        if (h)
            RegCloseKey(h);
    }
    Reg(const Reg &) = delete;
    Reg &operator=(const Reg &) = delete;
    Bytes get(const Text &name, DWORD type) const {
        if (!h)
            return {};
        DWORD t = 0, size = 0;
        LONG e = RegQueryValueExW(h, name.c_str(), nullptr, &t, nullptr, &size);
        if (e == ERROR_FILE_NOT_FOUND)
            return {};
        check(e == ERROR_SUCCESS && size <= 1024 * 1024, "invalid shell record");
        if (t != type)
            return {};
        Bytes data(size + sizeof(wchar_t), 0);
        check(RegQueryValueExW(h, name.c_str(), nullptr, &t, data.data(), &size) == ERROR_SUCCESS &&
                  t == type,
              "changed shell record");
        data.resize(size);
        return data;
    }
    Text str(const Text &n) const {
        auto b = get(n, REG_SZ);
        if (b.size() < 2 || b.size() % 2)
            return {};
        Text s(b.size() / 2, 0);
        memcpy(&s[0], b.data(), b.size());
        if (s.back() != 0)
            return {};
        s.pop_back();
        return s;
    }
    void put(const Text &name, const Bytes &data) {
        check(h && RegSetValueExW(h, name.c_str(), 0, REG_BINARY, data.data(),
                                  static_cast<DWORD>(data.size())) == ERROR_SUCCESS,
              "cannot journal shell record");
    }
    void string(const Text &name, const Text &value) {
        check(h && RegSetValueExW(h, name.c_str(), 0, REG_SZ,
                                  reinterpret_cast<const BYTE *>(value.c_str()),
                                  (value.size() + 1) * sizeof(wchar_t)) == ERROR_SUCCESS,
              "cannot record shell folder");
    }
};
struct Temp {
    Text file;
    explicit Temp(const Text &dir) {
        wchar_t f[MAX_PATH];
        check(GetTempFileNameW(dir.c_str(), L"SCM", 0, f) != 0, "cannot allocate shell temp");
        file = f;
    }
    ~Temp() { DeleteFileW(file.c_str()); }
};
static Bytes read(const Text &file) {
    check(regular(file), "not a regular shortcut");
    HANDLE h = CreateFileW(file.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL, nullptr);
    check(h != INVALID_HANDLE_VALUE, "cannot read shortcut");
    DWORD size = GetFileSize(h, nullptr), n = 0;
    Bytes b;
    if (size > 0 && size <= 1024 * 1024)
        b.resize(size);
    bool ok = !b.empty() && ReadFile(h, b.data(), size, &n, nullptr) && n == size;
    CloseHandle(h);
    check(ok, "invalid shortcut size");
    return b;
}
static void write(const Text &p, const Bytes &bytes) {
    HANDLE h = CreateFileW(p.c_str(), GENERIC_WRITE, 0, nullptr, TRUNCATE_EXISTING, 0, nullptr);
    check(h != INVALID_HANDLE_VALUE, "cannot write link temp");
    DWORD n = 0;
    bool ok = WriteFile(h, bytes.data(), static_cast<DWORD>(bytes.size()), &n, nullptr) &&
              n == bytes.size() && FlushFileBuffers(h);
    CloseHandle(h);
    check(ok, "cannot flush link temp");
}
struct Link {
    IShellLinkW *l = nullptr;
    IPersistFile *f = nullptr;
    Link() {
        check(SUCCEEDED(
                  CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&l))),
              "cannot create shell link");
        if (FAILED(l->QueryInterface(IID_PPV_ARGS(&f)))) {
            l->Release();
            throw Failure("cannot create shell persistence");
        }
    }
    ~Link() {
        f->Release();
        l->Release();
    }
    Text standard(const Text &file, Text &wd) {
        if (FAILED(f->Load(file.c_str(), STGM_READ)))
            return {};
        wchar_t buf[32768] = {};
        int icon = 0, show = 0;
        WORD hot = 0;
        if (FAILED(l->GetPath(buf, 32768, nullptr, SLGP_RAWPATH)) || !buf[0])
            return {};
        Text target = buf;
        if (FAILED(l->GetArguments(buf, 32768)) || buf[0] || FAILED(l->GetDescription(buf, 32768)) ||
            buf[0] || FAILED(l->GetHotkey(&hot)) || hot || FAILED(l->GetShowCmd(&show)) ||
            show != SW_SHOWNORMAL || FAILED(l->GetIconLocation(buf, 32768, &icon)) || icon != 0 ||
            (buf[0] && !samePath(buf, target)))
            return {};
        if (FAILED(l->GetWorkingDirectory(buf, 32768)))
            return {};
        wd = buf;
        IShellLinkDataList *list = nullptr;
        DWORD flags = 0;
        if (FAILED(l->QueryInterface(IID_PPV_ARGS(&list))))
            return {};
        bool safe = SUCCEEDED(list->GetFlags(&flags)) &&
                    !(flags & (SLDF_RUNAS_USER | SLDF_HAS_DARWINID | SLDF_RUN_IN_SEPARATE));
        list->Release();
        return safe ? target : Text();
    }
    void save(const Text &target, const Text &root, const Text &file, bool icon) {
        check(SUCCEEDED(l->SetPath(target.c_str())) && SUCCEEDED(l->SetWorkingDirectory(root.c_str())) &&
                  (!icon || SUCCEEDED(l->SetIconLocation(target.c_str(), 0))) &&
                  SUCCEEDED(f->Save(file.c_str(), TRUE)),
              "cannot generate shortcut");
    }
};
struct Copy {
    Text key, root;
};
static std::vector<Copy> copies(const Text &app, const Text &product) {
    std::vector<Copy> out;
    Reg keys(arp.substr(0, arp.size() - 1));
    if (!keys.h)
        return out;
    for (DWORD i = 0;; i++) {
        wchar_t name[512];
        DWORD len = 512;
        LONG e = RegEnumKeyExW(keys.h, i, name, &len, nullptr, nullptr, nullptr, nullptr);
        if (e == ERROR_NO_MORE_ITEMS)
            break;
        check(e == ERROR_SUCCESS, "cannot enumerate installed products");
        HKEY readable = nullptr;
        if (RegOpenKeyExW(keys.h, name, 0, KEY_READ | KEY_WOW64_32KEY, &readable) != ERROR_SUCCESS)
            continue;
        RegCloseKey(readable);
        Reg k(arp + name);
        auto display = k.str(L"DisplayName"), root = k.str(L"InstallLocation");
        if (root.empty() || display.size() <= app.size() ||
            !samePath(display.substr(0, app.size()), app) ||
            (display[app.size()] != L' ' && display[app.size()] != L'（'))
            continue;
        if (!samePath(k.str(L"ShortcutFamily"), app)) {
            // Only released installer families with this exact registration layout
            // may participate before they have ever written a Shell journal.
            bool legacy = false;
            for (const auto &id : {product, Text(L"Shuicanmou2Acceptance"),
                                   Text(L"CaishuiUpdateC161Test"), Text(L"CaishuiExpertTest")}) {
                if (Text(name).find(id + L"-") == 0) {
                    legacy = true;
                    break;
                }
            }
            if (!legacy)
                continue;
        }
        if (samePath(k.str(L"UninstallString"), L"\"" + path(root, remove) + L"\"") &&
            regular(path(root, remove)) && regular(path(root, start)))
            out.push_back({name, root});
    }
    return out;
}
struct Slot {
    Text id, file, target;
    bool isGuide, desktop;
};
static const Copy *owner(const Text &file, const Slot &s, const std::vector<Copy> &all,
                         const Text &exclude = L"") {
    Link link;
    Text wd;
    auto target = link.standard(file, wd);
    if (target.empty())
        return nullptr;
    for (auto &c : all) {
        if (samePath(c.root, exclude) || (!wd.empty() && !samePath(wd, c.root)))
            continue;
        // Never touch the destination of an unrecognized link (in particular a UNC path).
        if ((s.isGuide ? ownedGuide(target, c.root) : samePath(target, path(c.root, s.target))) &&
            regular(target))
            return &c;
    }
    return nullptr;
}
static Text journal(const Text &key, const Text &slot) { return arp + key + L"\\ShellEntries\\" + slot; }
static bool replaceIf(const Text &dest, const Bytes &before, const Bytes &after) {
    if (present(dest)) {
        if (before.empty() || !regular(dest) || read(dest) != before)
            return false;
    } else if (!before.empty())
        return false;
    if (after.empty()) {
        return !present(dest) || DeleteFileW(dest.c_str());
    }
    Temp tmp(parent(dest));
    write(tmp.file, after);
    // Without a previous link, do not overwrite a file created since our check.
    return MoveFileExW(tmp.file.c_str(), dest.c_str(),
                       MOVEFILE_WRITE_THROUGH | (before.empty() ? 0 : MOVEFILE_REPLACE_EXISTING)) !=
           FALSE;
}
static void installSlot(const Slot &s, const Text &key, const Text &root, const std::vector<Copy> &all) {
    const bool exists = present(s.file);
    Bytes former;
    const Copy *previous = nullptr;
    if (exists) {
        if (!regular(s.file) || (previous = owner(s.file, s, all)) == nullptr)
            return;
        former = read(s.file);
        Reg earlier(journal(previous->key, s.id));
        auto written = earlier.get(L"Written", REG_BINARY);
        if (!written.empty() && written != former)
            return; // Customer changed this installed entry.
    }
    Temp generated(parent(s.file));
    Link link;
    link.save(path(root, s.target), root, generated.file, s.desktop);
    auto next = read(generated.file);
    Reg current(journal(key, s.id), true);
    if (previous) {
        current.put(L"Prior0", former);
        Reg earlier(journal(previous->key, s.id));
        if (earlier.get(L"Written", REG_BINARY) == former) {
            for (unsigned i = 0; i < 4096; i++) {
                auto b = earlier.get(L"Prior" + std::to_wstring(i), REG_BINARY);
                if (b.empty())
                    break;
                check(i != 4095, "shortcut history capacity reached");
                current.put(L"Prior" + std::to_wstring(i + 1), b);
            }
        }
    }
    current.put(L"Written", next);
    check(replaceIf(s.file, former, next), "shortcut changed while installing");
}
static void removeSlot(const Slot &s, const Text &key, const Text &root, const std::vector<Copy> &all,
                       const Text &denied = L"", const Text &fallback = L"",
                       const Text &fallbackGuide = L"") {
    Reg j(journal(key, s.id));
    auto written = j.get(L"Written", REG_BINARY);
    if (written.empty() || !present(s.file) || !regular(s.file) || read(s.file) != written)
        return;
    Bytes restore;
    bool unhealthyPredecessor = false;
    for (unsigned i = 0; i < 4096; i++) {
        auto prior = j.get(L"Prior" + std::to_wstring(i), REG_BINARY);
        if (prior.empty())
            break;
        Temp candidate(parent(s.file));
        write(candidate.file, prior);
        auto c = owner(candidate.file, s, all, root);
        if (c) {
            if (!denied.empty() && GetPrivateProfileIntW(L"roots", c->root.c_str(), 0, denied.c_str())) {
                unhealthyPredecessor = true;
                continue;
            }
            restore = prior;
            break;
        }
    }
    if (restore.empty() && unhealthyPredecessor && !fallback.empty()) {
        Text target =
            s.isGuide && !regular(path(fallback, guide)) ? fallbackGuide : path(fallback, s.target);
        if (regular(target)) {
            Temp t(parent(s.file));
            Link link;
            link.save(target, fallback, t.file, s.desktop);
            restore = read(t.file);
        }
    }
    check(replaceIf(s.file, written, restore), "shortcut changed while uninstalling");
}
static int process(int argc, wchar_t **argv) {
    bool install = Text(argv[1]) == L"--install-links";
    if (argc != (install ? 9 : 12))
        return 2;
    Text key = argv[2], product = argv[3], app = argv[4], root = argv[5], desktop = argv[6],
         menu = argv[7], label = argv[8];
    if (!leaf(key) || !leaf(product) || !leaf(app) || !leaf(label) || key.find(product + L"-") != 0)
        return 2;
    Reg row(arp + key);
    if (!samePath(row.str(L"InstallLocation"), root))
        return 2;
    const Text group = path(menu, app), productFolder = path(group, product);
    Reg folders(arp + key + L"\\ShellEntries", install);
    Text actual = folders.str(L"PrivateFolder");
    if (install) {
        if (directory(group))
            folders.string(L"CreatedGroup", L"1");
        if (directory(productFolder))
            folders.string(L"CreatedProduct", L"1");
        for (unsigned n = 1;; ++n) {
            check(n < 10000, "no free private folder");
            actual = n == 1 ? label : label + L" (" + std::to_wstring(n) + L")";
            if (CreateDirectoryW(path(productFolder, actual).c_str(), nullptr))
                break;
            check(GetLastError() == ERROR_ALREADY_EXISTS, "cannot allocate a private menu folder");
        }
        folders.string(L"PrivateFolder", actual);
    } else if (actual.empty()) {
        return 0;
    }
    check(leaf(actual) && (actual == label || actual.find(label + L" (") == 0),
          "invalid private folder record");
    const Text copyFolder = path(productFolder, actual);
    std::vector<Slot> slots = {{L"desktop", path(desktop, app + L".lnk"), start, false, true},
                               {L"start", path(group, L"启动.lnk"), start, false, false},
                               {L"guide", path(group, L"测试说明.lnk"), guide, true, false},
                               {L"remove", path(group, L"卸载.lnk"), remove, false, false},
                               {L"copyStart", path(copyFolder, L"启动.lnk"), start, false, false},
                               {L"copyRemove", path(copyFolder, L"卸载.lnk"), remove, false, false}};
    auto all = copies(app, product);
    if (install) {
        try {
            for (auto &s : slots) {
                if (!s.isGuide || regular(path(root, guide)))
                    installSlot(s, key, root, all);
            }
        } catch (...) {
            for (auto &s : slots)
                removeSlot(s, key, root, all);
            throw;
        }
    } else {
        for (auto &s : slots)
            removeSlot(s, key, root, all, argv[9], argv[10], argv[11]);
        RemoveDirectoryW(copyFolder.c_str());
        if (folders.str(L"CreatedProduct") == L"1")
            RemoveDirectoryW(productFolder.c_str());
        if (folders.str(L"CreatedGroup") == L"1")
            RemoveDirectoryW(group.c_str());
    }
    return 0;
}
} // namespace shell_entries
