; ECX directory inode, RDX logical byte length, R8 name, R9D length.
; Return the first candidate HTree leaf's logical block in RDX.
fs_ext_index_leaf_for_name:
        fs_enter
        sub     rsp,16
        mov     r12d,ecx
        mov     r14,r8
        mov     r15d,r9d
        mov     ebx,[fs_ext_block_size]
        mov     rax,rdx
        xor     edx,edx
        div     rbx
        mov     r13,rax
        cmp     r13,2
        jb      .invalid
        call    fs_ext_load_primary_super
        test    eax,eax
        jnz     .out
        xor     ebp,ebp
        call    .read
        test    eax,eax
        jnz     .out
        lea     rsi,[fs_ext_dir_data]
        cmp     [rsi],r12d
        jne     .invalid
        cmp     word [rsi+4],12
        jne     .invalid
        cmp     byte [rsi+6],1
        jne     .invalid
        cmp     byte [rsi+8],'.'
        jne     .invalid
        lea     eax,[rbx-12]
        cmp     [rsi+16],ax
        jne     .invalid
        cmp     byte [rsi+18],2
        jne     .invalid
        cmp     word [rsi+20],'..'
        jne     .invalid
        cmp     dword [rsi+24],0
        jne     .invalid
        cmp     byte [rsi+29],8
        jne     .invalid
        cmp     byte [rsi+31],0
        jne     .unsupported
        movzx   eax,byte [rsi+30]
        xor     ecx,ecx
        test    dword [fs_ext_features],EXT_INCOMPAT_LARGEDIR
        setnz   cl
        inc     ecx
        cmp     eax,ecx
        ja      .unsupported
        mov     [rsp+36],eax
        mov     [fs_ext_htree_levels],al
        movzx   r8d,byte [rsi+28]
        mov     [fs_ext_htree_version],r8b
        mov     rcx,r14
        mov     edx,r15d
        call    fs_ext_dirhash
        test    eax,eax
        jnz     .out
        mov     [rsp+32],edx
        mov     [fs_ext_htree_hash],edx
        mov     edi,32
.index:
        lea     rsi,[fs_ext_dir_data+rdi]
        mov     eax,ebx
        sub     eax,edi
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .limit
        sub     eax,8
.limit:
        shr     eax,3
        cmp     [rsi],ax
        jne     .invalid
        movzx   ecx,word [rsi+2]
        test    ecx,ecx
        jz      .invalid
        cmp     ecx,eax
        ja      .invalid
        mov     r10d,[rsp+36]
        mov     [fs_ext_htree_path+r10*4],ebp
        cmp     ecx,eax
        sete    byte [fs_ext_htree_full+r10]
        mov     r11,rsi
        mov     edx,[rsi+4]
        xor     r8d,r8d
        dec     ecx
        jz      .chosen
.next:
        add     rsi,8
        mov     eax,[rsi]
        cmp     eax,r8d
        jb      .invalid
        mov     r8d,eax
        cmp     eax,[rsp+32]
        cmovbe  edx,[rsi+4]
        cmovbe  r11,rsi
        dec     ecx
        jnz     .next
.chosen:
        lea     rax,[fs_ext_dir_data]
        sub     r11,rax
        mov     [fs_ext_htree_slots+r10*2],r11w
        and     edx,0x0fffffff
        test    edx,edx
        jz      .invalid
        cmp     rdx,r13
        jae     .invalid
        movzx   ecx,byte [fs_ext_htree_levels]
.ancestor:
        cmp     edx,[fs_ext_htree_path+rcx*4]
        je      .invalid
        dec     ecx
        cmp     ecx,r10d
        jge     .ancestor
        cmp     dword [rsp+36],0
        je      .valid
        dec     dword [rsp+36]
        mov     ebp,edx
        call    .read
        test    eax,eax
        jnz     .out
        cmp     dword [fs_ext_dir_data],0
        jne     .invalid
        cmp     word [fs_ext_dir_data+4],bx
        jne     .invalid
        cmp     word [fs_ext_dir_data+6],0
        jne     .invalid
        mov     edi,8
        jmp     .index
.valid:
        mov     [fs_ext_htree_leaf],edx
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        add     rsp,16
        fs_leave
        ret

.read:
        sub     rsp,40
        mov     r9d,ebp
        imul    r9,rbx
        lea     rdx,[fs_ext_dir_data]
        mov     r8d,ebx
        mov     ecx,r12d
        call    fs_ext_read_data
        test    eax,eax
        jnz     .read_out
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .read_out
        mov     ecx,ebp
        call    fs_ext_directory_csum
.read_out:
        add     rsp,40
        ret
