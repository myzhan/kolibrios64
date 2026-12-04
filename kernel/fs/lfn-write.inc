; RCX/EDX = final UTF-8 component. Reject reserved characters and
; identify names that cannot be stored in a single short record.
fs_lfn_write_component:
        cmp     byte [rcx + rdx - 1], '.'
        je      .invalid
        cmp     byte [rcx + rdx - 1], ' '
        je      .invalid
        xor     eax, eax
        lea     r8, [.reserved]
.byte:
        movzx   r9d, byte [rcx]
        cmp     r9d, 0x20
        jb      .invalid
        cmp     r9d, 0x7f
        je      .invalid
        xor     r10d, r10d
.check:
        cmp     r10d, .reserved_end - .reserved
        jae     .long
        cmp     r9b, [r8 + r10]
        je      .classify
        inc     r10d
        jmp     .check
.classify:
        cmp     r10d, .long_only - .reserved
        jb      .invalid
        jmp     .needs_long
.long:
        cmp     r9d, 0x80
        jb      .next
.needs_long:
        mov     eax, 1
.next:
        inc     rcx
        dec     edx
        jnz     .byte
        ret
.invalid:
        mov     eax, FS_EINVAL
        ret
.reserved:
        db '"*/:<>?\|'
.long_only:
        db ' +,;=[]'
.reserved_end:

; Reserve a short alias for a new long name. Keep an alphanumeric
; extension when available and retry collisions within the directory.
fs_lfn_choose_alias:
        fs_enter
        mov     dword [fs_write_name], 'K64~'
        mov     word [fs_write_name + 8], '  '
        mov     byte [fs_write_name + 10], ' '
        lea     rsi, [rcx + rdx]
        mov     rdi, rsi
.dot:
        cmp     rsi, rcx
        je      .counter
        dec     rsi
        cmp     byte [rsi], '.'
        jne     .dot
        cmp     rsi, rcx
        je      .counter
        inc     rsi
        xor     ecx, ecx
.extension:
        cmp     rsi, rdi
        jae     .counter
        lodsb
        cmp     al, 'a'
        jb      .digit
        cmp     al, 'z'
        ja      .counter
        sub     al, 32
        jmp     .store
.digit:
        cmp     al, '0'
        jb      .counter
        cmp     al, '9'
        jbe     .store
        cmp     al, 'A'
        jb      .counter
        cmp     al, 'Z'
        ja      .counter
.store:
        mov     [fs_write_name + rcx + 8], al
        inc     ecx
        cmp     ecx, 3
        jb      .extension
.counter:
        mov     ebx, 1
.try:
        mov     eax, ebx
        lea     rsi, [.hex]
        lea     rdi, [fs_write_name + 7]
        mov     ecx, 4
.suffix:
        mov     edx, eax
        and     edx, 15
        mov     dl, [rsi + rdx]
        mov     [rdi], dl
        dec     rdi
        shr     eax, 4
        loop    .suffix
        mov     rcx, [fs_parent]
        lea     rdx, [fs_write_name]
        xor     r8d, r8d
        call    fs_dir_find
        cmp     eax, FS_ENOENT
        je      .free
        test    eax, eax
        jnz     .out
        inc     ebx
        cmp     ebx, 0x10000
        jb      .try
        mov     eax, FS_ENOMEM
        jmp     .out
.free:
        mov     dl, [fs_lfn_slots]
        mov     [fs_write_lfn_count], dl
.out:
        fs_leave
        ret
.hex:
        db '0123456789ABCDEF'

; Find consecutive deleted or unused slots for the entire name set.
; Keep the location of the next terminator if the run consumes it.
fs_lfn_choose_entry:
        fs_enter
        mov     qword [fs_write_end_lba], 0
        mov     byte [fs_write_consumes_end], 0
        mov     r12, [fs_parent]
        test    r12, r12
        cmovz   r12, [fs_root_cluster]
        mov     rbx, [fs_clusters]
        xor     esi, esi                ; consecutive free slots
        movzx   edi, byte [fs_write_lfn_count]
        inc     edi                     ; include the short entry
.cluster:
        cmp     r12, 2
        jb      .io
        mov     rax, [fs_clusters]
        add     rax, 2
        cmp     r12, rax
        jae     .io
        mov     rcx, r12
        call    fs_cluster_lba
        mov     r13, rax
        mov     r14, [fs_spc]
.sector:
        mov     rcx, r13
        call    fs_sec_read
        test    eax, eax
        jnz     .out
        xor     r15d, r15d
.slot:
        cmp     esi, edi
        je      .save_end
        cmp     byte [fs_write_consumes_end], 0
        jne     .free
        mov     al, [fs_sec_cache + r15]
        test    al, al
        jz      .unused
        cmp     al, FS_DIR_DELETED
        je      .free
        xor     esi, esi
        jmp     .next_slot
.unused:
        mov     byte [fs_write_consumes_end], 1
.free:
        mov     ecx, esi
        shl     ecx, 4
        lea     rdx, [fs_write_lfn_slots]
        mov     [rdx + rcx], r13
        mov     [rdx + rcx + 8], r15
        inc     esi
        cmp     esi, edi
        jne     .next_slot
        cmp     byte [fs_write_consumes_end], 0
        je      .ready
.next_slot:
        add     r15d, FS_ENTRY_SIZE
        cmp     r15d, FS_SECTOR_SIZE
        jb      .slot
        inc     r13
        dec     r14
        jnz     .sector
        mov     rcx, r12
        call    fs_fat_entry
        test    eax, eax
        jnz     .out
        cmp     edx, FS_FAT32_EOC_MIN
        jae     .end_chain
        mov     r12, rdx
        dec     rbx
        jnz     .cluster
        jmp     .io
.end_chain:
        cmp     esi, edi
        je      .ready
        call    fs_alloc_cluster
        test    eax, eax
        jnz     .out
        mov     rbp, rdx
        mov     rcx, rbp
        xor     edx, edx
        xor     r8d, r8d
        call    fs_fill_cluster
        test    eax, eax
        jnz     .release
        mov     rcx, r12
        mov     rdx, rbp
        call    fs_fat_store
        test    eax, eax
        jnz     .out
        mov     r12, rbp
        jmp     .cluster
.save_end:
        mov     [fs_write_end_lba], r13
        mov     [fs_write_end_offset], r15
.ready:
        mov     ecx, edi
        dec     ecx
        shl     ecx, 4
        lea     rdx, [fs_write_lfn_slots]
        mov     rax, [rdx + rcx]
        mov     [fs_entry_lba], rax
        mov     rax, [rdx + rcx + 8]
        mov     [fs_entry_offset], rax
        xor     eax, eax
        jmp     .out
.release:
        mov     ebx, eax
        mov     rcx, rbp
        call    fs_release_chain
        mov     eax, ebx
        jmp     .out
.io:
        mov     eax, FS_EIO
.out:
        fs_leave
        ret

fs_lfn_commit:
        fs_enter
        call    fs_lfn_stage
        test    eax, eax
        jnz     .out
        call    fs_publish_short_entry
.out:
        fs_leave
        ret

; Write the destination's long slots while its short slot stays hidden.
fs_lfn_stage:
        fs_enter
        cmp     byte [fs_write_consumes_end], 0
        je      .staged
        mov     rcx, [fs_write_end_lba]
        test    rcx, rcx
        jz      .hide_alias
        mov     rdx, [fs_write_end_offset]
        xor     r8d, r8d
        call    fs_mark_dir_slot
        test    eax, eax
        jnz     .out
.hide_alias:
        mov     rcx, [fs_entry_lba]
        mov     rdx, [fs_entry_offset]
        xor     r8d, r8d
        call    fs_mark_dir_slot
        test    eax, eax
        jnz     .out
.staged:
        fs_leave
        jmp     fs_lfn_write_units
.out:
        fs_leave
        ret

; Publish the long slots from the tail toward the first one.
fs_lfn_write_units:
        fs_enter
        xor     eax, eax
        movzx   r12d, byte [fs_write_lfn_count]
        test    r12d, r12d
        jz      .out
        lea     rcx, [fs_write_name]
        call    fs_lfn_checksum
        mov     [fs_lfn_write_slot + 13], al
        mov     byte [fs_lfn_write_slot + 11], FS_ATTR_LFN
        mov     ebx, r12d
        mov     r13d, 1
        lea     rsi, [fs_lfn_units]
        lea     rbp, [fs_write_lfn_slots]
.slot:
        dec     ebx
        mov     eax, r13d
        test    ebx, ebx
        jnz     .ordinal
        or      eax, FS_LFN_LAST_SLOT
.ordinal:
        mov     [fs_lfn_write_slot], al
        lea     r9, [fs_lfn_slot_offsets]
        xor     ecx, ecx
.unit:
        lodsw
        movzx   edx, byte [r9 + rcx]
        mov     [fs_lfn_write_slot + rdx], ax
        inc     ecx
        cmp     ecx, FS_LFN_SLOT_UNITS
        jb      .unit
        mov     eax, ebx
        shl     eax, 4
        mov     rcx, [rbp + rax]
        mov     rdx, [rbp + rax + 8]
        lea     r8, [fs_lfn_write_slot]
        call    fs_write_dir_slot
        test    eax, eax
        jnz     .out
        inc     r13d
        cmp     r13d, r12d
        jbe     .slot
.out:
        fs_leave
        ret

fs_publish_short_entry:
        mov     rcx, [fs_entry_lba]
        mov     rdx, [fs_entry_offset]
        lea     r8, [fs_write_entry]
        jmp     fs_write_dir_slot

; Hide the short entry before retiring its adjacent long entries and
; returning the chain to the caller for release.
fs_lfn_retire_entry:
        fs_enter
        mov     rcx, [fs_entry_lba]
        mov     rdx, [fs_entry_offset]
        mov     r8d, FS_DIR_DELETED
        call    fs_mark_dir_slot
        test    eax, eax
        jnz     .out
        movzx   edx, byte [fs_entry_lfn_count]
        lea     rcx, [fs_entry_lfn_slots]
        fs_leave
        jmp     fs_discard_long_slots
.out:
        fs_leave
        ret

; RCX = LBA/offset pairs, EDX = number of long slots to retire.
fs_discard_long_slots:
        fs_enter
        mov     ebx, edx
        mov     rsi, rcx
        xor     eax, eax
.slot:
        test    ebx, ebx
        jz      .out
        mov     rcx, [rsi]
        mov     rdx, [rsi + 8]
        mov     r8d, FS_DIR_DELETED
        call    fs_mark_dir_slot
        test    eax, eax
        jnz     .out
        add     rsi, 16
        dec     ebx
        jmp     .slot
.out:
        fs_leave
        ret

; Update case-only long names in their current slots. During a sector
; update both the old and new spelling match the same short entry.
fs_lfn_write_case:
        fs_enter
        movzx   ecx, byte [fs_entry_lfn_count]
        mov     [fs_write_lfn_count], cl
        imul    ecx, FS_LFN_SLOT_UNITS
        lea     rsi, [fs_lfn_units]
        lea     rdi, [fs_lfn_disk_units]
        repe cmpsw
        je      .same
        movzx   ecx, byte [fs_write_lfn_count]
        lea     rsi, [fs_entry_lfn_slots]
        lea     rdi, [fs_write_lfn_slots]
.reverse:
        dec     ecx
        mov     edx, ecx
        shl     edx, 4
        mov     rax, [rsi]
        mov     [rdi + rdx], rax
        mov     rax, [rsi + 8]
        mov     [rdi + rdx + 8], rax
        add     rsi, 16
        test    ecx, ecx
        jnz     .reverse
        fs_leave
        jmp     fs_lfn_write_units
.same:
        xor     eax, eax
        fs_leave
        ret

fs_lfn_has_lowercase:
        movzx   ecx, byte [fs_lfn_slots]
        imul    ecx, FS_LFN_SLOT_UNITS
        lea     rdx, [fs_lfn_units]
.unit:
        dec     ecx
        movzx   eax, word [rdx + rcx*2]
        sub     eax, 'a'
        cmp     eax, 'z' - 'a'
        jbe     .found
        test    ecx, ecx
        jnz     .unit
        xor     eax, eax
        ret
.found:
        mov     eax, 1
        ret

; RCX = source's old parent. Validate the target ancestry and preserve
; both versions of the moved directory's ".." entry for the cutover.
fs_prepare_parent_move:
        fs_enter
        xor     eax, eax
        cmp     rcx, [fs_root_cluster]
        cmove   rcx, rax
        mov     r15, rcx
        mov     r14, [fs_parent]
        cmp     r14, [fs_root_cluster]
        cmove   r14, rax
        movzx   r12d, word [fs_write_entry + 20]
        shl     r12d, 16
        mov     r12w, [fs_write_entry + 26]
        and     r12d, FS_FAT32_MASK
        cmp     r12, [fs_root_cluster]
        je      .corrupt
        mov     rcx, r12
        mov     rdx, r14
        call    fs_check_other_subtree
        test    eax, eax
        jnz     .out
        mov     rcx, r12
        call    fs_dir_parent
        test    eax, eax
        jnz     .out
        cmp     rdx, r15
        jne     .corrupt
        cmp     r14, r15
        je      .out
        lea     rsi, [fs_sec_cache + FS_ENTRY_SIZE]
        lea     rdi, [fs_move_parent_old]
        mov     ecx, FS_ENTRY_SIZE / 8
        rep movsq
        lea     rsi, [fs_move_parent_old]
        lea     rdi, [fs_move_parent_new]
        mov     ecx, FS_ENTRY_SIZE / 8
        rep movsq
        mov     [fs_move_parent_new + 26], r14w
        shr     r14d, 16
        mov     [fs_move_parent_new + 20], r14w
        mov     rcx, r12
        call    fs_cluster_lba
        mov     [fs_move_parent_lba], rax
        xor     eax, eax
        jmp     .out
.corrupt:
        mov     eax, FS_EIO
.out:
        fs_leave
        ret

; RCX is the source directory cluster, RDX the destination parent.
; Normalize root and reject a target in the source ancestry chain.
fs_check_other_subtree:
        fs_enter
        mov     r12, rcx
        mov     r13, rdx
        test    r12, r12
        jz      .descendant
        cmp     r12, [fs_root_cluster]
        je      .descendant
        xor     eax, eax
        cmp     r13, [fs_root_cluster]
        cmove   r13, rax
        mov     rbx, r13                ; cycle detector checkpoint
        mov     ebp, 1
        xor     esi, esi
.ancestor:
        test    r13, r13
        jz      .ok
        cmp     r13, r12
        je      .descendant
        mov     rcx, r13
        call    fs_dir_parent
        test    eax, eax
        jnz     .out
        mov     r13, rdx
        cmp     r13, rbx
        je      .corrupt
        inc     rsi
        cmp     rsi, rbp
        jne     .ancestor
        mov     rbx, r13
        shl     rbp, 1
        xor     esi, esi
        jmp     .ancestor
.ok:
        xor     eax, eax
        jmp     .out
.descendant:
        mov     eax, FS_EINVAL
        jmp     .out
.corrupt:
        mov     eax, FS_EIO
.out:
        fs_leave
        ret

; RCX = directory cluster. Return the validated parent in RDX, with
; root represented as zero. Leave the first sector in the cache.
fs_dir_parent:
        fs_enter
        mov     rbx, rcx
        mov     r12, [fs_clusters]
        add     r12, 2
        cmp     rcx, 2
        jb      .corrupt
        cmp     rcx, r12
        jae     .corrupt
        call    fs_cluster_lba
        mov     rcx, rax
        call    fs_sec_read
        test    eax, eax
        jnz     .out
        lea     rsi, [fs_sec_cache]
        mov     rax, '.       '
        cmp     [rsi], rax
        jne     .corrupt
        mov     rax, '..      '
        cmp     [rsi + FS_ENTRY_SIZE], rax
        jne     .corrupt
        mov     eax, '   '
        mov     edx, [rsi + 8]
        and     edx, 0x00ffffff
        cmp     edx, eax
        jne     .corrupt
        mov     edx, [rsi + FS_ENTRY_SIZE + 8]
        and     edx, 0x00ffffff
        cmp     edx, eax
        jne     .corrupt
        mov     al, [rsi + 11]
        and     al, [rsi + FS_ENTRY_SIZE + 11]
        test    al, FS_ATTR_DIRECTORY
        jz      .corrupt
        mov     al, [rsi + 11]
        or      al, [rsi + FS_ENTRY_SIZE + 11]
        test    al, FS_ATTR_VOLUME_ID
        jnz     .corrupt
        movzx   eax, word [rsi + 20]
        shl     eax, 16
        mov     ax, [rsi + 26]
        and     eax, FS_FAT32_MASK
        cmp     rax, rbx
        jne     .corrupt
        add     rsi, FS_ENTRY_SIZE
        movzx   edx, word [rsi + 20]
        shl     edx, 16
        mov     dx, [rsi + 26]
        and     edx, FS_FAT32_MASK
        xor     eax, eax
        cmp     rdx, [fs_root_cluster]
        cmove   rdx, rax
        test    rdx, rdx
        jz      .out
        cmp     rdx, 2
        jb      .corrupt
        cmp     rdx, r12
        jb      .out
.corrupt:
        mov     eax, FS_EIO
.out:
        fs_leave
        ret

; RCX/RDX = old short slot, R8B = its original first byte.
; The destination long slots are durable and its alias is hidden.
fs_rename_cutover:
        fs_enter
        mov     rbx, rcx
        mov     r12, rdx
        mov     r13b, r8b
        cmp     qword [fs_move_parent_lba], 0
        jne     .detach
        cmp     rbx, [fs_entry_lba]
        je      .single_sector
.detach:
        mov     r8d, FS_DIR_DELETED
        call    fs_mark_dir_slot
        test    eax, eax
        jnz     .source_error
        mov     rcx, [fs_move_parent_lba]
        test    rcx, rcx
        jz      .publish
        mov     edx, FS_ENTRY_SIZE
        lea     r8, [fs_move_parent_new]
        call    fs_write_dir_slot
        test    eax, eax
        jnz     .parent_error
.publish:
        call    fs_publish_short_entry
        test    eax, eax
        jz      .out
        ; A transport error may have completed the write. Check what is
        ; visible before attempting to restore the source alias.
        mov     r14d, eax
        mov     qword [fs_sec_valid], 0
        mov     rcx, [fs_entry_lba]
        call    fs_sec_read
        test    eax, eax
        jnz     .indeterminate
        lea     rsi, [fs_sec_cache]
        add     rsi, [fs_entry_offset]
        mov     al, [rsi]
        test    al, al
        jz      .restore_parent
        cmp     al, FS_DIR_DELETED
        je      .restore_parent
        lea     rdi, [fs_write_entry]
        mov     ecx, FS_ENTRY_SIZE / 8
        repe cmpsq
        jne     .indeterminate
        xor     eax, eax                ; destination is already published
        jmp     .out
.parent_error:
        mov     r14d, eax
.restore_parent:
        mov     rcx, [fs_move_parent_lba]
        test    rcx, rcx
        jz      .restore_source
        mov     edx, FS_ENTRY_SIZE
        lea     r8, [fs_move_parent_old]
        call    fs_write_dir_slot
        test    eax, eax
        jnz     .indeterminate
        jmp     .restore_source
.source_error:
        mov     r14d, eax
        mov     qword [fs_sec_valid], 0
        mov     rcx, rbx
        call    fs_sec_read
        test    eax, eax
        jnz     .indeterminate
        lea     rdx, [fs_sec_cache]
        mov     al, [rdx + r12]
        cmp     al, r13b
        je      .rollback_destination
        cmp     al, FS_DIR_DELETED
        jne     .indeterminate
.restore_source:
        mov     rcx, rbx
        mov     rdx, r12
        movzx   r8d, r13b
        call    fs_mark_dir_slot
        test    eax, eax
        jnz     .indeterminate
.rollback_destination:
        lea     rcx, [fs_write_lfn_slots]
        movzx   edx, byte [fs_write_lfn_count]
        call    fs_discard_long_slots
        test    eax, eax
        jnz     .indeterminate
        mov     eax, r14d
        jmp     .out
.single_sector:
        call    fs_sec_read
        test    eax, eax
        jnz     .finish_failed
        lea     rdi, [fs_sec_cache]
        mov     byte [rdi + r12], FS_DIR_DELETED
        add     rdi, [fs_entry_offset]
        lea     rsi, [fs_write_entry]
        mov     ecx, FS_ENTRY_SIZE / 8
        rep movsq
        mov     rcx, rbx
        call    fs_flush_dir_sector
        jmp     .out
.indeterminate:
        mov     eax, r14d
.finish_failed:
        mov     byte [fs_write_failed], 1
.out:
        fs_leave
        ret

; RCX = LBA, RDX = offset. Mark the first byte or replace the full slot.
fs_mark_dir_slot:
        movzx   r8d, r8b
        jmp     fs_write_dir_slot.frame
fs_write_dir_slot:
.frame:
        fs_enter
        mov     rbx, rcx
        mov     r12, rdx
        mov     rsi, r8
        call    fs_sec_read
        test    eax, eax
        jnz     .out
        lea     rdi, [fs_sec_cache]
        add     rdi, r12
        cmp     rsi, 255
        ja      .replace
        mov     rax, rsi
        cmp     [rdi], al
        je      .unchanged
        mov     [rdi], al
        jmp     .write
.unchanged:
        xor     eax, eax
        jmp     .out
.replace:
        mov     ecx, FS_ENTRY_SIZE / 8
        rep movsq
.write:
        mov     rcx, rbx
        call    fs_flush_dir_sector
.out:
        fs_leave
        ret

; Write the modified cache sector. An ambiguous error disarms writes.
fs_flush_dir_sector:
        sub     rsp, 40
        lea     rdx, [fs_sec_cache]
        mov     r8d, 1
        call    blk_write
        test    eax, eax
        jz      .out
        mov     qword [fs_sec_valid], 0
        mov     byte [fs_write_failed], 1
.out:
        add     rsp, 40
        ret
