FS_RO_COPY_DEPTH = 24

; Destination path and iterator for each open source directory. Store the
; frames in filesystem scratch so image depth cannot exhaust a syscall stack.
virtual at 0
        ro_tree_inode dq ?
        ro_tree_size dq ?
        ro_tree_pos dq ?
        ro_tree_path rb FS_PATH_MAX
        FS_RO_TREE_FRAME = $
end virtual

; RCX target path, EDX target volume. The source directory is resolved.
fs_ro_copy_directory:
        fs_enter
        mov     r13d,[fs_active_volume]
        mov     r14d,edx
        xor     r15d,r15d
        lea     r12,[fs_ro_tree_frames]
        mov     rsi,rcx
        lea     rdi,[r12+ro_tree_path]
        mov     ecx,FS_PATH_MAX
.root_path:
        lodsb
        stosb
        test    al,al
        jz      .root
        loop    .root_path
        mov     eax,FS_EINVAL
        jmp     .out
.root:
        call    .remember
        call    .mkdir
        test    eax,eax
        jnz     .out
.next:
        mov     eax,r13d
        call    fs_select_volume
        mov     rcx,[r12+ro_tree_inode]
        mov     rdx,[r12+ro_tree_size]
        mov     r8,[r12+ro_tree_pos]
        cmp     dword [fs_ext_inodes],0
        jne     .ext_entry
        cmp     dword [fs_xfs_version],0
        jne     .stream_entry
        cmp     dword [fs_ntfs_active],0
        jne     .stream_entry
        cmp     dword [fs_exfat_active],0
        jne     .stream_entry
        call    fs_iso_next
        test    eax,eax
        jnz     .failed
        test    rdx,rdx
        jz      .finished_directory
        mov     [r12+ro_tree_pos],r8
        mov     [rsp+32],r9
        mov     rbp,rdx
        mov     rcx,rdx
        call    fs_iso_name
        mov     ebx,eax
        mov     rcx,rbp
        mov     edx,dword [r12+ro_tree_size]
        shl     rdx,32
        or      rdx,[r12+ro_tree_inode]
        mov     r8,[r12+ro_tree_pos]
        mov     r9,[rsp+32]
        call    fs_iso_object
        test    eax,eax
        jnz     .failed
        mov     [r12+ro_tree_pos],r8
        test    ebx,ebx
        jz      .next
        lea     rcx,[fs_iso_utf8]
        mov     edx,UTF8_DIRENT_LONG_SIZE-UTF8_DIRENT_NAME
        call    fs_lfn_export
        lea     rsi,[fs_iso_utf8]
        cmp     byte [rsi],0
        je      .next
        jmp     .named
.stream_entry:
        xor     r9d,r9d
        call    fs_stream_next
        test    eax,eax
        jnz     .failed
        test    edx,edx
        jz      .finished_directory
        mov     [r12+ro_tree_pos],r8
        lea     rcx,[fs_stream_utf8]
        mov     edx,UTF8_DIRENT_LONG_SIZE-UTF8_DIRENT_NAME
        call    fs_lfn_export
        lea     rsi,[fs_stream_utf8]
        cmp     byte [rsi],0
        je      .next
        jmp     .named
.ext_entry:
        call    fs_ext_next
        test    eax,eax
        jnz     .failed
        test    edx,edx
        jz      .finished_directory
        mov     [r12+ro_tree_pos],r8
        call    fs_ext_dot_entry
        je      .next
        mov     ecx,edx
        call    fs_ext_object
        test    eax,eax
        jnz     .failed
        test    byte [fs_ent_buf+11],FS_ATTR_SYMLINK
        jz      .ext_name
        mov     edx,dword [r12+ro_tree_inode]
        call    fs_ext_follow_entry
        test    eax,eax
        jnz     .failed
.ext_name:
        lea     rsi,[fs_ext_name]
.named:
        mov     [rsp+32],rsi
        movzx   ebx,byte [fs_ent_buf+11]
        lea     rsi,[r12+ro_tree_path]
        lea     rdi,[r12+FS_RO_TREE_FRAME+ro_tree_path]
        lea     rbp,[rdi+FS_PATH_MAX]
.prefix:
        lodsb
        test    al,al
        jz      .separator
        stosb
        jmp     .prefix
.separator:
        cmp     rdi,rbp
        jae     .too_long
        mov     al,'/'
        stosb
        mov     rsi,[rsp+32]
.child_name:
        cmp     rdi,rbp
        jae     .too_long
        lodsb
        stosb
        test    al,al
        jnz     .child_name
        test    ebx,FS_ATTR_DIRECTORY
        jnz     .subdirectory
        lea     rdx,[r12+FS_RO_TREE_FRAME+ro_tree_path]
        mov     r8d,r14d
        call    fs_copy_resolved
        test    eax,eax
        jz      .next
        jmp     .failed
.subdirectory:
        inc     r15d
        cmp     r15d,FS_RO_COPY_DEPTH
        jae     .too_long
        add     r12,FS_RO_TREE_FRAME
        call    .remember
        mov     rdx,r12
.ancestor:
        sub     rdx,FS_RO_TREE_FRAME
        cmp     [rdx+ro_tree_inode],rax
        je      .cycle
        cmp     rdx,fs_ro_tree_frames
        ja      .ancestor
        call    .mkdir
        test    eax,eax
        jz      .next
        jmp     .failed
.finished_directory:
        test    r15d,r15d
        jz      .out
        sub     r12,FS_RO_TREE_FRAME
        dec     r15d
        jmp     .next
.too_long:
        mov     eax,FS_EINVAL
        jmp     .failed
.cycle:
        mov     eax,FS_EIO
.failed:
        mov     ebx,eax
        mov     eax,r14d
        call    fs_select_volume
        lea     rcx,[fs_ro_tree_frames+ro_tree_path]
        call    fs_delete_tree
        test    eax,eax
        cmovz   eax,ebx
.out:
        fs_leave
        ret
.remember:
        mov     eax,[fs_ent_buf+28]
        cmp     dword [fs_ext_inodes],0
        cmovne  rax,[fs_ext_size]
        cmp     dword [fs_exfat_active],0
        cmovne  rax,[fs_stream_object_bytes]
        cmp     dword [fs_ntfs_active],0
        cmovne  rax,[fs_stream_object_bytes]
        cmp     dword [fs_xfs_version],0
        cmovne  rax,[fs_stream_object_bytes]
        mov     [r12+ro_tree_size],rax
        mov     qword [r12+ro_tree_pos],0
        movzx   eax,word [fs_ent_buf+20]
        shl     eax,16
        mov     ax,[fs_ent_buf+26]
        cmp     dword [fs_exfat_active],0
        cmovne  rax,[fs_stream_object_id]
        cmp     dword [fs_ntfs_active],0
        cmovne  rax,[fs_stream_object_id]
        cmp     dword [fs_xfs_version],0
        cmovne  rax,[fs_stream_object_id]
        mov     [r12+ro_tree_inode],rax
        ret
.mkdir:
        sub     rsp,40
        mov     eax,r14d
        call    fs_select_volume
        lea     rcx,[r12+ro_tree_path]
        call    fs_make_dir
        add     rsp,40
        ret
