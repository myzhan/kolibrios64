#!/usr/bin/env python3
"""Check code padding separately from embedded constants and writable data."""
from pathlib import Path
import runpy

convert = runpy.run_path(str(Path(__file__).resolve().parents[2]/'tools/native_fasm.py'))['fasm_source']
fragment = """
.text
xor eax, eax
.p2align 4, 0x90
.Lloop:
inc eax
.section .rodata
.p2align 3
.quad 1
.section .text.test,"ax",@progbits
.p2align 3
ret
.bss
.p2align 4
.zero 8
"""
result = convert(fragment,'native','0x100600000')
lines = [s.strip() for s in result.splitlines() if s.strip().startswith('align ')]
if lines != ['align 16, 0x90','align 8','align 8, 0x90','align 16']:
    raise ValueError(result)
print('PASS: native fasm2 code alignment and data alignment')

strings = convert('''
.text
rep movsdi es:[rdi], [rsi]
rep movsb byte ptr es:[rdi], byte ptr [rsi]
rep movsq
rep stosd dword ptr es:[rdi], eax
''', 'native', '0')
ops = [s.strip() for s in strings.splitlines() if s.strip().startswith('rep ')]
if ops != ['rep movsd', 'rep movsb', 'rep movsq', 'rep stosd']:
    raise ValueError(strings)
print('PASS: LLVM string instruction widths and implicit operands')
