#!/usr/bin/env python3
"""Build upstream Clink in guest KTCC, then inspect its i386 partial links."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
coff = runpy.run_path(str(HERE/'check-ar-coff.py'))
ROOT = suite['ROOT']
UPSTREAM = suite['REFERENCE'].resolve().parent/'clink/test'
LEGACY = ('a.obj', 'b.obj', 'rel.obj')
SOURCE = '/KOLIBRIOS/DEVELOP/TCC/CLINK/'
MAIN = SOURCE.lower()+'main.c'
APP = '/SYS/DEVELOP/CLINK'
STRICT = '!'+APP.lower()+' --no-undefined '
# A caller and a provider with matching section order. Both offsets in
# use.obj must change, and the long external name goes in the string table.
PROVIDER = '''format MS COFF
section '.text' code readable executable align 16
public _provider_function
_provider_function:
    mov eax,42
    ret
section '.data' data readable writeable align 4
    dd 0x12345678
'''
CALLER = '''format MS COFF
section '.text' code readable executable align 16
extrn _provider_function
public _use
_use:
    call _provider_function
    ret
section '.data' data readable writeable align 4
public _EXPORTS
_EXPORTS:
    dd _provider_function
'''


def samples(require):
    if require or all((UPSTREAM/name).is_file() for name in LEGACY):
        return {name: (UPSTREAM/name).read_bytes() for name in LEGACY}
    # Standalone checkouts can reproduce the three small C examples. Omit
    # CodeView as the original linker does not interpret debug subsections.
    c = [b'int f(void) {return 42;}',
         b'int f(void); int main(void) {return f();}',
         b'int a; static int b; static int g(void){return b;} '
         b'int f(void){return a+g();} int main(void){return f();}']
    return {name: subprocess.check_output([
        os.environ.get('CLANG', 'clang'), '--target=i386-pc-windows-msvc',
        '-ffreestanding', '-fno-common', '-x', 'c', '-c', '-o', '-', '-'], input=source)
        for name, source in zip(LEGACY, c, strict=True)}


def assemble(work, name, source):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    (work/'input.asm').write_text(source)
    subprocess.run([asm, "-iInclude 'fasm2.inc'", 'input.asm', name], cwd=work,
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    return (work/name).read_bytes()


def decode(data):
    # Look up relocations by their actual COFF symbol indices. Auxiliary
    # entries occupy slots but must never be targets in these examples.
    cpu, count, _, table, n, optional, _ = coff['HEADER'].unpack_from(data)
    assert cpu == 0x14c and not optional
    strings = data[table+18*n:]
    assert len(strings) == struct.unpack_from('<I', strings)[0]

    def name(raw):
        if raw.startswith(b'/'):
            pos = int(raw[1:].rstrip(b'\0'))
        elif raw[:4] == bytes(4):
            pos = struct.unpack_from('<I', raw, 4)[0]
        else:
            return raw.split(b'\0')[0].decode()
        return strings[pos:strings.index(0, pos)].decode()

    indices, labels, sections, refs = {}, {}, {}, {}
    i = 0
    while i < n:
        raw, value, sec, _, kind, aux = coff['SYMBOL'].unpack_from(data, table+18*i)
        indices[i] = label = name(raw)
        if kind == 2 and sec > 0:
            assert label not in labels
            labels[label] = (value, sec)
        i += 1+aux
    assert i == n
    for i in range(count):
        raw, _, _, size, pos, rel, _, nr, _, _ = coff['SECTION'].unpack_from(data, 20+40*i)
        title = name(raw)
        sections[title] = data[pos:pos+size] if pos else bytes(size)
        refs[title] = [(p, kind, indices[index]) for p, index, kind in
                       struct.iter_unpack('<IIH', data[rel:rel+10*nr])]
    # The small LLVM fixtures use only one-byte ULEB128 symbol indices.
    sig = [indices[i] for i in sections.get('.llvm_addrsig', b'')]
    return sections, labels, refs, sig


def verify_call(data, first, second, reverse=False, aligned=False):
    sections, labels, refs, sig = decode(data)
    before, _, a, _ = decode(first)
    after, _, b, expected_sig = decode(second)
    offset = len(before['.text'])
    if aligned:
        offset = (offset+15) & ~15
        assert sig == expected_sig
    else:
        # Stock Clink copies address-significance bytes as-is, even though
        # removing the undefined _f declaration can invalidate an index.
        assert sections.get('.llvm_addrsig', b'') == (before.get('.llvm_addrsig', b'') +
                                                  after.get('.llvm_addrsig', b''))
    text = sections['.text']
    assert text.startswith(before['.text']) and text[offset:] == after['.text']
    assert labels['_f'] == (offset if reverse else 0, 1)
    assert labels['_main'] == (0 if reverse else offset, 1)
    assert refs['.text'] == a['.text'] + [(offset+p, kind, label) for p, kind, label in b['.text']]
    assert [(kind, label) for _, kind, label in refs['.text']] == [(20, '_f')]


def verify_pair(data, provider, caller, stock):
    sections, labels, refs, _ = decode(data)
    first, second = decode(provider)[0], decode(caller)[0]
    start = len(first['.text']) if stock else 16
    text = sections['.text']
    assert text.startswith(first['.text']) and text[start:] == second['.text']
    assert sections['.data'] == first['.data']+second['.data']
    assert labels['_provider_function'] == (0, 1)
    assert labels['_use'] == (start, 1)
    assert labels['EXPORTS'] == (4, 2) and '_EXPORTS' not in labels
    assert refs['.text'] == [(start+1, 20, '_provider_function')]  # REL32
    assert refs['.data'] == [(4, 6, '_provider_function')]       # DIR32


def check(work, bin_dir, require):
    manifest = fixture_manifest(suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {APP: manifest[APP]}
    for name in ('main.c', 'cdict/cdict.h', 'cvec/cvec.h', 'epep/epep.h', 'LICENSE'):
        key = SOURCE+name.upper()
        extra[key] = manifest[key]
        assert Path(extra[key]).read_bytes() == (ROOT/'user/clink/upstream'/name).read_bytes()
    files = samples(require)
    files['drv.obj'] = assemble(work, 'drv.obj', PROVIDER)
    files['use.obj'] = assemble(work, 'use.obj', CALLER)
    for name, data in files.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path

    # Match the original test.bat -run path and its default a.out.obj, then
    # exercise the separately linked image. No CLINK.BIN alias is present.
    cases = [
        (f'-Werror {MAIN} -o /stock', b'TCC: /stock'),
        (f'-Werror -run {MAIN} /a.obj /b.obj', b''),
        ('!/stock --help', b'Link multiple COFF files into one'),
        ('!/stock --verbose /b.obj /a.obj -o /rev.obj', b'New relocation of _f'),
        ('!/stock /rel.obj -o /solo.obj', b''),
        ('!/stock -o /pair.obj /drv.obj /use.obj', b''),
        (STRICT+'/a.obj /b.obj -o /both.obj', b''),
        (STRICT+'/rel.obj -o /single.obj', b''),
        (STRICT+'/drv.obj /use.obj -o /ready.obj', b''),
    ]
    errors = [
        ('!/stock /b.obj -o /miss.obj', b'Undefined:'),
        ('!/stock /a.obj /rel.obj -o /dup.obj', b'Redefinition of "_f"'),
        (STRICT+'/b.obj -o /ready.obj', b'Undefined:'),
    ]
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases+errors], memory=256)
    for i, ((cmd, marker), (status, log)) in enumerate(zip(cases+errors, results, strict=True)):
        assert (status != 0) == (i >= len(cases)) and marker in log, (cmd, status, log[-500:])
        if marker == b'Undefined:':
            assert b'_f' in log
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/STOCK').startswith(b'K64APP01')
    assert all(read('/'+name) == data for name, data in files.items())
    a, b = files['a.obj'], files['b.obj']
    verify_call(read('/a.out.obj'), a, b)
    verify_call(read('/rev.obj'), b, a, reverse=True)
    verify_call(read('/both.obj'), a, b, aligned=True)
    print('PASS guest KTCC -Werror, original Clink -run and executable, forward/backward calls')

    original, _, old, _ = decode(files['rel.obj'])
    for path in ('/solo.obj', '/single.obj'):
        out, _, refs, _ = decode(read(path))
        assert out['.text'] == original['.text']
        assert [(p, kind, name.split('@')[0]) for p, kind, name in refs['.text']] == old['.text']
        assert {kind for _, kind, _ in refs['.text']} == {6, 20}
    for path, stock in (('/pair.obj', True), ('/ready.obj', False)):
        verify_pair(read(path), files['drv.obj'], files['use.obj'], stock)
    print('PASS i386 REL32/DIR32, local and long names, EXPORTS, raw vs aligned sections')
    # Stock Clink has already emitted the section and relocation records
    # when it detects the unresolved _f. Its symbol table is absent.
    partial = read('/miss.obj')
    _, _, _, pos, count, _, _ = coff['HEADER'].unpack_from(partial)
    assert len(partial) == pos and count > 0
    print('PASS duplicate and unresolved references, installed Clink preserves prior output')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-clink.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.require_upstream)
