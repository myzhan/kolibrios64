; QR Tool 0.2b, native x86-64 interface for the original quirc library.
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
include '../common/clipboard.inc'

FILE_DIALOG_LONG = 1
virtual at 0x100600000
frame           rd 650*296
qr_preview      rd 256*256
dialog_pid      rq 1
dialog_reader   rq 1
dialog_arg      rb 32
dialog_path     rb 4096
align 16
qr_ui_bss = $
end virtual

entry:
        cld
        and     rsp,-16
        mov     rbx,rdi
        set_native_caption qr_title
        mov     rdi,rbx
        call    qr_main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

; Open a long-path Files dialog. Reap the child even after delivery so
; choosing another image immediately always opens a fresh picker.
qr_choose:
        push    rbx
        xor     ebx,ebx
        call    open_file_dialog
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

qr_pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret
qr_paste:
        mov     rdx,rdi
        mov     edi,SYSTEM_CLIP_SLICE
        mov     r10d,2047
        xor     r8d,r8d
        mov     eax,SYS_SYSTEM
        syscall
        test    edx,edx
        jz      .done
        mov     rax,-1
.done:
        ret

; SysV long qr_recognize(path, result). Keep only the unscaled BGRX
; image while detecting codes. The preview remains valid after release.
qr_recognize:
        push    rbx
        push    r12
        push    r13
        mov     rbx,rsi
        call    qr_image_load
        test    rax,rax
        jz      .invalid
        mov     r12d,edx
        mov     r13d,ecx
        mov     esi,edx
        imul    esi,ecx
        lea     esi,[rsi+rsi*4+0x100000+15]
        mov     edi,SYSTEM_HEAP_RESIZE
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .memory
        mov     rdi,rax
        mov     esi,r12d
        mov     edx,r13d
        mov     rcx,rbx
        imul    r12d,r13d
        lea     r8,[rdi+r12*4+15]
        and     r8,-16
        call    qr_decode
        mov     rbx,rax
        jmp     .release
.memory:
        mov     rbx,-2
        jmp     .release
.invalid:
        mov     rbx,-1
.release:
        mov     edi,SYSTEM_HEAP_RESIZE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        mov     rax,rbx
        pop     r13
        pop     r12
        pop     rbx
        ret

include '../common/native-calls.inc'
include '../common/decimal.inc'
include '../common/open-dialog.inc'
include '../common/fileio.inc'
include 'ui.inc'
include 'image.inc'
include 'decode.inc'
qr_title db 'QR Tool 0.2b'
.end:
font file '../charsets/fonts/cp866-8x16.raw'
