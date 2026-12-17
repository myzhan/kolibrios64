; ISO 9660 and Joliet over a read-only, 512-byte block backend.
ISO_BLOCK = 2048
ISO_SHIFT = 11
ISO_FIRST_DESCRIPTOR = 16
ISO_DESCRIPTOR_LIMIT = 256
ISO_ROOT_RECORD = 156
ISO_FILE_MORE = 80h
ISO_FILE_COMMON_FLAGS = 6fh     ; existence, directory, associated, record, reserved

; ECX is the first logical block of the current session (zero for images).
; Publish geometry only after a primary descriptor
; and terminator have been seen. Prefer a valid Joliet supplementary tree.
fs_iso_mount:
        fs_enter
        sub     rsp,48
        mov     [rsp+56],ecx
        mov     r12d,ecx
        add     r12,ISO_FIRST_DESCRIPTOR
        lea     rax,[r12+ISO_DESCRIPTOR_LIMIT]
        mov     [rsp+64],rax
        xor     r13d,r13d                ; primary volume size
        xor     r14d,r14d                ; alternate volume size
        mov     r15,[blk_capacity]
        shr     r15,ISO_SHIFT-FS_SECTOR_SHIFT
.descriptor:
        cmp     r12, r15
        jae     .invalid
        cmp     r12,[rsp+64]
        jae     .invalid
        mov     ecx,r12d
        call    fs_iso_fetch
        test    eax,eax
        jnz     .invalid
        lea     rbx,[fs_iso_buffer]
        cmp     dword [rbx+1],'CD00'
        jne     .invalid
        cmp     byte [rbx+5],'1'
        jne     .invalid
        movzx   ebp,byte [rbx]
        cmp     ebp,255
        je      .publish
        cmp     ebp,1
        je      .fields
        cmp     ebp,2
        jne     .next
        cmp     word [rbx+88],'%/'
        jne     .next
        movzx   eax,byte [rbx+90]
        cmp     al,'@'
        je      .fields
        cmp     al,'C'
        je      .fields
        cmp     al,'E'
        jne     .next
.fields:
        cmp     byte [rbx+6],1
        jne     .next
        cmp     dword [rbx+128],00080800h
        jne     .next
        cmp     dword [rbx+120],01000001h ; one-volume set
        jne     .next
        cmp     dword [rbx+124],01000001h
        jne     .next
        mov     eax,[rbx+80]
        mov     r9d,[rbx+84]
        bswap   r9d
        cmp     eax,r9d
        jne     .next
        cmp     r9d,ISO_FIRST_DESCRIPTOR
        jbe     .next
        cmp     r9,r15
        ja      .next
        ; A session may describe its own length even though its directory
        ; extents are absolute disc addresses, including earlier sessions.
        mov     eax,[rsp+56]
        add     rax,r9
        cmp     rax,r15
        cmovbe  r9,rax                  ; also accept an already absolute end
        lea     rcx,[rbx+ISO_ROOT_RECORD]
        cmp     byte [rcx],34
        jne     .next
        test    byte [rcx+25],2
        jz      .next
        test    byte [rcx+25],ISO_FILE_MORE
        jnz     .next
        cmp     word [rcx+32],1
        jne     .next
        mov     [rsp+48],r9d
        call    fs_iso_extent
        test    eax,eax
        jnz     .next
        test    r8d,r8d
        jz      .next
        cmp     ebp,1
        jne     .joliet
        mov     r13d,[rsp+48]
        mov     [rsp+32],edx
        mov     [rsp+36],r8d
        mov     [rsp+72],r12d
        jmp     .next
.joliet:
        mov     r14d,[rsp+48]
        mov     [rsp+40],edx
        mov     [rsp+44],r8d
        mov     [rsp+76],r12d
.next:
        inc     r12d
        jmp     .descriptor
.publish:
        cmp     byte [rbx+6],1
        jne     .invalid
        cmp     r13d,r12d                ; terminator must be inside the volume
        jbe     .invalid
        xor     eax,eax
        mov     edx,[rsp+32]
        mov     r8d,[rsp+36]
        mov     r11d,[rsp+72]
        cmp     r14d,r12d
        jbe     .geometry
        inc     eax
        mov     r13d,r14d
        mov     edx,[rsp+40]
        mov     r8d,[rsp+44]
        mov     r11d,[rsp+76]
.geometry:
        mov     r10d,eax
        xor     eax,eax
        lea     rdi,[fs_ready]
        mov     ecx,FS_VOLUME_GEOMETRY/8
        rep     stosq
        mov     dword [fs_exfat_active],0
        mov     dword [fs_ntfs_active],0
        mov     [fs_iso_blocks],r13d
        mov     [fs_iso_joliet],r10d
        mov     [fs_root_cluster],rdx
        mov     [fs_iso_root_size],r8d
        mov     [fs_iso_volume_desc],r11
        shl     r13,ISO_SHIFT-FS_SECTOR_SHIFT
        mov     [fs_total],r13
        mov     qword [fs_spc],ISO_BLOCK/FS_SECTOR_SIZE
        mov     qword [fs_ready],1
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,48
        fs_leave
        ret

; RCX directory record, R9D volume size in logical blocks.
; Return RDX with the data LBA in bits 0–31, file unit in 32–39 and gap in
; 40–47. R8D is the byte size. Directory data must remain contiguous.
fs_iso_extent:
        mov     eax,FS_EIO
        cmp     dword [rcx+28],01000001h
        jne     .out
        mov     edx,[rcx+2]
        mov     r10d,[rcx+6]
        bswap   r10d
        cmp     edx,r10d
        jne     .out
        mov     r8d,[rcx+10]
        mov     r10d,[rcx+14]
        bswap   r10d
        cmp     r8d,r10d
        jne     .out
        cmp     byte [rcx+26],0
        jne     .interleaved
        cmp     byte [rcx+27],0
        jne     .out
        movzx   r10d,byte [rcx+1]
        add     rdx,r10
        lea     r10,[r8+ISO_BLOCK-1]
        shr     r10,ISO_SHIFT
        add     r10,rdx
        cmp     r10,r9
        ja      .out
        xor     eax,eax
.out:
        ret
.interleaved:
        test    byte [rcx+25],2
        jnz     .out
        push    rbx
        movzx   ebx,byte [rcx+26]       ; file unit in logical blocks
        movzx   r10d,byte [rcx+27]      ; gap between consecutive units
        movzx   ecx,byte [rcx+1]
        mov     r11,rdx
        test    ecx,ecx
        jz      .data_units
        cmp     ecx,ebx                ; the extended attributes fill one unit
        jne     .bad_interleave
        test    r8d,r8d
        jz      .data_units           ; an empty section has no following data unit
        add     r11,rbx
        add     r11,r10
.data_units:
        lea     rax,[r8+ISO_BLOCK-1]
        shr     rax,ISO_SHIFT
        test    eax,eax
        jnz     .round_units
        inc     eax                   ; account for an assigned empty unit
.round_units:
        dec     eax
        xor     edx,edx
        div     ebx                   ; index of the last file unit
        lea     rdx,[rbx+r10]
        imul    rax,rdx
        add     rax,rbx
        add     rax,r11               ; end of the last unit, without a trailing gap
        cmp     rax,r9
        ja      .bad_interleave
        mov     rdx,r10
        shl     rdx,8
        or      rdx,rbx
        shl     rdx,32
        or      rdx,r11
        xor     eax,eax
        pop     rbx
        ret
.bad_interleave:
        mov     eax,FS_EIO
        pop     rbx
        ret

; RCX ISO logical block. Read into the descriptor/directory scratch.
fs_iso_fetch:
        cmp     rcx,[fs_iso_cached]
        je      .cached
        sub     rsp,40
        mov     [rsp+32],rcx
        mov     qword [fs_iso_cached],-1
        shl     rcx,ISO_SHIFT-FS_SECTOR_SHIFT
        lea     rdx,[fs_iso_buffer]
        mov     r8d,ISO_BLOCK/FS_SECTOR_SIZE
        call    blk_read
        test    eax,eax
        jnz     .out
        mov     rcx,[rsp+32]
        mov     [fs_iso_cached],rcx
.out:
        add     rsp,40
        ret
.cached:
        xor     eax,eax
        ret

; RCX dir extent, EDX size, R8 byte offset. Return RDX record or zero at
; EOF, R8 next offset, R9 record start. The raw form keeps dot entries
; so multi-section file validation can require consecutive records.
fs_iso_next_raw:
        mov     r11d,1
        jmp     fs_iso_next.enter
fs_iso_next:
        xor     r11d,r11d
.enter:
        fs_enter
        mov     r12,rcx
        mov     r13d,edx
        mov     r14,r8
        mov     ebp,r11d
.block:
        cmp     r14,r13
        jae     .end
        mov     rcx,r14
        shr     rcx,ISO_SHIFT
        add     rcx,r12
        cmp     ecx,[fs_iso_blocks]
        jae     .bad
        call    fs_iso_fetch
        test    eax,eax
        jnz     .out
.record:
        mov     esi,r14d
        and     esi,ISO_BLOCK-1
        lea     rdx,[fs_iso_buffer+rsi]
        movzx   eax,byte [rdx]
        test    eax,eax
        jz      .padding
        cmp     eax,34
        jb      .bad
        lea     ecx,[rsi+rax]
        cmp     ecx,ISO_BLOCK
        ja      .bad
        add     r14,rax
        cmp     r14,r13
        ja      .bad
        movzx   ecx,byte [rdx+32]
        test    ecx,ecx
        jz      .bad
        add     ecx,33
        cmp     ecx,eax
        ja      .bad
        test    ebp,ebp
        jnz     .found
        cmp     word [rdx+32],1
        je      .special
        cmp     word [rdx+32],0101h
        jne     .found
.special:
        ; Current and parent directory identifiers are not user entries.
        mov     eax,r14d
        and     eax,ISO_BLOCK-1
        jnz     .record
        jmp     .block
.padding:
        add     r14,ISO_BLOCK
        and     r14,-ISO_BLOCK
        jmp     .block
.found:
        mov     r9,r14
        sub     r9,rax
        mov     r8,r14
        xor     eax,eax
        jmp     .out
.end:
        mov     r8,r13
        xor     edx,edx
        xor     eax,eax
        jmp     .out
.bad:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX record. Decode the identifier to the shared UTF-16 name buffer.
; EAX returns the number of units, or zero for an invalid name.
fs_iso_name:
        fs_enter
        mov     rbx,rcx
        movzx   r12d,byte [rbx+32]
        lea     rsi,[rbx+33]
        lea     rdi,[fs_lfn_disk_units]
        cmp     dword [fs_iso_joliet],0
        je      .ascii
        test    r12b,1
        jnz     .invalid
        shr     r12d,1
        jz      .invalid
        mov     ecx,r12d
.joliet:
        lodsw
        rol     ax,8
        stosw
        loop    .joliet
        jmp     .version
.ascii:
        mov     ecx,r12d
.ascii_unit:
        movzx   eax,byte [rsi]
        inc     rsi
        cmp     al,7fh
        jae     .invalid
        stosw
        loop    .ascii_unit
.version:
        lea     rsi,[fs_lfn_disk_units]
        test    byte [rbx+25],2
        jnz     .validate
        mov     ecx,r12d
        dec     ecx
        mov     edx,ecx
.digits:
        movzx   eax,word [rsi+rcx*2]
        sub     eax,'0'
        cmp     eax,9
        ja      .semicolon
        dec     ecx
        jns     .digits
        jmp     .invalid
.semicolon:
        cmp     ecx,edx
        je      .validate
        cmp     word [rsi+rcx*2],';'
        jne     .validate
        mov     r12d,ecx
        test    r12d,r12d
        jz      .invalid
        cmp     word [rsi+r12*2-2],'.'
        jne     .validate
        dec     r12d
.validate:
        test    r12d,r12d
        jz      .invalid
        xor     ecx,ecx
.unit:
        movzx   eax,word [rsi+rcx*2]
        cmp     eax,20h
        jb      .invalid
        cmp     eax,'/'
        je      .invalid
        cmp     eax,92
        je      .invalid
        cmp     eax,':'
        je      .invalid
        cmp     eax,0fffeh
        jae     .invalid
        sub     eax,0d800h
        cmp     eax,800h
        jb      .invalid
        inc     ecx
        cmp     ecx,r12d
        jb      .unit
        cmp     word [rsi],'.'
        jne     .pad
        cmp     r12d,1
        je      .invalid
        cmp     r12d,2
        jne     .pad
        cmp     word [rsi+2],'.'
        je      .invalid
.pad:
        lea     rdi,[rsi+r12*2]
        mov     eax,r12d
        xor     edx,edx
        mov     ecx,FS_LFN_SLOT_UNITS
        div     ecx
        test    edx,edx
        jz      .count
        inc     eax
        sub     ecx,edx
        dec     ecx
        mov     word [rdi],0
        add     rdi,2
        mov     edx,eax
        mov     eax,0ffffh
        rep     stosw
        mov     eax,edx
.count:
        mov     [fs_lfn_disk_slots],al
        mov     eax,r12d
        jmp     .out
.invalid:
        xor     eax,eax
.out:
        fs_leave
        ret

; RCX ISO-local pathname. Publish the conventional stat/open scratch entry.
fs_iso_resolve:
        fs_enter
        sub     rsp,16
        mov     r12,rcx
        mov     r13,[fs_root_cluster]
        mov     r14d,[fs_iso_root_size]
        mov     ebx,FS_ATTR_READ_ONLY or FS_ATTR_DIRECTORY
        lea     rbp,[r12+FS_PATH_MAX]
        mov     ecx,r13d
        mov     edx,r14d
        mov     r8d,ebx
        call    fs_iso_synthesize
.component:
        cmp     r12,rbp
        jae     .invalid
        mov     al,[r12]
        test    al,al
        jz      .resolved
        inc     r12
        cmp     al,'/'
        je      .component
        test    ebx,FS_ATTR_DIRECTORY
        jz      .denied
        lea     rcx,[r12-1]
.end_component:
        cmp     r12,rbp
        jae     .invalid
        mov     al,[r12]
        test    al,al
        jz      .prepare
        cmp     al,'/'
        je      .prepare
        inc     r12
        jmp     .end_component
.prepare:
        mov     rdx,r12
        sub     rdx,rcx
        call    fs_lfn_prepare
        test    eax,eax
        jnz     .out
        xor     r15d,r15d
.find:
        mov     rcx,r13
        mov     edx,r14d
        mov     r8,r15
        call    fs_iso_next
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .missing
        mov     r15,r8
        mov     [rsp+32],r9
        mov     rdi,rdx
        mov     rcx,rdx
        call    fs_iso_name
        test    eax,eax
        jz      .unmatched
        call    fs_lfn_equal
        test    eax,eax
        jnz     .matched
.unmatched:
        test    byte [rdi+25],ISO_FILE_MORE
        jz      .find
        xor     esi,esi
        jmp     .object
.matched:
        mov     esi,1
.object:
        mov     rcx,rdi
        mov     rdx,r14
        shl     rdx,32
        or      rdx,r13
        mov     r8,r15
        mov     r9,[rsp+32]
        call    fs_iso_object
        test    eax,eax
        jnz     .out
        mov     r15,r8
        test    esi,esi
        jz      .find
        movzx   r13d,word [fs_ent_buf+20]
        shl     r13d,16
        mov     r13w,[fs_ent_buf+26]
        mov     r14d,[fs_ent_buf+28]
        movzx   ebx,byte [fs_ent_buf+11]
        jmp     .component
.resolved:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EINVAL
        jmp     .out
.denied:
        mov     eax,FS_EPERM
        jmp     .out
.missing:
        mov     eax,FS_ENOENT
.out:
        add     rsp,16
        fs_leave
        ret

; ECX extent, EDX size, R8B native attributes.
fs_iso_synthesize:
        mov     r9d,ecx
        lea     rdi,[fs_ent_buf]
        mov     ecx,FS_ENTRY_SIZE/8
        xor     eax,eax
        rep     stosq
        mov     [fs_entry_lba],rax
        mov     [fs_entry_offset],rax
        mov     [fs_ent_buf+11],r8b
        mov     [fs_ent_buf+26],r9w
        shr     r9d,16
        mov     [fs_ent_buf+20],r9w
        mov     [fs_ent_buf+28],edx
        mov     [fs_iso_bytes],rdx
        ret

; Convert ISO hidden/directory bits into the native filesystem attributes.
fs_iso_attributes:
        mov     eax,ebx
        and     eax,2
        shl     eax,3
        and     ebx,1
        shl     ebx,1
        or      ebx,eax
        or      ebx,FS_ATTR_READ_ONLY
        ret

; RCX encoded extent, RDX destination, R8 byte count, R9 file position.
fs_iso_read_data:
        fs_enter
        mov     r13,rcx
        mov     rbp,rdx
        mov     r12,r8
        mov     r14,r9
        cld
.next:
        mov     rcx,r14
        shr     rcx,FS_SECTOR_SHIFT
        mov     rdx,r13
        call    fs_iso_sector_lba
        call    fs_sec_read
        test    eax,eax
        jnz     .out
        mov     ebx,r14d
        and     ebx,FS_SECTOR_SIZE-1
        lea     rsi,[fs_sec_cache+rbx]
        mov     ecx,FS_SECTOR_SIZE
        sub     ecx,ebx
        cmp     rcx,r12
        cmova   rcx,r12
        add     r14,rcx
        sub     r12,rcx
        mov     rdi,rbp
        rep     movsb
        mov     rbp,rdi
        test    r12,r12
        jnz     .next
        xor     eax,eax
.out:
        fs_leave
        ret

; RCX is a 512-byte sector within the payload, RDX is the encoded extent.
; Return the backend sector in RCX. The directory parser checked its bound.
fs_iso_sector_lba:
        mov     r8,rdx
        shr     r8,32
        mov     r9d,edx
        shl     r9,ISO_SHIFT-FS_SECTOR_SHIFT
        test    r8b,r8b
        jz      .linear
        movzx   r10d,r8b
        shl     r10d,ISO_SHIFT-FS_SECTOR_SHIFT
        mov     rax,rcx
        xor     edx,edx
        div     r10
        shr     r8d,8
        shl     r8d,ISO_SHIFT-FS_SECTOR_SHIFT
        imul    rax,r8
        add     rcx,rax
.linear:
        add     rcx,r9
        ret

; RBX = open directory descriptor, RDX = output, R8 = capacity, R9 = stride.
fs_iso_readdir:
        fs_enter
        sub     rsp,16
        mov     r13,rbx
        mov     rbp,rdx
        mov     r15,r9
        mov     r14,r8
        xor     r12d,r12d
        mov     r8,[r13+FS_FD_POS]
.next:
        mov     rax,r14
        sub     rax,r12
        cmp     rax,r15
        jb      .finish
        mov     rcx,[r13+FS_FD_CLUSTER]
        mov     edx,[r13+FS_FD_SIZE_OFF]
        call    fs_iso_next
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .finish
        mov     [rsp+32],r8
        mov     [rsp+40],r9
        mov     rsi,rdx
        mov     rcx,rdx
        call    fs_iso_name
        mov     ebx,eax
        mov     rcx,rsi
        mov     rdx,[r13+FS_FD_SIZE_OFF]
        shl     rdx,32
        or      rdx,[r13+FS_FD_CLUSTER]
        mov     r8,[rsp+32]
        mov     r9,[rsp+40]
        call    fs_iso_object
        mov     [rsp+32],r8
        cmp     eax,FS_ENOTSUP
        je      .advance
        test    eax,eax
        jnz     .out
        test    ebx,ebx
        jz      .advance
        mov     ecx,r15d
        shr     ecx,3
        mov     rdi,rbp
        xor     eax,eax
        rep     stosq
        mov     rax,[fs_iso_bytes]
        mov     [rbp+8],rax
        movzx   eax,byte [fs_ent_buf+11]
        mov     [rbp],eax
        lea     rcx,[fs_iso_utf8]
        mov     edx,UTF8_DIRENT_LONG_SIZE-UTF8_DIRENT_NAME
        call    fs_lfn_export
        cmp     byte [fs_iso_utf8],0
        je      .advance
        lea     rsi,[fs_iso_utf8]
        xor     edx,edx
.length:
        cmp     byte [rsi+rdx],0
        je      .alias
        inc     edx
        jmp     .length
.alias:
        mov     [rsp+40],rdx
        mov     rcx,rsi
        call    fs_norm_comp
        test    eax,eax
        jnz     .long
        lea     rsi,[fs_name_buf]
        lea     rdi,[rbp+16]
        mov     ecx,11
        rep     movsb
.long:
        cmp     r15d,FS_DIRENT_SIZE
        je      .emit
        ; ISO records carry only a modification stamp. Keep the other
        ; timestamps zero in the already cleared long directory entry.
        mov     eax,r15d
        cmp     eax,UTF8_DIRENT_LONG_SIZE
        jne     .capacity
        mov     eax,UTF8_DIRENT_CREATED
.capacity:
        sub     eax,UTF8_DIRENT_NAME
        cmp     [rsp+40],rax
        jae     .emit
        mov     eax,[fs_ent_buf+22]
        mov     [rbp+UTF8_DIRENT_MODIFIED],eax
        lea     rsi,[fs_iso_utf8]
        lea     rdi,[rbp+UTF8_DIRENT_NAME]
.copy:
        lodsb
        stosb
        test    al,al
        jnz     .copy
.emit:
        add     rbp,r15
        add     r12,r15
.advance:
        mov     r8,[rsp+32]
        jmp     .next
.finish:
        mov     [r13+FS_FD_POS],r8
        mov     edx,r12d
        xor     eax,eax
.out:
        add     rsp,16
        fs_leave
        ret

; RCX record, RDX packed containing directory (size:extent), R8 next
; record offset, R9 record start. Consume a complete file and publish one
; scratch entry. Bit 63 tags a multi-section or interleaved file locator;
; the other word holds the containing directory's size and extent.
fs_iso_object:
        fs_enter
        sub     rsp,16
        mov     r12,rcx
        mov     r13,rdx
        mov     r15,r8
        mov     [rsp+32],r9
        movzx   ebx,byte [r12+25]
        mov     r9d,[fs_iso_blocks]
        call    fs_iso_extent
        test    eax,eax
        jnz     .first_error
        mov     ebp,edx
        mov     r14d,r8d
        test    ebx,ISO_FILE_MORE
        jz      .publish
        test    ebx,2
        jnz     .invalid
        movzx   ecx,byte [r12+32]
        mov     [rsp+40],ecx
        lea     rsi,[r12+33]
        lea     rdi,[fs_iso_identifier]
        rep     movsb
.section:
        mov     ecx,r13d
        mov     rdx,r13
        shr     rdx,32
        mov     r8,r15
        call    fs_iso_next_raw
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     r15,r8
        mov     r12,rdx
        movzx   eax,byte [r12+32]
        cmp     eax,[rsp+40]
        jne     .invalid
        mov     ecx,eax
        lea     rsi,[r12+33]
        lea     rdi,[fs_iso_identifier]
        repe    cmpsb
        jne     .invalid
        movzx   eax,byte [r12+25]
        xor     eax,ebx
        test    eax,ISO_FILE_COMMON_FLAGS
        jnz     .invalid
        mov     rcx,r12
        mov     r9d,[fs_iso_blocks]
        call    fs_iso_extent
        test    eax,eax
        jnz     .invalid
        add     r14,r8
        test    byte [r12+25],ISO_FILE_MORE
        jnz     .section
.publish:
        mov     esi,ebx
        call    fs_iso_attributes
        mov     ecx,ebp
        mov     edx,r14d
        mov     r8d,ebx
        call    fs_iso_synthesize
        call    fs_iso_pack_date
        mov     [fs_ent_buf+22],eax
        mov     [fs_iso_bytes],r14
        test    esi,ISO_FILE_MORE
        jnz     .locator
        cmp     byte [r12+26],0
        jz      .next_offset
.locator:
        mov     rax,[rsp+32]
        bts     rax,63
        mov     [fs_entry_offset],rax
        mov     [fs_entry_lba],r13
.next_offset:
        xor     eax,eax
        jmp     .return
.first_error:
        test    ebx,ISO_FILE_MORE
        jz      .return
.invalid:
        mov     eax,FS_EIO
.return:
        mov     r8,r15
.out:
        add     rsp,16
        fs_leave
        ret

; R12 = ISO directory record. Pack the local recording date/time like FAT.
fs_iso_pack_date:
        movzx   eax,byte [r12+18]
        sub     eax,80                  ; ISO year starts at 1900
        cmp     eax,127
        ja      .unknown
        shl     eax,9
        movzx   ecx,byte [r12+19]
        dec     ecx
        cmp     ecx,11
        ja      .unknown
        inc     ecx
        shl     ecx,5
        or      eax,ecx
        movzx   ecx,byte [r12+20]
        dec     ecx
        cmp     ecx,30
        ja      .unknown
        inc     ecx
        or      eax,ecx
        shl     eax,16
        movzx   ecx,byte [r12+21]
        cmp     ecx,23
        ja      .unknown
        shl     ecx,11
        or      eax,ecx
        movzx   ecx,byte [r12+22]
        cmp     ecx,59
        ja      .unknown
        shl     ecx,5
        or      eax,ecx
        movzx   ecx,byte [r12+23]
        cmp     ecx,59
        ja      .unknown
        shr     ecx,1
        or      eax,ecx
        ret
.unknown:
        xor     eax,eax
        ret

; RCX packed directory, R8 offset. Return RDX encoded extent, R8 next offset,
; R9 data bytes and R11 flags for one section of a validated file.
fs_iso_get_section:
        sub     rsp,56
        mov     rdx,rcx
        shr     rdx,32
        mov     ecx,ecx
        call    fs_iso_next_raw
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     [rsp+32],r8
        mov     rcx,rdx
        mov     al,[rcx+25]
        mov     [rsp+40],al
        mov     r9d,[fs_iso_blocks]
        call    fs_iso_extent
        movzx   r11d,byte [rsp+40]
        mov     r9,r8
        mov     r8,[rsp+32]
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        add     rsp,56
        ret

; Like fs_iso_read_data, with RCX the tagged directory record offset
; and R10 the packed directory. No caller observes a partial read on error.
fs_iso_read_multi:
        fs_enter
        sub     rsp,16
        mov     r14d,ecx
        mov     rbp,rdx
        mov     rbx,r8
        mov     r15,r9
        mov     r13,r10
.next:
        mov     rcx,r13
        mov     r8,r14
        call    fs_iso_get_section
        test    eax,eax
        jnz     .out
        mov     r14,r8
        mov     r12d,r11d
        cmp     r15,r9
        jb      .read
        sub     r15,r9
        jmp     .continue
.read:
        sub     r9,r15
        cmp     r9,rbx
        cmova   r9,rbx
        mov     [rsp+32],r9
        mov     rcx,rdx
        mov     rdx,rbp
        mov     r8,r9
        mov     r9,r15
        call    fs_iso_read_data
        test    eax,eax
        jnz     .out
        mov     rax,[rsp+32]
        add     rbp,rax
        sub     rbx,rax
        jz      .done
        xor     r15d,r15d
.continue:
        test    r12d,ISO_FILE_MORE
        jnz     .next
        mov     eax,FS_EIO
        jmp     .out
.done:
        xor     eax,eax
.out:
        add     rsp,16
        fs_leave
        ret

; RCX detached FAT chain, RDX tagged offset, R8 packed ISO directory,
; R9D source volume. Append each extent through the standard staged writer.
fs_iso_copy_multi:
        fs_enter
        mov     rbp,rcx
        mov     r12d,edx
        mov     r13,r8
        mov     r14d,r9d
        mov     r15d,[fs_active_volume]
.next:
        mov     eax,r14d
        call    fs_select_volume
        mov     rcx,r13
        mov     r8,r12
        call    fs_iso_get_section
        test    eax,eax
        jnz     .restore
        mov     r12,r8
        mov     ebx,r11d
        mov     r8,r9
        mov     eax,r15d
        call    fs_select_volume
        mov     rcx,rbp
        mov     r9d,r14d
        call    fs_copy_chain_data
        test    eax,eax
        jnz     .out
        test    ebx,ISO_FILE_MORE
        jnz     .next
        jmp     .out
.restore:
        mov     ebx,eax
        mov     eax,r15d
        call    fs_select_volume
        mov     eax,ebx
.out:
        fs_leave
        ret
