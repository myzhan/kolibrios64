; Native Fplay frontend.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

WINDOW_CLIENT_WIDTH = 640
WINDOW_CLIENT_HEIGHT = 375
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
FILE_DIALOG_LONG = 1

SYS_READ = 5
SYS_SEEK = 7

virtual at 0x100600000
frame       rd CLIENT_W*CLIENT_H
dialog_pid  rq 1
dialog_reader rq 1
dialog_arg  rb 32
dialog_path rb PROCESS_PIPE_BYTES
align 16
aac_stack rb 160*1024
aac_stack_top = $
fplay_bss = $
end virtual

start:
        cld
        and     rsp,-16
        mov     r12,rdi
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,192 or (200 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,r12
        call    fplay_main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

fplay_picker:
        sub     rsp,8
        call    poll_file_dialog
        add     rsp,8
        test    eax,eax
        jz      .out
        lea     rax,[dialog_path]
.out:
        ret

fplay_picker_pending:
        xor     eax,eax
        cmp     qword [dialog_pid],0
        setne   al
        ret

; Return the position in the low dword and the button flags in the high dword.
fplay_pointer:
        test    edi,edi
        jz      .poll
        mov     edi,POLL_CLIENT
.poll:
        mov     eax,SYS_POLL
        syscall
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret

; Return the displayed client origin and size in the low and high dwords.
fplay_geometry:
        mov     edi,SYSTEM_WINDOW_GEOMETRY
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .unavailable
        shl     rdx,32
        or      rax,rdx
        ret
.unavailable:
        xor     eax,eax
        ret

; Return a packed width and height, or zero if no native buffer was available.
fplay_acquire_native:
        mov     edi,SYSTEM_FULLSCREEN
        mov     esi,FULLSCREEN_ACQUIRE_NATIVE
        mov     eax,SYS_SYSTEM
        syscall
        test    eax,eax
        mov     eax,0
        cmovz   eax,edx
        ret

fplay_upload:
        mov     r8d,edx
        mov     r10d,esi
        mov     rdx,rdi
        mov     esi,FULLSCREEN_UPLOAD
        mov     edi,SYSTEM_FULLSCREEN
        mov     eax,SYS_SYSTEM
        syscall
        ret

memmove:
        mov     rax,rdi
        cmp     rdi,rsi
        jbe     memcpy
        test    rdx,rdx
        jz      .done
.backward:
        dec     rdx
        mov     cl,[rsi+rdx]
        mov     [rdi+rdx],cl
        jnz     .backward
.done:
        ret

; FAAD uses nested transform buffers larger than the default user stack.
fplay_aac_decode:
        push    r12
        mov     r12,rsp
        lea     rsp,[aac_stack_top]
        call    NeAACDecDecode
        mov     rsp,r12
        pop     r12
        ret

memcmp:
        xor     eax,eax
        mov     rcx,rdx
        repe    cmpsb
        je      .equal
        movzx   eax,byte [rdi-1]
        movzx   ecx,byte [rsi-1]
        sub     eax,ecx
.equal:
        ret

align 4
skin_panel:    file 'skin/panel.raw'
skin_left:     file 'skin/panelleft.raw'
skin_right:    file 'skin/panelright.raw'
skin_play:     file 'skin/playbtn.raw'
skin_pause:    file 'skin/pausebtn.raw'
skin_stop:     file 'skin/stopbtn.raw'
skin_progress: file 'skin/pbar.raw'
skin_level:    file 'skin/prg_level.raw'
skin_slider:   file 'skin/slider.raw'
skin_volume:   file 'skin/vol_slider.raw'
skin_full:     file 'skin/fullbn.raw'

caption db 'Fplay Video'
.end:
include '../common/native-calls.inc'
include '../common/canvas.inc'
font = video_font
include '../common/fileio.inc'
include '../common/open-dialog.inc'
include '../common/jpeg/runtime.inc'
include '../common/jpeg/decoder.inc'
include 'core.inc'
include 'h264.inc'
include 'aac.inc'
