; Match the original transport format: nine rows of digits/# with CRLF.
; Parse into scratch first, preserving the open game on a failed read.
load_game:
        lea     rsi, [file_data]
        mov     edx, 99
        call    load_bounded
        cmp     rax, 81
        jl      .fail
        lea     rsi, [file_data]
        lea     rdx, [rsi+rax]
        lea     rdi, [work_board]
        mov     ebp, 9
.row:
        mov     ecx, 9
.cell:
        cmp     rsi, rdx
        jae     .fail
        lodsb
        cmp     al, '#'
        je      .empty
        sub     al, '0'
        cmp     al, 9
        ja      .fail
        jmp     .put
.empty:
        xor     eax, eax
.put:
        stosb
        loop    .cell
        cmp     rsi, rdx
        jae     .next
        cmp     byte [rsi], 13
        jne     .lf
        inc     rsi
        cmp     rsi, rdx
        jae     .fail
        cmp     byte [rsi], 10
        jne     .fail
.lf:
        cmp     byte [rsi], 10
        jne     .next
        inc     rsi
.next:
        dec     ebp
        jnz     .row
        cmp     rsi, rdx
        jne     .fail
        lea     rsi, [work_board]
        lea     rdi, [board]
        mov     ecx, 81
        rep movsb
        lea     rdi, [solution]
        mov     ecx, 81
        xor     eax, eax
        rep stosb
        call    reset_time
        mov     eax, 1
        ret
.fail:
        xor     eax, eax
        ret

save_game:
        lea     rsi, [board]
        cmp     byte [dialog_mode], 'a'
        jne     .encode
        lea     rsi, [solution]
.encode:
        lea     rdi, [file_data]
        mov     ebp, 9
.row:
        mov     ecx, 9
.digit:
        lodsb
        test    al, al
        jnz     .number
        mov     al, '#'
        jmp     .write
.number:
        cmp     al, 9
        jbe     .ascii
        sub     al, 10
.ascii:
        add     al, '0'
.write:
        stosb
        loop    .digit
        mov     ax, 0x0a0d
        stosw
        dec     ebp
        jnz     .row
        lea     rsi, [reply_path]
        lea     rdx, [file_data]
        mov     r10d, 99
        xor     edi, edi
        mov     eax, SYS_MUTATE
        syscall
        test    rax, rax
        sete    al
        movzx   eax, al
        ret

spawn_dialog:
        movzx   eax, al
        mov     [dialog_mode], eax
        mov     byte [dialog_arg], '@'
        mov     [dialog_arg+1], al
        mov     edi, PROC_SELF
        mov     eax, SYS_PROCESS
        syscall
        lea     rdi, [dialog_arg+2]
        call    format_decimal
        mov     edi, PROC_SPAWN
        lea     rsi, [self_path]
        lea     rdx, [dialog_arg]
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        js      .failed
        mov     [child_pid], rax
        mov     byte [pending_ack], 0
        ret
.failed:
        lea     rax, [file_error]
        mov     [message], rax
        ret

service_dialog:
        cmp     byte [pending_ack], 0
        jne     .ack
        lea     rsi, [reply_path]
        mov     edx, 128
        mov     edi, PROC_RECEIVE
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        jle     .reap
        cmp     rdx, [child_pid]
        jne     .reap
        mov     ecx, eax
        lea     rdi, [reply_path]
        xor     eax, eax
        repne scasb
        jne     .result
        lea     rdi, [reply_path]
        cmp     byte [dialog_mode], 'l'
        jne     .save
        call    load_game
        jmp     .result
.save:
        call    save_game
.result:
        mov     [file_reply], al
        mov     byte [pending_ack], 1
        test    eax, eax
        jnz     .ack
        lea     rax, [file_error]
        mov     [message], rax
.ack:
        mov     edi, PROC_SEND
        mov     rsi, [child_pid]
        lea     rdx, [file_reply]
        mov     r10d, 1
        mov     eax, SYS_PROCESS
        syscall
        cmp     rax, -12
        je      .reap
        mov     byte [pending_ack], 0
        mov     eax, 1
        ret
.reap:
        mov     edi, PROC_WAIT
        mov     rsi, [child_pid]
        mov     eax, SYS_PROCESS
        syscall
        cmp     rax, -12                 ; a live child
        je      .idle
        mov     qword [child_pid], 0
        mov     byte [pending_ack], 0
.idle:
        xor     eax, eax
        ret

dialog:
        movzx   eax, byte [rdi+1]
        cmp     al, 'l'
        je      .mode
        cmp     al, 's'
        je      .mode
        cmp     al, 'a'
        jne     quit
.mode:
        mov     [dialog_mode], eax
        lea     rsi, [rdi+2]
        xor     edx, edx
.pid:
        lodsb
        test    al, al
        jz      .parent
        sub     al, '0'
        cmp     al, 9
        ja      quit
        cmp     rdx, 0x10000000
        ja      quit
        imul    rdx, 10
        movzx   eax, al
        add     rdx, rax
        jmp     .pid
.parent:
        test    rdx, rdx
        jz      quit
        mov     [parent_pid], rdx
        set_native_caption dialog_load
        cmp     byte [dialog_mode], 'l'
        je      .place
        set_native_caption dialog_save
        cmp     byte [dialog_mode], 'a'
        jne     .place
        set_native_caption dialog_solution
.place:
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (36 shl 16)
        mov     edx, 50 or (112 shl 16)
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jnz     quit
.draw:
        canvas_box 0,0,CLIENT_W,36,0xffffff
        canvas_box 2,2,238,16,0x888888
        canvas_box 3,3,236,14,0xffffff
        canvas_box 245,2,43,15,0xaaaaaa
        label6 252,5,0,enter_text
        lea     rsi, [path_text]
        mov     eax, [path_len]
        sub     eax, 36
        jbe     .visible
        add     rsi, rax
.visible:
        lea     r8, [frame+(5*CLIENT_W+7)*4]
        xor     ebx, ebx
        call    draw_text6
        mov     rsi, [message]
        test    rsi, rsi
        jz      .present
        lea     r8, [frame+(21*CLIENT_W+5)*4]
        call    draw_text6
.present:
        mov     edx, CLIENT_W
        mov     r8d, 36
        call    present_region
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        cmp     dword [await_reply], 0
        je      .event
        mov     esi, 5
.event:
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     [now_tick], rdx
        mov     ebx, eax
        cmp     dword [await_reply], 0
        je      .input
        mov     edi, PROC_RECEIVE
        lea     rsi, [reply_path]
        mov     edx, 128
        mov     eax, SYS_PROCESS
        syscall
        cmp     rax, 1
        jne     .timeout
        cmp     rdx, [parent_pid]
        jne     .timeout
        cmp     byte [reply_path], 1
        je      quit
        jmp     .error
.timeout:
        mov     rax, [now_tick]
        sub     rax, [last_tick]
        cmp     rax, 300
        jae     .error
.input:
        test    ebx, EVENT_KEY
        jz      .mouse
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     edx, 1
        je      quit
        cmp     dword [await_reply], 0
        jne     .wait
        cmp     edx, 28
        je      .submit
        mov     ecx, [path_len]
        lea     rdi, [path_text]
        cmp     edx, 14
        je      .backspace
        cmp     al, 32
        jb      .wait
        cmp     al, 126
        ja      .wait
        cmp     ecx, 126
        jae     .wait
        mov     [rdi+rcx], al
        inc     ecx
        jmp     .edited
.backspace:
        test    ecx, ecx
        jz      .wait
        dec     ecx
.edited:
        mov     byte [rdi+rcx], 0
        mov     [path_len], ecx
        mov     qword [message], 0
        jmp     .draw
.mouse:
        test    ebx, EVENT_POINTER
        jz      .wait
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ecx, ax
        sub     ecx, 245
        cmp     ecx, 43
        jae     .wait
        shr     eax, 16
        sub     eax, 2
        cmp     eax, 15
        jae     .wait
.submit:
        cmp     dword [path_len], 0
        je      .wait
        cmp     dword [await_reply], 0
        jne     .wait
        lea     rsi, [path_text]
        lea     rdi, [reply_path]
        cmp     byte [rsi], '/'
        je      .path
        cmp     word [rsi+1], ':/'
        je      .path
        mov     al, '/'
        stosb
.path:
        mov     ecx, [path_len]
        inc     ecx
        rep movsb
        lea     rdx, [reply_path]
        mov     r10, rdi
        sub     r10, rdx
        mov     rsi, [parent_pid]
        mov     edi, PROC_SEND
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        jnz     .error
        mov     eax, 1
        mov     [await_reply], eax
        mov     rax, [now_tick]
        mov     [last_tick], rax
        jmp     .wait
.error:
        mov     dword [await_reply], 0
        lea     rax, [file_error]
        mov     [message], rax
        jmp     .draw

self_path db '/PROGRAMS/SUDOKU.BIN',0
dialog_load db 'Load (L)'
.end:
dialog_save db 'Save (S)'
.end:
dialog_solution db 'Save solution (A)'
.end:
enter_text db 'Enter',0
