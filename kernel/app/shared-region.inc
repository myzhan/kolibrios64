; A sized object owns ordinary physical frames. Each process maps them
; at the object's aperture, and final close returns them to the allocator.
APP_SIZED_REGION_KEY = 0
APP_SIZED_REGION_OWNER = 8
APP_SIZED_REGION_LENGTH = 16
APP_SIZED_REGION_REFS = 20
APP_SIZED_REGION_FRAMES = 24
APP_SIZED_REGION_BYTES = APP_SIZED_REGION_FRAMES + (MM_NATIVE_REGION_BYTES / MM_PAGE_SIZE) * 8

if PROCESS_REGION_MAX_BYTES <> MM_NATIVE_REGION_BYTES
        err 'shared region syscall maximum must match its aperture'
end if

app_sized_region_open:
        mov     rsi, [r12 + CPU_FRAME_RSI]
        test    rsi, rsi
        jz      app_h_process.invalid
        mov     rdi, [r12 + CPU_FRAME_RDX]
        cmp     rdi, PROCESS_REGION_CREATE or PROCESS_REGION_WRITE
        ja      app_h_process.invalid
        mov     rax, [r12 + CPU_FRAME_R10]
        cmp     rax, MM_NATIVE_REGION_BYTES
        ja      app_h_process.invalid
        test    edi, PROCESS_REGION_CREATE
        jz      .find_start
        cmp     edi, PROCESS_REGION_CREATE or PROCESS_REGION_WRITE
        jne     app_h_process.invalid
        test    eax, eax
        jz      app_h_process.invalid
.find_start:
        xor     ebx, ebx
        mov     r15d, -1
        lea     r13, [app_sized_regions]
.find:
        cmp     [r13 + APP_SIZED_REGION_KEY], rsi
        je      .existing
        cmp     qword [r13 + APP_SIZED_REGION_KEY], 0
        jne     .next
        cmp     r15d, -1
        cmove   r15d, ebx
.next:
        inc     ebx
        add     r13, APP_SIZED_REGION_BYTES
        cmp     ebx, MM_NATIVE_REGION_SLOTS
        jb      .find
        test    edi, PROCESS_REGION_CREATE
        jz      app_h_process.missing
        cmp     r15d, -1
        je      .nomem
        mov     ebx, r15d
        call    app_sized_region_slot
        mov     eax, [r12 + CPU_FRAME_R10]
        mov     [r13 + APP_SIZED_REGION_LENGTH], eax
        jmp     .map_start
.existing:
        test    edi, PROCESS_REGION_CREATE
        jnz     .exists
        test    edi, PROCESS_REGION_WRITE
        jz      .size
        mov     rcx, [rbp + task_pid]
        cmp     [r13 + APP_SIZED_REGION_OWNER], rcx
        jne     .denied
.size:
        test    eax, eax
        jz      .open
        cmp     [r13 + APP_SIZED_REGION_LENGTH], eax
        jne     app_h_process.invalid
.open:
        call    app_sized_region_slot
        bt      dword [rbp + task_shared_regions], ebx
        jc      .opened
.map_start:
        xor     r15d, r15d
.map:
        test    edi, PROCESS_REGION_CREATE
        jz      .frame
        call    pmm_alloc_page
        test    eax, eax
        jnz     .rollback
        mov     [r13 + r15*8 + APP_SIZED_REGION_FRAMES], rdx
.frame:
        mov     rdx, [r13 + r15*8 + APP_SIZED_REGION_FRAMES]
        mov     ecx, r15d
        shl     rcx, MM_PAGE_SHIFT
        add     rcx, r14
        mov     r8, MM_MAP_US or MM_MAP_NX
        test    edi, PROCESS_REGION_WRITE
        jz      .install
        or      r8, MM_MAP_RW
.install:
        call    vmm_map_user_page
        test    eax, eax
        jnz     .rollback
        inc     r15d
        mov     eax, r15d
        shl     eax, MM_PAGE_SHIFT
        cmp     eax, [r13 + APP_SIZED_REGION_LENGTH]
        jb      .map
        test    edi, PROCESS_REGION_CREATE
        jz      .mapped
        mov     rax, [rbp + task_pid]
        mov     [r13 + APP_SIZED_REGION_OWNER], rax
        mov     [r13 + APP_SIZED_REGION_KEY], rsi
.mapped:
        inc     dword [r13 + APP_SIZED_REGION_REFS]
        bts     dword [rbp + task_shared_regions], ebx
.opened:
        mov     eax, [r13 + APP_SIZED_REGION_LENGTH]
        mov     [r12 + CPU_FRAME_RDX], rax
        mov     rax, r14
        jmp     app_h_process.out
.rollback:
        mov     esi, eax
        call    app_sized_region_remove_pages
        test    eax, eax
        jnz     app_h_process.signed
        test    edi, PROCESS_REGION_CREATE
        jz      .failed
        call    app_sized_region_free_frames
        test    eax, eax
        jnz     app_h_process.signed
.failed:
        mov     eax, esi
        jmp     app_h_process.signed
.nomem:
        mov     eax, APP_ENOMEM
        jmp     app_h_process.signed
.exists:
        mov     eax, MM_EEXIST
        jmp     app_h_process.signed
.denied:
        mov     eax, APP_EPERM
        jmp     app_h_process.signed

app_sized_region_close:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     rax, MM_NATIVE_REGION_BASE
        sub     rcx, rax
        cmp     rcx, MM_NATIVE_REGION_SLOTS * MM_NATIVE_REGION_BYTES
        jae     app_h_process.invalid
        test    ecx, MM_NATIVE_REGION_BYTES - 1
        jnz     app_h_process.invalid
        shr     ecx, MM_NATIVE_REGION_LOG2
        bt      dword [rbp + task_shared_regions], ecx
        jnc     app_h_process.missing
        call    app_sized_region_unmap
        jmp     app_h_process.signed

app_sized_region_release_all:
        sub     rsp, 40
.next:
        bsf     ecx, [rbp + task_shared_regions]
        jz      .done
        call    app_sized_region_unmap
        test    eax, eax
        jz      .next
        add     rsp, 40
        ret
.done:
        xor     eax, eax
        add     rsp, 40
        ret

; RBP = process, ECX = installed object index.
app_sized_region_unmap:
        app_enter
        mov     ebx, ecx
        call    app_sized_region_slot
        mov     r15d, [r13 + APP_SIZED_REGION_LENGTH]
        add     r15d, MM_PAGE_SIZE - 1
        shr     r15d, MM_PAGE_SHIFT
        call    app_sized_region_remove_pages
        test    eax, eax
        jnz     .out
        btr     dword [rbp + task_shared_regions], ebx
        dec     dword [r13 + APP_SIZED_REGION_REFS]
        jnz     .out
        call    app_sized_region_free_frames
.out:
        app_leave
        ret

; EBX = object index. R13 = record; R14 = aperture base.
app_sized_region_slot:
        imul    eax, ebx, APP_SIZED_REGION_BYTES
        lea     r13, [app_sized_regions + rax]
        mov     r14, MM_NATIVE_REGION_BASE
        mov     eax, ebx
        shl     eax, MM_NATIVE_REGION_LOG2
        add     r14, rax
        ret

; Remove the first R15D leaves from R14. The physical frames remain owned
; by R13. ENOENT permits retry after a partial unmap.
app_sized_region_remove_pages:
        sub     rsp, 40
.next:
        test    r15d, r15d
        jz      .done
        dec     r15d
        mov     ecx, r15d
        shl     rcx, MM_PAGE_SHIFT
        add     rcx, r14
        call    vmm_unmap_user_page
        test    eax, eax
        jz      .next
        cmp     eax, MM_ENOENT
        je      .next
        jmp     .out
.done:
        xor     eax, eax
.out:
        add     rsp, 40
        ret

; Release the frames owned by R13, including a partially created object.
app_sized_region_free_frames:
        sub     rsp, 40
        mov     r15d, [r13 + APP_SIZED_REGION_LENGTH]
        add     r15d, MM_PAGE_SIZE - 1
        shr     r15d, MM_PAGE_SHIFT
.next:
        dec     r15d
        js      .done
        mov     rcx, [r13 + r15*8 + APP_SIZED_REGION_FRAMES]
        test    rcx, rcx
        jz      .next
        call    pmm_free_page
        test    eax, eax
        jnz     .out
        mov     qword [r13 + r15*8 + APP_SIZED_REGION_FRAMES], 0
        jmp     .next
.done:
        mov     qword [r13 + APP_SIZED_REGION_KEY], 0
        mov     qword [r13 + APP_SIZED_REGION_OWNER], 0
        mov     dword [r13 + APP_SIZED_REGION_LENGTH], 0
        xor     eax, eax
.out:
        add     rsp, 40
        ret
