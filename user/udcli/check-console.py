#!/usr/bin/env python3
"""Exercise the original UDCLI C frontend in the guest via a console channel."""
import argparse
from pathlib import Path
import runpy
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
SUITE = ROOT / 'tests/stage2-desktop'
sys.path.insert(0, str(SUITE))
batch = runpy.run_path(str(SUITE / 'check-ktcc-upstream.py'))
UDCLI = '/KOLIBRIOS/DEVELOP/UDCLI'


def check(work, bin_dir, program):
    if program is None:
        files = batch['fixture_manifest'](batch['builder'], ROOT / 'user/desktop-manifest.json')
        program = files[UDCLI]
    extra = {UDCLI: program}
    for name, data in {
        'A.BIN': bytes.fromhex('904889d8c3'),
        'HEX.TXT': b'89 d8\r\nc3\n',
        'BAD.TXT': b'90 1FF',
        'LONG.BIN': bytes.fromhex('48b81122334455667788'),
        'SPACE NAME.BIN': bytes.fromhex('90'),
    }.items():
        (work / name).write_bytes(data)
        extra['/' + name] = work / name

    cases = [
        ('-h', 0, b'Usage: udcli'),
        ('--version', 0, b'udis86 1.7'),
        ('-64 -s 1 -o 1000 -c 3 /a.bin', 0, b'0000000000001000 4889d8           mov rax, rbx'),
        ('-x -att -nohex -noff /hex.txt', 0, b' mov %ebx, %eax'),
        ('-16 -x /hex.txt', 0, b'mov ax, bx'),
        ('-v intel -32 -intel /hex.txt -x', 0, b'mov eax, ebx'),
        ('-64 -v amd -o 10ffffffff /long.bin', 0,
         b'00000010ffffffff 48b8112233445566 mov rax, 0x8877665544332211\n                -7788'),
        ('-noff "/space name.bin"', 0, b'90               nop'),
        ('-64 -x', 0, b'mov rax, rbx', b'48 89 d8\r\n\x04'),
        ('-32 -x', 0, b'mov eax, 0xff332211', b' ' * 1023 + b'b8 11 22 33 ff\x04'),
        ('-32 -att -x', 0, b'$0xff332211', b'b8 11 22 33 ff\x04'),
        ('-64 -x', 1, b'Invalid input', b'xx\x04'),
        ('-64 -s 1 -c 0x3', 0, b'mov rax, rbx', bytes.fromhex('904889d8c3') + b'\x04'),
        # These failures must preserve the listing from the last successful stdin read.
        ('-64 -s 99 /a.bin', 1, b'Invalid value'),
        ('-64 -o 10000000000000000 /a.bin', 1, b'Invalid value'),
        ('-v z /a.bin', 1, b'Invalid value'),
        ('-z /a.bin', 1, b'Invalid option'),
        ('/a.bin /a.bin', 1, b'Multiple files'),
        ('-64 -x -c 1 /bad.txt', 1, b'Invalid input'),
        ('/missing.bin', 2, b'Cannot read input'),
    ]
    commands = ['!' + UDCLI.lower() + ' ' + case[0] for case in cases]
    streams = [case[3] if len(case) > 3 else b'' for case in cases]
    results = batch['run_batch'](work, bin_dir, extra, commands, stdin=streams)
    for case, (status, out) in zip(cases, results):
        assert status == case[1] and case[2] in out, (case[0], status, out)
    fs = batch['fat']['Fat32']((work / 'disk.img').read_bytes(), long_names=True)
    listing = fs.read('/DISASM.OUT')
    assert listing == b'0000000000000000 4889d8           mov rax, rbx\n', listing
    print(f'PASS {len(results)} UDCLI console cases and persisted listing')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    parser.add_argument('--program', type=Path, help='private UDCLI binary instead of the installed one')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='udcli.') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.program.resolve() if args.program else None)
