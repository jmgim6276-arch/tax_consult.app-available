"""Execute only the five repair frames of an independently fixed private UI plan.

Capture is a separate explicit invocation after coordination; preflight never
passes the helper's --allow-capture flag. Stop after any mismatch; keep outputs.
"""
import argparse
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import subprocess

parser = argparse.ArgumentParser()
parser.add_argument('--plan', type=Path, required=True)
parser.add_argument('--expected-plan', required=True)
parser.add_argument('--mode', choices=('preflight', 'capture'), required=True)
parser.add_argument('--receipts', type=Path, required=True)
args = parser.parse_args()


def sha(path):
    with Path(path).open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


if sha(args.plan) != args.expected_plan:
    raise ValueError('Plan identity mismatch')
plan = json.loads(args.plan.read_text(encoding='utf8'))
frames = plan['frames']
if [f['state'] for f in frames] != ['loaded','task','preview','confirmation','sender'] or any(f['inheritedScaleFactor']!='1' for f in frames):
    raise ValueError('Use the exact five approved repair states at inherited1')
if (len(frames) != 5 or plan['newCaptureBudget'] != 5 or plan['priorPayslipCaptures'] != 13
        or plan['totalPayslipAfterCapture'] != 18 or plan['historicalInvoiceCaptures'] != 36):
    raise ValueError('Use only the fixed13 prior plus five proposed1110 repair frames')
for item in plan['fixedFiles']:
    if sha(item['path']) != item['sha256']:
        raise ValueError('Fixed file drift: ' + item['name'])
for path, digest in json.loads(Path(plan['productionBuildInventory']).read_text(encoding='utf8')).items():
    if sha(path) != digest:
        raise ValueError('Production object or helper input drift')
prior = json.loads(Path(plan['priorPayslipIndex']).read_text(encoding='utf8'))
if len(prior['images']) != 13:
    raise ValueError('Prior payslip inventory changed')
for item in prior['images']:
    if sha(item['path']) != item['sha256']:
        raise ValueError('Retain prior capture bytes')
if args.receipts.exists():
    raise ValueError('Use a new external receipt directory')
for frame in frames:
    if Path(frame['output']).exists():
        raise ValueError('Existing image retained; no automatic retry')
args.receipts.mkdir(parents=True)

verifier_spec = importlib.util.spec_from_file_location('package_check', Path(plan['repo']) / 'scripts/verify-runtime-package.py')
verifier = importlib.util.module_from_spec(verifier_spec)
verifier_spec.loader.exec_module(verifier)


def package_check(name):
    record = verifier.verify_package(plan['package'], plan['productSource'], plan['manifestSha256'],
                                     plan['productExeSha256'], plan['repo'])
    (args.receipts / (name + '.json')).write_text(json.dumps(record, indent=2), encoding='utf8')
    if not record['passed'] or record['verifiedFiles'] != 5793:
        raise ValueError('Pinned complete package verification failed')


environment = json.loads(Path(plan['environmentFile']).read_text(encoding='utf8'))
results = []
helper_attempted = False
run_error = None
post_error = None
try:
    package_check('pre-package')
    for index, frame in enumerate(frames, 1):
        env = {key: value for key, value in os.environ.items()
               if key.upper() in ('SYSTEMROOT', 'SYSTEMDRIVE', 'WINDIR', 'COMSPEC', 'TEMP', 'TMP', 'USERPROFILE')}
        env.update(environment['common'])
        env['QT_SCALE_FACTOR'] = frame['inheritedScaleFactor']
        output = Path(frame['output'])
        if args.mode == 'capture':
            output.parent.mkdir(parents=True, exist_ok=True)
        command = [plan['helper'], '--state', frame['state'], '--runtime', plan['runtime'],
                   '--fixture', plan['fixture']]
        if args.mode == 'preflight':
            command.append('--preflight')
        else:
            command += ['--allow-capture', '--output', str(output)]
        helper_attempted = True
        process = subprocess.run(command, cwd=plan['workingDirectory'], env=env, capture_output=True, timeout=60)
        (args.receipts / (str(index) + '.stdout.json')).write_bytes(process.stdout)
        (args.receipts / (str(index) + '.stderr.txt')).write_bytes(process.stderr)
        record = json.loads(process.stdout.decode('utf8'))
        if process.returncode or not record['passed']:
            raise AssertionError('Helper failed with exit ' + str(process.returncode) + ': ' + record.get('error', 'unknown'))
        observed = record['capture']
        if (observed['dpr'] != 1
                or observed['pixelWidth'] != frame['width'] or observed['pixelHeight'] != frame['height']
                or observed['fontPixelSize'] != frame['fontPixelSize'] or observed['resolvedFont'] != frame['fontFamily']
                or record['effectiveScaleFactor'] != '1' or record['networkCalls'] != 0 or record['realSmtp']):
            raise AssertionError('Stop at differing geometry, font, DPI, or boundary')
        if record['productionVersion'] != '0.4.3.1110':
            raise AssertionError('Wrong production object version')
        if frame['state'] in ('loaded', 'task'):
            heading = record['mailHeading']
            if not heading['sameRow'] or heading['monthWidth'] > 180 or heading['subjectWidth'] < 200:
                raise AssertionError('Desktop month/title compact layout differs')
            if '正在读取或生成工资条' in record['localStatusText']:
                raise AssertionError('Completed local work still claims loading')
        labels = record['dialogButtonLabels']
        if frame['state'] == 'preview' and labels.get('close') != '关闭':
            raise AssertionError('Preview Close is not localized')
        if frame['state'] == 'sender' and labels.get('0') != '确定':
            raise AssertionError('Sender Okay is not localized')
        if frame['state'] == 'confirmation' and labels.get('3') != '展开详情…':
            raise AssertionError('Confirmation details button is not localized')
        if frame['state'] == 'task' and not record['lastTaskRow']['fullyVisible']:
            raise AssertionError('Task last row is not fully visible')
        if args.mode == 'capture':
            if not record['captured'] or not output.is_file():
                raise AssertionError('No explicit image produced')
            record['pngSha256'] = sha(output)
        elif record['captured'] or output.exists():
            raise AssertionError('Preflight must not produce images')
        results.append(record)
        print(args.mode, frame['state'], frame['inheritedScaleFactor'], 'passed', flush=True)
except Exception as error:
    run_error = error
finally:
    # A failed/timeout helper may already have launched the packaged worker.
    # Keep a same-identity post receipt even when the frame itself did not pass.
    if helper_attempted:
        try:
            package_check('post-package')
        except Exception as error:
            post_error = error

if run_error or post_error:
    failure = dict(passed=False, completedFrames=len(results), retainedImages=[f['output'] for f in frames if Path(f['output']).exists()],
                   helperAttempted=helper_attempted, mode=args.mode, planSha256=args.expected_plan,
                   runError=None if run_error is None else dict(type=type(run_error).__name__, message=str(run_error)),
                   postCheckError=None if post_error is None else dict(type=type(post_error).__name__, message=str(post_error)))
    (args.receipts / 'failure.json').write_text(json.dumps(failure, indent=2), encoding='utf8')
    if run_error:
        raise run_error
    raise post_error

summary = dict(passed=True, planSha256=args.expected_plan, mode=args.mode, frames=results,
               priorPayslipCaptures=13, newCaptures=5 if args.mode == 'capture' else 0,
               historicalInvoiceCaptures=36, actualOs150PercentTested=False, scope=plan['scope'])
(args.receipts / 'result.json').write_text(json.dumps(summary, ensure_ascii=False, indent=2), encoding='utf8')
