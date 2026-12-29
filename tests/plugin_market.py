"""Run on a Windows x64 build with a pinned test key and signed osu feed.

py tests/plugin_market.py BUILD_DIR FEED TEST_KEY
"""
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

build, feed, key = (Path(arg).resolve() for arg in sys.argv[1:4])
repo = Path(__file__).resolve().parents[1]
test = build / 'plugin_market_test.exe'


def run(profile, source, *args, expect=True):
    result = subprocess.run([test, profile, source, 'native-osu', *args])
    assert result.returncode == (0 if expect else 1), result.returncode
    if not expect:
        assert not (profile / 'plugins.json').exists()
        packages = profile / 'PluginPackages'
        assert not packages.exists() or not list(packages.iterdir())


with tempfile.TemporaryDirectory() as sandbox:
    root = Path(sandbox)
    second = root / 'update'
    project = root / 'project'
    shutil.copytree(repo / 'plugins/native/native-osu', project)
    manifest = project / 'plugin.json'
    data = json.loads(manifest.read_bytes())
    data['version'] = '99.0.0'
    manifest.write_text(json.dumps(data), encoding='utf8')
    subprocess.run([sys.executable, repo / 'tools/plugin_market.py', 'add', '--key', key,
                    '--market', second, '--project', project, '--bin',
                    build / 'bin/plugins/native-osu'], check=True)
    run(root / 'lifecycle', feed, 'test', second)
    altered = root / 'altered'
    shutil.copytree(feed, altered)
    catalog = altered / 'catalog.json'
    data = json.loads(catalog.read_bytes())
    osu = next(p for p in data['packages'] if p['id'] == 'native-osu')
    binary = altered / 'objects' / osu['artifacts']['plugin.dll']
    binary.write_bytes(b'corrupted')
    run(root / 'invalid-hash', altered, expect=False)
    binary.unlink()
    run(root / 'missing', altered, expect=False)
    osu['name'] = 'unsigned edit'
    catalog.write_text(json.dumps(data), encoding='utf8')
    shutil.copyfile(feed / 'objects' / binary.name, binary)
    run(root / 'invalid-signature', altered, expect=False)
    print('Passed package upgrade, rollback, corruption, missing file and invalid signature checks.')
