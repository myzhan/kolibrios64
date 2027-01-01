; Native port of iadn's TinyGL cube. Original logo by Lrz.
include '../tinygl/header.inc'
include 'imports.inc'
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
FRAME_POINTER = 1
TEXT_FRAME_POINTER = 1
TEXT_DYNAMIC_STRIDE = 1
virtual at 0x100600000
frame rq 1
frame_w rd 1
align 16
demo_bss = $
end virtual

entry:
        cld
        fninit
        and     rsp,-16
        mov     rbx,rdi
        set_native_caption caption
        lea     rsi,[demo_initial]
        lea     rdi,[demo_rw]
        mov     ecx,demo_initial_end-demo_initial
        rep movsb
        mov     rdi,rbx
        lea     rsi,[logo]
        mov     edx,logo_end-logo
        call    cube_main
        mov     edi,eax
        mov     eax,SYS_EXIT
        syscall

acquire:
        mov     edi,SYSTEM_FULLSCREEN
        mov     esi,FULLSCREEN_ACQUIRE_NATIVE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        cmovz   rax,rdx
        ret
show_full:
        mov     rdx,rsi
        mov     r8d,edi
        xor     r10d,r10d
        mov     edi,SYSTEM_FULLSCREEN
        mov     esi,FULLSCREEN_UPLOAD
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .end
        mov     edi,SYSTEM_FULLSCREEN
        mov     esi,FULLSCREEN_PRESENT
        xor     edx,edx
        mov     eax,SYS_SYSTEM
        syscall
.end:
        ret
caption db 'TinyGL in KolibriOS'
.end:
        db 0
font = APP_BASE
include '../common/native-calls.inc'
include '../common/text.inc'
include 'core.inc'
logo:
        file 'logio.bmp'
logo_end:
assert demo_end <= 0x1007fc000
assert demo_constructors = demo_constructors_end
assert logo_end - logo = 39774
assert $ <= 0x100600000
