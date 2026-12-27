#!/usr/bin/env python3
"""Process Clang PIC and DWARF in guest objcopy and strip, then run through KTCC."""
import argparse
from pathlib import Path
import os
import runpy
import struct
import subprocess
import tempfile
import zlib

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-objcopy-bsd.py'))
ROOT, setup, ktcc, builder, symbols, elf = (
    suite[key] for key in ('ROOT', 'setup', 'ktcc', 'builder', 'symbols', 'elf'))
clang = runpy.run_path(str(HERE / 'check-ktcc-archives.py'))
sections = clang['sections']
MAIN = b'''int counter=41;
extern int *saved;
int renamed(void);
int callback(const char *s,int n) {
    if (saved!=&counter || s[0]!='c' || s[4]!='g' || s[5]) return 1;
    return n;
}
int main(void) { return renamed(); }
'''


def content(obj, name):
    h = sections(obj)[name][1]
    assert h[1] != 8
    return obj[h[4]:h[4]+h[5]]


def relocations(obj, name):
    """Resolve indices to symbol and target section names after remapping."""
    syms, _ = elf(obj)
    hdr = sections(obj)
    names = list(hdr)
    rel = hdr[name][1]
    assert names[rel[6]] == '.symtab' and names[rel[7]] == name[5:]
    refs = []
    for pos, info, delta in struct.iter_unpack('<QQq', content(obj, name)):
        label, _, kind, _, index, _, _ = syms[info >> 32]
        if kind == 3:
            label = names[index]
        refs.append((pos, info & 0xffffffff, label, delta))
    return refs


def addrsig(obj):
    syms, _ = elf(obj)
    hdr = sections(obj)
    section = hdr['.llvm_addrsig'][1]
    assert section[1] == 0x6fff4c03 and list(hdr)[section[6]] == '.symtab'
    labels, value, shift = [], 0, 0
    for b in content(obj, '.llvm_addrsig'):
        value |= (b & 127) << shift
        if b & 128:
            shift += 7
        else:
            assert 0 < value < len(syms)
            labels.append(syms[value][0])
            value = shift = 0
    assert shift == 0
    return labels


def fixtures(work):
    # Taking addresses creates nonempty .llvm_addrsig contents. In the
    # larger object, ULEB128 operands cross 127 before and after stripping.
    source = dict(clang['SOURCES'])
    source['external'] += '\nint *saved=&anchor;\n'
    objects = {}
    names = [f'a{i}' for i in range(140)]
    source['many'] = ('int '+','.join(names)+';\nint *table[]={'+
                      ','.join('&'+n for n in names)+'};\n')
    for name, text in source.items():
        path = work / (name+'.o')
        src = work / (name+'.c')
        src.write_text(text)
        subprocess.run([os.environ.get('CLANG', 'clang'), '-target', 'x86_64-unknown-linux-gnu',
                        '-O2', '-g', '-fPIC', '-ffreestanding', '-fasynchronous-unwind-tables',
                        '-fno-plt', '-faddrsig', '-c', src, '-o', path], check=True)
        objects[name] = path
    many = objects.pop('many').read_bytes()
    ext = objects['external'].read_bytes()
    assert addrsig(ext) == ['anchor']
    assert {41, 42} <= {r[1] for r in relocations(ext, '.rela.text')}
    hdr = sections(ext)
    assert '.debug_info' in hdr and hdr['.eh_frame'][1][1] in (1, 0x70000001)
    assert set(addrsig(many)) == set(names)

    def damaged(pos, typ, value):
        out = bytearray(ext)
        struct.pack_into('<'+typ, out, pos, value)
        return out

    sig, s = hdr['.llvm_addrsig']
    merge = next(v[0] for k, v in hdr.items() if k.startswith('.rodata.str'))
    return {
        '/MAIN.C': MAIN,
        '/MAP': b'external renamed\nanchor counter\n',
        '/EXT.O': ext,
        '/BASE.O': objects['base'].read_bytes(),
        '/MANY.O': many,
        '/GNU.A': clang['indexed'](objects, '/SYM64/'),
        '/BSD.A': clang['indexed'](objects, '__.SYMDEF_64 SORTED'),
        '/DBG/KEEP': b'x',
        '/TINY': b'tiny',
        '/SAFE': b'unchanged',
        '/BADLEB.O': damaged(s[4]+s[5]-1, 'B', 128),
        '/BADSYM.O': damaged(s[4], 'B', 127),
        '/BADLINK.O': damaged(sig+40, 'I', 0),
        '/BADFLAG.O': damaged(sig+8, 'Q', 2),
        '/BADSTR.O': damaged(merge+56, 'Q', 0),
        '/BADREL.O': damaged(hdr['.rela.eh_frame'][1][4], 'Q', hdr['.eh_frame'][1][5]-1),
    }


def verify_llvm(work, tools, read):
    for name in ('EXTLINK.O', 'DENSE.O', 'DBG/EXT.DEBUG', 'CLEAN.A', 'NAMED.A'):
        obj = work / Path(name).name
        obj.write_bytes(read('/'+name))
        res = subprocess.run([tools / 'llvm-readelf', '-WSr', '--addrsig', obj],
                             text=True, capture_output=True, check=True)
        assert not res.stderr, res.stderr
        if name == 'EXTLINK.O':
            assert '.gnu_debuglink' in res.stdout and 'counter' in res.stdout
            assert 'R_X86_64_REX_GOTPCRELX' in res.stdout
        if name.endswith('.DEBUG'):
            result = subprocess.run([tools / 'llvm-dwarfdump', '--verify', obj],
                                    text=True, capture_output=True)
            assert result.returncode == 0, result.stdout+result.stderr
    print('PASS LLVM readelf section, relocation and addrsig decoding, DWARF verification')


def check(work, bin_dir, tools):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN',
                '/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN', '/PROGRAMS/TCC.BIN')}
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    runner = work / 'pic.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'objcopy-clang.asm', runner],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest['/PIC.BIN'] = runner
    sources = fixtures(work)
    for i, (name, data) in enumerate(sources.items()):
        path = work / f'source-{i}'
        path.write_bytes(data)
        manifest[name] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            writable_paths=('/SAFE',))[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        _, run, line, _ = ktcc['compiler_session'](art, disk, timeout=70)
        run('term --exec /pic.bin')
        line('[Program exited] Status 0')
    read = ktcc['Fat32'](disk.read_bytes(), long_names=True).read
    for name, expected in sources.items():
        assert read(name) == expected, name
    ext, hdr = sources['/EXT.O'], sections(sources['/EXT.O'])
    for name in ('/COPY.O', '/LEAN.O', '/RENAMED.O', '/EXTLINK.O'):
        obj = read(name)
        renamed = name in ('/RENAMED.O', '/EXTLINK.O')
        current = sections(obj)
        assert ('.debug_info' in current) == (name == '/COPY.O')
        assert addrsig(obj) == (['counter'] if renamed else ['anchor'])
        for key in ('.text', '.data', '.eh_frame', '.note.GNU-stack'):
            assert content(ext, key) == content(obj, key)
            assert current[key][1][1:4] == hdr[key][1][1:4]
        for key in ('.rela.text', '.rela.data', '.rela.eh_frame'):
            expect = [(off, kind, 'counter' if renamed and sym == 'anchor' else sym, add)
                      for off, kind, sym, add in relocations(ext, key)]
            assert relocations(obj, key) == expect, key
    assert read('/FRAME') == content(ext, '.eh_frame')
    assert not {'.symtab', '.llvm_addrsig', '.rela.text', '.rela.eh_frame'} & sections(read('/ALL.O')).keys()
    assert '.rela.eh_frame' in sections(read('/JOINT.O'))
    assert read('/GO.BIN').startswith(b'K64APP01')
    print('PASS Clang PIC, GOTPCRELX, unwind data and KTCC direct, partial, GNU64 and BSD64 links')
    orig, dense = sources['/MANY.O'], read('/DENSE.O')
    assert addrsig(dense) == ['mark' if s == 'a115' else s for s in addrsig(orig)]
    assert content(orig, '.llvm_addrsig') != content(dense, '.llvm_addrsig')
    print('PASS 140 address-significant symbol indices, reordered locals and malformed input rejection')
    dbg = read('/DBG/EXT.DEBUG')
    assert dbg == read('/SECOND.DBG') == read('/AGAIN.DBG')
    debug_headers = sections(dbg)
    for key, (_, h) in hdr.items():
        out = debug_headers[key][1]
        if h[2] & 2 and h[1] != 7:
            assert out[1] == 8 and out[5] == h[5] and out[2:4] == h[2:4]
        if key.startswith('.debug'):
            assert content(dbg, key) == content(ext, key)
        if key.startswith('.rela'):
            assert relocations(dbg, key) == relocations(ext, key)
    link = b'ext.debug\0\0\0'+struct.pack('<I', zlib.crc32(dbg))
    assert read('/LINK') == content(read('/EXTLINK.O'), '.gnu_debuglink') == link
    debuglink = sections(read('/EXTLINK.O'))['.gnu_debuglink'][1]
    assert debuglink[1:3] == (1, 0) and debuglink[8] == 4
    print('PASS separate DWARF, NOBITS placeholders, debuglink basename, alignment, CRC and write protection')
    if tools:
        verify_llvm(work, tools, read)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = suite['llvm_tools']()
    if tools and not all((tools / tool).is_file() for tool in ('llvm-readelf', 'llvm-dwarfdump')):
        tools = None
    if args.require_llvm and not tools:
        parser.error('set LLVM_BIN to the LLVM tools directory')
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-clang.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tools)
