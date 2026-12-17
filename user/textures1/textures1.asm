; Native Globe, based on TinyGL asm_fork/examples/textures1.asm.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
virtual at 0x100600000
frame rd 450*430
align 16
globe_bss = $
end virtual
entry:
        cld
        fninit
        and     rsp,-16
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,450 or (430 shl 16)
        mov     edx,50 or (30 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .exit
        set_native_caption caption
        call    globe_main
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
; Input angle in turns.
sincos_turn:
        sub     rsp,8
        movss   [rsp],xmm0
        fld     dword [rsp]
        fldpi
        fadd    st0,st0
        fmulp   st1,st0
        fsincos
        fstp    dword [rsi]
        fstp    dword [rdi]
        add     rsp,8
        ret
include '../common/native-calls.inc'
include 'core.inc'
caption db 'Test textures, [Esc] - exit, [<-],[->],[Up],[Down] - rotate'
.end:
align 16
earth file 'earth.raw'
palette = earth+1024*512
toolbar = palette+256*4
font = toolbar+4*21*21*4
assert $ <= 0x100600000
