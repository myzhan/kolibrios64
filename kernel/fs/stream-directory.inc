; Common pathname and directory presentation for exFAT, NTFS and XFS.
fs_stream_next:
        cmp     dword [fs_xfs_version],0
        jne     fs_xfs_next
        cmp     dword [fs_ntfs_active],0
        jne     fs_ntfs_next
        jmp     fs_exfat_next

fs_stream_resolve:
        fs_enter
        mov     r12,rcx
        xor     ecx,ecx
.length:
        cmp     byte [r12+rcx],0
        je      .begin
        inc     ecx
        cmp     ecx,FS_PATH_MAX
        jb      .length
        jmp     .invalid
.begin:
        mov     qword [fs_entry_lba],0
        mov     qword [fs_entry_offset],0
        cmp     dword [fs_xfs_version],0
        jne     .xfs_root
        cmp     dword [fs_ntfs_active],0
        jne     .ntfs_root
        call    fs_exfat_upcase_load
        test    eax,eax
        jnz     .out
        call    fs_exfat_root
        jmp     .root_ready
.xfs_root:
        call    fs_xfs_root
        test    eax,eax
        jnz     .out
        jmp     .root_ready
.ntfs_root:
        call    fs_ntfs_upcase_load
        test    eax,eax
        jnz     .out
        call    fs_ntfs_root_object
        test    eax,eax
        jnz     .out
.root_ready:
        xor     r15d,r15d
.component:
        mov     al,[r12]
        test    al,al
        jz      .done
        cmp     al,'/'
        jne     .start
        inc     r12
        jmp     .component
.start:
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY
        jz      .denied
        mov     r13,r12
.scan:
        inc     r12
        mov     al,[r12]
        test    al,al
        jz      .prepare
        cmp     al,'/'
        jne     .scan
.prepare:
        mov     rdx,r12
        sub     rdx,r13
        cmp     byte [r13],'.'
        jne     .lookup
        cmp     edx,1
        je      .component
        cmp     edx,2
        jne     .lookup
        cmp     byte [r13+1],'.'
        jne     .lookup
        test    r15d,r15d
        jz      .component
        sub     r15d,16
        cmp     dword [fs_xfs_version],0
        jne     .xfs_parent
        cmp     dword [fs_ntfs_active],0
        jne     .ntfs_parent
        call    fs_exfat_root
        mov     rax,[fs_stream_path_stack+r15]
        mov     [fs_stream_object_id],rax
        mov     rax,[fs_stream_path_stack+r15+8]
        mov     [fs_stream_object_bytes],rax
        jmp     .component
.xfs_parent:
        mov     rcx,[fs_stream_path_stack+r15]
        call    fs_xfs_object
        test    eax,eax
        jnz     .out
        jmp     .component
.ntfs_parent:
        mov     rcx,[fs_stream_path_stack+r15]
        call    fs_ntfs_object
        test    eax,eax
        jnz     .out
        jmp     .component
.lookup:
        cmp     dword [fs_xfs_version],0
        jne     .xfs_lookup
        mov     rcx,r13
        call    fs_lfn_prepare
        test    eax,eax
        jnz     .out
        jmp     .lookup_ready
.xfs_lookup:
        mov     [fs_xfs_lookup_name],r13
        mov     [fs_xfs_lookup_bytes],rdx
.lookup_ready:
        mov     r13,[fs_stream_object_id]
        mov     rbp,[fs_stream_object_bytes]
        xor     r8d,r8d
.next:
        mov     rcx,r13
        mov     rdx,rbp
        mov     r9d,1
        call    fs_stream_next
        test    eax,eax
        jnz     .out
        test    edx,edx
        jz      .missing
        cmp     dword [fs_xfs_version],0
        jne     .remember
        call    fs_stream_name_equal
        test    eax,eax
        jz      .next
        cmp     dword [fs_ntfs_active],0
        jne     .remember
        mov     rax,[fs_exfat_set_lbas]
        mov     rdx,rax
        shr     rdx,60
        jnz     .invalid
        shl     rax,4
        mov     edx,[fs_exfat_set_pos]
        shr     edx,5
        and     edx,15
        or      rax,rdx
        mov     [fs_entry_lba],rax
.remember:
        mov     [fs_stream_path_stack+r15],r13
        mov     [fs_stream_path_stack+r15+8],rbp
        add     r15d,16
        jmp     .component
.done:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EINVAL
        jmp     .out
.missing:
        mov     eax,FS_ENOENT
        jmp     .out
.denied:
        mov     eax,FS_EPERM
.out:
        fs_leave
        ret

; R8 (next directory offset) survives. Match the exact name length as
; well as each upcased code unit, ignoring the FAT helper's slot padding.
fs_stream_name_equal:
        movzx   eax,byte [fs_lfn_slots]
        imul    eax,13
        mov     edx,[fs_stream_name_length]
        cmp     eax,edx
        jb      .different
        je      .units
        cmp     word [fs_lfn_units+rdx*2],0
        jne     .different
.units:
        xor     ecx,ecx
.next:
        cmp     ecx,edx
        jae     .equal
        movzx   eax,word [fs_lfn_units+rcx*2]
        movzx   r9d,word [fs_lfn_disk_units+rcx*2]
        test    r9d,r9d
        jz      .different
        mov     ax,[fs_stream_upcase+rax*2]
        cmp     ax,[fs_stream_upcase+r9*2]
        jne     .different
        inc     ecx
        jmp     .next
.equal:
        mov     eax,1
        ret
.different:
        xor     eax,eax
        ret

; RBX = open directory descriptor, RDX = output, R8 = capacity, R9 = stride.
fs_stream_readdir:
        fs_enter
        mov     r12,rbx
        mov     r13,rdx
        mov     r14,r8
        mov     r15,r9
        xor     ebx,ebx
        mov     r8,[r12+FS_FD_POS]
.next:
        cmp     r14,r15
        jb      .done
        mov     rcx,[r12+FS_FD_CLUSTER]
        mov     rdx,[r12+FS_FD_SIZE_OFF]
        xor     r9d,r9d
        call    fs_stream_next
        test    eax,eax
        jnz     .out
        test    edx,edx
        jz      .done
        mov     [r12+FS_FD_POS],r8
        lea     rcx,[fs_stream_utf8]
        mov     edx,UTF8_DIRENT_LONG_SIZE-UTF8_DIRENT_NAME
        call    fs_lfn_export
        cmp     byte [fs_stream_utf8],0
        je      .advance
        mov     rdi,r13
        mov     rcx,r15
        shr     rcx,3
        xor     eax,eax
        rep     stosq
        mov     rax,[fs_stream_object_bytes]
        mov     [r13+8],rax
        movzx   eax,byte [fs_ent_buf+11]
        mov     [r13],eax
        lea     rsi,[fs_stream_utf8]
        xor     edx,edx
.length:
        cmp     byte [rsi+rdx],0
        je      .name
        inc     edx
        jmp     .length
.name:
        mov     rbp,rdx
        mov     rcx,rsi
        call    fs_norm_comp
        test    eax,eax
        jnz     .long
        lea     rsi,[fs_name_buf]
        lea     rdi,[r13+16]
        mov     ecx,11
        rep     movsb
.long:
        cmp     r15d,FS_DIRENT_SIZE
        je      .emit
        fs_dirent_times r13, fs_ent_buf, r15d
        sub     eax,UTF8_DIRENT_NAME
        cmp     rbp,rax
        jae     .emit
        mov     eax,[fs_ent_buf+22]
        mov     [r13+UTF8_DIRENT_MODIFIED],eax
        lea     rsi,[fs_stream_utf8]
        lea     rdi,[r13+UTF8_DIRENT_NAME]
        lea     rcx,[rbp+1]
        rep     movsb
.emit:
        add     r13,r15
        sub     r14,r15
        add     rbx,r15
.advance:
        mov     r8,[r12+FS_FD_POS]
        jmp     .next
.done:
        mov     [r12+FS_FD_POS],r8
        mov     edx,ebx
        xor     eax,eax
.out:
        fs_leave
        ret

fs_stream_finish_name:
        mov     [fs_stream_name_length],eax
        xor     edx,edx
        mov     ecx,13
        div     ecx
        test    edx,edx
        jz      .slots
        inc     eax
        mov     word [rdi],0
        add     rdi,2
        sub     ecx,edx
        dec     ecx
        mov     edx,eax
        mov     eax,0xffff
        rep     stosw
        mov     eax,edx
.slots:
        mov     [fs_lfn_disk_slots],al
        ret
