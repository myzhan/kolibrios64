#!/usr/bin/env python3
"""Rebuild SDK projects from shipped response files with KTCC or the guest-built TinyCC."""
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


def check(work, bin_dir, tinycc=False):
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
        elif name == 'UNZIP60':
            projects[name] = [p for p in inputs if not p.endswith('/FUNZIP.C')]
            projects['FUNZIP'] = [folder+n+'.C' for n in ('FUNZIP','CRC32','GLOBALS','INFLATE')]
            assert set(projects['FUNZIP']) <= set(inputs)
        elif name == 'LUA':
            projects[name] = [p for p in inputs if not p.endswith('/LUAC.C')]
            core = ('LAPI LAUXLIB LCODE LCTYPE LDEBUG LDO LDUMP LFUNC LGC LLEX LMEM LOBJECT '
                    'LOPCODES LPARSER LSTATE LSTRING LTABLE LTM LUNDUMP LVM LZIO LUAC')
            projects['LUAC'] = [folder+n+'.C' for n in core.split()]
            assert set(inputs) == set(projects[name]+projects['LUAC'])
        elif name == 'LIBJBIG2DEC':
            projects['JBIG2DEC'] = inputs
        elif name == 'LIBOPENJPEG':
            projects['OPJLUTS'] = inputs
        elif name == 'LIBVORBIS':
            samples = {'VDECODE':'DECODER', 'VENCODE':'ENCODER', 'VCHAIN':'CHAINING',
                       'VSEEK':'SEEKING', 'VFILE':'VORBISFILE'}
            for tool, sample in samples.items():
                projects[tool] = [folder+'EXAMPLES/'+sample+'_EXAMPLE.C']
            assert set(inputs) == {projects[tool][0] for tool in samples}
        elif name == 'EXPAT':
            # xmltok.c also includes xmltok_impl.c and xmltok_ns.c.
            shared = [p for p in inputs if p.startswith(folder+'LIB/')]
            for tool in ('ELEMENTS', 'OUTLINE'):
                projects[tool] = shared+[folder+'EXAMPLES/'+tool+'.C']
            assert set(inputs) == set(projects['ELEMENTS']+projects['OUTLINE'])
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
    libs = {SDK+'LIB/LIB'+lib+'.A' for lib in ('BOX_LIB', 'CONSOLE', 'CRYPTAL', 'HTTP', 'IMG', 'JBIG2DEC', 'JPEG', 'M', 'PNG16',
             'OGG', 'SDL', 'VORBIS', 'VORBISENC', 'VORBISFILE', 'Z')}
    libs.add(SDK+'LIB/TINYGL.DEF')
    sources = {unit for units in projects.values() for unit in units}
    # Shared source directories need not match any of their tool names.
    roots = tuple(folder.upper() for _, folder, _ in sdk['ORIGINALS'] if folder != SDK)
    sources.update(p for p in files if p.startswith(roots) and p.endswith('.C'))
    # run_batch supplies the standard include tree directly. Re-adding
    # uppercased copies collides with mixed-case names from FAT snapshots.
    extra = {p: f for p, f in files.items() if p in libs or p in sources or p.startswith(BUILD) or
             (p.startswith((SDK, basic)) and p.endswith(('.H','.DEF')) and not p.startswith(SDK+'INCLUDE/'))}
    total = len(projects)
    commands = [f'@{BUILD.lower()}{name.lower()}.rsp -MD -o /{name.lower()}.bin' for name in projects]
    compiler = 'KTCC'
    if tinycc:
        # Run only the initial build with the installed compiler. Build
        # the rest from source with the resulting x86-64 TinyCC driver.
        compiler = 'TinyCC'
        extra[SDK+'LIB/LIBC.A'] = files[SDK+'LIB/LIBC.A']
        commands = ['@'+BUILD.lower()+'tinycc.rsp -o /cc']+['!/cc '+cmd for cmd in commands]
        # Exercise the fresh binary on an independent KPCK payload and
        # round-trip the output of the original LZMA encoder.
        extra['/FONT.KP'] = HERE/'fixtures/tahoma.kp'
        commands += ['!/kpack.bin -d /font.kp /font', '!/kpack.bin /font /new.kp',
                     '!/kpack.bin -d /new.kp /copy']
    results = suite['run_batch'](work, bin_dir, extra, commands, memory=384 if tinycc else 256)
    if tinycc:
        code, log = results.pop(0)
        assert code == 0, (code,log)
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    if tinycc:
        stock = runpy.run_path(str(HERE/'check-kpack.py'))
        runs = results[len(projects):]
        assert len(runs) == 3 and all(rc == 0 for rc,_ in runs), runs
        results = results[:len(projects)]
        raw = stock['unpack'](fs.read('/FONT.KP'))
        assert raw == fs.read('/FONT') == fs.read('/COPY') == stock['unpack'](fs.read('/NEW.KP'))
        print('PASS TinyCC-built KPack, stock input and independent round trip')
    images = set()
    for name, (code, log) in zip(projects, results, strict=True):
        assert code == 0, (name, code, log)
        image = fs.read('/'+name+'.BIN')
        assert image.startswith(b'K64APP01') and image not in images, name
        images.add(image)
        deps = fs.read('/'+name+'.D').upper()
        for unit in projects[name]:
            assert unit.encode() in deps, (name, unit, deps[:500])
        print('PASS', name, len(projects[name]), 'original C units', len(image), 'bytes')
    print('PASS guest', compiler, 'response files', len(images), 'of', total, 'distinct native programs')
    if tinycc:
        # Run the actual outputs in independent guests. Compiling a valid
        # K64 header does not prove that callbacks and module calls work.
        for name in ('clink','scc','kobra','gears','e80'):
            app = work/(name+'.bin')
            app.write_bytes(fs.read('/'+name.upper()+'.BIN'))
            test = runpy.run_path(str(HERE/('check-ktcc-'+name+'.py')))
            # Keep the monitor socket short on macOS.
            with tempfile.TemporaryDirectory(prefix='k64-'+name+'.', dir='/tmp') as tmp:
                args = {'service' if name == 'kobra' else 'app':app}
                if name == 'e80':
                    args = {'executable':app}
                test['check'](Path(tmp),bin_dir,**args)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tinycc', action='store_true', help='use the original driver built inside the guest')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-recipes.') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tinycc)
