; Both user regions are private RW/NX. The original workspace only grows.
; HEAP_RESIZE also trims the region, including returning it all on size zero.
app_h_workspace:
        app_enter
        mov     rbp,[app_task_running]
        mov     r12,[rcx+CPU_FRAME_RSI]
        cmp     qword [rcx+CPU_FRAME_RDI],SYSTEM_HEAP_RESIZE
        jne     .workspace
        cmp     r12,MM_NATIVE_HEAP_LIMIT-MM_NATIVE_HEAP_BASE
        ja      .invalid
        lea     rsi,[rbp+task_heap_pages]
        mov     rdi,MM_NATIVE_HEAP_BASE
        jmp     .pages
.workspace:
        test    r12,r12
        jz      .invalid
        mov     rdi,[rbp+task_workspace_base]
        mov     rax,APP_USER_DATA_BASE
        sub     rax,rdi
        cmp     r12,rax
        ja      .invalid
        lea     rsi,[rbp+task_workspace_pages]
.pages:
        add     r12d,MM_PAGE_SIZE-1
        shr     r12d,MM_PAGE_SHIFT
        mov     r13d,[rsi]               ; rollback watermark
        cmp     r12d,r13d
        jae     .grow
        cmp     qword [rcx+CPU_FRAME_RDI],SYSTEM_HEAP_RESIZE
        jne     .success
        mov     ecx,r12d
        call    app_region_release
        test    eax,eax
        jnz     .io
.grow:
        mov     r14d,[rsi]
        cmp     r14d,r12d
        jae     .success
        call    pmm_alloc_page
        test    eax,eax
        jnz     .rollback
        mov     r15,rdx
        mov     ecx,r14d
        shl     rcx,MM_PAGE_SHIFT
        add     rcx,rdi
        mov     r8,MM_MAP_US or MM_MAP_RW or MM_MAP_NX
        call    vmm_map_user_page
        test    eax,eax
        jnz     .free
        inc     dword [rsi]
        jmp     .grow
.free:
        mov     rcx,r15
        call    pmm_free_page
.rollback:
        mov     ecx,r13d
        call    app_region_release
        test    eax,eax
        jnz     .io
        mov     rax,APP_ENOMEM
        jmp     .out
.invalid:
        mov     rax,APP_EINVAL
        jmp     .out
.io:
        mov     rax,APP_EIO
        jmp     .out
.success:
        mov     rax,rdi
.out:
        app_leave
        ret

; RDI=region VA, RSI=task's mapped page count, ECX=pages to retain.
app_region_release:
        app_enter
        mov     r12d,ecx
        xor     ebx,ebx                ; ordinary regions have no cached prefix
        jmp     app_region_release_frames

; RDI = library base, RSI = library page count followed by RX page count.
app_region_release_library:
        app_enter
        xor     r12d,r12d
        mov     ebx,[rsi+APP_LIBRARY_RX_PAGES-APP_LIBRARY_PAGES]

app_region_release_frames:
.next:
        mov     eax,[rsi]
        cmp     eax,r12d
        jbe     .done
        dec     eax
        shl     rax,MM_PAGE_SHIFT
        lea     r14,[rdi+rax]
        mov     rcx,r14
        call    vmm_unmap_user_page
        test    eax,eax
        jnz     .out
        dec     dword [rsi]
        mov     r15,rdx
        mov     rdx,r14
        call    app_futex_cancel_page
        mov     rcx,r15
        cmp     [rsi],ebx
        jae     .free_private
        call    app_library_cache_release
        jmp     .released
.free_private:
        call    pmm_free_page
.released:
        test    eax,eax
        jnz     .out
        jmp     .next
.done:
        xor     eax,eax
.out:
        app_leave
        ret
