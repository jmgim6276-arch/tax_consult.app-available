from datetime import datetime, timezone


def require_closed_status(record, run_id, started):
    """Bind this UI run to a successful, unconfigured local status response."""
    expected = {'statusCode': 200, 'apiVersion': 1, 'available': False,
                'canSend': False, 'senderState': 'unconfigured',
                'probeEnabled': False, 'sendEnabled': False}
    if set(record) != set(expected) | {'runId', 'observedAt'}:
        raise ValueError('Unexpected local status audit fields')
    if not isinstance(run_id, str) or not run_id or record['runId'] != run_id:
        raise ValueError('Local status belongs to another backend run')
    for key, value in expected.items():
        if type(record[key]) is not type(value) or record[key] != value:
            raise ValueError('Local status must be successful and explicitly unconfigured: ' + key)
    observed = datetime.fromisoformat(record['observedAt'].replace('Z', '+00:00'))
    beginning = datetime.fromisoformat(started.replace('Z', '+00:00'))
    if observed.tzinfo is None or beginning.tzinfo is None or observed < beginning or observed > datetime.now(timezone.utc):
        raise ValueError('Local status audit is stale, naive, or from the future')
    return {key: record[key] for key in sorted(record)}
