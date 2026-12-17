; Exercise the ordinary OpenDialog client with X-Tree as its provider.
use64
org 0x100400000
        db 'K64APP01'
        dd 24,start-0x100400000
        dq 0
FILE_DIALOG_XTREE = 1
FILE_DIALOG_FILTERED = 1
virtual at 0x100600000
include '../../user/common/dialog-storage.inc'
end virtual
start:
        cld
        lea r12,[opened]
        cmp byte [rdi],'s'
        je .save
        cmp byte [rdi],'d'
        je .folder
        call open_file_dialog
        jmp .wait
.save:
        lea r12,[saved]
        call open_save_dialog
        jmp .wait
.folder:
        lea r12,[folder]
        call open_folder_dialog
.wait:
        test rax,rax
        js .fail
.poll:
        call poll_file_dialog
        test eax,eax
        jnz .record
        cmp qword [dialog_pid],0
        je .fail
        mov edi,4
        mov esi,2
        mov eax,10
        syscall
        jmp .poll
.record:
        lea rdx,[dialog_path]
        xor r10d,r10d
.length:
        inc r10
        cmp byte [rdx+r10-1],0
        jne .length
        mov rsi,r12
        mov edi,5
        mov eax,11
        syscall
        mov edi,eax
        jmp .exit
.fail:
        mov edi,1
.exit:
        xor eax,eax
        syscall
include '../../user/common/decimal.inc'
include '../../user/common/open-dialog.inc'
dialog_filter db 'txt,rtf',0
opened db '/OPEN.RES',0
saved db '/SAVE.RES',0
folder db '/DIR.RES',0
