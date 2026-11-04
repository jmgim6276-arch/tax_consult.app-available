"""Offline Edge validation; isolated profile and no screenshots."""
import argparse,hashlib,importlib.util,json,subprocess
from pathlib import Path
spec=importlib.util.spec_from_file_location('base_browser',Path(__file__).with_name('integrated-report-browser-test.py'))
base=importlib.util.module_from_spec(spec);spec.loader.exec_module(base)
base.PROBE='''<script>window.addEventListener('load',function(){setTimeout(function(){
const result={ready:document.documentElement.dataset.integratedReportReady,outline:window.integratedReportOutline,toc:[...document.querySelectorAll('.toc>ol>li')].map(n=>n.innerText),errors:window.__reportQaErrors||[],sections:[...document.querySelectorAll('.chapter')].map(section=>{
const frame=section.querySelector('iframe'),doc=frame&&frame.contentDocument,w=frame&&frame.contentWindow;
return {key:section.dataset.reportKey,status:section.dataset.status,title:section.querySelector('h2').textContent,text:doc?doc.body.innerText:'',height:frame?frame.clientHeight:0,contentHeight:doc?doc.documentElement.scrollHeight:0,headings:doc?[...doc.querySelectorAll('[data-report-level]')].map(h=>({level:h.dataset.reportLevel,text:h.textContent})):[],errors:w?(w.__reportQaErrors||[]):[],
echarts:doc?[...doc.querySelectorAll('[_echarts_instance_]')].map(n=>{const c=w.echarts.getInstanceByDom(n);return {id:n.id,width:c.getWidth(),height:c.getHeight(),option:c.getOption()};}):[],
chartjs:w&&w.Chart&&w.Chart.instances?Object.values(w.Chart.instances).map(c=>({id:c.canvas.id,width:c.width,height:c.height,data:c.data})):[]};})};
result.targetsValid=(window.integratedReportOutline||[]).every(s=>s.headings.every(h=>document.querySelector('[data-report-key="'+s.key+'"] iframe').contentDocument.querySelectorAll('#'+h.anchor).length===1));
const link=document.querySelector('[data-toc-children="financial"] a');if(link)link.click();
setTimeout(function(){result.linkScrollY=scrollY;const output=document.createElement('script');output.id='integrated-report-qa';output.type='application/json';output.textContent=JSON.stringify(result);document.body.appendChild(output);},1000);
},5000);});</script>'''
cli=argparse.ArgumentParser();cli.add_argument('--report',type=Path,required=True);cli.add_argument('--output',type=Path,required=True);cli.add_argument('--widths',nargs='+',type=int,default=[1280,840])
args=cli.parse_args();args.output.mkdir(parents=True,exist_ok=False)
results={'report':str(args.report),'sha256':hashlib.sha256(args.report.read_bytes()).hexdigest(),'views':[]}
document=args.output/'offline-qa.html';document.write_text(base.instrument(args.report.read_text(encoding='utf8')),encoding='utf8')
for width in args.widths:
    command=['C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe','--headless','--no-first-run','--force-prefers-reduced-motion','--disable-background-networking','--host-resolver-rules=MAP * ~NOTFOUND','--no-default-browser-check',f'--user-data-dir={(args.output/f"profile-{width}").resolve()}',f'--window-size={width},900','--virtual-time-budget=12000','--dump-dom',document.resolve().as_uri()]
    with (args.output/f'dom-{width}.html').open('wb') as out,(args.output/f'edge-{width}.log').open('wb') as log:
        process=subprocess.run(command,stdout=out,stderr=log,timeout=90,creationflags=getattr(subprocess,'CREATE_NO_WINDOW',0))
    assert process.returncode==0
    parser=base.ResultParser();parser.feed((args.output/f'dom-{width}.html').read_text(encoding='utf8'))
    assert parser.payload,'QA probe did not run'
    result=json.loads(parser.payload);results['views'].append(result)
    (args.output/'result.json').write_text(json.dumps(results,ensure_ascii=False,indent=2),encoding='utf8')
    assert not result['errors'],result['errors']
    assert result['ready']=='true',result['ready']
    assert [s['key'] for s in result['sections']]==['summary','health','financial','tax','invoices','closure','equity','appendix']
    assert len(result['toc'])==8 and result['targetsValid']
    assert result['linkScrollY']>1000,result['linkScrollY']
    for section in result['sections']:
        assert section['status']=='ready',section['key']
        assert not section['errors'],(section['key'],section['errors'])
        assert section['height']>=section['contentHeight']-2,(section['key'],section['height'],section['contentHeight'])
        if section['key'] in ('summary','health','financial','tax','invoices','equity'):
            assert section['echarts'] or section['chartjs'],section['key']
        assert all(c['width']>0 and c['height']>0 for c in section['echarts']+section['chartjs'])
print(json.dumps({'passed':True,'views':len(results['views']),'sections':8,'screenshots':0}))
