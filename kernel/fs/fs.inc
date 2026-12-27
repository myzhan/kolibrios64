;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; FAT32 directory and file reads use one data-sector cache. The desktop
;; loads FAT sectors on demand. The diagnostic build preloads the selected
;; FAT to reproduce the frozen block request counts. Runtime path lookup
;; accepts FAT32 long names and 8.3 aliases.
;;
;; Error discipline (the blk self test convention): every unexpected
;; condition is a signed EAX status, never a panic, never a hang. Chain
;; corruption (out of range cluster, bad cluster marker, reserved chain
;; value, hop budget exhaustion = loop) is EIO; a missing name is
;; ENOENT; a type or access violation is EPERM; bad arguments are
;; EINVAL. DF must be 0 on entry (the kernel entry and every self test
;; execute CLD); IF is never touched here.
;;

fs_code_start:

; ------------------------------------------------------------------
; single sector cache fetch
; in
; rcx = LBA
; out
; eax = FS_OK or the blk_read status; the sector sits in fs_sec_cache
; a hit issues no device traffic; every completed miss bumps
; fs_test_reads exactly once
; ------------------------------------------------------------------

fs_sec_read:
        fs_enter
if defined K64_RUNTIME
        mov     eax, FS_ENOTREADY
        cmp     qword [blk_ready], 0
        je      .out
end if
        mov     rbx, rcx
        cmp     qword [fs_sec_valid], 0
        je      .miss
        cmp     rbx, [fs_sec_tag]
        je      .hit
.miss:
        mov     rdx, fs_sec_cache
        mov     r8d, 1
        call    blk_read
        test    eax, eax
        jnz     .out
        inc     qword [fs_test_reads]
        mov     [fs_sec_tag], rbx
        mov     qword [fs_sec_valid], 1
.hit:
        xor     eax, eax
.out:
        fs_leave
        ret

; ------------------------------------------------------------------
; FAT32 entry lookup in the selected FAT.
; in
; rcx = cluster number
; out
; eax = FS_OK with edx = the 28 bit entry, or FS_EIO (out of range)
; ------------------------------------------------------------------

fs_fat_entry:
        cmp     rcx, 2
        jb      .eio
        mov     rax, [fs_clusters]
        add     rax, 2
        cmp     rcx, rax
        jae     .eio
if defined K64_RUNTIME
        ; Existing callers keep RCX and R8-R11 live across this lookup.
        sub     rsp, 72
        mov     [rsp + 32], rcx
        mov     [rsp + 40], r8
        mov     [rsp + 48], r9
        mov     [rsp + 56], r10
        mov     [rsp + 64], r11
        shr     rcx, 7
        add     rcx, [fs_current_fat_lba]
        call    fs_fat_sector
        mov     rcx, [rsp + 32]
        mov     r8, [rsp + 40]
        mov     r9, [rsp + 48]
        mov     r10, [rsp + 56]
        mov     r11, [rsp + 64]
        add     rsp, 72
        test    eax, eax
        jnz     .return
        mov     eax, ecx
        and     eax, 127
        lea     rdx, [fs_fat_window]
        mov     edx, [rdx + rax*4]
else
        mov     rax, fs_fat_cache
        mov     edx, [rax + rcx*4]
end if
        and     edx, FS_FAT32_MASK
        xor     eax, eax
.return:
        ret
.eio:
        mov     eax, FS_EIO
        ret

; ------------------------------------------------------------------
; cluster number -> first LBA, a leaf (no range check, callers guard)
; in
; rcx = cluster number
; out
; rax = data_lba + (cluster - 2) * spc
; ------------------------------------------------------------------

fs_cluster_lba:
        mov     rax, rcx
        sub     rax, 2
        imul    rax, [fs_spc]
        add     rax, [fs_data_lba]
        ret

; ------------------------------------------------------------------
; one path component -> the 11 byte uppercased space padded 8.3 name
; in
; rcx = component bytes (not NUL terminated), rdx = length
; out
; eax = FS_OK (fs_name_buf holds the name) or FS_EINVAL
; "." and ".." map to their literal on-disk names, exactly like the
; oracle; a leaf using only caller saved registers
; ------------------------------------------------------------------

fs_norm_comp:
        mov     r9, rcx                 ; component bytes
        mov     r10, rdx                ; length
        mov     r8, fs_name_buf
        mov     ecx, 11
        mov     al, ' '
.fill:
        mov     [r8], al
        inc     r8
        dec     ecx
        jnz     .fill
        cmp     r10, 1
        jne     .notdot
        cmp     byte [r9], '.'
        jne     .notdot
        mov     byte [fs_name_buf], '.'
        xor     eax, eax
        ret
.notdot:
        cmp     r10, 2
        jne     .bounds
        cmp     word [r9], '..'
        jne     .bounds
        mov     word [fs_name_buf], '..'
        xor     eax, eax
        ret
.bounds:
        test    r10, r10
        jz      .einval
        cmp     r10, FS_COMP_MAX
        ja      .einval
        ; locate the single dot, a second one is EINVAL
        mov     r11, -1                 ; dot index
        xor     ecx, ecx
.dot:
        cmp     rcx, r10
        jae     .dotdone
        cmp     byte [r9 + rcx], '.'
        jne     .dotnext
        cmp     r11, -1
        jne     .einval
        mov     r11, rcx
.dotnext:
        inc     rcx
        jmp     .dot
.dotdone:
        mov     r8, r10                 ; base length
        xor     edx, edx                ; extension length
        cmp     r11, -1
        je      .lens
        mov     r8, r11
        mov     rdx, r10
        sub     rdx, r11
        dec     rdx
.lens:
        test    r8, r8
        jz      .einval
        cmp     r8, 8
        ja      .einval
        cmp     rdx, 3
        ja      .einval
        xor     ecx, ecx
.base:
        cmp     rcx, r8
        jae     .ext
        mov     al, [r9 + rcx]
        cmp     al, 'a'
        jb      .bstore
        cmp     al, 'z'
        ja      .bstore
        sub     al, 32
.bstore:
        mov     [fs_name_buf + rcx], al
        inc     rcx
        jmp     .base
.ext:
        xor     ecx, ecx
.eloop:
        cmp     rcx, rdx
        jae     .ok
        mov     rax, r11
        inc     rax
        add     rax, rcx
        mov     al, [r9 + rax]
        cmp     al, 'a'
        jb      .estore
        cmp     al, 'z'
        ja      .estore
        sub     al, 32
.estore:
        mov     [fs_name_buf + 8 + rcx], al
        inc     rcx
        jmp     .eloop
.ok:
        xor     eax, eax
        ret
.einval:
        mov     eax, FS_EINVAL
        ret

; ------------------------------------------------------------------
; linear directory scan for one 11 byte name
; in
; rcx = directory cluster (0 = root), rdx = 11 byte name or null
; runtime: r8d bit 0 matches the prepared UTF-16 name, bit 1 tracks
; the long slots attached to the found short entry for mutation.
; out
; eax = FS_OK (the raw 32 byte entry sits in fs_ent_buf), FS_ENOENT,
;       FS_EIO (chain corruption) or the sector fetch status
; scan rules: 0x00 ends the directory, 0xE5 slots are skipped, volume
; labels are skipped, a leading 0x05 compares as 0xE5.
; the subdirectory chain walk carries a hop budget of fs_clusters: a
; loop can never spin longer than the cluster count.
; ------------------------------------------------------------------

fs_dir_find:
        fs_enter
if defined K64_RUNTIME
        mov     [rsp + 32], r8d
        mov     byte [fs_lfn_next], FS_LFN_INACTIVE
        test    r8d, 2
        jz      .no_lfn_tracking
        mov     byte [fs_entry_lfn_count], 0
        mov     byte [fs_entry_lfn_matched], 0
.no_lfn_tracking:
        mov     qword [fs_free_lba], 0
        mov     qword [fs_free_next_lba], 0
        mov     qword [fs_dir_tail], rcx
        mov     dword [fs_dir_items], 0
end if
        mov     rbp, rdx                ; the 11 byte name
        mov     rbx, rcx                ; directory cluster, 0 = root
        test    rbx, rbx
        cmovz   rbx, [fs_root_cluster]
        mov     r12, [fs_clusters]      ; hop budget, the cycle guard
.chain:
if defined K64_RUNTIME
        mov     [fs_dir_tail], rbx
end if
        cmp     rbx, 2
        jb      .eio
        mov     rax, [fs_clusters]
        add     rax, 2
        cmp     rbx, rax
        jae     .eio
        mov     rcx, rbx
        call    fs_cluster_lba
        mov     r14, rax                ; sector cursor
        mov     r13, [fs_spc]           ; sectors left in this cluster
.sec:
        mov     rcx, r14
        call    fs_sec_read
        test    eax, eax
        jnz     .out
        mov     rdi, fs_sec_cache
        mov     r15d, FS_ENTRIES_PER_SECTOR
.slot:
        mov     al, [rdi]
if defined K64_RUNTIME
        cmp     al, FS_DIR_DELETED
        je      .free_entry
        test    al, al
        jnz     .used_entry
.free_entry:
        cmp     qword [fs_free_lba], 0
        jne     .used_entry
        mov     [fs_free_lba], r14
        lea     rcx, [fs_sec_cache]
        mov     rdx, rdi
        sub     rdx, rcx
        mov     [fs_free_offset], rdx
        ; The end marker may be followed by unused bytes. If a new
        ; entry consumes it, pass along the next sector in this directory.
        test    al, al
        jnz     .used_entry
        cmp     edx, FS_SECTOR_SIZE - FS_ENTRY_SIZE
        jne     .used_entry
        cmp     r13, 1
        je      .next_cluster
        lea     rax, [r14 + 1]
        jmp     .save_next
.next_cluster:
        mov     rcx, rbx
        call    fs_fat_entry
        test    eax, eax
        jnz     .used_entry
        mov     ecx, edx
        cmp     ecx, FS_FAT32_EOC_MIN
        jae     .used_entry
        cmp     ecx, 2
        jb      .used_entry
        mov     rax, [fs_clusters]
        add     rax, 2
        cmp     rcx, rax
        jae     .used_entry
        call    fs_cluster_lba
.save_next:
        mov     [fs_free_next_lba], rax
.used_entry:
        mov     al, [rdi]
end if
        test    al, al
        jz      .enoent
        cmp     al, FS_DIR_DELETED
if defined K64_RUNTIME
        je      .discard_lfn
        mov     al, [rdi + 11]
        cmp     al, FS_ATTR_LFN
        jne     .short_entry
        cmp     dword [rsp + 32], 0
        je      .next
        mov     rcx, rdi
        mov     edx, [rsp + 32]
        and     edx, 2
        call    fs_lfn_take
        test    dword [rsp + 32], 2
        jz      .next
        movzx   ecx, byte [fs_lfn_next]
        cmp     ecx, FS_LFN_MAX_SLOTS
        jae     .next
        shl     ecx, 4
        lea     rax, [fs_entry_lfn_slots]
        mov     [rax + rcx], r14
        lea     rdx, [fs_sec_cache]
        neg     rdx
        add     rdx, rdi
        mov     [rax + rcx + 8], rdx
        jmp     .next
.short_entry:
        test    al, FS_ATTR_VOLUME_ID
        jnz     .discard_lfn
        cmp     byte [rdi], '.'
        je      .compare
        inc     dword [fs_dir_items]
.compare:
        cmp     dword [rsp + 32], 0
        je      .short_name
        mov     rcx, rdi
        call    fs_lfn_match
        test    eax, eax
        jz      .short_name
        test    dword [rsp + 32], 2
        jz      .found
        mov     al, [fs_lfn_disk_slots]
        mov     [fs_entry_lfn_count], al
        test    dword [rsp + 32], 1
        jz      .short_name
        call    fs_lfn_equal
        test    eax, eax
        jz      .short_name
        mov     byte [fs_entry_lfn_matched], 1
        jmp     .found
.short_name:
        test    rbp, rbp
        jz      .skip_short
else
        je      .next
        mov     al, [rdi + 11]
        test    al, FS_ATTR_VOLUME_ID
        jnz     .next
        and     al, FS_ATTR_LFN
        cmp     al, FS_ATTR_LFN
        je      .next
end if
        xor     ecx, ecx
.cmp:
        mov     al, [rdi + rcx]
        test    ecx, ecx
        jnz     .nocanji
        cmp     al, FS_DIR_KANJI
        jne     .nocanji
        mov     al, FS_DIR_DELETED
.nocanji:
        cmp     al, [rbp + rcx]
if defined K64_RUNTIME
        jne     .skip_short
else
        jne     .next
end if
        inc     ecx
        cmp     ecx, 11
        jb      .cmp
        ; match: publish the raw 32 byte entry
if defined K64_RUNTIME
.found:
        mov     [fs_entry_lba], r14
        lea     rax, [fs_sec_cache]
        mov     rdx, rdi
        sub     rdx, rax
        mov     [fs_entry_offset], rdx
end if
        mov     rsi, rdi
        mov     rdi, fs_ent_buf
        mov     ecx, FS_ENTRY_SIZE
        rep movsb
        xor     eax, eax
        jmp     .out
if defined K64_RUNTIME
.skip_short:
        test    dword [rsp + 32], 2
        jz      .next
        mov     byte [fs_entry_lfn_count], 0
        jmp     .next
.discard_lfn:
        mov     byte [fs_lfn_next], FS_LFN_INACTIVE
end if
.next:
        add     rdi, FS_ENTRY_SIZE
        dec     r15d
        jnz     .slot
        inc     r14
        dec     r13
        jnz     .sec
        dec     r12
        jz      .eio                    ; hop budget spent: chain loop
        mov     rcx, rbx
        call    fs_fat_entry
        test    eax, eax
        jnz     .out
        cmp     edx, FS_FAT32_EOC_MIN
        jae     .enoent
        cmp     edx, FS_FAT32_BAD
        je      .eio
        cmp     edx, 2
        jb      .eio
        mov     rax, [fs_clusters]
        add     rax, 2
        cmp     rdx, rax
        jae     .eio
        mov     rbx, rdx
        jmp     .chain
.enoent:
        mov     eax, FS_ENOENT
        jmp     .out
.eio:
        mov     eax, FS_EIO
.out:
        fs_leave
        ret

; ------------------------------------------------------------------
; absolute path -> the raw 32 byte entry in fs_ent_buf
; in
; rcx = NUL terminated path, at most FS_PATH_MAX bytes
; out
; eax = FS_OK, FS_ENOENT, FS_EPERM (a file used as a directory),
;       FS_EINVAL (overlong path/component) or FS_EFAULT (null)
; empty components are skipped, matching is case insensitive, "/" and
; "" resolve to a synthesized root directory entry (attr 0x10, size 0)
; ------------------------------------------------------------------

fs_resolve:
        fs_enter
        test    rcx, rcx
        jz      .efault
if defined K64_RUNTIME
        cmp     qword [blk_backend],atapi_read
        jne     .format
        mov     r12,rcx
        call    fs_optical_mount_selected
        test    eax,eax
        jnz     .out
        mov     rcx,r12
.format:
        cmp     dword [fs_iso_blocks], 0
        je      .fat_path
        call    fs_iso_resolve
        jmp     .out
.fat_path:
        cmp     dword [fs_ext_inodes],0
        je      .fat_ready
        call    fs_ext_resolve
        jmp     .out
.fat_ready:
        cmp     dword [fs_xfs_version],0
        jne     .stream_path
        cmp     dword [fs_ntfs_active],0
        jne     .stream_path
        cmp     dword [fs_exfat_active],0
        je      .fat_present
.stream_path:
        call    fs_stream_resolve
        jmp     .out
.fat_present:
        cmp     qword [fs_ready],0
        je      .enotready
end if
        mov     rax, rcx
        xor     edx, edx
.len:
        cmp     byte [rax], 0
        je      .lenok
        inc     rax
        inc     edx
        cmp     edx, FS_PATH_MAX
        jae     .einval
        jmp     .len
.lenok:
        mov     r12, rcx                ; path cursor
        xor     ebx, ebx                ; current directory cluster
        xor     r15d, r15d              ; any component matched yet
.comp:
        mov     al, [r12]
        test    al, al
        jz      .done
        cmp     al, '/'
        jne     .start
        inc     r12
        jmp     .comp
.start:
        mov     r13, r12
        xor     r14d, r14d
.scan:
        mov     al, [r12]
        test    al, al
        jz      .endcomp
        cmp     al, '/'
        je      .endcomp
        inc     r12
        inc     r14
if ~ defined K64_RUNTIME
        cmp     r14, FS_COMP_MAX
        ja      .einval
end if
        jmp     .scan
.endcomp:
        mov     rcx, r13
        mov     rdx, r14
        call    fs_norm_comp
if defined K64_RUNTIME
        xor     ebp, ebp
        test    eax, eax
        lea     rcx, [fs_name_buf]
        cmovz   rbp, rcx
        mov     rcx, r13
        mov     rdx, r14
        call    fs_lfn_prepare
        xor     r8d, r8d
        test    eax, eax
        setz    r8b
        jz      .prepared
        test    rbp, rbp
        jz      .out
.prepared:
        mov     rdx, rbp
else
        test    eax, eax
        jnz     .out
        mov     rdx, fs_name_buf
end if
        mov     rcx, rbx
        call    fs_dir_find
        test    eax, eax
        jnz     .out
        mov     r15d, 1
        cmp     byte [r12], 0
        je      .done
        test    byte [fs_ent_buf + 11], FS_ATTR_DIRECTORY
        jz      .eperm
        movzx   ebx, word [fs_ent_buf + 20]
        shl     ebx, 16
        mov     bx, [fs_ent_buf + 26]
        and     ebx, FS_FAT32_MASK
        jmp     .comp
.done:
        test    r15d, r15d
        jnz     .ok
        ; the root itself: synthesize a directory entry
if defined K64_RUNTIME
        mov     qword [fs_entry_lba], 0
end if
        mov     rdi, fs_ent_buf
        xor     eax, eax
        mov     ecx, 4
        rep stosq
        mov     byte [fs_ent_buf + 11], FS_ATTR_DIRECTORY
.ok:
        xor     eax, eax
        jmp     .out
.eperm:
        mov     eax, FS_EPERM
        jmp     .out
.einval:
        mov     eax, FS_EINVAL
        jmp     .out
.efault:
        mov     eax, FS_EFAULT
        jmp     .out
if defined K64_RUNTIME
.enotready:
        mov     eax,FS_ENOTREADY
end if
.out:
        fs_leave
        ret

; ------------------------------------------------------------------
; fs_open(path, flags) -> fd
; in
; rcx = path, edx = flags (only FS_O_RDONLY is legal, write modes are
;       refused with EPERM: this is a read-only mount)
; out
; eax = FS_OK with edx = fd 0..FS_MAX_FDS-1, or a negative status
; ------------------------------------------------------------------

if defined K64_RUNTIME
; Open a regular path on the selected volume. The caller has already
; resolved its volume prefix and uses the kernel descriptor table.
fs_open_local:
        fs_enter
        xor     r15d,r15d
        xor     r12d,r12d
        jmp     fs_open.resolve_selected

; RCX = path, RDX = private FS_FD_SIZE-byte descriptor. A synchronous
; path read uses a stack record even if all public slots are occupied.
fs_open_private:
        fs_enter
        mov     r15,rdx
        xor     edx,edx
        jmp     fs_open.validate
end if

fs_open:
        fs_enter
if defined K64_RUNTIME
        xor     r15d,r15d
.validate:
else
        cmp     qword [fs_ready], 0
        je      .enotready
end if
        test    rcx, rcx
        jz      .efault
        mov     eax, edx
        and     eax, FS_O_ACCMODE
        jnz     .eperm
if defined K64_RUNTIME
        call    fs_device_directory
        test    r12d,r12d
        jnz     .allocate
        call    fs_path_volume
        test    eax, eax
        jnz     .out
        mov     eax, edx
        call    fs_select_volume
.resolve_selected:
end if
        call    fs_resolve
        test    eax, eax
        jnz     .out
if defined K64_RUNTIME
        cmp     dword [fs_xfs_version],0
        jne     .allocate
        cmp     dword [fs_ntfs_active],0
        jne     .allocate
        cmp     dword [fs_exfat_active],0
        jne     .allocate
        cmp     dword [fs_ext_inodes],0
        jne     .allocate
        mov     rax, [fs_entry_lba]
        mov     rcx, [fs_entry_offset]
        mov     r10d, [fs_active_volume]
        movzx   r9d, word [fs_ent_buf+20]
        shl     r9d, 16
        mov     r9w, [fs_ent_buf+26]
        and     r9d, FS_FAT32_MASK
        call    fs_image_pin
        mov     eax, edx
        test    eax, eax
        jnz     .out
.allocate:
        mov     r8,r15
        xor     r9d,r9d
        test    r8,r8
        jnz     .found
end if
        mov     r8, fs_fd_table
        xor     r9d, r9d
.slot:
        cmp     qword [r8 + FS_FD_IN_USE], 0
        je      .found
        add     r8, FS_FD_SIZE
        inc     r9d
        cmp     r9d, FS_MAX_FDS
        jb      .slot
        mov     eax, FS_ENOMEM
        jmp     .out
.found:
        mov     qword [r8 + FS_FD_IN_USE], 1
if defined K64_RUNTIME
        test    r12d,r12d
        jnz     .device_descriptor
end if
        xor     edx, edx
        test    byte [fs_ent_buf + 11], FS_ATTR_DIRECTORY
        setne   dl
        mov     [r8 + FS_FD_IS_DIR], rdx
        movzx   edx, word [fs_ent_buf + 20]
        shl     edx, 16
        mov     dx, [fs_ent_buf + 26]
if defined K64_RUNTIME
        cmp     dword [fs_ext_inodes],0
        jne     .store_descriptor
        cmp     dword [fs_iso_blocks],0
        jne     .iso_descriptor
end if
        and     edx, FS_FAT32_MASK
if defined K64_RUNTIME
        jmp     .store_descriptor
.iso_descriptor:
        mov     rax,[fs_entry_offset]
        test    rax,rax
        cmovs   rdx,rax
.store_descriptor:
        cmp     dword [fs_xfs_version],0
        cmovne  rdx,[fs_stream_object_id]
        cmp     dword [fs_exfat_active],0
        cmovne  rdx,[fs_stream_object_id]
        cmp     dword [fs_ntfs_active],0
        cmovne  rdx,[fs_stream_object_id]
end if
        mov     [r8 + FS_FD_CLUSTER], rdx
        mov     edx, [fs_ent_buf + 28]
if defined K64_RUNTIME
        cmp     dword [fs_iso_blocks],0
        cmovne  rdx,[fs_iso_bytes]
        cmp     dword [fs_ext_inodes],0
        cmovne  rdx,[fs_ext_size]
        cmp     dword [fs_exfat_active],0
        cmovne  rdx,[fs_stream_object_bytes]
        cmp     dword [fs_ntfs_active],0
        cmovne  rdx,[fs_stream_object_bytes]
        cmp     dword [fs_xfs_version],0
        cmovne  rdx,[fs_stream_object_bytes]
end if
        mov     [r8 + FS_FD_SIZE_OFF], rdx
        mov     qword [r8 + FS_FD_POS], 0
if defined K64_RUNTIME
        mov     rax, [fs_entry_lba]
        mov     [r8 + FS_FD_ENTRY_LBA], rax
        mov     rax, [fs_entry_offset]
        cmp     dword [fs_exfat_active],0
        cmovne  rax,[fs_stream_valid_bytes]
        cmp     qword [blk_backend],atapi_read
        cmove   rax,[ata_disc_epoch]
        mov     [r8 + FS_FD_ENTRY_OFFSET], rax
        mov     eax, [fs_active_volume]
        mov     [r8 + FS_FD_VOLUME], rax
else
        mov     qword [r8 + 40], 0
        mov     qword [r8 + 48], 0
        mov     qword [r8 + 56], 0
end if
.descriptor_done:
        mov     edx, r9d
        xor     eax, eax
        jmp     .out
if defined K64_RUNTIME
.device_descriptor:
        lea     rdi,[r8+FS_FD_IS_DIR]
        mov     ecx,(FS_FD_SIZE-FS_FD_IS_DIR)/8
        xor     eax,eax
        rep stosq
        mov     qword [r8+FS_FD_IS_DIR],FS_FD_DEVICE_DIRECTORY
        mov     [r8+FS_FD_SIZE_OFF],r12
        mov     [r8+FS_FD_VOLUME],rdx
        jmp     .descriptor_done
end if
.enotready:
        mov     eax, FS_ENOTREADY
        jmp     .out
.eperm:
        mov     eax, FS_EPERM
        jmp     .out
.efault:
        mov     eax, FS_EFAULT
.out:
        fs_leave
        ret

; ------------------------------------------------------------------
; fs_read(fd, buf, len) -> bytes read
; in
; ecx = fd, rdx = buffer, r8 = length (signed: negative is EINVAL)
; out
; eax = FS_OK with edx = the clamped byte count (0 at or past EOF),
;       or a negative status
; the cluster chain is walked to fd.pos from the last read or file start, then the
; payload is copied sector by sector through the single sector cache;
; a chain shorter than the directory size is EIO, never a short read
; ------------------------------------------------------------------

if defined K64_RUNTIME
; RCX = private descriptor. RDX and R8 follow fs_read.
fs_read_private:
        fs_enter
        sub     rsp,16
        mov     rbx,rcx
        jmp     fs_read.checked
end if
fs_read:
        fs_enter
        sub     rsp, 16                 ; [rsp+0] base LBA, [rsp+8] n
        cmp     ecx, FS_MAX_FDS
        jae     .einval
        mov     eax, ecx
        shl     eax, 6
        mov     rbx, fs_fd_table
        add     rbx, rax
.checked:
        cmp     qword [rbx + FS_FD_IN_USE], 0
        je      .einval
        cmp     qword [rbx + FS_FD_IS_DIR], 0
        jne     .eperm
        test    r8, r8
        js      .einval
        jz      .zero
        test    rdx, rdx
        jz      .efault
if defined K64_RUNTIME
        call    fs_select_fd_volume
        test    eax,eax
        jnz     .out
end if
        mov     rbp, rdx                ; buffer cursor
        mov     r13, [rbx + FS_FD_POS]  ; position
        mov     r14, [rbx + FS_FD_SIZE_OFF]
        cmp     r13, r14
        jae     .zero                   ; at or past EOF
        mov     r12, r8                 ; bytes left
        mov     rax, r14
        sub     rax, r13
        cmp     r12, rax
        cmova   r12, rax                ; n = min(len, size - pos)
        mov     [rsp + 8], r12
if defined K64_RUNTIME
        cmp     dword [fs_iso_blocks], 0
        je      .fat_read
        mov     rcx, [rbx + FS_FD_CLUSTER]
        mov     rdx, rbp
        mov     r8, r12
        mov     r9, r13
        test    rcx,rcx
        js      .multi_read
        call    fs_iso_read_data
        jmp     .iso_result
.multi_read:
        mov     r10,[rbx+FS_FD_ENTRY_LBA]
        call    fs_iso_read_multi
.iso_result:
        test    eax, eax
        jnz     .out
        add     r13, r12
        xor     r12d, r12d
        jmp     .done
.fat_read:
        cmp     dword [fs_ext_inodes],0
        je      .read_chain
        mov     rcx,[rbx+FS_FD_CLUSTER]
        mov     rdx,rbp
        mov     r8,r12
        mov     r9,r13
        call    fs_ext_read_data
        jmp     .iso_result
.read_chain:
        cmp     dword [fs_xfs_version],0
        jne     .xfs_read
        cmp     dword [fs_ntfs_active],0
        jne     .ntfs_read
        cmp     dword [fs_exfat_active],0
        je      .fat_chain
        mov     rcx,[rbx+FS_FD_CLUSTER]
        mov     rdx,rbp
        mov     r8,r12
        mov     r9,r13
        mov     r10,[rbx+FS_FD_ENTRY_OFFSET]
        call    fs_exfat_read_file
        jmp     .iso_result
.ntfs_read:
        mov     rcx,[rbx+FS_FD_CLUSTER]
        mov     rdx,rbp
        mov     r8,r12
        mov     r9,r13
        call    fs_ntfs_read_file
        jmp     .iso_result
.xfs_read:
        mov     rcx,[rbx+FS_FD_CLUSTER]
        mov     rdx,rbp
        mov     r8,r12
        mov     r9,r13
        call    fs_xfs_read_file
        jmp     .iso_result
.fat_chain:
end if
        mov     r15, [fs_spc]
        shl     r15, FS_SECTOR_SHIFT    ; cluster bytes
        mov     rsi, [rbx + FS_FD_CLUSTER]
        test    rsi, rsi
        cmovz   rsi, [fs_root_cluster]
        xor     edi, edi                ; file offset of the cluster base
if defined K64_RUNTIME
        ; A pinned regular file cannot change its chain. Keep the cursor
        ; local to this open descriptor, including across process switches.
        ; At a cluster boundary, .adv still checks the next FAT link.
        mov     eax,[rbx+FS_FD_LAST_CLUSTER]
        test    eax,eax
        jz      .check_cluster
        mov     rsi,rax
        mov     rdi,r15
        neg     rdi
        lea     rax,[r13-1]
        and     rdi,rax
.check_cluster:
end if
        cmp     rsi, 2
        jb      .eio
        mov     rax, [fs_clusters]
        add     rax, 2
        cmp     rsi, rax
        jae     .eio
.adv:
        mov     rax, rdi
        add     rax, r15
        cmp     r13, rax
        jb      .have
        mov     rcx, rsi
        call    fs_fat_entry
        test    eax, eax
        jnz     .out
        cmp     edx, FS_FAT32_EOC_MIN
        jae     .eio                    ; chain shorter than the size
        cmp     edx, FS_FAT32_BAD
        je      .eio
        cmp     edx, 2
        jb      .eio
        mov     rax, [fs_clusters]
        add     rax, 2
        cmp     rdx, rax
        jae     .eio
        mov     rsi, rdx
        add     rdi, r15
        jmp     .adv
.have:
        mov     rcx, rsi
        call    fs_cluster_lba
        mov     [rsp + 0], rax
.copy:
        mov     rax, r13
        sub     rax, rdi
        mov     rcx, rax
        shr     rcx, FS_SECTOR_SHIFT
        add     rcx, [rsp + 0]
        call    fs_sec_read
        test    eax, eax
        jnz     .out
        mov     rax, r13
        sub     rax, rdi
        and     eax, FS_SECTOR_SIZE - 1
        mov     r9d, FS_SECTOR_SIZE
        sub     r9d, eax
        cmp     r12, r9
        cmovb   r9, r12
        mov     r10, r15
        sub     r10, rax
        cmp     r9, r10
        cmova   r9, r10                 ; chunk within sector/cluster/n
        mov     rdx, fs_sec_cache
        add     rdx, rax
        mov     rcx, r9
.cbyte:
        mov     al, [rdx]
        mov     [rbp], al
        inc     rdx
        inc     rbp
        dec     rcx
        jnz     .cbyte
        add     r13, r9
        sub     r12, r9
        test    r12, r12
if defined K64_RUNTIME
        jnz     .more
        ; Publish together with FS_FD_POS. Errors retain the old pair.
        mov     [rbx+FS_FD_LAST_CLUSTER],esi
        jmp     .done
.more:
else
        jz      .done
end if
        mov     rax, r13
        sub     rax, rdi
        cmp     rax, r15
        jb      .copy
        ; the span crosses into the next cluster
        mov     rcx, rsi
        call    fs_fat_entry
        test    eax, eax
        jnz     .out
        cmp     edx, FS_FAT32_EOC_MIN
        jae     .eio
        cmp     edx, FS_FAT32_BAD
        je      .eio
        cmp     edx, 2
        jb      .eio
        mov     rax, [fs_clusters]
        add     rax, 2
        cmp     rdx, rax
        jae     .eio
        mov     rsi, rdx
        mov     rdi, r13
        mov     rcx, rsi
        call    fs_cluster_lba
        mov     [rsp + 0], rax
        jmp     .copy
.done:
        mov     [rbx + FS_FD_POS], r13
        mov     rdx, [rsp + 8]
        sub     rdx, r12
        xor     eax, eax
        jmp     .out
.zero:
        xor     edx, edx
        xor     eax, eax
        jmp     .out
.einval:
        mov     eax, FS_EINVAL
        jmp     .out
.eperm:
        mov     eax, FS_EPERM
        jmp     .out
.efault:
        mov     eax, FS_EFAULT
        jmp     .out
.eio:
        mov     eax, FS_EIO
.out:
        add     rsp, 16
        fs_leave
        ret

; ------------------------------------------------------------------
; fs_seek(fd, off, whence) -> the new absolute offset
; in
; ecx = fd, rdx = signed offset, r8d = FS_SEEK_SET/CUR/END
; out
; eax = FS_OK with edx = the new offset, or FS_EINVAL
; seeking past EOF is legal (a later read returns 0); a negative
; result is EINVAL; directory fds refuse seeks
; ------------------------------------------------------------------

fs_seek:
        fs_enter
        cmp     ecx, FS_MAX_FDS
        jae     .einval
        mov     eax, ecx
        shl     eax, 6
        mov     rbx, fs_fd_table
        add     rbx, rax
        cmp     qword [rbx + FS_FD_IN_USE], 0
        je      .einval
        cmp     qword [rbx + FS_FD_IS_DIR], 0
        jne     .einval
        cmp     r8d, FS_SEEK_END
        ja      .einval
if defined K64_RUNTIME
        call    fs_select_fd_volume
        test    eax,eax
        jnz     .out
end if
        mov     rax, rdx
        test    r8d, r8d
        jz      .store
        cmp     r8d, FS_SEEK_CUR
        jne     .end
        add     rax, [rbx + FS_FD_POS]
        jmp     .store
.end:
        add     rax, [rbx + FS_FD_SIZE_OFF]
.store:
        test    rax, rax
        js      .einval
if defined K64_RUNTIME
        mov     dword [rbx+FS_FD_LAST_CLUSTER],0
end if
        mov     [rbx + FS_FD_POS], rax
        mov     rdx, rax
        xor     eax, eax
        jmp     .out
.einval:
        mov     eax, FS_EINVAL
.out:
        fs_leave
        ret

; ------------------------------------------------------------------
; fs_close(fd)
; in
; ecx = fd
; out
; eax = FS_OK or FS_EINVAL (never used / out of range slot)
; ------------------------------------------------------------------

fs_close:
        fs_enter
        cmp     ecx, FS_MAX_FDS
        jae     .einval
        mov     eax, ecx
        shl     eax, 6
        mov     rbx, fs_fd_table
        add     rbx, rax
        cmp     qword [rbx + FS_FD_IN_USE], 0
        je      .einval
        mov     qword [rbx + FS_FD_IN_USE], 0
        xor     eax, eax
        jmp     .out
.einval:
        mov     eax, FS_EINVAL
.out:
        fs_leave
        ret

; ------------------------------------------------------------------
; fs_stat(path, out)
; in
; rcx = path, rdx = FS_STAT_SIZE byte output buffer
; out
; eax = FS_OK or a negative status; on success size qword@0, attr
; dword@8, runtime modification time dword@16, other bytes zero
; ------------------------------------------------------------------

fs_stat:
        fs_enter
if ~ defined K64_RUNTIME
        cmp     qword [fs_ready], 0
        je      .enotready
end if
        test    rcx, rcx
        jz      .efault
        test    rdx, rdx
        jz      .efault
        mov     rbx, rdx
if defined K64_RUNTIME
        call    fs_device_directory
        test    r12d,r12d
        jnz     .clear_record
        call    fs_path_volume
        test    eax, eax
        jnz     .out
        mov     eax, edx
        call    fs_select_volume
end if
        call    fs_resolve
        test    eax, eax
        jnz     .out
if defined K64_RUNTIME
        cmp     dword [fs_ext_inodes],0
        je      .clear_record
        call    fs_ext_inode_times
end if
.clear_record:
        mov     rdi, rbx
        xor     eax, eax
        mov     ecx, FS_STAT_SIZE / 8
        rep stosq
if defined K64_RUNTIME
        test    r12d,r12d
        jnz     .device_record
end if
        mov     eax, [fs_ent_buf + 28]
if defined K64_RUNTIME
        cmp     dword [fs_iso_blocks],0
        cmovne  rax,[fs_iso_bytes]
        cmp     dword [fs_ext_inodes],0
        cmovne  rax,[fs_ext_size]
        cmp     dword [fs_exfat_active],0
        cmovne  rax,[fs_stream_object_bytes]
        cmp     dword [fs_ntfs_active],0
        cmovne  rax,[fs_stream_object_bytes]
        cmp     dword [fs_xfs_version],0
        cmovne  rax,[fs_stream_object_bytes]
end if
        mov     [rbx], rax
        movzx   eax, byte [fs_ent_buf + 11]
        mov     [rbx + 8], rax
if defined K64_RUNTIME
        mov     eax, [fs_ent_buf + 22]
        mov     [rbx + FILE_STAT_MODIFIED], eax
end if
        xor     eax, eax
        jmp     .out
if defined K64_RUNTIME
.device_record:
        mov     byte [rbx+8],FS_ATTR_DIRECTORY or FS_ATTR_READ_ONLY
        jmp     .out
end if
.enotready:
        mov     eax, FS_ENOTREADY
        jmp     .out
.efault:
        mov     eax, FS_EFAULT
.out:
        fs_leave
        ret

; ------------------------------------------------------------------
; fs_readdir(fd, buf, len) -> fixed 32 byte entries
; in
; ecx = fd (a directory), rdx = buffer, r8 = length (>= FS_DIRENT_SIZE)
; out
; eax = FS_OK with edx = the emitted byte count (a multiple of 32,
;       0 at the end of the directory), or a negative status
; fd.pos is the raw 32 byte slot index; deleted/volume/LFN slots and
; the "." ".." entries are skipped, 0x00 ends the directory and parks
; pos at the -1 sentinel so every later call returns 0 without IO
; ------------------------------------------------------------------

if defined K64_RUNTIME
; Filesystem adapters already produce FAT-layout metadata for GET_FILE_INFO.
; Export it while the record is in hand. EAX returns the end of the name
; area, leaving the original 256-byte format and short aliases unchanged.
assert UTF8_DIRENT_LONG_NAME_BYTES >= 255 * 3 + 1
assert UTF8_DIRENT_CREATE_FRACTION + 2 = UTF8_DIRENT_LONG_SIZE
macro fs_dirent_times dst, source, stride
        local done
        mov     eax, stride
        cmp     eax, UTF8_DIRENT_LONG_SIZE
        jne     done
        mov     eax, [source + 14]
        mov     [dst + UTF8_DIRENT_CREATED], eax
        mov     ax, [source + 18]
        mov     [dst + UTF8_DIRENT_ACCESSED], ax
        mov     al, [source + 13]
        mov     [dst + UTF8_DIRENT_CREATE_FRACTION], al
        mov     eax, UTF8_DIRENT_CREATED
done:
end macro

; RCX = private directory descriptor. R9 is the internal record
; stride (short for counting, long for the requested range).
fs_readdir_private:
        fs_enter
        sub     rsp,16
        mov     rbx,rcx
        jmp     fs_readdir.checked

fs_readdir_utf8:
        mov     r9d, UTF8_DIRENT_SIZE
        jmp     fs_readdir.frame
fs_readdir_utf8_long:
        mov     r9d, UTF8_DIRENT_LONG_SIZE
        jmp     fs_readdir.frame
end if
fs_readdir:
if defined K64_RUNTIME
        mov     r9d, FS_DIRENT_SIZE
.frame:
end if
        fs_enter
        sub     rsp, 16                 ; [rsp+0] entry pointer
        cmp     ecx, FS_MAX_FDS
        jae     .einval
        mov     eax, ecx
        shl     eax, 6
        mov     rbx, fs_fd_table
        add     rbx, rax
if defined K64_RUNTIME
.checked:
        mov     [rsp + 48], r9
        mov     byte [fs_lfn_next], FS_LFN_INACTIVE
end if
        cmp     qword [rbx + FS_FD_IN_USE], 0
        je      .einval
        cmp     qword [rbx + FS_FD_IS_DIR], 0
        je      .eperm
if defined K64_RUNTIME
        cmp     r8, [rsp + 48]
else
        cmp     r8, FS_DIRENT_SIZE
end if
        jb      .einval
        test    rdx, rdx
        jz      .efault
if defined K64_RUNTIME
        cmp     qword [rbx+FS_FD_IS_DIR],FS_FD_DEVICE_DIRECTORY
        je      .device_directory
        call    fs_select_fd_volume
        test    eax,eax
        jnz     .out
        cmp     dword [fs_iso_blocks], 0
        je      .fat_directory
        mov     r9, [rsp + 48]
        call    fs_iso_readdir
        jmp     .out
.device_directory:
        cmp     qword [rbx+FS_FD_VOLUME],-1
        je      .eio
        mov     r9,[rsp+48]
        call    fs_device_readdir
        jmp     .out
.fat_directory:
        cmp     dword [fs_ext_inodes],0
        je      .read_directory_chain
        mov     r9,[rsp+48]
        call    fs_ext_readdir
        jmp     .out
.read_directory_chain:
        cmp     dword [fs_xfs_version],0
        jne     .stream_directory
        cmp     dword [fs_ntfs_active],0
        jne     .stream_directory
        cmp     dword [fs_exfat_active],0
        je      .fat_directory_chain
.stream_directory:
        mov     r9,[rsp+48]
        call    fs_stream_readdir
        jmp     .out
.fat_directory_chain:
end if
        mov     rbp, rdx                ; output cursor
        mov     rax, r8
        xor     edx, edx
if defined K64_RUNTIME
        mov     rcx, [rsp + 48]
        neg     rcx
        and     rax, rcx
        mov     r13, rax
else
        mov     rcx, FS_DIRENT_SIZE
        div     rcx
        imul    r13, rax, FS_DIRENT_SIZE ; byte capacity
end if
        xor     r12d, r12d              ; bytes written
        mov     r14, [rbx + FS_FD_POS]  ; raw slot index
        mov     rsi, [rbx + FS_FD_CLUSTER]
        test    rsi, rsi
        cmovz   rsi, [fs_root_cluster]
        xor     edi, edi                ; cluster base slot index
.loop:
        cmp     r12, r13
        jae     .finish
        cmp     r14, -1
        je      .finish
        ; Walk the directory chain to the cluster holding the slot.
        mov     r8, [fs_spc]
        shl     r8, 4                   ; slots per cluster
.adv:
        mov     rax, rdi
        add     rax, r8
        cmp     r14, rax
        jb      .have
        mov     rcx, rsi
        call    fs_fat_entry
        test    eax, eax
        jnz     .out
        cmp     edx, FS_FAT32_EOC_MIN
        jae     .endmark
        cmp     edx, FS_FAT32_BAD
        je      .eio
        cmp     edx, 2
        jb      .eio
        mov     rax, [fs_clusters]
        add     rax, 2
        cmp     rdx, rax
        jae     .eio
        mov     rsi, rdx
        add     rdi, r8
if defined K64_RUNTIME
        ; A corrupt cycle must not keep an enumeration running forever.
        mov     rax,[fs_clusters]
        imul    rax,r8
        cmp     rdi,rax
        jae     .eio
end if
        jmp     .adv
.have:
        cmp     rsi, 2
        jb      .eio
        mov     rax, [fs_clusters]
        add     rax, 2
        cmp     rsi, rax
        jae     .eio
        mov     rcx, rsi
        call    fs_cluster_lba
        mov     rcx, r14
        sub     rcx, rdi
        shr     rcx, 4                  ; sector inside the cluster
        add     rcx, rax
.sector:
        call    fs_sec_read
        test    eax, eax
        jnz     .out
        mov     rax, r14
        and     eax, FS_ENTRIES_PER_SECTOR - 1
        shl     eax, FS_ENTRY_SHIFT
        mov     rdx, fs_sec_cache
        add     rdx, rax
        mov     [rsp + 0], rdx
        mov     al, [rdx]
        test    al, al
        jz      .endmark
        cmp     al, FS_DIR_DELETED
if defined K64_RUNTIME
        je      .discard_lfn
        mov     al, [rdx + 11]
        cmp     al, FS_ATTR_LFN
        jne     .short_entry
        cmp     qword [rsp + 48], FS_DIRENT_SIZE
        je      .nextslot
        mov     rcx, rdx
        mov     edx, 1
        call    fs_lfn_take
        jmp     .nextslot
.short_entry:
        test    al, FS_ATTR_VOLUME_ID
        jnz     .discard_lfn
else
        je      .nextslot
        mov     al, [rdx + 11]
        test    al, FS_ATTR_VOLUME_ID
        jnz     .nextslot
        and     al, FS_ATTR_LFN
        cmp     al, FS_ATTR_LFN
        je      .nextslot
end if
        cmp     byte [rdx], '.'
        jne     .emit
        mov     al, [rdx + 1]
        cmp     al, ' '
if defined K64_RUNTIME
        je      .discard_lfn
else
        je      .nextslot
end if
        cmp     al, '.'
if defined K64_RUNTIME
        je      .discard_lfn
else
        je      .nextslot
end if
.emit:
        movzx   eax, byte [rdx + 11]
        mov     [rbp], rax              ; attr u32 plus the pad qword
        mov     eax, [rdx + 28]
        mov     [rbp + 8], rax          ; size u64
        xor     ecx, ecx
.name:
        mov     al, [rdx + rcx]
        test    ecx, ecx
        jnz     .nstore
        cmp     al, FS_DIR_KANJI
        jne     .nstore
        mov     al, FS_DIR_DELETED
.nstore:
        mov     [rbp + 16 + rcx], al
        inc     ecx
        cmp     ecx, 11
        jb      .name
        mov     dword [rbp + 27], 0
        mov     byte [rbp + 31], 0
if defined K64_RUNTIME
        cmp     qword [rsp + 48], FS_DIRENT_SIZE
        je      .advance_record
        mov     eax, [rdx + 22]
        mov     [rbp + UTF8_DIRENT_MODIFIED], eax
        mov     [rsp + 40], rdi
        lea     rdi, [rbp + UTF8_DIRENT_NAME]
        mov     ecx, [rsp + 48]
        sub     ecx, UTF8_DIRENT_NAME
        shr     ecx, 3
        xor     eax, eax
        ; RDI holds the cluster base slot outside the zero-fill.
        rep stosq
        mov     rdi, [rsp + 40]
        fs_dirent_times rbp, rdx, dword [rsp + 48]
        mov     rcx, [rsp + 0]
        call    fs_lfn_match
        test    eax, eax
        jz      .advance_record
        lea     rcx, [rbp + UTF8_DIRENT_NAME]
        mov     edx, [rsp + 48]
        sub     edx, UTF8_DIRENT_NAME
        cmp     edx, UTF8_DIRENT_LONG_NAME_BYTES
        jbe     .export
        mov     edx, UTF8_DIRENT_LONG_NAME_BYTES
.export:
        call    fs_lfn_export
.advance_record:
        add     rbp, [rsp + 48]
        add     r12, [rsp + 48]
        jmp     .nextslot
.discard_lfn:
        mov     byte [fs_lfn_next], FS_LFN_INACTIVE
else
        add     rbp, FS_DIRENT_SIZE
        add     r12, FS_DIRENT_SIZE
end if
.nextslot:
        inc     r14
        jmp     .loop
.endmark:
        mov     r14, -1
.finish:
        mov     [rbx + FS_FD_POS], r14
        mov     rdx, r12
        xor     eax, eax
        jmp     .out
.einval:
        mov     eax, FS_EINVAL
        jmp     .out
.eperm:
        mov     eax, FS_EPERM
        jmp     .out
.efault:
        mov     eax, FS_EFAULT
        jmp     .out
.eio:
        mov     eax, FS_EIO
.out:
        add     rsp, 16
        fs_leave
        ret

; ------------------------------------------------------------------
; Mount one FAT32 volume from an initialized block device. The runtime
; passes a volume offset and reads FAT sectors on demand. The diagnostic
; kernel mounts from LBA 0 and caches the full FAT.
; EAX returns FS_OK, FS_ENOTREADY (no device), or FS_EIO (invalid volume
; or failed read). Both builds use 512-byte sectors.
; ------------------------------------------------------------------

if defined K64_RUNTIME
; RCX = physical start LBA, RDX = partition length.
fs_fat32_mount_at:
        fs_enter
        mov     dword [fs_xfs_version],0
        mov     dword [fs_ntfs_active],0
        call    fs_ntfs_mft_reset
        mov     dword [fs_exfat_active],0
        mov     byte [fs_stream_upcase_ready],0
        mov     dword [fs_ext_inodes],0
        mov     dword [fs_iso_blocks],0
        mov     r12, rcx
        mov     r13, rdx
        mov     qword [fs_ready], 0
else
fs_init:
        fs_enter
end if
        cld
        cmp     qword [blk_ready], 0
        je      .enotready
if defined K64_RUNTIME
        mov     rcx, r12
else
        xor     ecx, ecx
end if
        mov     rdx, fs_bpb_buf
        mov     r8d, 1
        call    blk_read
        test    eax, eax
        jnz     .eio
        inc     qword [fs_test_reads]
        ; BPB validation, every failure is EIO with fs_ready left 0
        cmp     word [fs_bpb_buf + FS_BPB_SIG], FS_BPB_SIG_VALUE
        jne     .eio
        cmp     word [fs_bpb_buf + FS_BPB_BPS], FS_SECTOR_SIZE
        jne     .eio
        movzx   eax, byte [fs_bpb_buf + FS_BPB_SPC]
        test    eax, eax
        jz      .eio
        cmp     eax, 128
        ja      .eio
        mov     edx, eax
        dec     edx
        test    eax, edx
        jnz     .eio                    ; a power of two
        mov     [fs_spc], rax
        movzx   eax, word [fs_bpb_buf + FS_BPB_RESERVED]
        test    eax, eax
        jz      .eio
        mov     [fs_reserved], rax
        movzx   eax, byte [fs_bpb_buf + FS_BPB_NFATS]
        test    eax, eax
        jz      .eio
        mov     [fs_nfats], rax
        cmp     word [fs_bpb_buf + FS_BPB_ROOT_ENTRIES], 0
        jne     .eio
        cmp     word [fs_bpb_buf + FS_BPB_TOTAL16], 0
        jne     .eio
        cmp     word [fs_bpb_buf + FS_BPB_SPF_LEGACY], 0
        jne     .eio
        cmp     word [fs_bpb_buf + FS_BPB_VERSION], 0
        jne     .eio
        mov     eax, [fs_bpb_buf + FS_BPB_SPF]
        test    eax, eax
        jz      .eio
if ~ defined K64_RUNTIME
        cmp     eax, FS_FAT_CACHE_SECTORS
        ja      .eio
end if
        mov     [fs_spf], rax
        mov     eax, [fs_bpb_buf + FS_BPB_TOTAL32]
        test    eax, eax
        jz      .eio
if defined K64_RUNTIME
        cmp     rax, r13
else
        cmp     rax, [blk_capacity]
end if
        ja      .eio
        mov     [fs_total], rax
        mov     rdx, [fs_reserved]
        mov     [fs_fat_lba], rdx
        mov     [fs_current_fat_lba], rdx
        mov     rcx, [fs_nfats]
        imul    rcx, [fs_spf]
        add     rcx, rdx
        mov     [fs_data_lba], rcx
        cmp     rcx, rax
        jae     .eio
        sub     rax, rcx
        xor     edx, edx
        div     qword [fs_spc]
        cmp     rax, FS_FAT32_MIN_CLUSTERS
        jb      .eio
        cmp     rax, FS_FAT32_MAX_CLUSTERS
        ja      .eio
        mov     rdx, [fs_spf]
        shl     rdx, 7                  ; 128 FAT32 entries per sector
        lea     rcx, [rax + 2]
        cmp     rcx, rdx
        ja      .eio
        mov     [fs_clusters], rax
        mov     eax, [fs_bpb_buf + FS_BPB_ROOT_CLUSTER]
        cmp     eax, 2
        jb      .eio
        cmp     rax, rcx
        jae     .eio
        mov     [fs_root_cluster], rax

        movzx   eax, word [fs_bpb_buf + FS_BPB_EXT_FLAGS]
        test    eax, 0x80
        jz      .mirrored
        and     eax, 15
        cmp     rax, [fs_nfats]
        jae     .eio
        imul    rax, [fs_spf]
        add     [fs_current_fat_lba], rax
        mov     qword [fs_nfats], 1
.mirrored:
if defined K64_RUNTIME
        mov     qword [fs_info_lba], 0
        mov     qword [fs_backup_info_lba], 0
        movzx   eax, word [fs_bpb_buf + FS_BPB_INFO_SECTOR]
        test    eax, eax
        jz      .no_info
        cmp     rax, [fs_reserved]
        jae     .no_info
        movzx   edx, word [fs_bpb_buf + FS_BPB_BACKUP_BOOT]
        cmp     eax, edx
        je      .no_info
        lea     rcx, [r12 + rax]
        mov     [fs_info_lba], rcx
        test    edx, edx
        jz      .no_info
        add     eax, edx
        cmp     rax, [fs_reserved]
        jae     .no_info
        add     rax, r12
        mov     [fs_backup_info_lba], rax
.no_info:
        add     [fs_fat_lba], r12
        add     [fs_current_fat_lba], r12
        add     [fs_data_lba], r12
end if
        mov     rcx, [fs_root_cluster]
        call    fs_cluster_lba
        mov     [fs_root_lba], rax
        mov     rcx, [fs_current_fat_lba]
if defined K64_RUNTIME
        call    fs_fat_sector
        test    eax, eax
        jnz     .eio
else
        mov     rdx, fs_fat_cache
        mov     r8, [fs_spf]
        call    blk_read
        test    eax, eax
        jnz     .eio
        inc     qword [fs_test_reads]
end if
        mov     qword [fs_ready], 1
        xor     eax, eax
        jmp     .out
.enotready:
        mov     eax, FS_ENOTREADY
        jmp     .out
.eio:
        mov     eax, FS_EIO
.out:
        fs_leave
        ret

if defined K64_RUNTIME
; Separate the FAT window from the directory/file-sector cache.
; Its absolute LBA tag also distinguishes FATs on different partitions.
fs_fat_sector:
        fs_enter
        mov     eax, FS_ENOTREADY
        cmp     qword [blk_ready], 0
        je      .out
        cmp     rcx, [fs_fat_sector_tag]
        je      .hit
        mov     rbx, rcx
        mov     qword [fs_fat_sector_tag], -1
        lea     rdx, [fs_fat_window]
        mov     r8d, 1
        call    blk_read
        test    eax, eax
        jnz     .out
        mov     [fs_fat_sector_tag], rbx
        inc     qword [fs_test_reads]
.hit:
        xor     eax, eax
.out:
        fs_leave
        ret
end if
