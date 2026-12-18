; Sparse backing for IPv4 fragments and large socket datagrams. The PMM
; returns zeroed, identity-mapped pages. Each vector owns its pages.
IP_PAGE_COUNT = (IP_FRAG_LIMIT + MM_PAGE_SIZE - 1) / MM_PAGE_SIZE

; RCX vector. Clear ownership as each page is returned.
ip_pages_free:
        app_enter
        mov     rbx, rcx
        mov     ebp, IP_PAGE_COUNT
.loop:
        mov     rcx, [rbx]
        test    rcx, rcx
        jz      .next
        mov     qword [rbx], 0
        call    pmm_free_page
.next:
        add     rbx, 8
        dec     ebp
        jnz     .loop
        app_leave
        ret

; RCX vector, EDX byte offset, R8D byte count, RSI source. Caller releases
; the entire vector if allocation fails. EAX zero on success.
ip_pages_write:
        app_enter
        mov     rbx, rcx
        mov     ebp, edx
        mov     r12d, r8d
        mov     eax, edx
        add     eax, r8d
        jc      .error
        cmp     eax, IP_FRAG_LIMIT
        ja      .error
.loop:
        test    r12d, r12d
        jz      .done
        mov     eax, ebp
        shr     eax, MM_PAGE_SHIFT
        lea     r13, [rbx + rax*8]
        mov     rdx, [r13]
        test    rdx, rdx
        jnz     .copy
        call    pmm_alloc_page
        test    eax, eax
        jnz     .error
        mov     [r13], rdx
.copy:
        mov     eax, ebp
        and     eax, MM_PAGE_SIZE-1
        lea     rdi, [rdx + rax]
        mov     ecx, MM_PAGE_SIZE
        sub     ecx, eax
        cmp     ecx, r12d
        cmova   ecx, r12d
        add     ebp, ecx
        sub     r12d, ecx
        rep movsb
        jmp     .loop
.error:
        mov     eax, APP_ENOMEM
        jmp     .out
.done:
        xor     eax, eax
.out:
        app_leave
        ret

; Gather a complete, gap-free vector from offset zero. RCX vector,
; R8D byte count, RDI output. Only called after all writes have succeeded.
ip_pages_read:
        mov     rdx, rcx
.loop:
        test    r8d, r8d
        jz      .done
        mov     rsi, [rdx]
        add     rdx, 8
        mov     ecx, MM_PAGE_SIZE
        cmp     ecx, r8d
        cmova   ecx, r8d
        sub     r8d, ecx
        rep movsb
        jmp     .loop
.done:
        ret
