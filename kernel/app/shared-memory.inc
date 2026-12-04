; One page per key. The shared aperture uses the same slot index in all
; address spaces, while each live process tracks its installed mappings.
APP_SHARED_SLOT_BYTES = 24
APP_SHARED_KEY = 0
APP_SHARED_PHYS = 8
APP_SHARED_REFS = 16

app_shared_open:
        mov     r14, [r12 + CPU_FRAME_RSI]
        test    r14, r14
        jz      app_h_process.invalid
        cmp     qword [r12 + CPU_FRAME_RDX], PROCESS_SHARED_CREATE
        ja      app_h_process.invalid
        xor     ebx, ebx
        xor     edi, edi
        lea     r13, [app_shared_slots]
.find:
        cmp     [r13 + APP_SHARED_KEY], r14
        je      .found
        cmp     qword [r13 + APP_SHARED_KEY], 0
        jne     .advance
        test    rdi, rdi
        cmovz   rdi, r13
        cmovz   r15d, ebx
.advance:
        add     r13, APP_SHARED_SLOT_BYTES
        inc     ebx
        cmp     ebx, MM_NATIVE_SHARED_SLOTS
        jb      .find
        cmp     qword [r12 + CPU_FRAME_RDX], 0
        je      app_h_process.missing
        test    rdi, rdi
        jz      .nomem
        mov     r13, rdi
        call    pmm_alloc_page
        test    eax, eax
        jnz     .nomem
        mov     [r13 + APP_SHARED_PHYS], rdx
        mov     ebx, r15d
.found:
        mov     edi, ebx
        shl     rdi, MM_PAGE_SHIFT
        mov     rax, MM_NATIVE_SHARED_BASE
        add     rdi, rax
        bt      dword [rbp + task_shared_pages], ebx
        jc      .mapped
        mov     rcx, rdi
        mov     rdx, [r13 + APP_SHARED_PHYS]
        mov     r8, MM_MAP_US or MM_MAP_RW or MM_MAP_NX
        call    vmm_map_user_page
        test    eax, eax
        jnz     .map_error
        mov     [r13 + APP_SHARED_KEY], r14
        inc     dword [r13 + APP_SHARED_REFS]
        bts     dword [rbp + task_shared_pages], ebx
.mapped:
        mov     rax, rdi
        jmp     app_h_process.out
.map_error:
        mov     r15d, eax
        cmp     qword [r13 + APP_SHARED_KEY], 0
        jne     .status
        mov     rcx, [r13 + APP_SHARED_PHYS]
        call    pmm_free_page
        test    eax, eax
        jnz     app_h_process.signed
.status:
        mov     eax, r15d
        jmp     app_h_process.signed
.nomem:
        mov     eax, APP_ENOMEM
        jmp     app_h_process.signed

app_shared_close:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rax, MM_NATIVE_SHARED_BASE
        sub     rcx, rax
        cmp     rcx, MM_NATIVE_SHARED_SLOTS * MM_PAGE_SIZE
        jae     app_h_process.invalid
        test    ecx, MM_PAGE_SIZE - 1
        jnz     app_h_process.invalid
        shr     ecx, MM_PAGE_SHIFT
        bt      dword [rbp + task_shared_pages], ecx
        jnc     app_h_process.missing
        call    app_shared_unmap
        jmp     app_h_process.signed

; RBP = process, ECX = installed slot. Unmap before releasing the reference.
app_shared_unmap:
        app_enter
        mov     ebx, ecx
        imul    eax, ecx, APP_SHARED_SLOT_BYTES
        lea     r13, [app_shared_slots + rax]
        shl     rcx, MM_PAGE_SHIFT
        mov     r12, MM_NATIVE_SHARED_BASE
        add     r12, rcx
        mov     rcx, r12
        call    vmm_unmap_user_page
        test    eax, eax
        jnz     .out
        mov     rdx, r12
        call    app_futex_cancel_page
        btr     dword [rbp + task_shared_pages], ebx
        dec     dword [r13 + APP_SHARED_REFS]
        jnz     .ok
        ; Clear the key before the frame can be allocated to another object.
        mov     qword [r13 + APP_SHARED_KEY], 0
        mov     rcx, [r13 + APP_SHARED_PHYS]
        mov     qword [r13 + APP_SHARED_PHYS], 0
        call    pmm_free_page
        jmp     .out
.ok:
        xor     eax, eax
.out:
        app_leave
        ret

app_shared_release_all:
        sub     rsp, 40
.next:
        bsf     ecx, [rbp + task_shared_pages]
        jz      .done
        call    app_shared_unmap
        test    eax, eax
        jz      .next
        add     rsp, 40
        ret
.done:
        xor     eax, eax
        add     rsp, 40
        ret
