"""Exercise the actual recovery function against controlled registry states."""
import ast
import hashlib
from pathlib import Path
from types import SimpleNamespace
import tempfile
import unittest


SOURCE=Path(__file__).with_name('verify-desktop-installer.py')
nodes=[n for n in ast.parse(SOURCE.read_text(encoding='utf-8')).body
       if isinstance(n,ast.FunctionDef) and n.name in ('restore_previous_install','restore_previous_shortcuts')]
CODE=compile(ast.Module(body=nodes,type_ignores=[]),str(SOURCE),'exec')


class Registry:
    REG_SZ=1
    def __init__(self,values):self.values=values;self.writes=0
    def DeleteKey(self,root,key):self.writes+=1;del self.values[key]
    def CreateKey(self,root,key):
        self.writes+=1;self.values[key]={}
        class Handle:
            def __enter__(inner):return key
            def __exit__(inner,*args):return False
        return Handle()
    def SetValueEx(self,key,name,reserved,kind,data):self.values[key][name]=(data,kind)
    HKEY_CURRENT_USER=0


class RecoveryTest(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory();self.addCleanup(self.temp.cleanup)
        old=Path(self.temp.name)/'old';(old/'program').mkdir(parents=True)
        (old/'program/caishui-ui-shell.exe').write_bytes(b'old program')
        (old/'财税专家.exe').write_bytes(b'old launcher')
        digest=lambda p:hashlib.sha256(p.read_bytes()).hexdigest()
        self.before={'InstallLocation':(str(old),1),'DisplayVersion':('0.4.3.1105',1),'TypedFlag':(7,4)}
        self.owned=dict(self.before,InstallLocation=(str(Path(self.temp.name)/'new'),1),
            DisplayVersion=('0.4.3.1106',1),PreviousInstallLocation=(str(old),1),PreviousVersion=('0.4.3.1105',1))
        self.old_key={'InstallLocation':(str(old),1)}
        self.registry=Registry({'state':dict(self.owned),'old-key':dict(self.old_key)})
        self.ns=dict(old_root=old,old_key='old-key',state_key='state',before_old_key=self.old_key,
            before_state=self.before,old_files={str(p.relative_to(old)):(p.stat().st_size,p.stat().st_mtime_ns)
            for p in old.rglob('*') if p.is_file()},sha=digest,
            args=SimpleNamespace(expected_existing_exe=digest(old/'program/caishui-ui-shell.exe'),
                expected_existing_launcher=digest(old/'财税专家.exe'),expected_existing_version='0.4.3.1105'),
            destination=Path(self.temp.name)/'new',version='0.4.3.1106',winreg=self.registry,
            snapshot=lambda key:self.registry.values.get(key),state_removed_by_test=False,results={})
        self.shortcut=Path(self.temp.name)/'shortcut.lnk'
        self.ns.update(hashlib=hashlib,previous={self.shortcut:b'old link'},
            owned_shortcuts={self.shortcut:hashlib.sha256(b'test link').hexdigest()},shortcuts_removed_by_test=set())
        exec(CODE,self.ns)

    def recover(self):self.ns['restore_previous_install']()
    def assert_refused(self):
        before={k:dict(v) for k,v in self.registry.values.items()}
        with self.assertRaises(ValueError):self.recover()
        self.assertEqual(before,self.registry.values);self.assertEqual(0,self.registry.writes)

    def test_owned_state_restores_exact_types(self):
        self.recover();self.assertEqual(self.before,self.registry.values['state'])
        self.assertTrue(self.ns['results']['previousDirectoryMetadataUnchanged'])
    def test_own_uninstall_absence_restores(self):
        del self.registry.values['state'];self.ns['state_removed_by_test']=True
        self.recover();self.assertEqual(self.before,self.registry.values['state'])
    def test_untouched_previous_state_needs_no_write(self):
        self.registry.values['state']=dict(self.before)
        self.recover();self.assertEqual(0,self.registry.writes)
    def test_other_installer_state_is_retained(self):
        self.registry.values['state']['InstallLocation']=('unrelated install',1);self.assert_refused()
    def test_external_deletion_is_retained(self):
        del self.registry.values['state'];self.assert_refused()
    def test_concurrent_extra_value_is_retained(self):
        self.registry.values['state']['Unrelated']=('changed',1);self.assert_refused()
    def test_previous_uninstall_change_is_retained(self):
        self.registry.values['old-key']['InstallLocation']=('changed',1);self.assert_refused()
    def test_previous_executable_change_is_retained(self):
        (self.ns['old_root']/'program/caishui-ui-shell.exe').write_bytes(b'concurrent change')
        self.assert_refused()
    def test_owned_shortcut_restores_previous_bytes(self):
        self.shortcut.write_bytes(b'test link')
        self.assertEqual([],self.ns['restore_previous_shortcuts']())
        self.assertEqual(b'old link',self.shortcut.read_bytes())
    def test_own_shortcut_removal_restores_previous(self):
        self.ns['shortcuts_removed_by_test'].add(self.shortcut)
        self.assertEqual([],self.ns['restore_previous_shortcuts']())
        self.assertEqual(b'old link',self.shortcut.read_bytes())
    def test_concurrent_shortcut_edit_is_retained(self):
        self.shortcut.write_bytes(b'user link')
        self.assertTrue(self.ns['restore_previous_shortcuts']())
        self.assertEqual(b'user link',self.shortcut.read_bytes())
    def test_external_shortcut_deletion_is_retained(self):
        self.assertTrue(self.ns['restore_previous_shortcuts']())
        self.assertFalse(self.shortcut.exists())


if __name__=='__main__':unittest.main()
