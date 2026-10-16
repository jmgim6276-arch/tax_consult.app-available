"""Local package test adapter: preserve original checks, contain every child in a job."""
import ctypes as c
from ctypes import wintypes as w
import datetime, hashlib, importlib.util, json, os
from pathlib import Path
import subprocess, sys, time

ROOT = Path(__file__).resolve().parents[1]
K = c.WinDLL('kernel32', use_last_error=True)
N = c.WinDLL('ntdll')
class Basic(c.Structure):
    _fields_=[('processTime',c.c_longlong),('jobTime',c.c_longlong),('flags',w.DWORD),('minWs',c.c_size_t),('maxWs',c.c_size_t),('activeLimit',w.DWORD),('affinity',c.c_size_t),('priority',w.DWORD),('scheduling',w.DWORD)]
class Limits(c.Structure):
    _fields_=[('basic',Basic),('io',c.c_ulonglong*6),('processMemory',c.c_size_t),('jobMemory',c.c_size_t),('peakProcess',c.c_size_t),('peakJob',c.c_size_t)]
class Accounting(c.Structure):
    _fields_=[('times',c.c_longlong*4),('faults',w.DWORD),('total',w.DWORD),('active',w.DWORD),('terminated',w.DWORD)]
K.CreateJobObjectW.argtypes=[c.c_void_p,w.LPCWSTR];K.CreateJobObjectW.restype=w.HANDLE
K.SetInformationJobObject.argtypes=[w.HANDLE,c.c_int,c.c_void_p,w.DWORD]
K.AssignProcessToJobObject.argtypes=[w.HANDLE,w.HANDLE]
K.QueryInformationJobObject.argtypes=[w.HANDLE,c.c_int,c.c_void_p,w.DWORD,c.c_void_p]
K.TerminateJobObject.argtypes=[w.HANDLE,w.UINT]
K.CloseHandle.argtypes=[w.HANDLE]
N.NtResumeProcess.argtypes=[w.HANDLE];N.NtResumeProcess.restype=c.c_long
def utc():return datetime.datetime.now(datetime.timezone.utc).isoformat()
def active(job):
    info=Accounting()
    if not K.QueryInformationJobObject(job,1,c.byref(info),c.sizeof(info),None):raise c.WinError(c.get_last_error())
    return info.active

def bounded(command, **kwargs):
    timeout=kwargs.pop('timeout',600)
    kwargs.pop('capture_output',None)
    flags=kwargs.pop('creationflags',0)|subprocess.CREATE_NO_WINDOW|4
    record={'startId':START,'command':command,'startedUtc':utc(),'pid':None,'exitCode':None,'timedOut':False,'released':False}
    stage='health' if '--update-health-check' in command else 'four-reports'
    job=K.CreateJobObjectW(None,None)
    if not job:raise c.WinError(c.get_last_error())
    process=None
    try:
        limits=Limits();limits.basic.flags=0x2000
        if not K.SetInformationJobObject(job,9,c.byref(limits),c.sizeof(limits)):raise c.WinError(c.get_last_error())
        process=subprocess.Popen(command,stdout=subprocess.PIPE,stderr=subprocess.PIPE,creationflags=flags,**kwargs)
        record['pid']=process.pid
        if not K.AssignProcessToJobObject(job,w.HANDLE(int(process._handle))):raise c.WinError(c.get_last_error())
        if N.NtResumeProcess(w.HANDLE(int(process._handle)))!=0:raise RuntimeError('Cannot resume owned process')
        try:out,err=process.communicate(timeout=timeout)
        except subprocess.TimeoutExpired:
            record['timedOut']=True
            raise
        record['exitCode']=process.returncode
        return subprocess.CompletedProcess(command,process.returncode,out,err)
    except Exception as exc:
        record['error']=str(exc)
        raise
    finally:
        cleanup_error=None
        try:
            # Job membership is assigned while suspended, before any child can spawn.
            if not K.TerminateJobObject(job,1):raise c.WinError(c.get_last_error())
            if process and process.poll() is None:
                process.kill()  # also covers failure before assignment, this PID only
                process.wait(timeout=5)
            end=time.monotonic()+5
            while active(job) and time.monotonic()<end:time.sleep(.05)
            record['activeAfterCleanup']=active(job)
            record['released']=record['activeAfterCleanup']==0 and (not process or process.poll() is not None)
            if not record['released']:raise RuntimeError('Owned process tree cleanup failed')
        except Exception as exc:cleanup_error=str(exc);record['cleanupError']=cleanup_error
        finally:
            K.CloseHandle(job)
            record['finalExitCode']=process.poll() if process else None
            record['normalExit']=record['exitCode']==0 and not record.get('error') and not cleanup_error
            record['cleanupBudgetSeconds']=10
            record['endedUtc']=utc()
            (EVIDENCE/(stage+'-process.json')).write_text(json.dumps(record,indent=2),encoding='utf-8')
        if cleanup_error:raise RuntimeError(cleanup_error)

if __name__=='__main__':
    import argparse
    parser=argparse.ArgumentParser();parser.add_argument('--start-id',required=True);parser.add_argument('--package',type=Path,required=True)
    args=parser.parse_args();START=args.start_id
    EVIDENCE=ROOT/'build/invoice-uplift-evidence/package-candidate-05-bounded'
    if EVIDENCE.exists():raise RuntimeError('Preserve previous evidence; do not retry')
    expected={'manifest.json':'85fcd8a07a1406d78159b01433a42cf40e08a5d8664c1e22129e433f75b4f732','program/caishui-ui-shell.exe':'23e5dd93e54cca28ceb15a97cb5062dab82ece96657aed46f527ed503296ae49'}
    for name,digest in expected.items():
        if hashlib.sha256((args.package/name).read_bytes()).hexdigest()!=digest:raise RuntimeError('Candidate identity changed')
    spec=importlib.util.spec_from_file_location('package_checks',ROOT/'tests/verify-smart-tax-internal.py')
    module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
    module.subprocess.run=bounded
    module.verify(argparse.Namespace(package=args.package,workbook=args.package/'匿名示例.xlsx',evidence=EVIDENCE,platform='windows'))
    spec=importlib.util.spec_from_file_location('exports',ROOT/'tests/verify-integrated-exports.py')
    exports=importlib.util.module_from_spec(spec);spec.loader.exec_module(exports)
    (EVIDENCE/'exports.json').write_text(json.dumps(exports.verify(EVIDENCE/'reports.json'),indent=2),encoding='utf-8')
    print('Health, four reports and export structure passed; hidden and visual checks are separate.')
