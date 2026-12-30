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
        call    create_named_regions
        ; A numeric key may coexist with an unrelated string of the same
        ; spelling. Neither a collision nor a bad argument changes it.
        lea     rdx,[named_private]
        call    publish_region
        cmp     rax,-4
        jne     failure
        lea     rdx,[named_too_long]
        call    publish_region
        cmp     rax,-1
        jne     failure
        lea     rdx,[region_alias]
        call    publish_region
        test    rax,rax
        jnz     failure
        lea     rdx,[region_other]
        call    publish_region
        cmp     rax,-4
        jne     failure
        lea     rsi,[region_alias]
        mov     edx,PROCESS_NAMED_REGION_CREATE
        mov     r10d,1
        call    named_open
        cmp     rax,-4
        jne     failure
        lea     rdx, [region_read_arg]
        call    spawn_probe
        mov     rbx, rax
        call    send_child
        call    receive_message
        call    check_named_regions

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
        ; The last reader exited. Reusing the same slot and key must not
        ; silently republish the alias.
        lea     rsi,[region_alias]
        xor     edx,edx
        xor     r10d,r10d
        call    named_open
        cmp     rax,-3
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
        call    named_region_peer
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
        lea     rdx,[region_other]
        call    publish_region
        cmp     rax,-5
        jne     child_error
        lea     rsi,[region_alias]
        mov     edx,PROCESS_NAMED_REGION_WRITE
        call    named_open
        cmp     rax,-5
        jne     child_error
        xor     edx,edx
        call    named_open
        cmp     rax,r13
        jne     child_error
        cmp     rdx,REGION_TEST_BYTES
        jne     child_error
        mov     edi,PROCESS_THREAD_REGION_OPEN
        xor     edx,edx
        call    process
        cmp     rax,r13
        jne     child_error
        ; The process has one open through either spelling. The thread
        ; reference must keep the pages live after both processes close.
        call    named_close
        test    rax,rax
        jnz     child_error
        mov     rsi,r13
        call    close_sized_region
        cmp     rax,-3
        jne     child_error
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

publish_region:
        mov     edi,PROCESS_REGION_PUBLISH
        mov     rsi,'K64large'
        xor     r10d,r10d
        jmp     process

region_alias db 'K64large.alias',0
region_other db 'K64large.other',0
open_sized_region:
        mov     edi, PROCESS_REGION_OPEN
        mov     rsi, 'K64large'
        jmp     process
close_sized_region:
        mov     edi, PROCESS_REGION_CLOSE
        jmp     process

region_read_arg db 'R', 0
region_nx_arg   db 'N', 0

; The numeric region and two names with a common prefix coexist. This
; uses the existing reader process, so an early peer failure is visible.
create_named_regions:
        lea     rsi, [named_too_long]
        xor     edx, edx
        xor     r10d, r10d
        call    named_open
        cmp     rax, -1
        jne     failure
        lea     rsi, [named_private]
        mov     edx, PROCESS_NAMED_REGION_CREATE
        mov     r10d, REGION_TEST_BYTES
        call    named_open
        test    rax, rax
        js      failure
        mov     dword [rax], 'READ'
        mov     edx, PROCESS_NAMED_REGION_CREATE
        call    named_open
        cmp     rax, -4
        jne     failure
        lea     rsi, [named_public]
        mov     edx, PROCESS_NAMED_REGION_OPEN_ALWAYS or PROCESS_NAMED_REGION_WRITE
        mov     r10d, REGION_TEST_BYTES
        call    named_open
        test    rax, rax
        js      failure
        mov     dword [rax + REGION_TEST_BYTES - 4], 'SEND'
        ret

named_region_peer:
        lea     rsi, [named_private]
        mov     edx, PROCESS_NAMED_REGION_WRITE
        xor     r10d, r10d
        call    named_open
        cmp     rax, -5
        jne     child_error
        xor     edx, edx
        call    named_open
        test    rax, rax
        js      child_error
        cmp     dword [rax], 'READ'
        jne     child_error
        call    named_close
        test    eax, eax
        jnz     child_error
        lea     rsi, [named_public]
        mov     edx, PROCESS_NAMED_REGION_OPEN_ALWAYS or PROCESS_NAMED_REGION_WRITE
        mov     r10d, 1
        call    named_open
        test    rax, rax
        js      child_error
        cmp     rdx, REGION_TEST_BYTES
        jne     child_error
        cmp     dword [rax + REGION_TEST_BYTES - 4], 'SEND'
        jne     child_error
        mov     dword [rax], 'SEEN'
        call    named_close
        test    eax, eax
        jnz     child_error
        ret

check_named_regions:
        lea     rsi, [named_private]
        call    named_close
        test    eax, eax
        jnz     failure
        lea     rsi, [named_public]
        xor     edx, edx
        xor     r10d, r10d
        call    named_open
        test    rax, rax
        js      failure
        cmp     dword [rax], 'SEEN'
        jne     failure
        call    named_close
        test    eax, eax
        jnz     failure
        xor     edx, edx
        call    named_open
        cmp     rax, -3
        jne     failure
        ret

named_open:
        mov     edi, PROCESS_NAMED_REGION_OPEN
        jmp     process
named_close:
        mov     edi, PROCESS_NAMED_REGION_CLOSE
        jmp     process

named_private db 'K64large',0
named_public db 'K64large.shared',0
named_too_long db '01234567890123456789012345678901',0
