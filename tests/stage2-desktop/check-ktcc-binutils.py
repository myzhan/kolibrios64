#!/usr/bin/env python3
"""Exercise standalone x86-64 AS and LD, including rebuilding both in K64."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
symbols = runpy.run_path(str(HERE/'check-ktcc-options.py'))['symbols']
ROOT, SDK = suite['ROOT'], suite['SDK']


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    # The checkout maps the whole SOURCE directory plus driver files.
    # A captured FAT manifest instead lists individual files under SOURCE/.
    source = SDK+'SOURCE'
    extra = {p: f for p, f in files.items() if p.upper()==source or p.upper().startswith(source+'/') or p in (
        SDK+'BOOT.TXT', SDK+'LIB/LIBC.A', '/PROGRAMS/AR.BIN', '/PROGRAMS/AS.BIN',
        '/PROGRAMS/LD.BIN', '/SYS/DEVELOP/AS', '/SYS/DEVELOP/LD', '/SYS/DEVELOP/LD-NEW')}
    inputs = {
        'entry': '.text\n.globl entry\nentry:\n call answer\n ret\n',
        'answer.s': '.text\n.globl answer\nanswer:\n mov $42,%eax\n ret\n',
        'main.c': 'extern int answer(void); int main(void){return answer();}\n',
        'add.S': '#include "amount.h"\n.text\n.globl sum\nsum:\n mov $SUM,%eax\n ret\n',
        'amount.h': '#define SUM (BASE+2)\n',
        'obj.ld': 'INPUT(/main.o /libanswer.a)\n',
        'link.rsp': '-m\nelf_x86_64\n--entry=entry\n-nostdlib\n/entry.o\n-L/\n-lanswer\n',
        'bad.s': 'this_is_not_an_instruction\n',
    }
    for name, src in inputs.items():
        (work/name).write_text(src)
        extra['/'+name] = work/name
    commands = []

    def add(cmd, rc=0, marker=b'', stdin=b''):
        commands.append((cmd, rc, marker, stdin))

    asm = '!/sys/develop/as '
    ld = '!/sys/develop/ld '
    add(asm+'--version', marker=b'as (KolibriOS64 KTCC')
    add(ld+'--version', marker=b'ld (KolibriOS64 KTCC')
    add(asm+'--64 /entry -o /entry.o')
    add(asm+'/answer.s --output=/answer.obj')
    add('!/programs/ar.bin rcs /libanswer.a /answer.obj')
    add(ld+'@/link.rsp --output /exe')
    add('!/exe', 42)
    add('-c /main.c -o /main.o')
    add(ld+'--relocatable /main.o --start-group /libanswer.a --end-group -o /all')
    add('!/sys/develop/ld-new /all -o /run')
    add('!/run', 42)
    add(ld+'-T /obj.ld -o /script')
    add('!/script', 42)
    add(asm+'--MD /add.d -I/ -DBASE=43 /add.S -o /add.o')
    add(ld+'-e sum -nostdlib /add.o -o /sum')
    add('!/sum', 45)
    add(asm+'-o /both.o /entry /answer.s')
    add(ld+'-e entry -nostdlib /both.o -o /both')
    add('!/both', 42)
    add(asm+'--defsym high=0x10000002a -o /stdin.o -', stdin=inputs['answer.s'].encode()+b'\x04')
    add(asm+'-o /implicit.o', stdin=inputs['answer.s'].encode()+b'\x04')
    add(ld+'--shared /implicit.o -o /answer.k64')
    add(asm+'--32 /answer.s -o /answer.obj', 1, b'unsupported as option')
    add(asm+'/bad.s -o /answer.obj', 1)
    add(asm+'/entry -o /ENTRY', 1, b'would replace')
    add(ld+'-m elf_i386 /main.o -o /exe', 1, b'elf_x86_64')
    add(ld+'-nostdlib -e entry /entry.o -o /exe', 1, b'answer')
    add(ld+'-r /main.o -o /main.o', 1, b'would replace')
    add(ld+'-run /main.c', 1, b'unsupported ld option')
    add(ld+'--start-group /main.o', 1, b'missing --end-group')
    add('!/exe', 42)
    for tool in ('as', 'ld'):
        add(f'-D{tool.upper()}_FRONTEND @{SDK.lower()}boot.txt -o /{tool}')
    add('!/as /answer.s -o /guest.o')
    add('!/ld /main.o /guest.o -o /guest')
    add('!/guest', 42)
    results = suite['run_batch'](work, bin_dir, extra, [c[0] for c in commands],
                                 stdin=[c[-1] for c in commands], memory=384)
    for (cmd, expected, marker, _), (rc, log) in zip(commands, results, strict=True):
        assert rc == expected and marker in log, (cmd, rc, log[-480:])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    for name, source in inputs.items():
        assert fs.read('/'+name.upper()) == source.encode()
    for name in ('/GUEST.O', '/ANSWER.OBJ', '/STDIN.O', '/BOTH.O', '/ALL'):
        assert symbols(fs.read(name))['answer'][1] != 0
    assert symbols(fs.read('/IMPLICIT.O'))['answer'] == symbols(fs.read('/ANSWER.OBJ'))['answer']
    assert fs.read('/ANSWER.K64').startswith(b'K64LIB03')
    assert b'answer' in fs.read('/ANSWER.DEF')
    assert symbols(fs.read('/STDIN.O'))['high'][2] == 0x10000002a
    assert b'/amount.h' in fs.read('/ADD.D').lower()
    print('PASS standalone and guest-built AS/LD, ELF64, archive groups, scripts, stdin,')
    print('     source and output protection,', len(commands), 'commands')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-as-ld-') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
