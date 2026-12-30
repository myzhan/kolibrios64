; Files returns one NUL-terminated path through a private pipe.
; Reserve the fields in dialog-storage.inc or supply equivalent storage.
; Filtered callers set FILE_DIALOG_FILTERED and provide dialog_filter.
if ~ defined FILE_DIALOG_LONG
        err 'File picker needs long path storage and a pipe reader'
end if
include 'pipe.inc'
; Some callers only include pipe.inc. Resolve the loader error before
; transferring the writer, and fall back only for a missing OPENDIAL.
DIALOG_SPAWN_CHECKED = 26
open_folder_dialog:
        lea     rsi,[folder_prefix]
        jmp     start_file_dialog
open_file_dialog:
        lea     rsi,[picker_prefix]
        jmp     start_file_dialog
open_save_dialog:
        lea     rsi,[save_prefix]
start_file_dialog:
        cmp     qword [dialog_pid],0
        jne     .active
        lea     rdi,[dialog_arg]
        mov     ecx,6
        rep     movsb
        mov     edi,PROCESS_PIPE_CREATE
        mov     eax,10
        syscall
        test    rax,rax
        js      .done
        mov     [dialog_reader],rax
        push    rdx
        mov     rax,rdx
        lea     rdi,[dialog_arg+6]
        call    format_decimal
if defined FILE_DIALOG_FILTERED
        cmp     dword [dialog_arg],'@pip'
        jne     .spawn_picker
        cmp     byte [dialog_filter],0
        je      .spawn_picker
        mov     byte [rdi-1],' '
        lea     rsi,[dialog_filter]
.copy_filter:
        lodsb
        stosb
        test    al,al
        jnz     .copy_filter
.spawn_picker:
end if
if ~ defined FILE_DIALOG_XTREE
        lea     rsi,[opendial_program]
        lea     rdx,[dialog_arg]
        mov     edi,DIALOG_SPAWN_CHECKED
        mov     eax,10
        syscall
        cmp     rax,-3
        jne     .spawned
end if
        lea     rsi,[picker_program]
        lea     rdx,[dialog_arg]
        mov     edi,DIALOG_SPAWN_CHECKED
        mov     eax,10
        syscall
.spawned:
        test    rax,rax
        js      .failed
        mov     [dialog_pid],rax
        mov     rdx,rax
        mov     rsi,[rsp]
        mov     edi,PROCESS_PIPE_TRANSFER
        mov     eax,10
        syscall
        test    rax,rax
        js      .failed
        pop     rdx                    ; the picker now owns the writer
.active:
        xor     eax,eax
.done:
        ret
.failed:
        pop     rsi
        push    rax
        call    close_dialog_pipe
        call    close_dialog_reader
        pop     rax
        ret

poll_file_dialog:
        cmp     qword [dialog_pid],0
        je      .empty
        mov     rsi,[dialog_reader]
        test    rsi,rsi
        jz      .reap
        lea     rdx,[dialog_path]
        mov     r10d,PROCESS_PIPE_BYTES
        mov     r8d,PROCESS_PIPE_NONBLOCK
        mov     edi,PROCESS_PIPE_READ
        mov     eax,10
        syscall
        cmp     rax,PROCESS_PIPE_AGAIN
        je      .empty
        push    rax
        call    close_dialog_reader
        pop     rax
        cmp     rax,2
        jl      .reap
        lea     rdi,[dialog_path]
        cmp     byte [rdi],0
        je      .reap
        cmp     byte [rdi+rax-1],0
        jne     .reap
        mov     eax,1
        ret
.reap:
        mov     rsi,[dialog_pid]
        mov     edi,5                  ; PROC_WAIT
        mov     eax,10
        syscall
        cmp     rax,PROCESS_PIPE_AGAIN
        je      .empty
        mov     qword [dialog_pid],0
.empty:
        xor     eax,eax
        ret

close_dialog_reader:
        xor     esi,esi
        xchg    rsi,[dialog_reader]
close_dialog_pipe:
        mov     edi,PROCESS_PIPE_CLOSE
        mov     eax,10
        syscall
        ret

if ~ defined FILE_DIALOG_XTREE
opendial_program db '/SYS/File Managers/OPENDIAL',0
end if
folder_prefix db '@dirp:'
picker_prefix db '@pipe:'
save_prefix db '@save:'
if defined FILE_DIALOG_XTREE
picker_program db '/PROGRAMS/SYSXTREE.BIN',0
else
picker_program db '/PROGRAMS/FILES.BIN',0
end if
