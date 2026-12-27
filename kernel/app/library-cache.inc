; The BSP serializes module loading and teardown. Cache records exist
; only while a read-only mapping or its in-flight acquisition owns a ref.
APP_LIBRARY_CACHE_BYTES = 16
APP_LIBRARY_CACHE_PHYS = 0
APP_LIBRARY_CACHE_REFS = 8
APP_LIBRARY_CACHE_HASH = 12
APP_LIBRARY_CACHE_LIMIT = APP_PROCESS_LIMIT * MM_NATIVE_LIBRARY_SLOTS * (APP_LIBRARY_INLINE / MM_PAGE_SIZE)

; RCX = fully relocated, zero-padded scratch page.
; EAX = status, RDX = referenced physical read-only library page.
app_library_cache_acquire:
        app_enter
        mov     r13,rcx
        xor     r14d,r14d
        mov     ecx,MM_PAGE_SIZE/4
.hash:
        rol     r14d,5
        xor     r14d,[r13+rcx*4-4]
        loop    .hash
        lea     rbx,[app_library_cache]
        lea     r15,[app_library_cache + APP_LIBRARY_CACHE_LIMIT * APP_LIBRARY_CACHE_BYTES]
        xor     r12d,r12d
        cld
.scan:
        mov     rdi,[rbx+APP_LIBRARY_CACHE_PHYS]
        test    rdi,rdi
        jz      .empty
        cmp     [rbx+APP_LIBRARY_CACHE_HASH],r14d
        jne     .advance
        mov     rcx,rdi
        call    mm_user_alias
        test    rcx,rcx
        jz      .invalid
        mov     rdi,rcx
        mov     rsi,r13
        mov     ecx,MM_PAGE_SIZE/8
        repe    cmpsq
        jne     .advance
        inc     dword [rbx+APP_LIBRARY_CACHE_REFS]
        mov     rdx,[rbx+APP_LIBRARY_CACHE_PHYS]
        xor     eax,eax
        jmp     .out
.empty:
        test    r12,r12
        cmovz   r12,rbx
.advance:
        add     rbx,APP_LIBRARY_CACHE_BYTES
        cmp     rbx,r15
        jb      .scan
        test    r12,r12
        jz      .nomem
        call    pmm_alloc_alias
        test    eax,eax
        jnz     .out
        mov     rdi,rdx
        mov     rdx,rcx
        mov     rsi,r13
        mov     ecx,MM_PAGE_SIZE/8
        rep     movsq
        mov     [r12+APP_LIBRARY_CACHE_HASH],r14d
        mov     dword [r12+APP_LIBRARY_CACHE_REFS],1
        mov     [r12+APP_LIBRARY_CACHE_PHYS],rdx
        jmp     .out
.invalid:
        mov     eax,APP_EIO
        jmp     .out
.nomem:
        mov     eax,APP_ENOMEM
.out:
        app_leave
        ret

; RCX = physical address from the mapping or an uninstalled acquisition.
app_library_cache_release:
        lea     rdx,[app_library_cache]
        lea     rax,[app_library_cache + APP_LIBRARY_CACHE_LIMIT * APP_LIBRARY_CACHE_BYTES]
.scan:
        cmp     rcx,[rdx+APP_LIBRARY_CACHE_PHYS]
        je      .found
        add     rdx,APP_LIBRARY_CACHE_BYTES
        cmp     rdx,rax
        jb      .scan
        mov     eax,APP_EIO
        ret
.found:
        dec     dword [rdx+APP_LIBRARY_CACHE_REFS]
        jnz     .referenced
        mov     qword [rdx+APP_LIBRARY_CACHE_PHYS],0
        jmp     pmm_free_user
.referenced:
        xor     eax,eax
        ret
