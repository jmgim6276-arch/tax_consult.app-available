"""Run the real Qt login button and WinHTTP against loopback only. Requires cryptography for TLS."""
import argparse
import concurrent.futures
import datetime
import hashlib
import ipaddress
import json
import os
from pathlib import Path
import re
import socket
import ssl
import subprocess
import threading
import time
import uuid
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

from cryptography import x509
from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric import rsa
from cryptography.x509.oid import NameOID

SENSITIVE = ("13900000000", "only-local-fixture-password", "a"*48, "b"*48, "synthetic-account",
             "8cbcb941-7fa4-4360-8612-e383c8e43992", "z"*48)
TOKEN = {"status":"active", "can_use":True, "access_token":SENSITIVE[2], "refresh_token":SENSITIVE[3],
         "token_type":"Bearer", "device_id":"0161f143-a4b3-4b1f-8652-88328dcb4248", "expires_in":600}
GRANT = {"account_id":SENSITIVE[4],"username":SENSITIVE[0],"device_limit":2,"devices":[],
         "server_time":"2026-12-01T00:00:00Z","status":"active","can_start_work":True,
         "entitlement":{"starts_at":None,"expires_at":None,"modules":["smart-tax"]}}
CASES = {
    "success":("已登录",True,[200,200]), "wrong":("手机号或密码不正确",False,[401]),
    "denied":("设备已达上限，请联系客服。",False,[403]),
    "device_limit":("设备已达上限，请联系客服。",False,[409]),
    "reset_change_password":("客服",False,[202]), "reset_no_service":("客服",False,[405,404]),
    "reset_direct":("新密码",False,[200]), "reset_decline":("客服",False,[202]),
    "reset_change":("客服",False,[202]), "reset_pending":("客服",False,[202,202]),
    "reset_bad_expiry":("确认",False,[202,202]), "reset_drop":("确认",False,[0]),
    "reset_malformed":("确认",False,[200]), "reset_redirect":("确认",False,[307]),
    "reset_mismatch":("确认",False,[202]), "reset_timeout":("确认",False,[0]),
    "reset_unavailable":("客服",False,[404,202]), "reset_busy":("稍后",False,[503]),
    "reset_throttled":("频繁",False,[429]), "limit":("等待 2 秒",False,[429]),
    "bad_gateway":("暂时繁忙",False,[502]), "unavailable":("暂时繁忙",False,[503]),
    "drop_post":("账号服务",False,[0]), "timeout_post":("超时",False,[0]),
    "timeout_body":("超时",False,[200]), "untrusted":("安全连接",False,[]),
    "unauthorized_get":("登录已失效",False,[200,401]), "session_denied":("未获准",False,[200,403]),
    "proxy":("网络代理",False,[407]), "malformed":("无法识别",False,[200]),
    "recover_auto":("已登录",True,[200,503,200]), "recover":("重试验证",True,[200,503,502,502,200]),
    "get_429":("重试验证",True,[200,429,200]), "refresh_drop":("续期凭证已使用",False,[200,200,0]),
    "recover_refresh":("重试验证",True,[200,200,200,503,503,503,200]),
    "slow_session":("重试验证",False,[200,0,0,0]), "session_body_cut":("重试验证",False,[200,200,200,200])}

class Server(ThreadingHTTPServer):
    daemon_threads=True
    def handle_error(self, request, address):
        pass

def local_tls(directory):
    key=rsa.generate_private_key(public_exponent=65537,key_size=2048)
    name=x509.Name([x509.NameAttribute(NameOID.COMMON_NAME,"local QA fixture")])
    now=datetime.datetime.now(datetime.timezone.utc)
    cert=(x509.CertificateBuilder().subject_name(name).issuer_name(name).public_key(key.public_key())
          .serial_number(x509.random_serial_number()).not_valid_before(now-datetime.timedelta(minutes=1))
          .not_valid_after(now+datetime.timedelta(days=1)).add_extension(
              x509.SubjectAlternativeName([x509.IPAddress(ipaddress.ip_address("127.0.0.1"))]),critical=False)
          .sign(key,hashes.SHA256()))
    keyfile=directory/"ephemeral.key"
    certfile=directory/"public.crt"
    try:
        keyfile.write_bytes(key.private_bytes(serialization.Encoding.PEM,serialization.PrivateFormat.PKCS8,serialization.NoEncryption()))
        certfile.write_bytes(cert.public_bytes(serialization.Encoding.PEM))
        context=ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
        context.load_cert_chain(str(certfile),str(keyfile))
        return context
    finally:
        keyfile.unlink(missing_ok=True)

def trial(case,root,exe,tls):
    profile=root/case
    profile.mkdir()
    events=[]
    class Handler(BaseHTTPRequestHandler):
        def log_message(self,*args):
            pass
        def do_POST(self):
            payload=self.rfile.read(int(self.headers.get("Content-Length","0")))
            if case.startswith("reset_"):
                expected={"phone":SENSITIVE[0],"password":SENSITIVE[1]}
                if not events:
                    assert self.path=="/api/v2/password-reset/device"
                    expected.update(installation_id=SENSITIVE[5],device_secret=SENSITIVE[6])
                else:
                    assert self.path=="/api/v2/password-reset/request"
                assert not self.headers.get("Authorization") and json.loads(payload)==expected
            self.respond()
        def do_GET(self):
            self.respond()
        def respond(self):
            op=self.path.rsplit("/",1)[-1]
            index=sum(e["op"]==op for e in events)
            event={"id":self.headers.get("X-Request-ID"),"op":op,"status":0}
            events.append(event)
            status,body=200,(TOKEN if op in ("login","refresh") else GRANT)
            if case in ("reset_drop","drop_post") or (case=="refresh_drop" and op=="refresh"):
                self.close_connection=True
                return
            if case in ("reset_timeout","timeout_post") or (case=="slow_session" and op=="session"):
                time.sleep(23)
                return
            if case=="wrong": status,body=401,{"code":"invalid_credentials"}
            elif case=="device_limit": status,body=409,{"code":"device_limit_reached"}
            elif case=="reset_direct": status,body=200,{"status":"reset"}
            elif case=="reset_no_service": status,body=(405 if op=="device" else 404),b""
            elif case.startswith("reset_") and op=="request":
                status,body=202,{"status":"pending","expires_in":0 if case=="reset_bad_expiry" else 86400}
            elif case in ("reset_pending","reset_bad_expiry","reset_decline","reset_change","reset_change_password"):
                status,body=202,{"status":"review_required"}
            elif case=="reset_malformed": status,body=200,{"status":"pending"}
            elif case=="reset_mismatch": status,body=202,{"status":"reset"}
            elif case=="reset_redirect": status,body=307,b""
            elif case=="reset_unavailable": status,body=404,b""
            elif case=="reset_busy": status,body=503,{"code":"retry_later"}
            elif case=="reset_throttled": status,body=429,{"code":"rate_limited"}
            elif case=="denied": status,body=403,{"code":"device_limit_reached"}
            elif case=="proxy": status,body=407,b"proxy"
            elif case=="malformed": body=b"invalid"
            elif case=="limit" or (case=="get_429" and op=="session" and index==0): status,body=429,{"code":"rate_limited"}
            elif case=="bad_gateway": status,body=502,b"<html>gateway</html>"
            elif case=="unavailable": status,body=503,{"code":"retry_later"}
            elif case=="unauthorized_get" and op=="session": status,body=401,{"code":"session_invalid"}
            elif case=="session_denied" and op=="session": status,body=403,{}
            elif case=="recover_auto" and op=="session" and index==0: status,body=503,b"busy"
            elif case=="recover" and op=="session" and index<3: status,body=(503 if index==0 else 502),b"busy"
            elif case=="recover_refresh" and op=="session" and 1<=index<=3: status,body=503,b"busy"
            raw=body if isinstance(body,bytes) else json.dumps(body).encode()
            event["status"]=status
            self.send_response(status)
            if status==307:self.send_header("Location","/api/v2/password-reset/request")
            if status==429:self.send_header("Retry-After","1" if op=="session" else "2")
            self.send_header("Content-Length",str(len(raw)))
            self.end_headers()
            if case=="session_body_cut" and op=="session":
                self.wfile.write(raw[:1]);self.close_connection=True
            elif case=="timeout_body":
                self.wfile.write(raw[:1]); self.wfile.flush(); time.sleep(23)
            else:
                self.wfile.write(raw)
    server=Server(("127.0.0.1",0),Handler)
    if case=="untrusted": server.socket=tls.wrap_socket(server.socket,server_side=True)
    threading.Thread(target=server.serve_forever,kwargs={"poll_interval":0.05},daemon=True).start()
    origin=f"{'https' if case=='untrusted' else 'http'}://127.0.0.1:{server.server_port}"
    def probe(mode):
        p=subprocess.run([str(exe),mode,origin,str(profile),"1"],capture_output=True,timeout=70,check=True)
        return json.loads(p.stdout)
    try:
        if case in ("refresh_drop","recover_refresh"):
            assert probe("success")["work"]
        row=probe(case)
        message,work,expected=CASES[case]
        checks={"classified":message in row["message"],"work":row["work"]==work,
                "requests":[e["status"] for e in events]==expected}
        if case in ("denied","device_limit"):checks["precise"]=row["message"]==message
        if case=="slow_session":
            # The shared 15s deadline may permit fewer than two retries on a slow OS/network.
            ops=[e["op"] for e in events]
            checks["requests"]=ops[0:1]==["login"] and 1<=len(ops[1:])<=3 and all(op=="session" for op in ops[1:])
        if case in ("recover","get_429","session_denied"):
            checks["closedUntilVerified"]=not row["beforeManualWork"]
        if case in ("recover","get_429","recover_refresh"):
            checks["button"]=row["pending"] and row["action"]=="重试验证"
        if case in ("wrong","denied","limit","recover","untrusted","drop_post","timeout_post","timeout_body"):
            checks["passwordKept"]=row["passwordKept"]
        if case in ("get_429","limit"):checks["buttonRespectsRetryAfter"]=not row["buttonEnabled"]
        if case=="refresh_drop":checks["restoredOnce"]=row["wasRestoring"] and sum(e["op"]=="refresh" for e in events)==1
        raw=(profile/"account-requests.jsonl").read_text(encoding="utf8")
        records=[json.loads(line) for line in raw.splitlines()]
        checks["noSensitive"]=not any(s in raw for s in SENSITIVE)
        if case.startswith("reset_"):
            checks["explicitReviewOnly"]=[e["op"] for e in events]==["device"]+["request"]*(len(expected)-1)
        checks["allowlist"]=all(set(r)=={"utc","operation","request_id","stage","http","win32","elapsed_ms"} for r in records)
        ids=[r["request_id"] for r in records]
        checks["uniqueIds"]=all(re.fullmatch(r"[0-9a-f]{8}(?:-[0-9a-f]{4}){3}-[0-9a-f]{12}",i) for i in ids) and len(set(ids))==len(ids)
        checks["wireCorrelation"]=all(e["id"] in ids for e in events)
        return {"case":case,"checks":checks,"events":events,"client":row,"diagnostics":records}
    finally:
        server.shutdown();server.server_close()

def main():
    p=argparse.ArgumentParser()
    p.add_argument("exe",type=Path)
    p.add_argument("output",type=Path)
    args=p.parse_args()
    root=args.output.resolve()/uuid.uuid4().hex
    root.mkdir(parents=True)
    tls=local_tls(root)
    with concurrent.futures.ThreadPoolExecutor(max_workers=6) as pool:
        results=list(pool.map(lambda case:trial(case,root,args.exe.resolve(),tls),CASES))
    receipt={"exeSha256":hashlib.sha256(args.exe.read_bytes()).hexdigest(),"runs":results}
    (root/"result.json").write_text(json.dumps(receipt,ensure_ascii=False,indent=2),encoding="utf8")
    failed={r["case"]:[k for k,v in r["checks"].items() if not v] for r in results if not all(r["checks"].values())}
    print(root, len(results),"scenarios",failed)
    return bool(failed)

if __name__=="__main__":
    raise SystemExit(main())
