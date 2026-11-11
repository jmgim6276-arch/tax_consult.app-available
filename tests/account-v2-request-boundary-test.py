import importlib.util
from pathlib import Path
import unittest

spec=importlib.util.spec_from_file_location('consumer_boundary',Path(__file__).with_name('verify-customer-management-v2.py'))
boundary=importlib.util.module_from_spec(spec);spec.loader.exec_module(boundary)


class ReadonlyPayrollBoundaryTest(unittest.TestCase):
    def allowed(self,path=None,method='GET',body=b'',query=False):
        return boundary.request_fields_allowed(path or boundary.PAYROLL_STATUS_PATH,method,body,query,{boundary.PAYROLL_STATUS_PATH:set()},{boundary.PAYROLL_STATUS_PATH})
    def test_empty_get_is_allowed(self):
        self.assertTrue(self.allowed())
    def test_non_get_methods_are_rejected(self):
        for method in ('POST','PUT','PATCH','DELETE','HEAD'):
            with self.subTest(method=method):self.assertFalse(self.allowed(method=method))
    def test_any_body_is_rejected_even_empty_json(self):
        for body in (b'{}',b'{"sourceRow":2}',b'binary'):
            with self.subTest(body=body):self.assertFalse(self.allowed(body=body))
    def test_query_is_rejected(self):
        self.assertFalse(self.allowed(query=True))
    def test_other_payroll_routes_and_path_variants_are_rejected(self):
        for path in ('/api/v2/payroll-mail/batches/start','/api/v2/payroll-mail/batches/id/retry','/api/v2/payroll-mail/status/','/api/v2/payroll-mail/status-extra'):
            with self.subTest(path=path):self.assertFalse(self.allowed(path=path))
    def test_existing_json_field_limits_stay_closed(self):
        allowed={'/api/v2/login':{'phone','password'}}
        self.assertTrue(boundary.request_fields_allowed('/api/v2/login','POST',b'{"phone":"synthetic","password":"synthetic"}',False,allowed,set()))
        self.assertFalse(boundary.request_fields_allowed('/api/v2/login','POST',b'{"salary":1}',False,allowed,set()))


if __name__=='__main__':unittest.main()
