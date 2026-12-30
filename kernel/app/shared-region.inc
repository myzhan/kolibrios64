; A sized object owns ordinary physical frames. Each process maps them
; at the object's aperture, and final close returns them to the allocator.
APP_SIZED_REGION_KEY = 0
APP_SIZED_REGION_OWNER = 8
APP_SIZED_REGION_LENGTH = 16
APP_SIZED_REGION_REFS = 20
APP_SIZED_REGION_NAME = 24
APP_SIZED_REGION_FLAGS = APP_SIZED_REGION_NAME + PROCESS_NAMED_REGION_NAME_BYTES
; One directory PFN per 2 MiB of actual backing, zero for an unused
; entry. Each leaf holds 512 full 64-bit PAs. The record stays 2112 B.
APP_SIZED_REGION_LEAVES = APP_SIZED_REGION_FLAGS + 8
APP_SIZED_REGION_DIR_COUNT = MM_LARGE_REGION_BYTES shr 21
APP_SIZED_REGION_BYTES = APP_SIZED_REGION_LEAVES + APP_SIZED_REGION_DIR_COUNT * 4
assert APP_SIZED_REGION_BYTES = 2112

if PROCESS_REGION_MAX_BYTES <> MM_LARGE_REGION_BYTES
        err 'shared region syscall maximum must match its aperture'
end if

; The numeric and named namespaces are independent unless a creator
; explicitly publishes a name. Publication and lookup run on the BSP.
; Validate the whole name and both identities before changing the record.
app_region_publish:
        mov     r14,[r12+CPU_FRAME_RSI]
        test    r14,r14
        jz      app_h_process.invalid
        cmp     qword [r12+CPU_FRAME_R10],0
        jne     app_h_process.invalid
        mov     rcx,[r12+CPU_FRAME_RDX]
        mov     edx,PROCESS_NAMED_REGION_NAME_BYTES
        call    app_read_bounded_string
        test    eax,eax
        jnz     app_h_process.signed
        cmp     byte [app_proc_buffer],0
        je      app_h_process.invalid
        lea     r13,[app_sized_regions]
        xor     r15d,r15d
        xor     ebx,ebx
.next:
        cmp     dword [r13+APP_SIZED_REGION_REFS],0
        je      .advance
        cmp     [r13+APP_SIZED_REGION_KEY],r14
        jne     .check_name
        mov     rax,[rbp+task_pid]
        cmp     [r13+APP_SIZED_REGION_OWNER],rax
        jne     app_sized_region_open.denied
        bt      dword [rbp+task_shared_regions],ebx
        jnc     app_h_process.missing
        cmp     byte [r13+APP_SIZED_REGION_NAME],0
        jne     app_sized_region_open.exists
        mov     r15,r13
        jmp     .advance
.check_name:
        call    app_region_name_equal
        je      app_sized_region_open.exists
.advance:
        add     r13,APP_SIZED_REGION_BYTES
        inc     ebx
        cmp     ebx,MM_NATIVE_REGION_SLOTS
        jb      .next
        test    r15,r15
        jz      app_h_process.missing
        mov     r13,r15
        call    app_region_set_name
        jmp     app_h_process.ok

; Both strings have a terminator within PROCESS_NAMED_REGION_NAME_BYTES.
app_region_name_equal:
        xor     ecx,ecx
.compare:
        mov     dl,[app_proc_buffer+rcx]
        cmp     [r13+APP_SIZED_REGION_NAME+rcx],dl
        jne     .done
        inc     ecx
        test    dl,dl
        jnz     .compare
.done:
        ret

app_region_set_name:
        xor     ecx,ecx
.copy:
        mov     al,[app_proc_buffer+rcx]
        mov     [r13+APP_SIZED_REGION_NAME+rcx],al
        inc     ecx
        test    al,al
        jnz     .copy
        ret

; A zero key is reserved for named-only regions. Only REFS denotes occupancy.
; The BSP owns this lookup and the complete mapping operation.
app_named_region:
        mov     rcx, [r12 + CPU_FRAME_RSI]
        mov     edx, PROCESS_NAMED_REGION_NAME_BYTES
        call    app_read_bounded_string
        test    eax, eax
        jnz     app_h_process.signed
        cmp     byte [app_proc_buffer], 0
        je      app_h_process.invalid
        xor     esi, esi
        xor     edi, edi
        cmp     qword [r12 + CPU_FRAME_RDI], PROCESS_NAMED_REGION_CLOSE
        je      app_sized_region_open.find_start
        cmp     qword [r12 + CPU_FRAME_RDI], PROCESS_THREAD_REGION_CLOSE
        je      app_sized_region_open.find_start
        mov     rdx, [r12 + CPU_FRAME_RDX]
        mov     rax, rdx
        and     rax, not PROCESS_NAMED_REGION_WRITE
        jz      .access
        cmp     rax, PROCESS_NAMED_REGION_OPEN_ALWAYS
        je      .access
        cmp     rax, PROCESS_NAMED_REGION_CREATE
        jne     app_h_process.invalid
.access:
        test    edx, PROCESS_NAMED_REGION_WRITE
        jz      app_sized_region_open.find_start
        mov     edi, PROCESS_REGION_WRITE
        jmp     app_sized_region_open.find_start

app_sized_region_open:
        mov     rsi, [r12 + CPU_FRAME_RSI]
        test    rsi, rsi
        jz      app_h_process.invalid
        mov     rdi, [r12 + CPU_FRAME_RDX]
        cmp     rdi, PROCESS_REGION_CREATE or PROCESS_REGION_WRITE
        ja      app_h_process.invalid
        mov     rax, [r12 + CPU_FRAME_R10]
        cmp     rax, MM_LARGE_REGION_BYTES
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
        cmp     dword [r13 + APP_SIZED_REGION_REFS], 0
        jne     .occupied
        cmp     r15d, -1
        cmove   r15d, ebx
        jmp     .next
.occupied:
        test    rsi, rsi
        jz      .name
        cmp     [r13 + APP_SIZED_REGION_KEY], rsi
        je      .existing
        jmp     .next
.name:
        call    app_region_name_equal
        je      .named_existing
.next:
        inc     ebx
        add     r13, APP_SIZED_REGION_BYTES
        cmp     ebx, MM_NATIVE_REGION_SLOTS
        jb      .find
        test    rsi, rsi
        jnz     .create
        cmp     qword [r12 + CPU_FRAME_RDI], PROCESS_NAMED_REGION_CLOSE
        je      app_h_process.missing
        cmp     qword [r12 + CPU_FRAME_RDI], PROCESS_THREAD_REGION_CLOSE
        je      app_h_process.missing
        test    byte [r12 + CPU_FRAME_RDX], PROCESS_NAMED_REGION_CREATE or PROCESS_NAMED_REGION_OPEN_ALWAYS
        jz      app_h_process.missing
        mov     rax, [r12 + CPU_FRAME_R10]
        dec     rax
        cmp     rax, MM_LARGE_REGION_BYTES
        jae     app_h_process.invalid
        mov     edi, PROCESS_REGION_CREATE or PROCESS_REGION_WRITE
.create:
        test    edi, PROCESS_REGION_CREATE
        jz      app_h_process.missing
        cmp     r15d, -1
        je      .nomem
        mov     ebx, r15d
        call    app_sized_region_slot
        mov     eax, [r12 + CPU_FRAME_R10]
        mov     [r13 + APP_SIZED_REGION_LENGTH], eax
        call    app_sized_region_address
        jmp     .map_start
.named_existing:
        mov     ecx, ebx
        cmp     qword [r12 + CPU_FRAME_RDI], PROCESS_NAMED_REGION_CLOSE
        je      app_sized_region_close.by_index
        cmp     qword [r12 + CPU_FRAME_RDI], PROCESS_THREAD_REGION_CLOSE
        je      app_sized_region_close.by_index
        test    byte [r12 + CPU_FRAME_RDX], PROCESS_NAMED_REGION_CREATE
        jnz     .exists
        ; An existing named region determines its own size.
        xor     eax, eax
        mov     rcx, [rbp + task_pid]
        cmp     [r13 + APP_SIZED_REGION_OWNER], rcx
        jne     .peer
        or      edi, PROCESS_REGION_WRITE
        jmp     .open
.peer:
        test    edi, PROCESS_REGION_WRITE
        jz      .open
        test    byte [r13 + APP_SIZED_REGION_FLAGS], PROCESS_NAMED_REGION_WRITE
        jz      .denied
        jmp     .open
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
        jnc     .map_start
        test    edi, PROCESS_REGION_WRITE
        jz      .opened
        mov     rcx, r14
        mov     edx, 1
        mov     r8d, 1
        call    app_check_range
        test    eax, eax
        jnz     .denied
        jmp     .opened
.map_start:
        xor     r15d, r15d
.map:
        test    edi, PROCESS_REGION_CREATE
        jz      .existing_frame
        test    r15d,511
        jnz     .allocate
        call    pmm_alloc_ram
        test    eax,eax
        jnz     .rollback
        mov     ecx,r15d
        shr     ecx,9
        shr     rdx,MM_PAGE_SHIFT
        mov     [r13+APP_SIZED_REGION_LEAVES+rcx*4],edx
.allocate:
        call    pmm_alloc_user
        test    eax,eax
        jnz     .rollback
.existing_frame:
        mov     ecx,r15d
        shr     ecx,9
        mov     r8d,[r13+APP_SIZED_REGION_LEAVES+rcx*4]
        mm_index_alias r8,r9
        mov     ecx,r15d
        and     ecx,511
        test    edi,PROCESS_REGION_CREATE
        jz      .reuse
        mov     [r8+rcx*8],rdx
        jmp     .install_frame
.reuse:
        mov     rdx,[r8+rcx*8]
.install_frame:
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
        ; A recycled numeric slot cannot inherit its former name or
        ; the peer-write permission of a previous named allocation.
        mov     byte [r13 + APP_SIZED_REGION_NAME], 0
        mov     byte [r13 + APP_SIZED_REGION_FLAGS], 0
        test    rsi, rsi
        jnz     .mapped
        mov     al, [r12 + CPU_FRAME_RDX]
        mov     [r13 + APP_SIZED_REGION_FLAGS], al
        call    app_region_set_name
.mapped:
        inc     dword [r13 + APP_SIZED_REGION_REFS]
        bts     dword [rbp + task_shared_regions], ebx
.opened:
        mov     eax, [r13 + APP_SIZED_REGION_LENGTH]
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_THREAD_REGION_OPEN
        je      .thread_ref
        bts     dword [rbp+task_process_regions],ebx
        jmp     .result
.thread_ref:
        mov     rcx,[app_thread_running]
        cmp     dword [rcx+thread_region_refs+rbx*4],-1
        je      .overflow
        inc     dword [rcx+thread_region_refs+rbx*4]
        test    edi,PROCESS_REGION_CREATE
        jz      .result
        xor     eax,eax                 ; distinguish OPEN_ALWAYS creation
.result:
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
.overflow:
        mov     eax,FS_EOVERFLOW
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
        mov     rcx,[r12+CPU_FRAME_RSI]
        mov     rax,MM_LARGE_REGION_BASE
        cmp     rcx,rax
        jb      .compact
        sub     rcx,rax
        test    ecx,(1 shl MM_LARGE_REGION_SHIFT)-1
        jnz     app_h_process.invalid
        shr     rcx,MM_LARGE_REGION_SHIFT
        cmp     rcx,MM_NATIVE_REGION_SLOTS
        jae     app_h_process.invalid
        jmp     .address
.compact:
        mov     rax, MM_NATIVE_REGION_BASE
        sub     rcx, rax
        cmp     rcx, MM_NATIVE_REGION_SLOTS * MM_NATIVE_REGION_BYTES
        jae     app_h_process.invalid
        test    ecx, MM_NATIVE_REGION_BYTES - 1
        jnz     app_h_process.invalid
        shr     ecx, MM_NATIVE_REGION_LOG2
.address:
        ; A stale compact base may name a slot that now holds a large
        ; object, or vice versa. Never drop a reference via the wrong VA.
        bt      dword [rbp+task_shared_regions],ecx
        jnc     app_h_process.missing
        mov     ebx,ecx
        call    app_sized_region_slot
        cmp     r14,[r12+CPU_FRAME_RSI]
        jne     app_h_process.invalid
.by_index:
        mov     ebx,ecx
        cmp     qword [r12+CPU_FRAME_RDI],PROCESS_THREAD_REGION_CLOSE
        je      .thread
        btr     dword [rbp+task_process_regions],ebx
        jnc     app_h_process.missing
        call    app_region_drop_unused
        test    eax,eax
        jz      app_h_process.ok
        bts     dword [rbp+task_process_regions],ebx
        jmp     app_h_process.signed
.thread:
        mov     r13,[app_thread_running]
        cmp     dword [r13+thread_region_refs+rbx*4],0
        je      app_h_process.missing
        dec     dword [r13+thread_region_refs+rbx*4]
        jnz     app_h_process.ok
        call    app_region_drop_unused
        test    eax,eax
        jz      app_h_process.ok
        inc     dword [r13+thread_region_refs+rbx*4]
        jmp     app_h_process.signed

; EBX = installed region. The physical object's REFS counts process
; mappings. Within a mapping all opens must be released independently.
app_region_drop_unused:
        bt      dword [rbp+task_process_regions],ebx
        jc      .kept
        lea     rdx,[rbp+task_threads+thread_region_refs+rbx*4]
        mov     ecx,APP_THREAD_LIMIT
.next:
        cmp     dword [rdx],0
        jne     .kept
        add     rdx,THREAD_SIZE
        dec     ecx
        jnz     .next
        mov     ecx,ebx
        jmp     app_sized_region_unmap
.kept:
        xor     eax,eax
        ret

; RCX = retiring worker of process RBP. A foreign terminator may be
; the only runnable thread, so do not defer final release until the
; victim process next runs. Quiesce its APs and switch only CR3 while
; retiring mappings. No user buffers or projected file state are used.
app_thread_regions_release:
        app_enter
        mov     r13,rcx
        lea     rdi,[r13+thread_region_refs]
        mov     ecx,MM_NATIVE_REGION_SLOTS
        xor     eax,eax
        cld
        repe scasd
        je      .done
        call    app_smp_quiesce
        test    eax,eax
        jnz     .done
        mov     r15,cr3
        cmp     rbp,[app_task_running]
        je      .active
        call    app_task_install_domain
.active:
        xor     ebx,ebx
.next:
        mov     r14d,[r13+thread_region_refs+rbx*4]
        test    r14d,r14d
        jz      .skip
        mov     dword [r13+thread_region_refs+rbx*4],0
        call    app_region_drop_unused
        test    eax,eax
        jnz     .failed
.skip:
        inc     ebx
        cmp     ebx,MM_NATIVE_REGION_SLOTS
        jb      .next
        xor     eax,eax
        jmp     .restore
.failed:
        mov     [r13+thread_region_refs+rbx*4],r14d
.restore:
        cmp     rbp,[app_task_running]
        je      .done
        mov     cr3,r15
.done:
        app_leave
        ret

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
app_sized_region_address:
        cmp     dword [r13+APP_SIZED_REGION_LENGTH],MM_NATIVE_REGION_BYTES
        jbe     .compact
        mov     r14,MM_LARGE_REGION_BASE
        mov     eax,ebx
        shl     rax,MM_LARGE_REGION_SHIFT
        add     r14,rax
        ret
.compact:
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
        mov     [rsp + 32], rcx
        call    vmm_unmap_user_page
        test    eax, eax
        jz      .unmapped
        cmp     eax, MM_ENOENT
        jne     .out
.unmapped:
        mov     rdx, [rsp + 32]
        call    app_futex_cancel_page
        jmp     .next
.done:
        xor     eax, eax
.out:
        add     rsp, 40
        ret

; Only a contiguous prefix can exist. A zeroed leaf also records the
; last frame allocated before a mapping failed. Do not scan the requested
; size on rollback, which can be much larger than the available pool.
app_sized_region_free_frames:
        app_enter
        xor     ebx,ebx
.leaf:
        mov     r14d,[r13+APP_SIZED_REGION_LEAVES+rbx*4]
        test    r14d,r14d
        jz      .done
        mm_index_alias r14,rax
        xor     r15d,r15d
.frame:
        mov     rcx,[r14+r15*8]
        test    rcx,rcx
        jz      .drop
        call    pmm_free_user
        test    eax,eax
        jnz     .out
        inc     r15d
        cmp     r15d,512
        jb      .frame
.drop:
        mov     rcx,r14
        call    pmm_free_alias
        test    eax,eax
        jnz     .out
        mov     dword [r13+APP_SIZED_REGION_LEAVES+rbx*4],0
        inc     ebx
        cmp     ebx,APP_SIZED_REGION_DIR_COUNT
        jb      .leaf
.done:
        mov     qword [r13+APP_SIZED_REGION_KEY],0
        mov     qword [r13+APP_SIZED_REGION_OWNER],0
        mov     dword [r13+APP_SIZED_REGION_LENGTH],0
        xor     eax,eax
.out:
        app_leave
        ret
