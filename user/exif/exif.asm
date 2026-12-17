; Native port of programs/develop/libraries/exif/examples/viev_exif.asm.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,program_start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/window.inc'
include '../common/process.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/console.inc'
SYS_READ = 5
SYS_SEEK = 7
FILE_DIALOG_LONG = 1
FILE_DIALOG_FILTERED = 1

virtual at 0x100600000
frame rd 590*516
dialog_pid rq 1
dialog_reader rq 1
dialog_arg rb 64
dialog_path rb 4096
align 16
exif_bss = $
end virtual

program_start:
        cld
        and     rsp,-16
        mov     rbx,rdi
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,590 or (516 shl 16)
        mov     edx,20 or (20 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,rbx
        call    exif_main
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

load_photo:
        mov     r8,rsi
        mov     rsi,rdi
        mov     edi,PROCESS_LOAD_FILE
        mov     eax,SYS_PROCESS
        syscall
        mov     [r8],rdx
        test    rax,rax
        jns     .done
        xor     eax,eax
.done:
        ret

choose_photo:
        push    rbx
        xor     ebx,ebx
        test    edi,edi
        jnz     .save
        call    open_file_dialog
        jmp     .start
.save:
        call    open_save_dialog
.start:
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
include '../common/open-dialog.inc'
include '../common/jpeg/runtime.inc'
include '../common/jpeg/decoder.inc'
include 'core.inc'
dialog_filter db 'jpg,jpeg',0
font file '../../kernel/desktop/assets/classic-font.raw'
tags file 'tags.raw'
align 4
toolbar file 'toolbar.raw'
