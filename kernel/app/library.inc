; Small native modules, loaded from a filesystem path. A kernel scratch
; image is only used within a syscall; no file or writable alias is
; exposed to user code.
APP_LIBRARY_SLOT_BYTES = 16
APP_LIBRARY_PAGES = 0
APP_LIBRARY_HANDLE = 8

app_library_open:
        lea     r13, [rbp + task_libraries]
        mov     rdi, MM_NATIVE_LIBRARY_BASE
.find:
        cmp     dword [r13 + APP_LIBRARY_PAGES], 0
        je      .slot
        add     r13, APP_LIBRARY_SLOT_BYTES
        add     rdi, LIBRARY_MAX_BYTES
        mov     rax, MM_NATIVE_LIBRARY_LIMIT
        cmp     rdi, rax
        jb      .find
        jmp     .nomem
.slot:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        call    fsys_copy_path
        test    eax, eax
        jnz     app_h_process.signed
        lea     rcx, [fsys_path_buf]
        lea     rdx, [app_stat_buf]
        call    fs_stat
        test    eax, eax
        jnz     app_h_process.signed
        mov     r14, [app_stat_buf]
        cmp     r14, LIBRARY_HEADER_BYTES
        jbe     app_h_process.invalid
        cmp     r14, LIBRARY_MAX_BYTES
        ja      app_h_process.invalid
        lea     rcx, [fsys_path_buf]
        xor     edx, edx
        call    fs_open
        test    eax, eax
        jnz     app_h_process.signed
        mov     ebx, edx
        mov     ecx, ebx
        lea     rdx, [app_library_image]
        mov     r8, r14
        call    fs_read
        test    eax, eax
        jnz     .read_fail
        cmp     rdx, r14
        jne     .read_fail
        mov     ecx, ebx
        call    fs_close
        test    eax, eax
        jnz     app_h_process.signed

        lea     rsi, [app_library_image]
        mov     rax, LIBRARY_MAGIC
        cmp     [rsi], rax
        jne     app_h_process.invalid
        cmp     [rsi + 8], r14d
        jne     app_h_process.invalid
        mov     ecx, [rsi + 12]
        test    ecx, ecx
        jz      app_h_process.invalid
        cmp     ecx, LIBRARY_MAX_EXPORTS
        ja      app_h_process.invalid
        lea     edx, [LIBRARY_HEADER_BYTES + rcx*4]
        cmp     edx, r14d
        jae     app_h_process.invalid
.check_export:
        mov     eax, [rsi + LIBRARY_HEADER_BYTES + rcx*4 - 4]
        cmp     eax, edx
        jb      app_h_process.invalid
        cmp     eax, r14d
        jae     app_h_process.invalid
        dec     ecx
        jnz     .check_export

        xor     ebx, ebx
.map:
        call    pmm_alloc_page
        test    eax, eax
        jnz     .rollback
        mov     r15, rdx
        push    rdi
        mov     rdi, r15
        lea     rsi, [app_library_image + rbx]
        mov     rcx, r14
        sub     rcx, rbx
        cmp     rcx, MM_PAGE_SIZE
        mov     eax, MM_PAGE_SIZE
        cmova   rcx, rax
        cld
        rep     movsb
        pop     rdi
        lea     rcx, [rdi + rbx]
        mov     rdx, r15
        mov     r8d, MM_MAP_US
        call    vmm_map_user_page
        test    eax, eax
        jnz     .free_page
        inc     dword [r13 + APP_LIBRARY_PAGES]
        add     ebx, MM_PAGE_SIZE
        cmp     rbx, r14
        jb      .map
        mov     rax, [app_library_next]
        inc     rax
        js      .rollback
        mov     [app_library_next], rax
        mov     [r13 + APP_LIBRARY_HANDLE], rax
        jmp     app_h_process.out
.read_fail:
        mov     ecx, ebx
        call    fs_close
        mov     rax, APP_EIO
        jmp     app_h_process.out
.free_page:
        mov     rcx, r15
        call    pmm_free_page
.rollback:
        lea     rsi, [r13 + APP_LIBRARY_PAGES]
        xor     ecx, ecx
        call    app_region_release
        test    eax, eax
        jnz     app_h_process.signed
.nomem:
        mov     rax, APP_ENOMEM
        jmp     app_h_process.out

; On success R13 points to the process's record, RDI to the mapping.
app_library_find:
        mov     rdx, [r12 + CPU_FRAME_RSI]
        test    rdx, rdx
        jz      .missing
        lea     r13, [rbp + task_libraries]
        mov     rdi, MM_NATIVE_LIBRARY_BASE
.next:
        cmp     [r13 + APP_LIBRARY_HANDLE], rdx
        je      .found
        add     r13, APP_LIBRARY_SLOT_BYTES
        add     rdi, LIBRARY_MAX_BYTES
        mov     rax, MM_NATIVE_LIBRARY_LIMIT
        cmp     rdi, rax
        jb      .next
.missing:
        stc
        ret
.found:
        clc
        ret

app_library_resolve:
        call    app_library_find
        jc      app_h_process.missing
        mov     rdx, [r12 + CPU_FRAME_RDX]
        mov     ecx, [rdi + 12]
        cmp     rdx, rcx
        jae     app_h_process.invalid
        mov     eax, [rdi + LIBRARY_HEADER_BYTES + rdx*4]
        add     rax, rdi
        jmp     app_h_process.out

app_library_close:
        call    app_library_find
        jc      app_h_process.missing
        mov     qword [r13 + APP_LIBRARY_HANDLE], 0
        lea     rsi, [r13 + APP_LIBRARY_PAGES]
        xor     ecx, ecx
        call    app_region_release
        jmp     app_h_process.signed

app_library_release:
        app_enter
        lea     rsi, [rbp + task_libraries]
        mov     rdi, MM_NATIVE_LIBRARY_BASE
        mov     r14d, MM_NATIVE_LIBRARY_SLOTS
.next:
        mov     qword [rsi + APP_LIBRARY_HANDLE], 0
        xor     ecx, ecx
        call    app_region_release
        test    eax, eax
        jnz     .out
        add     rsi, APP_LIBRARY_SLOT_BYTES
        add     rdi, LIBRARY_MAX_BYTES
        dec     r14d
        jnz     .next
.out:
        app_leave
        ret

if LIBRARY_MAX_BYTES <> MM_NATIVE_LIBRARY_SLOT_BYTES
        err 'library format and address slot sizes differ'
end if
