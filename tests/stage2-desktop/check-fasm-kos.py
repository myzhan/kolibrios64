#!/usr/bin/env python3
"""Cross-assemble original KolibriOS MENUET01 programs using the native K64 FASM."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
defs = runpy.run_path(str(HERE/'check-fasm-predefines.py'))
cli, suite, ROOT, FASM, programs = (defs[k] for k in ('cli', 'suite', 'ROOT', 'FASM', 'programs'))
MOUSE = 'other/mousepos/mousepos.asm'
PLASMA = 'demos/plasma/plasma.asm'
TEMPLATE = 'develop/examples/template/template.asm'
HEADERS = ('macros.inc', 'kglobals.inc', 'KOSfuncs.inc', 'encoding.inc')
SDK = {'/PROGRAMS/'+s for s in HEADERS}


def dword(value):
    return struct.pack('<I', value)


def image(read, name, entry, before=0, after=0, params=0):
    data = read('/'+name)
    end = len(data)+before
    stack = ((end+after+31) & ~31)+2048
    assert struct.unpack_from('<8s7I', data) == (b'MENUET01', 1, entry, end, stack, stack, params, 0)
    return data


def check(work, bin_dir, tools, require):
    files = cli['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {k: path for k, path in files.items() if k in ('/FASM', '/PROGRAMS/FASM.BIN')
             or k.startswith('/FASM/') or k in SDK}
    if tools:
        extra['/PROGRAMS/FASM.BIN'] = tools/'fasm.bin'
        for name in HEADERS:
            for prefix in ('/FASM/', '/PROGRAMS/'):
                extra[prefix+name] = tools/name

    def add(name, data):
        path = work/name.lstrip('/')
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)
        extra[name] = path

    add('/pack.asm', b"""include 'macros.inc'
include 'macros.inc'
include 'KOSfuncs.inc'
MEOS_APP_START
CODE
mcall 42,<2,3>,,<ebx,ecx>,<7,edx>,<[sc.work],1>,__params
mcall
DATA
UDATA
sc system_colors
MEOS_APP_END
""")
    add('/bad.asm', b"include 'macros.inc'\nuse32\nmcall 1,2,3,4,5,6,7,8\n")
    add('/switch.asm', b"""include 'lang.inc'
alias fix db
if lang eq ru_RU
    err
else if lang eq fr_FR
    alias 'FR'
end if
include 'nested.inc'
""")
    add('/lang.inc', b'lang fix fr_FR\n')
    add('/nested.inc', b"""if target eq x64
    alias 42
else
    err
end if
""")
    cases = [(FASM+'/pack.asm /pack', 0), (FASM+'/bad.asm /pack', 2),
             (FASM+'-dtarget=x64 /switch.asm /switch', 0)]

    missing = [programs/p for p in (MOUSE, PLASMA, TEMPLATE, 'KOSfuncs.inc') if not (programs/p).is_file()]
    if missing and require:
        raise FileNotFoundError(missing)
    titles = {'en_US': 'Template program', 'ru_RU': 'Шаблон программы', 'fr_FR': 'La programme poncive'}
    labels = {'en_US': ('Screen X:', 'Screen Y:', 'Window X:', 'Window Y:', 'Window PID:'),
              'es_ES': ('Pantalla X:', 'Pantalla Y:', 'Ventana X:', 'Ventana Y:', 'PID ventana:'),
              'ru_RU': ('Экран X:', 'Экран Y:', 'Окно X:', 'Окно Y:', 'PID окна:')}
    if not missing:
        for name in HEADERS:
            assert (ROOT/extra['/PROGRAMS/'+name]).read_bytes() == (ROOT/extra['/FASM/'+name]).read_bytes()
        assert (ROOT/extra['/PROGRAMS/KOSfuncs.inc']).read_text() == (programs/'KOSfuncs.inc').read_text()
        for name in (MOUSE, PLASMA):
            extra['/PROGRAMS/'+name] = programs/name
        for lang in labels:
            out = 'm'+lang[:2]
            cases.append((FASM+f'-dlang={lang} -s /{out}.dbg /PROGRAMS/{MOUSE} /{out}', 0))
        cases.append((FASM+f'/PROGRAMS/{PLASMA} /plasma', 0))
        for lang in titles:
            # Tup generates a sibling lang.inc in the selected variant directory.
            base = '/PROGRAMS/develop/examples/'+lang+'/'
            extra[base+'template.asm'] = programs/TEMPLATE
            add(base+'lang.inc', f'lang fix {lang}\r\n'.encode())
            cases.append((FASM+base+'template.asm /t'+lang[:2], 0))
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=256)
    for (cmd, expected), (rc, log) in zip(cases, results, strict=True):
        assert rc == expected, (cmd, expected, rc, log[:800])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/switch') == b'FR*'
    pack = image(read, 'pack', 36, after=255+40, params=81)
    assert pack[36:] == bytes.fromhex('b82a000000 bb03000200 89da c1e210 01ca be00000700 01d6 '
                                     '8b3d65010000 c1e710 83c701 bd51000000 cd40 cd40 00')
    print('PASS FIX and -d across includes, packed registers and memory, __params and failed rebuild preservation')
    if missing:
        print('SKIP upstream project inputs unavailable')
        return
    for lang, rows in labels.items():
        out = 'm'+lang[:2]
        data = image(read, out, 36, before=40+1024, after=8)
        assert data[36:].startswith(bytes.fromhex('b812000000 bb19000000 b902000000 baffffffff '
                                                  'be01000000 cd40 b828000000 bb25000000 cd40'))
        sc = len(data)
        pi = sc+40
        assert b'\xbb'+dword(100 << 16 | 173)+b'\xbf'+dword(data.index(b'Mousepos'))+b'\xcd\x40' in data
        assert b'\x8b\x15'+dword(sc+20) in data
        for offset in (34, 38):
            assert b'\x2b\x0d'+dword(pi+offset) in data
        assert data.endswith(('Mousepos\0'+'\0'.join(rows)+'\0').encode('cp866' if lang == 'ru_RU' else 'cp850'))
        symbols = read('/'+out+'.dbg').splitlines()
        for name, value in [('__start', 36), ('sc', sc), ('pi', pi), ('mouse_y', pi+1028)]:
            assert f'0x{value:X} {name}'.encode() in symbols, (name, value)
    plasma = image(read, 'plasma', 51, after=2062)
    assert plasma[36:51] == struct.pack('<II', 640, 400)+b'Plasma\0'
    assert plasma[51:].startswith(bytes.fromhex('b844000000 bb0b000000 cd40'))
    assert plasma.endswith(struct.pack('<f', 63.5))
    for lang, title in titles.items():
        data = image(read, 't'+lang[:2], 36, after=40)
        assert data[36:].startswith(bytes.fromhex('b830000000 bb03000000 b9')+dword(len(data))+
                                    bytes.fromhex('ba28000000 cd40'))
        assert data.endswith(title.encode('cp866')+b'\0')
    print('PASS unchanged Mousepos (3 languages), Plasma and template (3 languages), MENUET01 headers, '
          'system calls, structures, stack sizes and KolDbg addresses')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tools', type=Path, help='private directory containing fasm.bin and SDK headers')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-fasm-kos.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tools.resolve() if args.tools else None,
              args.require_upstream)
