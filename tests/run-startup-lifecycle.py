"""Compare two native Qt builds against a loopback-only HTTP/1.1 service; source/authority never leave the fixture."""
import argparse, collections, concurrent.futures, gzip, hashlib, json, os, socket, subprocess, threading, time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

def fixture(mode):
    requests=[]
    by_path=collections.Counter()
    body=b'{"schemaVersion":1,"contactText":"fixture contact"}'
    item=dict(key="support-config",version=1,kind="document",state="published",bytes=len(body),sha256=hashlib.sha256(body).hexdigest(),url="/api/v2/content/versions/1")
    class HTTP(BaseHTTPRequestHandler):
        protocol_version="HTTP/1.1"
        def log_message(self,*_): pass
        def respond(self):
            by_path[self.path]+=1
            requests.append(dict(port=self.client_address[1],method=self.command,path=self.path,gzip="gzip" in self.headers.get("Accept-Encoding","").lower()))
            status=200
            if self.path=="/api/v2/content/public":
                if mode=="slow":time.sleep(2)
                if mode=="shared":time.sleep(.65)
                rec=dict(item)
                if mode=="cache" and by_path[self.path]>=3:rec["state"]="unavailable"
                payload=json.dumps(dict(schemaVersion=1,entries=[rec] if mode in ("cache","shared","public-ui") else [])).encode()
                if mode=="public-ui":
                    # 2-4 and 6-8 include the two allowed retries of a transient GET.
                    if by_path[self.path]==5:status=403
                    elif by_path[self.path]>=2:status=503
                if mode=="cache" and by_path[self.path]>=4:status=503
            elif self.path=="/api/v2/content/versions/1":payload=body
            elif self.path=="/api/v2/content/retry":
                status=503 if by_path[self.path]<3 else 200
                payload=b'x'*4096
            elif self.path=="/api/v2/content/deny":status=403;payload=b'{}'
            elif self.path=="/api/v2/login":status=503;payload=b'{}'
            else:payload=b'x'*4096
            if self.command=="POST":self.rfile.read(int(self.headers.get("Content-Length",0)))
            encoded=mode=="wire" and "gzip" in self.headers.get("Accept-Encoding","").lower()
            if encoded:payload=gzip.compress(payload)
            self.send_response(status)
            if encoded:self.send_header("Content-Encoding","gzip")
            self.send_header("Content-Length",str(len(payload)));self.end_headers()
            try:self.wfile.write(payload)
            except OSError:pass
        do_GET=do_POST=respond
    class Server(ThreadingHTTPServer):
        daemon_threads=True
        def handle_error(self,*args):pass
    server=Server(("127.0.0.1",0),HTTP);thread=threading.Thread(target=server.serve_forever,daemon=True);thread.start()
    return server,requests,by_path

def run(exe,mode,url,profile):
    profile.mkdir(parents=True,exist_ok=True)
    tick=time.perf_counter()
    q=subprocess.run([str(exe),mode,url,str(profile)],cwd=exe.parent,timeout=45,env=dict(os.environ,SCM_STARTUP_QA_TRACE=str(profile/"driver.trace")),stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=subprocess.CREATE_NO_WINDOW)
    if q.returncode:raise RuntimeError((exe.parent.name,mode,q.returncode,q.stdout[-400:],q.stderr[-650:]))
    row=json.loads(q.stdout)
    assert row["passed"]
    row["exitMs"]=round((time.perf_counter()-tick)*1000)
    return row

def main():
    p=argparse.ArgumentParser();p.add_argument("before",type=Path);p.add_argument("after",type=Path);p.add_argument("output",type=Path)
    args=p.parse_args();root=args.output.resolve();root.mkdir(parents=True,exist_ok=False)
    os.environ.setdefault("QT_QPA_PLATFORM","offscreen")
    os.environ["QT_LOGGING_RULES"]="*.debug=false"
    result={"qtPlatform":os.environ["QT_QPA_PLATFORM"],"before":str(args.before.resolve()),"after":str(args.after.resolve()),"windows":{}}
    for label,exe in (("1210",args.before.resolve()),("1211",args.after.resolve())):
        generation={}
        for mode in ("normal","slow","offline","modules"):
            server,calls,counts=fixture(mode)
            origin=f"http://127.0.0.1:{server.server_port}"
            if mode=="offline":server.shutdown();server.server_close()
            try:
                generation[mode]=[run(exe,"modules" if mode=="modules" else "login",origin,root/label/mode/str(i)) for i in range(3)]
            finally:
                if mode!="offline":server.shutdown();server.server_close()
        result["windows"][label]=generation
        (root/"partial.json").write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding="utf8")
    for mode in ("wire","cache","shared","denied-module","public-ui"):
        server,calls,counts=fixture(mode);origin=f"http://127.0.0.1:{server.server_port}"
        try:
            if mode=="shared":
                with concurrent.futures.ThreadPoolExecutor(2) as pool:
                    rows=list(pool.map(lambda _:run(args.after.resolve(),"public-fetch",origin,root/mode),range(2)))
                assert counts["/api/v2/content/public"]==1 and counts["/api/v2/content/versions/1"]==1,counts
            else:rows=run(args.after.resolve(),mode,origin,root/mode)
            if mode=="wire":
                assert len(calls)==7 and len({r["port"] for r in calls})==1 and all(r["gzip"] for r in calls),calls
                assert calls[-1]["method"]=="POST" and counts["/api/v2/login"]==1
            if mode=="cache":assert counts["/api/v2/content/versions/1"]==1
            result[mode]=dict(calls=calls,checked=rows)
        finally:server.shutdown();server.server_close()
    result["passed"]=True
    (root/"startup-results.json").write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding="utf8")
if __name__=="__main__":main()
