"""Issue105: actual Qt/WinHTTP/DPAPI + isolated canonical account-service.

The private control file belongs only to this test WSGI wrapper, never product
routes. No production domain, database, credentials or financial files are used.
"""
import argparse
from datetime import timedelta
import io
import json
import os
from pathlib import Path
import secrets
import shutil
import socket
import subprocess
import sys
import time
import uuid
from wsgiref.simple_server import make_server, WSGIRequestHandler

from backend_test_support import protect_directory

PAYROLL_STATUS_PATH = '/api/v2/payroll-mail/status'


def request_fields_allowed(path, method, body, has_query, allowed, readonly_paths):
    if path not in allowed:
        return False
    if path in readonly_paths and (method != 'GET' or body or has_query):
        return False
    if body:
        try:
            data = json.loads(body)
        except (ValueError, UnicodeError):
            return False
        return isinstance(data, dict) and not (set(data) - allowed[path])
    return True


def configure(source, state):
    sys.path.insert(0, str(source / 'account-service'))
    os.environ.update(DJANGO_SETTINGS_MODULE='account_service.settings', SYY_ACCOUNT_DEBUG='1',
                      SYY_ACCOUNT_DB_PATH=str(state / 'isolated.sqlite3'))
    import django
    django.setup()


def fixture_data(state, port):
    from django.core.management import call_command
    from django.contrib.auth import get_user_model
    from django.db import connections
    from django.utils import timezone
    from accounts import customer_service as service
    from accounts.models import CustomerAccess
    call_command('migrate', interactive=False, verbosity=0)
    owner = get_user_model().objects.create_superuser('synthetic-v2-owner', password=secrets.token_urlsafe(30))
    from contentcatalog.models import ContentDraft
    from contentcatalog import services as content_services
    for key, kind in (("support-config", "support"), ("help-fixture", "help")):
        draft = ContentDraft.objects.create(key=key, kind=kind, title="Synthetic content",
            source="Synthetic content protocol fixture", document={"contactText": "Synthetic " + key})
        fingerprint = content_services.snapshot(draft)[2]
        content_services.review(owner, draft.pk, fingerprint, "Synthetic review")
        content_services.publish(owner, draft.pk, fingerprint, "Synthetic publication")
    data = {'origin': f'http://127.0.0.1:{port}', 'evidence': str(state),
            'active': {'username': '13900000001', 'password': '1'},
            'long': {'username': '13900000002'}, 'denials': []}
    for index, name in enumerate(('expired', 'not_started', 'pending', 'disabled', 'staff', 'full', 'loss', 'reregister', 'legacy', 'replay', 'remember', 'flow'), start=10):
        phone, password = f'1390000{index:04}', secrets.token_urlsafe(30)
        data[name] = {'username': phone, 'password': password}
        if name == 'staff':
            get_user_model().objects.create_user(phone, password=password, is_staff=True)
        elif name == 'legacy':
            user = get_user_model().objects.create_user(phone, password=password)
            CustomerAccess.objects.create(user=user, status='active', trial_consumed=True)
        else:
            service.register(phone, password)
            access = CustomerAccess.objects.get(user__username=phone)
            if name == 'expired':
                access.expires_at = timezone.now() - timedelta(seconds=1)
            elif name == 'not_started':
                access.starts_at = timezone.now() + timedelta(hours=1)
            elif name in ('pending', 'disabled'):
                access.status = name
            elif name == 'reregister':
                service.operate(owner, access.pk, 'grant', uuid.uuid4(), '匿名正式开通',
                                starts_at=timezone.now(), expires_at=timezone.now() + timedelta(days=30))
                service.operate(owner, access.pk, 'delete_login', uuid.uuid4(), '匿名忘记密码')
                continue
            elif name == 'replay':
                response = service.login(phone, password, uuid.uuid4(), secrets.token_urlsafe(32), 'Synthetic replay', '0.4.0.1030')
                service.refresh(response['refresh_token'])
                data['consumed_refresh'] = response['refresh_token']
            access.save()
        if name in ('expired', 'not_started', 'pending', 'disabled', 'staff'):
            data['denials'].append({'case': name, 'username': phone, 'password': password})
    connections.close_all()
    return data


def serve(state, port):
    from account_service.wsgi import application
    from accounts import customer_service as service
    from accounts.models import CustomerAccess
    from django.contrib.auth import get_user_model
    from django.utils import timezone
    observed = {'requests': 0, 'unknown_json_fields': False, 'financial_marker_sent': False,
                'paths': [], 'refresh_requests': 0, 'dropped_refresh_responses': 0, 'logged_values': False,
                'payroll_status_requests': []}
    allowed = {'/api/v2/register': {'phone', 'password'},
               '/api/v2/login': {'phone', 'password', 'installation_id', 'device_secret', 'device_name', 'client_version'},
               '/api/v2/refresh': {'refresh_token'}, '/api/v2/logout': set(), '/api/v2/session': set(),
               '/api/v2/support/login': {'phone', 'password'}, '/api/v2/support/logout': set(),
               '/api/v2/feedback': {'submission_id', 'content'}}
    from contentcatalog.models import ContentPublication
    content_paths = {'/api/v2/content/public', '/api/v2/content/manifest'} | {
        '/api/v2/content/versions/' + str(pk) for pk in ContentPublication.objects.values_list('pk', flat=True)}
    allowed.update({path: set() for path in content_paths})
    allowed[PAYROLL_STATUS_PATH] = set()
    readonly_paths = content_paths | {PAYROLL_STATUS_PATH}
    drop_refresh = False
    drop_feedback = False
    fail_session = None
    lifecycle_network = False
    fail_manifest = False

    def boundary(environ, start_response):
        nonlocal drop_refresh, drop_feedback, fail_session, lifecycle_network, fail_manifest
        control = state / 'control.private.json'
        if control.exists():
            command = json.loads(control.read_text(encoding='utf-8')); control.unlink()
            action = command['action']
            if action == 'lifecycle_network':
                lifecycle_network = True
            elif action == 'drop_refresh':
                drop_refresh = True
            elif action == 'fail_manifest':
                fail_manifest = True
            elif action in ('fail_session_503', 'fail_session_json'):
                fail_session = action
            elif action == 'drop_feedback':
                drop_feedback = True
            else:
                access = CustomerAccess.objects.get(user__username=command['phone'])
                actor = get_user_model().objects.get(username='synthetic-v2-owner')
                if action == 'expire':
                    CustomerAccess.objects.filter(pk=access.pk).update(expires_at=timezone.now()-timedelta(seconds=1))
                else:
                    args = {'device_id': command['device_id']} if action == 'release' else {}
                    if action == 'grant':
                        args = {'starts_at': timezone.now(), 'expires_at': timezone.now()+timedelta(days=30)}
                    service.operate(actor, access.pk, 'confirm_registration' if action == 'confirm' else action,
                                    uuid.uuid4(), '匿名桌面联调操作', **args)
        # Independent UI lifecycle suite uses a separate synthetic client network.
        # Production IP/phone throttles remain enabled and unchanged.
        if lifecycle_network:
            environ['REMOTE_ADDR'] = '127.0.0.2'
        path = environ.get('PATH_INFO', '')
        length = int(environ.get('CONTENT_LENGTH') or 0)
        body = environ['wsgi.input'].read(length) if length else b''
        environ['wsgi.input'] = io.BytesIO(body)
        observed['requests'] += 1
        if path not in observed['paths']:
            observed['paths'].append(path)
        method = environ.get('REQUEST_METHOD')
        has_query = bool(environ.get('QUERY_STRING'))
        observed['unknown_json_fields'] |= not request_fields_allowed(path, method, body, has_query, allowed, readonly_paths)
        if path == PAYROLL_STATUS_PATH:
            observed['payroll_status_requests'].append({'method': method, 'body_bytes': len(body), 'has_query': has_query})
        observed['financial_marker_sent'] |= b'SYNTHETIC_FINANCE_DO_NOT_SEND' in body
        if path == '/api/v2/refresh':
            observed['refresh_requests'] += 1
        if path == '/api/v2/content/manifest' and fail_manifest:
            fail_manifest = False
            start_response('503 Service Unavailable', [('Content-Type', 'application/json')])
            response = [b'{"code":"retry_later"}']
        elif path == '/api/v2/session' and fail_session:
            start_response('503 Service Unavailable' if fail_session == 'fail_session_503' else '200 OK', [('Content-Type', 'application/json')])
            response = [b'{"code":"retry_later"}' if fail_session == 'fail_session_503' else b'not-json']
            fail_session = None
        elif (path == '/api/v2/refresh' and drop_refresh) or (path == '/api/v2/feedback' and drop_feedback):
            if path == '/api/v2/refresh':
                drop_refresh = False
            else:
                drop_feedback = False
            # Apply a real successful rotation but discard its reply, emulating
            # an ambiguous network failure without ever replaying its token.
            result = application(environ, lambda status, headers, exc_info=None: None)
            try:
                list(result)
            finally:
                if hasattr(result, 'close'):
                    result.close()
            if path == '/api/v2/refresh':
                observed['dropped_refresh_responses'] += 1
            start_response('503 Service Unavailable', [('Content-Type', 'application/json')])
            response = [b'{"code":"retry_later"}']
        else:
            response = application(environ, start_response)
        (state / 'network-boundary.json').write_text(json.dumps(observed, indent=2), encoding='utf-8')
        return response

    class QuietHandler(WSGIRequestHandler):
        def log_message(self, format, *args):
            pass
    with make_server('127.0.0.1', port, boundary, handler_class=QuietHandler) as server:
        server.serve_forever()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--service-source', type=Path, required=True)
    parser.add_argument('--test-exe', type=Path)
    parser.add_argument('--qt-bin', type=Path)
    parser.add_argument('--runtime', type=Path)
    parser.add_argument('--synthetic-workbook', type=Path)
    parser.add_argument('--capture-ui', action='store_true')
    parser.add_argument('--capture-set', choices=('all','replacements'), default='all')
    parser.add_argument('--serve', type=int, help=argparse.SUPPRESS)
    parser.add_argument('--state', type=Path, help=argparse.SUPPRESS)
    args = parser.parse_args()
    repo = Path(__file__).resolve().parent.parent
    source = args.service_source.resolve()
    if not (source / 'account-service/accounts/customer_service.py').is_file():
        raise SystemExit('Use the canonical isolated v2 service source')
    if args.serve:
        configure(source, args.state)
        serve(args.state, args.serve)
        return
    if not args.test_exe or not args.qt_bin:
        raise SystemExit('Supply real Qt test executable and Qt bin')
    state = repo / 'build/customer-v2-verification' / uuid.uuid4().hex[:12]
    state.mkdir(parents=True); protect_directory(state)
    os.environ['SYY_ACCOUNT_SECRET_KEY'] = secrets.token_urlsafe(40)
    configure(source, state)
    with socket.socket() as probe:
        probe.bind(('127.0.0.1', 0)); port = probe.getsockname()[1]
    data = fixture_data(state, port)
    data['capture_ui'] = args.capture_ui
    data['capture_set'] = args.capture_set
    if args.runtime and args.synthetic_workbook:
        book = state / 'SYNTHETIC_FINANCE_DO_NOT_SEND.xlsx'
        shutil.copyfile(args.synthetic_workbook, book)
        data.update(workbook=str(book), runtime=str(args.runtime.resolve()))
    credentials = state / 'synthetic.private.json'
    credentials.write_text(json.dumps(data, ensure_ascii=False), encoding='utf-8')
    runtime_path = (str(args.runtime.resolve())+os.pathsep) if args.runtime else ''
    env = dict(os.environ, PATH=str(args.qt_bin.resolve())+os.pathsep+runtime_path+os.environ.get('PATH', ''))
    env['QT_QPA_PLATFORM_PLUGIN_PATH'] = str(args.qt_bin.resolve().parent / 'plugins/platforms')
    env['QT_OPENGL'] = 'software'
    receipt = {'production_database_touched': False, 'customer_financial_files_used': False,
               'scope': 'Qt v2 against isolated canonical service', 'passed': False,
               'service_sha': subprocess.check_output(['git','rev-parse','HEAD'], cwd=source, text=True).strip()}
    server = None
    try:
        with (state / 'server.log').open('w', encoding='utf-8') as log:
            server = subprocess.Popen([sys.executable, str(Path(__file__).resolve()), '--service-source', str(source),
                                       '--serve', str(port), '--state', str(state)], env=env, stdout=log, stderr=log,
                                       creationflags=subprocess.CREATE_NO_WINDOW if os.name=='nt' else 0)
            for _ in range(100):
                try:
                    with socket.create_connection(('127.0.0.1', port), timeout=.2):
                        break
                except OSError:
                    if server.poll() is not None:
                        raise RuntimeError('Isolated server exited; see private server.log')
                    time.sleep(.1)
            else:
                raise RuntimeError('Isolated server startup timeout')
            with (state / 'test.log').open('wb') as test_log:
                result = subprocess.run([str(args.test_exe.resolve()), str(credentials)], env=env, stdout=test_log, stderr=test_log,
                                        timeout=240, creationflags=subprocess.CREATE_NO_WINDOW if os.name=='nt' else 0)
            output = (state / 'test.log').read_text(encoding='utf-8', errors='replace')
            receipt.update(test_exit_code=result.returncode, checks_passed=output.count('PASS:'), checks_failed=output.count('FAIL:'))
            boundary_file = state / 'network-boundary.json'
            observed = json.loads(boundary_file.read_text(encoding='utf-8')) if boundary_file.exists() else {
                'unknown_json_fields': True, 'financial_marker_sent': False}
            receipt.update(json_field_allowlist_verified=not observed['unknown_json_fields'],
                           no_financial_marker_sent=not observed['financial_marker_sent'],
                           payroll_status_requests=observed.get('payroll_status_requests', []),
                           capture_count=len(list(state.glob('*.png'))))
            receipt['content_downloads_observed'] = sum(path.startswith('/api/v2/content/versions/') for path in observed.get('paths', []))
            # paths records distinct URLs, not the number of downloads/cache repairs.
            receipt['passed'] = result.returncode==0 and receipt['json_field_allowlist_verified'] and receipt['no_financial_marker_sent'] and receipt['content_downloads_observed'] == 2
    finally:
        if server is not None:
            server.terminate(); server.wait(timeout=20)
        receipt['isolated_server_stopped'] = True
        (state / 'receipt.json').write_text(json.dumps(receipt, indent=2), encoding='utf-8')
    print('Receipt:', state / 'receipt.json')
    print(json.dumps(receipt, indent=2))
    raise SystemExit(0 if receipt['passed'] else 1)


if __name__ == '__main__':
    main()
