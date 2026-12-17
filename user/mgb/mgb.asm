; Kolibri Graphical Benchmark 0.9, native x86-64.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
WINDOW_CLIENT_WIDTH = 520
WINDOW_CLIENT_HEIGHT = 338
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
FILE_DIALOG_LONG = 1
FILE_DIALOG_FILTERED = 1
TEXT_CP866 = 1
virtual at 0x100600000
dialog_pid rq 1
dialog_reader rq 1
dialog_path rb 4096
dialog_arg rb 288
align 16
frame rd CLIENT_W*CLIENT_H
mgb_bss = $
end virtual
pixels = frame
start:
        cld
        and     rsp,-16
        mov     rbx,rdi
        set_native_caption caption
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,rbx
        call    mgb_main
        mov     edi,eax
        xor     eax,eax
        syscall
        ud2
caption db 'Kolibri Graphical Benchmark 0.9'
.end:
dialog_filter db 'mgb',0
; Full five-argument SYS_SYSTEM wrapper for text and image calls.
benchmark_draw:
        mov     r10,rcx
        mov     eax,SYS_SYSTEM
        syscall
        ret
; SysV buffer, client x, client y, width and height.
blit:
        add     esi,CLIENT_X
        add     edx,CLIENT_Y
        mov     r10d,ecx
        mov     eax,SYS_BLIT
        syscall
        ret
; Original MGB picture rows use two different native drawing services.
picture_bgr:
        mov     rsi,rdi
        mov     edi,SYSTEM_PUT_IMAGE
        mov     edx,(90 shl 16) or 123
        mov     r10d,(15 shl 16) or 33
        mov     r9d,24
        mov     eax,SYS_SYSTEM
        syscall
        ret
picture_blitter:
        sub     rsp,BLIT_RECORD_BYTES
        xor     eax,eax
        mov     [rsp+BLIT_DST_X],rax
        mov     [rsp+BLIT_SRC_X],rax
        mov     rax,90 or (123 shl 32)
        mov     [rsp+BLIT_WIDTH],rax
        mov     [rsp+BLIT_SRC_WIDTH],rax
        mov     [rsp+BLIT_PIXELS],rdi
        mov     qword [rsp+BLIT_STRIDE],90*4
        mov     edi,SYSTEM_BLIT_BITMAP
        mov     esi,BLIT_CLIENT_RELATIVE
        mov     rdx,rsp
        mov     eax,SYS_SYSTEM
        syscall
        add     rsp,BLIT_RECORD_BYTES
        ret
; Accept a result only from our own worker.
receive_result:
        mov     r8,rdi
        mov     edi,7
        mov     edx,128
        mov     eax,10
        syscall
        cmp     rdx,r8
        je      .done
        xor     eax,eax
.done:  ret
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret
memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret
choose_file:
        push    rbx
        xor     ebx,ebx
        test    edi,edi
        jnz     .save
        call    open_file_dialog
        jmp     .started
.save:
        call    open_save_dialog
.started:
        test    rax,rax
        js      .done
.poll:
        call    poll_file_dialog
        test    eax,eax
        jz      .wait
        lea     rbx,[dialog_path]
.wait:
        cmp     qword [dialog_pid],0
        je      .done
        xor     edi,edi
        mov     esi,2
        mov     eax,SYS_WAIT_EVENT
        syscall
        jmp     .poll
.done:
        mov     rax,rbx
        pop     rbx
        ret
include '../common/native-calls.inc'
include '../common/decimal.inc'
include '../common/fileio.inc'
include '../common/open-dialog.inc'
include '../common/text.inc'
font = video_font
include 'core.inc'
