; Exercise TIDs across a blocked worker, immediate slot reuse, and a
; foreign CPU-bound worker. The primary thread owns process lifetime.
check_thread_terminate:
        mov     r14b,'Q'
        mov     edi,PROCESS_THREAD_SELF
        call    process
        mov     rsi,rax
        mov     edi,PROCESS_THREAD_TERMINATE
        call    process
        cmp     rax,-5
        jne     failure
        mov     edi,PROCESS_BLOCK_ALLOC
        mov     esi,4096
        call    process
        test    rax,rax
        jle     failure
        mov     rbx,rax
        mov     edi,2
        lea     rsi,[terminate_waiter]
        mov     rdx,rbx
        call    process
        cmp     rax,1
        jne     failure
.wait:
        xor     esi,esi
        call    terminate_snapshot
        test    rax,rax
        jnz     failure
        cmp     dword [system_snapshot+THREAD_INFO_STATE],THREAD_STATE_FUTEX
        je      .blocked
        call    terminate_pause
        jmp     .wait
.blocked:
        mov     r15,rdx
        ; An overlapping queue at a different, aligned VA is also busy.
        mov     edi,PROCESS_IPC_REGISTER
        lea     rsi,[rbx+8]
        mov     edx,32
        call    process
        cmp     rax,-12
        jne     failure
        call    terminate_target
        mov     edi,PROCESS_FUTEX_WAKE
        lea     rsi,[futex_word]
        mov     edx,1
        call    process
        test    rax,rax
        jnz     failure
        mov     edi,PROCESS_IPC_REGISTER
        mov     rsi,rbx
        mov     edx,4096
        call    process
        test    rax,rax
        jnz     failure
        mov     edi,PROCESS_BLOCK_FREE
        call    process
        test    rax,rax
        jnz     failure
        call    terminate_start_spin
        cmp     rax,1
        jne     failure
        mov     edi,PROCESS_THREAD_TERMINATE
        mov     rsi,r15
        call    process
        cmp     rax,-3
        jne     failure
        xor     esi,esi
        call    terminate_snapshot
        test    rax,rax
        jnz     failure
        mov     r15,rdx
        call    terminate_target

        lea     rdx,[terminate_argument]
        call    spawn_probe
        mov     rbx,rax
.foreign:
        call    terminate_pause
        mov     rsi,rbx
        call    terminate_snapshot
        cmp     rax,-3
        je      .foreign
        test    rax,rax
        jnz     failure
        cmp     qword [system_snapshot+THREAD_INFO_CYCLES],0
        je      .foreign
        mov     r15,rdx
        call    terminate_target
        mov     edi,PROCESS_THREAD_LOOKUP
        mov     rsi,rbx
        xor     edx,edx
        call    process
        test    rax,rax
        jle     failure
        mov     edi,PROCESS_THREAD_TERMINATE
        mov     rsi,rax
        call    process
        test    rax,rax
        jnz     failure
        jmp     wait_child

terminate_target:
        mov     edi,PROCESS_THREAD_TERMINATE
        mov     rsi,r15
        call    process
        test    rax,rax
        jnz     failure
        mov     edi,PROCESS_THREAD_OWNER
        call    process
        cmp     rax,-3
        jne     failure
        ret
terminate_pause:
        mov     edi,4
        mov     esi,1
        jmp     process
terminate_snapshot:
        mov     edi,SYSTEM_THREAD_INFO
        mov     edx,1
        lea     r10,[system_snapshot]
        jmp     system
terminate_waiter:
        mov     rsi,rdi
        mov     edi,PROCESS_IPC_REGISTER
        mov     edx,4096
        call    process
        test    rax,rax
        jnz     child_error
        mov     edi,PROCESS_FUTEX_WAIT
        lea     rsi,[futex_word]
        xor     edx,edx
        mov     r10,PROCESS_FUTEX_FOREVER
        call    process
        jmp     child_error
terminate_child:
        call    terminate_start_spin
        cmp     rax,1
        jne     child_error
        jmp     wait_for_message
terminate_start_spin:
        mov     edi,2
        lea     rsi,[terminate_spin]
        xor     edx,edx
        jmp     process
terminate_spin:
        pause
        jmp     terminate_spin
terminate_argument db 'Q',0
