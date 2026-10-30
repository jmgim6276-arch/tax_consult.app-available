import importlib.util
import json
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
