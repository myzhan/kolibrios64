; SPDX-License-Identifier: GPL-3.0-or-later
; K64 console entry and SysV startup for Agner Fog's Objconv.
define tool_file 'OBJCONV'
include '../common/coff-entry.inc'

obj_call:
        mov     rax,rdi
        mov     rdi,rsi
        mov     rsi,rdx
        mov     rdx,rcx
        mov     r10,r8
        ; The C wrapper supplies four arguments. GET_BDFE reads R9
        ; as its name encoding even for a header-only query.
        xor     r8d,r8d
        xor     r9d,r9d
        syscall
        ret

tool_main:
        ; Maintain SysV stack alignment while invoking global constructors.
        and     rsp,-16
        mov     r12,rdi
        lea     rsi,[objconv_initial]
        lea     rdi,[objconv_rw]
        mov     ecx,objconv_initial_end - objconv_initial
        rep     movsb
        lea     rbx,[objconv_constructors]
        lea     rbp,[objconv_constructors_end]
.next:
        cmp     rbx,rbp
        jae     .run
        call    qword [rbx]
        add     rbx,8
        jmp     .next
.run:
        mov     rdi,r12
        call    obj_main
        mov     edi,eax
        jmp     exit

include 'core.inc'
assert $ < 0x100600000
assert objconv_rw + objconv_initial_end - objconv_initial < 0x1007c0000
