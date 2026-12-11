; EXT stores the running reflected CRC without a final complement.
; EAX seed, RDX buffer, ECX byte count. Return EAX, preserving RSI.
fs_ext_crc32c:
        lea     r8,[fs_ext_crc32c_table]
        test    ecx,ecx
        jz      .done
.byte:
        movzx   r9d,byte [rdx]
        xor     r9b,al
        shr     eax,8
        xor     eax,[r8+r9*4]
        inc     rdx
        dec     ecx
        jnz     .byte
.done:
        ret

align 4
fs_ext_crc32c_table:
repeat 256, index:0
        ext_crc_value = index
        repeat 8
                ext_crc_value = (ext_crc_value shr 1) xor ((ext_crc_value and 1) * 0x82f63b78)
        end repeat
        dd ext_crc_value
end repeat

; Same interface for the legacy group descriptor CRC, using polynomial 0x8005.
fs_ext_crc16:
        test    ecx,ecx
        jz      .done
.byte:
        xor     al,[rdx]
        inc     rdx
        mov     r8d,8
.bit:
        shr     eax,1
        sbb     r9d,r9d
        and     r9d,0xa001
        xor     eax,r9d
        dec     r8d
        jnz     .bit
        dec     ecx
        jnz     .byte
.done:
        ret

; ECX block group number. Check the descriptor currently in scratch.
fs_ext_group_csum:
        sub     rsp,40
        call    fs_ext_group_checksum
        cmp     ax,[fs_ext_desc+30]
        mov     eax,0
        mov     ecx,FS_EIO
        cmovne  eax,ecx
        add     rsp,40
        ret

; ECX block group number. Return the checksum for the scratch descriptor.
fs_ext_group_checksum:
        fs_enter
        mov     [rsp+32],ecx
        mov     r12w,[fs_ext_desc+30]
        mov     eax,[fs_ext_csum_seed]
        lea     rdx,[rsp+32]
        mov     ecx,4
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .legacy
        call    fs_ext_crc32c
        lea     rdx,[fs_ext_desc]
        mov     ecx,[fs_ext_desc_size]
        mov     word [rdx+30],0
        call    fs_ext_crc32c
        mov     [fs_ext_desc+30],r12w
        jmp     .out
.legacy:
        call    fs_ext_crc16
        lea     rdx,[fs_ext_desc]
        mov     ecx,30
        call    fs_ext_crc16
        lea     rdx,[fs_ext_desc+32]
        mov     ecx,[fs_ext_desc_size]
        sub     ecx,32
        call    fs_ext_crc16
.out:
        fs_leave
        ret

; ECX inode number. Form the inode seed used by its extent and directory blocks.
fs_ext_set_inode_seed:
        fs_enter
        mov     [rsp+32],ecx
        mov     eax,[fs_ext_inode+100]    ; inode generation
        mov     [rsp+36],eax
        mov     eax,[fs_ext_csum_seed]
        lea     rdx,[rsp+32]
        mov     ecx,8
        call    fs_ext_crc32c
        mov     [fs_ext_inode_seed],eax
        fs_leave
        ret

; ECX inode number. Verify the stored checksum.
fs_ext_inode_csum:
        fs_enter
        call    fs_ext_set_inode_seed
        call    fs_ext_inode_checksum
        cmp     ax,[fs_ext_inode+124]
        jne     .invalid
        cmp     dword [fs_ext_inode_size],128
        jbe     .valid
        cmp     word [fs_ext_inode+128],4
        jb      .valid
        shr     eax,16
        cmp     ax,[fs_ext_inode+130]
        jne     .invalid
.valid:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; Calculate the full checksum without changing the stored checksum fields.
fs_ext_inode_checksum:
        fs_enter
        lea     rbx,[fs_ext_inode]
        mov     ecx,[fs_ext_inode_size]
        movzx   r12d,word [rbx+124]
        mov     word [rbx+124],0
        mov     eax,[fs_ext_inode_seed]
        mov     rdx,rbx
        cmp     ecx,128
        jbe     .checksum_low
        cmp     word [rbx+128],4
        jb      .checksum_low
        movzx   r13d,word [rbx+130]
        mov     word [rbx+130],0
        call    fs_ext_crc32c
        mov     [rbx+130],r13w
        jmp     .out
.checksum_low:
        call    fs_ext_crc32c
.out:
        mov     [rbx+124],r12w
        fs_leave
        ret

; RCX logical block number. The current inode and directory block are in
; scratch. HTree index nodes use a different tail from directory leaves.
fs_ext_directory_leaf_csum:
        mov     edx,1
        jmp     fs_ext_directory_checksum
fs_ext_reseal_index_root:
        xor     ecx,ecx
fs_ext_reseal_index:
        mov     edx,2
        jmp     fs_ext_directory_checksum
fs_ext_directory_csum:
        xor     edx,edx
fs_ext_directory_checksum:
        fs_enter
        lea     rbx,[fs_ext_dir_data]
        mov     r12d,[fs_ext_block_size]
        mov     r14d,edx
        cmp     r14d,1
        je      .leaf
        test    dword [fs_ext_inode+32],EXT_INODE_INDEX
        jz      .leaf
        test    rcx,rcx
        jz      .index_root
        cmp     word [rbx+4],r12w
        jne     .leaf
        cmp     dword [rbx],0
        jne     .invalid
        cmp     word [rbx+6],0
        jne     .invalid
        mov     ecx,8
        jmp     .index
.index_root:
        cmp     word [rbx+4],12
        jne     .invalid
        lea     eax,[r12-12]
        cmp     [rbx+16],ax
        jne     .invalid
        cmp     dword [rbx+24],0
        jne     .invalid
        cmp     byte [rbx+29],8
        jne     .invalid
        mov     ecx,32
.index:
        movzx   eax,word [rbx+rcx]
        movzx   edx,word [rbx+rcx+2]
        test    edx,edx
        jz      .invalid
        cmp     edx,eax
        ja      .invalid
        lea     r13d,[rcx+rax*8]
        lea     eax,[r13d+8]
        cmp     eax,r12d
        ja      .invalid
        lea     ecx,[rcx+rdx*8]
        mov     rdx,rbx
        mov     eax,[fs_ext_inode_seed]
        call    fs_ext_crc32c
        lea     rdx,[rbx+r13]
        mov     ecx,4
        call    fs_ext_crc32c
        mov     dword [rsp+32],0
        lea     rdx,[rsp+32]
        mov     ecx,4
        call    fs_ext_crc32c
        cmp     r14d,2
        je      .reseal_index
        cmp     eax,[rbx+r13+4]
        jne     .invalid
        jmp     .valid
.reseal_index:
        mov     [rbx+r13+4],eax
        jmp     .valid
.leaf:
        lea     ecx,[r12-12]
        cmp     dword [rbx+rcx],0
        jne     .invalid
        cmp     dword [rbx+rcx+4],0xde00000c
        jne     .invalid
        mov     rdx,rbx
        mov     eax,[fs_ext_inode_seed]
        call    fs_ext_crc32c
        cmp     eax,[rbx+r12-4]
        jne     .invalid
.valid:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret
