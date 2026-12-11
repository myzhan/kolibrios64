; Reserve dialog_pid (qword), dialog_arg (32 bytes) and dialog_path (128 bytes).
; FILE_DIALOG_LONG callers also reserve dialog_reader (qword) and expand
; dialog_path to PROCESS_PIPE_BYTES. Files returns the full path in one write.
; Open/close through the regular process scheduler, including title-bar close.
if defined FILE_DIALOG_LONG
include 'pipe.inc'
open_folder_dialog:
        lea     rsi,[folder_prefix]
        jmp     start_file_dialog
open_file_dialog:
        lea     rsi,[picker_prefix]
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
        lea     rsi,[picker_program]
        lea     rdx,[dialog_arg]
        xor     edi,edi                ; PROC_SPAWN
        mov     eax,10
        syscall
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

folder_prefix db '@dirp:'
picker_prefix db '@pipe:'
else
open_folder_dialog:
        lea     rsi, [folder_prefix]
        jmp     start_file_dialog
open_file_dialog:
        lea     rsi, [picker_prefix]
start_file_dialog:
        cmp     qword [dialog_pid], 0
        jne     .active
        lea     rdi, [dialog_arg]
        mov     ecx, 6
        rep     movsb
        mov     eax, 10                 ; SYS_PROCESS, PROC_SELF
        mov     edi, 1
        syscall
        lea     rdi, [dialog_arg+6]
        call    format_decimal
        lea     rsi, [picker_program]
        lea     rdx, [dialog_arg]
        xor     edi, edi                ; PROC_SPAWN
        mov     eax, 10
        syscall
        test    rax, rax
        js      .done
        mov     [dialog_pid], rax
.active:
        xor     eax, eax
.done:
        ret

; EAX=1 chosen, 0 pending or cancelled. Poll before sleeping while a picker
; is open. Recheck the inbox after observing exit to cover send/exit ordering.
poll_file_dialog:
        cmp     qword [dialog_pid], 0
        je      .empty
        call    .receive
        test    eax, eax
        jnz     .chosen
        mov     edi, 5                  ; PROC_WAIT
        mov     rsi, [dialog_pid]
        mov     eax, 10
        syscall
        cmp     rax, -12
        je      .empty
        call    .receive
        mov     qword [dialog_pid], 0
        ret
.chosen:
        ; The child exits immediately after delivery; keep its PID to reap it.
        ret
.receive:
        mov     edi, 7                  ; PROC_RECEIVE
        lea     rsi, [dialog_path]
        mov     edx, 128
        mov     eax, 10
        syscall
        cmp     rax, 2
        jl      .empty
        cmp     rdx, [dialog_pid]
        jne     .empty
        lea     rdi, [dialog_path]
        cmp     byte [rdi+rax-1], 0
        jne     .empty
        cmp     byte [rdi], 0
        je      .empty
        mov     eax, 1
        ret
.empty:
        xor     eax, eax
        ret
folder_prefix db '@fold:'
picker_prefix db '@pick:'
end if
picker_program db '/PROGRAMS/FILES.BIN',0
