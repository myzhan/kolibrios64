; TinyPad tp-key.asm passes three actions to start_fasm. For C documents
; use KTCC's console driver and the same save/default-tab workflow.
; R8 = path length including the final .c, excluding NUL.
launch_c:
        cmp     r8d, PATH_CAPACITY - 11 ; --exec "<path>.bin"
        ja      .bad_path
        lea     rsi, [filename]
        cmp     byte [rsi], '-'
        je      .bad_path
        cmp     byte [rsi], '@'
        je      .bad_path
        mov     ecx, r8d
        mov     rdi, rsi
        mov     al, '"'
        repne   scasb
        je      .bad_path
        ; KTCC replaces the final extension by .bin, and with -g also
        ; writes .dbg. Keep a quoted launch path separate from argv.
        lea     rdi, [c_program]
        mov     rax, '--exec "'
        stosq
        lea     ecx, [r8-2]
        rep     movsb
        mov     eax, '.bin'
        stosd
        mov     word [rdi], '"'
        lea     rdi, [build_args]
        mov     al, [build_mode]
        mov     [c_action], al
        cmp     al, 3
        jne     .source
        mov     eax, '-g "'
        stosd
        dec     rdi
.source:
        mov     al, '"'
        stosb
        lea     rsi, [filename]
        mov     ecx, r8d
        rep     movsb
        mov     word [rdi], '"'
        mov     edi, PROC_SPAWN_CONSOLE
        lea     rsi, [c_compiler]
        lea     rdx, [build_args]
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        jle     .failed
        mov     [c_pid], rax
        mov     [build_owner], rax
        mov     dword [c_used], 0
        mov     byte [c_line_done], 0
        mov     byte [c_severity], 0
        lea     rax, [c_running]
        jmp     .notice
.failed:
        lea     rax, [c_failed]
        jmp     .notice
.bad_path:
        lea     rax, [c_bad_path]
.notice:
        mov     [message], rax
        ret

; Poll from the UI event loop. Limit work per pass and keep draining
; even after the diagnostic buffer fills, so KTCC can always finish.
poll_c:
        mov     ebx, 8
.read:
        lea     rsi, [c_chunk]
        mov     edx, CONSOLE_CAPACITY
        mov     r10d, CONSOLE_NONBLOCK
        mov     edi, CONSOLE_READ
        mov     eax, SYS_CONSOLE
        syscall
        cmp     rax, CONSOLE_BUSY
        je      .pending
        test    rax, rax
        jle     .eof
        call    c_capture
        dec     ebx
        jnz     .read
.pending:
        clc
        ret
.eof:
        mov     rsi, [c_pid]
        mov     edi, PROC_WAIT
        mov     eax, SYS_PROCESS
        syscall
        cmp     rax, CONSOLE_BUSY
        je      .pending
        or      rdx, rax
        mov     r13, rdx
        xor     r14d, r14d
        xchg    r14, [c_pid]
        ; The source may have moved to a different slot, been edited,
        ; saved under another name or closed while the compiler ran.
        xor     r12d, r12d
.target:
        call    c_document
        cmp     [rbp + build_owner - document], r14
        je      .found
        inc     r12d
        cmp     r12d, [tab_count]
        jb      .target
        lea     r15, [c_changed]
        jmp     .notify
.found:
        mov     qword [rbp + build_owner - document], 0
        test    r13, r13
        jnz     .diagnose
        lea     r15, [c_built]
        cmp     byte [c_action], 1
        je      .notify
        lea     rdx, [c_program]
        lea     rsi, [c_terminal]
        lea     r15, [c_ran]
        cmp     byte [c_action], 2
        je      .spawn
        add     rdx, 7                  ; strip --exec but retain quotes
        lea     rsi, [c_debugger]
        lea     r15, [c_debugged]
.spawn:
        mov     edi, PROCESS_SPAWN_CHECKED
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        jg      .notify
        lea     r15, [c_launch_failed]
        jmp     .notify
.diagnose:
        call    c_diagnostic
.notify:
        ; finish_build also relays status to the tab that initiated a
        ; default build. Keep each notice inside its own tab snapshot.
        xor     r12d, r12d
.next:
        call    c_document
        lea     rax, [c_running]
        cmp     [rbp + message - document], rax
        jne     .advance
        lea     rdi, [rbp + build_note - document]
        lea     rax, [build_note]
        mov     [rbp + message - document], rax
        mov     rsi, r15
        mov     ecx, C_NOTE_LIMIT
.copy:
        lodsb
        cmp     al, 32
        jb      .end
        stosb
        loop    .copy
.end:
        mov     byte [rdi], 0
.advance:
        inc     r12d
        cmp     r12d, [tab_count]
        jb      .next
        stc
        ret

; R12D = tab index. The active document lives outside tab_documents.
c_document:
        lea     rbp, [document]
        cmp     r12d, [tab_active]
        je      .done
        mov     eax, r12d
        call    tab_address
        mov     rbp, rax
.done:
        ret

; Match libtcc.c error1's first error, even across console chunks and
; arbitrarily many warnings. Preserve the final non-empty line as a
; fallback if a different part of the driver reported the failure.
c_capture:
        mov     ecx, eax
        mov     edx, [c_used]
        lea     rsi, [c_chunk]
        lea     rdi, [c_log]
        mov     r8, ': error:'
        mov     r9, 'warning:'
.next:
        lodsb
        cmp     al, 13
        je      .eol
        cmp     al, 10
        je      .eol
        cmp     byte [c_line_done], 0
        je      .append
        cmp     byte [c_severity], 1
        je      .done
        mov     byte [c_severity], 0
        mov     byte [c_line_done], 0
        xor     edx, edx
.append:
        cmp     edx, C_LOG_LIMIT
        jae     .advance
        mov     [rdi+rdx], al
        inc     edx
        cmp     edx, 8
        jb      .advance
        cmp     byte [c_severity], 0
        jne     .advance
        cmp     [rdi+rdx-8], r8
        je      .error
        cmp     [rdi+rdx-8], r9
        jne     .advance
        mov     byte [c_severity], 2
        jmp     .advance
.error:
        mov     byte [c_severity], 1
        jmp     .advance
.eol:
        mov     byte [c_line_done], 1
.advance:
        dec     ecx
        jnz     .next
.done:
        mov     [c_used], edx
        mov     byte [rdi+rdx], 0
        ret

; A diagnostic from another file must never move this document's caret.
c_diagnostic:
        lea     r15, [c_no_error_text]
        cmp     dword [c_used], 0
        je      .done
        lea     r15, [c_log]
        cmp     byte [c_severity], 1
        jne     .done
        mov     rdi, r15
        lea     rsi, [rbp + filename - document]
.path:
        lodsb
        test    al, al
        jz      .number
        scasb
        je      .path
        ret
.number:
        cmp     byte [rdi], ':'
        jne     .done
        xor     eax, eax
.digit:
        inc     rdi
        movzx   ecx, byte [rdi]
        sub     ecx, '0'
        cmp     ecx, 9
        ja      .check
        imul    eax, eax, 10
        add     eax, ecx
        cmp     eax, FILE_CAPACITY+1
        jbe     .digit
        ret
.check:
        mov     rdx, ': error:'
        cmp     [rdi], rdx
        jne     .done
        mov     [rbp + build_line - document], eax
.done:
        ret

; Called after index_rows. Defer a jump in an inactive build target
; until it becomes visible. Use current normalized offsets, never bytes
; from the on-disk CRLF or tab-compressed representation.
c_show_line:
        cmp     byte [prompt], 0
        jne     .done
        xor     eax, eax
        xchg    eax, [build_line]
        dec     eax
        cmp     eax, [row_count]
        jae     .done
        mov     [cursor_row], eax
        lea     rdx, [rows]
        mov     eax, [rdx+rax*4]
        mov     [cursor], eax
        mov     [selection], eax
        mov     byte [reveal], 1
.done:
        ret

c_compiler      db '/PROGRAMS/TCC.BIN',0
c_terminal      db '/PROGRAMS/TERM.BIN',0
c_debugger      db '/PROGRAMS/KOLDBG.BIN',0
c_running       db 'KTCC compiling...',0
c_failed        db 'Cannot start KTCC.',0
c_bad_path      db 'KTCC needs a shorter source path without quotes or option prefixes.',0
c_built         db 'KTCC build successful.',0
c_changed       db 'Build target changed or closed. Rebuild before running.',0
c_ran           db 'KTCC build successful. Terminal started.',0
c_debugged      db 'KTCC build successful. KolDbg started.',0
c_launch_failed db 'KTCC build successful. Cannot open Terminal or KolDbg.',0
c_no_error_text db 'KTCC build failed without a diagnostic.',0
