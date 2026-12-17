; Protect multi-sector metadata writes with the on-disk volume dirty bit.
; Only the operation which sets the bit may clear it after flushing data.
NTFS_MFT_MIRROR = 1
NTFS_VOLUME_DIRTY = 1
NTFS_VOLUME_ACCEPTED_FLAGS = 0x0008 or 0x8000

; EDX = agreed $Volume flags, R8 = mirror record byte offset, EAX = status.
; Leave the primary $Volume record in fs_ntfs_log_page. The selected user
; record and its attribute-list scratch remain available to the caller.
fs_ntfs_volume_state:
        fs_enter
        mov     ecx,NTFS_MFT_MIRROR
        lea     rdx,[fs_ntfs_log_page]
        call    fs_ntfs_get_record
        test    eax,eax
        jnz     .out
        lea     rcx,[fs_ntfs_log_page]
        mov     edx,NTFS_DATA
        xor     r8d,r8d
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     rbx,rdx
        cmp     byte [rbx+8],1
        jne     .invalid
        cmp     word [rbx+12],0
        jne     .invalid
        mov     r12d,[fs_ntfs_record_bytes]
        lea     r13,[r12*(NTFS_VOLUME+1)]
        cmp     [rbx+48],r13
        jb      .invalid
        cmp     [rbx+56],r13
        jb      .invalid
        mov     rcx,rbx
        xor     edx,edx
        call    fs_ntfs_map_run
        test    eax,eax
        jnz     .out
        cmp     rdx,-1
        je      .invalid
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        shl     r8,cl
        cmp     r8,r13
        jb      .invalid
        shl     rdx,cl
        cmp     rdx,[fs_ntfs_mirror_offset]
        jne     .invalid
        sub     r13,r12
        add     r13,rdx

        mov     rcx,r13
        lea     rdx,[fs_ntfs_index]
        mov     r8,r12
        call    fs_ntfs_bytes_read
        test    eax,eax
        jnz     .out
        lea     rcx,[fs_ntfs_index]
        call    fs_ntfs_check_record
        test    eax,eax
        jnz     .out
        test    word [fs_ntfs_index+22],2
        jnz     .invalid
        cmp     qword [fs_ntfs_index+32],0
        jne     .invalid
        lea     rcx,[fs_ntfs_index]
        call    fs_ntfs_volume_info
        test    eax,eax
        jnz     .out
        mov     r14d,edx
        mov     r15w,[fs_ntfs_index+16]

        mov     ecx,NTFS_VOLUME
        lea     rdx,[fs_ntfs_log_page]
        call    fs_ntfs_get_record
        test    eax,eax
        jnz     .out
        test    word [fs_ntfs_log_page+22],2
        jnz     .invalid
        cmp     r15w,[fs_ntfs_log_page+16]
        jne     .invalid
        lea     rcx,[fs_ntfs_log_page]
        call    fs_ntfs_volume_info
        test    eax,eax
        jnz     .out
        cmp     edx,r14d
        jne     .invalid
        mov     r8,r13
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX = a validated $Volume record. EDX = flags, R9 = their address.
fs_ntfs_volume_info:
        sub     rsp,40
        mov     edx,NTFS_VOLUME_INFO
        xor     r8d,r8d
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     rcx,rdx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        test    r8,r8
        jz      .invalid
        cmp     rdx,12
        jb      .invalid
        cmp     byte [r8+8],3
        jne     .invalid
        cmp     byte [r8+9],1
        ja      .invalid
        lea     r9,[r8+10]
        movzx   edx,word [r9]
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,40
        ret

; ECX = 1 to begin with a clean volume, 0 to finish a dirty operation.
; On begin the primary marker is written first. On finish the primary
; marker is cleared only after the mirror clear has been flushed.
fs_ntfs_set_dirty:
        mov     qword [fs_ntfs_live_dir],0
        fs_enter
        mov     r12d,ecx
        call    fs_ntfs_volume_state
        test    eax,eax
        jnz     .out
        mov     r13,r8
        mov     r14d,edx
        test    r14d,not (NTFS_VOLUME_ACCEPTED_FLAGS or NTFS_VOLUME_DIRTY)
        jnz     .invalid
        mov     eax,r14d
        and     eax,NTFS_VOLUME_DIRTY
        cmp     eax,r12d
        je      .invalid
        xor     word [r9],NTFS_VOLUME_DIRTY
        lea     rcx,[fs_ntfs_log_page]
        mov     edx,[fs_ntfs_record_bytes]
        call    fs_ntfs_restore_write_fixups
        test    r12d,r12d
        jz      .clear
        call    .primary
        test    eax,eax
        jnz     .failed
        call    .mirror
        jmp     .flush
.clear:
        call    .mirror
        test    eax,eax
        jnz     .failed
        call    blk_flush
        test    eax,eax
        jnz     .failed
        call    .primary
.flush:
        test    eax,eax
        jnz     .failed
        call    blk_flush
        test    eax,eax
        jz      .out
.failed:
        mov     byte [fs_write_failed],1
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret
.primary:
        mov     r8d,[fs_ntfs_record_bytes]
        imul    rcx,r8,NTFS_VOLUME
        lea     rdx,[fs_ntfs_log_page]
        jmp     fs_ntfs_mft_write
.mirror:
        mov     rcx,r13
        lea     rdx,[fs_ntfs_log_page]
        mov     r8d,[fs_ntfs_record_bytes]
        jmp     fs_ntfs_bytes_write

; RCX = validated record reference, RDX = staged, deprotected FILE record.
fs_ntfs_commit_record:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        mov     rcx,rdx
        mov     edx,[fs_ntfs_record_bytes]
        call    fs_ntfs_restore_write_fixups
        shl     r12,16
        shr     r12,16
        mov     r8d,[fs_ntfs_record_bytes]
        mov     rcx,r12
        imul    rcx,r8
        mov     rdx,r13
        call    fs_ntfs_mft_write
        fs_leave
        ret
