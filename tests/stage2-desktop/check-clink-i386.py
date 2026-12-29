#!/usr/bin/env python3
"""Partially link original Clink i386 COFF objects, then finish the link with LLD."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
link = runpy.run_path(str(HERE/'check-clink.py'))
obj = runpy.run_path(str(HERE/'check-objcopy-i386.py'))
ar, decode, suite, bsd, ROOT, AR, STRIP = (
    obj[key] for key in ('ar', 'decode', 'suite', 'bsd', 'ROOT', 'AR', 'STRIP'))
LINK, HEADER, SECTION, SYM, BIG = (link[key] for key in ('LINK', 'HEADER', 'SECTION', 'SYM', 'BIG'))


def verify_call(data, a, b):
    sections, names, refs, sig = decode(data)
    text = sections['.text']
    assert text.startswith(a['.text']) and text.endswith(b['.text'])
    start = len(text)-len(b['.text'])
    assert start % 16 == 0 and start >= len(a['.text'])
    assert refs['.text'] == [(start+off, kind, '_f') for off, kind, _ in b['refs']]
    assert sig == b['sig']
    pos = HEADER.unpack_from(data)[3]
    records = {s: SYM.unpack_from(data, pos+18*i) for i, s in names.items()}
    assert list(names.values()).count('_f') == 1
    assert records['_main'][1:3] == (start, 1) and records['_f'][1:3] == (0, 1)
    for i, name in names.items():
        if name == '.llvm_addrsig':
            size, = struct.unpack_from('<I', data, pos+18*(i+1))
            assert size == len(sections[name])


def executable_text(path):
    data = path.read_bytes()
    assert data[:2] == b'MZ'
    start, = struct.unpack_from('<I', data, 60)
    assert data[start:start+4] == b'PE\0\0'
    cpu, count, _, _, _, size, _ = HEADER.unpack_from(data, start+4)
    assert cpu == 0x14c
    for i in range(count):
        s = SECTION.unpack_from(data, start+24+size+i*40)
        if s[0].rstrip(b'\0') == b'.text':
            return data[s[4]:s[4]+s[1]]
    raise AssertionError('PE has no .text')


def check(work, kernel, llvm, upstream):
    manifest = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {key: manifest[key] for key in ('/PROGRAMS/CLINK.BIN', '/PROGRAMS/AR.BIN',
                                           '/PROGRAMS/STRIP.BIN')}
    original = ar['original'](upstream)
    signed = obj['sign_object']()
    broken = list(ar['fragile']())
    broken.extend([signed[:119]+v+signed[121:] for v in (b'\x82\x01', b'\x81\x80')])
    # Symbol index one is a section-definition auxiliary, never a valid target.
    bad = bytearray(original['b.obj'])
    for i in range(HEADER.unpack_from(bad)[1]):
        s = SECTION.unpack_from(bad, 20+40*i)
        if s[0].startswith(b'/') and s[3] == 1:
            bad[s[4]] = 1
            broken.append(bytes(bad))
            break
    native = link['standard'](bytes(4), [SYM.pack(b'high', 0, 0, 0, 2, 0)], [(0, 0, 6)])
    widths = [(1, 2), (2, 2), (6, 4), (7, 4), (9, 2), (10, 2), (11, 4), (12, 4),
              (13, 1), (15, 1), (16, 2), (17, 4), (18, 1), (19, 2), (20, 4)]
    # Distinct definitions allow all fixups to share one output section.
    fix = {f'r{kind}.obj': ar['relocation'](kind, width).replace(b'_word', f'_r{kind:03}'.encode())
           for kind, width in widths}
    files = {**original, **fix, 'signed.obj': signed, 'abs.obj': ar['relocation'](20, 4, 0xffffffff),
             'wide.obj': ar['i386'](link['bigobj']()), 'native.obj': native,
             'base.obj': b'L\1'+native[2:], 'imp.obj': ar['i386'](ar['coff']['short'](b'_copy@4')),
             **{f'bad{i}.obj': data for i, data in enumerate(broken)}}
    for name, data in files.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    cases = [
        (LINK+'--help', 0), (LINK+'-v --no-undefined /a.obj /b.obj -o /both.obj', 0),
        (LINK+'/b.obj -o /step.obj', 0),
        (LINK+'--no-undefined /a.obj /step.obj -o /ok.obj', 0),
        (LINK+'--no-undefined /rel.obj -o /single.obj', 0),
        (LINK+'--no-undefined /signed.obj /b.obj /a.obj -o /grow.obj', 0),
        (LINK+'--no-undefined /base.obj /wide.obj -o /big.obj', 0),
        (LINK+'--no-undefined -o /width.obj '+' '.join('/'+key for key in fix)+' /abs.obj', 0),
        (AR+'--target=pe-i386 rcs /both.lib /both.obj', 0),
        (STRIP+'-g -o /thin.obj /ok.obj', 0),
        (LINK+'--no-undefined /b.obj -o /ok.obj', 1),
        (LINK+'/a.obj /native.obj -o /ok.obj', 1),
        (LINK+'/native.obj /wide.obj -o /ok.obj', 1),
        (LINK+'/imp.obj -o /ok.obj', 1),
        (LINK+'/a.obj /rel.obj -o /ok.obj', 1),
        *((LINK+f'/bad{i}.obj -o /ok.obj', 1) for i in range(len(broken))),
    ]
    results = suite['run_batch'](work, kernel, extra, [cmd for cmd, _ in cases], memory=256)
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        assert status == expected and (status != 1 or log), (cmd, status, log[:250])
    assert b'i386' in results[0][1] and b'i386 COFF' in results[1][1]
    assert b'Undefined:' in results[10][1] and b'_f' in results[10][1]
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert all(read('/'+name) == data for name, data in original.items())
    a, _, _, _ = decode(original['a.obj'])
    b, _, refs, sig = decode(original['b.obj'])
    b.update(refs=refs['.text'], sig=sig)
    for name in ('both.obj', 'ok.obj', 'thin.obj'):
        verify_call(read('/'+name), a, b)
    members, labels = ar['windows'](read('/both.lib'))
    assert members == [('both.obj', read('/both.obj'))]
    assert sorted(labels) == [('_f', 'both.obj'), ('_main', 'both.obj')]
    sections, _, refs, sig = decode(read('/single.obj'))
    before, _, prior, old_sig = decode(original['rel.obj'])
    assert sections['.text'] == before['.text']
    assert [(off, kind, name.split('@')[0]) for off, kind, name in refs['.text']] == prior['.text']
    assert [s.split('@')[0] for s in sig] == old_sig
    sections, _, refs, sig = decode(read('/grow.obj'))
    assert sig == ['_first', '_last', *b['sig']]
    assert len(sections['.llvm_addrsig']) == 3+2*len(b['sig'])
    assert refs['.text'][0] == (7, 15, '_last')
    data = read('/width.obj')
    section = SECTION.unpack_from(data, 20)
    assert list(struct.iter_unpack('<IIH', data[section[5]:section[5]+10*section[7]])) == [
        (8*i+8-w, i, kind) for i, (kind, w) in enumerate(widths)] + [(8*len(widths)+4, 0xffffffff, 20)]
    big = read('/big.obj')
    assert big[:8] == b'\0\0\xff\xff\2\0L\1'
    n, pos, count = struct.unpack_from('<III', big, 44)
    assert (n, count) == (65537, 8)
    rel = SECTION.unpack_from(big, 56)[5]
    assert struct.unpack_from('<IIH', big, rel) == (0, 4, 6)
    assert BIG.unpack_from(big, pos+4*20)[:3] == (b'high\0\0\0\0', 0, 65537)
    print(f'PASS {len(cases)} guest commands, i386 Clink originals, BigObj, fixups and failed link guards')
    print('PASS multi-stage link, .llvm_addrsig growth, strip and Windows archive index')
    if llvm:
        for name in ('both.obj', 'ok.obj', 'thin.obj', 'single.obj', 'both.lib'):
            (work/name).write_bytes(read('/'+name))
            report = subprocess.run([llvm/'llvm-readobj', '--symbols', '--relocations', name],
                                    cwd=work, capture_output=True, check=True)
            assert b'COFF-i386' in report.stdout and not report.stderr
        # Compare the actual patched code, including the call into a.obj.
        for reference, outputs in [(['a.obj', 'b.obj'], ['both.obj', 'thin.obj', 'both.lib']),
                                   (['rel.obj'], ['single.obj'])]:
            for inputs in [reference, *([name] for name in outputs)]:
                subprocess.run([llvm/'lld-link', '/machine:x86', '/nodefaultlib', '/entry:main',
                                '/subsystem:console', '/out:test.exe', *inputs], cwd=work, check=True)
                code = executable_text(work/'test.exe')
                if inputs == reference:
                    original_text = code
                else:
                    # LLD inserts INT3 between input sections. Clink zero-fills.
                    if len(reference) == 2:
                        assert code[:len(a['.text'])] == original_text[:len(a['.text'])]
                        assert code[-len(b['.text']):] == original_text[-len(b['.text']):]
                    else:
                        assert code == original_text
        print('PASS LLVM reads guest outputs and LLD resolves calls and data as in a direct PE32 link')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = bsd['llvm_tools']()
    if tools and not all((tools/name).is_file() for name in ('llvm-readobj', 'lld-link')):
        tools = None
    if not tools and args.require_llvm:
        parser.error('set LLVM_BIN to a directory with llvm-readobj and lld-link')
    with tempfile.TemporaryDirectory(prefix='k64-clink-i386.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), tools, args.require_upstream)
