"""Isolated headless renderer test for a generated, synthetic local artifact.

Never attaches to a user's browser/profile. All remote loads are prohibited by
the test document CSP; this probes existing section scripts and charts only.
Screenshots are opt-in and limited to the two approved report viewports.
"""
import argparse
import hashlib
import html
import json
import re
import subprocess
from html.parser import HTMLParser
from pathlib import Path

HOOK = """<script>window.__reportQaErrors=[];window.addEventListener('error',function(e){window.__reportQaErrors.push(e.message||'Resource '+(e.target.tagName||''));},true);window.addEventListener('unhandledrejection',function(e){window.__reportQaErrors.push(String(e.reason));});window.addEventListener('securitypolicyviolation',function(e){window.__reportQaErrors.push('Blocked remote dependency: '+e.violatedDirective);});</script>"""
PROBE = """<script>(function(){function check(){var result={viewport:[innerWidth,innerHeight],sections:[],errors:[]};document.querySelectorAll('section.chapter').forEach(function(section){var frame=section.querySelector('iframe'),item={id:section.dataset.reportKey,status:section.dataset.status};if(frame){try{var doc=frame.contentDocument,w=frame.contentWindow;item.textLength=doc.body.innerText.length;item.height=frame.clientHeight;item.contentHeight=doc.documentElement.scrollHeight;item.canvases=doc.querySelectorAll('canvas').length;item.echarts=[].map.call(doc.querySelectorAll('[_echarts_instance_]'),function(node){var chart=w.echarts.getInstanceByDom(node);return {width:chart.getWidth(),height:chart.getHeight(),series:chart.getOption().series.map(function(series){return {type:series.type,count:(series.data||[]).length};})};});item.chartjs=w.Chart&&w.Chart.instances?Object.keys(w.Chart.instances).map(function(key){var chart=w.Chart.instances[key];return {width:chart.width,height:chart.height,datasets:chart.data.datasets.length};}):[];item.errors=w.__reportQaErrors||[];}catch(e){item.errors=[String(e)];}}result.sections.push(item);});result.errors=window.__reportQaErrors||[];var existing=document.getElementById('integrated-report-qa');if(existing)existing.remove();var output=document.createElement('script');output.id='integrated-report-qa';output.type='application/json';output.textContent=JSON.stringify(result);document.body.appendChild(output);}window.addEventListener('load',function(){setTimeout(check,1500);setTimeout(check,5000);});setTimeout(check,7000);})();</script>"""
POLICY = "default-src 'none'; script-src 'unsafe-inline' 'unsafe-eval' data:; style-src 'unsafe-inline' data:; img-src data:; font-src data:; frame-src 'self' data: blob:; connect-src 'none'; object-src 'none'; base-uri 'none'"


class ResultParser(HTMLParser):
    def __init__(self):
        super().__init__()
        self.active = False
        self.payload = ""
    def handle_starttag(self, tag, attrs):
        if tag == "script" and dict(attrs).get("id") == "integrated-report-qa":
            self.active = True
    def handle_endtag(self, tag):
        if tag == "script":
            self.active = False
    def handle_data(self, text):
        if self.active:
            self.payload += text


def instrument(source):
    def child(match):
        document = html.unescape(match[1])
        head = re.search(r"<head\b[^>]*>", document, re.I)
        if not head:
            head = re.search(r"<html\b[^>]*>", document, re.I)
        assert head, "Missing child document element"
        document = document[:head.end()] + HOOK + document[head.end():]
        return 'srcdoc="' + html.escape(document, quote=True) + '"'
    source = re.sub(r'srcdoc="([^"]*)"', child, source)
    source = source.replace("<head>", "<head><meta http-equiv='Content-Security-Policy' content=\"" + POLICY + "\">" + HOOK, 1)
    position = source.rfind("</body>")
    assert position >= 0
    return source[:position] + PROBE + source[position:]


def main():
    cli = argparse.ArgumentParser()
    cli.add_argument("--browser", required=True)
    cli.add_argument("--report", type=Path, required=True)
    cli.add_argument("--output", type=Path, required=True)
    cli.add_argument("--capture", action="store_true")
    args = cli.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    report = args.report.resolve()
    test_document = args.output / "offline-qa.html"
    test_document.write_text(instrument(report.read_text(encoding="utf-8")), encoding="utf-8")
    evidence = {"sourceReport":str(report),"sourceSha256":hashlib.sha256(report.read_bytes()).hexdigest(),
                "networkPolicy":POLICY,"networkIsolation":"Remote document loads denied by CSP; all host names resolve to NOTFOUND in the isolated test browser; host network settings unchanged",
                "instrumentation":"Only error listeners and DOM/chart inspection; original chapter data/scripts unchanged", "views":[]}
    for width in (1280, 840):
        profile = args.output / f"profile-{width}"
        command = [args.browser, "--headless", "--no-first-run", "--disable-background-networking",
                   "--host-resolver-rules=MAP * ~NOTFOUND",
                   "--no-default-browser-check", f"--user-data-dir={profile.resolve()}",
                   f"--window-size={width},900", "--virtual-time-budget=10000", "--dump-dom", str(test_document.resolve().as_uri())]
        with (args.output / f"dom-{width}.html").open("wb") as dom, (args.output / f"browser-{width}.log").open("wb") as log:
            process = subprocess.run(command, stdout=dom, stderr=log, timeout=90,
                                     creationflags=getattr(subprocess,"CREATE_NO_WINDOW",0))
        assert process.returncode == 0, f"Browser exit {process.returncode}"
        parser = ResultParser()
        parser.feed((args.output / f"dom-{width}.html").read_text(encoding="utf-8"))
        assert parser.payload, "Browser did not execute the report QA probe"
        result = json.loads(parser.payload)
        evidence["views"].append(result)
        (args.output / "result.json").write_text(json.dumps(evidence, ensure_ascii=False, indent=2), encoding="utf-8")
        assert len(result["sections"]) == 6 and not result["errors"], result
        for section in result["sections"]:
            assert section["status"] == "ready" and section["textLength"] > 100, section
            assert not section["errors"], section
            assert section["height"] >= section["contentHeight"] - 2, section
            # The original closure chapter is textual/table based. Require the
            # chart-bearing original reports to create their chart instances.
            if section["id"] in ("financial", "tax", "invoices", "equity"):
                assert section["echarts"] or section["chartjs"], section
                assert all(chart["width"] > 0 and chart["height"] > 0 for chart in section["echarts"] + section["chartjs"]), section
        if args.capture:
            # Capture the actual uninstrumented report after functional checks.
            screenshot = args.output / f"report-{width}.png"
            capture = [arg for arg in command if arg not in ("--dump-dom", str(test_document.resolve().as_uri()))]
            capture += [f"--screenshot={screenshot.resolve()}", report.as_uri()]
            with (args.output / f"capture-{width}.log").open("wb") as log:
                process = subprocess.run(capture, stdout=log, stderr=log, timeout=90,
                                         creationflags=getattr(subprocess,"CREATE_NO_WINDOW",0))
            assert process.returncode == 0 and screenshot.is_file()
    print(json.dumps({"passed":True,"sections":6,"viewports":[view["viewport"] for view in evidence["views"]],"screenshots":2 if args.capture else 0}))


if __name__ == "__main__":
    main()
