"""Check actual local-report TOC navigation without taking a screenshot."""
from pathlib import Path
import argparse,json,subprocess,re,html

p=argparse.ArgumentParser();p.add_argument('report',type=Path);p.add_argument('output',type=Path);p.add_argument('--edge',type=Path,default=Path('C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe'));p.add_argument('--width',type=int,default=1366);p.add_argument('--scale',type=float,default=1);p.add_argument('--wrap-toolbar',action='store_true');p.add_argument('--no-toolbar',action='store_true');p.add_argument('--hidden-toolbar',action='store_true');a=p.parse_args()
out=a.output.resolve();out.mkdir(parents=True,exist_ok=False)
source=a.report.read_text(encoding='utf8')
script='''<script id="navigation-probe">(async()=>{let result;try{
 const started=performance.now();while(document.documentElement.dataset.integratedReportReady!=='true'&&performance.now()-started<45000)await new Promise(r=>setTimeout(r,100));
 await Promise.all(Array.from(document.querySelectorAll('iframe')).map(f=>f.contentDocument.fonts.ready));await new Promise(r=>setTimeout(r,3500));
 document.documentElement.style.scrollBehavior='auto';if(!matchMedia('(prefers-reduced-motion: reduce)').matches)throw Error('Motion reduction flag not active');
 if(WRAP)document.getElementById('report-save-status').textContent='测试保存状态用于验证文字换行与缩放的导航偏移。'.repeat(8);
 if(REMOVE)document.querySelector('.report-actions').remove();if(HIDE)document.querySelector('.report-actions').style.display='none';window.dispatchEvent(new Event('resize'));await new Promise(r=>setTimeout(r,250));
 const frame=document.querySelector('[data-report-key="financial"] iframe');const toolbar=document.querySelector('.report-actions');
 document.querySelector('a[href="#chapter-financial"]').click();await new Promise(r=>setTimeout(r,2000));
 const chapterTop=document.querySelector('[data-report-key="financial"] .chapter-head h2').getBoundingClientRect().top;const first=document.querySelector('[data-toc-children="financial"] a');
 const id=first.getAttribute('href').slice(1);first.click();await new Promise(r=>setTimeout(r,2000));
 const childTop=frame.getBoundingClientRect().top+frame.contentDocument.getElementById(id).parentElement.getBoundingClientRect().top;
 result={chapterTop,childTop,toolbarBottom:toolbar?.getBoundingClientRect().bottom||0,viewportWidth:innerWidth,viewportHeight:innerHeight,scrollY,deviceScale:devicePixelRatio};
 }catch(e){result={error:e.stack};}const pre=document.createElement('pre');pre.id='navigation-result';pre.textContent=JSON.stringify(result);document.body.append(pre);})();</script>'''.replace('WRAP',str(a.wrap_toolbar).lower()).replace('REMOVE',str(a.no_toolbar).lower()).replace('HIDE',str(a.hidden_toolbar).lower())
pos=source.lower().rfind('</body>');assert pos>=0
probe=out/'probe.html';probe.write_text(source[:pos]+script+source[pos:],encoding='utf8')
command=[str(a.edge),'--headless=new','--disable-gpu','--no-first-run','--disable-extensions','--disable-background-networking','--host-resolver-rules=MAP * ~NOTFOUND',f'--user-data-dir={out/"profile"}','--allow-file-access-from-files',f'--force-device-scale-factor={a.scale}','--force-prefers-reduced-motion',f'--window-size={a.width},900','--virtual-time-budget=55000','--dump-dom',probe.as_uri()]
with (out/'dom.html').open('wb') as stdout,(out/'edge.log').open('wb') as stderr:run=subprocess.run(command,stdout=stdout,stderr=stderr,timeout=150,creationflags=getattr(subprocess,'CREATE_NO_WINDOW',0))
match=re.search(r'<pre id="navigation-result">(.*?)</pre>',(out/'dom.html').read_text(encoding='utf8'),re.S);assert match,'No navigation result'
result=json.loads(html.unescape(match[1]));result['exitCode']=run.returncode
(out/'result.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf8');print(json.dumps(result,ensure_ascii=False))
assert 'error' not in result and 0<=result['toolbarBottom']<result['viewportHeight'] and result['toolbarBottom']<=result['chapterTop']<result['viewportHeight'] and result['toolbarBottom']<=result['childTop']<result['viewportHeight'],result
