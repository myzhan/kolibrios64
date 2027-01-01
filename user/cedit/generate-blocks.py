#!/usr/bin/env python3
"""Generate the CEdit block-editing leaf with Akron Oberon-07 1.69 and ndisasm.

On x86-64 Linux, with the compiler from the revision in user/ob07/README.md
next to its lib directory, run from the project root

  python3 user/cedit/generate-blocks.py --compiler /path/to/compiler --check

Omit --check to update blocks.inc. Set FASMG and FASM2_DIR as in
tools/gen-ob07.py. Tested with ndisasm 3.02. No Oberon compiler or
disassembler is needed for normal fasm2 builds. linux64so exports System V AMD64 procedure boundaries.
Only the standalone function is translated, without the ELF startup or RTL.
"""
import argparse
import os
from pathlib import Path
import re
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent


def extract(data, first=b'EditBlock', end=b'EndBlock', entries=None):
    def unpack(fmt, pos):
        return struct.unpack_from('<' + fmt, data, pos)

    if data[:6] != b'\x7fELF\x02\x01' or unpack('HH', 16) != (3, 62):
        raise ValueError('expected an AMD64 shared object')
    phoff, = unpack('Q', 32)
    stride, count = unpack('HH', 54)
    headers = [unpack('IIQQQQQQ', phoff + stride * i) for i in range(count)]

    def offset(address, executable=False):
        for kind, flags, start, va, _, size, _, _ in headers:
            if kind == 1 and va <= address < va+size and (not executable or flags == 5):
                return start + address - va
        raise ValueError(f'bad virtual address {address:#x}')

    # The compiler writes no section table. Use PT_DYNAMIC and the ELF
    # hash table's nchain to enumerate the exported symbols.
    (dyn_start, dyn_size), = [(p[2], p[5]) for p in headers if p[0] == 2]
    tags = {}
    for pos in range(dyn_start, dyn_start + dyn_size, 16):
        tag, val = unpack('QQ', pos)
        if tag == 0:
            break
        tags[tag] = val
    nsyms, = unpack('I', offset(tags[4]) + 4)
    symbols = {}
    for i in range(nsyms):
        name, addr = unpack('I4xQ', offset(tags[6]) + i*tags[11])
        name = data[offset(tags[5]) + name:].split(b'\0', 1)[0]
        symbols[name] = addr
    start, stop = symbols[first], symbols[end]
    if stop <= start or stop-start > (65536 if entries is not None else 8192):
        raise ValueError('unexpected procedure boundaries')
    # Reject dynamic linking inside the selected function, even if an
    # instruction with a relocation looks superficially self-contained.
    for table, size, entry in ((7, 8, 9), (17, 18, 19)):
        if table in tags:
            for i in range(0, tags[size], tags[entry]):
                address, = unpack('Q', offset(tags[table]) + i)
                if start <= address < stop:
                    raise ValueError('relocation in Oberon text')
    if entries is not None:
        for symbol in entries:
            address = symbols[symbol]
            if not start <= address < stop:
                raise ValueError(f'{symbol} outside text')
            entries[symbol] = address-start
    return data[offset(start, True):offset(stop-1, True)+1]


def render(code, document=None, exports=None):
    assembly = {}
    targets = set()
    lines = subprocess.check_output(['ndisasm', '-b64', '-'], input=code).decode()
    for line in lines.splitlines():
        if line.lstrip().startswith('-'):  # continuation of a long encoding
            continue
        address, _, insn = line.split(maxsplit=2)
        mnemonic = insn.split()[0]
        if mnemonic in ('retq', 'ret') and ' ' in insn:
            insn = 'ret ' + insn.split()[-1]
        elif mnemonic.startswith('j') or mnemonic == 'loop' or (document is not None and mnemonic == 'call'):
            dest = int(insn.split()[-1], 16)
            targets.add(dest)
            insn = f'{mnemonic} .L{dest:04x}'
        elif mnemonic not in {
                'push', 'pop', 'mov', 'movzx', 'lea', 'add', 'sub', 'inc', 'dec',
                'xor', 'and', 'or', 'shl', 'shr', 'neg', 'cmp', 'test', 'nop', 'ret',
                'leave', 'setz', 'setnz', 'sete', 'setne', 'setl', 'setle', 'setg', 'setge', 'setnl', 'cmovg', 'cmovl'}:
            if document is None or mnemonic not in {
                    'movsx', 'movsxd', 'cmovge', 'cmovle', 'imul', 'sar', 'not',
                    'seta', 'setae', 'setb', 'setbe', 'cmova', 'cmovb', 'cmovbe', 'cmovae'}:
                raise ValueError(f'unexpected instruction {insn}')
        # No external references, including RIP-relative data and absolute
        # addresses. Local stack and caller-supplied pointers are registers.
        if re.search(r'\[(?!r(?:[abcd]x|[sd]i|[sb]p|[89]|1[0-5])\b)', insn):
            raise ValueError(f'nonlocal memory reference {insn}')
        assembly[int(address, 16)] = insn
    if not assembly or targets - assembly.keys() or not insn.startswith('ret'):
        raise ValueError('function has external branches or no return')
    out = ['; Generated from Blocks.ob07 by generate-blocks.py with Akron Oberon-07.',
           '; SPDX-License-Identifier: GPL-3.0-or-later', 'cedit_edit_block:']
    if document is not None:
        for symbol,offset in document.items():
            if offset not in assembly:
                raise ValueError(f'{symbol!r} is not an instruction boundary')
        out = ['; Generated by generate.py from Document, Vector, Input, Navigation, Mouse, Labels, Search, BlockCommit, Codec, Tabs, TabLayout, Scroll and Context templates.',
               '; Original modules: upstream/{Utils,Text,Search,Lines,Encodings,RW,Tabs,CEdit,Scroll,Menu}.ob07.',
               '; SPDX-License-Identifier: GPL-3.0-or-later', 'cedit_span:']
    labels = {offset: exports[key] for key,offset in document.items()} if document else {}
    for pos, insn in assembly.items():
        if pos in labels:
            out.append(labels[pos]+' = $')
        if pos in targets:
            out.append(f'.L{pos:04x}:')
        out.append('        ' + insn)
    return '\n'.join(out) + '\n'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--compiler', required=True, type=Path)
    parser.add_argument('--runner', type=Path, help='optional host runner for Linux AMD64')
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='cedit-') as tmp:
        output = Path(tmp) / 'Blocks.so'
        runner = [args.runner.resolve()] if args.runner else []
        subprocess.run([*runner, args.compiler.resolve(), HERE/'Blocks.ob07',
                        'linux64so', '-out', output, '-nochk', 'a'], check=True)
        code = extract(output.read_bytes())
        result = render(code)
        # Require the reviewed assembly to re-encode the entire standalone
        # function exactly. Keep a previous known-good file on any failure.
        fork = Path(os.environ.get('FASM2_DIR', HERE.parents[2] / 'fasm2')).resolve()
        assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
        source = Path(tmp) / 'leaf.asm'
        binary = Path(tmp) / 'leaf.bin'
        source.write_text('use64\n' + result)
        subprocess.run([assembler, "-iInclude 'fasm2.inc'", source, binary],
                       env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
        if binary.read_bytes() != code:
            raise ValueError('fasm2 round trip changed the Oberon procedure')
    target = HERE / 'blocks.inc'
    if args.check:
        if result != target.read_text():
            raise SystemExit('stale blocks.inc')
    else:
        target.write_text(result)
    print('PASS CEdit Oberon-07 leaf, only local branch targets, no calls or relocations')


if __name__ == '__main__':
    main()
