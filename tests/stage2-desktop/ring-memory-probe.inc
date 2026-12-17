; R12 = PID, R13 = baseline private KiB. Three pages deliberately avoid
; a power-of-two length. User loads and kernel copies both wrap at N.
RING_TEST_BYTES = 3 * 4096
check_ring_memory:
        mov     r14b,'B'
        mov     edi,PROCESS_RING_ALLOC
        xor     esi,esi
        call    process
        cmp     rax,-1
        jne     failure
        mov     esi,4097
        call    process
        cmp     rax,-1
        jne     failure
        mov     esi,PROCESS_RING_MAX_BYTES+4096
        call    process
        cmp     rax,-1
        jne     failure

        mov     esi,RING_TEST_BYTES
        call    process
        test    rax,rax
        js      failure
        mov     rbx,rax
        mov     dword [rbx+RING_TEST_BYTES-2],'wrap'
        cmp     word [rbx],'ap'
        jne     failure
        cmp     word [rbx+2*RING_TEST_BYTES-2],'wr'
        jne     failure
        mov     dword [rbx+RING_TEST_BYTES+4096],'page'
        cmp     dword [rbx+4096],'page'
        jne     failure

        mov     edi,PROCESS_THREAD_SELF
        call    process
        mov     rsi,rax
        mov     edi,PROCESS_THREAD_SEND
        lea     rdx,[rbx+RING_TEST_BYTES-2]
        mov     r10d,4
        call    process
        test    rax,rax
        jnz     failure
        mov     edi,PROCESS_THREAD_RECEIVE
        lea     rsi,[rbx+2*4096]
        mov     edx,4
        call    process
        cmp     rax,4
        jne     failure
        cmp     dword [rbx+RING_TEST_BYTES+2*4096],'wrap'
        jne     failure

        mov     edi,PROCESS_RING_ALLOC
        mov     esi,4096
        call    process
        test    rax,rax
        js      failure
        mov     r15,rax
        mov     byte [r15+4096],0x76
        call    own_private_kib
        sub     rax,r13
        cmp     rax,16                  ; four physical pages, eight views
        jne     failure

        mov     edi,PROCESS_RING_FREE
        lea     rsi,[rbx+RING_TEST_BYTES]
        call    process
        cmp     rax,-1
        jne     failure
        mov     rsi,rbx
        call    process
        test    rax,rax
        jnz     failure
        call    process
        cmp     rax,-3
        jne     failure
        cmp     byte [r15],0x76
        jne     failure
        mov     edi,PROCESS_FUTEX_WAKE
        xor     edx,edx
        call    process
        cmp     rax,-11
        jne     failure
        lea     rsi,[rbx+RING_TEST_BYTES]
        call    process
        cmp     rax,-11
        jne     failure
        mov     edi,PROCESS_RING_ALLOC
        mov     esi,4096
        call    process
        cmp     rax,rbx
        jne     failure
        cmp     qword [rbx+4096],0
        jne     failure
        mov     edi,PROCESS_RING_FREE
        mov     rsi,rbx
        call    process
        test    rax,rax
        jnz     failure
        mov     rsi,r15
        call    process
        test    rax,rax
        jnz     failure
        call    own_private_kib
        cmp     rax,r13
        jne     failure

        lea     rdx,[ring_nx_arg]
        call    spawn_probe
        mov     rbx,rax
        call    wait_child
        cmp     rdx,-9
        jne     failure
        ret

ring_nx_fault:
        mov     edi,PROCESS_RING_ALLOC
        mov     esi,4096
        call    process
        test    rax,rax
        js      child_error
        mov     byte [rax],0xc3
        add     rax,4096
        call    rax                     ; the alias is data-only as well
        jmp     child_error

ring_nx_arg db 'B',0
