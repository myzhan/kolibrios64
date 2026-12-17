; Publish new FILE records and entries in existing directory index leaves.
NTFS_NEW_DIRECTORY = 0x10000000
NTFS_NEW_ARCHIVE = 0x20

fs_ntfs_make_dir:
        mov     edx,NTFS_NEW_DIRECTORY
        xor     r8d,r8d
        jmp     fs_ntfs_create_node

; RCX local source on the selected volume, RDX local destination,
; R8D destination NTFS volume.
fs_ntfs_copy_replace:
        fs_enter
        mov     r12,rdx
        mov     ebx,r8d
        call    fs_open_local
        test    eax,eax
        jnz     .out
        mov     r13d,edx
        mov     eax,edx
        shl     eax,6
        lea     rsi,[fs_fd_table]
        add     rsi,rax
        mov     eax,FS_EPERM
        cmp     qword [rsi+FS_FD_IS_DIR],0
        jne     .close
        mov     r14,[rsi+FS_FD_SIZE_OFF]
        mov     eax,ebx
        call    fs_select_volume
        xor     r15d,r15d
        mov     rcx,r12
        call    fs_stream_resolve
        cmp     eax,FS_ENOENT
        je      .create
        test    eax,eax
        jnz     .close
        jmp     .replace
.create:
        mov     rcx,r12
        mov     edx,NTFS_NEW_ARCHIVE
        xor     r8d,r8d
        call    fs_ntfs_create_node
        test    eax,eax
        jnz     .close
        test    r14,r14
        jz      .close
        mov     r15d,1
.replace:
        mov     rcx,r12
        mov     rdx,r13
        mov     r8,r14
        call    fs_ntfs_replace_from_file
        test    eax,eax
        jz      .close
        test    r15d,r15d
        jz      .close
        cmp     byte [fs_write_failed],0
        jne     .close
        mov     ebx,eax
        mov     rcx,r12
        xor     edx,edx
        call    fs_ntfs_delete           ; remove an unused new name after preflight failure
        test    eax,eax
        cmovz   eax,ebx
.close:
        mov     ebx,eax
        mov     ecx,r13d
        call    fs_close
        mov     eax,ebx
.out:
        fs_leave
        ret

; RCX path, RDX data, R8 length, R9D write mode.
fs_ntfs_write_file:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        mov     r14,r8
        mov     r15d,r9d
        call    fs_stream_resolve
        cmp     eax,FS_ENOENT
        je      .create
        test    eax,eax
        jnz     .out
        mov     eax,FS_EEXIST
        cmp     r15d,1
        je      .out
        test    r15d,r15d
        jz      .replace
        mov     eax,FS_EPERM
        cmp     r15d,2
        jne     .out
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY or FS_ATTR_READ_ONLY
        jnz     .out
        mov     r9,[fs_stream_object_bytes]
        jmp     .write
.replace:
        mov     rcx,r12
        mov     rdx,r13
        mov     r8,r14
        call    fs_ntfs_replace_file
        jmp     .out
.create:
        mov     rcx,r12
        mov     edx,NTFS_NEW_ARCHIVE
        xor     r8d,r8d
        call    fs_ntfs_create_node
        test    eax,eax
        jnz     .out
        xor     r9d,r9d
.write:
        test    r14,r14
        jz      .empty
        mov     rcx,r12
        mov     rdx,r13
        mov     r8,r14
        call    fs_ntfs_write_at
        jmp     .out
.empty:
        xor     eax,eax
.out:
        fs_leave
        ret

; RCX destination, EDX FILE_NAME flags, R8 requested FILETIME or zero.
fs_ntfs_create_node:
        fs_enter
        sub     rsp,144
        mov     [rsp+32],edx
        mov     [rsp+88],r8
        cmp     qword [fs_ntfs_writable],0
        je      .denied
        cmp     byte [fs_write_failed],0
        jne     .invalid
        mov     r12,rcx
        xor     r13d,r13d
        xor     ebx,ebx
.path:
        mov     al,[r12+rbx]
        test    al,al
        jz      .split
        inc     ebx
        cmp     ebx,FS_PATH_MAX
        jae     .name_error
        cmp     al,'/'
        cmove   r13d,ebx
        jmp     .path
.split:
        sub     ebx,r13d
        jz      .name_error
        lea     r14,[r12+r13]
        mov     rcx,r14
        mov     edx,ebx
        call    fs_lfn_write_component
        test    eax,eax
        js      .out
        lea     rdi,[fs_parent_path]
        mov     rsi,r12
        mov     ecx,r13d
        cld
        rep     movsb
        mov     byte [rdi],0
        lea     rcx,[fs_parent_path]
        call    fs_stream_resolve
        test    eax,eax
        jnz     .out
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY
        jz      .denied
        test    byte [fs_ent_buf+11],FS_ATTR_READ_ONLY
        jnz     .denied
        lea     r15,[fs_ntfs_resize_index]
        mov     rcx,[fs_stream_object_id]
        mov     rdx,r15
        call    fs_ntfs_get_record
        test    eax,eax
        jnz     .out
        mov     rax,[fs_stream_object_id]
        shl     rax,16
        shr     rax,16
        movzx   ecx,word [r15+16]
        test    ecx,ecx
        jz      .invalid
        shl     rcx,48
        or      rax,rcx
        mov     [rsp+40],rax

        mov     rcx,r15
        mov     edx,NTFS_STANDARD_INFO
        xor     r8d,r8d
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .unsupported
        mov     rcx,rdx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        cmp     rdx,72
        jb      .unsupported
        test    r8,r8
        jz      .unsupported
        test    dword [r8+32],0x4c00 ; reparse, compressed or encrypted
        jnz     .unsupported
        mov     eax,[r8+52]          ; parent's security descriptor ID
        test    eax,eax
        jz      .unsupported
        mov     [rsp+36],eax

        mov     rcx,r14
        mov     edx,ebx
        call    fs_lfn_prepare
        test    eax,eax
        jnz     .out
        call    fs_ntfs_pending_name_length
        mov     r13d,eax
        mov     rcx,[rsp+40]
        mov     r8d,r13d
        call    fs_ntfs_find_index_insert
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     [rsp+56],rcx           ; node header
        mov     r14,rdx               ; insertion address
        mov     r15,r9                ; original container
        mov     [rsp+96],r11          ; FILE owner if resident
        mov     qword [rsp+104],0     ; physical span count
        mov     qword [rsp+112],0     ; bytes added to a resident attribute
        mov     qword [rsp+120],0     ; new index allocation on promotion
        mov     qword [rsp+128],0     ; nonzero when the leaf is split
        mov     ecx,[fs_ntfs_record_bytes]
        test    r10,r10
        jz      .copy_leaf
        mov     [rsp+136],r11         ; root entry on the path to this leaf

        mov     rdx,r8
        shr     rdx,32
        dec     rdx
        mov     r8d,[fs_ntfs_index_bytes]
        imul    rdx,r8
        mov     rcx,r10
        call    fs_ntfs_plan_index_write
        test    eax,eax
        jnz     .out
        mov     [rsp+104],r8
        mov     ecx,[fs_ntfs_index_bytes]
.copy_leaf:
        mov     rsi,r15
        lea     rdi,[fs_ntfs_resize_index]
        sub     r14,r15
        sub     [rsp+56],r15
        add     r14,rdi
        add     [rsp+56],rdi
        mov     r15,rdi
        rep     movsb
        mov     rbp,[rsp+56]
        lea     eax,[r13*2+89]
        and     eax,-8
        mov     [rsp+64],rax          ; bytes required by the new key
        mov     edx,[rbp+4]
        or      edx,[rbp+8]
        test    edx,7
        jnz     .invalid
        add     eax,[rbp+4]
        sub     eax,[rbp+8]
        jbe     .prepare_child        ; the leaf has enough room already
        cmp     qword [rsp+104],0
        jne     .full_leaf
        mov     [rsp+112],rax
        mov     rcx,r15
        mov     edx,NTFS_INDEX_ROOT
        mov     r8d,NTFS_INDEX_NAME
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     [rsp+48],rdx
        mov     eax,[r15+24]
        add     eax,[rsp+112]
        cmp     eax,[fs_ntfs_record_bytes]
        jbe     .prepare_child
        mov     rax,[rsp+96]
        cmp     rax,[rsp+40]         ; promotion needs room in the base FILE
        jne     .unsupported
        mov     rcx,rdx
        mov     rdx,rbp
        mov     r8,r14
        mov     r9,[rsp+64]
        call    fs_ntfs_plan_root_promotion
        test    eax,eax
        jnz     .out
        mov     [rsp+120],rdx
        mov     rbp,r8
        mov     r14,r9
        mov     qword [rsp+112],0
        jmp     .prepare_child
.full_leaf:
        mov     rax,[rsp+136]
        test    rax,rax
        jz      .invalid
        mov     [rsp+128],rax
.prepare_child:
        call    fs_ntfs_find_free_mft
        test    eax,eax
        jnz     .out
        mov     [rsp+72],rdx
        ; Stage the child and the destination leaf before the first write.
        mov     rcx,rdx
        mov     rdx,[rsp+40]
        mov     r8d,r13d
        mov     r9,[rsp+32]
        mov     r10,[rsp+88]
        call    fs_ntfs_create_record
        test    eax,eax
        jnz     .out
        cmp     qword [rsp+128],0
        jne     .split_leaf
        mov     [rsp+80],rdx          ; child FILE_NAME value
        mov     edx,[rsp+112]
        test    edx,edx
        jz      .shift_keys
        mov     rbx,[rsp+48]
        mov     eax,[rbx+4]
        lea     r10,[rbx+rax]         ; tail of the resident INDEX_ROOT
        mov     eax,[r15+24]
        lea     rsi,[r15+rax-1]
        lea     rdi,[rsi+rdx]
        lea     rcx,[rsi+1]
        sub     rcx,r10
        std
        rep     movsb
        cld
        add     [r15+24],edx
        add     [rbx+4],edx
        add     [rbx+16],edx
        add     [rbp+8],edx
.shift_keys:
        mov     edx,[rsp+64]
        mov     eax,[rbp+4]
        lea     rsi,[rbp+rax-1]
        lea     rdi,[rsi+rdx]
        lea     rcx,[rsi+1]
        sub     rcx,r14
        std
        rep     movsb
        cld
        add     [rbp+4],edx
        mov     rdi,r14
        mov     ecx,edx
        xor     eax,eax
        rep     stosb
        mov     rax,[rsp+72]
        mov     [r14],rax
        mov     [r14+8],dx
        lea     ecx,[r13*2+66]
        mov     [r14+10],cx
        lea     rdi,[r14+16]
        ; The child builder returns the same FILE_NAME used for this key.
        mov     rsi,[rsp+80]
        rep     movsb
        jmp     .mark_dirty
.split_leaf:
        mov     r10,rdx
        mov     rcx,[rsp+128]
        mov     rdx,rbp
        mov     r8,r14
        mov     r9,[rsp+72]
        call    fs_ntfs_plan_leaf_split
        test    eax,eax
        jnz     .out
        mov     [rsp+128],rdx
        mov     [rsp+136],r9
        mov     [rsp+144],r8
        mov     [rsp+152],r10
        mov     [rsp+160],r11
        mov     [rsp+168],rcx
.mark_dirty:
        mov     ecx,1
        call    fs_ntfs_set_dirty
        test    eax,eax
        jnz     .out
        mov     rcx,[rsp+72]
        call    fs_ntfs_reserve_mft
        test    eax,eax
        jnz     .failed
        call    blk_flush
        test    eax,eax
        jnz     .failed
        mov     rcx,[rsp+72]
        lea     rdx,[fs_ntfs_resize_record]
        call    fs_ntfs_commit_record
        test    eax,eax
        jnz     .failed
        call    blk_flush
        test    eax,eax
        jnz     .failed
        mov     rcx,[rsp+128]
        test    rcx,rcx
        jnz     .publish_split
        mov     r8,[rsp+104]
        test    r8,r8
        jz      .publish_root
        mov     rcx,r15
        lea     rdx,[fs_ntfs_resize_spans]
        call    fs_ntfs_write_index_spans
        jmp     .flush_index
.publish_split:
        mov     rdx,[rsp+136]
        mov     r8,[rsp+144]
        mov     r9,[rsp+152]
        mov     r10,[rsp+160]
        mov     rax,[rsp+168]
        mov     [rsp+32],rax
        call    fs_ntfs_write_split_leaves
        test    eax,eax
        jnz     .failed
        call    fs_ntfs_publish_split_metadata
        jmp     .flush_index
.publish_root:
        mov     rcx,[rsp+120]
        test    rcx,rcx
        jz      .commit_parent
        call    fs_ntfs_write_promoted_leaf
        test    eax,eax
        jnz     .failed
.commit_parent:
        mov     rcx,[rsp+96]
        mov     rdx,r15
        call    fs_ntfs_commit_record
.flush_index:
        test    eax,eax
        jnz     .failed
        call    blk_flush
        test    eax,eax
        jnz     .failed
        xor     ecx,ecx
        call    fs_ntfs_set_dirty
        test    eax,eax
        jnz     .failed
        jmp     .out
.denied:
        mov     eax,FS_EPERM
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.name_error:
        mov     eax,FS_EINVAL
        jmp     .out
.failed:
        mov     byte [fs_write_failed],1
.invalid:
        mov     eax,FS_EIO
.out:
        mov     [rsp+32],eax
        call    fs_ntfs_discard_resize_indexes
        mov     eax,[rsp+32]
        add     rsp,144
        fs_leave
        ret

; An exact multiple of the VFAT slot capacity has no terminator.
fs_ntfs_pending_name_length:
        movzx   ecx,byte [fs_lfn_slots]
        imul    ecx,FS_LFN_SLOT_UNITS
        mov     eax,FS_LFN_MAX_UNITS
        cmp     ecx,eax
        cmova   ecx,eax
        lea     r8,[fs_lfn_units]
        xor     eax,eax
.unit:
        cmp     eax,ecx
        jae     .out
        mov     dx,[r8+rax*2]
        test    dx,dx
        jz      .out
        cmp     dx,0xffff
        je      .out
        inc     eax
        jmp     .unit
.out:
        ret

; Compare the pending Win32 name to RCX FILE_NAME using the volume's table.
; EDX is the number of UTF-16 units in the pending name.
fs_ntfs_create_collate:
        mov     r10d,edx
        movzx   r8d,byte [rcx+64]
        xor     edx,edx
.loop:
        cmp     edx,r10d
        jae     .length
        cmp     edx,r8d
        jae     .length
        movzx   eax,word [fs_lfn_units+rdx*2]
        movzx   r9d,word [rcx+66+rdx*2]
        movzx   eax,word [fs_stream_upcase+rax*2]
        movzx   r9d,word [fs_stream_upcase+r9*2]
        sub     eax,r9d
        jnz     .out
        inc     edx
        jmp     .loop
.length:
        mov     eax,r10d
        sub     eax,r8d
.out:
        ret

; RCX child, RDX parent, R8D UTF-16 unit count, R9 flags (low dword)
; and security ID (high dword), R10 timestamp or zero to sample the RTC.
; Return RDX = child FILE_NAME value.
fs_ntfs_create_record:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        mov     r14d,r8d
        mov     r15,r9
        lea     rbx,[fs_ntfs_resize_record]
        mov     rcx,rbx
        mov     rdx,r12
        call    fs_ntfs_init_record_header
        mov     rdi,rdx
        lea     ecx,[r14*2+97]
        and     ecx,-8
        lea     rdx,[rdi+96+rcx+80+8]
        mov     eax,[fs_ntfs_record_bytes]
        add     rax,rbx
        cmp     rdx,rax
        ja      .large
        mov     word [rbx+18],1
        test    r15d,NTFS_NEW_DIRECTORY
        jz      .header
        or      word [rbx+22],2
.header:
        mov     word [rbx+40],3

        mov     dword [rdi],NTFS_STANDARD_INFO
        mov     dword [rdi+4],96
        mov     dword [rdi+16],72
        mov     word [rdi+20],24
        ; Both attributes start with the same timestamp.
        mov     rax,r10
        test    rax,rax
        jnz     .time
        call    fs_ntfs_current_filetime
.time:
        mov     [rdi+24],rax
        mov     [rdi+32],rax
        mov     [rdi+40],rax
        mov     [rdi+48],rax
        mov     ecx,r15d
        and     ecx,NTFS_NEW_ARCHIVE
        mov     [rdi+56],ecx
        mov     rdx,r15
        shr     rdx,32
        mov     [rdi+76],edx
        add     rdi,96

        lea     ecx,[r14*2+66]
        lea     ebp,[rcx+31]
        and     ebp,-8
        mov     dword [rdi],NTFS_FILE_NAME
        mov     [rdi+4],ebp
        mov     word [rdi+14],1
        mov     [rdi+16],ecx
        mov     word [rdi+20],24
        mov     byte [rdi+22],1
        lea     r12,[rdi+24]
        mov     [r12],r13
        mov     [r12+8],rax
        mov     [r12+16],rax
        mov     [r12+24],rax
        mov     [r12+32],rax
        mov     [r12+56],r15d
        mov     [r12+64],r14b
        mov     byte [r12+65],1      ; Win32 namespace
        add     rbp,rdi
        lea     rdi,[r12+66]
        lea     rsi,[fs_lfn_units]
        mov     ecx,r14d
        rep     movsw

        mov     word [rbp+14],2
        test    r15d,NTFS_NEW_DIRECTORY
        jnz     .directory
        mov     dword [rbp],NTFS_DATA
        mov     dword [rbp+4],24
        mov     word [rbp+20],24
        add     rbp,24
        jmp     .end
.directory:
        mov     dword [rbp],NTFS_INDEX_ROOT
        mov     dword [rbp+4],80
        mov     byte [rbp+9],4
        mov     word [rbp+10],24
        mov     dword [rbp+16],48
        mov     word [rbp+20],32
        mov     rax,0x0030003300490024  ; UTF-16 $I30
        mov     [rbp+24],rax
        mov     dword [rbp+32],NTFS_FILE_NAME
        mov     dword [rbp+36],1
        mov     edx,[fs_ntfs_index_bytes]
        mov     [rbp+40],edx
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        mov     eax,1
        shl     eax,cl
        cmp     edx,eax
        mov     eax,9
        cmovb   ecx,eax
        shr     edx,cl
        mov     [rbp+44],dl
        mov     dword [rbp+48],16
        mov     dword [rbp+52],32
        mov     dword [rbp+56],32
        mov     word [rbp+72],16
        mov     word [rbp+76],2
        add     rbp,80
.end:
        mov     dword [rbp],-1
        lea     rax,[rbp+8]
        sub     rax,rbx
        mov     [rbx+24],eax
        mov     rdx,r12
        xor     eax,eax
        jmp     .out
.large:
        mov     eax,FS_ENOTSUP
.out:
        fs_leave
        ret


; RCX output FILE, RDX new reference. Initialize the FILE and its USA
; from the free record checked by the allocator. Return RDX attributes.
fs_ntfs_init_record_header:
        fs_enter
        mov     rbx,rcx
        mov     r12,rdx
        mov     ecx,[fs_ntfs_record_bytes]
        mov     rdi,rbx
        xor     eax,eax
        rep     stosb
        mov     dword [rbx],'FILE'
        mov     word [rbx+4],48
        mov     eax,[fs_ntfs_record_bytes]
        mov     [rbx+28],eax
        shr     eax,9
        inc     eax
        mov     [rbx+6],ax
        cmp     dword [fs_ntfs_data_first],'FILE'
        jne     .attributes
        movzx   edx,word [fs_ntfs_data_first+4]
        lea     rsi,[fs_ntfs_data_first]
        mov     dx,[rsi+rdx]
        mov     [rbx+48],dx
.attributes:
        lea     eax,[rax*2+55]
        and     eax,-8
        mov     [rbx+20],ax
        lea     rdx,[rbx+rax]
        mov     [rbx+44],r12d
        shr     r12,48
        mov     [rbx+16],r12w
        mov     word [rbx+22],1
        fs_leave
        ret
