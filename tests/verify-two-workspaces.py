"""Run two real Qt workspaces against an isolated copy of the v2 Django service."""
from contextlib import closing
import argparse
import json
import os
from pathlib import Path
import socket
import sqlite3
import subprocess
import sys
import tempfile
import time
from urllib.request import Request, urlopen

parser = argparse.ArgumentParser()
parser.add_argument("--service", type=Path, required=True)
parser.add_argument("--probe", type=Path, required=True)
args = parser.parse_args()
manage = args.service.resolve() / "manage.py"
with tempfile.TemporaryDirectory(prefix="two-workspaces-") as tmp:
    root = Path(tmp)
    db = root / "accounts.sqlite3"
    env = dict(os.environ, SYY_ACCOUNT_SECRET_KEY="isolated-acceptance", SYY_ACCOUNT_DEBUG="1",
               SYY_ACCOUNT_DB_PATH=str(db))
    with socket.socket() as port:
        port.bind(("127.0.0.1", 0))
        address = "127.0.0.1:" + str(port.getsockname()[1])
    origin = "http://" + address
    subprocess.run([sys.executable, manage, "migrate", "--noinput", "-v0"], env=env, check=True)
    with subprocess.Popen([sys.executable, manage, "runserver", address, "--noreload"], env=env,
                          stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL) as server:
        try:
            for _ in range(60):
                try:
                    with socket.create_connection(("127.0.0.1", int(address.split(":")[1])), timeout=1):
                        break
                except OSError:
                    time.sleep(.2)
            request = Request(origin + "/api/v2/register", json.dumps(
                dict(phone="13800138000", password="isolated-test")).encode(),
                headers={"Content-Type": "application/json"})
            with urlopen(request, timeout=10) as response:
                assert response.status == 201
            for modes in (("new","new"), ("legacy","new"), ("new","legacy")):
                processes = []
                try:
                    for index, mode in enumerate(modes):
                        marker = root / ("-".join(modes) + str(index))
                        process = subprocess.Popen([args.probe.resolve(), origin, root/"profile", marker, mode])
                        processes.append((process, marker))
                        for _ in range(600):
                            if marker.exists(): break
                            assert process.poll() is None, ("exited before workspace",mode,process.returncode)
                            time.sleep(.1)
                        assert marker.exists(), ("missing workspace", modes,index)
                    assert all(p.poll() is None for p, _ in processes)
                    with closing(sqlite3.connect(db)) as sql:
                        assert sql.execute("select count(*) from accounts_registereddevice").fetchone()[0] == 1
                    for p, marker in processes:
                        marker.with_suffix(".close").touch()
                        assert p.wait(15) == 0
                    print("two live workspaces; one registered device:", *modes, flush=True)
                finally:
                    for p, _ in processes:
                        if p.poll() is None: p.terminate()
                        p.wait()
        finally:
            server.terminate()
