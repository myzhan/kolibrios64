; Build a postorder list before unlinking anything. The inode hash
; counts regular hard links in the plan and rejects directory aliases.
virtual at 0
        ext_delete_hash_next dq ?
        ext_delete_next      dq ?
        ext_delete_position  dq ?
        ext_delete_parent    dd ?
        ext_delete_inode     dd ?
        ext_delete_dir       dd ?
        ext_delete_refs      dd ?
        EXT_DELETE_RECORD = $
end virtual

virtual at 0
        ext_delete_previous dq ?
        ext_delete_entry    dq ?
        ext_delete_cursor   dq ?
        ext_delete_size     dq ?
        ext_delete_subdirs  dd ?
        ext_delete_links    dd ?
end virtual

; RCX path on the selected EXT volume.
fs_ext_delete_tree:
        fs_enter
        sub     rsp,32
        cmp     dword [fs_ext_can_overwrite],0
        je      .denied
        test    dword [fs_ext_ro_features],0x100 ; quota accounting
        jnz     .unsupported
        call    fs_ext_namespace_parent
        test    eax,eax
        jnz     .out
        mov     [rsp+40],r9d
        movzx   eax,word [fs_ext_inode+26]
        mov     [rsp+44],eax
        mov     ecx,r9d
        mov     r9d,edx
        mov     rdx,[fs_ext_size]
        call    fs_ext_locate_dir_entry
        test    eax,eax
        jnz     .out
        mov     ebx,edx
        mov     [rsp+48],r8
        mov     ecx,ebx
        call    fs_ext_object
        test    eax,eax
        jnz     .out
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY
        jnz     .directory
        mov     ecx,[rsp+40]
        mov     edx,ebx
        mov     r8,[rsp+48]
        xor     r9d,r9d
        call    fs_ext_unlink_record
        jmp     .out
.directory:
        cmp     dword [rsp+44],2
        jbe     .invalid_root
        call    pmm_alloc_page
        test    eax,eax
        jnz     .memory
        mov     [fs_ext_delete_buckets],rdx
        xor     r12d,r12d
        lea     r14,[rsp+32]             ; append position in postorder list
        mov     ecx,[rsp+40]
        mov     edx,ebx
        mov     r8,[rsp+48]
        mov     r9d,1
        call    fs_ext_tree_record
        test    eax,eax
        jnz     .cleanup
        mov     r13,rdx
        jmp     .descend
.next:
        mov     r13,[r12+ext_delete_entry]
        mov     ecx,[r13+ext_delete_inode]
        mov     rdx,[r12+ext_delete_size]
        mov     r8,[r12+ext_delete_cursor]
        call    fs_ext_next
        test    eax,eax
        jnz     .cleanup
        test    edx,edx
        jz      .completed_dir
        mov     [rsp+48],r9
        mov     [r12+ext_delete_cursor],r8
        call    fs_ext_dot_entry
        je      .invalid
        mov     ebx,edx
        mov     ecx,edx
        call    fs_ext_object
        test    eax,eax
        jnz     .cleanup
        xor     r9d,r9d
        test    byte [fs_ent_buf+11],FS_ATTR_DIRECTORY
        setnz   r9b
        mov     edx,ebx
        mov     ecx,[r13+ext_delete_inode]
        mov     r8,[rsp+48]
        call    fs_ext_tree_record
        test    eax,eax
        jnz     .cleanup
        mov     r13,rdx
        cmp     dword [r13+ext_delete_dir],0
        je      .append
        inc     dword [r12+ext_delete_subdirs]
.descend:
        mov     rcx,r13
        mov     rdx,r12
        call    fs_ext_tree_open
        test    eax,eax
        jnz     .cleanup
        mov     r12,rdx
        jmp     .next
.completed_dir:
        mov     ecx,[r12+ext_delete_subdirs]
        add     ecx,2
        cmp     ecx,[r12+ext_delete_links]
        jne     .invalid
        mov     rcx,r12
        mov     r12,[r12+ext_delete_previous]
        call    pmm_free_page
.append:
        mov     [r14],r13
        lea     r14,[r13+ext_delete_next]
        test    r12,r12
        jnz     .next
        call    fs_ext_tree_check
        test    eax,eax
        jnz     .cleanup

        mov     r13,[rsp+32]
.unlink:
        mov     ecx,[r13+ext_delete_parent]
        mov     edx,[r13+ext_delete_inode]
        mov     r8,[r13+ext_delete_position]
        mov     r9d,[r13+ext_delete_dir]
        call    fs_ext_unlink_record
        test    eax,eax
        jnz     .cleanup
        mov     r13,[r13+ext_delete_next]
        test    r13,r13
        jnz     .unlink
        jmp     .cleanup
.invalid:
        mov     eax,FS_EIO
.cleanup:
        mov     ebx,eax
.frame:
        test    r12,r12
        jz      .log
        mov     rcx,r12
        mov     r12,[r12+ext_delete_previous]
        call    pmm_free_page
        jmp     .frame
.log:
        mov     rcx,[fs_ext_delete_log]
        test    rcx,rcx
        jz      .buckets
        mov     rax,[rcx]
        mov     [fs_ext_delete_log],rax
        call    pmm_free_page
        jmp     .log
.buckets:
        mov     rcx,[fs_ext_delete_buckets]
        call    pmm_free_page
        mov     qword [fs_ext_delete_buckets],0
        mov     dword [fs_ext_dir_inode],0
        mov     eax,ebx
        jmp     .out
.invalid_root:
        mov     eax,FS_EIO
        jmp     .out
.memory:
        mov     eax,FS_ENOMEM
        jmp     .out
.denied:
        mov     eax,FS_EPERM
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        add     rsp,32
        fs_leave
        ret

; ECX parent, EDX child, R8 position, R9D directory flag.
fs_ext_tree_record:
        fs_enter
        mov     r12d,ecx
        mov     r13d,edx
        mov     r14,r8
        mov     r15d,r9d
        cmp     r13d,EXT_ROOT_INODE
        je      .invalid
        mov     ebp,r13d
        and     ebp,FS_PAGE_SIZE/8-1
        shl     ebp,3
        add     rbp,[fs_ext_delete_buckets]
        mov     rsi,[rbp]
.find:
        test    rsi,rsi
        jz      .space
        cmp     [rsi+ext_delete_inode],r13d
        je      .duplicate
        mov     rsi,[rsi+ext_delete_hash_next]
        jmp     .find
.duplicate:
        test    r15d,r15d
        jnz     .invalid
        inc     dword [rsi+ext_delete_refs]
        cmp     dword [rsi+ext_delete_refs],65535
        ja      .invalid
.space:
        mov     rbx,[fs_ext_delete_log]
        test    rbx,rbx
        jz      .page
        mov     ecx,[rbx+8]
        cmp     ecx,FS_PAGE_SIZE-EXT_DELETE_RECORD
        jbe     .record
.page:
        call    pmm_alloc_page
        test    eax,eax
        jnz     .memory
        mov     [rdx],rbx
        mov     [fs_ext_delete_log],rdx
        mov     rbx,rdx
        mov     ecx,16
.record:
        lea     rdx,[rbx+rcx]
        add     ecx,EXT_DELETE_RECORD
        mov     [rbx+8],ecx
        mov     [rdx+ext_delete_parent],r12d
        mov     [rdx+ext_delete_inode],r13d
        mov     [rdx+ext_delete_position],r14
        mov     [rdx+ext_delete_dir],r15d
        test    rsi,rsi
        jnz     .ok
        mov     rax,[rbp]
        mov     [rdx+ext_delete_hash_next],rax
        mov     [rbp],rdx
        mov     dword [rdx+ext_delete_refs],1
.ok:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.memory:
        mov     eax,FS_ENOMEM
.out:
        fs_leave
        ret

; RCX plan entry, RDX previous frame. Read and verify the real dot
; entries before walking the directory without following any symlinks.
fs_ext_tree_open:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        mov     ecx,[r12+ext_delete_inode]
        call    fs_ext_get_dotdot
        test    eax,eax
        jnz     .out
        cmp     edx,[r12+ext_delete_parent]
        jne     .invalid
        movzx   r14d,word [fs_ext_dir_data+r8+4]
        test    r14d,3
        jnz     .invalid
        add     r14,r8
        mov     r15,[fs_ext_size]
        movzx   ebx,word [fs_ext_inode+26]
        call    pmm_alloc_page
        test    eax,eax
        jnz     .memory
        mov     [rdx+ext_delete_previous],r13
        mov     [rdx+ext_delete_entry],r12
        mov     [rdx+ext_delete_cursor],r14
        mov     [rdx+ext_delete_size],r15
        mov     [rdx+ext_delete_links],ebx
        jmp     .out
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.memory:
        mov     eax,FS_ENOMEM
.out:
        fs_leave
        ret

; Check each inode once. For hard links, only validate block reclamation
; when the planned entries account for all remaining links.
fs_ext_tree_check:
        fs_enter
        call    fs_ext_load_primary_super
        test    eax,eax
        jnz     .out
        mov     r12,[fs_ext_delete_buckets]
        lea     r13,[r12+FS_PAGE_SIZE]
.bucket:
        mov     rbx,[r12]
        add     r12,8
.entry:
        test    rbx,rbx
        jz      .next_bucket
        mov     ecx,[rbx+ext_delete_inode]
        mov     edx,[rbx+ext_delete_dir]
        mov     r8d,[rbx+ext_delete_refs]
        call    fs_ext_check_unlink
        test    eax,eax
        jnz     .out
        cmp     dword [rbx+ext_delete_dir],0
        jne     .release
        movzx   ecx,word [fs_ext_inode+26]
        cmp     ecx,[rbx+ext_delete_refs]
        jne     .next
.release:
        mov     ecx,[rbx+ext_delete_inode]
        call    fs_ext_prepare_inode_release
        test    eax,eax
        jnz     .out
.next:
        mov     rbx,[rbx+ext_delete_hash_next]
        jmp     .entry
.next_bucket:
        cmp     r12,r13
        jb      .bucket
        xor     eax,eax
.out:
        fs_leave
        ret
