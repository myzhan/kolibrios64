; Overwrite allocated data without changing the file length, allocation or
; index records. Enable it only on a clean, non-hibernated volume.
NTFS_RESTART_CLEAN = 2
NTFS_LOG_NO_CLIENT = 0xffff

fs_ntfs_probe_write:
        fs_enter
        cmp     byte [fs_ntfs_mft_mirror_used],0
        jne     .out
        call    blk_can_flush
        test    eax,eax
        jz      .out
        call    fs_ntfs_volume_state
        test    eax,eax
        jnz     .out
        ; A historical NT4 or chkdsk marker does not require recovery.
        test    edx,not NTFS_VOLUME_ACCEPTED_FLAGS
        jnz     .out
        call    fs_ntfs_log_is_clean
        test    eax,eax
        jnz     .out
        lea     rcx,[fs_ntfs_hibernation_name]
        call    fs_stream_resolve
        cmp     eax,FS_ENOENT
        je      .enable
        test    eax,eax
        jnz     .out
        cmp     qword [fs_stream_object_bytes],4096
        jb      .out
        mov     rcx,[fs_stream_object_id]
        lea     rdx,[fs_ntfs_log_page]
        mov     r8d,4096
        xor     r9d,r9d
        call    fs_ntfs_read_file
        test    eax,eax
        jnz     .out
        mov     eax,[fs_ntfs_log_page]
        or      eax,0x20202020
        cmp     eax,'hibr'
        je      .out
.enable:
        mov     qword [fs_ntfs_writable],1
.out:
        fs_leave
        ret

fs_ntfs_hibernation_name db '/hiberfil.sys',0

; Validate both restart pages and use the newest checkpoint state.
fs_ntfs_log_is_clean:
        fs_enter
        mov     ecx,NTFS_LOG_FILE
        lea     rdx,[fs_ntfs_record]
        call    fs_ntfs_get_record
        test    eax,eax
        jnz     .out
        mov     ecx,NTFS_LOG_FILE
        mov     r8d,1
        call    fs_ntfs_file_data
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        cmp     byte [rdx+8],1
        jne     .invalid
        cmp     word [rdx+12],0
        jne     .invalid
        mov     rbx,rdx
        mov     rcx,rbx
        lea     rdx,[fs_ntfs_log_page]
        mov     r8d,512
        xor     r9d,r9d
        call    .read
        test    eax,eax
        jnz     .out
        cmp     dword [fs_ntfs_log_page],-1
        je      .empty_log
        cmp     dword [fs_ntfs_log_page],'RSTR'
        jne     .invalid
        mov     r12d,[fs_ntfs_log_page+16]
        cmp     r12d,512
        jb      .invalid
        cmp     r12d,NTFS_MAX_RECORD
        ja      .invalid
        lea     eax,[r12-1]
        test    r12d,eax
        jnz     .invalid
        lea     rax,[r12*2]
        cmp     rax,[rbx+56]
        ja      .invalid
        xor     r13d,r13d
.page:
        mov     rcx,rbx
        lea     rdx,[fs_ntfs_log_page]
        mov     r8d,r12d
        mov     r9,r13
        call    .read
        test    eax,eax
        jnz     .out
        lea     r14,[fs_ntfs_log_page]
        cmp     dword [r14],'RSTR'
        jne     .invalid
        cmp     dword [r14+26],0x00010001 ; restart page version 1.1
        jne     .invalid
        cmp     word [r14+4],30
        jb      .invalid
        cmp     [r14+16],r12d
        jne     .invalid
        mov     eax,[r14+20]
        cmp     eax,512
        jb      .invalid
        cmp     eax,NTFS_MAX_RECORD
        ja      .invalid
        lea     edx,[rax-1]
        test    eax,edx
        jnz     .invalid
        mov     rcx,r14
        mov     edx,r12d
        call    fs_ntfs_fixup
        test    eax,eax
        jnz     .out
        movzx   ecx,word [r14+24]      ; restart area offset
        movzx   eax,word [r14+4]
        movzx   edx,word [r14+6]
        lea     eax,[rax+rdx*2]
        cmp     ecx,eax
        jb      .invalid
        test    ecx,7
        jnz     .invalid
        lea     eax,[rcx+40]
        cmp     eax,510
        ja      .invalid
        lea     rsi,[r14+rcx]
        movzx   eax,word [rsi+20]      ; restart area length
        cmp     eax,40
        jb      .invalid
        add     eax,ecx
        cmp     eax,r12d
        ja      .invalid
        movzx   eax,word [rsi+12]      ; active client list
        mov     edx,1
        cmp     eax,NTFS_LOG_NO_CLIENT
        je      .checkpoint
        cmp     ax,[rsi+8]
        jae     .invalid
        xor     edx,edx
        test    word [rsi+14],NTFS_RESTART_CLEAN
        setnz   dl
.checkpoint:
        mov     rax,[rsi]
        test    r13,r13
        jnz     .compare
        mov     r15,rax
        mov     ebp,edx
        mov     r13,r12
        jmp     .page
.compare:
        cmp     rax,r15
        jb      .done
        cmova   ebp,edx
        jne     .done
        and     ebp,edx
.done:
        test    ebp,ebp
        jz      .invalid
.clean:
        xor     eax,eax
        jmp     .out
.empty_log:
        ; A cleared journal has no restart signature. Inspect every
        ; possible restart-page position, including a second page whose
        ; size cannot be read from an erased first header.
        mov     r12,[rbx+48]
        cmp     r12,[rbx+56]
        jne     .invalid
        test    r12,r12
        js      .invalid
        test    r12d,511
        jnz     .invalid
        cmp     r12,1024
        jb      .invalid
        xor     r13d,r13d
.empty_page:
        lea     rdi,[fs_ntfs_log_page]
        mov     ecx,512/8
        mov     rax,-1
        repe    scasq
        jne     .invalid
        test    r13,r13
        mov     eax,256
        cmovz   r13,rax
        shl     r13,1
        lea     rax,[r13+512]
        cmp     rax,r12
        ja      .clean
        mov     rcx,rbx
        lea     rdx,[fs_ntfs_log_page]
        mov     r8d,512
        mov     r9,r13
        call    .read
        test    eax,eax
        jz      .empty_page
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret
.read:
        xor     r10d,r10d
        cmp     dword [fs_ntfs_list_bytes],0
        mov     eax,NTFS_DATA
        cmovne  r10d,eax
        jmp     fs_ntfs_attr_read_listed

; RCX path, RDX input, R8 count, R9 offset. RDX returns accepted bytes.
fs_ntfs_write_at:
        fs_enter
        sub     rsp,64
        mov     [rsp+80],rcx           ; retain the local path if the write grows it
        mov     r12,rdx
        mov     r13,r8
        mov     r14,r9
        mov     qword [rsp+32],0
        mov     qword [rsp+64],0       ; new initialized length, if it changes
        cmp     qword [fs_ntfs_writable],0
        je      .denied
        cmp     byte [fs_write_failed],0
        jne     .invalid
        test    r13,r13
        jnz     .resolve
        call    fs_ntfs_touch_current
        jmp     .out
.resolve:
        call    fs_stream_resolve
        test    eax,eax
        jnz     .out
        cmp     byte [fs_ntfs_mft_mirror_used],0
        jne     .denied
        test    byte [fs_ent_buf+11],FS_ATTR_READ_ONLY or FS_ATTR_DIRECTORY
        jnz     .denied
        mov     r15,[fs_stream_object_id]
        mov     rax,r15
        shl     rax,16
        cmp     rax,NTFS_FIRST_USER shl 16
        jb      .denied
        mov     rax,-1                 ; NTFS descriptors pin by reference
        xor     ecx,ecx
        xor     r8d,r8d
        mov     r9,r15
        mov     r10d,[fs_active_volume]
        call    fs_check_entry_access
        test    eax,eax
        jnz     .out
        mov     rcx,r15
        mov     r8d,1
        call    fs_ntfs_file_data
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .unsupported
        mov     rax,[fs_ntfs_selected_ref]
        mov     [rsp+56],rax
        mov     rbx,rdx
        mov     rcx,rdx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        mov     rax,r14
        add     rax,r13
        jc      .range
        cmp     rax,rdx
        ja      .extend
        test    word [rbx+12],0x40ff
        jnz     .unsupported
        test    r8,r8
        jnz     .resident
        cmp     rax,[rbx+56]
        jbe     .preflight_data
        mov     [rsp+64],rax
        mov     rax,[rbx+56]
        mov     [rsp+72],rax

.preflight_data:
        ; Walk the full request before changing any sectors. An
        ; unallocated run must be filled through allocation, not overwrite.
        mov     [rsp+40],r14
        mov     rbp,r13
        xor     r10d,r10d
        cmp     dword [fs_ntfs_list_bytes],0
        mov     eax,NTFS_DATA
        cmovne  r10d,eax
        mov     [rsp+48],r10d
.preflight:
        call    .map
        test    eax,eax
        jnz     .out
        cmp     rdx,-1
        je      .unsupported
        add     [rsp+40],r8
        sub     rbp,r8
        jnz     .preflight
        cmp     qword [rsp+64],0
        je      .write_start

        mov     rbp,r14
        sub     rbp,[rsp+72]
        jbe     .mark_dirty
        mov     rax,[rsp+72]
        mov     [rsp+40],rax
.preflight_gap:
        call    .map
        test    eax,eax
        jnz     .out
        add     [rsp+40],r8
        sub     rbp,r8
        jnz     .preflight_gap
.mark_dirty:
        mov     ecx,1
        call    fs_ntfs_set_dirty
        test    eax,eax
        jnz     .out
        mov     rbp,r14
        sub     rbp,[rsp+72]
        jbe     .write_start
        mov     rax,[rsp+72]
        mov     [rsp+40],rax
.zero_gap:
        call    .map
        test    eax,eax
        jnz     .io_failure
        cmp     rdx,-1
        je      .skip_hole
        mov     rcx,rdx
        lea     rdx,[fs_ntfs_zeroes]
        mov     eax,4096
        cmp     r8,rax
        cmova   r8,rax
        call    fs_ntfs_bytes_write
        test    eax,eax
        jnz     .io_failure
        mov     r8,rdx
.skip_hole:
        add     [rsp+40],r8
        sub     rbp,r8
        jnz     .zero_gap
.write_start:
        mov     [rsp+40],r14
        mov     rbp,r13
.write:
        call    .map
        test    eax,eax
        jnz     .io_failure
        cmp     rdx,-1
        je      .io_failure
        mov     rcx,rdx
        mov     rdx,r12
        call    fs_ntfs_bytes_write
        add     [rsp+32],rdx
        test    eax,eax
        jnz     .io_failure
        add     r12,rdx
        add     [rsp+40],rdx
        sub     rbp,rdx
        jnz     .write
        cmp     qword [rsp+64],0
        je      .flush
        ; Do not expose initialized bytes until data and zeroed gaps are durable.
        call    blk_flush
        test    eax,eax
        jnz     .io_failure
        mov     rax,[rsp+64]
        mov     [rbx+56],rax
        call    .publish_record
        test    eax,eax
        jnz     .io_failure
        jmp     .metadata_flush

.resident:
        lea     rbp,[r8+r14]
        mov     ecx,1
        call    fs_ntfs_set_dirty
        test    eax,eax
        jnz     .out
        mov     rdi,rbp
        mov     rsi,r12
        mov     rcx,r13
        rep     movsb
        call    .publish_record
        test    eax,eax
        jnz     .io_failure
        mov     [rsp+32],r13
.metadata_flush:
        call    blk_flush
        test    eax,eax
        jnz     .io_failure
        mov     qword [rsp+64],0
        xor     ecx,ecx
        call    fs_ntfs_set_dirty
        test    eax,eax
        jnz     .io_failure
        jmp     .out
.publish_record:
        ; The attribute may live in the base FILE record or in an extension.
        lea     rdx,[fs_ntfs_record]
        cmp     rbx,rdx
        jb      .extension
        lea     rax,[rdx+NTFS_MAX_RECORD]
        cmp     rbx,rax
        jb      .record
.extension:
        lea     rdx,[fs_ntfs_data_first]
.record:
        mov     rcx,[rsp+64]
        jmp     fs_ntfs_commit_record
.flush:
        call    blk_flush
        test    eax,eax
        jnz     .io_failure
        xor     eax,eax
        jmp     .out
.io_failure:
        mov     byte [fs_write_failed],1
        cmp     qword [rsp+64],0
        je      .invalid
        ; An unpublished initialized length hides all newly initialized bytes.
        xor     eax,eax
        mov     rdx,[rsp+72]
        sub     rdx,r14
        cmovb   rdx,rax
        cmp     [rsp+32],rdx
        jbe     .invalid
        mov     [rsp+32],rdx
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.denied:
        mov     eax,FS_EPERM
        jmp     .out
.range:
        mov     eax,FS_EOVERFLOW
        jmp     .out
.extend:
        mov     rcx,[rsp+80]
        mov     rdx,r12
        mov     r8,r13
        mov     r9,r14
        call    fs_ntfs_extend_write
        mov     [rsp+32],rdx
        cmp     eax,FS_ENOTSUP
        je      .range                ; this file cannot grow through write-at
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        mov     rdx,[rsp+32]
        add     rsp,64
        fs_leave
        ret
.map:
        mov     rcx,rbx
        mov     rdx,[rsp+48]
        mov     r8,rbp
        mov     r10d,[rsp+56]
        jmp     fs_ntfs_map_bytes

; RCX data attribute, RDX logical byte offset, R8 maximum length, R10D
; attribute-list selector. Return the physical offset (or -1 for a hole)
; and contiguous byte count in RDX/R8.
fs_ntfs_map_bytes:
        fs_enter
        mov     rbx,rcx
        mov     r12,rdx
        mov     r13,r8
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        shr     rdx,cl
        mov     rcx,rbx
        call    fs_ntfs_attr_map
        test    eax,eax
        jnz     .map_result
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        shl     r8,cl
        mov     eax,1
        shl     eax,cl
        dec     eax
        and     eax,r12d
        cmp     rdx,-1
        je      .run_length
        shl     rdx,cl
        add     rdx,rax
.run_length:
        sub     r8,rax
        cmp     r8,r13
        cmova   r8,r13
        xor     eax,eax
.map_result:
        fs_leave
        ret

; RCX = staged unnamed data extent, RDX = offset, R8 = source (zero to
; zero-fill), R9 = count. Used after all new runs are reserved. RDX reports
; the bytes written before the first I/O failure.
fs_ntfs_write_mapped:
        fs_enter
        mov     rbx,rcx
        mov     r12,rdx
        mov     r13,r8
        mov     r14,r9
        xor     r15d,r15d
.next:
        test    r14,r14
        jz      .done
        mov     rcx,rbx
        mov     rdx,r12
        mov     r8,r14
        xor     r10d,r10d
        call    fs_ntfs_map_bytes
        test    eax,eax
        jnz     .out
        cmp     rdx,-1
        je      .invalid
        mov     rcx,rdx
        mov     rdx,r13
        test    rdx,rdx
        jnz     .write
        lea     rdx,[fs_ntfs_zeroes]
        mov     eax,4096
        cmp     r8,rax
        cmova   r8,rax
.write:
        call    fs_ntfs_bytes_write
        add     r15,rdx
        test    eax,eax
        jnz     .out
        add     r12,rdx
        test    r13,r13
        lea     rax,[r13+rdx]
        cmovnz  r13,rax
        sub     r14,rdx
        jmp     .next
.done:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        mov     rdx,r15
        fs_leave
        ret

fs_ntfs_zeroes db 4096 dup 0

fs_ntfs_bytes_write:
        mov     r10,[fs_ntfs_base]
        jmp     fs_volume_store_bytes

; Rebuild the fixup words with a fresh marker so mixed old and new sectors
; are detected when a record write is interrupted.
fs_ntfs_restore_write_fixups:
        mov     r8d,edx
        shr     r8d,9
        movzx   eax,word [rcx+4]
        lea     r9,[rcx+rax]
        mov     ax,[r9]
        inc     ax
        jz      .reset_marker
        cmp     ax,0xffff
        jne     .marker
.reset_marker:
        mov     ax,1
.marker:
        mov     [r9],ax
        lea     rdx,[rcx+510]
.next:
        add     r9,2
        mov     r10w,[rdx]
        mov     [r9],r10w
        mov     [rdx],ax
        add     rdx,512
        dec     r8d
        jnz     .next
        ret
