; Native CNC Control. Based on Igor Afanasyev and Sergey Efremenkov's UI.
use64
APP_BASE = 0x100400000
org APP_BASE
include '../common/process.inc'
include 'imports.inc'
include '../common/window.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/clipboard.inc'
FILE_DIALOG_FILTERED = 1
virtual at 0x100600000
        include '../common/dialog-storage.inc'
        align 16
        app_data = $
end virtual
entry:
        cld
        and rsp,-16
        call control_main
        mov edi,eax
        xor eax,eax
        syscall
include '../common/native-calls.inc'
include '../common/fileio.inc'
include '../common/decimal.inc'
include '../common/open-dialog.inc'
include '../common/clipboard-snapshot.inc'
; Find the newest text item without mixing history revisions.
latest_text:
        push rbx
        push r12
        push r13
        mov rbx,rdi
        mov edi,SYSTEM_CLIP_COUNT
        mov eax,SYS_SYSTEM
        syscall
        mov r12,rax
        mov r13,rdx
.next:
        dec r12
        js .empty
        mov rsi,r12
        mov rdx,rbx
        mov r8,r13
        mov r10d,4096
        call clipboard_read_snapshot
        test rax,rax
        js .done
        cmp edx,CLIPBOARD_TEXT
        jne .next
        jmp .done
.empty:
        xor eax,eax
.done:
        pop r13
        pop r12
        pop rbx
        ret
pointer:
        mov edi,POLL_CLIENT
        mov eax,SYS_POLL
        syscall
        jmp packed_sample
scroll_sample:
        mov edi,SYSTEM_POINTER_SCROLL
        mov eax,SYS_SYSTEM
        syscall
packed_sample:
        mov eax,eax
        shl rdx,32
        or rax,rdx
        ret
modifiers:
        mov edi,SYSTEM_INPUT_ACTIVITY
        mov eax,SYS_SYSTEM
        syscall
        mov eax,edx
        ret
toolbar_pixels:
        lea rax,[icons]
        ret
memset:
        mov r8,rdi
        mov eax,esi
        mov rcx,rdx
        rep stosb
        mov rax,r8
        ret
dialog_filter db 'nc',0
font file '../charsets/fonts/cp866-6x9.raw'
align 4
icons file 'toolbar.raw'
include 'core.inc'
