; Queue starts eight bytes before a page boundary. The second record
; header straddles pages, and a remote process fills all remaining bytes.
IPC_FIRST = 4096-IPC_DATA-3
IPC_SECOND = IPC_MAX_BYTES-IPC_HEADER-2*IPC_DATA-IPC_FIRST

check_large_ipc:
        mov     r14b,'I'
        mov     edi,PROCESS_BLOCK_ALLOC
        mov     esi,8192
        call    process
        test    rax,rax
        jle     failure
        mov     r13,rax
        mov     esi,4096
        call    process
        lea     rcx,[r13+8192]
        cmp     rax,rcx
        jne     failure
        mov     esi,IPC_MAX_BYTES-8192
        call    process
        lea     rcx,[r13+12288]
        cmp     rax,rcx
        jne     failure
        mov     edi,PROCESS_IPC_REGISTER
        lea     rsi,[r13+4088]
        mov     edx,IPC_MAX_BYTES+1
        call    process
        cmp     rax,-1
        jne     failure
        dec     edx
        mov     edi,PROCESS_IPC_JOIN
        mov     r10d,IPC_JOIN_EXTERNAL+1
        call    process
        cmp     rax,-1
        jne     failure
        xor     r10d,r10d
        call    process
        test    rax,rax
        jnz     failure
        ; A failed replacement must preserve both the queue and discovery.
        mov     edi,PROCESS_IPC_REGISTER
        lea     rsi,[r13+8192]
        call    process
        cmp     rax,-11
        jne     failure
        mov     edi,PROCESS_THREAD_SELF
        call    process
        mov     rsi,rax
        lea     rdi,[r13+4096]
        mov     ecx,IPC_FIRST
        mov     al,0x64
        rep stosb
        ; Self-send from the destination itself requires staging first.
        lea     rdx,[r13+4096]
        mov     r10d,IPC_FIRST
        mov     edi,PROCESS_IPC_SEND
        call    process
        test    rax,rax
        jnz     failure
        cmp     [r13+4096+IPC_SENDER],rsi
        jne     failure
        cmp     qword [r13+4096+IPC_LENGTH],IPC_FIRST
        jne     failure
        lea     rdi,[r13+4096+IPC_DATA]
        mov     ecx,IPC_FIRST
        mov     al,0x64
        repe scasb
        jne     failure
        lea     rsi,[probe_path]
        lea     rdx,[large_ipc_arg]
        mov     edi,PROCESS_SPAWN_IDENTIFIED
        call    process
        test    rax,rax
        jle     failure
        mov     rbx,rax
        mov     r15,rdx
        call    send_child
        call    wait_child
        cmp     rdx,54
        jne     failure
        cmp     dword [r13+4088+IPC_USED],IPC_MAX_BYTES
        jne     failure
        cmp     dword [r13+4088+IPC_LOCK],0
        jne     failure
        lea     rdi,[r13+8192-3]
        cmp     [rdi+IPC_SENDER],r15
        jne     failure
        cmp     qword [rdi+IPC_LENGTH],IPC_SECOND
        jne     failure
        add     rdi,IPC_DATA
        mov     ecx,IPC_SECOND
        mov     al,0xb4
        repe scasb
        jne     failure
        cmp     qword [rdi],0
        jne     failure
        mov     edi,PROCESS_BLOCK_FREE
        lea     rsi,[r13+8192]
        call    process
        test    rax,rax
        jnz     failure
        mov     edi,PROCESS_THREAD_SELF
        call    process
        mov     rsi,rax
        call    ipc_send_test
        cmp     rax,-7
        jne     failure
        mov     edi,PROCESS_BLOCK_FREE
        mov     rsi,r13
        call    process
        test    rax,rax
        jnz     failure
        lea     rsi,[r13+12288]
        call    process
        test    rax,rax
        jnz     failure
        ; A fixed private data buffer can be used without a heap.
        mov     edi,PROCESS_IPC_REGISTER
        lea     rsi,[spawn_test_pages+8]
        mov     edx,4096
        call    process
        test    rax,rax
        jnz     failure
        xor     esi,esi
        xor     edx,edx
        call    process
        test    rax,rax
        jnz     failure
        ret

large_ipc_child:
        call    receive_message
        mov     rsi,rdx
        xor     edx,edx
        mov     edi,PROCESS_THREAD_LOOKUP
        call    process
        mov     r15,rax
        ; Normal discovery returns the parent TID without installing a
        ; queue. EXTERNAL is an independent launch for a same-image child.
        mov     edi,PROCESS_IPC_JOIN
        lea     rsi,[spawn_test_pages]
        mov     edx,4096
        xor     r10d,r10d
        call    process
        cmp     rax,r15
        jne     child_error
        mov     r10d,IPC_JOIN_EXTERNAL
        call    process
        test    rax,rax
        jnz     child_error
        cmp     dword [spawn_test_pages+IPC_USED],IPC_HEADER
        jne     child_error
        mov     rsi,r15
        lea     rdi,[payload]
        mov     ecx,IPC_SECOND
        mov     al,0xb4
        rep stosb
        lea     rdx,[payload]
        mov     r10d,IPC_SECOND
        mov     edi,PROCESS_IPC_SEND
        call    process
        test    rax,rax
        jnz     child_error
        call    ipc_send_test
        cmp     rax,-10
        jne     child_error
        mov     edi,54
        jmp     exit
large_ipc_arg db 'I',0
