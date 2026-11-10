"""Anonymous in-memory HTTP failure fixture. No SMTP, production account or file."""
import hashlib
import os
import importlib.util
import json
import socket
import time
import uuid
from pathlib import Path
from urllib.parse import urlsplit,parse_qs
from email.parser import BytesParser
from email.policy import default

spec=importlib.util.spec_from_file_location('protocol_fixture',Path(__file__).with_name('payslip-account-mock.py'))
base=importlib.util.module_from_spec(spec);spec.loader.exec_module(base)
batches={}
counters={'starts':0,'uploads':0,'commits':0,'retries':0,'cancels':0,'enqueued':0,'queries':0}

def audit():base.record(**counters)

class Handler(base.Handler):
    def owner(self):return base.tokens.get(self.headers.get('Authorization','').removeprefix('Bearer '))
    def error(self,code,status=409,query=False):self.reply(status,{'error':{'code':code,'queryRequired':query,'retryable':query,'requestId':str(uuid.uuid4())}})
    def lose(self):
        self.close_connection=True
        try:self.connection.shutdown(socket.SHUT_RDWR)
        except OSError:pass
        self.connection.close()
    def snapshot(self,batch,cursor=''):
        counts=dict.fromkeys(('awaitingUpload','uploaded','queued','sending','accepted','failed','cancelled','unknown'),0)
        for row in batch['items'].values():counts[row['state']]+=1
        counts['awaitingUpload']=batch['itemCount']-len(batch['items'])
        state=('needs_review' if counts['unknown'] else 'queued' if counts['queued'] else 'cancelled' if counts['cancelled']==batch['itemCount'] else 'completed' if not(counts['awaitingUpload']+counts['uploaded']) else 'awaiting_upload' if counts['awaitingUpload'] else 'staged')
        rows=sorted(batch['items']);after=int(cursor or 0);shown=[r for r in rows if r>after][:50]
        following=str(shown[-1]) if shown and any(r>shown[-1] for r in rows) else None
        items=[dict(sourceRow=r,**batch['items'][r],cancel_allowed=batch['items'][r]['state'] in ('uploaded','queued'),errorCode=None,updatedAt=base.stamp()) for r in shown]
        return {'batchId':batch['id'],'batchKey':batch['batchKey'],'revision':str(batch['revision']),'senderRevision':'7','displayName':batch['displayName'],'state':state,'complete':not(counts['awaitingUpload']+counts['uploaded']+counts['queued']+counts['sending']),'cancel_allowed':bool(counts['awaitingUpload']+counts['uploaded']+counts['queued']),'counts':counts,'items':items,'nextCursor':following}
    def find(self,identifier,key=False):
        return next((b for b in batches.values() if b['owner']==self.owner() and b['batchKey' if key else 'id']==identifier),None)
    def do_POST(self):
        data=json.loads(self.rfile.read(int(self.headers.get('Content-Length',0))) or b'{}')
        if self.path=='/api/v2/login':
            phone=data['phone'];token=hashlib.sha256(phone.encode()).hexdigest();base.tokens[token]=phone
            self.reply(200,{'status':'active','can_use':True,'access_token':token,'refresh_token':'R'*43,'token_type':'Bearer','device_id':str(uuid.uuid4()),'expires_in':900});return
        if self.path=='/api/v2/logout':self.reply(200,{});return
        if not self.owner():self.error('session_invalid',401);return
        if self.path.endswith('/batches/start'):
            counters['starts']+=1;audit();batch=self.find(data['batchKey'],True)
            if data['displayName']=='hold-start':
                base.record(heldServiceStart=base.events.get('heldServiceStart',0)+1);time.sleep(4)
            if data['displayName']=='long-backoff':
                base.record(longBackoffStarted=base.events.get('longBackoffStarted',0)+1)
                self.reply(429,{'error':{'code':'rate_limited','queryRequired':True,'retryable':True,'requestId':str(uuid.uuid4())}},{'Retry-After':'3600'});return
            if batch is None:
                batch={**data,'owner':self.owner(),'id':str(uuid.uuid4()),'revision':1,'items':{},'operations':{},'committed':False,'drops':set(),'changed_page':False};batches[batch['id']]=batch
            elif batch['payloadSha256']!=data['payloadSha256']:self.error('idempotency_conflict');return
            if batch['displayName'] in ('drop-start','start-unknown-read') and 'start' not in batch['drops']:batch['drops'].add('start');self.lose();return
            self.reply(201,self.snapshot(batch));return
        parts=self.path.split('/');batch=self.find(parts[-2])
        if not batch:self.error('batch_not_found',404);return
        action=parts[-1];counters[{'commit':'commits','retry':'retries','cancel':'cancels'}[action]]+=1;audit()
        operation=(action,data['operationId'])
        if operation in batch['operations']:
            if batch['operations'][operation]!=data:self.error('idempotency_conflict');return
        else:
            if data['expectedRevision']!=str(batch['revision']):self.error('revision_conflict');return
            if action=='commit':
                if len(batch['items'])!=batch['itemCount']:self.error('attachments_incomplete');return
                if not batch['committed']:
                    for row,item in batch['items'].items():
                        item.update(state='failed' if batch['displayName']=='failure' and row==2 else 'unknown' if batch['displayName']=='failure' and row==3 else 'queued',retryAllowed=batch['displayName']=='failure' and row==2)
                    batch['committed']=True;counters['enqueued']+=len(batch['items'])
            elif action=='cancel':
                for item in batch['items'].values():
                    if item['state'] in ('uploaded','queued'):item.update(state='cancelled',retryAllowed=False)
            elif action=='retry':
                rows=data['sourceRows']
                if any(r not in batch['items'] or batch['items'][r]['state']!='failed' or not batch['items'][r]['retryAllowed'] for r in rows):self.error('not_retryable');return
                for row in rows:batch['items'][row].update(state='queued',retryAllowed=False)
                counters['enqueued']+=len(rows)
            batch['operations'][operation]=data;batch['revision']+=1;audit()
        if action=='commit' and (batch['displayName']=='always-unknown' or (batch['displayName'] in ('drop-commit','unknown-read') and 'commit' not in batch['drops'])):
            batch['drops'].add('commit');self.lose();return
        self.reply(202 if action in ('commit','retry') else 200,self.snapshot(batch))
    def do_GET(self):
        parsed=urlsplit(self.path);owner=self.owner()
        if not owner:self.error('session_invalid',401);return
        if parsed.path=='/api/v2/session':
            self.reply(200,{'account_id':'anonymous-'+owner,'username':owner,'status':'active','can_start_work':True,'server_time':base.stamp(),'authorization_revision':'1','expires_at':base.stamp(3600),'device_limit':2,'devices':[],'entitlement':{'starts_at':None,'expires_at':base.stamp(3600),'modules':['purchase-sales-invoices']}});return
        if parsed.path.endswith('/payroll-mail/status'):
            if owner.endswith('8'):
                counters['status404']=counters.get('status404',0)+1;audit()
                self.reply(404,b'<html><body>Not Found</body></html>');return
            configured=not owner.endswith('9')
            self.reply(200,{'apiVersion':1,'available':configured,'canSend':configured,'senderState':'ready' if configured else 'unconfigured','senderAddress':'system@example.invalid' if configured else None,'senderRevision':'7' if configured else None,'permissionsRevision':'1','retryAfterSeconds':None,'limits':{'controlJsonBytes':16384,'maxItemMetadataBytes':16384,'maxItems':1000,'maxAttachmentBytes':100000,'maxBatchBytes':100000000,'idempotencyRetentionSeconds':3600} if configured else None});return
        batch=self.find(parsed.path.split('/')[-1],'/by-key/' in parsed.path)
        if not batch:self.error('batch_not_found',404);return
        counters['queries']+=1;audit();cursor=parse_qs(parsed.query).get('cursor',[''])[0]
        control_path=os.environ.get('PAYSLIP_PIPELINE_CONTROL')
        if control_path:
            control_file=Path(control_path)
            try:control=json.loads(control_file.read_text(encoding='utf8'))
            except (OSError,ValueError):control={}
            if control.get('holdMode')==batch['displayName']:
                control['holdMode']='';control_file.write_text(json.dumps(control),encoding='utf8')
                base.record(heldPipelineQuery=base.events.get('heldPipelineQuery',0)+1);time.sleep(1.2)
        if (batch['displayName']=='unknown-read' and batch['committed']) or batch['displayName']=='start-unknown-read':
            batch['read_failures']=batch.get('read_failures',0)+1
            if batch['read_failures']<=3:self.error('service_unavailable',503,True);return
        if batch['displayName']=='revisions' and cursor and not batch['changed_page']:
            batch['changed_page']=True;batch['revision']+=1;self.error('revision_conflict');return
        self.reply(200,self.snapshot(batch,cursor))
    def do_PUT(self):
        if not self.owner():self.error('session_invalid',401);return
        batch=self.find(self.path.split('/')[-4])
        if not batch:self.error('batch_not_found',404);return
        if batch['displayName'].startswith('hold-upload-'):
            base.record(heldServiceUpload=base.events.get('heldServiceUpload',0)+1);time.sleep(4)
        raw=self.rfile.read(int(self.headers.get('Content-Length',0)))
        document=BytesParser(policy=default).parsebytes(('Content-Type: '+self.headers['Content-Type']+'\r\nMIME-Version: 1.0\r\n\r\n').encode()+raw)
        parts={p.get_param('name',header='Content-Disposition'):p.get_payload(decode=True) for p in document.iter_parts()}
        metadata=json.loads(parts['metadata']);attachment=parts['attachment']
        if len(attachment)!=metadata['bytes'] or hashlib.sha256(attachment).hexdigest()!=metadata['sha256']:self.error('hash_mismatch',422);return
        row=metadata['sourceRow'];counters['uploads']+=1;audit()
        if row not in batch['items']:batch['items'][row]={'state':'uploaded','retryAllowed':False};batch['revision']+=1
        if batch['displayName']=='drop-upload' and 'upload' not in batch['drops']:batch['drops'].add('upload');self.lose();return
        self.reply(201,{'batchId':batch['id'],'sourceRow':row,'itemState':'uploaded','revision':str(batch['revision']),'replayed':False})

audit();server=base.Server(('127.0.0.1',0),Handler)
print('http://127.0.0.1:%d'%server.server_address[1],flush=True)
server.serve_forever()
