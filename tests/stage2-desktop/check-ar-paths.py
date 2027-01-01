#!/usr/bin/env python3
"""Exercise full member paths and safe extraction in native ar on an isolated disk."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
bsd = runpy.run_path(str(HERE/'check-ar-bsd.py'))
thin = runpy.run_path(str(HERE/'check-ar-thin.py'))['thin']
ROOT, MAGIC, member, inspect = (bsd[k] for k in ('ROOT', 'MAGIC', 'member', 'inspect'))
AR = '!/programs/ar.bin '
NATIVE = '!/SYS/DEVELOP/AR '
RANLIB = '!/SYS/DEVELOP/RANLIB '
COPY = '!/SYS/DEVELOP/OBJCOPY '
STRIP = '!/SYS/DEVELOP/STRIP '
FIRST, SECOND = 'native_dispatch_first.o', 'native_dispatch_second.o'
SHORT = 'native_dispatch'


def regular(entries):
    table = body = b''
    for name, content in entries:
        body += member('/'+str(len(table)), content)
        table += name.encode()+b'/\n'
    return MAGIC+member('//', table)+body


def check(work, bin_dir, tools):
    manifest = fixture_manifest(suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {path: manifest[path] for path in ('/PROGRAMS/AR.BIN', '/SYS/DEVELOP/AR', '/SYS/DEVELOP/RANLIB',
                                             '/SYS/DEVELOP/OBJCOPY', '/SYS/DEVELOP/STRIP')}
    # The seed archive gives the guest writable copies, so a refusal cannot
    # merely be a consequence of the read-only fixture attribute.
    seed = b''.join(member(name+'/', content) for name, content in (
        ('bsd.a', bsd['big_archive']([('src/old', b'old')], '__.SYMDEF_64 SORTED')),
        ('inline.a', MAGIC+member('a/note/', b'inline')),
        ('dot.a', regular([('abcdefghijklmn.o', b'cut at dot')])),
        ('utf.a', regular([('abcdefghijklmné.o', b'cut inside UTF-8')])),
        ('victim', b'original'),
    ))
    files = {
        '/seed.a': MAGIC+seed,
        '/one.c': b'int one(void) { return 17; }\n',
        '/two.c': b'int two(void) { return 25; }\n',
        '/main.c': b'int one(void),two(void); int main(void){return one()+two()!=42;}\n',
        '/first.c': b'int native_dispatch_one(void) { return 17; }\n',
        '/second.c': b'int native_dispatch_two(void) { return 25; }\n',
        '/fixed.c': b'int native_dispatch_one(void),native_dispatch_two(void);\n'
                    b'int main(void){return native_dispatch_one()+native_dispatch_two()!=42;}\n',
        '/pair.c': b'int one(void); int both(void) { return one()+25; }\n',
        '/client.c': b'int packaged_both(void); int main(void){return packaged_both();}\n',
        '/b/sub dir/keep': b'x',
        # An old short path sits in the 16-byte header. LLVM stops at
        # its first slash. Rewrites must use // and honor earlier offsets.
        '/inline-path.a': MAGIC+member('a/note/', b'inline'),
        '/padded.a': (MAGIC+member('//', b'notes/a/\n\n')+member('/0', b'first')
                      +member('a/leaf/', b'left')+member('b/leaf/', b'right')),
        '/a/in': b'left', '/b/in': b'right', '/a/long input name': b'long',
        '/a/args.rsp': b'xP /rsp.a',
        '/a/job.mri': b'OPEN /script.a\nEXTRACT job.mri\nEND\n',
        '/ok.mri': b'OPEN /out.a\nEXTRACT leaf\nEND\n',
        '/fixed.rsp': f'--target=elf64-x86-64 rcfS /fixed.a /a/{FIRST}'.encode(),
        '/rsp.a': regular([('a/args.rsp', b'bad')]),
        '/script.a': regular([('a/job.mri', b'bad')]),
        '/a/self.a': regular([('a/self.a', b'bad')]),
        '/out.a': regular([('a/same', b'left'), ('b/same', b'right'),
                           ('a/./leaf', b'leaf'), ('./b/only', b'only'),
                           ('a/repeat', b'first'), ('a/repeat', b'second')]),
        '/conflict.a': regular([('victim', b'bad'), ('a/note', b'a'), ('./A/NOTE', b'b')]),
        '/mixed.a': regular([('victim', b'bad'), ('/victim', b'bad')]),
        '/bad.mri': b'OPEN /absolute.a\nEXTRACT victim\nEND\n',
    }
    unsafe = ['../victim', 'a/../victim', 'a//name', 'a/', 'a/..', 'a\\bad',
              '1:/victim', 'k:/victim', 'a/0:/victim', 'x'*256, 'a/./.']
    protected = ['./rd/1/f', 'HD0/1/f', 'vblk0/1/f', 'tmp0/f', 'usbhd0/1/f',
                 'nvme0/1/f', 'vd0/f', 'k/f', 'kolibrios/f', 'absent/sub/file', 'a/in/file']
    for i, name in enumerate(unsafe+protected):
        files[f'/bad{i}.a'] = regular([('victim', b'bad'), (name, b'bad')])
    for i, (name, data) in enumerate(files.items()):
        path = work/f'input-{i}'
        path.write_bytes(data)
        extra[name] = path
    # KTCC needs a loadable section for the extra bytes at final link.
    edit = '--prefix-symbols packaged_ --add-section .stamp=/a/in --set-section-flags .stamp=alloc '
    cases = [
        ('-c /one.c -o /a/unit.o', 0), ('-c /two.c -o /b/unit.o', 0),
        (AR+'x /seed.a', 0),
        (AR+'rPc /lib.a a/unit.o b/unit.o', 0),
        (AR+'tP /lib.a unit.o', 1),
        (AR+'tP /lib.a A/unit.o', 1),
        (AR+'t /lib.a unit.o', 0),
        (AR+'rP /lib.a b/unit.o', 0),
        (AR+'mPb a/unit.o /lib.a b/unit.o', 0),
        (AR+'qP /lib.a b/unit.o', 0),
        (AR+'dNP 2 /lib.a b/unit.o', 0),
        (AR+'s /lib.a', 0),
        (AR+'t /lib.a', 0),
        ('/main.c /lib.a -o /go.bin', 0), ('!/go.bin', 0),
        (AR+'qc /plain.a a/in b/in', 0),
        (AR+'qPc /full.a a/in b/in "a/long input name"', 0),
        (AR+'pP /full.a b/in', 0),
        (AR+'p /full.a b/in', 0),
        (AR+'dP /full.a a/in', 0),
        (AR+'r /full.a a/in', 0),
        (AR+'rPc /absolute.a /victim', 0),
        (AR+'pP /absolute.a /victim', 0),
        (AR+'x /absolute.a', 1),
        (AR+'-M /bad.mri', 1),
        (AR+'qP /absolute.a ./absolute.a', 1),
        (AR+'rP /absolute.a a/../victim', 1),
        (AR+'qP /absolute.a 0:/victim', 1),
        (AR+'rP /bsd.a a/unit.o b/unit.o', 0),
        (AR+'dP /bsd.a src/old', 0),
        (AR+'s /inline.a', 0), (AR+'x /inline.a note', 0),
        (AR+'rcTP /thin.a a/unit.o b/unit.o', 0),
        (AR+'rTP /thin.a b/unit.o', 0),
        (AR+'dP /thin.a a/unit.o', 0),
        (AR+'xP /thin.a b/unit.o', 1),
        (AR+'xP /out.a a/same b/same ./b/only', 0),
        (AR+'xPN 2 /out.a a/repeat', 0),
        (AR+'-M /ok.mri', 0),
        (AR+'x /mixed.a', 1),
        (AR+'xP /conflict.a', 1),
        (AR+'xP /a/self.a', 1),
        (AR+'@/a/args.rsp', 1),
        (AR+'-M /a/job.mri', 1),
        # Both object names and both symbol names have identical 15-byte
        # prefixes. Only the member names may be shortened.
        (f'-c /first.c -o /a/{FIRST}', 0), (f'-c /second.c -o /b/{SECOND}', 0),
        (NATIVE+'@/fixed.rsp', 0), (NATIVE+f'qfS /fixed.a /b/{SECOND}', 0),
        (RANLIB+'-D /fixed.a', 0),
        (NATIVE+'t --target elf64-x86-64 /fixed.a', 0),
        (NATIVE+f'tf /fixed.a {FIRST} {SECOND}', 0),
        (NATIVE+f'xNf 2 /fixed.a {SECOND}', 0),
        (NATIVE+f'xNf 3 /fixed.a {FIRST}', 1),
        ('/fixed.c /fixed.a -o /fixed.bin', 0), ('!/fixed.bin', 0),
        # Convert long names on rewrite and replace by normalized prefix.
        (NATIVE+f'rc /edit.a /a/{FIRST} /a/unit.o', 0),
        (NATIVE+f'rf /edit.a /b/{SECOND}', 0),
        (NATIVE+f'mfb {SECOND} /edit.a unit.o', 0),
        (NATIVE+f'qf /edit.a /a/{FIRST}', 0),
        (NATIVE+f'dfN 2 /edit.a {SECOND}', 0),
        (NATIVE+f'qc /convert.a /a/{FIRST} /b/{SECOND}', 0),
        (NATIVE+f'df /convert.a {FIRST}', 1),
        (NATIVE+'sf /convert.a', 0),
        (NATIVE+'sf /dot.a', 1), (NATIVE+'sf /utf.a', 1),
        (NATIVE+'sf /thin.a', 1), (NATIVE+'sf /bsd.a', 1),
        (NATIVE+'sf /lib.a', 1), (NATIVE+'qPf /fixed.a /a/unit.o', 1),
        (NATIVE+'qTf /fixed.a /a/unit.o', 1),
        (NATIVE+'--target=elf64-x86-64 --target=pe-x86-64 s /fixed.a', 1),
        (NATIVE+'--target=elf64-x86-64 s /bsd.a', 1),
        ('-c /pair.c -o "/b/sub dir/unit.o"', 0),
        (NATIVE+'qcP /pathlib.a a/unit.o a/in "./b/sub dir/unit.o" b/in a/in', 0),
        (COPY+edit+'/pathlib.a /renamed.a', 0),
        (COPY+edit+'/a/unit.o /one.o', 0),
        (COPY+edit+'"/b/sub dir/unit.o" /pair.o', 0),
        (STRIP+'--strip-unneeded -o /release.a /renamed.a', 0),
        (STRIP+'--strip-unneeded -o /left.o /one.o', 0),
        (STRIP+'--strip-unneeded -o /right.o /pair.o', 0),
        (NATIVE+'tP /release.a "./b/sub dir/unit.o"', 0),
        ('/client.c /release.a -o /client.bin', 0), ('!/client.bin', 42),
        (STRIP+'-s -o /stripped.a /renamed.a', 0),
        (COPY+edit+'/bsd.a /bsdedit.a', 0), (STRIP+'-S /bsdedit.a', 0),
        (COPY+edit+'/b/unit.o /two.o', 0), (STRIP+'-S /two.o', 0),
        (STRIP+'-S -o /one.s /one.o', 0),
        (COPY+'/inline-path.a /plain-path.a', 0),
        (STRIP+'-S -o /newtable.a /padded.a', 0),
        (COPY+'/conflict.a /retained.a', 0),
        (COPY+'/mixed.a /victim', 1),
        *((STRIP+f'-S -o /victim /bad{i}.a', 1) for i in range(len(unsafe))),
        *((AR+f'xP /bad{i}.a', 1) for i in range(len(unsafe+protected))),
    ]
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases])
    output = {}
    for (cmd, expected), (status, out) in zip(cases, results, strict=True):
        assert status == expected, (cmd, expected, status, out[:512])
        output[cmd.removeprefix(AR)] = out
    assert output['t /lib.a unit.o'].splitlines() == [b'a/unit.o']
    assert output['t /lib.a'].splitlines() == [b'b/unit.o', b'a/unit.o']
    assert output['pP /full.a b/in'] == b'right'
    assert output['p /full.a b/in'] == b'left'
    assert output['pP /absolute.a /victim'] == b'original'
    assert b'conflicting outputs' in output['xP /conflict.a']
    assert b'would replace archive' in output['xP /a/self.a']
    assert b'would replace response' in output['@/a/args.rsp']
    assert b'would replace script' in output['-M /a/job.mri']
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    for name, data in files.items():
        assert read(name) == data, name
    a, b = read('/a/unit.o'), read('/b/unit.o')
    assert read('/go.bin').startswith(b'K64APP01')
    assert inspect(read('/lib.a')) == ([('b/unit.o', b), ('a/unit.o', a)],
                                        [('two', 'b/unit.o'), ('one', 'a/unit.o')])
    assert inspect(read('/plain.a')) == ([('in', b'left'), ('in', b'right')], [])
    assert inspect(read('/full.a')) == ([('in', b'left'), ('a/long input name', b'long')], [])
    assert inspect(read('/absolute.a')) == ([('/victim', b'original')], [])
    assert inspect(read('/inline.a')) == ([('a/note', b'inline')], [])
    assert bsd['parse_big'](read('/bsd.a'), '__.SYMDEF_64 SORTED') == (
        [('a/unit.o', a), ('b/unit.o', b)], '__.SYMDEF_64 SORTED', [('one', 0), ('two', 1)])
    assert thin(read('/thin.a')) == ([('b/unit.o', 0, len(b))], [('two', 0)])
    assert read('/a/note') == b'inline' and read('/victim') == b'original'
    assert read('/a/same') == b'left' and read('/b/same') == b'right'
    assert read('/a/leaf') == b'leaf' and read('/b/only') == b'only'
    assert read('/a/repeat') == b'second'
    assert read('/dot.a') == regular([('abcdefghijklmn.o', b'cut at dot')])
    assert read('/utf.a') == regular([('abcdefghijklmné.o', b'cut inside UTF-8')])
    for cmd in ('t --target elf64-x86-64 /fixed.a', f'tf /fixed.a {FIRST} {SECOND}'):
        assert output[NATIVE+cmd].splitlines() == [SHORT.encode()]*2
    first, second = read('/a/'+FIRST), read('/b/'+SECOND)
    assert read('/'+SHORT) == second and read('/fixed.bin').startswith(b'K64APP01')
    fixed = read('/fixed.a')
    assert fixed == read('/convert.a')
    assert inspect(fixed) == ([(SHORT, first), (SHORT, second)],
                              [('native_dispatch_one', SHORT), ('native_dispatch_two', SHORT)])
    assert inspect(read('/edit.a')) == ([('unit.o', a), (SHORT, second)],
                                        [('one', 'unit.o'), ('native_dispatch_two', SHORT)])
    # Member names alone cannot identify duplicate owners. Check both
    # symbol offsets against the actual headers and ELF bytes.
    count, left, right = struct.unpack_from('>III', fixed, 68)
    assert count == 2 and left < right
    for offset, obj in ((left, first), (right, second)):
        assert fixed[offset:offset+16] == SHORT.encode()+b'/'
        assert fixed[offset+60:offset+60+len(obj)] == obj
    print('PASS traditional System V names, duplicate offsets, ranlib and KTCC link')
    pair = './b/sub dir/unit.o'
    assert output[NATIVE+'tP /release.a "'+pair+'"'].splitlines() == [pair.encode()]
    assert read('/client.bin').startswith(b'K64APP01')
    assert read('/one.o') != a and read('/pair.o') != read('/b/sub dir/unit.o')
    for lib, left, right in [('renamed.a', 'one.o', 'pair.o'), ('release.a', 'left.o', 'right.o')]:
        # Every rewritten member must exactly match its standalone
        # counterpart, even after the symbol table and offset changes.
        obj, exports = inspect(read('/'+lib))
        assert obj == [('a/unit.o', read('/'+left)), ('a/in', b'left'), (pair, read('/'+right)),
                       ('b/in', b'right'), ('a/in', b'left')]
        assert exports == [('packaged_one', 'a/unit.o'), ('packaged_both', pair)]
    stripped, symbols = inspect(read('/stripped.a'))
    assert symbols is None and [p for p, _ in stripped] == [p for p, _ in obj]
    assert bsd['parse_big'](read('/bsdedit.a'), '__.SYMDEF_64 SORTED') == (
        [('a/unit.o', read('/one.s')), ('b/unit.o', read('/two.o'))],
        '__.SYMDEF_64 SORTED', [('packaged_one', 0), ('packaged_two', 1)])
    assert inspect(read('/plain-path.a')) == ([('a/note', b'inline')], None)
    assert inspect(read('/newtable.a')) == (
        [('notes/a', b'first'), ('a/leaf', b'left'), ('b/leaf', b'right')], None)
    assert read('/retained.a') == read('/conflict.a')
    assert b'invalid System V or BSD archive' in output[COPY+'/mixed.a /victim']
    print('PASS objcopy and strip on GNU/BSD member paths, rebuilt maps and a cross-member KTCC link')
    print(f'PASS {len(cases)} guest commands, GNU/BSD/thin paths, KTCC link and safe extraction')
    if tools:
        for lib, labels in [('newtable.a', ['notes/a', 'a/leaf', 'b/leaf']),
                            ('release.a', [p for p, _ in obj])]:
            (work/lib).write_bytes(read('/'+lib))
            names = subprocess.check_output([tools/'llvm-ar', 't', lib], cwd=work, text=True)
            assert names.splitlines() == labels, names
        table = subprocess.check_output([tools/'llvm-nm', '--print-armap', 'release.a'], cwd=work, text=True)
        assert 'packaged_one in a/unit.o' in table and 'packaged_both in '+pair in table, table
        (work/'fixed.a').write_bytes(fixed)
        listing = subprocess.check_output([tools/'llvm-ar', 't', 'fixed.a'], cwd=work, text=True)
        assert listing.splitlines() == [SHORT, SHORT], listing
        table = subprocess.check_output([tools/'llvm-nm', '--print-armap', 'fixed.a'], cwd=work, text=True)
        assert 'native_dispatch_one in '+SHORT in table and 'native_dispatch_two in '+SHORT in table, table
        (work/'lib.a').write_bytes(read('/lib.a'))
        listing = subprocess.check_output([tools/'llvm-ar', 't', 'lib.a'], cwd=work, text=True)
        assert listing.splitlines() == ['b/unit.o', 'a/unit.o'], listing
        table = subprocess.check_output([tools/'llvm-nm', '--print-armap', 'lib.a'], cwd=work, text=True)
        assert 'two in b/unit.o' in table and 'one in a/unit.o' in table, table
        print(f'PASS GNU path table and symbol offsets via llvm-ar and llvm-nm ({tools})')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    group = parser.add_mutually_exclusive_group()
    group.add_argument('--require-llvm', action='store_true')
    group.add_argument('--no-llvm', action='store_true')
    args = parser.parse_args()
    tools = None if args.no_llvm else bsd['llvm_tools']()
    if args.require_llvm and not tools:
        parser.error('Set LLVM_BIN to a directory containing llvm-ar and llvm-nm')
    with tempfile.TemporaryDirectory(prefix='k64-ar-paths.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tools)
