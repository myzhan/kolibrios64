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
        'asset.c': '''
extern unsigned char _binary__font_dat_start[], _binary__font_dat_end[], slice[];
int main(void) {
    unsigned char *p = _binary__font_dat_start;
    if (_binary__font_dat_end - p != 8192) return 1;
    for (int i = 0; i < 8192; ++i) if (p[i] != (i & 255)) return 2;
    if (slice[0] != 99 || slice[7] != 42) return 3;
    for (int i = 0; i < 6; ++i) if (slice[1+i] != p[4093+i]) return 4;
    return 42;
}
''',
        'slice.s': '.data\n.globl slice\nslice:\n.byte 99\n.incbin "piece.dat",4096-3,6\n.byte 42\n',
        'tail.s': '.data\n.incbin "/font.dat",8188\n',
        'badbin.s': '.data\n.incbin "/font.dat",8191,2\n',
        'none.s': '.data\n.incbin "/absent.dat"\n',
        'embed.c': '__asm__(".data\\n.incbin \\"/font.dat\\"\\n.text");\n',
    }
    for name, src in inputs.items():
        (work/name).write_text(src)
        extra['/'+name] = work/name
    asset = bytes(range(256))*32
    (work/'font.dat').write_bytes(asset)
    extra['/FONT.DAT'] = extra['/BLOB/PIECE.DAT'] = work/'font.dat'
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
    add(ld+'-r -b binary -z noexecstack -o /font.o /font.dat')
    add(asm+'-I/blob --MD /slice.d /slice.s -o /slice.o')
    add(asm+'/tail.s -o /tail.o')
    add('-c /embed.c -o /embed.o')
    add('-c /asset.c -o /asset.o')
    add(ld+'/asset.o /slice.o /font.o -o /asset')
    add('!/asset', 42)
    add(ld+'--format=binary /font.dat -b elf64-x86-64 /asset.o /slice.o -o /mixed')
    add('!/mixed', 42)
    add(ld+'-r -b binary /font.dat -o /FONT.DAT', 1, b'would replace')
    add(ld+'--format coff /font.dat -o /font.o', 1, b'unsupported ld input format')
    add(asm+'/slice.s -I/blob -o /BLOB/PIECE.DAT', 1, b'would replace')
    add(asm+'/badbin.s -o /slice.o', 1, b'invalid binary range')
    add(asm+'/none.s -o /slice.o', 1, b'cannot open')
    for tool in ('as', 'ld'):
        add(f'-D{tool.upper()}_FRONTEND @{SDK.lower()}boot.txt -o /{tool}')
    add('!/as /answer.s -o /guest.o')
    add('!/ld /main.o /guest.o -o /guest')
    add('!/guest', 42)
    add('!/as -I/blob /slice.s -o /part.o')
    add('!/ld /asset.o /part.o --format binary /font.dat -o /packed')
    add('!/packed', 42)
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
    assert fs.read('/FONT.DAT') == asset
    assert fs.read('/BLOB/PIECE.DAT') == asset
    assert b'/blob/piece.dat' in fs.read('/SLICE.D').lower()
    obj = fs.read('/FONT.O')
    table = symbols(obj)
    bind, section, value, _ = table['_binary__font_dat_start']
    assert bind == 1 and 0 < section < 0xff00 and value == 0
    assert table['_binary__font_dat_end'] == (1, section, len(asset), 0)
    assert table['_binary__font_dat_size'] == (1, 0xfff1, len(asset), 0)
    assert b'.note.GNU-stack\0' in obj and asset in obj
    assert asset in fs.read('/EMBED.O')
    assert asset[-4:] in fs.read('/TAIL.O')
    assert b'\x63'+asset[4093:4099]+b'\x2a' in fs.read('/SLICE.O')
    print('PASS LD binary assets, AS .incbin with include paths and dependencies, C inline assembly')
    print('PASS standalone and guest-built AS/LD, ELF64, archive groups, scripts, stdin,')
    print('     source and output protection,', len(commands), 'commands')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-as-ld-') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
