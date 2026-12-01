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
const Text customerRemove = L"卸载税参谋2.0.exe", customerGuide = L"使用说明.txt";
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
    Text key, root, product, previousRoot;
    bool legacy;
    Text uninstaller;
};

static bool numericPart(const Text &text) {
    return !text.empty() && text.find_first_not_of(L"0123456789") == Text::npos;
}

// Published ARP keys end in a four-part installer version and an optional copy index.
static Text productFromKey(Text key) {
    auto copy = key.rfind(L"-copy-");
    if (copy != Text::npos && numericPart(key.substr(copy + 6)))
        key.resize(copy);
    auto sep = key.rfind(L'-');
    if (sep == Text::npos || !leaf(key.substr(0, sep)))
        return {};
    auto version = key.substr(sep + 1);
    size_t pos = 0;
    for (int i = 0; i < 4; ++i) {
        auto dot = version.find(L'.', pos);
        if ((i == 3) != (dot == Text::npos) || !numericPart(version.substr(pos, dot - pos)))
            return {};
        if (dot != Text::npos)
            pos = dot + 1;
    }
    return key.substr(0, sep);
}

static std::vector<Copy> copies(const Text &app, const Text &product) {
    std::vector<Copy> out;
    Reg keys(arp.substr(0, arp.size() - 1));
    if (!keys.h)
        return out;
    for (DWORD i = 0;; ++i) {
        wchar_t name[512];
        DWORD len = 512;
        LONG e = RegEnumKeyExW(keys.h, i, name, &len, nullptr, nullptr, nullptr, nullptr);
        if (e == ERROR_NO_MORE_ITEMS)
            break;
        check(e == ERROR_SUCCESS, "cannot enumerate installed products");
        Text key(name);
        if (key.compare(0, 13, L"PendingShell-") == 0)
            continue;
        const Text id = productFromKey(key);
        if (id.empty())
            continue;
        HKEY readable = nullptr;
        if (RegOpenKeyExW(keys.h, name, 0, KEY_READ | KEY_WOW64_32KEY, &readable) != ERROR_SUCCESS)
            continue;
        RegCloseKey(readable);
        Reg k(arp + key);
        if (samePath(k.str(L"ShellInstallState"), L"pending"))
            continue;
        const Text display = k.str(L"DisplayName"), root = k.str(L"InstallLocation");
        if (root.empty() || display.size() <= app.size() || !samePath(display.substr(0, app.size()), app) ||
            (display[app.size()] != L' ' && display[app.size()] != L'（'))
            continue;
        const Text family = k.str(L"ShortcutFamily");
        const bool legacy = family.empty();
        if (legacy) {
            if (id != product && id != L"Shuicanmou2Acceptance" && id != L"CaishuiUpdateC161Test" &&
                id != L"CaishuiExpertTest")
                continue;
        } else if (!samePath(family, app)) {
            continue;
        }
        const Text uninstall = k.str(L"UninstallString");
        for (const auto& filename : {remove, customerRemove}) {
            if (samePath(uninstall, L"\"" + path(root, filename) + L"\""))
                out.push_back({key, root, id, k.str(L"PreviousInstallLocation"), legacy, filename});
        }
    }
    return out;
}
struct Slot {
    Text id, file, target;
    bool isGuide, desktop;
};
static Text targetFor(const Copy& copy, const Slot& slot) {
    if (slot.target == remove || slot.target == customerRemove)
        return path(copy.root, copy.uninstaller);
    if (slot.isGuide)
        return path(copy.root, copy.uninstaller == customerRemove ? customerGuide : guide);
    return path(copy.root, slot.target);
}
// The parsed target and the ARP row identify a candidate. Its bytes and runtime
// usability are checked separately: a missing target does not erase a receipt.
static const Copy *owner(const Text &file, const Slot &slot, const std::vector<Copy> &all,
                         Text &target, const Text &exclude = L"") {
    Link link;
    Text workingDirectory;
    target = link.standard(file, workingDirectory);
    if (target.empty())
        return nullptr;
    const Copy *matched = nullptr;
    for (const auto &copy : all) {
        if (samePath(copy.root, exclude) ||
            (!workingDirectory.empty() && !samePath(workingDirectory, copy.root)))
            continue;
        if (slot.isGuide ? !ownedGuide(target, copy.root) : !samePath(target, targetFor(copy, slot)))
            continue;
        if (matched)
            return nullptr; // Two registration rows cannot prove who owns the same target.
        matched = &copy;
    }
    return matched;
}

static bool usable(const Copy &copy, const Text &target) {
    // This runs only after the target has matched its registered local installation.
    return regular(path(copy.root, start)) && regular(path(copy.root, copy.uninstaller)) && regular(target);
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
const unsigned historyLimit = 4096;
static void savePrior(Reg &record, unsigned index, const Bytes &link, const Text &key) {
    check(index < historyLimit, "shortcut history capacity reached");
    const Text number = std::to_wstring(index);
    record.put(L"Prior" + number, link);
    if (!key.empty())
        record.string(L"PriorKey" + number, key);
}

static const Copy *registeredPredecessor(const Copy &copy, const std::vector<Copy> &all) {
    if (copy.previousRoot.empty())
        return nullptr;
    const Copy *matched = nullptr;
    for (const auto &candidate : all) {
        if (!samePath(candidate.product, copy.product) || !samePath(candidate.root, copy.previousRoot))
            continue;
        if (matched)
            return nullptr;
        matched = &candidate;
    }
    return matched;
}

// New journals carry exact per-slot bytes. The last image from an older journal
// can lead to a pre-journal installer; remember its proven ARP chain as well.
static const Copy *inheritHistory(Reg &out, const Reg &earlier, const Slot &slot,
                                  const std::vector<Copy> &all, unsigned &index) {
    const Copy *tail = nullptr;
    for (unsigned i = 0; i < historyLimit; ++i) {
        const Text number = std::to_wstring(i);
        const Bytes prior = earlier.get(L"Prior" + number, REG_BINARY);
        if (prior.empty())
            return tail;
        Temp candidate(parent(slot.file));
        write(candidate.file, prior);
        Text target;
        tail = owner(candidate.file, slot, all, target);
        const Text key = earlier.str(L"PriorKey" + number);
        if (tail && !key.empty() && !samePath(key, tail->key))
            tail = nullptr;
        // Unbound old images must not authorize a future occupant of the same path.
        if (tail)
            savePrior(out, index++, prior, tail->key);
    }
    throw Failure("shortcut history capacity reached");
}

// Frozen installers have no journal. A co-installed product may still hold the
// exact image it observed for this bound row and this slot before the classic
// replaced it. Use it only when observations agree and its Shell metadata still
// belongs to the registered, live target.
static Bytes observedLegacyImage(const Copy &expected, const Slot &slot, const std::vector<Copy> &all) {
    Bytes found;
    for (const auto &peer : all) {
        if (peer.legacy)
            continue;
        Reg record(journal(peer.key, slot.id));
        for (unsigned i = 0; i < historyLimit; ++i) {
            const auto index = std::to_wstring(i);
            const auto key = record.str(L"PriorKey" + index);
            if (key.empty())
                break;
            if (!samePath(key, expected.key))
                continue;
            auto image = record.get(L"Prior" + index, REG_BINARY);
            if (image.empty() || (!found.empty() && image != found))
                return {};
            found = std::move(image);
        }
    }
    if (!found.empty()) {
        Temp tmp(parent(slot.file));
        write(tmp.file, found);
        Text target;
        if (owner(tmp.file, slot, all, target) != &expected || !usable(expected, target))
            return {};
    }
    return found;
}

// Old installers recorded a product predecessor, not four old link images.
// Traverse only that observed, same-product chain while its rows still exist.
static void recordHistory(Reg &destination, const Copy &first, const Slot &slot,
                          const std::vector<Copy> &all, const Bytes &original) {
    const Copy *copy = &first;
    std::vector<const Copy *> visited;
    unsigned index = 0;
    savePrior(destination, index++, original, first.key);
    Bytes image = original;
    while (copy && std::find(visited.begin(), visited.end(), copy) == visited.end()) {
        visited.push_back(copy);
        check(visited.size() <= historyLimit, "shortcut predecessor chain too long");
        Reg earlier(journal(copy->key, slot.id));
        if (!image.empty() && earlier.get(L"Written", REG_BINARY) == image) {
            copy = inheritHistory(destination, earlier, slot, all, index);
            if (!copy || std::find(visited.begin(), visited.end(), copy) != visited.end())
                return;
            visited.push_back(copy);
        }
        if (!copy->legacy)
            return; // An absent modern slot is not a product-wide predecessor.
        copy = registeredPredecessor(*copy, all);
        if (!copy || std::find(visited.begin(), visited.end(), copy) != visited.end())
            return;
        const Text target = targetFor(*copy, slot);
        image.clear();
        if (!usable(*copy, target))
            continue; // A damaged intermediate row can still identify its proven predecessor.
        Reg predecessorSlot(journal(copy->key, slot.id));
        image = predecessorSlot.get(L"Written", REG_BINARY);
        if (image.empty()) {
            if (!copy->legacy)
                return;
            image = observedLegacyImage(*copy, slot, all);
            if (image.empty()) {
                Temp generated(parent(slot.file));
                Link link;
                link.save(target, copy->root, generated.file, slot.desktop);
                image = read(generated.file);
            }
        }
        savePrior(destination, index++, image, copy->key);
    }
}
// Accept only the exact bytes this slot wrote, or the original, usable shortcut of a frozen installer.
static const Copy* previousOwner(const Slot& slot, const std::vector<Copy>& all, Bytes& image) {
    if (!regular(slot.file))
        return nullptr;
    Text target;
    const Copy* previous = owner(slot.file, slot, all, target);
    if (!previous)
        return nullptr;
    image = read(slot.file);
    const Bytes written = Reg(journal(previous->key, slot.id)).get(L"Written", REG_BINARY);
    return (written.empty() ? previous->legacy && usable(*previous, target) : written == image)
               ? previous : nullptr;
}

static void installSlot(const Slot &s, const Text &key, const Text &root, const std::vector<Copy> &all) {
    Bytes former;
    const Copy* previous = previousOwner(s, all, former);
    if (present(s.file) && !previous)
        return;
    Temp generated(parent(s.file));
    Link link;
    link.save(path(root, s.target), root, generated.file, s.desktop);
    auto next = read(generated.file);
    Reg current(journal(key, s.id), true);
    if (previous)
        recordHistory(current, *previous, s, all, former);
    current.put(L"Written", next);
    check(replaceIf(s.file, former, next), "shortcut changed while installing");
}

// Unlike a successful uninstall, a failed installation must undo its exact writes,
// including a previously broken (but owned) link. Never change a subsequent edit.
static void rollbackSlot(const Slot &s, const Text &key) {
    Reg record(journal(key, s.id));
    const Bytes written = record.get(L"Written", REG_BINARY);
    if (!written.empty() && present(s.file) && regular(s.file) && read(s.file) == written)
        check(replaceIf(s.file, written, record.get(L"Prior0", REG_BINARY)), "cannot roll back shortcut");
}

static Bytes survivingPrior(const Slot& s, Reg& record, const Text& root, const std::vector<Copy>& all,
                            const Text& denied, const Text& fallback, const Text& fallbackGuide) {
    Bytes restore;
    for (unsigned i = 0; i < historyLimit; ++i) {
        const Text number = std::to_wstring(i);
        const Bytes prior = record.get(L"Prior" + number, REG_BINARY);
        if (prior.empty())
            break; // Originally absent: do not invent a predecessor.
        Temp candidate(parent(s.file));
        write(candidate.file, prior);
        Text target;
        auto copy = owner(candidate.file, s, all, target, root);
        if (!copy)
            continue;
        const Text boundKey = record.str(L"PriorKey" + number);
        if ((!boundKey.empty() && !samePath(boundKey, copy->key)) ||
            (!denied.empty() && GetPrivateProfileIntW(L"roots", copy->root.c_str(), 0, denied.c_str())))
            continue;
        if (usable(*copy, target)) {
            restore = prior;
            break;
        }
        // NSIS may have verified the same bound root under a new signed release;
        // an old version-relative guide may then need its current verified path.
        if (s.isGuide && samePath(copy->root, fallback) && ownedGuide(fallbackGuide, copy->root) &&
            usable(*copy, fallbackGuide)) {
            Link link;
            link.save(fallbackGuide, copy->root, candidate.file, s.desktop);
            restore = read(candidate.file);
            break;
        }
    }
    return restore;
}

static void removeSlot(const Slot &s, const Text &key, const Text &root, const std::vector<Copy> &all,
                       const Text &denied = L"", const Text &fallback = L"",
                       const Text &fallbackGuide = L"") {
    Reg record(journal(key, s.id));
    auto written = record.get(L"Written", REG_BINARY);
    if (written.empty() || !present(s.file) || !regular(s.file) || read(s.file) != written)
        return;
    const Bytes restore = survivingPrior(s, record, root, all, denied, fallback, fallbackGuide);
    check(replaceIf(s.file, written, restore), "shortcut changed while uninstalling");
}
// Older installers may recreate or delete the old display names. A replacement slot keeps
// the current entry usable; an exact history restores the old path on the final uninstall.
static void suppressSlot(const Slot& standard, const Slot& replacement, const Text& key,
                            const std::vector<Copy>& all) {
    Bytes before;
    const Copy* former = previousOwner(standard, all, before);
    if (present(standard.file) && !former)
        return; // A customer's shortcut or other file retains its name and bytes.
    Reg row(journal(key, standard.id), true);
    if (former) {
        recordHistory(row, *former, standard, all, before);
        row.put(L"BeforeHide", before);
    } else {
        Bytes protectedImage;
        const Copy* previous = previousOwner(replacement, all, protectedImage);
        if (previous) {
            Reg earlier(journal(previous->key, standard.id));
            if (earlier.str(L"Suppressed") == L"1") {
                unsigned n = 0;
                inheritHistory(row, earlier, standard, all, n);
            }
        }
    }
    row.string(L"Suppressed", L"1");
    if (former)
        check(replaceIf(standard.file, before, {}), "shortcut changed while closing its duplicate");
}

static void restoreSuppressedSlot(const Slot& standard, const Text& key, const Text& root,
                                     const std::vector<Copy>& all, const Text& denied, const Text& fallback,
                                  const Text& fallbackGuide, bool failed) {
    Reg row(journal(key, standard.id));
    if (row.str(L"Suppressed") != L"1" || present(standard.file))
        return;
    if (!failed && std::any_of(all.begin(), all.end(), [&](const Copy& copy) {
            return !samePath(copy.key, key) && Reg(journal(copy.key, standard.id)).str(L"Suppressed") == L"1"
                   && usable(copy, path(copy.root, start));
        }))
        return; // Another surviving copy still owns the replacement slot.
    const Bytes restore = failed ? row.get(L"BeforeHide", REG_BINARY)
                                 : survivingPrior(standard, row, root, all, denied, fallback, fallbackGuide);
    if (!restore.empty())
        check(replaceIf(standard.file, {}, restore), "shortcut changed while restoring its predecessor");
}
#include "installer-shell-repair.h"

static unsigned compatibilityIndex(const Text &key) {
    const Text text = Reg(arp + key + L"\\ShellEntries").str(L"CompatibilityIndex");
    if (text.empty() || text.size() > 4 || text.front() == L'0' ||
        text.find_first_not_of(L"0123456789") != Text::npos)
        return 0;
    return static_cast<unsigned>(std::stoul(text));
}
static Text compatibilityName(const Text &app, unsigned index) {
    return app + L"（新版）" + (index == 1 ? Text() : L" (" + std::to_wstring(index) + L")");
}
static std::vector<Slot> compatibilitySlots(const Text &desktop, const Text &menu, const Text &name, bool branded = false) {
    const Text group = path(menu, name);
    return {{L"compatDesktop", path(desktop, name + L".lnk"), start, false, true},
            {L"compatStart", path(group, L"启动.lnk"), start, false, false},
            {branded ? L"compatUserGuide" : L"compatGuide", path(group, branded ? L"使用说明.lnk" : L"测试说明.lnk"), branded ? customerGuide : guide, true, false},
            {branded ? L"compatUninstall" : L"compatRemove", path(group, branded ? L"卸载税参谋2.0.lnk" : L"卸载.lnk"), branded ? customerRemove : remove, false, false}};
}
static std::vector<Copy> compatibilityCopies(unsigned index, const std::vector<Copy> &all) {
    std::vector<Copy> result;
    for (const auto &c : all)
        if (compatibilityIndex(c.key) == index)
            result.push_back(c);
    return result;
}
// A menu group can be removed and replaced while its installations survive.
// Keep the original directory identity so a replacement (including a junction)
// cannot inherit the earlier group's ownership.
static Text compatibilityFolderId(const Text &group) {
    HANDLE h = CreateFileW(group.c_str(), FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                           nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    if (h == INVALID_HANDLE_VALUE)
        return {};
    BY_HANDLE_FILE_INFORMATION info = {};
    const bool ok = GetFileInformationByHandle(h, &info) &&
                    (info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
                    !(info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT);
    CloseHandle(h);
    if (!ok)
        return {};
    return std::to_wstring(info.dwVolumeSerialNumber) + L"-" + std::to_wstring(info.nFileIndexHigh) +
           L"-" + std::to_wstring(info.nFileIndexLow);
}
static bool availableCompatibilityPath(const Text &p) {
    if (GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES)
        return false;
    const DWORD error = GetLastError();
    return error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND;
}
// Reuse a named group only if a registered copy created it and every occupied
// slot still contains a link written by that group. A customer can pre-claim
// the desktop filename, the entire menu folder, or any individual link.
static bool reusableCompatibilityGroup(const Text &group, const std::vector<Slot> &slots,
                                       const std::vector<Copy> &known) {
    const Text folderId = compatibilityFolderId(group);
    if (folderId.empty() || std::none_of(known.begin(), known.end(), [&](const Copy &c) {
            return Reg(arp + c.key + L"\\ShellEntries").str(L"CompatibilityFolderId") == folderId;
        }))
        return false;
    for (const auto &s : slots) {
        if (availableCompatibilityPath(s.file))
            continue;
        if (!regular(s.file))
            return false;
        Bytes bytes;
        try {
            bytes = read(s.file);
        } catch (const Failure &) {
            return false;
        }
        bool owned = std::any_of(known.begin(), known.end(), [&](const Copy &c) {
            return Reg(journal(c.key, s.id)).get(L"Written", REG_BINARY) == bytes;
        });
        if (!owned)
            return false;
    }
    return true;
}
static unsigned allocateCompatibilityGroup(const Text &desktop, const Text &menu, const Text &app,
                                           const std::vector<Copy> &all, bool branded, bool &created) {
    // Packages predating the per-link journal may delete the four original
    // paths without checking their targets. Retain the protected namespace
    // across newer copies even after the last such legacy package is removed.
    bool legacy = false;
    std::vector<unsigned> groups;
    for (const auto &c : all) {
        if (c.legacy)
            legacy = true;
        unsigned index = compatibilityIndex(c.key);
        if (index && std::find(groups.begin(), groups.end(), index) == groups.end())
            groups.push_back(index);
    }
    for (unsigned index : groups) {
        const Text name = compatibilityName(app, index);
        if (reusableCompatibilityGroup(path(menu, name), compatibilitySlots(desktop, menu, name, branded),
                                       compatibilityCopies(index, all)))
            return index;
    }
    if (!legacy && groups.empty())
        return 0;
    for (unsigned index = 1; index < 10000; ++index) {
        if (std::find(groups.begin(), groups.end(), index) != groups.end())
            continue;
        const Text name = compatibilityName(app, index);
        if (!availableCompatibilityPath(path(desktop, name + L".lnk")) || !availableCompatibilityPath(path(menu, name)))
            continue;
        if (CreateDirectoryW(path(menu, name).c_str(), nullptr)) {
            created = true;
            return index;
        }
        check(GetLastError() == ERROR_ALREADY_EXISTS, "cannot create compatibility menu folder");
    }
    throw Failure("no free compatibility menu folder");
}
static int process(int argc, wchar_t **argv) {
    if (argc < 2)
        return 2;
    const Text mode = argv[1];
    const bool install = mode == L"--install-links", repair = mode == L"--repair-links";
    if ((!install && !repair && mode != L"--remove-links") || argc != (install || repair ? 9 : 12))
        return 2;
    Text key = argv[2], product = argv[3], app = argv[4], root = argv[5], desktop = argv[6],
         menu = argv[7], label = argv[8];
    if (!leaf(key) || !leaf(product) || !leaf(app) || !leaf(label))
        return 2;
    const bool pending = key.find(L"PendingShell-" + product + L"-") == 0;
    if ((pending && repair) || (!pending && (install || key.find(product + L"-") != 0)))
        return 2;
    Reg row(arp + key);
    const Text state = row.str(L"ShellInstallState");
    // Publication marks the staged row complete just before its atomic rename.
    // A direct uninstall may need to clean that precise row after an interruption.
    const bool interruptedRename = pending && mode == L"--remove-links" && state == L"complete";
    if (!samePath(row.str(L"InstallLocation"), root) || (pending != (state == L"pending") && !interruptedRename))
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
    const bool branded = samePath(row.str(L"UninstallString"), L"\"" + path(root, customerRemove) + L"\"");
    const Text guideName = branded ? customerGuide : guide, uninstallName = branded ? customerRemove : remove;
    const Text guideLink = branded ? L"使用说明.lnk" : L"测试说明.lnk";
    const Text uninstallLink = branded ? L"卸载税参谋2.0.lnk" : L"卸载.lnk";
    std::vector<Slot> slots = {{L"desktop", path(desktop, app + L".lnk"), start, false, true},
                               {L"start", path(group, L"启动.lnk"), start, false, false},
                               {branded ? L"userGuide" : L"guide", path(group, guideLink), guideName, true, false},
                               {branded ? L"uninstall" : L"remove", path(group, uninstallLink), uninstallName, false, false},
                               {L"copyStart", path(copyFolder, L"启动.lnk"), start, false, false},
                               {branded ? L"copyUninstall" : L"copyRemove", path(copyFolder, uninstallLink), uninstallName, false, false}};
    const size_t standardCount = slots.size();
    std::vector<Copy> all;
    if (!repair)
        all = copies(app, product);
    bool createdCompatGroup = false;
    const unsigned index = install ? allocateCompatibilityGroup(desktop, menu, app, all, branded, createdCompatGroup)
                                   : compatibilityIndex(key);
    Text compatGroup;
    bool ownsCompatFolder = false;
    std::vector<Copy> peers;
    if (index) {
        const Text name = compatibilityName(app, index);
        compatGroup = path(menu, name);
        const Text folderId = compatibilityFolderId(compatGroup);
        if (install) {
            check(!folderId.empty(), "cannot identify compatibility menu folder");
            folders.string(L"CompatibilityIndex", std::to_wstring(index));
            folders.string(L"CompatibilityFolderId", folderId);
        }
        ownsCompatFolder = !folderId.empty() && folders.str(L"CompatibilityFolderId") == folderId;
        auto extra = compatibilitySlots(desktop, menu, name, branded);
        for (const auto &s : extra)
            if (s.desktop || ownsCompatFolder)
                slots.push_back(s);
        peers = compatibilityCopies(index, all);
    }
    struct Replaced {
        Slot oldSlot, replacement;
        bool group;
    };
    std::vector<Replaced> replaced;
    if (branded) {
        // Keep each old filename separate from the new menu slot: a classic installed later
        // can republish just the old name. Record it again before restoring the new default.
        replaced.push_back({{L"guide", path(group, L"测试说明.lnk"), guide, true, false}, slots[2], false});
        replaced.push_back({{L"remove", path(group, L"卸载.lnk"), remove, false, false}, slots[3], false});
        if (index) {
            const auto previous = compatibilitySlots(desktop, menu, compatibilityName(app, index));
            const auto current = compatibilitySlots(desktop, menu, compatibilityName(app, index), true);
            replaced.push_back({slots[0], current[0], false});
            if (ownsCompatFolder) {
                replaced.push_back({previous[2], current[2], true});
                replaced.push_back({previous[3], current[3], true});
            }
        }
    }
    if (repair) {
        for (const auto &s : slots)
            repairMissingSlot(s, key, root);
        return 0;
    }
    if (install) {
        try {
            for (const auto& entry : replaced) {
                if (regular(path(root, entry.replacement.target)))
                    suppressSlot(entry.oldSlot, entry.replacement, key, entry.group ? peers : all);
            }
            for (size_t i = 0; i < slots.size(); ++i) {
                const auto &s = slots[i];
                if (s.isGuide && !regular(path(root, s.target)))
                    continue;
                if (i == 0 && branded && index)
                    continue; // Only the protected desktop slot is visible in a mixed installation.
                installSlot(s, key, root, i < standardCount ? all : peers);
                if (i >= standardCount)
                    check(!Reg(journal(key, s.id)).get(L"Written", REG_BINARY).empty(),
                          "compatibility shortcut became occupied");
            }
            publishStagedRegistration(key, product);
        } catch (...) {
            for (const auto &s : slots)
                rollbackSlot(s, key);
            for (const auto& entry : replaced)
                restoreSuppressedSlot(entry.oldSlot, key, root, entry.group ? peers : all, {}, {}, {}, true);
            if (createdCompatGroup && ownsCompatFolder)
                RemoveDirectoryW(compatGroup.c_str());
            throw;
        }
    } else {
        const Text fallback = argv[10];
        const bool fallbackInGroup = std::any_of(peers.begin(), peers.end(), [&](const Copy &c) {
            return samePath(c.root, fallback);
        });
        for (size_t i = 0; i < slots.size(); ++i) {
            const bool compat = i >= standardCount;
            removeSlot(slots[i], key, root, compat ? peers : all, argv[9],
                       !compat || fallbackInGroup ? fallback : Text(), argv[11]);
        }
        for (const auto& entry : replaced)
            restoreSuppressedSlot(entry.oldSlot, key, root, entry.group ? peers : all, argv[9],
                                  !entry.group || fallbackInGroup ? fallback : Text(), argv[11], false);
        if (ownsCompatFolder && std::none_of(peers.begin(), peers.end(), [&](const Copy &c) {
                return !samePath(c.key, key);
            }))
            RemoveDirectoryW(compatGroup.c_str());
        RemoveDirectoryW(copyFolder.c_str());
        if (folders.str(L"CreatedProduct") == L"1")
            RemoveDirectoryW(productFolder.c_str());
        if (folders.str(L"CreatedGroup") == L"1")
            RemoveDirectoryW(group.c_str());
    }
    return 0;
}
} // namespace shell_entries
