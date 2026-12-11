; Internal JBD2 replay. Scan and validate before writing home blocks.
JBD_MAGIC = 0x98393bc0
JBD_COMPAT_CHECKSUM = 1
JBD_REVOKE = 1
JBD_64BIT = 2
JBD_ASYNC_COMMIT = 4
JBD_CSUM_V2 = 8
JBD_CSUM_V3 = 16
JBD_CSUM = JBD_CSUM_V2 or JBD_CSUM_V3
JBD_ESCAPE = 1
JBD_SAME_UUID = 2
JBD_LAST_TAG = 8
JBD_RECORD_REVOKE = 16
JBD_RECORD_JOURNAL = 32

; A hash entry is also a replay record. Pending records share the page
; allocator but enter the hash only when their commit has been validated.
JBD_NEXT = 0
JBD_TARGET = 8
JBD_SOURCE = 16
JBD_FLAGS = 24
JBD_TRANSACTION = 28
JBD_RECORD_SIZE = 32
JBD_BUCKETS = 4096
JBD_BAD_CHECKSUM = 1
JBD_COMMIT_HEADER_SIZE = 64

fs_jbd_recover:
        fs_enter
        mov     qword [fs_jbd_pages],0
        mov     qword [fs_jbd_pending],0
        cmp     dword [fs_ext_super_buf+0xe4],0
        jne     .invalid
        cmp     dword [fs_ext_super_buf+0xe8],0
        jne     .invalid
        test    dword [fs_ext_ro_features],EXT_RO_READONLY
        jnz     .invalid
        test    word [fs_ext_super_buf+0x3a],not EXT_STATE_CLEAN
        jnz     .invalid
        call    blk_can_flush
        test    eax,eax
        jz      .invalid
        mov     ecx,[fs_ext_super_buf+0xe0]
        cmp     ecx,EXT_ROOT_INODE
        jbe     .invalid
        call    fs_ext_inode_read
        test    eax,eax
        jnz     .out
        mov     ax,[fs_ext_inode]
        and     ax,EXT_MODE_MASK
        cmp     ax,EXT_MODE_FILE
        jne     .invalid
        xor     ecx,ecx
        call    fs_ext_map_block
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     [fs_jbd_super_block],rdx
        mov     rcx,rdx
        lea     rdx,[fs_jbd_super]
        call    fs_jbd_read_block
        test    eax,eax
        jnz     .out
        call    fs_jbd_check_super
        test    eax,eax
        jnz     .out
        cmp     dword [fs_jbd_cursor],0
        je      .clear_recover

        lea     rdi,[fs_jbd_hash]
        xor     eax,eax
        mov     ecx,JBD_BUCKETS
        rep     stosq
        mov     dword [fs_jbd_page_used],4096
        mov     dword [fs_jbd_transaction],1
        mov     dword [fs_jbd_crc_v1],-1
        xor     ebx,ebx
.protect:
        ; Guard every possible journal data source against replay writes.
        mov     ecx,ebx
        call    fs_ext_map_block
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     r12,rdx
        mov     rcx,rdx
        call    fs_jbd_find
        test    rax,rax
        jnz     .invalid
        call    fs_jbd_new
        test    rax,rax
        jz      .no_memory
        mov     [rax+JBD_TARGET],r12
        mov     dword [rax+JBD_FLAGS],JBD_RECORD_JOURNAL
        mov     rcx,r12
        call    fs_jbd_bucket
        mov     rdx,[fs_jbd_hash+r8*8]
        mov     [rax+JBD_NEXT],rdx
        mov     [fs_jbd_hash+r8*8],rax
        inc     ebx
        cmp     ebx,[fs_jbd_length]
        jb      .protect

.scan:
        cmp     dword [fs_jbd_remaining],0
        je      .apply
        lea     rdx,[fs_jbd_header]
        call    fs_jbd_next_block
        test    eax,eax
        jnz     .out
        lea     rbx,[fs_jbd_header]
        cmp     dword [rbx],JBD_MAGIC
        jne     .apply
        mov     eax,[rbx+8]
        cmp     eax,[fs_jbd_sequence]
        jne     .apply
        mov     eax,[rbx+4]
        bswap   eax
        cmp     eax,1
        je      .descriptor
        cmp     eax,2
        je      .commit
        cmp     eax,5
        jne     .invalid
        call    fs_jbd_revokes
        jmp     .scanned
.descriptor:
        call    fs_jbd_descriptor
.scanned:
        cmp     eax,JBD_BAD_CHECKSUM
        je      .checksum_failure
        test    eax,eax
        jnz     .out
        jmp     .scan
.commit:
        call    fs_jbd_check_commit
        test    eax,eax
        jnz     .checksum_failure
        test    dword [fs_jbd_compat],JBD_COMPAT_CHECKSUM
        jz      .committed
        cmp     word [rbx+12],0x0401    ; CRC32, four bytes
        jne     .invalid
        mov     eax,[rbx+16]
        bswap   eax
        cmp     eax,[fs_jbd_crc_v1]
        jne     .checksum_failure
        mov     dword [fs_jbd_crc_v1],-1
.committed:
        call    fs_jbd_commit
        mov     eax,[fs_jbd_cursor]
        mov     [fs_jbd_head],eax
        mov     eax,[fs_jbd_sequence]
        bswap   eax
        inc     eax
        bswap   eax
        mov     [fs_jbd_sequence],eax
        inc     dword [fs_jbd_transaction]
        jmp     .scan

.checksum_failure:
        test    dword [fs_jbd_features],JBD_ASYNC_COMMIT
        jz      .invalid
        ; An async commit can reach storage before its data. Reject
        ; damage in the middle of the log, keeping all home blocks intact.
        call    fs_jbd_check_later_commits
        test    eax,eax
        jnz     .out
.apply:
        call    fs_jbd_apply
        test    eax,eax
        jnz     .out
        call    blk_flush
        test    eax,eax
        jnz     .out
        mov     eax,[fs_jbd_sequence]
        bswap   eax
        inc     eax                     ; skip the incomplete transaction ID
        bswap   eax
        mov     [fs_jbd_super+0x18],eax
        mov     dword [fs_jbd_super+0x1c],0
        mov     eax,[fs_jbd_head]
        bswap   eax
        mov     [fs_jbd_super+0x58],eax
        test    dword [fs_jbd_features],JBD_CSUM
        jz      .store_journal
        call    fs_jbd_super_crc
        bswap   eax
        mov     [fs_jbd_super+0xfc],eax
.store_journal:
        mov     rcx,[fs_jbd_super_block]
        lea     rdx,[fs_jbd_super]
        call    fs_jbd_write_block
        test    eax,eax
        jnz     .out
        call    blk_flush
        test    eax,eax
        jnz     .out
.clear_recover:
        and     dword [fs_ext_super_buf+0x60],not EXT_INCOMPAT_RECOVER
        movzx   edx,word [fs_ext_super_buf+0x3a]
        call    fs_ext_store_super
        test    eax,eax
        jnz     .out
        call    blk_flush
        jmp     .out
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.no_memory:
        mov     eax,FS_ENOMEM
.out:
        mov     ebx,eax
        mov     rsi,[fs_jbd_pages]
.free:
        test    rsi,rsi
        jz      .done
        mov     rcx,rsi
        mov     rsi,[rsi]
        call    pmm_free_page
        jmp     .free
.done:
        mov     eax,ebx
        fs_leave
        ret

fs_jbd_check_super:
        fs_enter
        lea     rbx,[fs_jbd_super]
        cmp     dword [rbx],JBD_MAGIC
        jne     .invalid
        cmp     dword [rbx+4],0x04000000
        jne     .invalid
        mov     eax,[rbx+0xc]
        bswap   eax
        cmp     eax,[fs_ext_block_size]
        jne     .invalid
        mov     ecx,[rbx+0x10]
        bswap   ecx
        imul    rax,rcx
        mov     edx,[fs_ext_inode+108]
        shl     rdx,32
        mov     edi,[fs_ext_inode+4]
        or      rdx,rdi
        cmp     rdx,rax
        jb      .invalid
        mov     edx,[rbx+0x14]
        bswap   edx
        test    edx,edx
        jz      .invalid
        cmp     edx,ecx
        jae     .invalid
        mov     [fs_jbd_length],ecx
        mov     [fs_jbd_first],edx
        mov     eax,[rbx+0x1c]
        bswap   eax
        mov     [fs_jbd_cursor],eax
        mov     [fs_jbd_head],eax
        test    eax,eax
        jz      .features
        cmp     eax,edx
        jb      .invalid
        cmp     eax,ecx
        jae     .invalid
.features:
        sub     ecx,edx
        mov     [fs_jbd_remaining],ecx
        mov     eax,[rbx+0x18]
        mov     [fs_jbd_sequence],eax
        mov     eax,[rbx+0x20]
        or      eax,[rbx+0x2c]
        or      eax,[rbx+0x54]
        jnz     .invalid
        cmp     dword [rbx+0x40],0x01000000
        jne     .invalid
        mov     rax,[rbx+0x30]
        cmp     rax,[fs_ext_super_buf+0x68]
        jne     .invalid
        mov     rax,[rbx+0x38]
        cmp     rax,[fs_ext_super_buf+0x70]
        jne     .invalid
        mov     eax,[rbx+0x24]
        bswap   eax
        test    eax,not JBD_COMPAT_CHECKSUM
        jnz     .invalid
        mov     [fs_jbd_compat],eax
        mov     eax,[rbx+0x28]
        bswap   eax
        test    eax,not (JBD_REVOKE or JBD_64BIT or JBD_ASYNC_COMMIT or JBD_CSUM)
        jnz     .invalid
        mov     edx,eax
        and     edx,JBD_CSUM
        cmp     edx,JBD_CSUM
        je      .invalid
        mov     [fs_jbd_features],eax
        mov     r12d,8
        test    eax,JBD_64BIT
        jz      .tag_size
        mov     r12d,12
.tag_size:
        mov     r13d,[fs_ext_block_size]
        test    eax,JBD_CSUM
        jnz     .crc32c
        test    eax,JBD_ASYNC_COMMIT
        jz      .valid
        cmp     dword [fs_jbd_compat],JBD_COMPAT_CHECKSUM
        jne     .invalid
        jmp     .valid
.crc32c:
        cmp     dword [fs_jbd_compat],0
        jne     .invalid
        cmp     byte [rbx+0x50],4
        jne     .invalid
        mov     esi,[rbx+0xfc]
        call    fs_jbd_super_crc
        bswap   eax
        mov     [rbx+0xfc],esi
        cmp     eax,esi
        jne     .invalid
        mov     eax,-1
        lea     rdx,[rbx+0x30]
        mov     ecx,16
        call    fs_ext_crc32c
        mov     [fs_jbd_seed],eax
        add     r12d,2
        mov     eax,16
        test    dword [fs_jbd_features],JBD_CSUM_V3
        cmovnz  r12d,eax
        sub     r13d,4
.valid:
        mov     [fs_jbd_tag_size],r12d
        mov     [fs_jbd_header_limit],r13d
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

fs_jbd_super_crc:
        mov     dword [fs_jbd_super+0xfc],0
        mov     eax,-1
        lea     rdx,[fs_jbd_super]
        mov     ecx,1024
        jmp     fs_ext_crc32c

; RDX destination. Return source physical block in RDX on success.
fs_jbd_next_block:
        fs_enter
        mov     rdi,rdx
        cmp     dword [fs_jbd_remaining],0
        je      .invalid
        dec     dword [fs_jbd_remaining]
        mov     ecx,[fs_jbd_cursor]
        lea     eax,[rcx+1]
        cmp     eax,[fs_jbd_length]
        cmovae  eax,[fs_jbd_first]
        mov     [fs_jbd_cursor],eax
        call    fs_ext_map_block
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     rbx,rdx
        mov     rcx,rdx
        mov     rdx,rdi
        call    fs_jbd_read_block
        mov     rdx,rbx
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

fs_jbd_read_block:
        mov     r8d,[fs_ext_block_size]
        imul    rcx,r8
        jmp     fs_ext_bytes_read

fs_jbd_write_block:
        mov     r8d,[fs_ext_block_size]
        imul    rcx,r8
        jmp     fs_ext_store_bytes

; ECX checksum offset within the current header block.
fs_jbd_check_header:
        lea     rdx,[fs_jbd_header]
fs_jbd_check_block:
        xor     eax,eax
        test    dword [fs_jbd_features],JBD_CSUM
        jz      .out
        sub     rsp,56
        lea     rax,[rdx+rcx]
        mov     [rsp+32],rax
        mov     ecx,[rax]
        mov     [rsp+40],ecx
        mov     dword [rax],0
        mov     eax,[fs_jbd_seed]
        mov     ecx,[fs_ext_block_size]
        call    fs_ext_crc32c
        bswap   eax
        mov     rdx,[rsp+32]
        mov     ecx,[rsp+40]
        mov     [rdx],ecx
        add     rsp,56
        cmp     eax,ecx
        jne     .invalid
        xor     eax,eax
.out:
        ret
.invalid:
        mov     eax,JBD_BAD_CHECKSUM
        ret

fs_jbd_check_commit:
        fs_enter
        mov     ecx,16
        call    fs_jbd_check_header
        test    eax,eax
        jz      .out
        ; Linux accepts a written commit header when the remaining bytes
        ; contain old disk data but match the checksum when zero-filled.
        lea     rdi,[fs_jbd_data]
        lea     rsi,[fs_jbd_header]
        mov     ecx,JBD_COMMIT_HEADER_SIZE/8
        rep     movsq
        mov     ecx,[fs_ext_block_size]
        sub     ecx,JBD_COMMIT_HEADER_SIZE
        shr     ecx,3
        xor     eax,eax
        rep     stosq
        lea     rdx,[fs_jbd_data]
        mov     ecx,16
        call    fs_jbd_check_block
.out:
        fs_leave
        ret

; No record after a checksum failure joins the committed replay plan.
; Inspect the rest of the ring for later commits even if a damaged
; descriptor left us unable to find the boundaries of its data.
fs_jbd_check_later_commits:
        fs_enter
        mov     ebx,[fs_jbd_sequence]
        bswap   ebx
        mov     r12d,[fs_jbd_length]
        sub     r12d,[fs_jbd_first]
.next:
        cmp     dword [fs_jbd_remaining],0
        je      .done
        lea     rdx,[fs_jbd_header]
        call    fs_jbd_next_block
        test    eax,eax
        jnz     .out
        cmp     dword [fs_jbd_header],JBD_MAGIC
        jne     .next
        cmp     dword [fs_jbd_header+4],0x02000000
        jne     .next
        mov     eax,[fs_jbd_header+8]
        bswap   eax
        sub     eax,ebx
        jz      .next
        cmp     eax,r12d
        jae     .next
        test    dword [fs_jbd_compat],JBD_COMPAT_CHECKSUM
        jz      .crc32c
        ; V1 has no standalone commit checksum. A well-formed later
        ; commit is sufficient reason to refuse a truncated replay.
        cmp     word [fs_jbd_header+12],0x0401
        jne     .next
        jmp     .invalid
.crc32c:
        call    fs_jbd_check_commit
        test    eax,eax
        jnz     .next
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.done:
        xor     eax,eax
.out:
        fs_leave
        ret

fs_jbd_descriptor:
        fs_enter
        mov     ecx,[fs_jbd_header_limit]
        call    fs_jbd_check_header
        test    eax,eax
        jnz     .out
        test    dword [fs_jbd_compat],JBD_COMPAT_CHECKSUM
        jz      .tags
        lea     rdx,[fs_jbd_header]
        call    fs_jbd_crc32_be
.tags:
        lea     rbx,[fs_jbd_header+12]
        mov     r13d,[fs_jbd_header_limit]
        add     r13,fs_jbd_header
.next:
        mov     eax,[fs_jbd_tag_size]
        lea     r12,[rbx+rax]
        cmp     r12,r13
        ja      .invalid
        mov     r14d,[rbx]
        bswap   r14d
        movzx   ebp,word [rbx+6]
        ror     bp,8
        test    dword [fs_jbd_features],JBD_CSUM_V3
        jz      .flags
        mov     ebp,[rbx+4]
        bswap   ebp
.flags:
        test    ebp,not (JBD_ESCAPE or JBD_SAME_UUID or JBD_LAST_TAG)
        jnz     .invalid
        test    dword [fs_jbd_features],JBD_64BIT
        jz      .uuid
        mov     eax,[rbx+8]
        bswap   eax
        shl     rax,32
        or      r14,rax
.uuid:
        test    ebp,JBD_SAME_UUID
        jnz     .data
        add     r12,16
        cmp     r12,r13
        ja      .invalid
        mov     rax,[r12-16]
        cmp     rax,[fs_jbd_super+0x30]
        jne     .invalid
        mov     rax,[r12-8]
        cmp     rax,[fs_jbd_super+0x38]
        jne     .invalid
.data:
        ; Exhausting the ring without a commit discards this transaction.
        cmp     dword [fs_jbd_remaining],0
        je      .ok
        lea     rdx,[fs_jbd_data]
        call    fs_jbd_next_block
        test    eax,eax
        jnz     .out
        mov     r15,rdx
        test    dword [fs_jbd_compat],JBD_COMPAT_CHECKSUM
        jz      .data_v2or3
        lea     rdx,[fs_jbd_data]
        call    fs_jbd_crc32_be
        jmp     .record
.data_v2or3:
        test    dword [fs_jbd_features],JBD_CSUM
        jz      .record
        mov     eax,[fs_jbd_seed]
        lea     rdx,[fs_jbd_header+8]
        mov     ecx,4
        call    fs_ext_crc32c
        lea     rdx,[fs_jbd_data]
        mov     ecx,[fs_ext_block_size]
        call    fs_ext_crc32c
        test    dword [fs_jbd_features],JBD_CSUM_V3
        jz      .short_checksum
        bswap   eax
        cmp     eax,[rbx+12]
        jne     .bad_checksum
        jmp     .record
.short_checksum:
        ror     ax,8
        cmp     ax,[rbx+4]
        jne     .bad_checksum
.record:
        mov     rcx,r14
        mov     rdx,r15
        mov     r8d,ebp
        and     r8d,JBD_ESCAPE
        call    fs_jbd_queue
        test    eax,eax
        jnz     .out
        mov     rbx,r12
        test    ebp,JBD_LAST_TAG
        jz      .next
.ok:
        xor     eax,eax
        jmp     .out
.bad_checksum:
        mov     eax,JBD_BAD_CHECKSUM
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; The original JBD2 format accumulates a non-reflected CRC across
; descriptor blocks and their following data blocks, excluding revokes.
fs_jbd_crc32_be:
        mov     eax,[fs_jbd_crc_v1]
        mov     ecx,[fs_ext_block_size]
        lea     r8,[fs_jbd_crc32_be_table]
.next:
        mov     r9d,eax
        shr     r9d,24
        xor     r9b,[rdx]
        shl     eax,8
        xor     eax,[r8+r9*4]
        inc     rdx
        dec     ecx
        jnz     .next
        mov     [fs_jbd_crc_v1],eax
        ret

align 4
fs_jbd_crc32_be_table:
repeat 256, index:0
        jbd_crc_value = index shl 24
        repeat 8
                jbd_crc_value = ((jbd_crc_value shl 1) and 0xffffffff) xor ((jbd_crc_value shr 31) * 0x04c11db7)
        end repeat
        dd jbd_crc_value
end repeat

fs_jbd_revokes:
        fs_enter
        test    dword [fs_jbd_features],JBD_REVOKE
        jz      .invalid
        mov     ecx,[fs_jbd_header_limit]
        call    fs_jbd_check_header
        test    eax,eax
        jnz     .out
        mov     r12d,[fs_jbd_header+12]
        bswap   r12d
        cmp     r12d,16
        jb      .invalid
        cmp     r12d,[fs_jbd_header_limit]
        ja      .invalid
        mov     ebp,4
        test    dword [fs_jbd_features],JBD_64BIT
        jz      .align
        mov     ebp,8
.align:
        lea     eax,[rbp-1]
        test    r12d,eax
        jnz     .invalid
        mov     ebx,16
.next:
        cmp     ebx,r12d
        jae     .done
        mov     ecx,[fs_jbd_header+rbx]
        bswap   ecx
        cmp     ebp,4
        je      .record
        mov     rcx,[fs_jbd_header+rbx]
        bswap   rcx
.record:
        xor     edx,edx
        mov     r8d,JBD_RECORD_REVOKE
        call    fs_jbd_queue
        test    eax,eax
        jnz     .out
        add     ebx,ebp
        jmp     .next
.done:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX target, RDX source, R8D flags. All replay data remain on the journal.
fs_jbd_queue:
        fs_enter
        mov     rbx,rcx
        mov     r12,rdx
        mov     r13d,r8d
        cmp     rcx,[fs_ext_blocks]
        jae     .invalid
        call    fs_jbd_find
        test    rax,rax
        jz      .new
        test    dword [rax+JBD_FLAGS],JBD_RECORD_JOURNAL
        jnz     .invalid
.new:
        call    fs_jbd_new
        test    rax,rax
        jz      .no_memory
        mov     rcx,[fs_jbd_pending]
        mov     [rax+JBD_NEXT],rcx
        mov     [rax+JBD_TARGET],rbx
        mov     [rax+JBD_SOURCE],r12
        mov     [rax+JBD_FLAGS],r13d
        mov     [fs_jbd_pending],rax
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.no_memory:
        mov     eax,FS_ENOMEM
.out:
        fs_leave
        ret

fs_jbd_commit:
        mov     r10,[fs_jbd_pending]
        mov     qword [fs_jbd_pending],0
.next:
        test    r10,r10
        jz      .done
        mov     rcx,[r10+JBD_TARGET]
        mov     r11,[r10+JBD_NEXT]
        call    fs_jbd_find
        mov     edx,[fs_jbd_transaction]
        test    rax,rax
        jz      .insert
        cmp     edx,[rax+JBD_TRANSACTION]
        jne     .replace
        ; The list is in reverse log order. A revoke suppresses all
        ; data from the same transaction, regardless of record order.
        test    dword [r10+JBD_FLAGS],JBD_RECORD_REVOKE
        jz      .advance
.replace:
        mov     rcx,[r10+JBD_SOURCE]
        mov     [rax+JBD_SOURCE],rcx
        mov     ecx,[r10+JBD_FLAGS]
        mov     [rax+JBD_FLAGS],ecx
        jmp     .stamp
.insert:
        mov     rax,r10
        mov     rcx,[fs_jbd_hash+r8*8]
        mov     [rax+JBD_NEXT],rcx
        mov     [fs_jbd_hash+r8*8],rax
.stamp:
        mov     [rax+JBD_TRANSACTION],edx
.advance:
        mov     r10,r11
        jmp     .next
.done:
        ret

; RCX target. RAX entry or zero, R8D bucket. Leaves R10 and R11 intact.
fs_jbd_find:
        call    fs_jbd_bucket
        mov     rax,[fs_jbd_hash+r8*8]
.next:
        test    rax,rax
        jz      .done
        cmp     [rax+JBD_TARGET],rcx
        je      .done
        mov     rax,[rax+JBD_NEXT]
        jmp     .next
.done:
        ret

fs_jbd_bucket:
        mov     r8,rcx
        shr     r8,12
        xor     r8d,ecx
        and     r8d,JBD_BUCKETS-1
        ret

fs_jbd_new:
        mov     ecx,[fs_jbd_page_used]
        cmp     ecx,4096-JBD_RECORD_SIZE
        jbe     .slot
        sub     rsp,40
        call    pmm_alloc_page
        add     rsp,40
        test    eax,eax
        jnz     .failed
        mov     rax,[fs_jbd_pages]
        mov     [rdx],rax
        mov     [fs_jbd_pages],rdx
        mov     ecx,JBD_RECORD_SIZE
.slot:
        mov     rax,[fs_jbd_pages]
        add     rax,rcx
        add     ecx,JBD_RECORD_SIZE
        mov     [fs_jbd_page_used],ecx
        ret
.failed:
        xor     eax,eax
        ret

fs_jbd_apply:
        fs_enter
        xor     ecx,ecx
        cmp     dword [fs_ext_block_size],1024
        sete    cl
        mov     r14,rcx
        call    fs_jbd_find
        mov     r15,rax
        test    r15,r15
        jz      .home
        test    dword [r15+JBD_FLAGS],JBD_RECORD_REVOKE or JBD_RECORD_JOURNAL
        jnz     .home
        mov     rcx,[r15+JBD_SOURCE]
        lea     rdx,[fs_jbd_home_super]
        call    fs_jbd_read_block
        test    eax,eax
        jnz     .out
        lea     rbx,[fs_jbd_home_super]
        test    dword [r15+JBD_FLAGS],JBD_ESCAPE
        jz      .super_offset
        mov     dword [rbx],JBD_MAGIC
.super_offset:
        test    r14,r14
        jnz     .validate
        add     rbx,1024
.validate:
        call    fs_jbd_validate_home_super
        test    eax,eax
        jnz     .out
        or      dword [rbx+0x60],EXT_INCOMPAT_RECOVER
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .keep_super
        mov     eax,-1
        mov     rdx,rbx
        mov     ecx,1020
        call    fs_ext_crc32c
        mov     [rbx+1020],eax
.keep_super:
        mov     rsi,rbx
        lea     rdi,[fs_ext_super_buf]
        mov     ecx,128
        rep     movsq
        mov     rcx,r14
        lea     rdx,[fs_jbd_home_super]
        call    fs_jbd_write_block
        test    eax,eax
        jnz     .out
.home:
        xor     ebx,ebx
.bucket:
        mov     r12,[fs_jbd_hash+rbx*8]
.entry:
        test    r12,r12
        jz      .next_bucket
        test    dword [r12+JBD_FLAGS],JBD_RECORD_REVOKE or JBD_RECORD_JOURNAL
        jnz     .advance
        cmp     [r12+JBD_TARGET],r14
        je      .advance
        mov     rcx,[r12+JBD_SOURCE]
        lea     rdx,[fs_jbd_data]
        call    fs_jbd_read_block
        test    eax,eax
        jnz     .out
        test    dword [r12+JBD_FLAGS],JBD_ESCAPE
        jz      .write
        mov     dword [fs_jbd_data],JBD_MAGIC
.write:
        mov     rcx,[r12+JBD_TARGET]
        lea     rdx,[fs_jbd_data]
        call    fs_jbd_write_block
        test    eax,eax
        jnz     .out
.advance:
        mov     r12,[r12+JBD_NEXT]
        jmp     .entry
.next_bucket:
        inc     ebx
        cmp     ebx,JBD_BUCKETS
        jb      .bucket
        xor     eax,eax
.out:
        fs_leave
        ret

; RBX points to the logged EXT superblock. Geometry must remain valid
; across an interrupted replay, including the location of the journal.
fs_jbd_validate_home_super:
        cmp     word [rbx+0x38],0xef53
        jne     .invalid
        test    word [rbx+0x3a],not EXT_STATE_CLEAN
        jnz     .invalid
        cmp     dword [rbx+0xe8],0
        jne     .invalid
        lea     rdx,[fs_ext_super_buf]
        mov     eax,[rbx+0x60]
        xor     eax,[rdx+0x60]
        test    eax,not EXT_INCOMPAT_RECOVER
        jnz     .invalid
        iterate offset, 0, 4, 0x14, 0x18, 0x1c, 0x20, 0x28, 0x48, 0x4c, 0x58, 0x5c, 0x64, 0x68, 0x6c, 0x70, 0x74, 0xe0, 0xe4, 0x150, 0x270
                mov     eax,[rbx+offset]
                cmp     eax,[rdx+offset]
                jne     .invalid
        end iterate
        mov     ax,[rbx+0xfe]
        cmp     ax,[rdx+0xfe]
        jne     .invalid
        test    dword [fs_ext_ro_features],EXT_RO_METADATA_CSUM
        jz      .ok
        cmp     byte [rbx+0x175],1
        jne     .invalid
        sub     rsp,40
        mov     eax,-1
        mov     rdx,rbx
        mov     ecx,1020
        call    fs_ext_crc32c
        add     rsp,40
        cmp     eax,[rbx+1020]
        jne     .invalid
.ok:
        xor     eax,eax
        ret
.invalid:
        mov     eax,FS_EIO
        ret
