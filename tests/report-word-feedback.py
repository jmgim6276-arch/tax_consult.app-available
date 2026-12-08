"""HTML-to-DOCX regression for composite visuals and semantic financial cards."""
from pathlib import Path
import argparse,base64,json,math,subprocess,sys
from html import escape
from io import BytesIO

p=argparse.ArgumentParser();p.add_argument('cli',type=Path);p.add_argument('output',type=Path);p.add_argument('--baseline',action='store_true');a=p.parse_args()
r=Path(__file__).resolve().parents[1];out=a.output.resolve();out.mkdir(exist_ok=False)
css='''body{font:16px 'Microsoft YaHei',sans-serif;color:#17212b}.relative{position:relative;display:inline-block;width:260px;height:260px}.overlay{position:absolute;inset:0;display:flex;flex-direction:column;justify-content:center;align-items:center;color:#222}.score{font-size:48px;font-weight:bold}.card{width:400px;margin:20px 0}.head{display:flex;justify-content:space-between;align-items:center;margin-bottom:12px}.left{display:flex}.numbers{display:flex;gap:12px;font-size:14px}.progress-bar{height:12px;border-radius:6px;background:rgb(224,230,238);overflow:hidden}.progress-value{height:100%;background:rgb(16,106,196)}h4{margin:0;font-size:16px}'''
cards=''.join(f'<div class="card"><div class="head"><div class="left"><h4>维度{i+1}</h4></div><div class="numbers"><span>得分：{value/10:g}/10</span><span>权重：10%</span></div></div><div class="progress-bar"><div class="progress-value" style="width:{value}%"></div></div></div>' for i,value in enumerate([0,100,75,34,90,80]))
chartjs=base64.b64encode((r/'app/report-assets/chart.umd.js').read_bytes()).decode('ascii')
draw='''const c=document.getElementById('overallScoreChart');new Chart(c,{type:'doughnut',
    data:{labels:['得分','其余'],datasets:[{data:[64,36],backgroundColor:['#f4b300','#edf0f4'],borderWidth:0}]},
    options:{responsive:false,cutout:'72%',plugins:{legend:{display:false}},
    animation:{animateRotate:true,animateScale:true,duration:2000,easing:'easeOutQuart'}}});'''
health='<style>'+css+'</style><h2>健康评分</h2><div class="relative score-yellow"><canvas id="overallScoreChart" width="260" height="260" style="width:260px;height:260px"></canvas><div class="overlay"><span class="score">64</span><span>满分100分</span></div></div><h3>详细得分情况</h3><div class="space-y-8">'+cards+'</div><script src="data:application/javascript;base64,'+chartjs+'"></script><script>'+draw+'</script>'
financial='<h2>经营指标</h2><div class="data-card"><span>-12.50万元</span><p>净利润</p><small>本年累计净利润：-25.75万元</small></div><div class="data-card"><span>10.25%</span><p>毛利率</p><small>本年累计毛利率：15.75%</small></div><div class="data-card"><span>0.00万元</span><p>余额</p></div><p>普通数字1、前导零001234、时间00:00:00保留。</p>'
chapters=[]
for i,(key,fragment) in enumerate([('health',health),('financial',financial)]):
    frame='<iframe srcdoc="'+escape('<html><head><meta charset="utf-8"></head><body>'+fragment+'</body></html>',quote=True)+'"></iframe>'
    chapters.append(f'<section class="chapter" data-report-key="{key}" data-status="ready"><div class="chapter-head"><h2>{"一二"[i]}、测试章节</h2><span>已生成</span></div><p class="context">合成期间</p>{frame}</section>')
html='<!doctype html><html><head><meta charset="utf-8"></head><body><header class="cover"><h1>企业综合分析报告</h1><p class="company">匿名合成企业</p><p class="subtitle">展示回归</p><dl></dl><p class="cover-foot">合成说明</p></header><main><p class="context">合成参数</p>'+''.join(chapters)+'</main><footer><p>合成声明</p></footer><script>'+(r/'app/report-center-outline.js').read_text(encoding='utf8')+'</script></body></html>'
source=out/'source.html';source.write_text(html,encoding='utf8');target=out/'result.docx'
process=subprocess.run([str(a.cli.resolve()),str(source),str(target)],capture_output=True,timeout=150)
assert process.returncode==0,process.stderr.decode('utf8',errors='replace')
snapshot=json.loads(Path(str(target)+'.snapshot.json').read_text(encoding='utf8'))
sections={s['id']:s for s in snapshot['sections']};images=[b for b in sections['health']['blocks'] if b['kind']=='image']
from PIL import Image
def opaque(encoded):
    rgba=Image.open(BytesIO(base64.b64decode(encoded))).convert('RGBA')
    return Image.alpha_composite(Image.new('RGBA',rgba.size,'white'),rgba).convert('RGB')
def pixels(image):
    return image.get_flattened_data() if hasattr(image,'get_flattened_data') else image.getdata()
ring=next(b for b in images if b.get('chartId','').startswith('overallScoreChart'))
im=opaque(ring['png']);w,h=im.size
center=im.crop((int(w*.35),int(h*.30),int(w*.65),int(h*.60)))
dark=sum(max(rgb)<100 for rgb in pixels(center))
arc=im.crop((0,0,w,int(h*.3)));arc_pixels=sum(rr>190 and gg>100 and bb<80 for rr,gg,bb in pixels(arc))
# Check the orange sweep around the outer annulus, independently of the center score text.
def painted(degree):
    angle=math.radians(degree)
    r,g,b=im.getpixel((round((w-1)/2+min(w,h)*.425*math.cos(angle)),round((h-1)/2+min(w,h)*.425*math.sin(angle))))
    return r>180 and g>95 and b<90
fraction=sum(painted(d) for d in range(360))/360
bars=[b for b in images if b.get('engine')=='dom' and b.get('visualRole')=='score-bar']
paragraphs=[b['text'] for b in sections['financial']['blocks'] if b['kind']=='paragraph']
checks=dict(ringCenterTextIncluded=dark>50,ringArcPreserved=arc_pixels>500,ringAtFinalScore=abs(fraction-.64)<.025,allSixScoreBarsAreImages=len(bars)==6,profitNamedAndCombined='净利润：-12.50万元，本年累计净利润：-25.75万元' in paragraphs,ratioNamedAndCombined='毛利率：10.25%，本年累计毛利率：15.75%' in paragraphs,zeroNamedAndCombined='余额：0.00万元' in paragraphs)
if len(bars)==6:
    counts=[]
    for b in bars[:2]:
        img=opaque(b['png']);counts.append(sum(bb>150 and 60<g<150 and rr<40 for rr,g,bb in pixels(img)))
    checks['zeroAndFullWidthBarsPreserved']=counts[0]==0 and counts[1]>500
record=dict(passed=all(checks.values()),baseline=a.baseline,checks=checks,ringCenterDarkPixels=dark,paintedRingFraction=fraction,images=len(images),scope='Real collector/native writer; minimal source canvas+HTML overlay, CSS score bars including0/100%, and semantic financial data cards. Synthetic values only, no financial calculation assertion.')
(out/'checks.json').write_text(json.dumps(record,ensure_ascii=False,indent=2),encoding='utf8');print(json.dumps(record,ensure_ascii=False))
sys.exit(0 if record['passed'] else 1)
