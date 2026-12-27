; The layout pass bounded the tables. Resolve paths and symbols while the
; importing module is still private scratch data. Recursive load preserves
; this frame and uses a different scratch image for each reserved slot.
app_library_link_v3:
        mov     eax, [r15 + 12]
        lea     edx, [LIBRARY_V3_HEADER_BYTES + rax*LIBRARY_V2_EXPORT_BYTES]
        mov     eax, [r15 + 24]
        lea     edx, [rdx + rax*4]
        mov     r8d, [r15 + 32]
        mov     r9d, [r15 + 36]
        mov     r10d, [r15 + 28]
        mov     r11d, r14d
        mov     rcx, r15
        xor     eax, eax
        jmp     app_link_imports

; RCX = the executable's first physical frame. The normal loader has
; already verified and mapped its initialized image, with no user running.
app_link_executable:
        cmp     dword [rcx + 36], 0
        jne     .invalid
        mov     r8d, [rcx + 24]
        cmp     r8d, MM_NATIVE_LIBRARY_SLOTS
        ja      .invalid
        mov     r9d, [rcx + 28]
        cmp     r9d, LIBRARY_MAX_IMPORTS
        ja      .invalid
        mov     r10d, [rcx + 32]
        cmp     r10d, MM_PAGE_SIZE
        ja      .invalid
        cmp     r10d, [rcx + 12]       ; metadata ends before the entry point
        ja      .invalid
        mov     r11d, [app_image_size]
        mov     edx, [rcx + 8]             ; validated header length
        mov     dword [app_library_tx_mask], 0
        mov     eax, 1
        jmp     app_link_imports
.invalid:
        mov     eax, APP_EINVAL
        ret

; RCX = metadata base, EDX = first dependency RVA, R8D/R9D = counts.
; R10D = metadata end RVA, R11D = initialized bytes. EAX selects patching
; contiguous library scratch (0) or discontiguous executable frames (1).
; The caller bounds metadata and owns rollback of the reserved modules.
app_link_imports:
        app_enter
        ; Each level owns its dependency addresses while a nested DLL
        ; is being loaded. Keep them separate from the patch cursors.
        sub     rsp, 64 + MM_NATIVE_LIBRARY_SLOTS*8
        mov     [rsp + 80], eax
        mov     r12, rcx
        lea     r13d, [r11 - 8]        ; last initialized patch location
        mov     ebx, edx
        mov     r14d, r8d
        lea     r15d, [rbx + r14*LIBRARY_DEPENDENCY_BYTES]
        imul    eax, r9d, LIBRARY_IMPORT_BYTES
        add     eax, r15d
        mov     [rsp + 72], eax        ; first metadata string
        mov     [rsp + 76], r10d       ; exclusive metadata end
        cmp     eax, r10d
        ja      .invalid
        mov     dword [rsp + 32], 0    ; dependency index
.dependencies:
        mov     edx, [rsp + 32]
        cmp     edx, r14d
        jae     .imports
        mov     eax, [r12 + rbx]
        mov     ecx, FS_PATH_MAX
        mov     r8d, [rsp + 72]
        mov     r9d, [rsp + 76]
        call    app_library_link_string
        jc      .invalid
        cmp     byte [rdx], '/'
        jne     .invalid
        mov     rcx, rdx
        call    app_library_load
        test    rax, rax
        js      .out
        mov     edx, [rsp + 32]
        mov     [rsp + 96 + rdx*8], rax
        inc     dword [rsp + 32]
        add     ebx, LIBRARY_DEPENDENCY_BYTES
        jmp     .dependencies
.imports:
        mov     eax, [rsp + 76]
        mov     [rsp + 36], eax        ; minimum next patch RVA
.patch:
        cmp     r15d, [rsp + 72]
        jae     .done
        lea     rdx, [r12 + r15]
        mov     ebx, [rdx]
        test    ebx, 7
        jnz     .invalid
        cmp     ebx, [rsp + 36]
        jb      .invalid
        cmp     ebx, r13d
        ja      .invalid
        lea     rcx, [r12 + rbx]
        cmp     dword [rsp + 80], 0
        je      .patch_address
        mov     ecx, ebx
        shr     ecx, MM_PAGE_SHIFT
        app_frame_slot rax,rbp,rcx,rsi
        mov     rcx,[rax]
        mov     eax, ebx
        and     eax, MM_PAGE_SIZE - 1
        add     rcx, rax
.patch_address:
        cmp     qword [rcx], 0         ; also rejects overlap with base relocations
        jne     .invalid
        mov     [rsp + 88], rcx
        mov     eax, [rdx + 4]
        cmp     eax, r14d
        jae     .invalid
        mov     rdi, [rsp + 96 + rax*8]
        mov     eax, [rdx + 8]
        btr     eax,31
        jc      .ordinal
        mov     ecx, LIBRARY_NAME_BYTES
        mov     r8d, [rsp + 72]
        mov     r9d, [rsp + 76]
        call    app_library_link_string
        jc      .invalid
        mov     rsi, rdx
        call    app_library_find_export_name
        test    rax, rax
        js      .out
        jmp     .store
.ordinal:
        cmp     eax,[rdi+12]
        jae     .missing
        mov     edx,eax
        call    app_library_find_ordinal
.store:
        mov     rcx, [rsp + 88]
        mov     [rcx], rax
        lea     eax, [rbx + 8]
        mov     [rsp + 36], eax
        add     r15d, LIBRARY_IMPORT_BYTES
        jmp     .patch
.missing:
        mov     rax, APP_ENOENT
        jmp     .out
.invalid:
        mov     eax, APP_EINVAL
        jmp     .out
.done:
        xor     eax, eax
.out:
        add     rsp, 64 + MM_NATIVE_LIBRARY_SLOTS*8
        app_leave
        ret

; R12 = scratch, EAX = string RVA, ECX = byte limit, R8D/R9D = string area.
; RDX points to a nonempty terminated string on success, CF on failure.
app_library_link_string:
        cmp     eax, r8d
        jb      .invalid
        cmp     eax, r9d
        jae     .invalid
        lea     rdx, [r12 + rax]
        cmp     byte [rdx], 0
        je      .invalid
.scan:
        cmp     eax, r9d
        jae     .invalid
        cmp     byte [r12 + rax], 0
        je      .valid
        inc     eax
        loop    .scan
.invalid:
        stc
        ret
.valid:
        clc
        ret
