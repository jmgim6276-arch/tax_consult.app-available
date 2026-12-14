"""Native report, DPI, footer and GIF release gates. Only synthetic inputs are used."""
from __future__ import annotations

from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import hashlib
import importlib.util
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import traceback

KEYS = ("dpi-actions", "footer-type", "social-dialog", "gif-playback",
        "gif-hotspots", "gif-originals", "report-motion")


def sha(path):
    with path.open("rb") as file:
        return hashlib.file_digest(file, "sha256").hexdigest()


def save(path, data):
    path.write_text(json.dumps(data, ensure_ascii=False, indent=2), encoding="utf-8")
    return path


class Native:
    def __init__(self, ctx):
        if not __debug__:
            raise ValueError("Run the release gate with assertions enabled")
        self.repo = Path(ctx.repo).resolve()
        self.out = Path(ctx.out).resolve()
        opt = ctx.config.get("visual", {})
        self.options = opt
        self.qt, self.mingw, self.build, self.program = [
            Path(opt[k]).resolve() for k in ("qt", "mingw", "product_build", "program")]
        writable = Path(opt.get("work", self.out / "visual-work")).resolve()
        if not self.out.drive.upper() == writable.drive.upper() == "D:":
            raise ValueError("Visual evidence and build root must both be on D:")
        self.evidence = Path(tempfile.mkdtemp(prefix="visual-", dir=self.out))
        writable.mkdir(parents=True, exist_ok=True)
        self.work = Path(tempfile.mkdtemp(prefix="v-", dir=writable))
        self.bin = self.work / "program"
        self.cc = self.mingw / "bin/g++.exe"
        self.env = os.environ.copy()
        self.env.update(PATH=os.pathsep.join(map(str, [self.qt/"bin", self.mingw/"bin"]))+os.pathsep+self.env["PATH"],
                        QT_PLUGIN_PATH=str(self.qt/"plugins"), QT_QPA_PLATFORM="windows",
                        QT_AUTO_SCREEN_SCALE_FACTOR="0", PYTHONDONTWRITEBYTECODE="1")
        for name in ("TEMP","TMP","USERPROFILE","LOCALAPPDATA","APPDATA","QT_SHADER_CACHE_PATH"):
            path = self.work / "process" / name
            path.mkdir(parents=True)
            self.env[name] = str(path)
        self.env.update(HOMEDRIVE="D:", HOMEPATH=self.env["USERPROFILE"][2:])
        self.env.pop("QT_SCALE_FACTOR", None)
        self.env.pop("QT_SCREEN_SCALE_FACTORS", None)
        make = (self.build / "Makefile.Release").read_text(encoding="utf-8")
        self.flags = {key:re.search("^"+key+r"\s*=\s*(.*)$", make,re.M)[1].split()
                      for key in ("DEFINES","CXXFLAGS","INCPATH","LIBS")}
        stage = self.program / "caishui-ui-shell.exe"
        if sha(stage) != sha(self.build / "release/caishui-ui-shell.exe"):
            raise ValueError("Staged program differs from product build")
        self.bin.mkdir()
        self.env.update(SYY_LIBRARY_PATH=str(self.program / "library"),
                        SYY_SOCIAL_CONTRIBUTION_DATA=str(self.program / "social-contribution/regions.json"))
        for name in ("assets","tax-burden-help","minimum-wage","social-contribution","pension-data","deduction-items"):
            src = self.program / name
            if src.is_dir():
                shutil.copytree(src,self.bin / name)
        src = self.repo/'tests/visual-private-desktop.cpp'
        self.desktop = self.work / "desktop.exe"
        self.command([self.cc,"-std=gnu++11","-municode",src,"-luser32","-o",self.desktop],
                     self.evidence/"build-desktop.log")
        self.metadata = save(self.evidence/"identity.json", {
            "source":subprocess.check_output(["git","-C",self.repo,"rev-parse","HEAD"],text=True).strip(),
            "businessSha256":sha(stage),"build":str(self.build),"program":str(self.program),
            "work":str(self.work),"testScope":"Freshly linked original business objects, controlled native Windows desktop."})

    def command(self, cmd, log, env=None, timeout=350):
        with log.open("wb") as stream:
            subprocess.run(list(map(str,cmd)),env=env or self.env,stdout=stream,stderr=subprocess.STDOUT,
                           cwd=self.work,timeout=timeout,check=True,creationflags=subprocess.CREATE_NO_WINDOW)

    def argument(self, text):
        if text.startswith(("-I","-L")) and not Path(text[2:]).is_absolute():
            return text[:2]+str((self.build/text[2:]).resolve())
        if text.endswith((".o",".a")) and not Path(text).is_absolute():
            return str((self.build/text).resolve())
        return text

    def compile(self, stem):
        src=self.repo/"tests"/(stem+".cpp")
        cpp_directory=self.work/stem
        cpp_directory.mkdir()
        if '#include "'+stem+'.moc"' in src.read_text(encoding="utf-8-sig"):
            self.command([self.qt/"bin/moc.exe","-I"+str(self.repo/"app"),src,"-o",cpp_directory/(stem+".moc")],
                         self.evidence/(stem+"-moc.log"))
        opts=[x for x in self.flags["CXXFLAGS"] if x!="$(DEFINES)"]
        obj=cpp_directory/(stem+".o")
        self.command([self.cc,*opts,*self.flags["DEFINES"],"-I"+str(self.qt/"include/QtTest"),"-I"+str(cpp_directory),
                      *map(self.argument,self.flags["INCPATH"]),"-c",src,"-o",obj],self.evidence/(stem+"-compile.log"))
        originals=(self.build/"object_script.caishui-ui-shell.Release").read_text().splitlines()
        objects=[(self.build/line.strip()).resolve() for line in originals if line.strip().endswith(".o")]
        if len([p for p in objects if p.name=="main.o"])!=1:
            raise ValueError("Expected one application entry point")
        link=cpp_directory/"objects.lst"
        link.write_text("INPUT(\n"+"\n".join('"'+(obj if p.name=="main.o" else p).as_posix()+'"' for p in objects)+"\n)")
        exe=self.bin/(stem+".exe")
        self.command([self.cc,"-Wl,--large-address-aware","-mthreads","-Wl,-subsystem,console","-o",exe,
                      link,*map(self.argument,self.flags["LIBS"]),"-lQt5Test","-lpsapi"],self.evidence/(stem+"-link.log"))
        return exe

    def case(self, label, exe, args=(), scale=None, variables=None, timeout=350):
        out=self.evidence/label
        out.mkdir()
        env=dict(self.env)
        if scale is not None:
            env["QT_SCALE_FACTOR"]=str(scale)
        env.update(VISUAL_EVIDENCE=str(out),SYY_CAPTURE_DIR=str(out),SYY_SOCIAL_CAPTURE_DIR=str(out),
                   VISUAL_FOOTER_INVENTORY=str(self.repo/"tests/fixtures/footer-link-inventory.json"))
        env.update(variables or {})
        self.command([self.desktop,exe,*[str(out) if arg=="{out}" else arg for arg in args]],
                     out/"qt.log",env,timeout)
        return out

    def result(self, status, detail, paths):
        return {"status":status,"detail":detail,"evidence":[p.relative_to(self.out).as_posix()
                for p in dict.fromkeys([self.metadata,*paths]) if p.is_file()]}


def run(ctx):
    """Return seven independently evidenced results; no user profile changes are needed."""
    try:
        n=Native(ctx)
    except Exception as error:
        return {k:{"status":"blocked","detail":f"Native visual environment: {error}","evidence":[]} for k in KEYS}
    suites=["smart-tax-action-visibility","financial-review-visual-test","gif-playback-test","social-actual-bases-test","visual-history",
            "adaptive-window-tooltip","remark-layout","source-hover-test"]
    results={}
    def observe(key, fn):
        try:
            detail, paths=fn()
            results[key]=n.result("passed",detail,paths)
        except Exception as error:
            logs=[n.evidence/(key+"-error.txt")]
            logs[0].write_text(traceback.format_exc(),encoding="utf8")
            results[key]=n.result("failed",str(error),logs+sorted(n.evidence.rglob("*.log")))
    with ThreadPoolExecutor(max_workers=2) as pool:
        builds={stem:pool.submit(n.compile,stem) for stem in suites}
        def dpi():
            exe=builds[suites[0]].result()
            window_test=builds["adaptive-window-tooltip"].result()
            paths=[]; nums=[]; failures=[]; cases={}
            for dpi in (96,120,144,288):
                try:
                    out=n.case(f"window-{dpi}",window_test,[str(dpi),"{out}"])
                    receipt=out/"policy.json"
                    window=json.loads(receipt.read_bytes())
                    assert window["passed"] and window["dpi"]==dpi
                    for name in ("standard","scoped","inline","clicked","rich","maximized","monitorNotification","restored","fullscreen"):
                        assert window[name]["passed"],name
                    paths.extend([receipt,*sorted(out.glob("*.png"))])
                except Exception as error: failures.append(f"window-{dpi}: {error}")
                for large in ((False,True) if dpi in (144,288) else (False,)):
                    label=f"dpi-{dpi}-"+("4k" if large else "host")
                    args=[str(dpi),"{out}"]+(["--4k-workarea"] if large else [])
                    try:
                        p=n.case(label,exe,args)/"action-visibility.json";r=json.loads(p.read_bytes())
                        rows=r["observations"]; pages={i["scenario"] for i in rows}; states={i["state"] for i in rows}
                        assert r["passed"] and len(pages)>=11 and {"initial","narrow","short","maximized","restored"}<=states,(pages,states)
                        assert all(i["passed"] and (not i.get("enabled", True) or i["clickCount"]>0) for i in rows)
                        assert all(i["glyphPixels"]==i["referenceGlyphPixels"]>0 for i in rows)
                        assert len(r["actionFonts"])>=300 and all(f["glyphs"]>0 for f in r["actionFonts"])
                        assert r["vatResize"] and all(i["first"]["passed"] and i["next"]["passed"] and i["settled"]["passed"] for i in r["vatResize"])
                        cases[label.removeprefix("dpi-")]=r
                        paths.append(p);nums.append(len(rows))
                    except Exception as error: failures.append(f"{label}: {error}")
            if failures:raise ValueError(" | ".join(failures))
            spec=importlib.util.spec_from_file_location("visual_action_gate",n.repo/"packaging/managed_release.py")
            gate=importlib.util.module_from_spec(spec);spec.loader.exec_module(gate)
            # Custom-drawn equity buttons use their rendered title pixels. Their
            # unused widget font can differ from the painted font by design.
            gate.ACTION_GATE_CASES=(*gate.ACTION_GATE_CASES,"120-host")
            gate.check_action_readability(cases)
            return f"{sum(nums)} native observations in {len(nums)} work areas, four effective DPI scales; click, glyph, native maximize, restore, fullscreen and tooltip checks.",paths
        def gif():
            exe=builds[suites[2]].result();p=n.case("gif-native",exe,timeout=900)
            log=(p/"qt.log").read_text(encoding="utf-8",errors="replace")
            items=re.findall(r"PASS\s+: GifPlaybackTest::catalog\(([^)]+)\)",log)
            assert len(set(items))==119 and "GifPlaybackTest::specialisedDialogs()" in log
            source=json.loads((n.program/"assets/original-help/catalog.json").read_bytes())
            assert sum(i.get("frames",0)>1 for i in source if i["id"] in items)==115
            return "115 multi-frame and four single-frame entries verified with native decoding, hold, reopen and available replay buttons; seven specialised dialogs.",[p/"qt.log"]
        def originals():
            catalog=json.loads((n.program/"assets/original-help/catalog.json").read_bytes());out={}
            source=json.loads((n.repo/"app/assets/original-help/catalog.json").read_bytes())
            retired={"cwtj","lrje","bfbgreen","bfbyellow","bfbblue","report","dccwtj","dcswtj","return"}
            def teaching(rows):
                return {i["id"]:i for i in rows if i.get("frames") and not i.get("omitted") and i["id"] not in retired}
            expected,packaged=teaching(source),teaching(catalog)
            assert len(expected)==119 and set(expected)==set(packaged)
            checked={}
            for key,item in expected.items():
                alias=item.get("resource",":/original-help/"+key+".gif").removeprefix(":/")
                path=n.program/"assets"/alias
                assert sha(path)==item["sha256"]==packaged[key]["sha256"],key
                assert item["frames"]==packaged[key]["frames"],key
                checked[key]={"path":alias,"sha256":item["sha256"],"frameCount":item["frames"]}
            for id,count in (("company-car-notes",67),("xgmzzssl-reference",61)):
                item=next(i for i in catalog if i["id"]==id); alias=item.get("resource",":/original-help/"+id+".gif").removeprefix(":/")
                path=n.program/"assets"/alias
                data=path.read_bytes()
                from PIL import Image
                with Image.open(path) as im:
                    assert im.format=="GIF" and im.n_frames==count==item["frames"] and sha(path)==item["sha256"]
                    for frame in range(count):im.seek(frame);im.load()
                out[id]={"frameCount":count,"sha256":sha(path),"packagedBytes":len(data)}
            p=save(n.evidence/"gif-originals.json",{"allTeachingEntries":checked,"restoredOriginals":out})
            return "119 packaged tutorial identities checked against source; the 67-frame vehicle and 61-frame tax originals decoded through the final frame.",[p]
        def footer():
            exe=builds[suites[4]].result();raw=[]
            for width,height in ((1024,700),(1248,828)):
                label=f"footer-{width}";p=n.case(label,exe,["footer"],1.25,
                                      {"VISUAL_WIDTH":str(width),"VISUAL_HEIGHT":str(height)})
                rows=json.loads((p/"footers.json").read_bytes()); assert len(rows)==217 and all(r["passed"] for r in rows)
                raw.append(p/"footers.json")
            for d in (1,1.5,3):
                p=n.case("footer-scale-"+str(d),exe,["footerReadability"],d,{"QT_QPA_PLATFORM":"offscreen"})
                raw.append(p/"footer-scale.json")
            # Include actual dependency-bound annotations. A bounding check
            # for a full-size widget alone misses clipped labels and dark tips.
            binding=n.case("hover-bindings",builds["source-hover-test"].result())
            raw.append(binding/"qt.log")
            total=0
            for dpi in (96,120,144,288):
                capture=n.case("notes-"+str(dpi),builds["remark-layout"].result(),[str(dpi),"{out}"])
                record=capture/"geometry.json"
                measured=json.loads(record.read_bytes())
                assert measured["passed"] and measured["dpi"]==dpi and measured["longNotes"]==3
                assert measured["hintScenarios"]>=48 and measured["count"]==len(measured["cases"])
                assert {r["width"] for r in measured["cases"]}=={560,840,1290}
                assert all(not r["covered"] and r["gap"]>=0 for r in measured["cases"])
                total+=measured["count"]
                raw.extend([record,*sorted(capture.glob("*.png"))])
            return f"41 pages and 217 footer elements per width; fonts, reading zoom and disabled states; {total} remark positions and scrollable full-text notes at four DPI settings.",raw
        def hot():
            exe=builds[suites[4]].result()
            p=n.case("hotspots",exe,["documentHotspots"],1.25)
            rows=json.loads((p/"document-hotspots.json").read_bytes());assert len(rows)==22
            return "22 tutorial document hotspots clicked at their real positions; each exported copy equals the source bytes.",[p/"document-hotspots.json",p/"qt.log"]
        def social():
            exe=builds[suites[3]].result();logs=[]
            for d in (1,1.25,1.5,3):
                p=n.case("social-"+str(d),exe,["totalLabelsRemainVisible","dialogRoundTripAndCancellation"],d)
                log=(p/"qt.log").read_text(encoding="utf8",errors="replace")
                assert "4 passed, 0 failed, 0 skipped" in log
                logs.extend([p/"qt.log",*p.glob("*.png")])
            small=n.case("social-792x562",builds[suites[4]].result(),["socialFirstOpen"],1.25)
            logs.extend([small/"qt.log",small/"social-small.json",small/"first-open.png"])
            return "Four effective scales; actual 792x562 first-open, scroll, bidirectional keyboard access, total labels and mouse targets verified.",logs
        def motion():
            exe=builds[suites[1]].result()
            artwork=n.evidence/"1208-artwork.log"
            n.command([sys.executable,"-B",n.repo/"scripts/build_financial_motion_art.py","--check"],artwork)
            logs=[artwork]
            for d in (1,1.25,1.5,3):
                p=n.case("report-"+str(d),exe,scale=d)
                log=(p/"qt.log").read_text(encoding="utf8",errors="replace")
                assert "4 passed, 0 failed, 0 skipped" in log and f"device scale {d:.2f}" in log
                logs.extend([p/"qt.log",p/"dashboard-phase-0.png",p/"dashboard-phase-230.png",p/"dashboard-phase-460.png"])
            return "1208 artwork: 8 financial cards, 4 actions, 11 sampled phases at four DPI scales; text pixels, ring clearance and final amounts verified.",logs
        with ThreadPoolExecutor(max_workers=3) as tasks:
            futures=[tasks.submit(observe,k,fn) for k,fn in zip(KEYS,(dpi,footer,social,gif,hot,originals,motion))]
            for task in futures:task.result()
    save(n.evidence/"visual-results.json",results)
    return results
