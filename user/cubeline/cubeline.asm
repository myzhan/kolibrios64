; Cubeline, native port of iadn's TinyGL demo.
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
frame rd 400*400
window_depth rd 400*400
align 16
cubeline_bss = $
end virtual
entry:
        cld
        fninit
        and rsp,-16
        set_native_caption caption
        lea rsi,[cubeline_initial]
        lea rdi,[cubeline_rw]
        mov ecx,cubeline_initial_end-cubeline_initial
        rep movsb
        call cubeline_main
        mov edi,eax
        mov eax,SYS_EXIT
        syscall
; SysV takes the angle in XMM0 and the two output addresses in RDI/RSI.
angle_sincos:
        sub rsp,8
        movss [rsp],xmm0
        fld dword [rsp]
        fsincos
        fstp dword [rsi]
        fstp dword [rdi]
        add rsp,8
        ret
clear_pixels:
        mov rcx,rsi
        xor eax,eax
        rep stosd
        ret
include '../common/fullscreen-c.inc'
upload_band:
        mov r8d,edx
        mov r10d,esi
        mov rdx,rdi
        mov esi,FULLSCREEN_UPLOAD
        mov edi,SYSTEM_FULLSCREEN
        mov eax,SYS_SYSTEM
        syscall
        ret
include '../common/native-calls.inc'
include 'core.inc'
assert cubeline_constructors_end = cubeline_constructors
caption db 'TinyGL in KolibriOS'
.end:
font file '../charsets/fonts/cp866-8x16.raw'
small_font file '../charsets/fonts/cp866-6x9.raw'
assert $ <= 0x100600000
