; The head requires one index leaf. The other two 2 MiB spans are
; represented by prefix lengths until faults split those prefixes.
        mov     esi,6*1024*1024
        process_op PROCESS_BLOCK_RESERVE
        mov     r12,rax
        expect_pages 1,25
        mov     qword [r12+2*1024*1024],42
        mov     qword [r12+6*1024*1024-8],64
        expect_pages 5,26

        ; Return the middle leaf to an implicit prefix, leaving the
        ; last leaf and its contents live. A refault must see zeros.
        mov     rsi,r12
        mov     edx,2*1024*1024
        mov     r10d,4096
        process_op PROCESS_BLOCK_DECOMMIT
        expect_pages 3,27
        cmp     qword [r12+6*1024*1024-8],64
        jne     finish
        cmp     qword [r12+2*1024*1024],0
        jne     finish
        expect_pages 5,28
        mov     rsi,r12
        process_op PROCESS_BLOCK_FREE
        expect_pages 0,29
