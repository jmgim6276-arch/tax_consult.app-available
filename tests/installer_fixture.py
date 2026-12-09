"""Build current and frozen Windows installers with private Shell folders and HKCU locations."""
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import re
import subprocess
import uuid

from installer_fixture_hive import configure_process, inject_nsis, inject_verifier

REPO = Path(__file__).resolve().parents[1]
RELEASE_1126 = '8e7a1e3a43e631239e35caae94db861eb3d02b57'
PRE_JOURNAL = 'ebe7548d19c70d22acf19d6070b1a382b5794a5c'
ARP_KEY = r'Software\Microsoft\Windows\CurrentVersion\Uninstall'
PRODUCT_KEY = r'Software\CaishuiAnalysis\Desktop'


def evidence_path(path):
    resolved = Path(path).resolve()
    expected_drive = os.environ.get('CAISHUI_TEST_DRIVE')
    if expected_drive:
        expected = expected_drive.upper().rstrip('\\/')
        if resolved.drive.upper() != expected or any(
            not os.environ.get(key) or Path(os.environ[key]).resolve().drive.upper() != expected
            for key in ('TEMP','TMP','TMPDIR')
        ):
            raise ValueError(f'Evidence and tool temporary folders must use {expected}')
    return resolved


class InstallerSandbox:
    def __init__(self, output, candidate_ref=None):
        if candidate_ref is not None and not re.fullmatch(r'[0-9a-f]{40}', candidate_ref):
            raise ValueError('Only an exact lowercase candidate commit is valid')
        self.root = evidence_path(output)
        if any(ch in str(self.root) for ch in ('"', '$')):
            raise ValueError('NSIS test root cannot contain double quotes or dollar signs')
        self.root.mkdir(exist_ok=False, parents=True)
        self.hive = self.root/'fixture.hiv'
        configure_process(self.hive)
        self.id = uuid.uuid4().hex
        self.desktop, self.programs = self.root/'desktop', self.root/'menu'
        self.desktop.mkdir()
        self.programs.mkdir()
        self.registry = 'Software\\CaishuiShortcutFixture\\' + self.id
        self.arp = self.registry + '\\Uninstall'
        self.state = self.registry + '\\Desktop'
        self.candidate = candidate_ref
        self._sources = {}

    @staticmethod
    def read_source(rel, revision):
        if not revision:
            return (REPO/rel).read_bytes()
        if not re.fullmatch(r'[0-9a-f]{40}', revision):
            raise ValueError('A frozen source must be a full lowercase commit SHA')
        try:
            return subprocess.check_output(['git','-C',str(REPO),'cat-file','blob',revision+':'+rel])
        except subprocess.CalledProcessError as exc:
            raise RuntimeError(f'Missing {rel} at {revision}; fetch the pinned Git history before testing') from exc

    def map_source(self, raw):
        for old, new in ((ARP_KEY, self.arp), (PRODUCT_KEY, self.state)):
            raw = raw.replace(old, new).replace(old.replace('\\', '\\\\'), new.replace('\\', '\\\\'))
        raw = raw.replace('$DESKTOP', str(self.desktop)).replace('$SMPROGRAMS', str(self.programs))
        raw = raw.replace(r'Local\Install-', 'Local\\Fixture-'+self.id+'-Install-')
        forbidden = (ARP_KEY, ARP_KEY.replace('\\','\\\\'), PRODUCT_KEY, PRODUCT_KEY.replace('\\','\\\\'),
                     '$DESKTOP', '$SMPROGRAMS')
        if any(value in raw for value in forbidden):
            raise ValueError('Unisolated installer Shell or registry reference')
        return raw

    def source(self, revision=None):
        rev = revision or self.candidate
        key = rev or 'worktree'
        if key in self._sources:
            return self._sources[key]
        base = self.root/'sources'/key
        pkg = base/'packaging'
        pkg.mkdir(parents=True)
        files = ['packaging/unified-tester.nsi', 'packaging/installer-verifier.cpp',
                 'scripts/installer_verifier.py']
        verifier_recipe = self.read_source('scripts/installer_verifier.py', rev)
        if b'installer-verify.rc' in verifier_recipe:
            files.extend('packaging/windows/' + name for name in
                         ('installer-verify.rc', 'helper-version.rcinc', 'helper.manifest'))
        if b'sign_pe.py' in verifier_recipe:
            files.append('scripts/sign_pe.py')
        if rev:
            tracked = subprocess.check_output(
                ['git', '-C', str(REPO), 'ls-tree', '--name-only', rev+':packaging'], text=True
            ).splitlines()
        else:
            tracked = [p.name for p in (REPO/'packaging').glob('*.h')]
        files.extend('packaging/'+f for f in tracked if f.endswith('.h'))
        digests = {}
        for rel in files:
            content = self.read_source(rel, rev)
            digests[rel] = hashlib.sha256(content).hexdigest()
            dest = base/rel
            dest.parent.mkdir(exist_ok=True)
            text = content.decode('utf-8-sig')
            if rel.startswith('packaging/'):
                text = self.map_source(text)
            if rel.endswith('.nsi'):
                text = inject_nsis(text, self.hive)
            elif rel.endswith('/installer-verifier.cpp'):
                text = inject_verifier(text, self.hive)
            dest.write_text(text, encoding='utf-8-sig' if rel.endswith('.nsi') else 'utf-8')
        if 'caishui.ico' in (pkg/'unified-tester.nsi').read_text(encoding='utf-8-sig'):
            icon = base/'app/assets/caishui.ico'
            icon.parent.mkdir(parents=True)
            data = self.read_source('app/assets/caishui.ico', rev)
            icon.write_bytes(data)
            digests['app/assets/caishui.ico'] = hashlib.sha256(data).hexdigest()
        (base/'source.json').write_text(json.dumps({'revision': key, 'originalSha256': digests}, indent=2), encoding='utf8')
        self._sources[key] = base
        return base

    def build_verifier(self, source, payload, files, output, gxx):
        path = source/'scripts/installer_verifier.py'
        spec = importlib.util.spec_from_file_location('fixture_installer_verifier', path)
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
        module.build_verifier(source, payload, files, output, gxx)

    def verify_receipts(self):
        for role in ('install', 'uninstall'):
            receipts = list(self.root.glob(self.hive.name+'.'+role+'.*.ok'))
            if not receipts:
                raise AssertionError(f'No isolated {role} process opened {self.hive}')
            for file in receipts:
                raw = file.read_bytes()
                if not any(raw.decode(enc,errors='replace').lstrip('\ufeff') == str(self.hive)
                           for enc in ('utf8','utf-16-le','mbcs')):
                    raise AssertionError(f'Unexpected {role} hive receipt: {file}')
