#!/usr/bin/env python3
"""Rebuild all SDK projects from the shipped response files on a clean guest."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
sdk = runpy.run_path(str(ROOT/'tools/check-original-c.py'))
SDK = sdk['SDK']
BUILD = SDK+'BUILD/'


JPEG_TOOLS = {
    'cjpeg': 'cjpeg cdjpeg rdbmp rdgif rdppm rdtarga rdswitch',
    'djpeg': 'djpeg cdjpeg wrbmp wrgif wrppm wrtarga rdcolmap',
    'jpegtran': 'jpegtran cdjpeg rdswitch transupp',
    'rdjpgcom': 'rdjpgcom',
    'wrjpgcom': 'wrjpgcom',
}


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    files = {p.upper(): v for p, v in files.items()}
    basic = sdk['TINYBAS'].upper()
    projects = {}
    for directory, folder, units in sdk['ORIGINALS']:
        # Use the installed SDK directory for projects with a separate
        # subtree. A single source distribution can build multiple apps.
        name = (directory.split('/')[1] if folder == SDK else folder.strip('/').split('/')[-1]).upper()
        inputs = [sdk['original_path'](folder, f) for f in units.split() if f.lower().endswith('.c')]
        if name == 'TINYCC':
            projects[name] = [p for p in inputs if not p.endswith('/I386-GEN.C')]
            projects['I386'] = [p for p in inputs if not p.endswith('/X86_64-GEN.C')]
        elif name == 'JPEG':
            for tool, members in JPEG_TOOLS.items():
                projects[tool.upper()] = [folder+n.upper()+'.C' for n in members.split()]
            assert set(inputs) == {p for tool in JPEG_TOOLS for p in projects[tool.upper()]}
        elif name == 'SDLTEST':
            projects[name] = [folder+'SDLTEST.C']
            projects['SDLOLD'] = [folder+'SDLTEST_OLD.C']
            assert set(inputs) == set(projects[name]+projects['SDLOLD'])
        elif name == 'MINIZIP':
            projects['MINIUNZ'] = [folder+n for n in ('MINIUNZ.C','UNZIP.C','IOAPI.C')]
            projects['MINIZIP'] = [folder+n for n in ('MINIZIP.C','ZIP.C','IOAPI.C')]
            assert set(inputs) == set(projects['MINIUNZ']+projects['MINIZIP'])
        else:
            projects[name] = inputs
    projects['TINYBAS'] = [p for p in files if p.startswith(basic+'SRC/') and p.endswith('.C')]
    assert len(projects['TINYBAS']) == 12
    assert set(p for p in files if p.startswith(BUILD)) == {BUILD+n+'.RSP' for n in projects}
    # No installed copies of the apps, generated objects or native wrappers.
    libs = {SDK+'LIB/LIB'+lib+'.A' for lib in ('BOX_LIB', 'CONSOLE', 'CRYPTAL', 'HTTP', 'IMG', 'JPEG', 'M', 'SDL', 'Z')}
    libs.add(SDK+'LIB/TINYGL.DEF')
    sources = {unit for units in projects.values() for unit in units}
    roots = tuple(SDK+name+'/' for name in projects)
    sources.update(p for p in files if p.startswith(roots) and p.endswith('.C'))
    # run_batch supplies the standard include tree directly. Re-adding
    # uppercased copies collides with mixed-case names from FAT snapshots.
    extra = {p: f for p, f in files.items() if p in libs or p in sources or p.startswith(BUILD) or
             (p.startswith((SDK, basic)) and p.endswith(('.H','.DEF')) and not p.startswith(SDK+'INCLUDE/'))}
    commands = [f'@{BUILD.lower()}{name.lower()}.rsp -MD -o /{name.lower()}.bin' for name in projects]
    results = suite['run_batch'](work, bin_dir, extra, commands, memory=256)
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    images = set()
    for name, (code, log) in zip(projects, results):
        assert code == 0, (name, code, log)
        image = fs.read('/'+name+'.BIN')
        assert image.startswith(b'K64APP01') and image not in images, name
        images.add(image)
        deps = fs.read('/'+name+'.D').upper()
        for unit in projects[name]:
            assert unit.encode() in deps, (name, unit, deps[:500])
        print('PASS', name, len(projects[name]), 'original C units', len(image), 'bytes')
    print('PASS guest KTCC response files', len(images), 'distinct native programs')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-recipes.') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
