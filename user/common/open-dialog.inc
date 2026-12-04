; Files returns the selected UTF-8 path in a message. The caller reserves
; dialog_pid (qword), dialog_arg (32 bytes) and dialog_path (128 bytes).
; Open/close through the regular process scheduler, including title-bar close.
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
picker_program db '/PROGRAMS/FILES.BIN',0
