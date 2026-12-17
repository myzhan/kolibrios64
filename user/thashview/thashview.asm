; Native TinyHashView 2.6.2. The chooser passes a FAT32 path through IPC.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,entry-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/clipboard.inc'
virtual at 0x100600000
frame rd 665*125
include '../common/dialog-storage.inc'
align 16
thash_bss = $
end virtual
entry:
        cld
        and rsp,-16
        call checksum_main
        xor edi,edi
        mov eax,SYS_EXIT
        syscall
choose_path:
        call open_file_dialog
        test rax,rax
        js .cancel
.wait:
        call poll_file_dialog
        test eax,eax
        jnz .chosen
        cmp qword [dialog_pid],0
        je .cancel
        mov edi,EVENT_CHILD_EXIT
        mov r10,[dialog_pid]
        mov rsi,-1
        mov eax,SYS_WAIT_EVENT
        syscall
        jmp .wait
.chosen:
        lea rax,[dialog_path]
        ret
.cancel:
        xor eax,eax
        ret
clip_text:
        ; Return only a text item, with space for the caller's terminator.
        mov rdx,rdi
        mov rdi,SYSTEM_CLIP_SLICE
        mov r10d,64
        xor r8d,r8d
        mov eax,SYS_SYSTEM
        syscall
        test edx,edx
        jz .done
        mov rax,-1
.done:  ret
memset:
        mov r8,rdi
        mov eax,esi
        mov rcx,rdx
        rep stosb
        mov rax,r8
        ret
include '../common/native-calls.inc'
include '../common/decimal.inc'
include '../common/open-dialog.inc'
include 'core.inc'
font file '../charsets/fonts/cp866-8x16.raw'
