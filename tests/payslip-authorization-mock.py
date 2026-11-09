"""Anonymous account observation fixture; only loopback HTTP, no mail transport."""
import importlib.util
import json
import os
import time
from pathlib import Path
from urllib.parse import urlsplit

spec=importlib.util.spec_from_file_location('account_fixture',Path(__file__).with_name('payslip-account-mock.py'))
base=importlib.util.module_from_spec(spec);spec.loader.exec_module(base)
control_file=Path(os.environ['PAYSLIP_AUTH_CONTROL'])
def control():return json.loads(control_file.read_bytes())

class Handler(base.Handler):
    def do_POST(self):
        if self.path=='/api/v2/refresh' and control().get('refreshError'):
            self.rfile.read(int(self.headers.get('Content-Length',0)));self.reply(503,{'code':'service_unavailable'});return
        if self.path=='/api/v2/refresh' and control().get('deviceChanged'):
            self.rfile.read(int(self.headers.get('Content-Length',0)));base.tokens['B'*43]='13900000001'
            self.reply(200,{'status':'active','can_use':True,'access_token':'B'*43,'refresh_token':'T'*43,'token_type':'Bearer','device_id':'22222222-2222-4222-8222-222222222222','expires_in':900});return
        super().do_POST()
    def do_GET(self):
        if urlsplit(self.path).path!='/api/v2/session':super().do_GET();return
        phone=base.tokens.get(self.headers.get('Authorization','').removeprefix('Bearer '))
        if not phone:self.reply(401,{'code':'session_invalid'});return
        setting=control();mode=setting.get('mode','normal')
        data={'account_id':'anonymous-owner','username':phone,'status':'active','can_start_work':True,
              'server_time':base.stamp(),'authorization_revision':1,'device_limit':2,'devices':[],
              'entitlement':{'starts_at':None,'expires_at':base.stamp(3600),'modules':['purchase-sales-invoices']}}
        if mode=='owner_changed':data['account_id']='other-anonymous-owner'
        if mode=='revision_changed':data['authorization_revision']=2
        if mode=='revision_missing':del data['authorization_revision']
        if mode=='revision_invalid':data['authorization_revision']='01'
        if mode=='revision_empty':data['authorization_revision']=''
        if mode=='revision_null':data['authorization_revision']=None
        if mode=='revision_float':data['authorization_revision']=1.5
        if mode=='revision_unsafe':data['authorization_revision']=9007199254740992
        if mode=='modules_changed':data['entitlement']['modules'].append('financial-statements')
        if mode=='modules_invalid':data['entitlement']['modules'].append(7)
        if mode=='module_removed':data['entitlement']['modules']=['smart-tax']
        if mode=='invalid_response':data['server_time']='invalid-date'
        if mode=='expired':data['entitlement']['expires_at']=data['server_time']
        if mode=='short_window':data['entitlement']['expires_at']=base.stamp(1)
        if mode=='initial_short_window':data['entitlement']['expires_at']=base.stamp(2)
        base.record(meReceived=base.events.get('meReceived',0)+1)
        if setting.get('delayMs'):time.sleep(setting['delayMs']/1000)
        self.reply(200,data)

base.record(meReceived=0)
server=base.Server(('127.0.0.1',0),Handler)
print('http://127.0.0.1:%d'%server.server_address[1],flush=True)
server.serve_forever()
