; Runtime FAT32 temporary disks use independent, stable volume slots.
TMPDISK_MIN_MIB = 33
TMPDISK_MAX_MIB = 1024
TMPDISK_RESERVED = 32
TMPDISK_SECTORS_MIB = 2048

; ECX = ID, EDX = logical size in MiB. Called only within the serialized kernel.
fs_tmpdisk_create:
        fs_enter
        mov     r12d, ecx
        cmp     r12d, TMPDISK_COUNT
        jae     .invalid
        cmp     edx, TMPDISK_MIN_MIB
        jb      .invalid
        cmp     edx, TMPDISK_MAX_MIB
        ja      .invalid
        bt      dword [tmpdisk_present], r12d
        jc      .exists
        mov     r14d, edx
        shl     r14d, 11
        call    pmm_alloc_page
        test    eax, eax
        jnz     .out
        mov     [tmpdisk_roots+r12*8], rdx

        lea     ebp, [r12+BLK_MAX_MEDIA]
        imul    eax, ebp, BLK_MEDIUM_BYTES
        lea     rbx, [blk_media+rax]
        mov     qword [rbx+BLK_MEDIUM_READY], 1
        lea     rax, [blk_tmpdisk_read]
        mov     [rbx+BLK_MEDIUM_READ], rax
        lea     rax, [blk_tmpdisk_write]
        mov     [rbx+BLK_MEDIUM_WRITE], rax
        mov     [rbx+BLK_MEDIUM_CAPACITY], r14
        mov     byte [rbx+BLK_MEDIUM_READONLY], 0
        lea     r13d, [r12+FS_MAX_VOLUMES]
        mov     [fs_volume_medium+r13], bpl
        mov     r15d, [fs_active_volume]
        mov     eax, r13d
        call    fs_select_volume
        mov     ecx, r14d
        mov     edx, r12d
        call    fs_tmpdisk_format
        test    eax, eax
        jnz     .rollback
        xor     ecx, ecx
        mov     rdx, r14
        call    fs_mount_at
        test    eax, eax
        jnz     .rollback
        mov     eax, r13d
        call    fs_store_geometry
        bts     dword [tmpdisk_present], r12d
        mov     eax, r15d
        call    fs_select_volume
        inc     qword [fs_media_generation]
        xor     eax, eax
        jmp     .out
.rollback:
        mov     r14d, eax
        mov     eax, r15d
        call    fs_select_volume
        mov     ecx, r12d
        call    fs_tmpdisk_reset_slot
        mov     eax, r14d
        jmp     .out
.invalid:
        mov     eax, FS_EINVAL
        jmp     .out
.exists:
        mov     eax, FS_EEXIST
.out:
        fs_leave
        ret

; ECX = sectors, EDX = device ID. All sectors except the formatter's
; metadata remain unallocated and implicitly zero.
fs_tmpdisk_format:
        fs_enter
        sub     rsp, FS_SECTOR_SIZE
        mov     r13d, ecx
        mov     r14d, edx
        lea     ebx, [rcx-TMPDISK_RESERVED+2+127]
        shr     ebx, 7                  ; enough entries even before deducting the FATs
        lea     r12, [rsp+32]
        mov     rdi, r12
        lea     rsi, [fs_tmpdisk_bpb]
        mov     ecx, FS_SECTOR_SIZE/8
        cld
        rep     movsq
        mov     [r12+FS_BPB_TOTAL32], r13d
        mov     [r12+FS_BPB_SPF], ebx
        add     r14d, 4b360000h
        mov     [r12+67], r14d
        xor     ecx, ecx
        call    .write
        test    eax, eax
        jnz     .out
        mov     ecx, 6
        call    .write
        test    eax, eax
        jnz     .out

        call    .clear
        mov     dword [r12], 41615252h
        mov     dword [r12+484], 61417272h
        lea     eax, [rbx*2+TMPDISK_RESERVED+1]
        sub     r13d, eax
        mov     [r12+488], r13d
        mov     dword [r12+492], 3
        mov     dword [r12+508], 0aa550000h
        mov     ecx, 1
        call    .write
        test    eax, eax
        jnz     .out
        mov     ecx, 7
        call    .write
        test    eax, eax
        jnz     .out

        call    .clear
        mov     dword [r12], 0ffffff8h
        mov     dword [r12+4], 0fffffffh
        mov     dword [r12+8], 0fffffffh
        mov     ecx, TMPDISK_RESERVED
        call    .write
        test    eax, eax
        jnz     .out
        lea     ecx, [rbx+TMPDISK_RESERVED]
        call    .write
.out:
        add     rsp, FS_SECTOR_SIZE
        fs_leave
        ret
.write:
        mov     rdx, r12
        mov     r8d, 1
        jmp     blk_write
.clear:
        mov     rdi, r12
        xor     eax, eax
        mov     ecx, FS_SECTOR_SIZE/8
        rep     stosq
        ret

; Prevent a removed volume ID from ever being reused by a live descriptor
; or staged transaction. For the caller, the active fd table is authoritative.
; ECX = volume index, return EAX = 0 or FS_EBUSY.
fs_tmpdisk_busy:
        mov     r9d, ecx
        lea     rdx, [fs_fd_table]
        call    .descriptors
        test    eax, eax
        jnz     .out
        lea     r8, [app_task_slots]
        mov     r10d, APP_PROCESS_LIMIT
.task:
        cmp     byte [r8+task_status], APP_TASK_LIVE
        jne     .next
        cmp     byte [r8+task_tree_live],0
        je      .stream
        cmp     r9d,[r8+task_tree_target]
        je      .busy
        cmp     r9d,[r8+task_tree_source]
        je      .busy
.stream:
        cmp     byte [r8+task_fs_stream+FS_STREAM_PATH], 0
        je      .files
        cmp     [r8+task_fs_stream+FS_STREAM_VOLUME], r9b
        je      .busy
.files:
        cmp     r8, [app_task_running]
        je      .next
        lea     rdx, [r8+task_fds]
        call    .descriptors
        test    eax, eax
        jnz     .out
.next:
        add     r8, APP_TASK_SIZE
        dec     r10d
        jnz     .task
.out:
        ret
.descriptors:
        mov     ecx, FS_MAX_FDS
.fd:
        cmp     qword [rdx+FS_FD_IN_USE], 0
        je      .next_fd
        cmp     [rdx+FS_FD_VOLUME], r9b
        je      .busy
.next_fd:
        add     rdx, FS_FD_SIZE
        dec     ecx
        jnz     .fd
        xor     eax, eax
        ret
.busy:
        mov     eax, FS_EBUSY
        ret

; ECX = ID. Clear the assigned slots after switching off the medium.
fs_tmpdisk_reset_slot:
        fs_enter
        mov     ebp, ecx
        lea     ebx, [rcx+FS_MAX_VOLUMES]
        mov     byte [fs_volume_failed+rbx], 0
        mov     byte [fs_volume_hints_clear+rbx], 0
        mov     dword [fs_volume_scan+rbx*4], 2
        imul    eax, ebx, FS_VOLUME_GEOMETRY
        lea     rdi, [fs_volume_geometry+rax]
        mov     ecx, FS_VOLUME_GEOMETRY/8
        xor     eax, eax
        rep     stosq
        lea     eax, [rbp+BLK_MAX_MEDIA]
        imul    eax, BLK_MEDIUM_BYTES
        mov     qword [blk_media+rax+BLK_MEDIUM_READY], 0
        mov     qword [blk_media+rax+BLK_MEDIUM_READ], 0
        mov     qword [blk_media+rax+BLK_MEDIUM_WRITE], 0
        mov     qword [blk_media+rax+BLK_MEDIUM_CAPACITY], 0
        mov     ecx, ebp
        call    blk_tmpdisk_release
        xor     eax, eax
        fs_leave
        ret

fs_tmpdisk_remove:
        fs_enter
        mov     ebx, ecx
        cmp     ebx, TMPDISK_COUNT
        jae     .invalid
        bt      dword [tmpdisk_present], ebx
        jnc     .missing
        lea     ecx, [rbx+FS_MAX_VOLUMES]
        call    fs_tmpdisk_busy
        test    eax, eax
        jnz     .out
        ; The search can clobber ECX.
        lea     ecx, [rbx+FS_MAX_VOLUMES]
        cmp     ecx, [fs_active_volume]
        jne     .detached
        xor     eax, eax
        call    fs_select_volume
.detached:
        btr     dword [tmpdisk_present], ebx
        mov     ecx, ebx
        call    fs_tmpdisk_reset_slot
        inc     qword [fs_media_generation]
        jmp     .out
.invalid:
        mov     eax, FS_EINVAL
        jmp     .out
.missing:
        mov     eax, FS_ENOENT
.out:
        fs_leave
        ret

fs_tmpdisk_bpb:
        db 0ebh, 58h, 90h, 'KOLIBRI '
        dw FS_SECTOR_SIZE
        db 1
        dw TMPDISK_RESERVED
        db 2
        dw 0, 0
        db 0f8h
        dw 0, 63, 255
        dd 0, 0, 0
        dw 0, 0
        dd 2
        dw 1, 6
        db 12 dup 0
        db 80h, 0, 29h
        dd 0
        db 'KOLIBRI TMP', 'FAT32   '
        db FS_BPB_SIG-($-fs_tmpdisk_bpb) dup 0
        dw FS_BPB_SIG_VALUE
