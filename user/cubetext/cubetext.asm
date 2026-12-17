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
fps_value rb 24
align 16
demo_bss = $
end virtual

entry:
        cld
        fninit
        and     rsp,-16
        mov     rbx,rdi
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,400 or (400 shl 16)
        mov     edx,100 or (100 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .exit
        set_native_caption caption
        lea     rsi,[demo_initial]
        lea     rdi,[demo_rw]
        mov     ecx,demo_initial_end-demo_initial
        rep movsb
        mov     rdi,rbx
        lea     rsi,[logo]
        mov     edx,logo_end-logo
        call    cube_main
.exit:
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
header_text:
        mov     [frame],rdi
        mov     [frame_w],esi
        mov     eax,edx
        lea     rdi,[fps_value]
        call    format_decimal
        canvas_text 8,2,0xffffff,caption
        canvas_text 180,2,0xffffff,toggle
        canvas_text 300,2,0xffffff,fps
        canvas_text 334,2,0xffffff,fps_value
        cmp     dword [frame_w],688
        jb      .end
        canvas_text 600,2,0xffffff,escape_text
.end:
        ret
caption db 'TinyGL in KolibriOS'
.end:
        db 0
toggle db 'F full screen',0
escape_text db 'ESC - exit',0
fps db 'FPS:',0
font = APP_BASE
include '../common/native-calls.inc'
include '../common/text.inc'
include '../common/decimal.inc'
include 'core.inc'
logo:
        file 'logio.bmp'
logo_end:
assert demo_end <= 0x1007fc000
