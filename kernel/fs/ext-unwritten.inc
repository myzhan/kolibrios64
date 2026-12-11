; RCX external node byte offset. Seal the staged block before writing.
fs_ext_store_extent_leaf:
        fs_enter
        mov     rbx,rcx
        lea     r12,[fs_ext_tree]
        mov     rcx,r12
        call    fs_ext_seal_extent_node
        mov     rcx,rbx
        mov     rdx,r12
        mov     r8d,[fs_ext_block_size]
        call    fs_ext_store_bytes
        fs_leave
        ret

; RCX external node in memory.
fs_ext_seal_extent_node:
        fs_enter
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .out
        mov     rdx,rcx
        movzx   ecx,word [rdx+4]
        imul    ecx,12
        add     ecx,12
        lea     rbx,[rdx+rcx]
        mov     eax,[fs_ext_inode_seed]
        call    fs_ext_crc32c
        mov     [rbx],eax
.out:
        fs_leave
        ret

; Same inputs and outputs as fs_ext_allocate_data. Keep the allocated
; physical block and clear every byte outside the supplied payload.
fs_ext_convert_unwritten:
        fs_enter
        sub     rsp,16
        mov     r12,rdx
        mov     r13,r8
        mov     r14,r9
        mov     r15,r10
        mov     qword [rsp+32],0
        mov     [rsp+40],ecx
.stage:
        mov     ecx,[rsp+40]
        call    fs_ext_stage_unwritten
        cmp     eax,FS_ENOMEM
        je      .grow
        test    eax,eax
        jnz     .out
        mov     rbx,rdx
        mov     rbp,r8
        ; Reuse the block ownership check without changing the bitmap.
        call    fs_ext_prepare_release
        test    eax,eax
        jnz     .out
        call    fs_ext_clear_alloc_data
        lea     rdi,[fs_ext_alloc_data+r13]
        mov     rsi,r12
        mov     rcx,r14
        rep     movsb
        xor     edx,edx
        call    fs_ext_store_super
        test    eax,eax
        jnz     .out
        mov     r8d,[fs_ext_block_size]
        mov     rcx,r8
        imul    rcx,rbx
        lea     rdx,[fs_ext_alloc_data]
        call    fs_ext_store_bytes
        test    eax,eax
        jnz     .failed
        test    rbp,rbp
        jz      .publish
        mov     rcx,rbp
        call    fs_ext_store_extent_leaf
        test    eax,eax
        jnz     .failed
.publish:
        mov     rcx,[fs_ext_size]
        cmp     r15,rcx
        cmova   rcx,r15
        call    fs_ext_publish_length
        test    eax,eax
        jnz     .failed
        mov     [rsp+32],r14
        call    fs_ext_finish_allocation
        test    eax,eax
        jz      .out
.grow:
        ; A conversion can need two slots for the unwritten fragments.
        mov     ecx,[rsp+40]
        mov     edx,2
        call    fs_ext_grow_extent_leaf
        test    eax,eax
        jnz     .out
        jmp     .stage
.failed:
        mov     byte [fs_write_failed],1
.out:
        mov     rdx,[rsp+32]
        add     rsp,16
        fs_leave
        ret

; RCX logical block. Stage a modified leaf in scratch. Return the original
; data block in RDX and the modified leaf location (zero for inode) in R8.
fs_ext_stage_unwritten:
        fs_enter
        mov     r12d,ecx
        call    fs_ext_extent_leaf
        test    eax,eax
        jnz     .out
        mov     rbx,r8
        mov     r13,rdx
        movzx   eax,word [rbx+2]
        imul    eax,12
        lea     rdi,[rbx+rax+12]        ; end of used entries
        mov     rsi,rdi
.find:
        sub     rsi,12
        cmp     rsi,rbx
        jbe     .invalid
        cmp     r12d,[rsi]
        jb      .find
        mov     r15d,r12d
        sub     r15d,[rsi]             ; unwritten blocks before target
        movzx   ebp,word [rsi+4]
        sub     ebp,32768
        jbe     .invalid
        sub     ebp,r15d
        jbe     .invalid
        dec     ebp                    ; unwritten blocks after target
        movzx   r14d,word [rsi+6]
        shl     r14,32
        mov     eax,[rsi+8]
        or      r14,rax
        add     r14,r15

        ; Consecutive writes can reuse the initialized prefix or suffix
        ; even when the leaf has no spare slots for a new record.
        test    r15d,r15d
        jnz     .try_right
        lea     rax,[rbx+12]
        cmp     rsi,rax
        je      .try_right
        movzx   ecx,word [rsi-8]
        cmp     ecx,32768
        jae     .try_right
        mov     eax,[rsi-12]
        add     rax,rcx
        cmp     rax,r12
        jne     .try_right
        movzx   eax,word [rsi-6]
        shl     rax,32
        mov     edx,[rsi-4]
        or      rax,rdx
        add     rax,rcx
        cmp     rax,r14
        jne     .try_right
        inc     word [rsi-8]
        test    ebp,ebp
        jz      .remove
        mov     rcx,rsi
        jmp     .suffix
.try_right:
        test    ebp,ebp
        jnz     .split
        lea     rcx,[rsi+12]
        cmp     rcx,rdi
        je      .split
        movzx   r9d,word [rcx+4]
        cmp     r9d,32768
        jae     .split
        mov     eax,[rcx]
        dec     rax
        cmp     rax,r12
        jne     .split
        movzx   eax,word [rcx+6]
        shl     rax,32
        mov     edx,[rcx+8]
        or      rax,rdx
        dec     rax
        cmp     rax,r14
        jne     .split
        inc     r9d
        mov     rdx,r14
        mov     r8d,r12d
        call    fs_ext_set_extent_record
        test    r15d,r15d
        jz      .remove
        mov     eax,r15d
        or      eax,32768
        mov     [rsi+4],ax
        jmp     .ready
.remove:
        mov     rax,rdi
        mov     rdi,rsi
        add     rsi,12
        sub     rax,rsi
        shr     rax,2
        mov     ecx,eax
        rep     movsd
        dec     word [rbx+2]
        jmp     .ready
.split:
        xor     eax,eax
        xor     ecx,ecx
        test    r15d,r15d
        setnz   al
        test    ebp,ebp
        setnz   cl
        add     eax,ecx
        movzx   ecx,word [rbx+2]
        add     ecx,eax
        cmp     cx,[rbx+4]
        ja      .full
        mov     [rbx+2],cx
        test    eax,eax
        jz      .initialized
        imul    ecx,eax,12
        mov     rdx,rdi
        add     rdi,rcx
        lea     rcx,[rsi+12]
.shift:
        cmp     rdx,rcx
        je      .prefix
        sub     rdx,12
        sub     rdi,12
        mov     rax,[rdx]
        mov     [rdi],rax
        mov     eax,[rdx+8]
        mov     [rdi+8],eax
        jmp     .shift
.prefix:
        test    r15d,r15d
        jz      .initialized
        or      r15w,32768
        mov     [rsi+4],r15w
        add     rsi,12
.initialized:
        mov     rcx,rsi
        mov     rdx,r14
        mov     r8d,r12d
        mov     r9d,1
        call    fs_ext_set_extent_record
        test    ebp,ebp
        jz      .ready
        lea     rcx,[rsi+12]
.suffix:
        lea     rdx,[r14+1]
        lea     r8d,[r12+1]
        mov     r9d,ebp
        or      r9d,32768
        call    fs_ext_set_extent_record
.ready:
        mov     rdx,r14
        mov     r8,r13
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.full:
        mov     eax,FS_ENOMEM
.out:
        fs_leave
        ret

; RCX record, RDX physical block, R8D logical block, R9W encoded length.
fs_ext_set_extent_record:
        mov     [rcx],r8d
        mov     [rcx+4],r9w
        mov     [rcx+8],edx
        shr     rdx,32
        mov     [rcx+6],dx
        ret
