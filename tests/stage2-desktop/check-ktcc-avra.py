#!/usr/bin/env python3
"""Build upstream AVRA on K64 and compare its AVR firmware with two independent builds."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
avra = runpy.run_path(str(HERE/'check-avra.py'))
suite, ROOT = avra['suite'], avra['ROOT']
SOURCE = suite['SDK']+'AVRA/'
RECIPE = suite['SDK']+'BUILD/AVRA.RSP'
INSTALLED = '/SYS/DEVELOP/AVRA'
STOCK = '/stock.bin'


def normalize(name, raw, stem):
    if name.endswith('.cof'):
        # The header's four timestamp bytes are guest or host local time.
        return raw[:4]+raw[8:]
    if name.endswith('.lst'):
        return raw.split(b'\n', 2)[2]  # version, path and timestamp
    if name.endswith('.obj'):
        # AVR Studio stores the input filename after the program records.
        index = int.from_bytes(raw[:4], 'big')
        source = (stem+'.asm').encode()+b'\0'
        assert raw[index:].startswith(source), (name, stem, index, raw[index:index+40])
        return raw[:index]+raw[index+len(source):]
    return raw


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {k.upper(): v for k, v in files.items()
             if k.upper().startswith(SOURCE) or k.upper() in (INSTALLED, RECIPE)}
    # All 12 original C units and five headers are served from the SDK.
    # The installed program has only its original path on this disk.
    upstream = avra['UPSTREAM']/'src'
    inputs = [*upstream.glob('*.c'), *(upstream/f for f in ('args.h', 'avra.h', 'coff.h', 'device.h', 'misc.h'))]
    assert len(inputs)==17
    for src in inputs:
        assert Path(extra[SOURCE+src.name.upper()]).read_bytes()==src.read_bytes(), src
    expected = avra['original'](work, extra, True)
    cases = [('@'+RECIPE.lower()+' -MD -o '+STOCK, 0, b'TCC: /stock.bin'),
             ('!'+STOCK+' --version', 0, b'Version 1.3.0'),
             ('!'+STOCK+' --devices', 0, b'ATmega328P')]
    for cmd in expected:
        stem = cmd.split()[-1][:-4]
        # Keep independent output names. Include files stay at their
        # original paths so both builds assemble exactly the same input.
        extra['/p-'+stem+'.asm'] = extra['/'+stem+'.asm']
        cases.append(('!'+STOCK+' '+cmd, 0, b'Assembly complete'))
        cases.append(('!'+INSTALLED+' '+cmd.replace(stem+'.', 'p-'+stem+'.'), 0, b'Assembly complete'))
    for name, source in {
        'inc/regs.inc': b'.macro sum\nldi @0,N\nldi @1,low(N+1)\nadd @0,@1\n.endmacro\n',
        'demo.asm': b'.device ATmega128\n.include "regs.inc"\nstart:\nsum r16,r17\nrjmp start\n',
        'fail.asm': b'.device ATmega8\nrjmp not_defined\n',
    }.items():
        path = work/name
        path.parent.mkdir(exist_ok=True)
        path.write_bytes(source)
        extra['/'+name] = path
    cases.extend([('!'+STOCK+' -D N=42 -I /inc --coff -m demo.map demo.asm', 0, b'Assembly complete'),
                  ('!'+STOCK+' fail.asm', 1, b'fail.asm(2)')])
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _, _ in cases], memory=256)
    for (cmd, status, marker), (code, log) in zip(cases, results, strict=True):
        assert code==status and marker in log, (cmd, code, log[-1000:])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    binary = fs.read(STOCK)
    assert binary.startswith(b'K64APP01') and binary!=fs.read(INSTALLED)
    deps = fs.read('/STOCK.D').upper().split()
    for name in extra:
        if name.startswith(SOURCE):
            assert name.encode() in deps, (name, deps[:10])
    print('PASS guest KTCC @avra.rsp, 12 original C units, version and device table')
    for cmd, outputs in expected.items():
        stem = cmd.split()[-1][:-4]
        for name, ref in outputs.items():
            stock = fs.read('/'+name)
            installed = fs.read('/p-'+name)
            assert normalize(name, stock, stem)==normalize(name, installed, 'p-'+stem)==normalize(name, ref, stem), \
                (name, len(stock), len(installed), len(ref))
        flash = avra['ihex'](fs.read('/'+stem+'.hex'))
        avra['ihex'](fs.read('/'+stem+'.eep.hex'))
        avra['decode_coff'](fs.read('/'+stem+'.cof'), flash, 0x60)
        print('PASS', stem, 'HEX, EEPROM, AVR Studio object, map, listing and COFF match installed and host builds')
    assert avra['ihex'](fs.read('/demo.hex')) == dict(enumerate(bytes.fromhex('0ae21be2010ffccf')))
    assert b'N\t\tC\t002a\t42\n' in fs.read('/demo.map')
    assert b'/inc/regs.inc\0' in fs.read('/demo.obj')
    assert not any(f.name.upper() in ('FAIL.HEX','FAIL.EEP.HEX','FAIL.COF','FAIL.OBJ') for f in fs.readdir('/'))
    print('PASS -I, -D, macro expansion, branch relocation and missing label diagnostic')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-avra.') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
