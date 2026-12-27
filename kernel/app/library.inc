; Native modules, loaded from a path or caller buffer. A kernel scratch
; image is only used within a syscall; no file or writable alias is
; exposed to user code.
APP_LIBRARY_SLOT_BYTES = 24
APP_LIBRARY_PAGES = 0
APP_LIBRARY_SHARED_PAGES = 4
APP_LIBRARY_HANDLE = 8
APP_LIBRARY_STATE = 16
APP_LIBRARY_GRAPH = 20
APP_LIBRARY_LOADING = 1
APP_LIBRARY_READY = 2
APP_LIBRARY_SLOT_SHIFT = MM_NATIVE_LIBRARY_SLOT_SHIFT
; Small modules use embedded scratch and share identical RX pages. Bound
; cache metadata independently of the maximum module size.
APP_LIBRARY_INLINE = 65536
include 'library-stage.inc'

app_library_open_memory:
        xor     ecx, ecx                ; anonymous root of a new transaction
        jmp     app_library_open.load
app_library_open_encoded:
        mov     rdx, [r12 + CPU_FRAME_RDX]
        cmp     rdx, FILE_PATH_UTF8
        ja      app_h_process.invalid
        jmp     app_library_open.decode
app_library_open:
        xor     edx, edx
.decode:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        call    fsys_expand_input
        test    eax, eax
        jnz     app_h_process.signed
        lea     rcx, [fsys_path_buf]
.load:
        mov     dword [app_library_tx_mask], 0
        call    app_library_load
        test    rax, rax
        js      .rollback
        mov     rcx, rax
        call    app_library_record_for_va
        mov     rax, [app_library_next]
        inc     rax
        js      .out_of_handles
        mov     [app_library_next], rax
        mov     [rdx + APP_LIBRARY_HANDLE], rax
        mov     ecx, [app_library_tx_mask]
        mov     [rdx + APP_LIBRARY_GRAPH], ecx
        jmp     app_h_process.out
.out_of_handles:
        mov     rax, APP_ENOMEM
.rollback:
        mov     r15, rax
        mov     ecx, [app_library_tx_mask]
        call    app_library_release_graph
        test    eax, eax
        jnz     app_h_process.signed
        mov     rax, r15
        jmp     app_h_process.out

; RCX = kernel path, or NULL with the syscall frame in R12 for an
; anonymous root. Return a mapped base or a signed error. Only modules
; reserved by this open participate in dependency reuse and cycle detection.
app_library_load:
        app_enter
        sub     rsp, 48
        mov     qword [rsp + 64], 0     ; staging descriptor, if reserved
        mov     [rsp + 56], r12
        mov     r12, rcx
        lea     r13, [rbp + task_libraries]
        mov     rdi, MM_NATIVE_LIBRARY_BASE
        lea     rbx, [app_library_paths]
        xor     r14d, r14d
        mov     dword [rsp + 32], MM_NATIVE_LIBRARY_SLOTS
.find:
        bt      [app_library_tx_mask], r14d
        jc      .same_transaction
        cmp     dword [r13 + APP_LIBRARY_STATE], 0
        jne     .next
        cmp     dword [rsp + 32], MM_NATIVE_LIBRARY_SLOTS
        jne     .next
        mov     [rsp + 32], r14d
        jmp     .next
.same_transaction:
        test    r12, r12
        jz      .next
        xor     ecx, ecx
.compare:
        mov     al, [r12 + rcx]
        cmp     al, [rbx + rcx]
        jne     .next
        inc     ecx
        test    al, al
        jnz     .compare
        cmp     dword [r13 + APP_LIBRARY_STATE], APP_LIBRARY_READY
        jne     .invalid
        mov     rax, rdi
        jmp     .out
.next:
        add     r13, APP_LIBRARY_SLOT_BYTES
        add     rdi, MM_NATIVE_LIBRARY_SLOT_BYTES
        add     rbx, FS_PATH_MAX
        inc     r14d
        cmp     r14d, MM_NATIVE_LIBRARY_SLOTS
        jb      .find
        mov     ecx, [rsp + 32]
        cmp     ecx, MM_NATIVE_LIBRARY_SLOTS
        jae     .nomem
        bts     [app_library_tx_mask], ecx
        imul    edx, ecx, APP_LIBRARY_SLOT_BYTES
        lea     r13, [rbp + task_libraries + rdx]
        mov     dword [r13 + APP_LIBRARY_STATE], APP_LIBRARY_LOADING
        imul    edx, ecx, MM_NATIVE_LIBRARY_SLOT_BYTES
        mov     rdi, MM_NATIVE_LIBRARY_BASE
        add     rdi, rdx
        imul    edx, ecx, 2*LIBRARY_MAX_BYTES
        mov     rax, APP_LIBRARY_STAGE_BASE
        add     rax, rdx
        imul    edx, ecx, 16
        lea     r8, [app_library_stages + rdx]
        mov     [r8], rax
        mov     [rsp + 64], r8
        imul    edx, ecx, APP_LIBRARY_INLINE
        lea     r15, [app_library_images + rdx]
        imul    edx, ecx, FS_PATH_MAX
        lea     rbx, [app_library_paths + rdx]
        ; Finish a previously interrupted shootdown before reusing this VA.
        cmp     qword [r8 + 8], 0
        je      .staging_ready
        mov     rcx, r8
        call    app_library_stage_release
        test    eax, eax
        jnz     .signed
.staging_ready:
        test    r12, r12
        jnz     .path
        mov     byte [rbx], 0          ; no absolute import path can alias it
        mov     rax, [rsp + 56]
        mov     r14, [rax + CPU_FRAME_RDX]
        cmp     r14, LIBRARY_HEADER_BYTES
        jbe     .invalid
        cmp     r14, LIBRARY_MAX_BYTES
        ja      .invalid
        mov     rsi, [rax + CPU_FRAME_RSI]
        mov     rcx, rsi
        mov     rdx, r14
        xor     r8d, r8d
        call    fsys_check_range
        test    eax, eax
        jnz     .signed
        mov     rcx, [rsp + 64]
        call    app_library_stage_input
        test    eax, eax
        jnz     .signed
        mov     r15, rdx
        ; All validation, including the size field, uses the private copy.
        push    rdi
        mov     rdi, r15
        mov     ecx, r14d
        cld
        rep     movsb
        pop     rdi
        jmp     .decode
.path:
        xor     ecx, ecx
.save_path:
        mov     al, [r12 + rcx]
        mov     [rbx + rcx], al
        inc     ecx
        test    al, al
        jnz     .save_path
        mov     rcx, r12
        lea     rdx, [app_stat_buf]
        call    fs_stat
        test    eax, eax
        jnz     .signed
        mov     r14, [app_stat_buf]
        cmp     r14, LIBRARY_HEADER_BYTES
        jbe     .invalid
        cmp     r14, LIBRARY_MAX_BYTES
        ja      .invalid
        mov     rcx, [rsp + 64]
        call    app_library_stage_input
        test    eax, eax
        jnz     .signed
        mov     r15, rdx
        mov     rcx, r12
        xor     edx, edx
        call    fs_open
        test    eax, eax
        jnz     .signed
        mov     ebx, edx
        mov     ecx, ebx
        mov     rdx, r15
        mov     r8, r14
        call    fs_read
        test    eax, eax
        jnz     .read_fail
        cmp     rdx, r14
        jne     .read_fail
        mov     ecx, ebx
        call    fs_close
        test    eax, eax
        jnz     .signed
.decode:
        ; File and anonymous roots now have the same private, bounded
        ; source. Finish unpacking before reusing scratch for an import.
        cmp     dword [r15], 'KPCK'
        jne     .header
        mov     rcx, [rsp + 64]
        call    app_library_unpack
        test    eax, eax
        jnz     .signed
        mov     r14d, edx
        mov     r15, rcx
.header:
        mov     rsi, r15
        cmp     [rsi + 8], r14d
        jne     .invalid
        mov     rax, LIBRARY_V3_MAGIC
        cmp     [rsi], rax
        je      .v3
        mov     rax, LIBRARY_V2_MAGIC
        cmp     [rsi], rax
        je      .v2
        mov     rax, LIBRARY_MAGIC
        cmp     [rsi], rax
        jne     .invalid
        mov     ecx, [rsi + 12]
        test    ecx, ecx
        jz      .invalid
        cmp     ecx, LIBRARY_MAX_EXPORTS
        ja      .invalid
        lea     edx, [LIBRARY_HEADER_BYTES + rcx*4]
        cmp     edx, r14d
        jae     .invalid
.check_export:
        mov     eax, [rsi + LIBRARY_HEADER_BYTES + rcx*4 - 4]
        cmp     eax, edx
        jb      .invalid
        cmp     eax, r14d
        jae     .invalid
        dec     ecx
        jnz     .check_export
        mov     ecx, r14d
        mov     edx, r14d
        jmp     .layout
.v3:
        mov     r8d, LIBRARY_V3_HEADER_BYTES
        jmp     .validate
.v2:
        mov     r8d, LIBRARY_V2_HEADER_BYTES
.validate:
        call    app_library_layout_v2
        test    eax, eax
        jnz     .signed
        mov     [rsp + 40], ecx
        mov     [rsp + 44], edx
        mov     rax, LIBRARY_V3_MAGIC
        cmp     [r15], rax
        jne     .layout
        call    app_library_link_v3
        test    eax, eax
        jnz     .signed
        mov     ecx, [rsp + 40]
        mov     edx, [rsp + 44]
.layout:
        mov     [rsp + 40], ecx         ; first writable page offset
        mov     [rsp + 44], edx         ; span including zero-filled data
        lea     eax, [rcx + MM_PAGE_SIZE - 1]
        shr     eax, MM_PAGE_SHIFT
        mov     edx, APP_LIBRARY_INLINE / MM_PAGE_SIZE
        cmp     eax, edx
        cmova   eax, edx
        mov     [r13 + APP_LIBRARY_SHARED_PAGES], eax
        ; Canonicalize the last disk page before hashing or copying it.
        push    rdi
        lea     rdi, [r15 + r14]
        mov     ecx, r14d
        neg     ecx
        and     ecx, MM_PAGE_SIZE - 1
        xor     eax, eax
        cld
        rep     stosb
        pop     rdi
        xor     ebx, ebx
.map:
        cmp     ebx, [rsp + 40]
        jae     .private
        cmp     ebx, APP_LIBRARY_INLINE
        jae     .private
        lea     rcx, [r15 + rbx]
        call    app_library_cache_acquire
        test    eax, eax
        jnz     .rollback
        mov     [rsp + 48], rdx
        mov     r8d, MM_MAP_US
        jmp     .install
.private:
        call    pmm_alloc_alias
        test    eax, eax
        jnz     .rollback
        mov     [rsp + 48], rcx
        cmp     rbx, r14
        jae     .data_flags            ; PMM already zeroed the page
        mov     r11, rdi
        mov     rdi, rdx               ; supervisor alias for initialization
        lea     rsi, [r15 + rbx]
        mov     ecx, MM_PAGE_SIZE / 8
        cld
        rep     movsq
        mov     rdi, r11
.data_flags:
        mov     r8d, MM_MAP_US
        cmp     ebx, [rsp + 40]
        jb      .install               ; private spillover code is still RX
        mov     r8, MM_MAP_US or MM_MAP_RW or MM_MAP_NX
.install:
        lea     rcx, [rdi + rbx]
        mov     rdx, [rsp + 48]
        call    vmm_map_user_page
        test    eax, eax
        jnz     .free_page
        inc     dword [r13 + APP_LIBRARY_PAGES]
        add     ebx, MM_PAGE_SIZE
        cmp     ebx, [rsp + 44]
        jb      .map
        mov     dword [r13 + APP_LIBRARY_STATE], APP_LIBRARY_READY
        mov     rax, rdi
        jmp     .out
.read_fail:
        mov     ecx, ebx
        call    fs_close
        mov     rax, APP_EIO
        jmp     .out
.free_page:
        mov     rcx, [rsp + 48]
        cmp     ebx, [rsp + 40]
        jae     .free_private
        cmp     ebx, APP_LIBRARY_INLINE
        jae     .free_private
        call    app_library_cache_release
        jmp     .rollback
.free_private:
        call    pmm_free_user
.rollback:
        test    eax, eax
        jnz     .signed
.nomem:
        mov     rax, APP_ENOMEM
        jmp     .out
.invalid:
        mov     rax, APP_EINVAL
        jmp     .out
.signed:
        cdqe
.out:
        mov     rcx, [rsp + 64]
        test    rcx, rcx
        jz      .unstaged
        cmp     qword [rcx + 8], 0
        je      .unstaged
        mov     rbx, rax
        call    app_library_stage_release
        test    eax, eax
        jnz     .stage_error
        mov     rax, rbx
        jmp     .unstaged
.stage_error:
        mov     rax, APP_EIO
.unstaged:
        add     rsp, 48
        app_leave
        ret

; RCX = aligned library base. RDX = its task record.
app_library_record_for_va:
        mov     rax, MM_NATIVE_LIBRARY_BASE
        sub     rcx, rax
        shr     ecx, APP_LIBRARY_SLOT_SHIFT
        imul    edx, ecx, APP_LIBRARY_SLOT_BYTES
        lea     rdx, [rbp + task_libraries + rdx]
        ret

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
        add     rdi, MM_NATIVE_LIBRARY_SLOT_BYTES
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
        call    app_library_find_ordinal
        jmp     app_h_process.out

app_library_close:
        call    app_library_find
        jc      app_h_process.missing
        mov     qword [r13 + APP_LIBRARY_HANDLE], 0
        mov     ecx, [r13 + APP_LIBRARY_GRAPH]
        call    app_library_release_graph
        jmp     app_h_process.signed

app_library_release:
        mov     ecx, (1 shl MM_NATIVE_LIBRARY_SLOTS) - 1
app_library_release_graph:
        app_enter
        mov     r14d, ecx
.next:
        bsf     ecx, r14d
        jz      .done
        btr     r14d, ecx
        imul    edx, ecx, APP_LIBRARY_SLOT_BYTES
        lea     rsi, [rbp + task_libraries + rdx]
        shl     ecx, APP_LIBRARY_SLOT_SHIFT
        mov     rdi, MM_NATIVE_LIBRARY_BASE
        add     rdi, rcx
        mov     qword [rsi + APP_LIBRARY_HANDLE], 0
        call    app_region_release_library
        test    eax, eax
        jnz     .out
        mov     dword [rsi + APP_LIBRARY_STATE], 0
        mov     dword [rsi + APP_LIBRARY_GRAPH], 0
        jmp     .next
.done:
        xor     eax, eax
.out:
        app_leave
        ret

assert LIBRARY_MAX_SPAN * 2 = MM_NATIVE_LIBRARY_SLOT_BYTES
assert LIBRARY_MAX_BYTES <= LIBRARY_MAX_SPAN
assert MM_NATIVE_LIBRARY_SLOTS * MM_NATIVE_LIBRARY_SLOT_BYTES <= 1 shl 32

include 'library-v2.inc'
include 'library-link.inc'
include 'library-cache.inc'
