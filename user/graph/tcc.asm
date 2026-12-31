; programs/other/graph/branches/tcc_current, compiled by tools/gen-graph.py
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
WINDOW_CLIENT_WIDTH = 592
WINDOW_CLIENT_HEIGHT = 442
include '../common/window.inc'
include '../common/system.inc'
include '../common/events.inc'
include '../common/screen.inc'
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
align 16
graph_bss = $
end virtual
start:
        cld
        and     rsp,-16
        mov     r12,rdi
        lea     rdi,[graph_rw]
        lea     rsi,[graph_initial]
        mov     ecx,graph_initial_end-graph_initial
        rep     movsb
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,100 or (80 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,r12
        call    graph_start
        mov     edi,eax
        xor     eax,eax
        syscall
        ud2
include '../common/native-calls.inc'
include '../common/fileio.inc'
include '../common/x87-math.inc'
; Small libm ABI bridge. Arguments in XMM0 and XMM1, empty x87 stack on return.
sqrt:
        sqrtsd  xmm0,xmm0
        ret
iterate fn, sin,cos
fn:
        sub     rsp,8
        movsd   [rsp],xmm0
        fld     qword [rsp]
        f#fn
        jmp     fp_result
end iterate
atan2:
        sub     rsp,8
        movsd   [rsp],xmm0
        fld     qword [rsp]
        movsd   [rsp],xmm1
        fld     qword [rsp]
        fpatan
        jmp     fp_result
log2:
        movsd   xmm1,[unity]
        jmp     log_product
positive_power:
        call    log_product
        sub     rsp,8
        movsd   [rsp],xmm0
        fld     qword [rsp]
        call    exponent2
        jmp     fp_result
log_product:
        sub     rsp,8
        movsd   [rsp],xmm1
        fld     qword [rsp]
        movsd   [rsp],xmm0
        fld     qword [rsp]
        fyl2x
        jmp     fp_result
fmod:
        sub     rsp,8
        movsd   [rsp],xmm1
        fld     qword [rsp]
        movsd   [rsp],xmm0
        fld     qword [rsp]
.reduce:
        fprem
        fnstsw  ax
        test    ah,4
        jnz     .reduce
        fstp    st1
fp_result:
        fstp    qword [rsp]
        movsd   xmm0,[rsp]
        add     rsp,8
        ret
unity   dq 1.0
font    file '../charsets/fonts/Unicode-8x16.raw':0,128*16
        include '../common/font866.inc'
font6   file '../../kernel/desktop/assets/classic-font.raw'
include 'tcc.inc'
assert graph_rw+graph_initial_end-graph_initial <= 0x100780000
