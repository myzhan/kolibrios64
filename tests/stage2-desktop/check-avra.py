#!/usr/bin/env python3
"""Run native AVRA in QEMU and compare AVR output with the original C assembler."""
import argparse
import os
from pathlib import Path
import runpy
import shutil
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
UPSTREAM = suite['REFERENCE'].resolve().parents[2]/'contrib/toolchain/avra'
KEY = '/PROGRAMS/AVRA.BIN'


def ihex(data):
    result = {}
    base = 0
    assert data.endswith(b':00000001FF\r\n')
    for line in data.splitlines():
        assert line.startswith(b':')
        record = bytes.fromhex(line[1:].decode())
        assert len(record) == record[0]+5 and sum(record) % 256 == 0
        off = int.from_bytes(record[1:3], 'big')
        kind = record[3]
        if kind in (2, 4):
            base = int.from_bytes(record[4:6], 'big') << (4 if kind == 2 else 16)
        elif kind == 0:
            for i, byte in enumerate(record[4:-1], off+base):
                assert i not in result
                result[i] = byte
        else:
            assert kind == 1
    return result


def original(work, extra, require):
    source = UPSTREAM/'src'
    examples = UPSTREAM/'examples'
    if not (source/'avra.c').exists() or not (examples/'throttle.asm').exists():
        if require:
            raise FileNotFoundError(UPSTREAM)
        return {}
    ref = work/'ref'
    ref.mkdir()
    for path in examples.iterdir():
        if path.suffix in ('.asm', '.inc'):
            shutil.copy(path, ref/path.name)
            extra['/'+path.name] = path
    # parser.c:335 slides an overlapping suffix left with strcpy, which
    # aborts on macOS. Use the defined overlapping copy in the host build.
    shim = ref/'native.h'
    shim.write_text('#include <string.h>\n#undef strcpy\n'
                    '#define strcpy(dst,src) memmove((dst),(src),strlen(src)+1)\n')
    # On return from .include the old parser leaves list_line pointing at
    # freed storage. Preserve its empty separator deterministically on hosts
    # whose allocator does not clear that memory. Keep the checkout intact.
    parser = (source/'parser.c').read_bytes()
    close = b'fclose(fi->fp);'
    assert parser.count(close) == 1
    (ref/'parser.c').write_bytes(parser.replace(close,
        b'if (pi->list_line) pi->list_line = ""; ' + close))
    sources = [ref/'parser.c' if path.name == 'parser.c' else path
               for path in sorted(source.glob('*.c'))]
    subprocess.run([os.environ.get('HOST_CC', 'cc'), '-include', shim, '-std=gnu99', '-fcommon', '-fwrapv',
                    '-Wno-implicit-function-declaration', '-I', source, '-w', *sources,
                    '-o', ref/'avra'], check=True)
    expected = {}
    for stem in ('testcode_avra-1_3_0', 'throttle'):
        cmd = ['-l', stem+'.lst', '-m', stem+'.map', stem+'.asm']
        report = subprocess.run([ref/'avra', *cmd], cwd=ref, stdout=subprocess.PIPE,
                                stderr=subprocess.STDOUT, timeout=30)
        assert report.returncode == 0 and b'Assembly complete' in report.stdout, (stem, report.returncode, report.stdout[-1500:])
        expected[' '.join(cmd)] = {stem+s: (ref/(stem+s)).read_bytes()
                                   for s in ('.hex', '.eep.hex', '.obj', '.map', '.lst')}
    return expected


def check(work, kernel, private, require):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {KEY: private or files[KEY]}
    expected = original(work, extra, require)
    inputs = {
        'lib/add.inc': b'.macro sum\nldi @0, N\nldi @1, low(N+1)\nadd @0,@1\n.endmacro\n',
        'demo file.asm': b'.device ATmega128\r\n.include "add.inc"\r\n'
                         b'.cseg\nstart:\nsum r16,r17\nrjmp start\n.org 0x8000\n.dw $1234\n'
                         b'.dseg\nbuf: .byte 10\n.eseg\n.db 1, 2, \\\r\n 3,4\n',
        'sub/one.asm': b'.device ATmega8\n.include "part.inc"\nrjmp next\nnext: nop\n',
        'sub/part.inc': b'.ifdef YES\nldi r31, 255\n.else\n.error "missing define"\n.endif\n',
        'bad.asm': b'.device ATmega8\nldi r2, 42\n',
        'bad.hex': b'keep existing output',
        'self.asm': b'.include "self.asm"\n',
        'long.asm': b'.device ATmega8\n.db "'+b'a'*400+b'"\n',
        'dup.asm': b'.device ATmega8\nnop\n',
        'fail.asm': b'.device ATmega8\nrjmp missing\n',
        'over.asm': b'.device ATmega8\nnop\n.org 0\nnop\n',
        'rec.asm': b'.device ATmega8\n.macro rec\nrec\n.endmacro\nrec\n',
        'args.asm': b'.device ATmega8\n.macro x\nnop\n.endmacro\nx 1,2,3,4,5,6,7,8,9,10,11\n',
        'warn.asm': b'.device ATmega8\n.warning "literal %s %d"\nnop\n',
        'tiny.asm': b'.device ATtiny15\nmul r1,r2\n',
        'short.asm': b'.device ATmega8\n.dw 3/0\n',
        'cond.asm': b'.device ATmega8\n.ifndef YES\n.error "bad"\n.else\n'
                    b'.if 0\nnop\n.elif 0\nnop\n.elif 1\nldi r16,1\n.endif\n.endif\n',
        'endif.asm': b'.device ATmega8\n.if 1\nnop\n',
        'negative.asm': b'.device ATmega8\n.org -1\nnop\n',
        'macroif.asm': b'.device ATmega8\n.macro check\n.if 0\nnop\n.endmacro\ncheck\n',
        'date.asm': b'.device ATmega8\n.db "%YEAR%-%MONTH%-%DAY%"\n',
    }
    for name, data in inputs.items():
        path = work/name
        path.parent.mkdir(exist_ok=True)
        path.write_bytes(data)
        extra['/'+name] = path
    good = ['--version', '--devices', '--help',
            '-D N=42 -I /lib -o /flash.hex -e /data.hex -l /out.lst -m /out.map "demo file.asm"',
            '-D YES /sub/one.asm', 'warn.asm', 'date.asm', '-fI -D YES cond.asm', *expected]
    bad = ['--unknown', '-I', '--coff dup.asm', '-o /dup.asm dup.asm',
           '-l /same -m /same dup.asm', 'missing.asm', 'dup.asm bad.asm',
           'self.asm', 'long.asm', 'bad.asm', 'fail.asm', 'over.asm',
           'rec.asm', 'args.asm', 'tiny.asm', 'short.asm', 'negative.asm', 'endif.asm', 'macroif.asm']
    cmds = good+bad
    results = suite['run_batch'](work, kernel, extra, ['!'+KEY+' '+cmd for cmd in cmds])
    for i, (cmd, (status, output)) in enumerate(zip(cmds, results, strict=True)):
        assert status == (i>=len(good)) and output, (cmd, status, output[-900:])
        if 3<=i<len(good):
            assert b'Assembly complete' in output, (cmd,output[-500:])
    assert b'Version 1.3.0' in results[0][1] and b'ATmega328P' in results[1][1]
    assert b'literal %s %d' in results[5][1]
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    read = disk.read
    flash = ihex(read('/flash.hex'))
    assert flash == {**dict(enumerate(bytes.fromhex('0ae21be2010ffccf'))),65536:0x34,65537:0x12}, flash
    assert ihex(read('/data.hex')) == dict(enumerate(b'\x01\x02\x03\x04'))
    assert ihex(read('/sub/one.hex')) == dict(enumerate(bytes.fromhex('ffef00c00000')))
    assert ihex(read('/cond.hex'))=={0:1,1:0xe0}
    date = bytes(ihex(read('/date.hex')).values())
    assert len(date)==10 and date[4:5]==date[7:8]==b'-' and date.replace(b'-',b'').isdigit(),date
    obj = read('/demo file.obj')
    assert obj[:10]==bytes.fromhex('000000470000001a0902')
    assert obj[10:26]==b'AVR Object File\0' and obj.endswith(b'demo file.asm\0/lib/add.inc\0\0')
    assert obj[34]==1 and obj[43]==1 and obj[52]==1 and obj[61]==0
    assert b'C:000000 e20a' in read('/out.lst') and b'C:008000 1234' in read('/out.lst')
    assert b'start\t\tL\t0000\t0\n' in read('/out.map') and b'N\t\tC\t002a\t42\n' in read('/out.map')
    assert read('/bad.hex')==inputs['bad.hex'] and read('/dup.asm')==inputs['dup.asm']
    names = {item.name.lower() for item in disk.readdir('/')}
    for suffix in ('.hex','.obj','.eep.hex'):
        assert all(stem+suffix not in names for stem in ('fail','over','long','rec','self','tiny','short','args'))
    assert 'same' not in names
    print('PASS', len(cmds), 'guest AVRA commands, macro arguments, nested includes, sparse HEX checksums,')
    print('AVR records, listings, maps, RTC substitution, diagnostics and preserved files')
    for cmd, outputs in expected.items():
        for name, ref in outputs.items():
            data = read('/'+name)
            if name.endswith('.lst'):
                # The listing header contains host-local time.
                data, ref = (t.split(b'\n', 2)[2] for t in (data, ref))
            assert data == ref, (cmd, name, len(data),len(ref),data[:60],ref[:60])
        print('PASS byte-exact original AVR outputs for',cmd)
    if not expected:
        print('SKIP original AVRA checkout unavailable')


if __name__=='__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tool', type=Path, help='use a private avra.bin')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-avra.',dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tool, args.require_upstream)
