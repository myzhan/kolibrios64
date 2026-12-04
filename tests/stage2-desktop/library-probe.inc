check_library:
        mov     r14b, 'L'
        mov     edi, PROCESS_LIBRARY_OPEN
        lea     rsi, [invalid_image]
        call    process
        cmp     rax, -1
        jne     failure
        call    open_sample_library
        mov     r12, rax
        mov     edi, PROCESS_LIBRARY_RESOLVE
        mov     rsi, r12
        xor     edx, edx
        call    process
        test    rax, rax
        jle     failure
        mov     edi, 5
        call    rax
        cmp     eax, 42
        jne     failure
        mov     edi, PROCESS_LIBRARY_RESOLVE
        mov     rsi, r12
        mov     edx, 1
        call    process
        test    rax, rax
        jle     failure
        call    rax
        cmp     eax, 0x64001234
        jne     failure
        mov     edi, PROCESS_LIBRARY_RESOLVE
        mov     rsi, r12
        mov     edx, 2
        call    process
        cmp     rax, -1
        jne     failure
        mov     edi, PROCESS_LIBRARY_CLOSE
        mov     rsi, r12
        call    process
        test    rax, rax
        jnz     failure
        call    open_sample_library
        mov     r13, rax
        cmp     r13, r12
        je      failure
        mov     edi, PROCESS_LIBRARY_RESOLVE
        mov     rsi, r12
        xor     edx, edx
        call    process
        cmp     rax, -3
        jne     failure
        ; Leave the second mapping installed so exit exercises cleanup.
        ret

open_sample_library:
        mov     edi, PROCESS_LIBRARY_OPEN
        lea     rsi, [sample_library]
        call    process
        test    rax, rax
        jle     failure
        ret

sample_library db '/PROGRAMS/SAMPLE.K64', 0
