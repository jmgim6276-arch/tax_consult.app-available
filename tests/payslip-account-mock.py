"""Anonymous loopback protocol fixture. Never connects to an SMTP service."""
import datetime as dt
import hashlib
import io
import json
import os
import threading
import time
from email.parser import BytesParser
from email.policy import default
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import parse_qs, urlsplit

events = {'holdStarted': 0, 'redirectTargetCalls': 0}
events_file = Path(os.environ['PAYSLIP_MOCK_EVENTS'])
lock = threading.Lock()
tokens = {}


def record(**values):
    with lock:
        events.update(values)
        temporary = events_file.with_suffix('.tmp')
        temporary.write_bytes(json.dumps(events).encode('utf8'))
        os.replace(temporary, events_file)


def stamp(offset=0):
    return (dt.datetime.now(dt.timezone.utc)+dt.timedelta(seconds=offset)).strftime('%Y-%m-%dT%H:%M:%SZ')


class Server(ThreadingHTTPServer):
    daemon_threads = True
    def handle_error(self, request, client_address):
        pass


class Handler(BaseHTTPRequestHandler):
    protocol_version = 'HTTP/1.1'
    def log_message(self, *_):
        pass

    def reply(self, status, data, headers=None):
        encoded = data if isinstance(data, bytes) else json.dumps(data, ensure_ascii=False).encode('utf8')
        self.send_response(status)
        for key, value in (headers or {}).items(): self.send_header(key, value)
        self.send_header('Content-Type', 'application/json; charset=utf-8')
        self.send_header('Content-Length', str(len(encoded)))
        self.end_headers()
        try: self.wfile.write(encoded)
        except (BrokenPipeError, ConnectionResetError): pass

    def do_POST(self):
        length = int(self.headers.get('Content-Length', 0))
        data = json.loads(self.rfile.read(length) or b'{}')
        if self.path == '/api/v2/login':
            phone = data['phone']
            if phone.endswith('2'):
                self.reply(200, {'status': 'expired', 'can_use': False})
                return
            token = ('C' if phone.endswith('1') else 'A')*43
            tokens[token] = phone
            self.reply(200, {'status': 'active', 'can_use': True, 'access_token': token,
                             'refresh_token': 'R'*43, 'token_type': 'Bearer',
                             'device_id': '11111111-1111-4111-8111-111111111111',
                             'expires_in': 1 if phone.endswith('1') else 900})
        elif self.path == '/api/v2/support/login':
            self.reply(200, {'scope': 'support', 'support_token': 'S'*43, 'expires_in': 900,
                             'account': {'username': data['phone'], 'account_id': 'anonymous-owner',
                                         'status': 'expired', 'can_start_work': False}})
        elif self.path in ('/api/v2/logout', '/api/v2/support/logout'):
            self.reply(200, {})
        elif self.path == '/api/v2/refresh':
            tokens['B'*43] = '13900000001'
            self.reply(200, {'status': 'active', 'can_use': True, 'access_token': 'B'*43,
                             'refresh_token': 'T'*43, 'token_type': 'Bearer', 'expires_in': 900,
                             'device_id': '11111111-1111-4111-8111-111111111111'})
        else:
            self.reply(200, {'received': True})

    def do_GET(self):
        parsed = urlsplit(self.path)
        token = self.headers.get('Authorization', '').removeprefix('Bearer ')
        if parsed.path == '/api/v2/session':
            phone = tokens.get(token)
            if not phone: self.reply(401, {'code': 'session_invalid'}); return
            self.reply(200, {'account_id': 'anonymous-owner', 'username': phone, 'status': 'active',
                             'can_start_work': True, 'server_time': stamp(), 'authorization_revision': '1',
                             'expires_at': stamp(3600), 'device_limit': 2, 'devices': [],
                             'entitlement': {'starts_at': None, 'expires_at': stamp(3600),
                                             'modules': ['purchase-sales-invoices']}})
        elif parsed.path == '/redirect-target':
            record(redirectTargetCalls=events['redirectTargetCalls']+1)
            self.reply(200, {})
        elif parsed.path == '/api/v2/payroll-mail/status':
            self.reply(200, {'apiVersion': 1, 'available': False, 'canSend': False,
                             'senderState': 'unconfigured', 'senderAddress': None, 'senderRevision': None})
        else:
            cursor = parse_qs(parsed.query).get('cursor', [''])[0]
            if cursor == 'hold':
                record(holdStarted=events['holdStarted']+1)
                time.sleep(4)
            if cursor == 'redirect': self.reply(307, {}, {'Location': '/redirect-target'})
            elif cursor == 'oversize': self.reply(200, b'{' + b'x'*17000 + b'}')
            else: self.reply(200, {'batchId': '11111111-1111-4111-8111-111111111111'})

    def do_PUT(self):
        length = int(self.headers.get('Content-Length', 0))
        if length > 300000: self.reply(413, {}); return
        body = self.rfile.read(length)
        document = BytesParser(policy=default).parsebytes(
            ('Content-Type: '+self.headers['Content-Type']+'\r\nMIME-Version: 1.0\r\n\r\n').encode('ascii')+body)
        parts = {p.get_param('name', header='Content-Disposition'): p.get_payload(decode=True)
                 for p in document.iter_parts()}
        if set(parts) != {'metadata', 'attachment'}: self.reply(400, {}); return
        metadata = json.loads(parts['metadata'])
        attachment = parts['attachment']
        digest = hashlib.sha256(attachment).hexdigest()
        if metadata['bytes'] != len(attachment) or metadata['sha256'] != digest:
            self.reply(422, {}); return
        record(uploadBytes=len(attachment), uploadSha256=digest)
        self.reply(201, {'sourceRow': metadata['sourceRow'], 'itemState': 'uploaded'})


if __name__ == '__main__':
    record()
    server = Server(('127.0.0.1', 0), Handler)
    print('http://127.0.0.1:%d' % server.server_address[1], flush=True)
    server.serve_forever()
