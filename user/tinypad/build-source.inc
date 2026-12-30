; The native FASM frontend reads the saved path and chooses the .BIN name.
; Ctrl+F9 leaves diagnostics open. F9 also runs a successful native output.
launch_build:
        ; Dispatch on the saved target name, including a deferred Save As.
        lea     rsi, [filename]
        xor     r8d, r8d
.length:
        cmp     byte [rsi+r8], 0
        je      .extension
        inc     r8d
        jmp     .length
.extension:
        cmp     r8d, 2
        jb      .assembler
        mov     ax, [rsi+r8-2]
        or      ah, 32
        cmp     ax, '.c'
        je      launch_c
.assembler:
        mov     rsi, [assembler_pid]
        test    rsi, rsi
        jz      .prepare
        mov     edi, PROC_WAIT
        mov     eax, SYS_PROCESS
        syscall
        cmp     rax, -12
        je      .busy
        mov     qword [assembler_pid], 0
.prepare:
        lea     rdi, [build_args]
        lea     rsi, [build_prefix]
        mov     ecx, build_prefix.end - build_prefix
        cmp     byte [build_mode], 3
        jne     .run
        lea     rsi, [debug_prefix]
        mov     ecx, debug_prefix.end - debug_prefix
        jmp     .prefix
.run:
        cmp     byte [build_mode], 2
        jne     .prefix
        lea     rsi, [run_prefix]
        mov     ecx, run_prefix.end - run_prefix
.prefix:
        rep     movsb
        lea     rsi, [filename]
        call    copy_path
        mov     edi, PROCESS_SPAWN_CHECKED
        lea     rsi, [assembler_path]
        lea     rdx, [build_args]
        mov     eax, SYS_PROCESS
        syscall
        test    rax, rax
        jle     .failed
        mov     [assembler_pid], rax
        lea     rax, [build_started]
        jmp     .notice
.busy:
        lea     rax, [build_busy]
        jmp     .notice
.failed:
        lea     rax, [build_failed]
.notice:
        mov     [message], rax
        ret

build_prefix db '--build '
.end:
debug_prefix db '--debug '
.end:
run_prefix db '--run '
.end:
assembler_path db '/PROGRAMS/FASM.BIN',0
build_started db 'Source sent to Flat Assembler.',0
build_busy db 'Close the previous Flat Assembler window before building again.',0
build_failed db 'Cannot start Flat Assembler.',0

; Return after launch, cancelled Save As, write error or window close.
; Only propagate new status text, never the source document's selection.
finish_build:
        mov     byte [build_mode], 0
        xor     eax, eax
        xchg    eax, [build_origin]
        sub     eax, 1
        jc      .done
        push    qword [message]
        call    tab_switch
        pop     rax
        test    rax, rax
        jz      .done
        mov     [message], rax
.done:
        ret

default_set db 'Default build tab. Shift+F9 again to clear.',0
default_clear db 'Build the active tab.',0
