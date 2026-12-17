; PrMK, native B3-34 programmable calculator. Source: programs/emulator/PrMK.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/window.inc'
include '../common/process.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'

virtual at 0x100600000
frame rd 485*343
align 16
prmk_bss = $
end virtual
start:
        cld
        fninit
        and     rsp,-16
        mov     r12,rdi
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,485 or (343 shl 16)
        mov     edx,160 or (200 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .exit
        set_native_caption caption
        mov     rdi,r12
        call    prmk_main
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

include '../common/native-calls.inc'
keypad:
        lea     rax,[bitmap]
        ret
get_canvas:
        lea     rax,[frame]
        ret

; SysV XMM0=X, XMM1=Y, EDI opcode. Port of the x87 sequences in
; MASMFpuLib.asm and opcodes.inc. Balance the FPU stack on every exit.
prmk_math:
        sub     rsp,16
        movsd   [rsp],xmm0
        movsd   [rsp+8],xmm1
        fld     qword [rsp]
        cmp     edi,0x15
        je      .ten
        cmp     edi,0x16
        je      .exp
        cmp     edi,0x17
        je      .lg
        cmp     edi,0x18
        je      .ln
        cmp     edi,0x1b
        je      .atan
        jb      .inverse
        cmp     edi,0x1e
        jbe     .trig
        cmp     edi,0x21
        je      .sqrt
        ; FpuXexpY, X to the power Y
        fld     qword [rsp+8]
        fxch
        fyl2x
        jmp     .pow2
.ten:
        fldl2t
        jmp     .mul
.exp:
        fldl2e
.mul:
        fmulp
.pow2:
        fld     st0
        frndint
        fsub    st1,st0
        fxch
        f2xm1
        fld1
        faddp
        fscale
        fstp    st1
        jmp     .out
.lg:
        fldlg2
        jmp     .log
.ln:
        fldln2
.log:
        fxch
        fyl2x
        jmp     .out
.inverse:
        fld     st0
        fmul    st0,st0
        fld1
        fsubrp
        fsqrt
        cmp     edi,0x19
        je      .angle
        fxch
        jmp     .angle
.atan:
        fld1
.angle:
        fpatan
        jmp     .out
.trig:
        ; Reduce by 2*pi before FSIN/FCOS/FPTAN, including large arguments.
        fldpi
        fadd    st0,st0
        fxch
.reduce:
        fprem1
        fnstsw  ax
        test    ah,4
        jnz     .reduce
        fstp    st1
        cmp     edi,0x1c
        je      .sin
        cmp     edi,0x1d
        je      .cos
        fptan
        fstp    st0
        jmp     .out
.sin:
        fsin
        jmp     .out
.cos:
        fcos
        jmp     .out
.sqrt:
        fsqrt
.out:
        fstp    qword [rsp]
        movsd   xmm0,[rsp]
        add     rsp,16
        ret
include 'core.inc'
caption db 'PrMK - B3-34'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
bitmap file 'MK_b3-34_hand.bmp'
