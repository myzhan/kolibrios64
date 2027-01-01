#!/usr/bin/env python3
"""Transform native static libraries in the guest and link through their rebuilt maps."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ar = runpy.run_path(str(HERE / 'check-ar.py'))
symbols = runpy.run_path(str(HERE / 'check-objcopy-symbols.py'))
ROOT, setup, ktcc, builder = (ar[n] for n in ('ROOT', 'setup', 'ktcc', 'builder'))
MAGIC, member, inspect = (ar[n] for n in ('MAGIC', 'member', 'inspect'))
elf, SECTION = symbols['inspect'], symbols['SECTION']
LONG = ar['LONG']


def sections(data):
    off, = struct.unpack_from('<Q', data, 40)
    entries = list(SECTION.iter_unpack(data[off:]))
    table, = struct.unpack_from('<H', data, 62)

    def payload(s):
        return data[s[4]:s[4]+s[5]]

    names = payload(entries[table])
    return {names[s[0]:names.index(0, s[0])].decode(): payload(s) for s in entries}


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    apps = ('RUN', 'TERM', 'OBJCOPY', 'STRIP', 'TCC', 'AR')
    manifest = {k: files[k] for k in (f'/PROGRAMS/{a}.BIN' for a in apps)}
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    runner = work / 'archive.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'objcopy-archive.asm', runner],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest['/ARCHIVE.BIN'] = runner
    sdk = Path(files['/KOLIBRIOS/DEVELOP/TCC/LIB/LIBC.A']).read_bytes()
    obj = symbols['fixture']()
    record = member('test.o/', obj)
    plain = MAGIC+record+member('test.o/', obj)+member('nothing/', b'')
    # A valid but stale map must be regenerated from the new symbols.
    # The first object includes a non-default timestamp, uid, gid and mode.
    special = b'1234        12    34    100755  '
    assert len(special) == 32
    stale = member('/', struct.pack('>II', 1, 82)+b'stale\0')
    mixed = MAGIC+stale+record[:16]+special+record[48:]+member('other.obj/', symbols['coff_fixture']())
    sources = {
        '/SEED.C': b'long bias=4; long seed(long n) { return n*2+bias; }\n',
        '/VERY_LONG_ANSWER_NAME.C': b'long seed(long); long answer(long n) { return seed(n)+1; }\n',
        # Eager extraction or an index pointing at the wrong member fails the link.
        '/UNUSED.C': b'long missing(void); long omit(void) { return missing(); }\n',
        '/MAIN.C': b'long api_calculate(long); int main(void) { return api_calculate(19)!=43; }\n',
        '/NAMES': b'seed scale\nanswer calculate\n',
        '/LIB/KEEP': b'x',
        '/NOTE.TXT': b'first',
        '/DOC/NOTE.TXT': b'second note\n',
        '/SDK.A': sdk,
        '/PLAIN.A': plain,
        '/MIXED.A': mixed,
        '/EMPTY.A': MAGIC,
        '/LOCKED.A': mixed,
        '/SAFE': b'untouched',
        '/BADMAP.A': MAGIC+member('/', struct.pack('>II', 1, 83)+b'wrong\0')+record,
        '/BADREL.A': MAGIC+record+member('bad.o/', symbols['fixture'](bad=True)),
        '/LATE.A': MAGIC+record+member('bad.o/', b'\x7fELF\x02\x01\x01'),
        '/LONG.A': MAGIC+member('//', b'very_long_object_name.o/\n')+member('/1', obj),
        '/BADPAD.A': MAGIC+member('note/', b'foo')[:-1]+b'x',
        '/SHORT.A': MAGIC+record[:-1],
        '/ESCAPE.A': MAGIC+member('../file/', obj),
        '/THIN.A': b'!<thin>\n'+record,
        '/BADSTR.A': MAGIC+member('/', struct.pack('>II', 1, 82)+b'no-nul')+record,
        '/UNKNOWN.A': MAGIC+stale+member('bad.o/', b'not an indexed object'),
    }
    for i, (name, data) in enumerate(sources.items()):
        path = work / f'source-{i}'
        path.write_bytes(data)
        manifest[name] = path
    disk = work / 'disk.img'
    writable = ('/SDK.A', '/PLAIN.A', '/SAFE', '/BADREL.A')
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            writable_paths=writable)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        _, run, line, _ = ktcc['compiler_session'](art, disk, timeout=65)
        run('term --exec /archive.bin')
        line('[Program exited] Status 0')
    volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
    read = volume.read
    original, _ = inspect(read('/IN.A'))
    assert [name for name, data in original] == ['seed.o', 'note.txt', LONG, 'unused.o', 'note.txt']
    assert original[1][1] == sources['/NOTE.TXT'] and original[-1][1] == sources['/DOC/NOTE.TXT']
    exports = [('api_scale', 'seed.o'), ('api_calculate', LONG), ('api_omit', 'unused.o')]

    def renamed(name):
        return 'api_'+{'seed': 'scale', 'answer': 'calculate'}.get(name, name) if name else ''

    for path in ('/EDIT.A', '/LIB/LIBPROOF.A'):
        objects, index = inspect(read(path))
        assert index == exports, (path, index)
        for (name, old), (newname, data) in zip(original, objects, strict=True):
            assert name == newname
            if name == 'note.txt':
                assert data == old
                continue
            entries, refs = elf(data)
            old_refs = elf(old)[1]
            assert refs == [(off, kind, renamed(label), add) for off, kind, label, add in old_refs]
            assert refs and sections(old)['.text'] == sections(data)['.text']
            if name == 'seed.o':
                bindings = {s[0]: s[1] for s in entries}
                assert bindings['api_scale'] == 2 and bindings['api_bias'] == 0
    assert read('/GO.BIN')[:8] == b'K64APP01'
    print('PASS KTCC + ar, objcopy rename and binding, strip, long names, lazy -L/-l link and execution')
    stripped, index = inspect(read('/ALL.A'))
    assert index is None
    for (name, old), (newname, data) in zip(original, stripped, strict=True):
        assert name == newname
        if name.endswith('.o'):
            names = sections(data)
            assert '.symtab' not in names and not any(k.startswith('.rela') for k in names)
        else:
            assert old == data
    for path, note in (('/ADD.A', '/NOTE.TXT'), ('/UPDATE.A', '/DOC/NOTE.TXT')):
        objects, index = inspect(read(path))
        assert index == inspect(read('/IN.A'))[1]
        for (name, old), (newname, data) in zip(original, objects, strict=True):
            assert name == newname
            if name.endswith('.o'):
                assert sections(data)['.payload'] == sources[note] and elf(data)[1] == elf(old)[1]
            else:
                assert data == old
    before, directory = inspect(sdk)
    after, index = inspect(read('/SDK.A'))
    assert index == directory and [n for n, _ in after] == [n for n, _ in before]
    assert inspect(read('/PLAIN.A'))[1] is None
    assert read('/COPY.A') == MAGIC
    print('PASS SDK libc.a map, unindexed and empty archives, duplicate data, section updates and strip-all')
    meta = read('/META.A')
    det = read('/DET.A')
    objects, index = inspect(meta)
    assert inspect(det) == (objects, index)
    members = [(name, 'test.o') for name, bind, typ, _, sec, _, _ in elf(objects[0][1])[0]
               if bind in (1, 2) and sec and typ not in (3, 4)]
    assert index == members+[('lib_self', 'other.obj')], index
    assert all(name.startswith('lib_') for name, _ in index)
    assert special in meta and special not in det and det == read('/AGAIN.A')
    for path, data in sources.items():
        if path not in ('/SDK.A', '/PLAIN.A'):
            assert read(path) == data, path
    print('PASS stale map rebuilt for ELF64/COFF, deterministic metadata, invalid inputs and write protection')


def check_thin(work, bin_dir, require_llvm=False):
    """Exercise the original installation paths on a separate writable test disk."""
    suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
    proxy = runpy.run_path(str(HERE/'check-clink.py'))['thin_fixture']
    bsd = runpy.run_path(str(HERE/'check-objcopy-bsd.py'))
    coff = runpy.run_path(str(HERE/'check-objcopy-coff.py'))
    tools = bsd['llvm_tools']()
    if require_llvm and not tools:
        raise RuntimeError('LLVM archive tools required')
    manifest = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    extra = {p: manifest[p] for p in ('/SYS/DEVELOP/OBJCOPY', '/SYS/DEVELOP/STRIP', '/SYS/DEVELOP/AR')}
    copy, strip, native = ('!/SYS/DEVELOP/'+tool+' ' for tool in ('OBJCOPY', 'STRIP', 'AR'))
    one, two = 'a/unit.o', 'b/sub dir/unit.o'
    # The two ordinary archive members share a name but have different
    # contents. Reverse their order by addressing their actual headers.
    label = './sub dir/unit.obj'
    first = bsd['extended'](label, symbols['coff_fixture'](), 8)
    second = bsd['extended'](label, symbols['fixture'](), 8+len(first))
    inner = MAGIC+first+second
    refs = [('inner.a', ':'+str(8+len(first))), ('./INNER.A', ':8'), ('inner.a', ':8')]
    plain = proxy(refs, [('old', 0)])
    # Extract writable copies so output protection cannot pass just
    # because the fixtures installed by the image builder are read-only.
    late = proxy([(one, ''), ('bad.o', '')])
    seed = (MAGIC+member('guard/', b'protected')+member('inner.a/', inner)+member('ref.a/', plain)
            +member('late.a/', late))
    obj1, obj2 = 'win/unit.obj', 'wide/unit.obj'
    pair = {obj1: symbols['coff_fixture'](), obj2: coff['obj'](65537, True)}
    paths = [('../'+obj1, ''), ('/'+obj2, '')]
    inputs = {
        'seed.a': seed, 'a/keep': b'x', 'b/sub dir/keep': b'x',
        'one.c': b'int one(void) { return 17; }\n',
        'two.c': b'int one(void); int both(void) { return one()+25; }\n',
        'client.c': b'int api_both(void); int main(void) { return api_both(); }\n',
        'libs/old.a': proxy(paths, [('stale', 1)]),
        'libs/wide.a': proxy(paths[:1], [('obsolete', 0)], wide=True),
        'libs/plain.a': proxy([('../a/unit.o', ''), ('../a/../'+two, '')]),
        'libs/copy.a': proxy([('/a/unit.o', ''), ('../'+two, '')], [('old', 0)]),
        'libs/bad.a': proxy([('../'+one, ''), ('../bad.o', '')]),
        'libs/short.a': proxy([('../win.obj', '')], [('old', 0)]),
        'bad.o': symbols['fixture'](bad=True), 'bad.obj': bytes(80),
        'foreign.o': symbols['fixture']().replace(b'\x7fELF\x02', b'\x7fELF\x01'),
        'foreign.obj': b'\x4c\x01'+pair[obj1][2:],
        'foreign.big': pair[obj2][:6]+b'\x4c\x01'+pair[obj2][8:256],
        **pair,
    }
    edit = '--prefix-symbols api_ '
    cases = [
        (native+'x /seed.a', 0),
        ('-c /one.c -o /'+one, 0), ('-c /two.c -o "/'+two+'"', 0),
        (native+'rcsTP /libs/elf.a '+one+' "'+two+'"', 0),
        (copy+edit+'/libs/elf.a /full.a', 0),
        (copy+edit+'/libs/copy.a /old.a', 0),
        (copy+edit+'/a/unit.o /one.o', 0), (copy+edit+'"/'+two+'" /two.o', 0),
        (strip+'--strip-unneeded -o /lean.a /libs/elf.a', 0),
        (strip+'--strip-unneeded -o /left.o /a/unit.o', 0),
        (strip+'--strip-unneeded -o /right.o "/'+two+'"', 0),
        (native+'rcTP /libs/nested.a /full.a', 0),
        (strip+'-S /libs/nested.a', 0),
        ('/client.c /libs/nested.a -o /proof.bin', 0), ('!/proof.bin', 42),
        (strip+'-s -o /drop.a /libs/elf.a', 0),
        (copy+edit+'/libs/plain.a /plain.a', 0),
        (copy+edit+'/ref.a /reverse.a', 0),
        (copy+edit+'/win/unit.obj /win.obj', 0),
        (copy+'/libs/short.a /short.a', 0),
        (copy+'/win.obj /repeat.obj', 0),
        (copy+edit+'/bad.o /guard', 1),
        (strip+'-S -R .fill -o /small.a /libs/old.a', 0),
        (strip+'-S -R .fill -o /big.obj /wide/unit.obj', 0),
        (strip+'-S -o /plain.obj /win/unit.obj', 0),
        (copy+edit+'/libs/wide.a /wide.a', 0),
        (copy+'/libs/elf.a /libs/../a/UNIT.O', 1),
        (strip+'-s -o "0:/b/./sub dir/unit.o" /libs/elf.a', 1),
        (strip+'-s /a/unit.o /libs/elf.a', 1),
        (strip+'-s /libs/elf.a "/'+two+'"', 1),
        (copy+'/ref.a /./INNER.A', 1),
        (strip+'-s /inner.a /ref.a', 1),
        (strip+'-s -o /guard /libs/bad.a', 1),
        (strip+'-s /late.a', 1),
    ]
    if tools:
        (work/'libs').mkdir()
        for name, data in pair.items():
            (work/name).parent.mkdir()
            (work/name).write_bytes(data)
        subprocess.run([tools/'llvm-ar', '--format=gnu', 'rcsT', 'libs/host.a', *pair],
                       cwd=work, check=True)
        inputs['libs/host.a'] = (work/'libs/host.a').read_bytes()
        assert inputs['libs/host.a'].startswith(b'!<thin>\n')
        cases.append((strip+'-S -R .fill -o /host.a /libs/host.a', 0))
    invalid = [
        proxy([(one, ''), ('absent.o', '')]), proxy([('bad.obj', '')]),
        proxy([('foreign.o', '')]), proxy([('foreign.obj', '')]), proxy([('foreign.big', '')]),
        proxy([('inner.a', ':10')]), proxy([('inner.a', ':68')]), proxy([('inner.a', ':9')]),
        proxy([('inner.a', ':')]), proxy([('inner.a', '')]), proxy([('ref.a', ':8')]),
        proxy([('full.a', ':8')]), proxy([('a/unit.o', ':8')]), proxy([('a/unit.o', ':0')]),
        proxy([('../a/unit.o', '')]), proxy([('a//unit.o', '')]),
        proxy([(one, '')], [('old', 1)]), proxy([(one, '')]).replace(b'/0 ', b'/1 '),
        proxy([(one, '')])[:-1], proxy([(one, '')]).replace(b'/\n', b'\0\n'),
        proxy([(obj2, '')]*26),  # small proxies, over 64 MiB after expansion
    ]
    invalid.append(proxy([(f'./FAIL{len(invalid)}.a', '')]))
    for i, data in enumerate(invalid):
        inputs[f'fail{i}.a'] = data
        cases.append((copy+f'/fail{i}.a /guard', 1))
    for i, (name, data) in enumerate(inputs.items()):
        path = work/f'in{i}'
        path.write_bytes(data)
        extra['/'+name] = path
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases])
    for (cmd, expected), (status, output) in zip(cases, results, strict=True):
        assert status == expected, (cmd, expected, status, output[:512])
        if cmd in (strip+'-s /a/unit.o /libs/elf.a', strip+'-s /inner.a /ref.a'):
            assert b'would overwrite a thin archive input' in output
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    for name, data in inputs.items():
        assert read('/'+name) == data, name
    assert read('/inner.a') == inner and read('/ref.a') == plain and read('/guard') == b'protected'
    assert read('/late.a') == late
    assert read('/libs/elf.a').startswith(b'!<thin>\n')
    assert read('/proof.bin').startswith(b'K64APP01')
    renamed = [(one, read('/one.o')), (two, read('/two.o'))]
    indexed = [('api_one', one), ('api_both', two)]
    for name in ('full.a', 'old.a'):
        assert inspect(read('/'+name)) == (renamed, indexed)
    assert inspect(read('/libs/nested.a'))[1] == indexed
    assert inspect(read('/plain.a')) == (renamed, None)
    assert inspect(read('/lean.a')) == ([(one, read('/left.o')), (two, read('/right.o'))],
                                       [('one', one), ('both', two)])
    dropped, index = inspect(read('/drop.a'))
    assert not index and all('.symtab' not in sections(obj) for _, obj in dropped)
    reverse, index = inspect(read('/reverse.a'))
    assert [n for n, _ in reverse] == [label]*3 and reverse[1:] == [(label, read('/win.obj'))]*2
    assert index[-2:] == [('api_self', label)]*2 and index[0] == ('api_visible', label)
    assert inspect(read('/short.a')) == ([('win.obj', read('/repeat.obj'))], [('api_self', 'win.obj')])
    wide = read('/wide.a')
    assert wide[8:24].rstrip() == b'/SYM64/' and wide[84:93] == b'api_self\0'
    count, at = struct.unpack_from('>QQ', wide, 68)
    assert count == 1 and wide[at:at+16].rstrip() == b'/0'
    size = int(wide[at+48:at+58])
    assert wide[at+60:at+60+size] == read('/win.obj') and wide[at+60+size:] == b'\n'*(size%2)
    expected = [(obj1, read('/plain.obj')), (obj2, read('/big.obj'))]
    actual, index = inspect(read('/small.a'))
    assert actual == expected and index == [('self', obj1)]+[(s, obj2) for s in ('answer', 'fixed', 'common')]
    coff['verify'](actual[1][1], 2, True, b'.data')
    print(f'PASS {len(cases)} thin archive commands, standalone member equality, nested offsets, '
          'KTCC link, AMD64 BigObj and rollback')
    if tools:
        assert inspect(read('/host.a')) == (actual, index)
        (work/'materialized.a').write_bytes(read('/full.a'))
        table = subprocess.check_output([tools/'llvm-nm', '--print-armap', 'materialized.a'],
                                        cwd=work, text=True)
        assert 'api_one in '+one in table and 'api_both in '+two in table
        print('PASS llvm-ar thin proxies and llvm-nm cross-member directory')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-archive.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-thin.', dir='/tmp') as tmp:
        check_thin(Path(tmp), args.bin_dir.resolve(), args.require_llvm)
