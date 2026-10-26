"""Anonymous actual-Edge boundary probes. Does not claim an OS file sandbox."""
from pathlib import Path
import http.server,threading,subprocess,sys,os,json,zipfile,xml.etree.ElementTree as ET

root=Path(sys.argv[1]).resolve();cli=Path(sys.argv[2]).resolve()
root.mkdir(exist_ok=False);hits=[]
class Handler(http.server.BaseHTTPRequestHandler):
    def do_GET(self):
        hits.append(self.path);self.send_response(200);self.end_headers();self.wfile.write(b'canary')
    def log_message(self,*args):pass
server=http.server.HTTPServer(('127.0.0.1',0),Handler)
threading.Thread(target=server.serve_forever,daemon=True).start()
canary=root/'unrelated-canary.txt';canary.write_text('anonymous-only-canary',encoding='utf8')
base='''<!doctype html><html><head><meta charset="utf-8"></head><body><header class="cover"><div class="company">anonymous test</div><dl></dl></header><p class="cover-foot">probe</p><section class="chapter" data-report-key="equity" data-status="missing"><div class="chapter-head"><h2>一、probe</h2></div><p class="context">probe</p><p class="notice">waiting</p></section>EXTRA</body></html>'''
script='''<script>(async()=>{let network=false,local=false,image=false;try{network=(await fetch(NETWORK)).ok}catch(e){}try{local=(await fetch(LOCAL)).ok}catch(e){}const i=new Image();const done=new Promise(r=>{i.onload=()=>{image=true;r()};i.onerror=r});i.src=LOCAL;await Promise.race([done,new Promise(r=>setTimeout(r,500))]);document.querySelector('.notice').textContent='offline-probe network='+network+' local='+local+' image='+image;document.documentElement.dataset.integratedReportReady='true';})();</script>'''.replace('NETWORK',json.dumps(f'http://127.0.0.1:{server.server_port}/canary')).replace('LOCAL',json.dumps(canary.as_uri()))
source=root/'probe.html';source.write_text(base.replace('EXTRA',script),encoding='utf8')
result=subprocess.run([str(cli),str(source),str(root/'probe.docx')],capture_output=True,timeout=140)
assert result.returncode==0,result.stderr.decode(errors='replace')
with zipfile.ZipFile(root/'probe.docx') as z:
    xml=ET.fromstring(z.read('word/document.xml'));text=''.join(xml.itertext())
assert 'offline-probe network=false local=false image=false' in text,text
assert not hits,hits
bad=root/'external-frame.html';bad.write_text(base.replace('EXTRA',f'<iframe src="{canary.as_uri()}"></iframe>'),encoding='utf8')
rejected=subprocess.run([str(cli),str(bad),str(root/'rejected.docx')],capture_output=True,timeout=15)
assert rejected.returncode!=0 and not (root/'rejected.docx').exists()
server.shutdown()
record=dict(passed=True,networkRequests=len(hits),fileFetch=False,fileImage=False,externalFrameRejected=True,scope='Representative CSP fetch/image and URL-frame preflight checks; not an OS sandbox or proof that Edge never reads system files')
(root/'result.json').write_text(json.dumps(record,indent=2),encoding='utf8');print(json.dumps(record))
