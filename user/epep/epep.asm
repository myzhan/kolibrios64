; SPDX-License-Identifier: GPL-3.0-or-later
define tool_file 'EPEP'
include '../common/coff-entry.inc'

; PROCESS_LOAD_FILE returns a pointer and decoded size in RAX and RDX.
epep_load:
        mov     rsi,rdi
        mov     edi,PROCESS_LOAD_FILE
        jmp     process_call
epep_reserve:
        mov     esi,edi
        mov     edi,PROCESS_BLOCK_RESERVE
        jmp     process_call
include 'core.inc'
assert $ < 0x100600000
