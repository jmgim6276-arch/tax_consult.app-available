"""Port original optimizer state into request-local objects, hosted by the app worker."""
import importlib.util
import re
from pathlib import Path
import hashlib,json
ROOT=Path(__file__).resolve().parents[2]
spec=importlib.util.spec_from_file_location('g',Path(__file__).with_name('generate-dialogs.py'))
g=importlib.util.module_from_spec(spec);spec.loader.exec_module(g)

def no_comments(t):return re.sub(r'/\*.*?\*/|//[^\n]*','',t,flags=re.S)
def block(t,start):
    begin=t.index('{',start);masked=re.sub(r'"(?:\\.|[^"\\])*"',lambda m:' '*len(m.group()),t)
    depth=1
    for end in range(begin+1,len(t)):
        depth+=(masked[end]=='{')-(masked[end]=='}')
        if depth==0:return t[begin+1:end]
    raise ValueError('Missing end')
def signature(stem,method):
    t=(g.SOURCE/(stem+'.cpp')).read_text(encoding='utf-8-sig')
    m=re.search(r'^(\w+) \w+::'+method+r'\(([^)]*)\)',t,re.M)
    assert m,(stem,method)
    return m.group(1),m.group(2)
def members(text):
    out=[]
    for name in sorted(set(re.findall(r'\bm_\w+',text))):
        if name.startswith(('m_strList','m_strlst')):out.append('QStringList '+name+';')
        elif name.startswith('m_str'):out.append('QString '+name+';')
        elif name.startswith('m_d'):out.append('double '+name+'=0;')
        elif name.startswith('m_n'):out.append('int '+name+'=0;')
        elif name.startswith('m_b'):out.append('bool '+name+'=false;')
        else:raise ValueError(name)
    return '\n'.join(out)

def main():
    chunks=[];decl=[]
    jobs=[('ComparisonWorker','qgthvsgsthread',['SetInfo','NotUseThread','CalcYXGS_SR','run','GetResult']),
          ('IntermediaryWorker','qjjfthread',['SetJJF_YXGS_Info','NotUseThread','CalcYXGS_SR','CalcLBGZ_Mode','run','GetResult']),
          ('BossWorker','qlblgzthread',['SetInfo','NotUseThread','CalcYXGS_SR','run','GetResult'])]
    for cls,stem,methods in jobs:
        definitions=[]
        for method in methods:
            ret,args=signature(stem,method);t=no_comments(g.body(stem,method))
            t=re.sub(r'QMutexLocker\s+\w+\([^;]+;','',t)
            t=re.sub(r'emit \w+\([^;]*;',';',t)
            t=re.sub(r'\bmsleep\([^;]*;',';',t)
            definitions.append(ret+' '+method+'('+args+'){\n'+t+'\n}')
        text='\n'.join(definitions)
        chunks.append('class '+cls+' {public:\n'+members(text)+'\n'+text+'\n};')
    g.NUM.update({'lineEdit_gz':'salary','lineEdit_cbfy':'cost','lineEdit_lr':'profit','lineEdit_rs':'people','lineEdit_jjf':'gross','lineEdit_lbgz':'bossSalary','lineEdit_hdsl':'assessedRate','lineEdit_msed':'exemptAmount','lineEdit_gdhh_cbfy':'partnershipCost','lineEdit_yxgs_cbfy':'companyCost'})
    g.FLAGS.update({'radioButton_gth_jsb':'v["individualSocial"]==0','radioButton_gth_bsb_bjsb':'v["individualSocial"]==1','radioButton_gth_sbjsb':'v["individualSocial"]==2',
        'radioButton_gs_gdgz':'v["companySalary"]==0','radioButton_gs_bgdgz_jsb':'v["companySalary"]==1','radioButton_gs_bgdgz_bjsb':'v["companySalary"]==2','checkBox_sbgjjoverjjf':'v["extraSocial"]==1'})
    def adapt(t):
        t=no_comments(t)
        t=t.replace('ui->lineEdit_hdsl->text().isEmpty()', 'false').replace('ui->lineEdit_hdsl->setText("1.5");',';')
        for widget,key,offset in [('comboBox_zfms','payment',0),('comboBox_sbgjjms','socialMode',0),('comboBox_month','months',1)]:
            t=t.replace('ui->'+widget+'->currentIndex()', '(int(v["'+key+'"])'+('-1' if offset else '')+')')
        t=re.sub(r'ui->(?:pushButton|label)_\w+->(?:hide|show|setText)\([^;]*;','',t)
        t=re.sub(r'qDebug\(\)[^;]*;|m_timeStart\s*=[^;]*;|on_timer_timeout\(\);','',t)
        # Each result pane retains its own list; combine only after all calculations finish.
        t=t.replace('m_strList','savedList')
        t=g.adapt(t).replace('savedList','m_strList')
        return t
    panels=[('IndividualCompany','qgthvsgsdlg','ComparisonWorker',[]),('Intermediary','qjjfdlg','IntermediaryWorker',['CalcGZ','CalcLWBC','CalcHDGTH','CalcCZGTH','CalcGDHH']),('BossIncome','qlblgzdlg','BossWorker',[])]
    for name,stem,worker,helpers in panels:
        body=no_comments(g.body(stem,'on_pushButton_calc_clicked'))
        if name=='IndividualCompany':
            start=body.index('if (dsr <= 20000.0)');sync=block(body,start)
            body=body[:start]+sync+'\n}\n'
        elif name=='Intermediary':
            start=body.index('if (djjf<=20000.0');body=body[:start]+block(body,start)
        else:
            start=body.index('if (dlr <= 20000.0f)');body=body[:start]+block(body,start)
        body=re.sub(r'\w+Thread::GetInstance\(\)->','worker.',body)
        definitions=[]
        for method in helpers:
            ret,args=signature(stem,method);definitions.append(ret+' '+method+'('+args+'){\n'+adapt(g.body(stem,method))+'\n}')
        definitions.append('void Calculate(){\n'+adapt(body)+'\n}')
        text='\n'.join(definitions)
        if name=='IndividualCompany':output='out=m_strListCALC;'
        elif name=='BossIncome':output='out=m_strListYXGS;'
        else:
            output=''
            for title,key in [('工资奖金','GZ'),('劳务报酬','LWBC'),('核定个体户','HD'),('查账个体户','CZ'),('个独及合伙企业','GDHH'),('有限公司','YXGS')]:
                output+='out.append(QString::fromUtf8("<h3>'+title+'</h3>"));out.append(m_strList'+key+');'
        cls=name+'Calculation'
        chunks.append('class '+cls+' {public:const QMap<QString,double>& v;QString& error;'+worker+' worker;\n'+members(text)+'\n'+cls+'(const QMap<QString,double>& values,QString& e):v(values),error(e){}\n'+text+'\nvoid Output(QStringList& out){'+output+'}\n};')
        sig='void '+name+'(const QMap<QString,double>& v,QStringList& out,QString& error)'
        decl.append(sig+';');chunks.append(sig+'{'+cls+' calculation(v,error);calculation.Calculate();if(error.isEmpty())calculation.Output(out);}')
    prefix='// Generated from original optimizer and dialog methods. Request-local state, no singleton or GUI access.\n#include "historicalsmarttaxworkers.h"\n#include "historicaltaxcalculations.h"\n#include "historicalsmarttaxsupport.h"\n#include <cmath>\n#include <vector>\n#if defined(__GNUC__)\n#pragma GCC optimize ("float-store")\n#endif\nnamespace HistoricalSmartTaxWorkers {\nusing namespace HistoricalTaxCalculations;using namespace HistoricalSmartTaxSupport;using namespace std;\nstatic const double g_dFJS_YHBL=0.5;\nstatic const double g_dGTH_YHBL=0.5;\n'
    (ROOT/'app/historicalsmarttaxworkers.cpp').write_text(prefix+'\n'.join(chunks)+'\n}\n',encoding='utf8',newline='\n')
    (ROOT/'app/historicalsmarttaxworkers.h').write_text('#pragma once\n#include <QMap>\n#include <QStringList>\nnamespace HistoricalSmartTaxWorkers {\n'+'\n'.join(decl)+'\n}\n',encoding='utf8',newline='\n')
    hashes={stem+'.cpp':hashlib.sha256((g.SOURCE/(stem+'.cpp')).read_bytes()).hexdigest() for _,stem,_ in jobs}
    for _,stem,_,_ in panels:hashes[stem+'.cpp']=hashlib.sha256((g.SOURCE/(stem+'.cpp')).read_bytes()).hexdigest()
    pinned=Path(__file__).with_name('worker-source-hashes.json')
    if pinned.exists():assert json.loads(pinned.read_text())==hashes
    pinned.write_text(json.dumps(hashes,indent=2)+'\n')
    g.clean_generated("historicalsmarttaxworkers.cpp","historicalsmarttaxworkers.h")
    print('Recovered three original search/report flows.')

if __name__=='__main__':main()
