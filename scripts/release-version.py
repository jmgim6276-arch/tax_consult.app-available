"""Read the single product version used by qmake, packaging and release metadata."""
from pathlib import Path
import re

def release_version(repo):
    text=(Path(repo)/'app/product-version.pri').read_text(encoding='utf-8-sig')
    version=re.search(r'^CAISHUI_RELEASE_VERSION\s*=\s*(\d+\.\d+\.\d+\.\d+)\s*$',text,re.M)
    channel=re.search(r'^CAISHUI_RELEASE_CHANNEL\s*=\s*([a-z][a-z0-9-]*)\s*$',text,re.M)
    if not version or not channel or any(int(part)>65535 for part in version[1].split('.')):
        raise ValueError('Invalid product version or channel')
    return version[1],channel[1]

if __name__=='__main__':
    print(release_version(Path(__file__).resolve().parents[1])[0])
