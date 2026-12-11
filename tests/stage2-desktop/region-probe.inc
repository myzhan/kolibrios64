REGION_TEST_BYTES = 2 * PROCESS_SHARED_PAGE_BYTES + 13
REGION_TEST_RW = PROCESS_REGION_CREATE or PROCESS_REGION_WRITE

check_sized_region:
        mov     r14b, 'R'
        xor     edx, edx
        xor     r10d, r10d
        call    open_sized_region
        cmp     rax, -3
        jne     failure
        mov     edx, REGION_TEST_RW
        mov     r10d, PROCESS_REGION_MAX_BYTES + 1
        call    open_sized_region
        cmp     rax, -1
        jne     failure
        mov     edx, PROCESS_REGION_CREATE
        mov     r10d, REGION_TEST_BYTES
        call    open_sized_region
        cmp     rax, -1
        jne     failure
        mov     edx, REGION_TEST_RW
        mov     r10d, REGION_TEST_BYTES
        call    open_sized_region
        test    rax, rax
        js      failure
        cmp     rdx, REGION_TEST_BYTES
        jne     failure
        mov     r13, rax
        cmp     dword [r13], 0
        jne     failure
        cmp     dword [r13 + REGION_TEST_BYTES - 4], 0
        jne     failure
        mov     dword [r13], 'HEAD'
        mov     dword [r13 + REGION_TEST_BYTES - 4], 'TAIL'
        xor     edx, edx
        mov     r10d, REGION_TEST_BYTES - 1
        call    open_sized_region
        cmp     rax, -1
        jne     failure
        xor     edx, edx
        xor     r10d, r10d
        call    open_sized_region
        cmp     rax, r13
        jne     failure
        cmp     rdx, REGION_TEST_BYTES
        jne     failure
        lea     rdx, [region_read_arg]
        call    spawn_probe
        mov     rbx, rax
        call    send_child
        call    receive_message

        lea     rsi, [r13 + PROCESS_SHARED_PAGE_BYTES]
        mov     edi, PROCESS_REGION_CLOSE
        call    process
        cmp     rax, -1
        jne     failure
        mov     rsi, r13
        call    close_sized_region
        test    eax, eax
        jnz     failure
        mov     rsi, r13
        call    close_sized_region
        cmp     rax, -3
        jne     failure
        mov     edx, REGION_TEST_RW
        mov     r10d, REGION_TEST_BYTES
        call    open_sized_region
        cmp     rax, -4
        jne     failure
        call    send_child
        call    wait_child
        cmp     rdx, -9
        jne     failure

        mov     edx, REGION_TEST_RW
        mov     r10d, REGION_TEST_BYTES
        call    open_sized_region
        cmp     rax, r13
        jne     failure
        cmp     dword [r13], 0
        jne     failure
        cmp     dword [r13 + REGION_TEST_BYTES - 4], 0
        jne     failure
        mov     rsi, r13
        call    close_sized_region
        test    eax, eax
        jnz     failure

        lea     rdx, [region_nx_arg]
        call    spawn_probe
        mov     rbx, rax
        call    wait_child
        cmp     rdx, -9
        jne     failure
        xor     edx, edx
        xor     r10d, r10d
        call    open_sized_region
        cmp     rax, -3
        jne     failure
        ret

sized_region_reader:
        mov     edx, PROCESS_REGION_WRITE
        xor     r10d, r10d
        call    open_sized_region
        cmp     rax, -5
        jne     child_error
        xor     edx, edx
        xor     r10d, r10d
        call    open_sized_region
        test    rax, rax
        js      child_error
        cmp     rdx, REGION_TEST_BYTES
        jne     child_error
        mov     r13, rax
        call    receive_message
        mov     rbx, rdx
        call    send_child
        call    receive_message
        cmp     dword [r13], 'HEAD'
        jne     child_error
        cmp     dword [r13 + REGION_TEST_BYTES - 4], 'TAIL'
        jne     child_error
        mov     dword [r13 + REGION_TEST_BYTES - 4], 'WRIT' ; must fault
        jmp     child_error

sized_region_nx_fault:
        mov     edx, REGION_TEST_RW
        mov     r10d, REGION_TEST_BYTES
        call    open_sized_region
        test    rax, rax
        js      child_error
        mov     byte [rax + REGION_TEST_BYTES - 1], 0xc3
        add     rax, REGION_TEST_BYTES - 1
        call    rax                     ; data, including the last page, is NX
        jmp     child_error

open_sized_region:
        mov     edi, PROCESS_REGION_OPEN
        mov     rsi, 'K64large'
        jmp     process
close_sized_region:
        mov     edi, PROCESS_REGION_CLOSE
        jmp     process

region_read_arg db 'R', 0
region_nx_arg   db 'N', 0
