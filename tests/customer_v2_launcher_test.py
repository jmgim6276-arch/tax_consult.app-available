import importlib.util
import json
import subprocess
from pathlib import Path
import tempfile
import threading
import unittest
from unittest.mock import patch
from wsgiref.simple_server import make_server, WSGIRequestHandler

SPEC = importlib.util.spec_from_file_location('customer_v2_launch', Path(__file__).resolve().parents[1]/'scripts/customer-v2-launch.py')
launch = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(launch)


class LauncherReadinessTests(unittest.TestCase):
    def test_server_interpreter_pid_is_the_owned_process_pid(self):
        import django
        code = 'import sys,os,json;sys.path.insert(0,sys.argv[1]);import django;print(json.dumps({"pid":os.getpid(),"version":django.get_version()}))'
        process = subprocess.Popen([launch.server_python(),'-c',code,str(Path(django.__file__).resolve().parent.parent)],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
        output, error = process.communicate(timeout=15)
        self.assertEqual(process.returncode,0)
        record = json.loads(output)
        self.assertEqual(record['pid'],process.pid,'venv redirector PID must not be mistaken for the bound service PID')
        self.assertEqual(record['version'],django.get_version())

    def test_local_wrapper_serves_real_django_admin_css(self):
        import django
        code = '''import sys,importlib.util,threading,urllib.request
from pathlib import Path
sys.path.insert(0,sys.argv[1])
import django
from django.conf import settings
settings.configure(DEBUG=True,SECRET_KEY='isolated-test-only',STATIC_URL='/static/',INSTALLED_APPS=['django.contrib.staticfiles'],STATICFILES_DIRS=[str(Path(django.__file__).parent/'contrib/admin/static')])
django.setup()
spec=importlib.util.spec_from_file_location('launch',sys.argv[2]);launch=importlib.util.module_from_spec(spec);spec.loader.exec_module(launch)
def fallback(environ,start):
    start('404 Not Found',[('Content-Type','text/plain')]);return [b'no static route']
from wsgiref.simple_server import make_server,WSGIRequestHandler
class Quiet(WSGIRequestHandler):
    def log_message(self,*args):pass
with make_server('127.0.0.1',0,launch.wrap_local_application(fallback),handler_class=Quiet) as server:
    thread=threading.Thread(target=server.handle_request);thread.start()
    try:
        with urllib.request.urlopen('http://127.0.0.1:'+str(server.server_port)+'/static/admin/css/base.css',timeout=5) as response:
            assert response.status==200 and len(response.read())>1000
    finally:thread.join(timeout=5)
'''
        result=subprocess.run([launch.server_python(),'-c',code,str(Path(django.__file__).resolve().parent.parent),str(Path(launch.__file__))],capture_output=True,timeout=15)
        self.assertEqual(result.returncode,0,result.stderr.decode('utf-8','replace')[-1200:])

    def test_foreign_health_200_cannot_prove_owned_child_bound(self):
        class Quiet(WSGIRequestHandler):
            def log_message(self, *args):
                pass
        requests = []
        def foreign(environ, start):
            requests.append(environ['PATH_INFO'])
            start('200 OK', [('Content-Type','text/plain')])
            return [b'foreign service']
        class DelayedFailingChild:
            pid = 10001
            polls = 0
            def poll(self):
                self.polls += 1
                return None if self.polls < 3 else 1
        with make_server('127.0.0.1', 0, foreign, handler_class=Quiet) as server, tempfile.TemporaryDirectory() as state:
            thread = threading.Thread(target=server.serve_forever, daemon=True); thread.start()
            try:
                with patch.object(launch, 'PORT', server.server_port):
                    with self.assertRaises(RuntimeError):
                        launch.wait_service(DelayedFailingChild(), Path(state), 'owned-nonce')
            finally:
                server.shutdown(); thread.join(timeout=5)
        self.assertEqual(requests, [])

    def test_ready_file_requires_this_pid_nonce_and_port(self):
        class Child:
            pid = 10002
            def poll(self):
                return None
        with tempfile.TemporaryDirectory() as state:
            path = Path(state)/'ready.private.json'
            for invalid in ({'pid':10003,'nonce':'mine','port':launch.PORT},
                            {'pid':10002,'nonce':'previous-launch','port':launch.PORT},
                            {'pid':10002,'nonce':'mine','port':launch.PORT+1}):
                path.write_text(json.dumps(invalid),encoding='utf-8')
                with patch.object(launch.time,'sleep'):
                    with self.assertRaises(RuntimeError):
                        launch.wait_service(Child(),Path(state),'mine')
            path.write_text(json.dumps({'pid':10002,'nonce':'mine','port':launch.PORT}),encoding='utf-8')
            launch.wait_service(Child(),Path(state),'mine')

    def test_service_exit_stops_only_owned_client_and_fails(self):
        class Service:
            def poll(self):
                return 1
        class Client:
            stopped = False
            def poll(self):
                return None
            def terminate(self):
                self.stopped = True
            def wait(self, timeout):
                self.timeout = timeout
        client = Client()
        with self.assertRaisesRegex(RuntimeError,'Owned local service exited'):
            launch.monitor_children(Service(),client)
        self.assertTrue(client.stopped)
        self.assertEqual(client.timeout,15)

    def test_successful_early_process_exit_is_not_startup_smoke_success(self):
        class Service:
            def poll(self):
                return None
        class Client:
            returncode = 0
            def poll(self):
                return 0
        with self.assertRaisesRegex(RuntimeError,'exited during startup smoke'):
            launch.monitor_children(Service(),Client(),10)


if __name__ == '__main__':
    unittest.main()
