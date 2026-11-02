"""Same-user local03 snapshot into an independent local rehearsal, once only."""
import argparse
from contextlib import closing
import ctypes
from ctypes import wintypes
import hashlib
import importlib.util
import json
import os
import re
from pathlib import Path
import shutil
import secrets
import socket
import sqlite3
import subprocess
import sys
import uuid

SERVICE = '345314934a243a266889b0eebf2c71e75c5444f4'
SCHEMA = '0006_supportsession_device_release_count'
ORIGIN = 'http://127.0.0.1:18787'
NEW_TABLES = {'accounts_customerfeedback', 'accounts_customerfeedbackaction', 'accounts_supportsession'}
METADATA_ADDITIONS = {'django_migrations':3, 'django_content_type':3, 'auth_permission':12}
NEW_MODELS = ('customerfeedback','customerfeedbackaction','supportsession')
NEW_MIGRATIONS = ('0004_customerfeedback_customerfeedbackaction_and_more',
                  '0005_alter_customerfeedback_device_supportsession_and_more', SCHEMA)
EXPECTED_KEYS = {
    'content_types': {('accounts',model) for model in NEW_MODELS},
    'permissions': {('accounts',model,action+'_'+model) for model in NEW_MODELS for action in ('add','change','delete','view')},
    'migrations': {('accounts',name) for name in NEW_MIGRATIONS},
}


class Blob(ctypes.Structure):
    _fields_=[('size',wintypes.DWORD),('data',ctypes.POINTER(ctypes.c_ubyte))]


def dpapi(value, protect=False):
    incoming_buffer=ctypes.create_string_buffer(value)
    incoming=Blob(len(value),ctypes.cast(incoming_buffer,ctypes.POINTER(ctypes.c_ubyte)))
    outgoing=Blob()
    api=ctypes.WinDLL('crypt32',use_last_error=True)
    function=api.CryptProtectData if protect else api.CryptUnprotectData
    function.argtypes=[ctypes.POINTER(Blob),wintypes.LPCWSTR if protect else ctypes.c_void_p,
                       ctypes.c_void_p,ctypes.c_void_p,ctypes.c_void_p,wintypes.DWORD,ctypes.POINTER(Blob)]
    if not function(ctypes.byref(incoming),'Caishui account' if protect else None,None,None,None,1,ctypes.byref(outgoing)):
        raise RuntimeError('Desktop credential cannot be protected/read by this Windows user; preserve it')
    try:
        return ctypes.string_at(outgoing.data,outgoing.size)
    finally:
        ctypes.memset(outgoing.data,0,outgoing.size)
        kernel=ctypes.WinDLL('kernel32',use_last_error=True); kernel.LocalFree.argtypes=[ctypes.c_void_p]; kernel.LocalFree(outgoing.data)


def identity_digest(state):
    try:
        installation=state['installation_id']; secret=state['device_secret']
        valid=(isinstance(state,dict) and state.get('origin')==ORIGIN and state.get('protocol_version')==2
               and isinstance(installation,str) and uuid.UUID(installation).int!=0
               and isinstance(secret,str) and re.fullmatch(r'[A-Za-z0-9_-]{43,128}',secret)
               and not {'password','access_token','support_token'} & state.keys())
        if not valid: raise ValueError('invalid desktop state')
        return hashlib.sha256((ORIGIN+'\0'+str(uuid.UUID(installation))+'\0'+secret).encode()).hexdigest()
    except (KeyError,TypeError,ValueError,AttributeError):
        raise RuntimeError('Desktop credential has an invalid identity or origin; preserve it') from None


def read_desktop_state(path):
    try:
        if not path.is_file() or path.stat().st_size>32768: raise ValueError('missing or too large')
        state=json.loads(dpapi(path.read_bytes()).decode('utf-8')); identity_digest(state); return state
    except (OSError,ValueError,UnicodeError):
        raise RuntimeError('Desktop credential is missing or damaged; preserve it and contact the administrator') from None


def create_desktop_identity(path):
    # This seeds an unregistered installation only, with no account or token.
    state={'origin':ORIGIN,'protocol_version':2,'installation_id':str(uuid.uuid4()),'device_secret':secrets.token_urlsafe(32)}
    encrypted=dpapi(json.dumps(state,separators=(',',':')).encode(),protect=True)
    with path.open('xb') as file: file.write(encrypted)
    return identity_digest(state)


def metadata_keys(db, metadata):
    added_ids={name:{row[0] for row in db.execute('SELECT id FROM '+name)}-{row[0] for row in rows} for name,rows in metadata.items()}
    return {
        'content_types': {tuple(row[1:]) for row in db.execute('SELECT id,app_label,model FROM django_content_type') if row[0] in added_ids['django_content_type']},
        'permissions': {tuple(row[1:]) for row in db.execute('SELECT p.id,c.app_label,c.model,p.codename FROM auth_permission p JOIN django_content_type c ON p.content_type_id=c.id') if row[0] in added_ids['auth_permission']},
        'migrations': {tuple(row[1:]) for row in db.execute('SELECT id,app,name FROM django_migrations') if row[0] in added_ids['django_migrations']},
    }


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest() if path.is_file() else None


def readonly(path):
    return sqlite3.connect(path.resolve().as_uri()+'?mode=ro', uri=True, timeout=5)


def healthy(db):
    return db.execute('PRAGMA integrity_check').fetchone() == ('ok',) and not list(db.execute('PRAGMA foreign_key_check'))


def tables(db):
    return {row[0] for row in db.execute("SELECT name FROM sqlite_master WHERE type='table'")}


def count(db, table):
    return db.execute('SELECT count(*) FROM "'+table.replace('"','""')+'"').fetchone()[0]


def rights(db):
    return db.execute('SELECT user_id,status,starts_at,expires_at,trial_started_at,trial_expires_at,trial_consumed,authorization_kind,registration_state FROM accounts_customeraccess ORDER BY id').fetchall()


def load_base(package):
    spec = importlib.util.spec_from_file_location('customer_login_base', package/'scripts/customer-v2-launch.py')
    module = importlib.util.module_from_spec(spec); spec.loader.exec_module(module)
    return module


def require_port_free(port=18787):
    with socket.socket() as probe:
        if os.name == 'nt':
            probe.setsockopt(socket.SOL_SOCKET, socket.SO_EXCLUSIVEADDRUSE, 1)
        try:
            probe.bind(('127.0.0.1', port))
        except OSError:
            raise RuntimeError('Local port is occupied; no existing process was stopped or state changed') from None


def validate_existing(target):
    record = json.loads((target/'preparation.json').read_text(encoding='utf-8'))
    if record.get('complete') is not True or record.get('service') != SERVICE or record.get('schema') != SCHEMA or record.get('origin') != ORIGIN:
        raise RuntimeError('Existing target preparation is incomplete or has another identity; preserve it')
    recorded={name:{tuple(value) for value in record.get('addedNaturalKeys',{}).get(name,[])} for name in EXPECTED_KEYS}
    if recorded != EXPECTED_KEYS or record.get('metadataNaturalKeysExpected') is not True:
        raise RuntimeError('Existing target metadata seal differs; preserve it')
    desktop=target/'desktop-account/session.dpapi'
    if target.resolve() not in desktop.resolve().parents or record.get('desktopInitialized') is not True:
        raise RuntimeError('Desktop identity seal is incomplete; preserve the existing target')
    expected=record.get('desktopIdentityDigest')
    if not isinstance(expected,str) or not re.fullmatch('[0-9a-f]{64}',expected) or identity_digest(read_desktop_state(desktop))!=expected:
        raise RuntimeError('Desktop installation identity changed; preserve the existing target')
    if not (target/'service.private.json').is_file():
        raise RuntimeError('Existing target credentials are missing; preserve the target')
    with closing(readonly(target/'isolated.sqlite3')) as db:
        if not healthy(db) or not NEW_TABLES.issubset(tables(db)) or not db.execute('SELECT 1 FROM django_migrations WHERE app=? AND name=?',('accounts',SCHEMA)).fetchone():
            raise RuntimeError('Existing target schema/integrity does not match its seal; preserve it')
    return record


def prepare(source, target, desktop_source, migrate, protect, check_port=require_port_free):
    source, target, desktop_source = source.resolve(), target.resolve(), desktop_source.resolve()
    if source == target or source in target.parents or target in source.parents or target in desktop_source.parents:
        raise RuntimeError('Source, destination and original desktop state must be independent')
    if target.exists():
        validate_existing(target)
        return {'reused': True, 'complete': True}
    check_port()
    database, credential = source/'isolated.sqlite3', source/'service.private.json'
    if not database.is_file() or not credential.is_file():
        raise RuntimeError('Original local03 database/credential pair is required; no new owner or trial was created')
    # A source launcher must not be active during a snapshot. This is a read-only
    # share guard; its lock file and database are never created or rewritten.
    import msvcrt
    lock_file = source/'launcher.lock'
    with lock_file.open('rb') as lock:
        msvcrt.locking(lock.fileno(),msvcrt.LK_NBRLCK,1)
        try:
            tracked = [database,credential,desktop_source/'session.dpapi']
            before = [digest(path) for path in tracked]
            stage = target.with_name(target.name+'.preparing-'+uuid.uuid4().hex[:12])
            stage.mkdir(parents=True); protect(stage)
            record = {'complete':False,'origin':ORIGIN,'service':SERVICE,'schema':SCHEMA,'sameUserOnly':True,
                      'sourceDatabaseSha256':before[0],'sourceCredentialsPreserved':False,'originalDesktopUnchanged':False}
            try:
                with closing(readonly(database)) as original, closing(sqlite3.connect(stage/'isolated.sqlite3')) as copied:
                    original.execute('BEGIN')
                    if not healthy(original):
                        raise RuntimeError('Original database integrity failed')
                    names = tables(original)
                    if len(names) != 19 or NEW_TABLES & names or not original.execute('SELECT 1 FROM django_migrations WHERE app=? AND name=?',('accounts','0003_preserve_legacy_entitlements')).fetchone():
                        raise RuntimeError('Source is not the recorded 19-table local03 schema')
                    original.backup(copied)
                    original_counts = {name:count(original,name) for name in names}
                    metadata = {name:original.execute('SELECT * FROM '+name+' ORDER BY id').fetchall() for name in METADATA_ADDITIONS}
                    preserved_rights = rights(original)
                    password_hashes = original.execute('SELECT id,password FROM auth_user ORDER BY id').fetchall()
                    if not healthy(copied) or any(count(copied,name)!=original_counts[name] for name in names):
                        raise RuntimeError('Consistent SQLite backup validation failed')
                shutil.copy2(credential,stage/'service.private.json')
                desktop = stage/'desktop-account'; desktop.mkdir(); protect(desktop)
                if tracked[2].is_file():
                    shutil.copy2(tracked[2],desktop/'session.dpapi')
                    desktop_identity=identity_digest(read_desktop_state(desktop/'session.dpapi'))
                else:
                    desktop_identity=create_desktop_identity(desktop/'session.dpapi')
                record.update(desktopInitialized=True,desktopIdentityDigest=desktop_identity)
                migrate(stage)
                with closing(readonly(stage/'isolated.sqlite3')) as migrated:
                    keys=metadata_keys(migrated,metadata)
                    record.update(originalTablesChecked=len(names),
                                  originalDataCountsPreserved=all(count(migrated,name)==original_counts[name] for name in names if name not in METADATA_ADDITIONS),
                                  originalMetadataRowsPreserved=all(migrated.execute('SELECT * FROM '+name+' WHERE id IN ('+','.join('?' for _ in rows)+') ORDER BY id',[row[0] for row in rows]).fetchall()==rows for name,rows in metadata.items()),
                                  newMetadataCountsExpected=all(count(migrated,name)==original_counts[name]+added for name,added in METADATA_ADDITIONS.items()),
                                  metadataNaturalKeysExpected=keys==EXPECTED_KEYS,
                                  addedNaturalKeys={name:sorted(values) for name,values in keys.items()},
                                  rightsAndTrialPreserved=rights(migrated)==preserved_rights,
                                  passwordHashesPreserved=migrated.execute('SELECT id,password FROM auth_user ORDER BY id').fetchall()==password_hashes,
                                  integrityPassed=healthy(migrated),newSchemaPresent=NEW_TABLES.issubset(tables(migrated)),
                                  sourceCredentialsPreserved=digest(stage/'service.private.json')==before[1],
                                  desktopCredentialCopied=before[2] is not None,
                                  desktopCopyMatches=before[2] is None or digest(desktop/'session.dpapi')==before[2],
                                  originalDesktopUnchanged=[digest(path) for path in tracked]==before)
                required = ('originalDataCountsPreserved','originalMetadataRowsPreserved','newMetadataCountsExpected','metadataNaturalKeysExpected','rightsAndTrialPreserved','passwordHashesPreserved','integrityPassed','newSchemaPresent','sourceCredentialsPreserved','desktopCopyMatches','originalDesktopUnchanged')
                if not all(record[key] for key in required):
                    raise RuntimeError('Snapshot/migration preservation validation failed')
                record['complete']=True
                (stage/'preparation.json').write_text(json.dumps(record,indent=2),encoding='utf-8')
                validate_existing(stage)
                stage.rename(target)  # never overwrite an existing target
                return record
            except Exception:
                (stage/'preparation-failed.json').write_text(json.dumps(record,indent=2),encoding='utf-8')
                raise
        finally:
            lock.seek(0); msvcrt.locking(lock.fileno(),msvcrt.LK_UNLCK,1)


def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--package',type=Path,required=True)
    parser.add_argument('--migration-worker',type=Path,help=argparse.SUPPRESS)
    args=parser.parse_args(); package=args.package.resolve(); base=load_base(package)
    manifest=base.verify(package)
    if manifest.get('serviceCommit') != SERVICE:
        raise RuntimeError('Wrong pinned service for this preparation')
    if args.migration_worker:
        approved=Path(os.environ['LOCALAPPDATA']).resolve()/'CaishuiAnalysis'
        worker=args.migration_worker.resolve()
        if worker.parent != approved.resolve() or not worker.name.startswith('customer-login-rehearsal-20261102.preparing-'):
            raise RuntimeError('Migration worker requires an isolated preparation directory')
        base.configure(package,args.migration_worker.resolve())
        from django.core.management import call_command
        from django.db import connections
        call_command('migrate',interactive=False,verbosity=0); connections.close_all(); return
    root=Path(os.environ['LOCALAPPDATA']).resolve()/'CaishuiAnalysis'
    source=root/'customer-v2-rehearsal-20261030'; target=root/'customer-login-rehearsal-20261102'
    desktop=root/'accounts'/hashlib.sha256(ORIGIN.encode()).hexdigest()
    for path in (source,target,desktop):
        if root.resolve() not in path.resolve().parents:
            raise RuntimeError('Resolved local state escaped the approved application directory')
    def migrate(stage):
        subprocess.run([sys.executable,str(Path(__file__).resolve()),'--package',str(package),'--migration-worker',str(stage)],check=True,timeout=90)
    print(json.dumps(prepare(source,target,desktop,migrate,base.protect),indent=2))


if __name__=='__main__':
    main()
