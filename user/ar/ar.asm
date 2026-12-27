; SPDX-License-Identifier: GPL-3.0-or-later
; Console startup and SysV adapter for the native C archive manager.
define tool_file 'AR'
include '../common/coff-entry.inc'

ar_getcwd:
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,PROCESS_GET_CWD
        xor     r10d,r10d              ; native path encoding
        jmp     process_call

ar_read:
        mov     rsi,rdi
        mov     edx,1
        xor     r10d,r10d
        mov     edi,CONSOLE_READ
        mov     eax,SYS_CONSOLE
        syscall
        ret

ar_mutate:
        mov     r10,rcx
        xor     r8d,r8d
        xor     r9d,r9d
        mov     eax,11
        syscall
        ret

include 'core.inc'
assert $ < 0x100600000
