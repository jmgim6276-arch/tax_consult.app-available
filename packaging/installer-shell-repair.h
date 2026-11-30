// Included inside shell_entries, after Slot and the journal primitives.
// The parent enumerated by older uninstallers must contain only completed product rows.
static void publishStagedRegistration(const Text &key, const Text &product) {
    const Text prefix = L"PendingShell-";
    check(key.find(prefix + product + L"-") == 0, "expected a pending installation");
    const Text finalKey = key.substr(prefix.size());
    Reg staged(arp + key, true);
    check(staged.str(L"ShellInstallState") == L"pending", "incomplete installation journal");
    using Rename = LSTATUS (WINAPI *)(HKEY, LPCWSTR, LPCWSTR);
    const auto rename = reinterpret_cast<Rename>(
        GetProcAddress(GetModuleHandleW(L"advapi32.dll"), "RegRenameKey"));
    check(rename != nullptr, "registry rename unavailable");
    Reg parentKey(arp.substr(0, arp.size() - 1), true);
    Reg defaults(path(L"Software\\CaishuiAnalysis\\Desktop", product), true);
    struct Field {
        const wchar_t *name;
        Bytes oldValue;
        bool existed;
    };
    Field fields[] = {{L"PreviousInstallLocation", {}, false}, {L"PreviousVersion", {}, false},
                      {L"DisplayVersion", {}, false}, {L"InstallLocation", {}, false}};
    for (auto &field : fields) {
        DWORD type = 0, length = 0;
        LONG status = RegQueryValueExW(defaults.h, field.name, nullptr, &type, nullptr, &length);
        if (status == ERROR_FILE_NOT_FOUND)
            continue;
        check(status == ERROR_SUCCESS && type == REG_SZ && length > 0,
              "invalid previous default registration");
        field.oldValue = defaults.get(field.name, REG_SZ);
        check(field.oldValue.size() == length, "default registration changed");
        field.existed = true;
    }
    unsigned written = 0;
    bool published = false;
    try {
        // Publish the complete subtree first. Even an interrupted installer must
        // never leave a default location pointing to an unpublished copy.
        staged.string(L"ShellInstallState", L"complete");
        check(rename(parentKey.h, key.c_str(), finalKey.c_str()) == ERROR_SUCCESS,
              "cannot commit installation registration");
        published = true;
        for (auto &field : fields) {
            defaults.string(field.name, staged.str(field.name));
            ++written;
        }
    } catch (...) {
        while (written) {
            const auto &field = fields[--written];
            LONG status = field.existed
                ? RegSetValueExW(defaults.h, field.name, 0, REG_SZ, field.oldValue.data(),
                                 static_cast<DWORD>(field.oldValue.size()))
                : RegDeleteValueW(defaults.h, field.name);
            check(status == ERROR_SUCCESS || (!field.existed && status == ERROR_FILE_NOT_FOUND),
                  "cannot restore previous default registration");
        }
        if (published)
            check(rename(parentKey.h, finalKey.c_str(), key.c_str()) == ERROR_SUCCESS,
                  "cannot return installation to its pending registration");
        staged.string(L"ShellInstallState", L"pending");
        throw;
    }
}

static void repairMissingSlot(const Slot &slot, const Text &key, const Text &root) {
    Reg history(journal(key, slot.id));
    if (present(slot.file) || history.get(L"Written", REG_BINARY).empty())
        return;

    const auto target = path(root, slot.target);
    check(regular(target), "shortcut target is missing");
    const Text folder = parent(slot.file);
    const DWORD attributes = GetFileAttributesW(folder.c_str());
    check(attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY) &&
          (slot.desktop || !(attributes & FILE_ATTRIBUTE_REPARSE_POINT)),
          "shortcut folder is missing or redirected");
    Temp generated(folder);
    Link link;
    link.save(target, root, generated.file, slot.desktop);
    auto bytes = read(generated.file);
    // Preserve the original predecessor chain and never replace an existing user link.
    Reg writable(journal(key, slot.id), true);
    writable.put(L"Written", bytes);
    check(replaceIf(slot.file, {}, bytes), "shortcut changed while repairing");
}
