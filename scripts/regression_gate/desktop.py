"""Desktop field regression: write a new receipt for every invocation, never reuse old passes."""
from concurrent.futures import ThreadPoolExecutor
import base64
import hashlib
import json
import os
from pathlib import Path
import re
import runpy
import shutil
import struct
import subprocess
import sys
import time
import uuid
from xml.etree import ElementTree

from regression_gate.windows_resources import pe_resources
from regression_gate.word_worker_pe import verify_word_worker

KEYS = ("brand-icons", "desktop-ownership", "update-focus", "update-deferred",
        "account-copy", "account-retry", "install-logging", "startup-io", "pe-mitigations", "update-protocol", "update-chain")


class MissingFixture(Exception):
    def __init__(self, message, reason_code="missing-fixture"):
        super().__init__(message)
        self.reason_code=reason_code


def digest(path):
    with Path(path).open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


class Field:
    def __init__(self, ctx):
        self.repo = Path(ctx.repo).resolve()
        self.output = Path(ctx.out).resolve()
        self.config = ctx.config.get("desktop", {})
        self.program = Path(ctx.config["visual"]["program"]).resolve()
        self.id = uuid.uuid4().hex[:10]
        self.work = Path(self.config.get("work", self.output / "desktop-work")).resolve() / self.id
        self.log = self.output / ("desktop-" + self.id)
        if os.name != "nt" or self.output.drive.upper() != "D:" or self.work.drive.upper() != "D:":
            raise MissingFixture("Windows and a D-drive evidence and scratch directory are required")
        self.log.mkdir(parents=True)
        self.work.mkdir(parents=True)
        self.env = os.environ.copy()
        if self.config.get("git_object_store"):
            self.env["GIT_ALTERNATE_OBJECT_DIRECTORIES"]=str(self.path("git_object_store"))
        for key, name in (("TEMP","temp"),("TMP","temp"),("TMPDIR","temp"),("LOCALAPPDATA","profile/local"),
                          ("APPDATA","profile/roaming"),("USERPROFILE","profile"),("XDG_CACHE_HOME","cache"),
                          ("MPLCONFIGDIR","cache/mpl"),("QT_SHADER_CACHE_PATH","cache/qt")):
            directory = self.work / name
            directory.mkdir(parents=True, exist_ok=True)
            self.env[key] = str(directory)
        self.env.update(PYTHONDONTWRITEBYTECODE="1", PYTHONUTF8="1", CAISHUI_TEST_DRIVE="D:",
                        QT_QPA_PLATFORM="offscreen", QML_DISABLE_DISK_CACHE="1")
        if self.config.get("qmake") and self.config.get("make"):
            qtbin = Path(self.config["qmake"]).parent
            makebin = Path(self.config["make"]).parent
            self.env["PATH"] = os.pathsep.join([str(qtbin),str(makebin),self.env["PATH"]])
            self.env["QT_PLUGIN_PATH"] = str(qtbin.parent / "plugins")

    def path(self, key):
        path = self.config.get(key)
        if not path or not Path(path).exists():
            raise MissingFixture("Missing configured tool or isolated fixture: " + key)
        return Path(path).resolve()

    def command(self, case, name, args, cwd=None, env=None, timeout=450, private=False, expected=0):
        args = list(map(str, args))
        if private:
            args = [str(self.path("private_desktop")), *args]
        target = self.log / (case + "-" + name + ".log")
        with target.open("wb") as log:
            cp = subprocess.run(args, cwd=cwd or self.repo, env=env or self.env, stdin=subprocess.DEVNULL,
                                stdout=log, stderr=subprocess.STDOUT, timeout=timeout, creationflags=subprocess.CREATE_NO_WINDOW)
        if cp.returncode != expected:
            raise AssertionError(f"{name} exit {cp.returncode} ({target.name})")
        return target

    def qt(self, case, project, target, extra=()):
        folder = self.work / ("qt-" + case)
        folder.mkdir()
        self.command(case, "qmake", [self.path("qmake"), project, *extra], cwd=folder)
        if target == "desktopdelta-ui-test":
            with (folder/"caishui-version.h").open("a",encoding="utf8") as stream:
                stream.write('\nstatic const char CAISHUI_VERSION[] = "2.0.0.1127";\n')
        self.command(case, "build", [self.path("make"), "-j3"], cwd=folder, timeout=600)
        exe = folder / "release" / (target+".exe")
        if not exe.is_file():
            raise AssertionError("qmake produced no test executable")
        return exe

    def run_case(self, key, function):
        started = time.monotonic()
        details = {}
        reason_code=None
        try:
            details = function(self, key)
            status, reason = "passed", details["summary"]
        except MissingFixture as exc:
            status, reason = "blocked", str(exc)
            reason_code=exc.reason_code
        except Exception as exc:
            status, reason = "failed", (str(exc) or type(exc).__name__)
        target = self.log / (key + ".json")
        target.write_text(json.dumps(dict(status=status,detail=reason,seconds=round(time.monotonic()-started,2),
                                         results=details,reasonCode=reason_code),ensure_ascii=False,indent=2),encoding="utf8")
        artifacts = [p.relative_to(self.output).as_posix() for p in sorted(self.log.glob(key+"*")) if p.is_file()]
        return dict(status=status,detail=reason,evidence=artifacts,**({"reasonCode":reason_code} if reason_code else {}))


def ownership(field, key):
    checks = {}
    icons = {}
    storage = field.work / "install-storage"
    field.command(key, "install-storage", [sys.executable, "-B", field.repo/"tests/installer-storage-test.py",
                  "--compiler", field.path("makensis"), "--gxx", field.path("gxx"), "--evidence", storage],
                  timeout=240, private=True)
    paths = json.loads((storage/"result.json").read_bytes())
    assert {"verified-sibling", "occupied-sibling", "occupied-file", "explicit-path", "missing-state",
            "unverified", "already-current", "manual-default", "explicit-default"} <= paths.keys()
    assert all(row["destination_ok"] and row["peak_temp_file"] < 4*1024*1024 for row in paths.values())
    shutil.copyfile(storage/"result.json", field.log/(key+"-storage.json"))
    checks["install-storage"] = len(paths)
    # The test NSIS and its verifier both redirect HKCU to a private hive, and override shell folders.
    for case in ("branded","old-first","new-first","failed-install","branded-seven","branded-seven-custom"):
        dest = field.work / ("ownership-"+case)
        field.command(key, case, [sys.executable,"-B",field.repo/"tests/installer-shortcut-ownership-test.py",
                      "--makensis",field.path("makensis"),"--gxx",field.path("gxx"),"--evidence",dest,"--case",case],timeout=480,private=True)
        summary=json.loads((dest/"result.json").read_bytes())
        assert summary.get("passed") and summary["checks"], f"{case}: expected recorded shell/registry assertions"
        shutil.copyfile(dest/"result.json",field.log/(key+"-"+case+".json"))
        checks[case]=len(summary["checks"])
        if case=="branded":
            paths=list(dest.glob("*-2.0.0.1201-setup.exe"))
            assert len(paths)==1
            want=brand_images(field)
            icons={"installer":icon_check(paths[0],want),"uninstaller":icon_check(dest/"custom-new/卸载税参谋2.0.exe",want)}
    return dict(summary=f"独立 hive、真实 NSIS 合计 {sum(checks.values())} 项，覆盖单入口、两种卸载顺序、失败恢复与七副本混装。",checks=checks,installerUninstallerIcons=icons)


def account_retry(field,key):
    exe=field.qt(key,field.repo/"tests/account-login-recovery.pro","account-login-recovery")
    dest=field.work/"account";env=dict(field.env)
    field.command(key,"requests",[sys.executable,"-B",field.repo/"tests/account-login-recovery.py",exe,dest],env=env,private=True)
    paths=list(dest.glob("*/result.json"));assert len(paths)==1
    result=json.loads(paths[0].read_bytes());assert result["runs"] and all(all(r["checks"].values()) for r in result["runs"])
    shutil.copyfile(paths[0],field.log/(key+"-cases.json"))
    return dict(summary=f"真实 Qt 登录对本机测试服务跑完 {len(result['runs'])} 个场景，逐次核对安全重试和请求号。",cases=[r["case"] for r in result["runs"]],exeSha256=digest(exe))


def update_deferred(field,key):
    # Current updateclient also uses the bridge. Its dependencies are linked from this checkout.
    old_source=field.repo/"tests/desktopdelta-ui-test.cpp"
    fixture=field.work/"desktop-current-check.cpp"
    source=old_source.read_text("utf8")
    line="QEventLoop session;"
    assert source.count(line)==1
    # 1210 delegates startup discovery to its launcher. Exercise the supported manual first offer.
    fixture.write_text(source.replace(line,line+"\n    QTimer::singleShot(30,check,&QPushButton::click);"),encoding="utf8")
    extra=["-after","SOURCES-=desktopdelta-ui-test.cpp","SOURCES+="+str(fixture),"SOURCES+="+str(field.repo/"app/bridgeupdate.cpp"),"LIBS+=-lcrypt32 -lbcrypt"]
    exe=field.qt(key,field.repo/"tests/desktopdelta-ui-test.pro","desktopdelta-ui-test",extra)
    # Keep the user's system clipboard untouched, including on the private Windows desktop.
    field.command(key,"copy-only",[exe,"copy-only"],env=dict(field.env,QT_QPA_PLATFORM="offscreen"),private=True)
    env=dict(field.env,QT_QPA_PLATFORM="windows")
    output=field.command(key,"native",[exe],env=env,private=True)
    done=re.findall(r"^PASS ([\w-]+)\r?$",output.read_text("utf8",errors="replace"),re.M)
    assert {"recheck-delayed","recheck-immediate","later","session-end","accept","peer-swap"}<=set(done), done
    return dict(summary="复制内容与当前完整版本号逐字相同，稍后、延迟再查、立即再查及多窗口路径均完成。",cases=done,exeSha256=digest(exe))


def logging(field,key):
    project=field.work/"analysis-log.pro";repo=field.repo
    project.write_text("QT += core gui widgets\nCONFIG += console c++11\nTEMPLATE = app\nTARGET = analysis-check\n"
        f"INCLUDEPATH += {repo.as_posix()} {repo.as_posix()}/app\nSOURCES += {repo.as_posix()}/tests/analysis-trial-log-test.cpp {repo.as_posix()}/analysishelpers.cpp\n"
        "win32-g++: QMAKE_CXXFLAGS += -finput-charset=UTF-8 -fexec-charset=UTF-8\n",encoding="utf8")
    exe=field.qt(key,project,"analysis-check")
    field.command(key,"privacy",[exe],private=True)
    # Compile only the additional assertion into a D-drive copy of the original crate;
    # the production function remains byte-identical and is called directly, with no registry operations.
    overlay=field.work/"log-crate"
    crate=overlay/"updater"
    shutil.copytree(field.repo/"updater",crate,ignore=shutil.ignore_patterns("target",".git"))
    icon=overlay/"app/assets/caishui.ico";icon.parent.mkdir(parents=True);shutil.copyfile(field.repo/"app/assets/caishui.ico",icon)
    original=field.repo/"updater/src/inventory.rs"
    tested=crate/"src/inventory.rs"
    assert digest(original)==digest(tested)
    with tested.open("ab") as stream:stream.write(b"\n"+Path(__file__).with_name("desktop_syylog.rs").read_bytes())
    binaries=rust_tests(field,key,crate)
    task=field.command(key,"old-logs",[binaries["caishui_updater"],"field_retains_only_legacy_analysis_logs_without_overwriting","--test-threads=1"])
    assert "1 passed" in task.read_text("utf8",errors="replace")
    return dict(summary="分析引擎日志固定事件码、天数/总量清理、1208 syylog 备存、重试不覆盖、1209 不搬移及无关文件保留均实测通过。",source="analysishelpers.cpp",migrationSourceSha256=digest(original),exeSha256=digest(exe))


def rust_tests(field, key, crate=None):
    rust = field.path("cargo")
    mingw = field.path("gxx").parent
    triple = "x86_64-pc-windows-gnu"
    linker = rust.parents[1]/"lib/rustlib"/triple/"bin/self-contained/x86_64-w64-mingw32-gcc.exe"
    crate=(crate or field.repo/"updater").resolve()
    fingerprint=hashlib.sha256()
    inputs=[p for base in ("src","tests") for p in (crate/base).rglob("*") if p.is_file()]
    inputs.extend(p for p in crate.iterdir() if p.is_file())
    for p in sorted(inputs):
        fingerprint.update(p.relative_to(crate).as_posix().encode()+b"\0"+bytes.fromhex(digest(p)))
    for p in (rust,rust.with_name("rustc.exe"),mingw/"gcc.exe",linker,field.repo/"app/assets/caishui.ico"):
        fingerprint.update(p.name.encode()+bytes.fromhex(digest(p)))
    target=Path(field.config.get("work",field.work)).resolve()/"rust-cache"/fingerprint.hexdigest()[:24]
    env=dict(field.env,CARGO_HOME=str(field.path("cargo_home")),CARGO_TARGET_DIR=str(target),
             RUSTUP_HOME=str(field.work/"rustup"),CARGO_NET_OFFLINE="true",
             CARGO_BUILD_JOBS="3", CARGO_TARGET_X86_64_PC_WINDOWS_GNU_LINKER=str(linker),
             CC_x86_64_pc_windows_gnu=str(mingw/"gcc.exe"),AR_x86_64_pc_windows_gnu=str(mingw/"ar.exe"),
             SYY_WINDRES=str(mingw/"windres.exe"), CARGO_ENCODED_RUSTFLAGS="-C\x1fdlltool="+str(mingw/"dlltool.exe"),
             PATH=os.pathsep.join([str(rust.parent),str(mingw),field.env["PATH"]]))
    name=field.command(key,"rust-build",[rust,"test","--no-run","--locked","--offline","--features","local-source",
                           "--lib","--test","update_flow","--message-format=json"],cwd=crate or field.repo/"updater",env=env,timeout=1200)
    candidates={}
    for line in name.read_text("utf8",errors="replace").splitlines():
        if not line.startswith("{"):
            continue
        row=json.loads(line)
        if row.get("executable") and row.get("profile",{}).get("test"):
            candidates[row["target"]["name"]]=Path(row["executable"])
    assert {"caishui_updater","update_flow"}<=set(candidates),sorted(candidates)
    held=field.work/(key+"-native-binaries");held.mkdir()
    snapshots={}
    for name,built in candidates.items():
        exe=held/(name+".exe")
        shutil.copyfile(built,exe)
        if digest(exe)!=digest(built):raise RuntimeError("Compilation output changed while pinning "+name)
        snapshots[name]=exe
    provenance={"sourceAndToolchain":fingerprint.hexdigest(),"binarySha256":{n:digest(p) for n,p in snapshots.items()}}
    (field.log/(key+"-rust-inputs.json")).write_text(json.dumps(provenance,indent=2),encoding="utf8")
    return snapshots


def focus(field,key):
    lib=rust_tests(field,key)["caishui_updater"]
    output=field.command(key,"private-desktop",[lib,"progress_stays_exposed_without_activating_or_repeatedly_raising",
                       "--ignored","--nocapture","--test-threads=1"],private=True)
    text=output.read_text("utf8",errors="replace")
    assert "1 passed" in text and "12%" in text, text[-700:]
    return dict(summary="原生进度窗在后台窗多次上移后仍可见，百分比真实前进，键盘焦点未被进度窗夺取。",testSha256=digest(lib))


def icon_check(path, expected):
    groups=pe_resources(path,14);individual=pe_resources(path,3);actual=[]
    for data in groups.values():
        reserved,kind,n=struct.unpack_from("<HHH",data)
        assert reserved==0 and kind==1
        group={}
        for i in range(n):
            w,h,_,_,_,_,size,index=struct.unpack_from("<BBBBHHIH",data,6+14*i)
            image=individual[index]
            assert size==len(image)
            group[(w or 256,h or 256)]=hashlib.sha256(image).hexdigest()
        actual.append(group)
    assert expected in actual, f"{path.name} embeds icon groups with sizes {[sorted(g) for g in actual]}, expected exact branded images"
    return {"file":path.name,"sha256":digest(path),"pixelSizes":sorted(k[0] for k in expected)}


def brand_images(field):
    ico=(field.repo/"app/assets/caishui.ico").read_bytes()
    assert struct.unpack_from("<HHH",ico)==(0,1,9)
    want={}
    for i in range(9):
        w,h,_,_,_,_,size,off=struct.unpack_from("<BBBBHHII",ico,6+16*i)
        want[(w or 256,h or 256)]=hashlib.sha256(ico[off:off+size]).hexdigest()
    assert set(want)=={(n,n) for n in (16,20,24,32,40,48,64,128,256)}
    return want


def brand(field,key):
    want=brand_images(field)
    checked=[icon_check(field.path(name),want) for name in ("launcher","ui")]
    release=field.config.get("candidate") or field.config.get("control_release")
    if not release:raise MissingFixture("Need a verified control or current release to check the actual full installer icon")
    # Check the actual setup rather than a renamed synthetic uninstaller or product asset.
    setup,_,_,_,_=chain_module().release_files(release)
    checked.append(icon_check(setup,want))
    wrong=dict(want);wrong[(16,16)]="0"*64
    try:icon_check(field.path("launcher"),wrong)
    except AssertionError:pass
    else:raise AssertionError("Altered smallest brand image was accepted")
    return dict(summary="启动器、Qt 业务程序与实际双签完整安装器的 9 个图标逐个与品牌 ICO 字节一致。NSIS 卸载器同样由 desktop-ownership 现场生成核验。",checked=checked)


def pe(field,key):
    programs=[field.path("installer_verifier"),field.path("launcher"),field.path("ui")]
    for role in ("pdf-parser.exe","excel-parser.exe","invoice-processing-pdf-worker.exe"):
        files=list(field.program.rglob(role))
        if len(files)!=1:raise MissingFixture("Need one installed helper: "+role)
        programs.extend(files)
    result=[]
    for p in programs:
        with p.open("rb") as stream:
            stream.seek(60);offset=int.from_bytes(stream.read(4),"little")
            stream.seek(offset);data=stream.read(280)
        assert data[:4]==b"PE\0\0",p.name
        optional=24;flags=struct.unpack_from("<H",data,optional+70)[0]
        directory=optional+{0x10b:96,0x20b:112}[struct.unpack_from("<H",data,optional)[0]]
        reloc,size=struct.unpack_from("<II",data,directory+5*8)
        is_helper=p not in (field.path("launcher"),field.path("ui"))
        assert flags&0x140==0x140 and (not is_helper or (reloc and size)), str(p)+" missing required helper flags/relocations"
        levels=[]
        for raw in pe_resources(p,24).values():
            node=ElementTree.fromstring(raw).find(".//{urn:schemas-microsoft-com:asm.v3}requestedExecutionLevel")
            if node is not None:levels.append(node.attrib)
        assert (not is_helper or levels) and all(v.get("level")=="asInvoker" and v.get("uiAccess","false")=="false" for v in levels), f"{p.name} manifest {levels}"
        result.append(dict(role=p.name,sha256=digest(p),requestedLevel=levels,DYNAMIC_BASE=True,DEP=True,relocations=size,helper=is_helper))
    word = field.program / "runtime/native64/word-export-worker.exe"
    result.append(verify_word_worker(word))
    return dict(summary="Word x64 子进程另验实际 DIR64 重定位、LAA 和版本资源。五个辅助程序均通过 asInvoker、ASLR/DEP 标志与非空重定位表。另列启动器和业务 EXE 的实读标志、权限清单及重定位长度。",artifacts=result,additionalWithoutRelocations=[r["role"] for r in result if not r["relocations"]])


def account_copy(field,key):
    project=field.repo/"tests/account-login-recovery.pro"
    extra=["-after","SOURCES-=account-login-recovery.cpp","SOURCES+="+str(Path(__file__).with_name("desktop_account_copy.cpp"))]
    exe=field.qt(key,project,"account-login-recovery",extra)
    field.command(key,"buttons",[exe],private=True,timeout=35)
    return dict(summary="实际创建“我的”、登录、“账号与客服”，点击联系客服弹窗，逐项检查台数/换机提示与新客服文案。",exeSha256=digest(exe))


def startup(field,key):
    import importlib.util
    modpath=Path(__file__).with_name("desktop_watch.py")
    spec=importlib.util.spec_from_file_location("scm_desktop_watch",modpath)
    watchers=importlib.util.module_from_spec(spec);spec.loader.exec_module(watchers)
    roots=field.config.get("historic_roots",{})
    adapter = chain_module()
    history = adapter.stable_history()
    if set(roots) != set(history):
        raise MissingFixture("Supply the installed roots of every supported stable release")
    marker=field.work/"observer-positive-control.dll"
    control=watchers.Watch(field.work,0x5b);control.start()
    try:
        marker.write_bytes(b"synthetic QA sample");time.sleep(.1)
        with marker.open("ab") as stream:stream.write(b"2")
        time.sleep(.1);marker.unlink()
    finally:control.stop()
    observed=control.report()
    assert not observed["error"] and {1,2,3} <= {op for op,name,n in observed["dllEvents"] if name==marker.name}, "DLL watcher failed positive control"
    (field.log/(key+"-positive.json")).write_text(json.dumps(observed),encoding="utf8")
    rows=[]
    for version,source_path in sorted(roots.items()):
        source=Path(source_path)
        inventory=list((source/"manifests").glob("*.json"))
        if len(inventory)!=1:raise MissingFixture("One exact original manifest is required in "+str(source))
        pins = history[version]
        assert digest(inventory[0]) == pins["manifest_sha256"]
        assert digest(source/"税参谋2.0.exe") == pins["entry_sha256"]
        info = adapter.read_signed(inventory[0])
        assert info["channel"] == "stable" and info["source_commit"] == pins["source"]
        rid=info["release_id"]
        assert re.fullmatch(r"[a-z0-9.-]+",rid) and info["version"]=="2.0.0."+version
        root=field.work/"startup"/version
        (root/"manifests").mkdir(parents=True)
        for path in ("update-config.json","税参谋2.0.exe"):
            shutil.copyfile(source/path,root/path)
        shutil.copyfile(inventory[0],root/"manifests"/inventory[0].name)
        def copy(row):
            name=Path(row["path"])
            if name.is_absolute() or ".." in name.parts or ":" in row["path"]:
                raise ValueError("Unsafe test inventory path")
            src=source/"versions"/rid/name;dest=root/"versions"/rid/name
            if src.is_symlink() or not src.resolve().is_relative_to((source/"versions"/rid).resolve()):
                raise ValueError("Escaping source fixture")
            dest.parent.mkdir(parents=True,exist_ok=True);shutil.copyfile(src,dest)
        with ThreadPoolExecutor(5) as pool:list(pool.map(copy,info["files"]))
        dlls=[row for row in info["files"] if row["path"].lower().endswith(".dll")]
        def hash_dlls():
            return {row["path"]:digest(root/"versions"/rid/row["path"]) for row in dlls}
        expected={row["path"]:row["sha256"] for row in dlls}
        assert adapter.materialized(root, info) == len(info["files"])
        assert hash_dlls()==expected
        for phase,args in [("initial",["init-install",rid]),("healthy",["--launcher-health-check"])]:
            ws={where+"-"+cat:watchers.Watch(loc,mask) for where,loc in
                (("install",root),("profile",Path(field.env["USERPROFILE"])),("temp",Path(field.env["TEMP"])))
                for cat,mask in (("nameSizeWrite",0x5b),("attributes",4))}
            for w in ws.values():w.start()
            try:field.command(key,version+"-"+phase,[root/"税参谋2.0.exe",*args],cwd=root,private=True,env=dict(field.env,QT_QPA_PLATFORM="windows"))
            finally:
                time.sleep(.15)
                for w in ws.values():w.stop()
            stats={n:w.report() for n,w in ws.items()}
            (field.log/f"{key}-{version}-{phase}.json").write_text(json.dumps(stats,ensure_ascii=False),encoding="utf8")
            assert all(not entry["error"] for entry in stats.values()), f"{version} watcher overflow or setup error"
            assert not any(v["dllEvents"] for n,v in stats.items() if n.endswith("nameSizeWrite")), (version,phase)
            assert hash_dlls()==expected
            rows.append(dict(version=version,phase=phase,dllCount=len(dlls),source=info["source_commit"],
                             attributes=sum(len(v["dllEvents"]) for n,v in stats.items() if n.endswith("-attributes"))))
    gui=native_login(field,key,field.work/"startup"/max(history,key=int),watchers)
    return dict(summary="各正式版启动器首次登记与健康复核逐件通过；另以无参数 QA 启动器真实拉起 Qt 登录窗口，正常关闭，零 DLL 内容事件。",observed=rows,gui=gui,scope="QA 测试签名和回环账户地址；不代表在 360 默认防护下安装实测。")


def protocol(field,key):
    contract=field.command(key,"contract",[sys.executable,"-B","-m","unittest","discover","-s",field.repo/"tests","-p","update_continuity_test.py","-v"])
    result=contract.read_text("utf8",errors="replace")
    count=re.search(r"Ran (\d+) tests? in ",result)
    assert count and int(count.group(1))>=19 and "OK" in result, "expected at least 19 discovered compatibility contracts"
    binaries=rust_tests(field,key)
    output=field.command(key,"transactions",[binaries["update_flow"],"--test-threads=1","--nocapture"],private=True,cwd=field.work,timeout=300)
    tx=output.read_text("utf8",errors="replace")
    assert "test stages_without_switching_and_rejects_failed_startup ..." in tx and "test resumes_download_and_keeps_active_on_interruption ..." in tx and "16 passed; 0 failed" in tx, "missing authenticated update or recovery scenarios"
    adapter=chain_module()
    control=field.config.get("control_release")
    if not control or not field.config.get("legacy_readers"):
        raise MissingFixture("缺少用于旧版本读取实测的已签名控制包或冻结的 1209 桥梁读取器。")
    control_row=adapter.readers(field,key,control,"control")
    return dict(summary="当前兼容契约、原生升级状态机和原版读取器的正反例全部通过。",reader=control_row,
                rustTestSha256=digest(binaries["update_flow"]),rustChecks=16,contracts=int(count.group(1)))


def chain_module():
    import importlib.util
    path=Path(__file__).with_name("desktop_chain.py")
    spec=importlib.util.spec_from_file_location("scm_desktop_chain",path)
    module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
    return module


def chain(field,key):
    release=field.config.get("candidate")
    if not release:
        raise MissingFixture("当前提交尚无正式候选安装包，正式版起点的候选实装升级与回滚待验。","awaiting-candidate")
    adapter=chain_module()
    head=subprocess.check_output(["git","rev-parse","HEAD"],cwd=field.repo,text=True).strip()
    assert release["source"]==head, "candidate does not correspond to checkout"
    decoder=adapter.readers(field,key,release,"candidate")
    host=field.config.get("isolated_matrix")
    if not host:raise MissingFixture("候选签名、哈希及 1209 桥梁读取验证已过；缺少独立 Windows 升级/回滚环境适配器。","awaiting-isolated-matrix")
    return dict(summary="所有在用正式版起点都实际升级并由原生启动器读回目标；重验全部签名文件、回退至每个原始版本。",decoder=decoder,routes=adapter.matrix(field,key,release,host))


def native_login(field,key,base,watchers):
    """Recompile only main.o with the existing account-local config and link the current object list."""
    from cryptography.hazmat.primitives.asymmetric.ed25519 import Ed25519PrivateKey
    from cryptography.hazmat.primitives.serialization import Encoding, PublicFormat
    build=field.path("full_build")
    compiler=field.path("make").with_name("g++.exe")
    if not (build/"Makefile.Release").is_file() or not compiler.is_file():raise MissingFixture("Current Qt native object directory and C++ compiler required")
    area=field.work/"qa-entry";area.mkdir()
    (area/"account-endpoint.h").write_bytes(b'static const char CAISHUI_ACCOUNT_ORIGIN[] = "http://127.0.0.1:19481";\n')
    make=(build/"Makefile.Release").read_text("utf8")
    opts={k:re.search(r"^"+k+r"\s*=\s*(.*)$",make,re.M)[1] for k in ["CXXFLAGS","DEFINES","INCPATH","LFLAGS","LIBS"]}
    obj=area/"main-qa.o"
    field.command(key,"compile-login",[compiler,"-I"+str(area),"-DCAISHUI_ACCOUNT_LOCAL_REHEARSAL",
           *opts["CXXFLAGS"].replace("$(DEFINES)",opts["DEFINES"]).split(),*opts["INCPATH"].split(),"-c",field.repo/"app/main.cpp","-o",obj],cwd=build)
    objects=(build/"object_script.caishui-ui-shell.Release").read_text("utf8")
    patched,count=re.subn(r"(?mi)^.*[/\\]main\.o\s*$",lambda m:obj.as_posix(),objects);assert count==1
    objlist=area/"objects.ld";objlist.write_text(patched,"utf8")
    gui=area/"caishui-ui-shell.exe"
    field.command(key,"link-login",[compiler,*opts["LFLAGS"].split(),"-o",gui,objlist,*opts["LIBS"].split()],cwd=build)
    assert b"http://127.0.0.1:19481" in gui.read_bytes()
    root=field.work/"qa-launch";manifest=next((base/"manifests").glob("*.json"))
    m=json.loads(base64.b64decode(json.loads(manifest.read_bytes())["payload"],validate=True))
    origin=m["release_id"];current="qa-launch-field"
    read_version=runpy.run_path(str(field.repo/"scripts/release-version.py"))["release_version"]
    version,_=read_version(field.repo)
    head=subprocess.check_output(["git","rev-parse","HEAD"],cwd=field.repo,text=True).strip()
    m.update(release_id=current,channel="test",version=version,source_commit=head)
    (root/"manifests").mkdir(parents=True);(root/"feed").mkdir()
    for row in m["files"]:
        rel=row["path"];dest=root/"versions"/current/rel;dest.parent.mkdir(exist_ok=True,parents=True)
        if rel=="program/caishui-ui-shell.exe":
            shutil.copyfile(gui,dest);row.update(sha256=digest(dest),size=dest.stat().st_size)
        else:shutil.copyfile(base/"versions"/origin/rel,dest)
    signing=Ed25519PrivateKey.generate();kid="qa-field-ephemeral";body=json.dumps(m,separators=(",",":"),ensure_ascii=False).encode()
    envelope=dict(key_id=kid,payload=base64.b64encode(body).decode(),signature=base64.b64encode(signing.sign(body)).decode())
    (root/"manifests"/(current+".json")).write_text(json.dumps(envelope),encoding="utf8")
    public=base64.b64encode(signing.public_key().public_bytes(Encoding.Raw,PublicFormat.Raw)).decode()
    (root/"update-config.json").write_text(json.dumps(dict(product=m["product"],channel="test",feed="local:feed",public_keys={kid:public})),encoding="utf8")
    launcher=root/"税参谋2.0.exe";shutil.copyfile(field.path("qa_launcher"),launcher)
    field.command(key,"qt-gui-init",[launcher,"init-install",current],cwd=root,private=True,env=dict(field.env,QT_QPA_PLATFORM="windows"))
    env=dict(field.env,QT_QPA_PLATFORM="windows")
    watches={label:watchers.Watch(path,0x5B) for label,path in [("install",root),("temp",Path(env["TEMP"])),("profile",Path(env["USERPROFILE"]))]}
    for w in watches.values():w.start()
    try:out=field.command(key,"qt-real-login",[sys.executable,"-B",Path(__file__).with_name("desktop_gui.py"),root],env=env,private=True,timeout=80)
    finally:
        time.sleep(.15)
        for w in watches.values():w.stop()
    stats={name:w.report() for name,w in watches.items()}
    (field.log/(key+"-qt-io.json")).write_text(json.dumps(stats,ensure_ascii=False),encoding="utf8")
    assert all(not v["error"] and not v["dllEvents"] for v in stats.values())
    answer=json.loads(out.read_text("utf8").splitlines()[-1])
    answer.update(qaLauncher=digest(launcher),qaBusiness=digest(gui),qaAccountEndpoint=True,discovery="local-source no network update offer",subjectToAntivirus=False)
    return answer


def run(ctx):
    """Execute all ten assertions. Each case gets private TEMP/profile directories and fresh evidence."""
    jobs={"desktop-ownership":ownership,"startup-io":startup,"update-protocol":protocol,"update-chain":chain,"update-focus":focus,
          "update-deferred":update_deferred,"account-copy":account_copy,"account-retry":account_retry,
          "install-logging":logging,"brand-icons":brand,"pe-mitigations":pe}
    if not __debug__:
        return {key:dict(status="failed",detail="Python assertions must be enabled",evidence=[]) for key in KEYS}
    def one(item):
        key,check=item
        try:field=Field(ctx)
        except MissingFixture as exc:return key,dict(status="blocked",detail=str(exc),evidence=[])
        return key,field.run_case(key,check)
    with ThreadPoolExecutor(4) as executor:
        return dict(executor.map(one,jobs.items()))
