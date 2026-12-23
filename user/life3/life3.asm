; Native host for Life 18.11.20
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
FILE_DIALOG_FILTERED = 1
dialog_filter db 'lif,rle',0
virtual at 0x100600000
include '../common/dialog-storage.inc'
align 16
life3_bss = $
end virtual

start:
        cld
        and     rsp,-16
        mov     r12,rdi
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,476 or (387 shl 16)
        mov     edx,50 or (50 shl 16)
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        jnz     .exit
        set_native_caption caption
        mov     rdi,r12
        call    life3_main
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall

pick_pending:
        mov     rax,[dialog_pid]
        ret
pick_result:
        call    poll_file_dialog
        test    eax,eax
        jz      .empty
        lea     rax,[dialog_path]
.empty: ret

wheel:
        mov     edi,SYSTEM_POINTER_SCROLL
        mov     eax,SYS_SYSTEM
        syscall
        shr     edx,16
        cmp     edx,35
        jae     .done
        xor     eax,eax
.done:  ret
toolbar_icons:
        lea     rax,[icons]
        ret
memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret

include 'core.inc'
FRAME_POINTER = 1
frame = pixels
include '../common/native-calls.inc'
include '../common/open-dialog.inc'
include '../common/decimal.inc'
caption db 'Life 18.11.20'
.end:
font file '../charsets/fonts/cp866-6x9.raw'
align 4
icons file 'toolbar.bgrx'
assert $ - icons = 10*21*21*4
