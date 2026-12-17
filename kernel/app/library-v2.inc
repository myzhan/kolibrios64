; R14 = disk bytes, RDI = user base, RSI = scratch, R8D = fixed header bytes.
; Return ECX = first RW offset, EDX = full span or an error in EAX.
app_library_layout_v2:
        app_enter
        mov     [rsp + 32], r8d
        cmp     r14d, r8d
        jbe     .invalid
        mov     ebx, [rsi + 16]
        test    ebx, MM_PAGE_SIZE - 1
        jnz     .invalid
        cmp     ebx, MM_PAGE_SIZE
        jb      .invalid
        cmp     ebx, r14d
        ja      .invalid
        mov     r12d, [rsi + 20]
        cmp     r12d, r14d
        jb      .invalid
        cmp     r12d, LIBRARY_MAX_BYTES
        ja      .invalid
        mov     r13d, [rsi + 28]
        cmp     r13d, ebx
        jae     .invalid
        mov     r8d, [rsi + 12]
        test    r8d, r8d
        jz      .invalid
        cmp     r8d, LIBRARY_MAX_EXPORTS
        ja      .invalid
        mov     r9d, [rsi + 24]
        cmp     r9d, LIBRARY_MAX_RELOCATIONS
        ja      .invalid
        mov     r10d, [rsp + 32]
        lea     r10d, [r10 + r8*LIBRARY_V2_EXPORT_BYTES]
        lea     r11d, [r10 + r9*4]
        mov     [rsp + 36], r11d       ; exclusive relocation-table end
        cmp     dword [rsp + 32], LIBRARY_V3_HEADER_BYTES
        jne     .tables_ready
        mov     eax, [rsi + 32]
        cmp     eax, MM_NATIVE_LIBRARY_SLOTS - 1
        ja      .invalid
        lea     r11d, [r11 + rax*LIBRARY_DEPENDENCY_BYTES]
        mov     eax, [rsi + 36]
        cmp     eax, LIBRARY_MAX_IMPORTS
        ja      .invalid
        imul    eax, LIBRARY_IMPORT_BYTES
        add     r11d, eax              ; first byte available for strings
.tables_ready:
        cmp     r11d, r13d
        ja      .invalid
        xor     edx, edx
.export:
        mov     eax, [rsp + 32]
        lea     r9, [rsi + rax]
        mov     eax, [r9 + rdx*LIBRARY_V2_EXPORT_BYTES]
        cmp     eax, r13d
        jb      .invalid
        cmp     eax, ebx
        jb      .export_name
        cmp     dword [rsp + 32], LIBRARY_V3_HEADER_BYTES
        jne     .invalid
        test    eax, LIBRARY_EXPORT_FORWARD
        jnz     .forward
        cmp     eax, r12d
        jae     .invalid
        jmp     .export_name
.forward:
        ; Normalize an import index to its RX patch RVA in private scratch.
        ; The linker checks alignment, ordering, initial zero and dependency
        ; membership before publishing this image. Never follow a RW slot.
        btr     eax,31
        cmp     eax,[rsi+36]
        jae     .invalid
        imul    eax,LIBRARY_IMPORT_BYTES
        add     eax,[rsp+36]
        mov     ecx,[rsi+32]
        lea     eax,[rax+rcx*LIBRARY_DEPENDENCY_BYTES]
        mov     eax,[rsi+rax]
        cmp     eax,ebx
        jae     .invalid
        or      eax,LIBRARY_EXPORT_FORWARD
        mov     [r9+rdx*LIBRARY_V2_EXPORT_BYTES],eax
.export_name:
        mov     eax, [r9 + rdx*LIBRARY_V2_EXPORT_BYTES + 4]
        test    eax, eax
        jz      .next_export
        cmp     eax, r11d
        jb      .invalid
        cmp     eax, r13d
        jae     .invalid
        cmp     byte [rsi + rax], 0
        je      .invalid
        mov     ecx, LIBRARY_NAME_BYTES
.name:
        cmp     eax, r13d
        jae     .invalid
        cmp     byte [rsi + rax], 0
        je      .next_export
        inc     eax
        loop    .name
        jmp     .invalid
.next_export:
        inc     edx
        cmp     edx, r8d
        jb      .export

        mov     r15d, r13d             ; minimum next location
        lea     r8d, [r14 - 8]         ; the qword must be inside file bytes
.reloc:
        cmp     r10d, [rsp + 36]
        je      .valid
        mov     eax, [rsi + r10]
        test    eax, 7
        jnz     .invalid
        cmp     eax, r15d
        jb      .invalid
        cmp     eax, r8d
        ja      .invalid
        cmp     [rsi + rax], r12
        jae     .invalid
        add     qword [rsi + rax], rdi  ; only the scratch image is writable
        lea     r15d, [rax + 8]
        add     r10d, 4
        jmp     .reloc
.valid:
        mov     ecx, ebx
        mov     edx, r12d
        xor     eax, eax
        jmp     .out
.invalid:
        mov     eax, APP_EINVAL
.out:
        app_leave
        ret

app_library_resolve_name:
        call    app_library_find
        jc      app_h_process.missing
        mov     r15, rdi
        mov     rcx, [r12 + CPU_FRAME_RDX]
        call    fsys_copy_string
        test    eax, eax
        jnz     app_h_process.signed
        mov     rdi, r15
        lea     rsi, [fsys_path_buf]
        call    app_library_find_export_name
        jmp     app_h_process.out

app_library_export_name:
        call    app_library_find
        jc      app_h_process.missing
        mov     rdx, [r12 + CPU_FRAME_RDX]
        mov     ecx, [rdi + 12]
        cmp     rdx, rcx
        jae     app_h_process.missing
        call    app_library_export_layout
        lea     r13, [.empty]
        cmp     eax, LIBRARY_HEADER_BYTES
        je      .copy
        lea     rsi, [rdi + rax]
        mov     eax, [rsi + rdx*LIBRARY_V2_EXPORT_BYTES + 4]
        test    eax, eax
        jz      .copy
        lea     r13, [rdi + rax]
.copy:
        mov     rdi, r13
        mov     ecx, LIBRARY_NAME_BYTES
        xor     eax, eax
        cld
        repne   scasb
        mov     r14, rdi
        sub     r14, r13
        mov     rax, FS_EOVERFLOW
        cmp     [r12 + CPU_FRAME_R8], r14
        jb      app_h_process.out
        mov     rcx, [r12 + CPU_FRAME_R10]
        mov     rdx, r14
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     app_h_process.signed
        mov     rcx, [r12 + CPU_FRAME_R10]
        mov     rdx, r13
        mov     r8, r14
        call    fsys_copy_to_user
        test    eax, eax
        jnz     app_h_process.signed
        lea     rax, [r14 - 1]
        jmp     app_h_process.out
.empty: db 0

; RDI = validated mapped module. Return export table offset in EAX.
app_library_export_layout:
        mov     rax, LIBRARY_V3_MAGIC
        cmp     [rdi], rax
        je      .v3
        mov     rax, LIBRARY_V2_MAGIC
        cmp     [rdi], rax
        je      .v2
        mov     eax, LIBRARY_HEADER_BYTES
        ret
.v2:
        mov     eax, LIBRARY_V2_HEADER_BYTES
        ret
.v3:
        mov     eax, LIBRARY_V3_HEADER_BYTES
        ret

; RDI = mapped module, RSI = kernel copy of the NUL-terminated symbol.
; RAX = export VA or a signed error.
app_library_find_export_name:
        app_enter
        call    app_library_export_layout
        cmp     eax, LIBRARY_HEADER_BYTES
        je      .missing
        mov     r15, rdi
        mov     r12, rsi
        lea     r13, [rdi + rax]
        mov     rdi, rsi
        cmp     byte [rdi], 0
        je      .invalid
        mov     ecx, LIBRARY_NAME_BYTES
        xor     eax, eax
        cld
        repne   scasb
        jne     .invalid
        mov     ebx, LIBRARY_NAME_BYTES ; includes the terminator
        sub     ebx, ecx
        mov     r14d, [r15 + 12]
.export:
        mov     eax, [r13 + 4]
        test    eax, eax
        jz      .next
        lea     rsi, [r15 + rax]
        mov     rdi, r12
        mov     ecx, ebx
        repe    cmpsb
        je      .found
.next:
        add     r13, LIBRARY_V2_EXPORT_BYTES
        dec     r14d
        jnz     .export
.missing:
        mov     rax, APP_ENOENT
        jmp     .out
.invalid:
        mov     rax, APP_EINVAL
        jmp     .out
.found:
        mov     eax, [r13]
        mov     rdi,r15
        call    app_library_export_address
.out:
        app_leave
        ret

; RDI = mapped image, EDX = zero-based ordinal (caller checked).
app_library_find_ordinal:
        call    app_library_export_layout
        cmp     eax,LIBRARY_HEADER_BYTES
        jne     .named
        mov     eax,[rdi+LIBRARY_HEADER_BYTES+rdx*4]
        jmp     app_library_export_address
.named:
        add     rax,rdi
        mov     eax,[rax+rdx*LIBRARY_V2_EXPORT_BYTES]
; The import slot already contains the final address even for chained
; forwarders. The regular loader rejects cyclic graphs before this point.
app_library_export_address:
        btr     eax,31
        jc      .forward
        add     rax,rdi
        ret
.forward:
        mov     rax,[rdi+rax]
        ret
