#!/usr/bin/env python3
"""Assemble original KolibriOS UTF-8 strings in K64 and check the encoded bytes."""
import argparse
from pathlib import Path
import re
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
defs = runpy.run_path(str(HERE/'check-fasm-predefines.py'))
cli, suite, ROOT, FASM, programs = (defs[k] for k in ('cli', 'suite', 'ROOT', 'FASM', 'programs'))
kernel = programs.parent/'kernel/trunk'
BASE = 0x100400000


def sources(require):
    paths = {'all.inc': kernel/'data32.inc', 'data32et.inc': kernel/'data32et.inc',
             'data32sp.inc': kernel/'data32sp.inc', 'charset.inc': programs/'develop/charsets/charsets.asm',
             'piano.inc': programs/'media/piano/piano.asm'}
    missing = [p for p in paths.values() if not p.is_file()]
    if missing and require:
        raise FileNotFoundError(missing)
    if missing:
        return {k: v.encode() for k, v in {
            'all.inc': """if lang eq ru_RU
boot_initirq cp866 'Инициализация IRQ',0
else if lang eq es_ES
include 'data32sp.inc'
else if lang eq et_EE
include 'data32et.inc'
else
boot_initirq db 'Initialize IRQ',0
end if
""",
            'data32sp.inc': "boot_initirq:cp850 'Configuración',' del IDE',0\n",
            'data32et.inc': "boot_initirq latin1 'Algväärtustan IRQ',0\n",
            'charset.inc': 'title cp866 "Таблицы Символов", 0\n',
            'piano.inc': """if lang eq ru_RU
cp_main cp866 "Пианино", 0
else if lang eq es_ES
cp_main cp850 "distribución", 0
else
cp_main db "Toy Piano", 0
end if
""",
        }.items()}
    data = {k:p.read_bytes() for k,p in paths.items()}
    # Keep the kernel language switch and its actual nested includes.
    # The Spanish and Estonian files go to the assembler in full.
    for key, last in [('all.inc', b';new_process_loading'), ('piano.inc', b'end if'),
                      ('charset.inc', b'else if lang eq es_ES')]:
        raw = data[key].split(b'if lang eq ru_RU', 1)[1]
        if key != 'charset.inc':
            raw = b'if lang eq ru_RU'+raw
        data[key] = raw[:raw.index(last)+(6 if key == 'piano.inc' else 0)]
    print('Using original data32 language switch, data32sp.inc, data32et.inc, Charsets and Piano strings')
    return data


def encoded(data, directive):
    # Independent expected bytes from the original directives. Each data
    # record here consists of one or more literals and a zero terminator.
    expected = bytearray()
    for line in data.decode().splitlines():
        row = re.fullmatch(r'\s*\w+\s*:?\s*'+directive+r'\s+(.+),\s*0\s*', line)
        if not row:
            continue
        values = row[1]
        quote = values[0]
        assert quote in "'\"" and values.endswith(quote), values
        text = ''.join(values[1:-1].split(quote+','+quote))
        expected += text.encode(directive)+b'\0'
    assert expected
    return bytes(expected)


def check(work, bin_dir, tools, require):
    files = cli['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {k: path for k, path in files.items() if k in ('/FASM', '/PROGRAMS/FASM.BIN')
             or k.startswith('/FASM/')}
    if tools:
        extra['/PROGRAMS/FASM.BIN'] = tools/'fasm.bin'
        extra['/FASM/encoding.inc'] = tools/'encoding.inc'
    data = sources(require)
    data['boot.asm'] = b"include 'encoding.inc'\ninclude 'all.inc'\n"
    data['charset.asm'] = b"include 'encoding.inc'\ninclude 'charset.inc'\n"
    # RECT in programs/macros.inc declares four constants without bytes.
    data['piano.asm'] = b"""include 'encoding.inc'
struc RECT a,b,c,d
    .X = a
    .Y = b
    .W = c
    .H = d
end struc
include 'piano.inc'
"""
    data['table.asm'] = b"include 'encoding.inc'\ninclude 'encoding.inc'\n"
    for enc in ('cp866', 'cp850', 'latin1'):
        data['table.asm'] += (enc+' 0,').encode()+b','.join(str(i).encode() for i in range(1,128))
        # Present C1 controls as numeric UTF-8 bytes to the assembler.
        high = bytes(range(128,256)).decode(enc).encode()
        data['table.asm'] += b'\n'+enc.encode()+b' '+b','.join(str(i).encode() for i in high)+b'\n'
    boxes = '─│┌┐└┘┬┴║'
    data['table.asm'] += f"latin1 '{boxes}',0\n".encode()
    data['map.asm'] = """use64
org 100400000h
include 'encoding.inc'
first: cp866 "Ё", 0xD1, 0x91, 0
second cp850 '¿', 'ñ', 3+4, 0
last latin1 'À', 0
dq first,second,last
""".encode()
    invalid = [
        ('cp866 0x80', b'leading byte'), ('cp850 0xc0,0x80', b'leading byte'),
        ('cp850 0xe0,0x80,0xaf', b'scalar'), ('cp866 0xed,0xa0,0x80', b'scalar'),
        ('cp850 0xf4,0x90,0x80,0x80', b'scalar'), ('latin1 0xf0,0x90', b'Truncated'),
        ('latin1 0xc3,0x41', b'continuation'), ('cp866 "漢"', b'CP866'),
        ('cp850 "Я"', b'CP850'), ('latin1 "🌳"', b'Latin-1'),
    ]
    cases = [
        (FASM+f'-dlang={lang} -dpreboot_blogesc=1 /boot.asm /{lang}', 0)
        for lang in ('ru_RU', 'es_ES', 'et_EE')
    ]
    cases.extend([(FASM+'-dlang=es_ES /piano.asm /piano.es', 0),
                  (FASM+'-dlang=ru_RU /piano.asm /piano.ru', 0),
                  (FASM+'/charset.asm /charset', 0), (FASM+'/table.asm /table', 0),
                  (FASM+'-s /map.dbg /map.asm /map.bin', 0)])
    for i, (source, _) in enumerate(invalid):
        data[f'bad{i}.asm'] = ("include 'encoding.inc'\n"+source+'\n').encode()
        cases.append((FASM+f'-s /map.dbg /bad{i}.asm /map.bin', 2))
    for name, raw in data.items():
        path = work/name
        path.write_bytes(raw)
        extra['/'+name] = path
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=256)
    for (cmd, want), (rc, log) in zip(cases, results, strict=True):
        assert rc == want, (cmd, rc, log[:650])
    for (src, message), (_, log) in zip(invalid, results[-len(invalid):], strict=True):
        assert message in log, (src, log[:650])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    for out, src, encoding in [('ru_RU', 'all.inc', 'cp866'), ('es_ES', 'data32sp.inc', 'cp850'),
                               ('et_EE', 'data32et.inc', 'latin1'), ('piano.es', 'piano.inc', 'cp850'),
                               ('piano.ru', 'piano.inc', 'cp866'), ('charset', 'charset.inc', 'cp866')]:
        want = encoded(data[src], encoding)
        got = read('/'+out)
        assert got == want, (out, len(got), len(want))
    assert read('/table') == bytes(range(256))*3+boxes.encode('cp866')+b'\0'
    assert read('/map.bin') == b'\xf0\xf1\0\xa8\xa4\x07\0\xc0\0'+struct.pack('<3Q', BASE, BASE+3, BASE+7)
    assert read('/map.dbg').splitlines() == [b'0x100400000 first', b'0x100400003 second', b'0x100400007 last']
    print(f'PASS {len(cases)} guest commands, UTF-8 boot and application strings, 768 round trips and DOS borders')
    print('PASS 64-bit label addresses, invalid Unicode and preserved binary and map after conversion errors')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tools', type=Path, help='directory with private fasm.bin and encoding.inc')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-fasm-encoding.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tools.resolve() if args.tools else None,
              args.require_upstream)
