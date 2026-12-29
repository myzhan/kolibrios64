; SPDX-License-Identifier: GPL-3.0-or-later
define tool_file 'AVRA'
TOOL_MAIN_STACK = 1024 * 1024
include '../common/coff-entry.inc'

avra_cwd:
        mov     rsi,rdi
        mov     edx,PROCESS_PATH_BYTES
        xor     r10d,r10d
        mov     edi,PROCESS_GET_CWD
        jmp     process_call
avra_load:
        mov     rsi,rdi
        mov     edi,PROCESS_LOAD_FILE
        jmp     process_call
avra_reserve:
        mov     esi,edi
        mov     edi,PROCESS_BLOCK_RESERVE
        jmp     process_call
avra_clock:
        mov     eax,SYS_SYSTEM
        syscall
        ret
avra_abort:
        jmp     failed

include 'core.inc'
assert $ < 0x100600000
