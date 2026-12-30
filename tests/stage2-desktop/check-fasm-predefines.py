#!/usr/bin/env python3
"""Assemble the original FASM dialog text with Tup-style command-line definitions."""
import argparse
from pathlib import Path
import re
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
cli = runpy.run_path(str(HERE/'check-fasm-cli.py'))
suite, ROOT, FASM = (cli[k] for k in ('suite', 'ROOT', 'FASM'))
programs = suite['REFERENCE'].resolve().parents[1]


def original(require):
    table = programs/'develop/fasm/1.73/traslations.inc'
    mouse = programs/'other/mousepos/mousepos.asm'
    if require and not (table.is_file() and mouse.is_file()):
        raise FileNotFoundError(f'need {table} and {mouse}')
    texts = b"""include 'lang.inc'
if lang eq ru_RU
text db 'RU',0
else
text db 'EN',0
end if
"""
    labels = """if lang eq ru_RU
    lb_gx cp866 "Экран X:", 0
else if lang eq es_ES
    lb_gx cp850 "Pantalla X:", 0
else
    lb_gx db "Screen X:", 0
end if
"""
    if table.is_file():
        texts = table.read_bytes()
        print('Using unmodified KolibriOS FASM 1.73 traslations.inc')
    if mouse.is_file():
        body = mouse.read_text()
        first = body.index('if lang eq ru_RU')
        labels = body[first:body.index('end if', first)+6]
        print('Using original mousepos language branches and strings')
    # FASM 1 encoding macros are separate from the conditional block.
    # Encode each literal here and leave its enclosing branch intact.
    strings = {'ru_RU': [], 'es_ES': [], 'en_US': []}
    block = bytearray()
    for line in labels.splitlines():
        m = re.fullmatch(r'\s*(\w+)\s+(cp866|cp850|db)\s+"(.*)",\s*0', line)
        if m:
            name, op, text = m.groups()
            lang = {'cp866':'ru_RU', 'cp850':'es_ES', 'db':'en_US'}[op]
            value = text.encode('ascii' if op == 'db' else op)
            strings[lang].append(value+b'\0')
            block += name.encode()+b" db '"+value+b"', 0\n"
        else:
            block += line.encode()+b'\n'
    # Decode the two data branches independently of the assembler.
    def rendered(part):
        result = bytearray()
        for line in part.splitlines():
            if re.search(br'\bdb\s', line):
                result += b''.join(re.findall(br"'([^']*)'", line))
                if line.rstrip().endswith(b',0'):
                    result.append(0)
        return bytes(result)
    ru, en = texts.split(b'if lang eq ru_RU', 1)[1].split(b'else', 1)
    return texts, bytes(block), {lang: rendered(ru if lang == 'ru_RU' else en)+b''.join(rows)
                                 for lang, rows in strings.items()}


def check(work, kernel, tools, require):
    manifest = cli['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {k: path for k, path in manifest.items() if k in ('/FASM', '/PROGRAMS/FASM.BIN')
             or k.startswith('/FASM/')}
    if tools:
        extra['/PROGRAMS/FASM.BIN'] = tools/'fasm.bin'
    texts, block, expected = original(require)
    inputs = {
        'src/test.asm': b"use32\norg 0\ninclude 'parts.inc'\n",
        'src/parts.inc': b"include 'traslations.inc'\ninclude 'mouse.inc'\n",
        'src/traslations.inc': texts, 'src/lang.inc': b'; supplied by -dlang=...\n',
        'src/mouse.inc': block,
        'flags.asm': b"""use64
org 100400000h
if UEFI & extended_primary_loader
boot:
    db UEFI,extended_primary_loader
    dd derived
else
    err
end if
""",
        'data.asm': b"db TEXT,0,LIST\ndb OFFSET_VALUE+1\n",
        'target.asm': b"""format ELF64
section '.text' executable
public selected
selected:
if target eq x64
    mov eax, 42
else
    mov eax, 3
end if
    ret
""",
        'main.c': b'int selected(void); int main(void) { return selected(); }\n',
        'plain.asm': b"db 42\n", 'invalid.asm': b"db missing_name\n",
    }
    for name, data in inputs.items():
        path = work/name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)
        extra['/'+name] = path
    flags = '-dUEFI=1 -dextended_primary_loader=1 -i "derived = UEFI + 41" '
    cases = [
        (FASM+'--help', 0),
        (FASM+'-dlang=ru_RU /src/test.asm /ru', 0),
        (FASM+'-Dlang=en_US /src/test.asm /en', 0),
        (FASM+'-d lang=es_ES /src/test.asm /es', 0),
        (FASM+'-n -d '+flags+'/flags.asm /test.bin', 0),
        (FASM+'-d LIST=1,2,3 "-dTEXT=\'K64 test\'" "-dOFFSET_VALUE=2 + 3" /data.asm /list', 0),
        (FASM+'-dFLAG= /plain.asm /blank', 0),
        (FASM+'-dlang=ru_RU -dlang=es_ES /src/test.asm /replace', 0),
        (FASM+'-dlang=en_US -s /labels.dbg /src/test.asm /labelled', 0),
        (FASM+'-d flags.asm,test.bin,/', 2),
        (FASM+'-dlang=ru_RU /invalid.asm /test.bin', 2),
        (FASM+'-dUEFI=1 /flags.asm /test.bin', 2),
        (FASM+'-dtarget=x64 /target.asm', 0),
        ('/main.c /target.o -o /proof.bin', 0),
        ('!/proof.bin', 42),
    ]
    invalid = ['-d=1', '-dno_value', '-d1name=value', '-da-b=4', '"-dx y=1"', '-d'+'a'*256+'=1']
    cases += [(FASM+bad+' /plain.asm /test.bin', 1) for bad in invalid]
    answers = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in cases], memory=256)
    for (cmd, expected_rc), (rc, log) in zip(cases, answers, strict=True):
        assert rc == expected_rc, (cmd, expected_rc, rc, log[:600])
    assert b'-dNAME=VALUE' in answers[0][1]
    assert not answers[4][1] and b'missing_name' in answers[10][1]
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/ru') == expected['ru_RU']
    assert read('/en') == read('/labelled') == expected['en_US']
    assert read('/es') == read('/replace') == expected['es_ES']
    assert read('/test.bin') == bytes([1, 1, 42, 0, 0, 0])
    assert read('/test.dbg') == b'0x100400000 boot\r\n'
    assert b'0x0 text\r\n' in read('/labels.dbg')
    assert read('/list') == b'K64 test\0\x01\x02\x03\x06'
    assert read('/blank') == b'*'
    print(f'PASS {len(cases)} guest commands, language selection, nested includes, numeric and text definitions')
    print('PASS standalone -d, 64-bit KolDbg addresses, diagnostics and output preservation')
    print('PASS KTCC linked ELF64 selected by -dtarget=x64 and the program returned 42')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tools', type=Path, help='directory with private fasm.bin')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-fasm-def.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tools.resolve() if args.tools else None,
              args.require_upstream)
