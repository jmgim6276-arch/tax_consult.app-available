"""Machine-local rehearsal launcher. No production endpoint or test-control route."""
import argparse
import atexit
import ctypes
from ctypes import wintypes
import hashlib
import json
import os
from pathlib import Path
import secrets
import socket
import subprocess
import sys
import time
from wsgiref.simple_server import make_server, WSGIRequestHandler

PORT = 18787


def sha(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def verify(package):
    manifest = json.loads((package / 'manifest.json').read_text(encoding='utf-8'))
    for entry in manifest['files']:
        path = (package / entry['path']).resolve()
        if package not in path.parents or path.stat().st_size != entry['bytes'] or sha(path) != entry['sha256']:
            raise RuntimeError('Package differs: ' + entry['path'])
    if manifest['accountOrigin'] != f'http://127.0.0.1:{PORT}' or not manifest['internalOnly']:
        raise RuntimeError('This launcher only supports the isolated loopback rehearsal')
    print('PASS package files', len(manifest['files']), 'source', manifest['sourceCommit'], flush=True)
    return manifest


def protect(path):
    import csv
    import re
    result = subprocess.check_output(['whoami', '/user', '/fo', 'csv', '/nh'], text=True)
    sid = next(value for row in csv.reader(result.splitlines()) for value in row if re.fullmatch(r'S-1-[0-9-]+', value))
    subprocess.run(['icacls', str(path), '/inheritance:r', '/grant:r', f'*{sid}:(OI)(CI)F'], capture_output=True, check=True)


def configure(package, state):
    sys.path.insert(0, str(package / 'service/account-service'))
    private = json.loads((state / 'service.private.json').read_text(encoding='utf-8'))
    os.environ.update(DJANGO_SETTINGS_MODULE='account_service.settings', SYY_ACCOUNT_DEBUG='1',
                      SYY_ACCOUNT_SECRET_KEY=private['secret'], SYY_ACCOUNT_DB_PATH=str(state / 'isolated.sqlite3'),
                      SYY_ACCOUNT_ALLOWED_HOSTS='127.0.0.1,localhost')
    import django
    django.setup()


def server_python():
    # Windows venv python.exe is a redirector with a different PID from Python.
    # Execute the real interpreter so the post-bind PID and owned handle match.
    interpreter = Path(getattr(sys, '_base_executable', sys.executable)).resolve()
    if not interpreter.is_file():
        raise RuntimeError('The real Python interpreter could not be located')
    return str(interpreter)


def wrap_local_application(application):
    from django.contrib.staticfiles.handlers import StaticFilesHandler
    return StaticFilesHandler(application)


def wait_service(server, state, nonce):
    ready = state / 'ready.private.json'
    for _ in range(100):
        if server.poll() is not None:
            raise RuntimeError('Owned local service failed; see external server.log')
        try:
            record = json.loads(ready.read_text(encoding='utf-8'))
            if record == {'pid': server.pid, 'nonce': nonce, 'port': PORT} and server.poll() is None:
                return
        except (OSError, ValueError):
            pass
        time.sleep(.1)
    raise RuntimeError('Owned local service startup timed out')


def monitor_children(server, client, smoke_seconds=None):
    deadline = time.monotonic() + smoke_seconds if smoke_seconds else None
    while client.poll() is None:
        if server.poll() is not None:
            client.terminate(); client.wait(timeout=15)
            raise RuntimeError('Owned local service exited; only its owned client was stopped')
        if deadline is not None and time.monotonic() >= deadline:
            client.terminate(); client.wait(timeout=15)
            return
        time.sleep(.1)
    if client.returncode:
        raise RuntimeError('Client exited unsuccessfully')
    if deadline is not None and time.monotonic() < deadline:
        raise RuntimeError('Actual customer executable exited during startup smoke')


class ChildJob:
    """Windows terminates only these owned children when the launcher closes."""
    def __init__(self):
        from ctypes import c_size_t, c_ulonglong, c_longlong
        class Limits(ctypes.Structure):
            _fields_ = [('process_time', c_longlong), ('job_time', c_longlong), ('flags', wintypes.DWORD),
                        ('min_working', c_size_t), ('max_working', c_size_t), ('processes', wintypes.DWORD),
                        ('affinity', c_size_t), ('priority', wintypes.DWORD), ('scheduling', wintypes.DWORD)]
        class Extended(ctypes.Structure):
            _fields_ = [('basic', Limits), ('io', c_ulonglong * 6), ('process_memory', c_size_t),
                        ('job_memory', c_size_t), ('peak_process', c_size_t), ('peak_job', c_size_t)]
        self.api = ctypes.WinDLL('kernel32', use_last_error=True)
        self.api.CreateJobObjectW.restype = wintypes.HANDLE
        self.api.SetInformationJobObject.argtypes = [wintypes.HANDLE, ctypes.c_int, ctypes.c_void_p, wintypes.DWORD]
        self.api.AssignProcessToJobObject.argtypes = [wintypes.HANDLE, wintypes.HANDLE]
        self.api.CloseHandle.argtypes = [wintypes.HANDLE]
        self.handle = self.api.CreateJobObjectW(None, None)
        info = Extended(); info.basic.flags = 0x2000
        if not self.handle or not self.api.SetInformationJobObject(self.handle, 9, ctypes.byref(info), ctypes.sizeof(info)):
            raise ctypes.WinError(ctypes.get_last_error())
        atexit.register(self.close)

    def add(self, process):
        if not self.api.AssignProcessToJobObject(self.handle, int(process._handle)):
            process.terminate(); process.wait(timeout=10)
            raise ctypes.WinError(ctypes.get_last_error())

    def close(self):
        if self.handle:
            self.api.CloseHandle(self.handle); self.handle = None


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--package', type=Path, required=True)
    parser.add_argument('--state', type=Path)
    parser.add_argument('--verify', action='store_true')
    parser.add_argument('--serve', action='store_true', help=argparse.SUPPRESS)
    parser.add_argument('--python-site', type=Path, help=argparse.SUPPRESS)
    parser.add_argument('--smoke-seconds', type=int, help=argparse.SUPPRESS)
    args = parser.parse_args()
    package = args.package.resolve()
    if args.serve:
        if args.python_site:
            sys.path.insert(0, str(args.python_site.resolve()))
        configure(package, args.state.resolve())
        from account_service.wsgi import application
        class QuietHandler(WSGIRequestHandler):
            def log_message(self, format, *args):
                pass
        with make_server('127.0.0.1', PORT, wrap_local_application(application), handler_class=QuietHandler) as server:
            nonce = os.environ.pop('SYY_CUSTOMER_V2_READY_NONCE', '')
            if not nonce:
                raise RuntimeError('Owned readiness nonce is required')
            state = args.state.resolve()
            temporary = state / f'ready.{os.getpid()}.tmp'
            temporary.write_text(json.dumps({'pid': os.getpid(), 'nonce': nonce, 'port': PORT}), encoding='utf-8')
            temporary.replace(state / 'ready.private.json')
            server.serve_forever()
        return
    manifest = verify(package)
    if args.verify:
        return
    if not args.state:
        raise RuntimeError('An external protected local state directory is required')
    state = args.state.resolve()
    if package == state or package in state.parents:
        raise RuntimeError('Private state must remain outside the package')
    state.mkdir(parents=True, exist_ok=True); protect(state)
    import msvcrt
    lock = (state / 'launcher.lock').open('a+b')
    lock.seek(0); lock.write(b'0'); lock.flush(); lock.seek(0)
    try:
        msvcrt.locking(lock.fileno(), msvcrt.LK_NBLCK, 1)
    except OSError:
        raise RuntimeError('This local rehearsal is already running; return to its window') from None
    with socket.socket() as probe:
        probe.setsockopt(socket.SOL_SOCKET, socket.SO_EXCLUSIVEADDRUSE, 1)
        try:
            probe.bind(('127.0.0.1', PORT))
        except OSError:
            raise RuntimeError(f'Loopback port {PORT} is occupied. No existing process was stopped.') from None
    credential = state / 'service.private.json'
    database = state / 'isolated.sqlite3'
    if database.exists() != credential.exists():
        raise RuntimeError('Existing local database/credential pair is incomplete; preserve it for investigation')
    if not credential.exists():
        credential.write_text(json.dumps({'secret': secrets.token_urlsafe(48), 'username': 'local-owner',
                                           'password': secrets.token_urlsafe(24)}), encoding='utf-8')
    configure(package, state)
    from django.core.management import call_command
    from django.contrib.auth import get_user_model
    from django.db import connections
    call_command('migrate', interactive=False, verbosity=0)
    call_command('configure_customer_roles', verbosity=0)
    private = json.loads(credential.read_text(encoding='utf-8'))
    if not get_user_model().objects.filter(username=private['username']).exists():
        if get_user_model().objects.exists():
            raise RuntimeError('Existing state has no recorded owner; credentials were not reset')
        get_user_model().objects.create_superuser(private['username'], password=private['password'])
    connections.close_all()
    print('INTERNAL LOOPBACK ONLY. Production target scm.uf-tree.com is not used.', flush=True)
    print(f'Admin: http://127.0.0.1:{PORT}/admin/ ; private credentials: {credential}', flush=True)
    print('Closing the application ends only this launcher-owned local service. Trial and customer records persist.', flush=True)
    job = ChildJob(); server = client = None
    nonce = secrets.token_hex(32)
    ready = state / 'ready.private.json'
    ready.unlink(missing_ok=True)
    try:
        with (state / 'server.log').open('ab') as log:
            import django
            python_site = str(Path(django.__file__).resolve().parent.parent)
            server = subprocess.Popen([server_python(), str(Path(__file__).resolve()), '--package', str(package), '--state', str(state), '--serve', '--python-site', python_site],
                                      stdout=log, stderr=log, env=dict(os.environ, SYY_CUSTOMER_V2_READY_NONCE=nonce),
                                      creationflags=subprocess.CREATE_NO_WINDOW)
            job.add(server)
            wait_service(server, state, nonce)
            program = package / 'program'
            env = {key: value for key, value in os.environ.items() if not key.startswith('SYY_ACCOUNT_') and key != 'DJANGO_SETTINGS_MODULE'}
            env.update(QT_QPA_PLATFORM_PLUGIN_PATH=str(program / 'platforms'), QT_OPENGL='software')
            if server.poll() is not None:
                raise RuntimeError('Owned service exited before the client could start')
            client = subprocess.Popen([str(program / 'caishui-ui-shell.exe')], cwd=program, env=env)
            job.add(client)
            print('Owned service PID', server.pid, 'client PID', client.pid, 'source', manifest['sourceCommit'], flush=True)
            monitor_children(server, client, args.smoke_seconds)
            print('Owned client exit', client.returncode, flush=True)
    finally:
        for process in (client, server):
            if process is not None and process.poll() is None:
                process.terminate(); process.wait(timeout=15)
        job.close()
        try:
            if json.loads(ready.read_text(encoding='utf-8')).get('nonce') == nonce:
                ready.unlink()
        except (OSError, ValueError):
            pass
        verify(package)


if __name__ == '__main__':
    main()
