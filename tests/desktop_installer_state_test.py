"""The real installer guard must fail closed before mutating existing state."""
import ast
from pathlib import Path
import unittest

source=Path(__file__).with_name('verify-desktop-installer.py')
node=next(n for n in ast.parse(source.read_text(encoding='utf-8')).body
          if isinstance(n,ast.FunctionDef) and n.name=='require_unused_install_keys')
namespace={}
exec(compile(ast.Module(body=[node],type_ignores=[]),str(source),'exec'),namespace)
guard=namespace['require_unused_install_keys']


class ReadOnlyRegistry:
    HKEY_CURRENT_USER=0
    def __init__(self,present=(),failure=None):self.present=present;self.failure=failure;self.read=[]
    def OpenKey(self,root,key):
        self.read.append(key)
        if self.failure:raise self.failure
        if key not in self.present:raise FileNotFoundError(key)
        class Handle:
            def __enter__(self):return self
            def __exit__(self,*args):return False
        return Handle()


class GuardTest(unittest.TestCase):
    def test_unused_keys_allowed(self):
        registry=ReadOnlyRegistry();guard(registry,('own','state'))
        self.assertEqual(['own','state'],registry.read)
    def test_existing_target_refused_before_state_read(self):
        registry=ReadOnlyRegistry(('own',))
        with self.assertRaises(ValueError):guard(registry,('own','state'))
        self.assertEqual(['own'],registry.read)
    def test_existing_stable_install_refused(self):
        with self.assertRaises(ValueError):guard(ReadOnlyRegistry(('state',)),('own','state'))
    def test_empty_existing_key_refused(self):
        # Existence, rather than any particular value, is the contract.
        with self.assertRaises(ValueError):guard(ReadOnlyRegistry(('state',)),('state',))
    def test_access_failure_propagates(self):
        with self.assertRaises(PermissionError):guard(ReadOnlyRegistry(failure=PermissionError()),('own','state'))


if __name__=='__main__':unittest.main()
