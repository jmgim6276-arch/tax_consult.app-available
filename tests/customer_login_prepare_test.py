"""Real SQLite/WAL snapshot, preservation, failure and reuse checks; no user data."""
import importlib.util
from contextlib import closing
import json
from pathlib import Path
import socket
import secrets
import sqlite3
import tempfile
import unittest
import uuid

ROOT=Path(__file__).resolve().parents[1]
spec=importlib.util.spec_from_file_location('customer_login_prepare',ROOT/'scripts/customer-login-prepare.py')
prepare=importlib.util.module_from_spec(spec); spec.loader.exec_module(prepare)
base_spec=importlib.util.spec_from_file_location('customer_login_base',ROOT/'scripts/customer-v2-launch.py')
base=importlib.util.module_from_spec(base_spec); base_spec.loader.exec_module(base)


class PreparationTests(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory(); self.root=Path(self.temp.name)
        self.source=self.root/'old03'; self.source.mkdir(); self.target=self.root/'new'; self.desktop=self.root/'old-desktop'; self.desktop.mkdir()
        (self.source/'launcher.lock').write_bytes(b'0'); (self.source/'service.private.json').write_text('{"synthetic":"not-a-real-credential"}')
        prepare.create_desktop_identity(self.desktop/'session.dpapi')
        self.writer=sqlite3.connect(self.source/'isolated.sqlite3')
        self.writer.execute('PRAGMA journal_mode=WAL')
        self.writer.execute('CREATE TABLE django_migrations(id INTEGER PRIMARY KEY,app TEXT,name TEXT)')
        self.writer.execute("INSERT INTO django_migrations VALUES(1,'accounts','0003_preserve_legacy_entitlements')")
        self.writer.execute('CREATE TABLE django_content_type(id INTEGER PRIMARY KEY,app_label TEXT,model TEXT)')
        self.writer.execute('CREATE TABLE auth_permission(id INTEGER PRIMARY KEY,name TEXT,content_type_id INTEGER,codename TEXT)')
        self.writer.execute("INSERT INTO django_content_type VALUES(1,'accounts','original')")
        self.writer.execute("INSERT INTO auth_permission VALUES(1,'original',1,'view_original')")
        self.writer.execute('CREATE TABLE auth_user(id INTEGER,password TEXT)')
        self.writer.execute("INSERT INTO auth_user VALUES(1,'synthetic-hash')")
        self.writer.execute('CREATE TABLE accounts_customeraccess(id INTEGER,user_id INTEGER,status TEXT,starts_at TEXT,expires_at TEXT,trial_started_at TEXT,trial_expires_at TEXT,trial_consumed INTEGER,authorization_kind TEXT,registration_state TEXT)')
        self.writer.execute("INSERT INTO accounts_customeraccess VALUES(1,1,'active','2026-01-01','2026-12-31','2026-01-01','2026-01-02',1,'formal','normal')")
        for index in range(14):
            self.writer.execute(f'CREATE TABLE original_{index}(id INTEGER)')
            self.writer.execute(f'INSERT INTO original_{index} VALUES(1)')
        self.writer.commit()
        with socket.socket() as probe:
            probe.bind(('127.0.0.1',0)); self.port=probe.getsockname()[1]

    def tearDown(self):
        self.writer.close(); self.temp.cleanup()

    def migrate(self,stage):
        with closing(sqlite3.connect(stage/'isolated.sqlite3')) as db:
            for table in prepare.NEW_TABLES: db.execute('CREATE TABLE '+table+'(id INTEGER)')
            for name in prepare.NEW_MIGRATIONS: db.execute('INSERT INTO django_migrations(app,name) VALUES(?,?)',('accounts',name))
            for model in prepare.NEW_MODELS:
                row=db.execute('INSERT INTO django_content_type(app_label,model) VALUES(?,?)',('accounts',model))
                for action in ('add','change','delete','view'):
                    db.execute('INSERT INTO auth_permission(name,content_type_id,codename) VALUES(?,?,?)',('synthetic-new',row.lastrowid,action+'_'+model))
            db.commit()

    def run_prepare(self,migrate=None):
        return prepare.prepare(self.source,self.target,self.desktop,migrate or self.migrate,base.protect,lambda:prepare.require_port_free(self.port))

    def test_wal_backup_preserves_all_records_and_original_bytes(self):
        before=[prepare.digest(self.source/'isolated.sqlite3'),prepare.digest(self.source/'service.private.json'),prepare.digest(self.desktop/'session.dpapi')]
        self.assertTrue((self.source/'isolated.sqlite3-wal').is_file())
        record=self.run_prepare()
        self.assertTrue(record['complete']); self.assertEqual(record['originalTablesChecked'],19)
        self.assertTrue(record['rightsAndTrialPreserved'] and record['passwordHashesPreserved'] and record['desktopCopyMatches'])
        self.assertEqual(before,[prepare.digest(self.source/'isolated.sqlite3'),prepare.digest(self.source/'service.private.json'),prepare.digest(self.desktop/'session.dpapi')])

    def test_existing_target_is_reused_without_reimport_or_new_trial(self):
        self.run_prepare(); database=self.target/'isolated.sqlite3'
        with closing(sqlite3.connect(database)) as db:
            db.execute("UPDATE accounts_customeraccess SET expires_at='2030-01-01'"); db.commit()
        before=prepare.digest(database)
        self.assertEqual(self.run_prepare(lambda stage:self.fail('must not migrate again')),{'reused':True,'complete':True})
        self.assertEqual(prepare.digest(database),before)

    def test_migration_failure_is_quarantined_without_publishing(self):
        def fail(stage): raise RuntimeError('injected migration failure')
        with self.assertRaisesRegex(RuntimeError,'injected'): self.run_prepare(fail)
        self.assertFalse(self.target.exists())
        residues=list(self.root.glob('new.preparing-*')); self.assertEqual(len(residues),1)
        self.assertFalse(json.loads((residues[0]/'preparation-failed.json').read_text())['complete'])

    def test_backup_failure_is_quarantined_without_half_state(self):
        self.writer.execute('DROP TABLE original_0'); self.writer.commit()
        with self.assertRaisesRegex(RuntimeError,'19-table'): self.run_prepare()
        self.assertFalse(self.target.exists())
        self.assertEqual(len(list(self.root.glob('new.preparing-*/preparation-failed.json'))),1)

    def test_incomplete_existing_target_is_preserved_not_overwritten(self):
        self.target.mkdir(); (self.target/'retain.txt').write_text('keep')
        with self.assertRaises((FileNotFoundError,RuntimeError)): self.run_prepare()
        self.assertEqual((self.target/'retain.txt').read_text(),'keep')
        self.assertFalse((self.target/'isolated.sqlite3').exists())

    def test_occupied_old_port_refuses_before_state_copy(self):
        with socket.socket() as server:
            server.bind(('127.0.0.1',self.port)); server.listen()
            with self.assertRaisesRegex(RuntimeError,'occupied'): self.run_prepare()
        self.assertFalse(self.target.exists()); self.assertFalse(list(self.root.glob('new.preparing-*')))

    def test_source_launcher_lock_refuses_snapshot(self):
        import msvcrt
        with (self.source/'launcher.lock').open('r+b') as lock:
            msvcrt.locking(lock.fileno(),msvcrt.LK_NBLCK,1)
            try:
                with self.assertRaises(OSError): self.run_prepare()
            finally:
                lock.seek(0); msvcrt.locking(lock.fileno(),msvcrt.LK_UNLCK,1)
        self.assertFalse(self.target.exists())

    def test_seal_cannot_replace_actual_schema_check(self):
        self.run_prepare()
        with closing(sqlite3.connect(self.target/'isolated.sqlite3')) as db:
            db.execute('DROP TABLE accounts_supportsession'); db.commit()
        with self.assertRaisesRegex(RuntimeError,'schema/integrity'): self.run_prepare()

    def test_independent_paths_required(self):
        with self.assertRaisesRegex(RuntimeError,'independent'):
            prepare.prepare(self.source,self.source/'nested',self.desktop,self.migrate,base.protect)

    def test_same_metadata_counts_with_wrong_codename_is_rejected(self):
        def wrong(stage):
            self.migrate(stage)
            with closing(sqlite3.connect(stage/'isolated.sqlite3')) as db:
                db.execute("UPDATE auth_permission SET codename='unexpected_permission' WHERE codename='view_supportsession'"); db.commit()
        with self.assertRaisesRegex(RuntimeError,'preservation'): self.run_prepare(wrong)
        self.assertFalse(self.target.exists())

    def test_missing_target_desktop_credential_is_not_a_new_installation(self):
        self.run_prepare(); desktop=self.target/'desktop-account/session.dpapi'; desktop.unlink()
        with self.assertRaisesRegex(RuntimeError,'[Dd]esktop'):
            self.run_prepare()
        self.assertFalse(desktop.exists())

    def test_damaged_target_desktop_credential_is_preserved_and_rejected(self):
        self.run_prepare(); desktop=self.target/'desktop-account/session.dpapi'; desktop.write_bytes(b'damaged')
        with self.assertRaisesRegex(RuntimeError,'[Dd]esktop'):
            self.run_prepare()
        self.assertEqual(desktop.read_bytes(),b'damaged')

    def replace_state(self,path,state):
        temporary=path.with_suffix('.new')
        temporary.write_bytes(prepare.dpapi(json.dumps(state).encode(),protect=True)); temporary.replace(path)

    def test_first_preparation_without_source_credential_seeds_one_identity(self):
        (self.desktop/'session.dpapi').unlink()
        record=self.run_prepare(); target=self.target/'desktop-account/session.dpapi'
        self.assertFalse(record['desktopCredentialCopied']); self.assertTrue(record['desktopInitialized'])
        self.assertEqual(prepare.identity_digest(prepare.read_desktop_state(target)),record['desktopIdentityDigest'])
        self.assertNotIn('refresh_token',prepare.read_desktop_state(target)); self.assertTrue(self.run_prepare()['reused'])

    def test_first_seeded_identity_cannot_be_silently_recreated(self):
        (self.desktop/'session.dpapi').unlink(); self.run_prepare()
        target=self.target/'desktop-account/session.dpapi'; target.unlink()
        with self.assertRaisesRegex(RuntimeError,'[Dd]esktop'): self.run_prepare()
        self.assertFalse(target.exists())

    def test_token_rotation_preserves_stable_identity(self):
        record=self.run_prepare(); target=self.target/'desktop-account/session.dpapi'
        state=prepare.read_desktop_state(target); state['refresh_token']=secrets.token_urlsafe(48)
        before=prepare.digest(target); self.replace_state(target,state)
        self.assertNotEqual(before,prepare.digest(target)); self.assertTrue(self.run_prepare()['reused'])
        self.assertEqual(prepare.identity_digest(prepare.read_desktop_state(target)),record['desktopIdentityDigest'])

    def test_logout_and_unchecked_remember_keep_the_installation(self):
        self.run_prepare(); target=self.target/'desktop-account/session.dpapi'
        state=prepare.read_desktop_state(target); state['remember_password']=False
        state.pop('refresh_token',None); state.pop('remembered_phone',None); self.replace_state(target,state)
        self.assertTrue(self.run_prepare()['reused'])

    def test_replaced_installation_is_rejected_without_importing_old_state(self):
        self.run_prepare(); target=self.target/'desktop-account/session.dpapi'
        state=prepare.read_desktop_state(target); state['installation_id']=str(uuid.uuid4()); self.replace_state(target,state)
        before=prepare.digest(target)
        with self.assertRaisesRegex(RuntimeError,'[Dd]esktop'): self.run_prepare()
        self.assertEqual(prepare.digest(target),before)

    def test_cross_origin_desktop_identity_is_rejected(self):
        self.run_prepare(); target=self.target/'desktop-account/session.dpapi'
        state=prepare.read_desktop_state(target); state['origin']='https://other.invalid'; self.replace_state(target,state)
        with self.assertRaisesRegex(RuntimeError,'[Dd]esktop'): self.run_prepare()

    def test_missing_desktop_identity_seal_is_not_upgraded_in_place(self):
        self.run_prepare(); seal=self.target/'preparation.json'; record=json.loads(seal.read_text()); record.pop('desktopInitialized'); seal.write_text(json.dumps(record))
        with self.assertRaisesRegex(RuntimeError,'[Dd]esktop'): self.run_prepare()

    def test_invalid_source_desktop_credential_never_publishes_target(self):
        original=self.desktop/'session.dpapi'; original.write_bytes(b'invalid source')
        with self.assertRaisesRegex(RuntimeError,'[Dd]esktop'): self.run_prepare()
        self.assertFalse(self.target.exists()); self.assertEqual(original.read_bytes(),b'invalid source')

    def test_old_metadata_row_change_is_rejected(self):
        def wrong(stage):
            self.migrate(stage)
            with closing(sqlite3.connect(stage/'isolated.sqlite3')) as db:
                db.execute("UPDATE auth_permission SET name='changed' WHERE id=1"); db.commit()
        with self.assertRaisesRegex(RuntimeError,'preservation'): self.run_prepare(wrong)
        self.assertFalse(self.target.exists())

    def test_extra_metadata_row_is_rejected(self):
        def wrong(stage):
            self.migrate(stage)
            with closing(sqlite3.connect(stage/'isolated.sqlite3')) as db:
                db.execute("INSERT INTO django_content_type(app_label,model) VALUES('accounts','unexpected')"); db.commit()
        with self.assertRaisesRegex(RuntimeError,'preservation'): self.run_prepare(wrong)
        self.assertFalse(self.target.exists())


if __name__=='__main__': unittest.main()
