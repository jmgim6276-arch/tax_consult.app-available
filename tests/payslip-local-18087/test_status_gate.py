from datetime import datetime, timedelta, timezone
import unittest
from local_status_gate import require_closed_status


class StatusEvidence(unittest.TestCase):
    def setUp(self):
        self.start = datetime.now(timezone.utc) - timedelta(seconds=2)
        self.record = {'runId':'synthetic-run', 'observedAt':datetime.now(timezone.utc).isoformat(),
            'statusCode':200, 'apiVersion':1, 'available':False, 'canSend':False,
            'senderState':'unconfigured', 'probeEnabled':False, 'sendEnabled':False}

    def test_successful_current_closed_status_is_accepted(self):
        self.assertEqual(require_closed_status(self.record, 'synthetic-run', self.start.isoformat())['statusCode'], 200)

    def test_http_errors_cannot_masquerade_as_disabled_sender(self):
        for code in (401, 404, 500):
            with self.subTest(code=code), self.assertRaises(ValueError):
                require_closed_status(dict(self.record, statusCode=code), 'synthetic-run', self.start.isoformat())

    def test_old_run_or_old_observation_is_rejected(self):
        with self.assertRaises(ValueError):
            require_closed_status(self.record, 'another-run', self.start.isoformat())
        with self.assertRaises(ValueError):
            require_closed_status(dict(self.record, observedAt=(self.start-timedelta(seconds=1)).isoformat()), 'synthetic-run', self.start.isoformat())


if __name__ == '__main__':
    unittest.main()
