; RCX resident I30 root attribute, RDX its leaf header, R8 insertion
; address, R9 new key bytes. Stage a root pointing to VCN zero and move
; the existing keys into a new INDX buffer. Return the staged allocation
; attribute in RDX, the new leaf header in R8 and insertion address in R9.
fs_ntfs_plan_root_promotion:
        fs_enter
        sub     rsp,64
        mov     r12,rcx
        mov     r13,rdx
        mov     r14,r8
        mov     [rsp+32],r9
        lea     rbx,[fs_ntfs_resize_index]
        mov     rcx,rbx
        mov     edx,NTFS_ATTRIBUTE_LIST
        xor     r8d,r8d
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jnz     .unsupported
        movzx   eax,word [rbx+40]
        cmp     eax,0xfffd
        ja      .unsupported
        mov     [rsp+36],eax          ; first fresh attribute instance
        movzx   eax,word [r12+20]
        add     eax,56                ; index root prefix, node and end key
        add     eax,7
        and     eax,-8
        mov     [rsp+72],rax
        mov     eax,[r12+4]
        lea     rsi,[r12+rax]
        mov     eax,[rbx+24]
        lea     rbp,[rbx+rax]
        mov     [rsp+88],rsi          ; existing tail following the root
        ; The new types must precede all subsequent attributes.
        lea     rax,[rsi+4]
        cmp     rax,rbp
        ja      .invalid
        cmp     dword [rsi],NTFS_BITMAP
        jbe     .unsupported

        lea     r15,[fs_ntfs_resize_payload]
        mov     rdi,r15
        mov     ecx,[fs_ntfs_index_bytes]
        xor     eax,eax
        rep     stosb
        mov     eax,[fs_ntfs_index_bytes]
        shr     eax,9
        inc     eax
        mov     word [r15+4],40
        mov     [r15+6],ax
        lea     eax,[rax*2+47]
        and     eax,-8                ; first key after the update sequence
        lea     rdi,[r15+rax]
        sub     eax,24
        mov     [r15+24],eax
        mov     ecx,[r13+4]
        mov     edx,[r13]
        sub     ecx,edx
        add     eax,ecx
        mov     [r15+28],eax
        add     eax,[rsp+32]
        mov     r8d,[fs_ntfs_index_bytes]
        sub     r8d,24
        cmp     eax,r8d
        ja      .unsupported         ; this value needs more than one block
        mov     [r15+32],r8d
        mov     dword [r15],'INDX'
        lea     rsi,[r13+rdx]
        sub     r14,rsi
        lea     rax,[r14+rdi]
        mov     [rsp+40],rax
        rep     movsb

        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        mov     edx,1
        shl     edx,cl
        mov     eax,[fs_ntfs_index_bytes]
        lea     eax,[rax+rdx-1]
        neg     edx
        and     eax,edx
        mov     [rsp+48],rax          ; cluster-rounded allocation
        shr     eax,cl
        mov     [rsp+56],rax          ; clusters in the new mapping

        xor     ecx,ecx
        xor     edx,edx
        xor     r8d,r8d
        mov     r9d,1
        call    fs_ntfs_bitmap_transfer
        test    eax,eax
        jnz     .out
        mov     rcx,[rsp+56]
        xor     edx,edx
        call    fs_ntfs_plan_free_runs
        test    eax,eax
        jnz     .out
        mov     [rsp+64],rdx
        lea     rax,[rdx+79]
        and     rax,-8
        mov     [rsp+80],rax          ; nonresident attribute bytes
        add     rax,[rsp+72]
        lea     r14,[r12+rax+40]      ; end of the new bitmap attribute
        mov     rsi,[rsp+88]
        mov     rcx,rbp
        sub     rcx,rsi               ; bytes of following attributes
        lea     rax,[r14+rcx]
        sub     rax,rbx
        cmp     eax,[fs_ntfs_record_bytes]
        ja      .unsupported
        mov     [rbx+24],eax
        mov     rdi,r14
        cmp     rdi,rsi
        jbe     .move_forward
        lea     rsi,[rsi+rcx-1]
        lea     rdi,[rdi+rcx-1]
        std
        rep     movsb
        cld
        jmp     .initialise
.move_forward:
        rep     movsb
.initialise:
        mov     rdi,r13
        mov     rcx,r14
        sub     rcx,r13
        xor     eax,eax
        rep     stosb
        mov     eax,[rsp+72]
        mov     [r12+4],eax
        mov     dword [r12+16],56
        mov     dword [r13],16
        mov     dword [r13+4],40
        mov     dword [r13+8],40
        mov     byte [r13+12],1
        mov     word [r13+24],24
        mov     word [r13+28],3       ; the end key points to child VCN zero

        lea     r13,[r12+rax]
        mov     dword [r13],NTFS_INDEX_ALLOCATION
        mov     eax,[rsp+80]
        mov     [r13+4],eax
        mov     byte [r13+8],1
        mov     byte [r13+9],4
        mov     word [r13+10],64
        mov     eax,[rsp+36]
        mov     [r13+14],ax
        lea     r14,[r13+72]
        mov     rax,[rsp+56]
        dec     rax
        mov     [r13+24],rax
        mov     word [r13+32],72
        mov     rax,[rsp+48]
        mov     [r13+40],rax
        mov     eax,[fs_ntfs_index_bytes]
        mov     [r13+48],rax
        mov     [r13+56],rax
        mov     rax,0x0030003300490024   ; UTF-16 $I30
        mov     [r13+64],rax
        mov     rdi,r14
        lea     rsi,[fs_ntfs_resize_pairs]
        mov     rcx,[rsp+64]
        rep     movsb

        mov     edx,[rsp+80]
        add     rdx,r13
        mov     dword [rdx],NTFS_BITMAP
        mov     dword [rdx+4],40
        mov     byte [rdx+9],4
        mov     word [rdx+10],24
        mov     ecx,[rsp+36]
        inc     ecx
        mov     [rdx+14],cx
        mov     dword [rdx+16],8
        mov     word [rdx+20],32
        mov     [rdx+24],rax
        mov     byte [rdx+32],1       ; only the first index block is in use
        inc     ecx
        mov     [rbx+40],cx
        mov     rdx,r13
        lea     r8,[r15+24]
        mov     r9,[rsp+40]
        xor     eax,eax
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,64
        fs_leave
        ret

; RCX staged INDEX_ALLOCATION. Reserve the clusters and flush the new
; leaf before its parent FILE can reference it.
fs_ntfs_write_promoted_leaf:
        fs_enter
        mov     rbx,rcx
        xor     ecx,ecx
        xor     edx,edx
        lea     r8,[fs_ntfs_resize_pairs]
        call    fs_ntfs_apply_bitmap_plan
        test    eax,eax
        jnz     .out
        lea     r12,[fs_ntfs_resize_payload]
        mov     rcx,r12
        mov     edx,[fs_ntfs_index_bytes]
        call    fs_ntfs_restore_write_fixups
        mov     rcx,rbx
        xor     edx,edx
        mov     r8,r12
        mov     r9d,[fs_ntfs_index_bytes]
        call    fs_ntfs_write_mapped
        test    eax,eax
        jnz     .out
        call    blk_flush
.out:
        fs_leave
        ret
