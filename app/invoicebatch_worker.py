"""Isolated local invoice recognition and export. No network or account data."""
import copy,hashlib,json,os,subprocess,sys
from contextlib import contextmanager
from threading import Timer
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from invoicebatch_model import parse_document,validate_records
from invoicebatch_export import export_excel

def fingerprint(path):
    h=hashlib.sha256()
    with open(path,'rb') as f:
        for block in iter(lambda:f.read(1024*1024),b''):h.update(block)
    return h.hexdigest()

def progress(request,n,total):
    sys.stderr.write(json.dumps(dict(requestId=request['requestId'],event='progress',completed=n,total=total))+'\n');sys.stderr.flush()

def checked_inputs(request):
    files=request.get('inputs',[])
    if not 1<=len(files)<=100:raise ValueError('请选择1至100个文件')
    size=0
    for item in files:
        path=Path(item['path'])
        if not path.is_file():raise ValueError('来源文件不存在，请重新添加')
        length=path.stat().st_size;size+=length
        if length>50*1024*1024 or size>100*1024*1024:raise ValueError('超过单文件50MiB或整批100MiB上限')
        if fingerprint(path)!=item['sha256']:raise ValueError('来源文件已变化，请重新检查')
    return files

@contextmanager
def pdf_reader(request):
    flags = subprocess.CREATE_NO_WINDOW if os.name == 'nt' else 0
    if not request.get('batchParser'):
        def parse_single(call):
            result = subprocess.run([request['parser']], input=json.dumps(call).encode(),
                                    stdout=subprocess.PIPE, stderr=subprocess.DEVNULL,
                                    timeout=45, creationflags=flags)
            return json.loads(result.stdout)
        yield parse_single
        return

    with subprocess.Popen([request['batchParser'], '--invoice-text-batch'], stdin=subprocess.PIPE,
                          stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, creationflags=flags) as worker:
        def parse(call):
            watchdog = Timer(45, worker.kill)
            watchdog.start()
            try:
                worker.stdin.write(json.dumps(call, ensure_ascii=False).encode('utf8') + b'\n')
                worker.stdin.flush()
                limit = 32 * 1024 * 1024
                line = worker.stdout.readline(limit + 2)
                if not line.endswith(b'\n') or len(line.rstrip(b'\r\n')) > limit:
                    raise ValueError('票据解析未完成，请重新尝试')
                reply = json.loads(line)
                if reply.get('requestId') != call['requestId']:
                    raise ValueError('票据解析未完成，请重新尝试')
                return reply
            finally:
                watchdog.cancel()
                watchdog.join()
        try:
            yield parse
        finally:
            worker.stdin.close()
            try:
                worker.wait(timeout=3)
            except subprocess.TimeoutExpired:
                worker.kill()
                worker.wait()


def run(request):
    if request.get('schemaVersion')!=1 or not request.get('requestId'):raise ValueError('票据请求格式无效')
    inputs=checked_inputs(request); operation=request.get('operation')
    sys.path.insert(0,str(Path(request.get('runtimeDirectory',''))/'invoicebatch-deps'))
    if operation=='ofd':
        from invoicebatch_ofd import export_ofd
        result=export_ofd(inputs,request['outputDirectory'],request,progress)
        checked_inputs(request);return result
    if operation=='images':
        from invoicebatch_images import export_images
        result=export_images(inputs,request['outputDirectory'],request.get('options',{}),request,progress)
        checked_inputs(request);return result
    if operation=='recognize':
        records=[];pages=0
        with pdf_reader(request) as parse:
            for n,entry in enumerate(inputs):
                progress(request,n,len(inputs))
                call=dict(schemaVersion=1,requestId=request['requestId'],path=entry['path'])
                data=parse(call)
                if data.get('status')!='ok':
                    record=dict(kind='digital',fields={},items=[],notes=[data.get('error',{}).get('message','无法识别票据')],requiresSplit=False,reviewed=False,rawText='',evidence={})
                else:
                    document=data['document'];pages+=len(document['pages'])
                    if pages>200:raise ValueError('超过200页上限')
                    record=parse_document(document)
                record.update(path=entry['path'],sha256=entry['sha256'],sourceIndex=entry.get('sourceIndex',n),included=True)
                record['originalFields']=copy.deepcopy(record['fields']);record['originalItems']=copy.deepcopy(record['items'])
                records.append(record)
        progress(request,len(inputs),len(inputs));checked_inputs(request)
        return dict(records=validate_records(records))
    records=request.get('records',[])
    if len(records)!=len(inputs):raise ValueError('票据核对记录与来源数量不符')
    for record,entry in zip(records,inputs):
        if record.get('path')!=entry['path'] or record.get('sha256')!=entry['sha256']:raise ValueError('票据快照已变化')
    records=[r for r in records if r.get('included',True)]
    if not records:raise ValueError('请至少选择一条参与记录')
    root=Path(request['outputDirectory'])
    if not root.is_dir():raise ValueError('暂存目录不存在')
    if operation=='reimbursement':
        from invoicebatch_reimbursement import export_reimbursement
        result=export_reimbursement(records,root,request.get('options',{}),request)
        checked_inputs(request);return result
    if operation=='excel':
        target=root/'发票明细.xlsx'
        if target.exists():raise ValueError('输出文件已存在')
        export_excel(records,target,request.get('options',{}))
        checked_inputs(request)
        return dict(outputs=[target.name],open=target.name,records=len(records))
    raise ValueError('不支持的票据操作')

if __name__=='__main__':
    request={}
    try:
        raw=sys.stdin.buffer.read(16*1024*1024+1)
        if len(raw)>16*1024*1024:raise ValueError('请求过大，请缩小批次')
        request=json.loads(raw.decode('utf8'));response=run(request);response['ok']=True
    except Exception as error:
        response=dict(ok=False,error=str(error) if isinstance(error,ValueError) and not isinstance(error,json.JSONDecodeError) else '票据处理失败，请检查文件或组件后重试')
    response['requestId']=request.get('requestId','')
    sys.stdout.buffer.write(json.dumps(response,ensure_ascii=False).encode('utf8'));sys.stdout.buffer.flush()
    sys.exit(0 if response['ok'] else 1)
