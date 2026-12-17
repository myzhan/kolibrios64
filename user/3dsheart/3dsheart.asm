; Native port of Caritas by Maciej Guba, with adjustments by Madis Kalme.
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
frame rd 430*350
align 16
heart_bss = $
end virtual
entry:
        cld
        fninit
        and     rsp,-16
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,430 or (350 shl 16)
        mov     edx,100 or (100 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .exit
        set_native_caption caption
        call    heart_main
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
; The original stores the top of the fsincos stack in sinbeta.
heart_angle:
        push    rdi
        fild    dword [rsp]
        fmul    dword [radians]
        fsincos
        fstp    dword [rsi]
        fstp    dword [rdx]
        pop     rdi
        ret
sqrtf:
        sqrtss  xmm0,xmm0
        ret
memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret
include '../common/native-calls.inc'
include 'core.inc'
caption db 'Ave cruce salus mea'
.end:
radians dd 0.017453292519943295769236907684886
font file '../charsets/fonts/cp866-6x9.raw'
