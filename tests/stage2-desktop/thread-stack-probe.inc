; Use twice the built-in stack depth, and preseed data at initial RSP.
check_custom_stack:
        mov     r14b,'J'
        mov     edi,PROCESS_BLOCK_ALLOC
        mov     esi,65536
        call    process
        test    rax,rax
        jle     failure
        mov     rbx,rax
        mov     edi,PROCESS_BLOCK_DECOMMIT
        mov     rsi,rbx
        mov     edx,4096
        mov     r10d,4096
        call    process
        test    rax,rax
        jnz     failure
        mov     r10,rbx
        xor     r8d,r8d
        call    .create
        cmp     rax,-1
        jne     failure
        cmp     qword [rbx+4096],0
        jne     failure
        mov     qword [rbx+65528],'seed'
        mov     r10,rbx
        lea     r8,[rbx+65535]
        call    .create
        cmp     rax,-1
        jne     failure
        lea     r8,[rbx+4088]
        call    .create
        cmp     rax,-1
        jne     failure
        lea     r8,[rbx+65544]
        call    .create
        cmp     rax,-1
        jne     failure
        mov     edi,PROCESS_IPC_REGISTER
        lea     rsi,[rbx+4096]
        mov     edx,4096
        call    process
        test    rax,rax
        jnz     failure
        lea     r8,[rbx+65528]
        call    .create
        cmp     rax,-12
        jne     failure
        mov     edi,PROCESS_IPC_REGISTER
        xor     esi,esi
        xor     edx,edx
        call    process
        test    rax,rax
        jnz     failure
        call    .create
        test    rax,rax
        jle     failure
        bt      rax,PROCESS_THREAD_TAG
        jnc     failure
        cmp     rdx,1
        jne     failure
        mov     r15,rax
        call    .create
        cmp     rax,-12
        jne     failure
        mov     edi,PROCESS_BLOCK_FREE
        mov     rsi,rbx
        call    process
        cmp     rax,-12
        jne     failure
        mov     edi,PROCESS_BLOCK_DECOMMIT
        xor     edx,edx
        mov     r10d,4096
        call    process
        cmp     rax,-12
        jne     failure
        mov     edi,PROCESS_BLOCK_RESIZE
        mov     edx,4096
        call    process
        cmp     rax,-12
        jne     failure
        mov     edi,PROCESS_IPC_REGISTER
        lea     rsi,[rbx+8192]
        call    process
        cmp     rax,-12
        jne     failure
.wait:
        xor     esi,esi
        call    terminate_snapshot
        test    rax,rax
        jnz     failure
        cmp     rdx,r15
        jne     failure
        cmp     dword [system_snapshot+THREAD_INFO_STATE],THREAD_STATE_FUTEX
        je      .blocked
        call    terminate_pause
        jmp     .wait
.blocked:
        cmp     qword [rbx+32760],'deep'
        jne     failure
        call    terminate_target
        mov     r10,rbx
        xor     r8d,r8d
        call    .create
        test    rax,rax
        jle     failure
        mov     r15,rax
.join:
        call    terminate_pause
        mov     edi,PROCESS_THREAD_OWNER
        mov     rsi,r15
        call    process
        test    rax,rax
        jg      .join
        cmp     rax,-3
        jne     failure
        cmp     qword [rbx+65528],'exit'
        jne     failure
        mov     edi,PROCESS_BLOCK_FREE
        mov     rsi,rbx
        call    process
        test    rax,rax
        jnz     failure
        mov     r10,rbx
        xor     r8d,r8d
        call    .create
        cmp     rax,-3
        jne     failure
        ret
.create:
        mov     edi,PROCESS_THREAD_CREATE_IDENTIFIED
        lea     rsi,[.worker]
        mov     rdx,rbx
        jmp     process
.worker:
        cmp     edx,1
        jne     child_error
        lea     rax,[rdi+65536]
        cmp     rsp,rax
        je      .voluntary
        sub     rax,8
        cmp     rsp,rax
        jne     child_error
        cmp     qword [rsp],'seed'
        jne     child_error
        sub     rsp,32768
        mov     qword [rsp],'deep'
        mov     edi,PROCESS_FUTEX_WAIT
        lea     rsi,[futex_word]
        xor     edx,edx
        mov     r10,PROCESS_FUTEX_FOREVER
        call    process
        jmp     child_error
.voluntary:
        mov     qword [rsp-8],'exit'
        mov     edi,PROCESS_THREAD_EXIT
        mov     eax,10
        syscall
        ud2
