#!/usr/bin/env python3
"""Assemble in a K64 console, compare with fasm2, link a guest ELF64 object."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
FASM = '!/PROGRAMS/FASM.BIN '
MODULE = b'''format ELF64
include 'abi.inc'
section '.text' executable
public answer
answer:
    mov eax, edi
    add eax, delta + adjustment
    ret
'''
MAP = b'''use64
org 100400000h
entry:
    jmp finish64
    db 0
finish64:
    ret
'''


def check(work, bin_dir):
    files = fixture_manifest(suite['builder'], ROOT / 'user/desktop-manifest.json')
    extra = {k: path for k, path in files.items() if k in ('/FASM', '/PROGRAMS/FASM.BIN')
             or k.startswith('/FASM/')}

    def add(name, data):
        path = work / name.lstrip('/')
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)
        extra[name] = path
        return path

    src = add('/src/guest code.asm', MODULE)
    header = add('/my dir/abi.inc', b'adjustment = 2\n')
    add('/other/abi.inc', b'adjustment = 91\n')
    add('/main.c', b'int answer(int); int main(void) { return answer(25); }\n')
    add('/src/trace.asm', MAP)
    add('/src/piece.asm', b"format binary as 'dat'\ndb 'part'\n")
    add('/src/show.asm', b"display '"+b'Z'*5000+b"',0,'done'\ndb 42\n")
    add('/src/bad.asm', b'badop 5\nbadop 6\n')
    add('/src/copy.asm', b"format binary as 'asm'\ndb 'override'\n")
    # Force the header path through the actual fasm2 command-line wrapper.
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    reference = work / 'guest.o'
    subprocess.run([asm, "-iInclude 'fasm2.inc'", '-iBASE = 11', '-idelta = BASE + 4',
                    src, reference], cwd=work,
                   env=dict(os.environ, INCLUDE=f"{fork/'include'};{header.parent}"), check=True)
    payload = bytes(range(256))*36865
    assert len(payload) > 9*1024*1024
    add('/blob', payload)
    add('/large.asm', b"db 'K64'\nfile '/blob'\ndb 123\n")
    # Force multiple passes and map growth beyond the old 512 KiB buffer.
    count = 18000
    large = b'use64\norg 400000000h\njmp last_label\n'
    large += b''.join(f'large_namespace_{i}: db 0\n'.encode() for i in range(count))
    large += b'last_label:\n.endmark: ret\n'
    add('/labels.asm', large)
    cases = [
        (FASM+'--help', 0),
        (FASM+'-i "BASE = 11" -i"delta = BASE + 4" --include "/my dir" --include /other '
              '-r 4000 -p100 -v0 "/src/guest code.asm"', 0),
        ('/main.c "/src/guest code.o" -o /proof.bin', 0),
        ('!/proof.bin', 42),
        (FASM+'-p65537 /src/trace.asm', 1),
        (FASM+'-d trace.asm,trace.bin,/src', 0),
        (FASM+'-n -s /map.dbg /src/trace.asm /safe.bin', 0),
        (FASM+'-p1 /src/trace.asm /safe.bin', 2),
        (FASM+'-m1024 /src/trace.asm /safe.bin', 3),
        (FASM+'-e2 -v1 /src/bad.asm /safe.bin', 2),
        (FASM+'-p0 /src/trace.asm /safe.bin', 1),
        (FASM+'-e0 /src/trace.asm /safe.bin', 1),
        (FASM+'-v3 /src/trace.asm /safe.bin', 1),
        (FASM+'-r0 /src/trace.asm /safe.bin', 1),
        (FASM+'-i "unfinished', 1),
        (FASM+'-s /SAFE.BIN /src/trace.asm /safe.bin', 3),
        (FASM+'/safe.bin /src/../SAFE.BIN', 3),
        (FASM+'/src/copy.asm', 3),
        (FASM+'-n src/piece.asm', 0),
        (FASM+'-n /src/show.asm', 0),
        (FASM+'-n -m 131072 /large.asm /big.bin', 0),
        (FASM+'-s /labels.dbg /labels.asm /labels.bin', 0),
        (FASM+'-s /labels.dbg /src/bad.asm /labels.bin', 2),
    ]
    answers = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=256)
    for (cmd, expected), (rc, log) in zip(cases, answers):
        assert rc == expected, (cmd, expected, rc, log[:1024])
    out = {cmd: text for (cmd, _), (_, text) in zip(cases, answers)}
    assert b'Usage: fasm' in answers[0][1]
    assert b'flat assembler  version g.' in answers[1][1] and b' bytes.' in answers[1][1]
    assert b'Maximum assembly passes' in answers[7][1]
    assert b'Out of memory' in answers[8][1]
    assert b'badop 5' in answers[9][1] and b'badop 6' in answers[9][1]
    assert not out[FASM+'-n src/piece.asm']
    assert b'Z'*5000+b'\0done' in out[FASM+'-n /src/show.asm']
    read = suite['fat']['Fat32']((work / 'disk.img').read_bytes(), long_names=True).read
    assert read('/src/guest code.o') == reference.read_bytes()
    print('PASS repeated startup commands and INCLUDE precedence, identical ELF64, KTCC client returned 42')
    assert read('/src/trace.bin') == read('/safe.bin') == bytes.fromhex('eb0100c3')
    trace = read('/map.dbg')
    assert trace == read('/src/trace.dbg')
    assert b'0x100400000 entry\r\n' in trace and b'0x100400003 finish64\r\n' in trace
    assert read('/src/piece.dat') == b'part'
    assert read('/src/copy.asm') == extra['/src/copy.asm'].read_bytes()
    print('PASS comma fields, KolDbg symbols, format extensions, quiet mode and binary console output')
    labels = read('/labels.dbg')
    assert len(labels) > 512*1024 and labels.endswith(b'\r\n')
    rows = labels[:-2].split(b'\r\n')
    expected = [f'0x{0x400000005+i:X} large_namespace_{i}'.encode() for i in range(count)]
    expected.extend(f'0x{0x400000005+count:X} last_label{suffix}'.encode()
                    for suffix in ('', '.endmark'))
    assert sorted(rows) == sorted(expected), (len(rows), rows[:2], rows[-2:])
    assert read('/labels.bin') == b'\xe9'+count.to_bytes(4, 'little')+bytes(count)+b'\xc3'
    print('PASS complete large 64-bit map, qualified labels, final pass and failed rebuild preservation')
    assert read('/big.bin') == b'K64'+payload+b'{'
    print('PASS error statuses, resource limits, protected paths and >9 MiB file inclusion')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-fasm-cli.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
