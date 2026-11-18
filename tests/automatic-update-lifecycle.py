"""Exercise the real helper/NSIS with synthetic executables and isolated state.

The helper must be built with CONFIG+=automatic_update_test; production does not
accept the fixture feed/cache override. Never use customer registry/shortcuts.
"""
import argparse,hashlib,importlib.util,json,os,subprocess,sys,time,winreg
from pathlib import Path
p=argparse.ArgumentParser()
p.add_argument('--helper',type=Path,required=True);p.add_argument('--compiler',type=Path,required=True)
p.add_argument('--evidence',type=Path,required=True);a=p.parse_args()
root=a.evidence.resolve();assert not root.exists();root.mkdir(parents=True)
repo=Path(__file__).resolve().parents[1];product='CaishuiAutomaticUpdateTest';brand='Caishui Automatic Update Test'
key='Software\\CaishuiAnalysis\\Desktop\\'+product
try:
 with winreg.OpenKey(winreg.HKEY_CURRENT_USER,key):raise AssertionError('Existing test registration; preserve it')
except FileNotFoundError:pass
def current():
 with winreg.OpenKey(winreg.HKEY_CURRENT_USER,key) as k:return winreg.QueryValueEx(k,'InstallLocation')[0],winreg.QueryValueEx(k,'DisplayVersion')[0]
def run(cmd,expected=0):
 r=subprocess.run(cmd,timeout=120,capture_output=True);assert r.returncode==expected,(r.returncode,r.stdout,r.stderr)
def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
def fixture(version,health=0):
 folder=root/version;folder.mkdir();payload=folder/'payload';payload.mkdir()
 (payload/'program').mkdir();(payload/'program/caishui-ui-shell.exe').write_bytes(b'synthetic main')
 source=folder/'entry.cpp';source.write_text('''#include <windows.h>
#include <string>
int WINAPI WinMain(HINSTANCE,HINSTANCE,LPSTR args,int){
 if(std::string(args).find("--launcher-health-check")!=std::string::npos)return HEALTH;
 wchar_t path[32768];GetModuleFileNameW(0,path,32768);std::wstring s(path);s=s.substr(0,s.find_last_of(L"\\\\"))+L"/resumed.txt";
 HANDLE f=CreateFileW(s.c_str(),GENERIC_WRITE,0,0,CREATE_ALWAYS,0,0);if(f!=INVALID_HANDLE_VALUE)CloseHandle(f);return 0;}
''',encoding='utf-8')
 entry=payload/'税参谋2.0.exe'
 run(['g++.exe','-mwindows','-static','-DHEALTH='+str(health),str(source),'-o',str(entry)])
 (payload/'测试说明.txt').write_text('Synthetic fixture')
 paths=list(payload.rglob('*'));paths=[x for x in paths if x.is_file()]
 spec=importlib.util.spec_from_file_location('verifier',repo/'scripts/installer_verifier.py');v=importlib.util.module_from_spec(spec);spec.loader.exec_module(v)
 v.build_verifier(repo,payload,paths,folder)
 install=[];remove=[]
 for f in paths:
  rel=f.relative_to(payload);parent=str(rel.parent)
  install+=['SetOutPath "$INSTDIR'+('\\'+parent if parent!='.' else '')+'"','File "'+str(f)+'"']
  remove+=['Delete "$INSTDIR\\'+str(rel)+'"']
 remove+=['RMDir "$INSTDIR\\program"']
 (folder/'payload-files.nsh').write_text('\n'.join(install),encoding='utf-8-sig')
 (folder/'payload-remove.nsh').write_text('\n'.join(remove),encoding='utf-8-sig')
 setup=folder/'setup.exe';target=root/('installed-'+version)
 run([str(a.compiler),'-V2','-INPUTCHARSET','UTF8','-DAppVersion='+version,'-DProductId='+product,'-DAppName='+brand,
      '-DDefaultInstallDir='+str(target),'-DIncludeDir='+str(folder),'-DMaxInstallDirLength=200','-DInstallerOutput='+str(setup),str(repo/'packaging/unified-tester.nsi')])
 return setup,target
old,oldroot=fixture('2.0.0.1120');new,newroot=fixture('2.0.0.1121');bad,badroot=fixture('2.0.0.1122',25)
run([str(old),'/S']);assert current()==(str(oldroot),'2.0.0.1120')
sentinel=oldroot/'customer-report.txt';sentinel.write_text('Preserve this synthetic report')
cache=root/'cache';cache.mkdir();env=dict(os.environ,CAISHUI_AUTOMATIC_TEST_CACHE=str(cache))
checks=[]
def case(name,setup,version,expected,consent=True,withdraw=False,corrupt=False,parent_exit=0,cancel=False):
 digest=sha(setup);cached=cache/(digest+'.exe');cached.write_bytes(setup.read_bytes())
 release=dict(schemaVersion=1,product='caishui-expert',channel='stable',version=version,notes='Fixture',downloadUrl='https://updates.example.test/setup.exe',bytes=setup.stat().st_size,sha256=digest,sourceCommit='a'*40)
 request=cache/(name+'.json');request.write_text(json.dumps(dict(feed='https://updates.example.test/latest.json',channel='stable',release=release)))
 (cache/'latest.json').write_text('{}' if withdraw else json.dumps(release))
 if corrupt:
  data=bytearray(cached.read_bytes());data[-1]^=1;cached.write_bytes(data)
 parent=subprocess.Popen([sys.executable,'-c','import sys;input();sys.exit('+str(parent_exit)+')'],stdin=subprocess.PIPE,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
 helper=subprocess.Popen([str(a.helper.resolve()),'--apply',str(parent.pid),str(request),str(oldroot)],env=env)
 try:
  limit=time.monotonic()+15
  while not Path(str(request)+'.ready').exists():
   assert helper.poll() is None,('helper failed before ACK',helper.returncode)
   assert time.monotonic()<limit,'missing ACK';time.sleep(.05)
  time.sleep(.15);assert helper.poll() is None,'installed while parent alive'
  if name=='no-consent-no-install':
   competing=cache/'competing.json';competing.write_bytes(request.read_bytes())
   result=subprocess.run([str(a.helper.resolve()),'--apply',str(parent.pid),str(competing),str(oldroot)],env=env,timeout=10)
   assert result.returncode==4 and not Path(str(competing)+'.ready').exists()
   checks.append('competing-helper-does-not-ack')
  if consent:Path(str(request)+'.exit').write_text('normal-exit')
  if cancel:
   Path(str(request)+'.cancel').write_text('cancel')
   assert helper.wait(timeout=10)==6 and parent.poll() is None,'cancel must release lock before parent exits'
  parent.communicate(b'exit\n',timeout=5)
  assert helper.wait(timeout=120)==expected,(name,helper.returncode)
  assert sentinel.read_text()=='Preserve this synthetic report'
 finally:
  if parent.poll() is None:parent.terminate();parent.wait()
  if helper.poll() is None:helper.terminate();helper.wait()
 checks.append(name)
case('no-consent-no-install',new,'2.0.0.1121',6,consent=False);assert current()[1]=='2.0.0.1120'
case('marked-but-abnormal-exit-no-install',new,'2.0.0.1121',6,parent_exit=17);assert current()[1]=='2.0.0.1120'
case('cancel-handshake-releases-lock',new,'2.0.0.1121',6,cancel=True);assert current()[1]=='2.0.0.1120'
case('withdrawn-no-install',new,'2.0.0.1121',8,withdraw=True);assert current()[1]=='2.0.0.1120'
case('corruption-no-install',new,'2.0.0.1121',9,corrupt=True);assert current()[1]=='2.0.0.1120'
case('wrong-pe-version-no-install',new,'2.0.0.1123',9);assert current()[1]=='2.0.0.1120'
case('exit-installs-and-restarts',new,'2.0.0.1121',0);assert current()==(str(newroot),'2.0.0.1121')
limit=time.monotonic()+10
while not (newroot/'resumed.txt').exists():assert time.monotonic()<limit;time.sleep(.05)
case('same-version-not-reinstalled',new,'2.0.0.1121',0);assert current()[0]==str(newroot)
case('health-failure-retains-working-version',bad,'2.0.0.1122',12);assert current()==(str(newroot),'2.0.0.1121')
run(subprocess.list2cmdline([str(oldroot/'卸载测试版.exe'),'/S'])+' _?='+str(oldroot))
run(subprocess.list2cmdline([str(newroot/'卸载测试版.exe'),'/S'])+' _?='+str(newroot))
assert sentinel.exists()
result=dict(passed=True,checks=checks,scope='test-only local feed; real helper, PE/hash checks, NSIS health gate, parent wait, restart and retained report')
(root/'result.json').write_text(json.dumps(result,indent=2));print(json.dumps(result))
