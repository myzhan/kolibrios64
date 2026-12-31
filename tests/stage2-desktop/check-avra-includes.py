#!/usr/bin/env python3
"""Exercise each original AVR register file with the installed and rebuilt AVRA."""
import argparse
from pathlib import Path
import re
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
tool = runpy.run_path(str(HERE/'check-ktcc-avra.py'))
avra, suite, ROOT = (tool[k] for k in ('avra','suite','ROOT'))
INCLUDE = '/KOLIBRIOS/DEVELOP/AVRA/INCLUDE'
# Shipped .inc files whose .device name has no entry in AVRA 1.3.0.
UNLISTED = set('''ATmega165 ATmega169 ATmega2560 ATmega2561 ATmega3250 ATmega325 ATmega3290
                  ATmega329 ATmega406 ATmega649 ATmega64 ATmega8535 AT90PWM2 AT90PWM3'''.split())


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {key:payload for key,payload in files.items() if key.startswith((tool['SOURCE'], INCLUDE+'/'))
             or key in (INCLUDE,tool['RECIPE'],tool['INSTALLED'])}
    commands = ['@'+tool['RECIPE'].lower()+' -o '+tool['STOCK']]
    definitions = sorted((avra['UPSTREAM']/'includes').glob('*.inc'))
    assert len(definitions)==45
    for i, header in enumerate(definitions):
        # RAMEND differs by part. Use low/high to verify both symbol lookup
        # and the split immediate field of AVR LDI, without accessing hardware.
        source = work/f'part{i}.asm'
        source.write_text(f'.include "{header.name}"\n.cseg\nldi r16,low(RAMEND)\nldi r17,high(RAMEND)\n')
        for prefix,app in [('s',tool['STOCK']),('n',tool['INSTALLED'])]:
            name = f'{prefix}{i}.asm'
            extra['/'+name] = source
            commands.append(f'!{app} -I {INCLUDE} {name}')
    results = suite['run_batch'](work,bin_dir,extra,commands,memory=256)
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    assert results[0][0]==0, results[0]
    count = 0
    for i, header in enumerate(definitions):
        data = header.read_bytes()
        assert fs.read(INCLUDE+'/'+header.name.upper())==data
        device = re.search(rb'(?im)^\.device\s+(\w+)',data)[1].decode()
        ram = int(re.search(rb'(?im)^\.equ\s+RAMEND\s*=\s*(0x[0-9a-f]+)',data)[1],16)
        expected = bytes((ram&15,0xe0|((ram>>4)&15),0x10|((ram>>8)&15),0xe0|((ram>>12)&15)))
        for j,prefix in enumerate(('s','n')):
            rc,log = results[1+2*i+j]
            if device in UNLISTED:
                assert rc == 1 and b'Unknown device: '+device.encode() in log, (device, prefix, rc, log[:700])
                assert b'Line to' not in log, (device, prefix, log[-400:])
            else:
                assert rc == 0, (device, prefix, rc, log[-500:])
                code = avra['ihex'](fs.read(f'/{prefix}{i}.hex'))
                assert code==dict(enumerate(expected)),(header,code,expected)
                count += 1
    assert len(results) == len(commands) and count == 2*(len(definitions)-len(UNLISTED))
    print('PASS both AVRA builds, 45 original .inc files, 31 RAMEND encodings and 14 unknown device diagnostics each')


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-avr-includes.') as tmp:
        check(Path(tmp),p.parse_args().bin_dir.resolve())
