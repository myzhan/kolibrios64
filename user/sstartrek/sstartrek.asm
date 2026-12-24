; K64 terminal entry for Super Star Trek.
define tool_file 'SSTARTREK'
CONSOLE_EDIT_KEYS = 1
include '../common/coff-entry.inc'

tool_main:
        mov     r8,rdi
        lea     rdi,[sst_rw]
        lea     rsi,[sst_initial]
        mov     ecx,sst_initial_end-sst_initial
        rep movsb
        mov     rdi,r8
        jmp     sst_run

game_exit:
        jmp     exit
system_seed:
        rdtsc
        xor     eax,edx
        ret
system_clock:
        mov     eax,SYS_SYSTEM
        syscall
        ret
read_key:
        mov     rsi,rdi
        mov     edx,1
        xor     r10d,r10d
        mov     edi,CONSOLE_READ
        mov     eax,SYS_CONSOLE
        syscall
        ret

; SysV doubles cross the SSE/x87 boundary in a private stack slot.
include '../common/x87-math.inc'
sqrt:
        sqrtsd  xmm0,xmm0
        ret
floor:
        cvttsd2si rax,xmm0
        cvtsi2sd xmm1,rax
        ucomisd xmm1,xmm0
        jbe     .done
        dec     rax
        cvtsi2sd xmm1,rax
.done:
        movapd  xmm0,xmm1
        ret
sin:
        sub     rsp,8
        movsd   [rsp],xmm0
        fld     qword [rsp]
        fsin
        jmp     store_result
cos:
        sub     rsp,8
        movsd   [rsp],xmm0
        fld     qword [rsp]
        fcos
        jmp     store_result
log:
        sub     rsp,8
        fldln2
        movsd   [rsp],xmm0
        fld     qword [rsp]
        fyl2x
        jmp     store_result
atan2:
        sub     rsp,8
        movsd   [rsp],xmm0
        fld     qword [rsp]
        movsd   [rsp],xmm1
        fld     qword [rsp]
        fpatan
        jmp     store_result
pow:
        ; The game only raises nonnegative bases to positive or real powers.
        xorpd   xmm2,xmm2
        ucomisd xmm0,xmm2
        je      .zero
        sub     rsp,8
        movsd   [rsp],xmm1
        fld     qword [rsp]
        movsd   [rsp],xmm0
        fld     qword [rsp]
        fyl2x
        call    exponent2
        jmp     store_result
.zero:
        ret
store_result:
        fstp    qword [rsp]
        movsd   xmm0,[rsp]
        add     rsp,8
        ret

include 'core.inc'
game_doc:
        file 'game/sst.doc'
game_doc_end:
