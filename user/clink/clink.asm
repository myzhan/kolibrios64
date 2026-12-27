; SPDX-License-Identifier: GPL-3.0-or-later
define tool_file 'CLINK'
include '../common/coff-entry.inc'
clink_mutate:
        mov     r10,rcx
        xor     r8d,r8d
        xor     r9d,r9d
        mov     eax,11
        syscall
        ret

clink_cwd:
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,PROCESS_GET_CWD
        xor     r10d,r10d
        jmp     process_call

include 'core.inc'
assert $ < 0x100600000
