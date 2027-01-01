#!/usr/bin/env python3
"""Build the original Oberon driver callback with Akron OB07 and fasm2.

The K64 registration loop replaces the original entry point and core.dll.
Default builds compile in a private guest. --verify uses the checked-in
fasm2 text and needs no disassembler. --check also regenerates that text.
"""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
TESTS = ROOT / 'tests/stage2-desktop'
SDK = '/KOLIBRIOS/DEVELOP/OBERON07/'
ORIGINAL = HERE / 'upstream/drv.ob07'
TARGET = HERE / 'test_drv.inc'
# Reuse the ELF procedure extractor and its checks for external references,
# relocations and branches outside the selected leaf.
leaf = runpy.run_path(str(ROOT / 'user/cedit/generate-blocks.py'))


def prepare():
    """Keep the original record and implementation, adapting wire widths."""
    src = ORIGINAL.read_text()
    body = src[src.index('PROCEDURE [stdcall] service_proc'):src.index('END service_proc;')]
    record = src[src.index('TYPE'):src.index('PROCEDURE [stdcall-,')]
    # SYSTEM.GET32 writes the low four bytes of a native INTEGER. Clear
    # the rest explicitly. The final PUT32 preserves original wraparound.
    body = body.replace('[stdcall] service_proc (my_ctl: ioctl_t)',
                        '[systemv] service_proc* (packet, output: INTEGER)')
    body = body.replace('VAR', 'VAR\n    my_ctl: ioctl_t;', 1)
    body = body.replace('SYSTEM.SIZE(INTEGER)', '4')
    body = body.replace('SYSTEM.GET(', 'SYSTEM.GET32(').replace('SYSTEM.PUT(', 'SYSTEM.PUT32(')
    body = body.replace('res := 0', 'res := 4')
    # Packet lengths are unsigned 64-bit fields, matching asm_drv and
    # c_drv. A high sign bit denotes a value above either minimum.
    body = body.replace('IF my_ctl.io_code = 0 THEN', '''SYSTEM.GET(packet+8,my_ctl.io_code);
    SYSTEM.GET(packet+16,my_ctl.inp_size);
    SYSTEM.GET(packet+24,my_ctl.out_size);
    my_ctl.input := packet+32;
    my_ctl.output := output;
    a := 0; b := 0;
    IF (my_ctl.io_code = 0) &
       ((my_ctl.inp_size < 0) OR (my_ctl.inp_size >= 8)) &
       ((my_ctl.out_size < 0) OR (my_ctl.out_size >= 4)) THEN''')
    return 'MODULE drv;\nIMPORT SYSTEM;\n' + record + body + '''END service_proc;

(* Akron does not emit symbol sizes. Mark the end of the leaf. *)
PROCEDURE [systemv] EndService* (): INTEGER;
    RETURN 0
END EndService;
END drv.
'''


def compile_oberon(work, args):
    src = work / 'drv.ob07'
    src.write_text(prepare())
    if args.compiler:
        runner = [args.runner.resolve()] if args.runner else []
        obj = work / 'drv.so'
        subprocess.run([*runner, args.compiler.resolve(), src, 'linux64so', '-out', obj,
                        '-upper', '-nochk', 'a'], check=True)
        return obj.read_bytes()
    sys.path.insert(0, str(TESTS))
    batch = runpy.run_path(str(TESTS / 'check-ktcc-upstream.py'))
    files = batch['fixture_manifest'](batch['builder'], ROOT / 'user/desktop-manifest.json')
    compiler = SDK + 'COMPILER.KEX'
    inputs = {p: f for p, f in files.items()
              if p in (compiler, SDK + 'LIB') or p.upper().startswith(SDK + 'LIB/LINUX/')}
    inputs['/DRV.OB07'] = src
    command = f'!{compiler} /drv.ob07 linux64so -out /drv.so -upper -nochk a'
    for status, log in batch['run_batch'](work, args.bin_dir.resolve(), inputs, [command]):
        print(log.decode(errors='replace'))
        if status:
            raise SystemExit(f'OB07 exited with {status}')
    disk = batch['fat']['Fat32']((work / 'disk.img').read_bytes(), long_names=True)
    return disk.read('/DRV.SO')


def assemble(source, output):
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", source, output],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    return output.read_bytes()


def unit(work):
    # The harness links the assembled service_proc leaf only. It cannot
    # start the K64 driver or issue kernel requests.
    apple = sys.platform == 'darwin'
    arch = ['-arch', 'x86_64'] if apple else ['-m64']
    symbol = '_oberon_add' if apple else 'oberon_add'
    bridge = work / 'leaf.s'
    bridge.write_text(f'.text\n.p2align 4\n.globl {symbol}\n{symbol}:\n.incbin "leaf.bin"\n'
                      + ('' if apple else '.section .note.GNU-stack,"",@progbits\n'))
    binary = work / 'test'
    subprocess.run([os.environ.get('CC', 'cc'), *arch, '-std=c11', '-O2', '-Wall', '-Wextra',
                    '-Werror', HERE / 'test-oberon.c', bridge, '-o', binary], cwd=work, check=True)
    subprocess.run([binary], check=True)


def generate(work, args):
    if args.source:
        other = args.source / 'drivers/examples/oberon_drv/drv.ob07'
        if ORIGINAL.read_bytes() != other.read_bytes():
            raise ValueError(f'original Oberon driver differs from {other}')
    obj = compile_oberon(work, args)
    code = leaf['extract'](obj, b'service_proc', b'EndService')
    if args.verify:
        text = TARGET.read_text()
    else:
        body = leaf['render'](code).split('cedit_edit_block:\n', 1)[1]
        text = ('; Generated by generate-oberon.py from upstream/drv.ob07 with Akron OB07.\n'
                'service_proc:\n' + body)
        if args.check and text != TARGET.read_text():
            raise ValueError('stale test_drv.inc')
    asm = work / 'leaf.asm'
    asm.write_text('use64\norg 0\n' + text)
    if assemble(asm, work / 'leaf.bin') != code:
        raise ValueError('fasm2 changed the OB07 driver procedure')
    if args.image:
        image = args.image.read_bytes()
        if image[:8] != b'K64APP01' or image.count(b'test_drv\0' + code) != 1:
            raise ValueError('missing Oberon service in test_drv.sys')
        start = image.index(b'test_drv\0' + code) + len(b'test_drv\0')
        if not any(image[pos] == 0xe8 and pos + 5 + struct.unpack_from('<i', image, pos + 1)[0] == start
                   for pos in range(24, start - 4)):
            raise ValueError('no service loop call to the Oberon procedure')
    unit(work)
    if not (args.check or args.verify):
        TARGET.write_text(text)
    print('PASS OB07 test_drv service_proc:', len(code), 'bytes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--compiler', type=Path, help='optional host Linux OB07 compiler')
    parser.add_argument('--runner', type=Path)
    parser.add_argument('--source', type=Path, help='reference KolibriOS checkout')
    parser.add_argument('--image', type=Path, help='assembled test_drv.sys to check')
    group = parser.add_mutually_exclusive_group()
    group.add_argument('--check', action='store_true', help='compare generated fasm2 source')
    group.add_argument('--verify', action='store_true', help='verify the assembled bytes without ndisasm')
    with tempfile.TemporaryDirectory(prefix='drv-') as tmp:
        generate(Path(tmp).resolve(), parser.parse_args())
