include 'pipe-wait-probe.inc'

check_pipe:
        mov     r14b, 'P'
        call    check_pipe_many
        call    check_pipe_queue
        mov     edi, PROCESS_PIPE_CREATE
        call    process
        test    rax, rax
        jle     failure
        mov     r12, rax
        mov     r13, rdx
        cmp     r12, 3                     ; 0, 1 and 2 belong to stdio
        jl      failure
        mov     edi, PROCESS_PIPE_MODE
        mov     rsi, r12
        call    process
        cmp     rax, 1
        jne     failure
        mov     edi, PROCESS_PIPE_MODE
        mov     rsi, r13
        call    process
        cmp     rax, 2
        jne     failure
        mov     edi, EVENT_PIPE_READ
        xor     esi, esi
        mov     rdx, r13                   ; the write end cannot be watched for reads
        mov     eax, SYS_WAIT_EVENT
        syscall
        cmp     rax, -1
        jne     failure
        mov     edi, EVENT_PIPE_READ
        xor     esi, esi
        mov     rdx, r12
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    rax, rax                   ; empty pipe with a live writer
        jnz     failure
        mov     edi, PROCESS_PIPE_READ
        mov     rsi, r12
        lea     rdx, [pipe_probe_buffer]
        mov     r10d, 4
        mov     r8d, PROCESS_PIPE_NONBLOCK
        call    process
        cmp     rax, PROCESS_PIPE_AGAIN
        jne     failure
        mov     edi, PROCESS_PIPE_WRITE
        mov     rsi, r13
        lea     rdx, [message]
        mov     r10d, 4
        xor     r8d, r8d
        call    process
        cmp     rax, 4
        jne     failure
        mov     edi, PROCESS_PIPE_READ
        mov     rsi, r12
        lea     rdx, [message]      ; read-only code is an invalid destination
        mov     r10d, 4
        xor     r8d, r8d
        call    process
        cmp     rax, -11
        jne     failure
        mov     r10d, 4
        call    read_pipe_probe
        cmp     rax, 4
        jne     failure
        cmp     dword [pipe_probe_buffer], 'DATA'
        jne     failure

        lea     rdx, [pipe_child_arg]
        call    spawn_probe
        mov     rbx, rax
        mov     edi, PROCESS_PIPE_TRANSFER
        mov     rsi, r13
        mov     rdx, rbx
        call    process
        test    rax, rax
        jnz     failure
        mov     edi, PROCESS_PIPE_MODE     ; ownership moved to the child
        mov     rsi, r13
        call    process
        cmp     rax, -3
        jne     failure
        mov     edi, PROCESS_PIPE_CLOSE
        mov     rsi, r13
        call    process
        cmp     rax, -3
        jne     failure
        mov     edi, EVENT_PIPE_READ or EVENT_CHILD_EXIT
        xor     esi, esi
        mov     rdx, r12
        mov     r10, rbx
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    rax, rax                   ; neither a message to the child nor a write yet
        jnz     failure
        mov     qword [result], r13
        mov     edi, 6
        mov     rsi, rbx
        lea     rdx, [result]
        mov     r10d, 8
        call    process
        test    rax, rax
        jnz     failure

        mov     edi, EVENT_PIPE_READ
        mov     esi, 250
        mov     rdx, r12
        mov     eax, SYS_WAIT_EVENT
        syscall
        cmp     rax, EVENT_PIPE_READ
        jne     failure

        mov     r10d, PROCESS_PIPE_BYTES - 16
        call    read_pipe_probe
        cmp     rax, PROCESS_PIPE_BYTES - 16
        jne     failure
        lea     rdi, [pipe_probe_buffer]
        mov     ecx, PROCESS_PIPE_BYTES - 16
        mov     al, 'X'
        repe    scasb
        jne     failure
        mov     r10d, 8
        call    read_pipe_probe
        cmp     rax, 8
        jne     failure
        mov     rax, 'XXXXXXXX'
        cmp     qword [pipe_probe_buffer], rax
        jne     failure
        mov     r10d, 32
        call    read_pipe_probe
        cmp     rax, 32
        jne     failure
        lea     rsi, [pipe_tail_data]
        lea     rdi, [pipe_probe_buffer]
        mov     ecx, 32
        repe    cmpsb
        jne     failure
        mov     edi, EVENT_CHILD_EXIT
        mov     esi, 250
        mov     r10, rbx
        mov     eax, SYS_WAIT_EVENT
        syscall
        cmp     rax, EVENT_CHILD_EXIT
        jne     failure
        mov     edi, EVENT_PIPE_READ or EVENT_CHILD_EXIT
        xor     esi, esi
        mov     rdx, r12
        mov     r10, rbx
        mov     eax, SYS_WAIT_EVENT
        syscall
        cmp     rax, EVENT_PIPE_READ or EVENT_CHILD_EXIT ; EOF and exit remain observable
        jne     failure
        mov     r10d, 1
        call    read_pipe_probe
        test    rax, rax
        jnz     failure
        call    wait_child
        cmp     rdx, 42
        jne     failure
        mov     edi, EVENT_CHILD_EXIT
        xor     esi, esi
        mov     r10, rbx
        mov     eax, SYS_WAIT_EVENT
        syscall
        cmp     rax, -3                    ; the exit record was reaped
        jne     failure
        mov     edi, PROCESS_PIPE_CLOSE
        mov     rsi, r12
        call    process
        test    rax, rax
        jnz     failure

        mov     edi, PROCESS_PIPE_CREATE
        call    process
        cmp     rax, r12
        jle     failure
        mov     r12, rax
        mov     r13, rdx
        mov     edi, PROCESS_PIPE_CLOSE
        mov     rsi, r12
        call    process
        test    rax, rax
        jnz     failure
        mov     edi, PROCESS_PIPE_WRITE
        mov     rsi, r13
        lea     rdx, [message]
        mov     r10d, 4
        xor     r8d, r8d
        call    process
        cmp     rax, PROCESS_PIPE_BROKEN
        jne     failure
        mov     edi, PROCESS_PIPE_CLOSE
        mov     rsi, r13
        call    process
        test    rax, rax
        jnz     failure
        ret

; Keep colliding handles alive together, including a duplex endpoint.
; Close the middle of a chain before walking it from oldest to newest.
check_pipe_many:
        lea     r13, [pipe_probe_buffer]
        xor     ebx, ebx
.create:
        mov     edi, PROCESS_PIPE_CREATE
        cmp     ebx, 64
        jne     .open
        mov     edi, PROCESS_SOCKET_PAIR
.open:
        call    process
        test    rax, rax
        jle     failure
        mov     [r13 + rbx*8], rax
        inc     rax
        cmp     rdx, rax
        jne     failure
        mov     rsi, rdx
        cmp     ebx, 64
        jne     .write
        mov     edi, PROCESS_PIPE_MODE
        call    process
        cmp     rax, 3
        jne     failure
        mov     rsi, [r13 + rbx*8]
        mov     edi, PROCESS_PIPE_MODE
        call    process
        cmp     rax, 3
        jne     failure
        mov     rsi, [r13 + rbx*8]
        inc     rsi
.write:
        mov     edi, PROCESS_PIPE_WRITE
        lea     rdx, [r13 + rbx*8]
        mov     r10d, 8
        mov     r8d, PROCESS_PIPE_NONBLOCK
        call    process
        cmp     rax, 8
        jne     failure
        mov     edi, PROCESS_PIPE_CLOSE
        mov     rsi, [r13 + rbx*8]
        inc     rsi
        call    process
        test    rax, rax
        jnz     failure
        inc     ebx
        cmp     ebx, 193
        jb      .create
        mov     ebx, 64
        call    .drain
        xor     ebx, ebx
.next:
        cmp     ebx, 64
        je      .skip
        call    .drain
.skip:
        inc     ebx
        cmp     ebx, 193
        jb      .next
        ret
.drain:
        mov     r12, [r13 + rbx*8]
        call    .read
        cmp     rax, 8
        jne     failure
        cmp     [r13 + 2048], r12
        jne     failure
        call    .read
        test    rax, rax
        jnz     failure
        mov     edi, PROCESS_PIPE_CLOSE
        mov     rsi, r12
        call    process
        test    rax, rax
        jnz     failure
        call    .read
        cmp     rax, -3
        jne     failure
        ret
.read:
        mov     edi, PROCESS_PIPE_READ
        mov     rsi, r12
        lea     rdx, [r13 + 2048]
        mov     r10d, 8
        mov     r8d, PROCESS_PIPE_NONBLOCK
        jmp     process

read_pipe_probe:
        mov     edi, PROCESS_PIPE_READ
        mov     rsi, r12
        lea     rdx, [pipe_probe_buffer]
        xor     r8d, r8d
        jmp     process

pipe_child:
        mov     edi, EVENT_MESSAGE
        mov     esi, 250
        mov     eax, SYS_WAIT_EVENT
        syscall
        cmp     rax, EVENT_MESSAGE
        jne     child_error
        mov     edi, 7
        lea     rsi, [result]
        mov     edx, 8
        call    process
        cmp     rax, 8
        jne     child_error
        lea     rdi, [pipe_probe_buffer]
        mov     ecx, PROCESS_PIPE_BYTES - 8
        mov     al, 'X'
        rep     stosb
        mov     edi, PROCESS_PIPE_WRITE
        mov     rsi, qword [result]
        lea     rdx, [pipe_probe_buffer]
        mov     r10d, PROCESS_PIPE_BYTES - 8
        xor     r8d, r8d
        call    process
        cmp     rax, PROCESS_PIPE_BYTES - 8
        jne     child_error

        mov     edi, PROCESS_PIPE_WRITE
        mov     rsi, qword [result]
        lea     rdx, [pipe_tail_data]
        mov     r10d, 32
        mov     r8d, PROCESS_PIPE_NONBLOCK
        ; The parent may already have consumed data after a timer tick.
        call    process
        cmp     rax, 32
        je      .done
        cmp     rax, PROCESS_PIPE_AGAIN
        jne     child_error
        mov     edi, PROCESS_PIPE_WRITE
        mov     rsi, qword [result]
        lea     rdx, [pipe_tail_data]
        mov     r10d, 32
        xor     r8d, r8d
        call    process
        cmp     rax, 32
        jne     child_error
.done:
        mov     edi, 42            ; process exit closes the transferred handle
        jmp     exit

pipe_child_arg db 'i', 0
pipe_tail_data db 'abcdefghijklmnopqrstuvwxyzABCDEF'
