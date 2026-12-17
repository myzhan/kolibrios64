; RCX = kernel path. Return the label length in EAX and its pointer in RDX.
; Cache successful reads until the slot's geometry is published again.
fs_volume_label:
        fs_enter
        mov     r15d,[fs_active_volume]
        xor     r12d,r12d
        call    fs_path_volume
        test    eax,eax
        jnz     .restore
        mov     r14d,edx
        mov     eax,r14d
        call    fs_select_volume
        lea     rax,[atapi_read]
        cmp     [blk_backend],rax
        jne     .mounted
        call    fs_optical_mount_selected
        test    eax,eax
        jnz     .restore
.mounted:
        cmp     qword [fs_ready],0
        je      .missing
        imul    eax,r14d,VOLUME_LABEL_BYTES
        lea     r12,[fs_label_cache+rax]
        mov     eax,[fs_label_lengths+r14*4]
        test    eax,eax
        jns     .restore
        call    fs_read_volume_label
        test    eax,eax
        js      .restore
        mov     [fs_label_lengths+r14*4],eax
        mov     rdi,r12
        lea     rsi,[fs_label_utf8]
        lea     ecx,[rax+1]
        rep movsb
        jmp     .restore
.missing:
        mov     eax,FS_ENOENT
.restore:
        mov     ebx,eax
        test    r15d,r15d
        js      .out
        mov     eax,r15d
        call    fs_select_volume
.out:
        mov     eax,ebx
        mov     rdx,r12
        fs_leave
        ret

fs_read_volume_label:
        fs_enter
        cmp     dword [fs_iso_blocks],0
        jne     .iso
        cmp     dword [fs_ext_inodes],0
        jne     .ext
        cmp     dword [fs_exfat_active],0
        jne     .exfat
        cmp     dword [fs_ntfs_active],0
        jne     .ntfs
        cmp     dword [fs_xfs_version],0
        jne     .xfs

        mov     rcx,[fs_fat_lba]
        sub     rcx,[fs_reserved]
        call    fs_sec_read
        test    eax,eax
        jnz     .error
        cmp     byte [fs_sec_cache+66],0x29
        jne     .empty
        lea     rsi,[fs_sec_cache+71]
        mov     rax,'NO NAME '
        cmp     [rsi],rax
        jne     .fat_label
        cmp     word [rsi+8],'  '
        jne     .fat_label
        cmp     byte [rsi+10],' '
        je      .empty
.fat_label:
        lea     rdi,[fs_label_units]
        lea     rdx,[fs_label_cp866]
        mov     ecx,11
.oem:
        movzx   eax,byte [rsi]
        inc     rsi
        cmp     al,128
        jb      .oem_unit
        mov     ax,[rdx+rax*2-256]
.oem_unit:
        stosw
        loop    .oem
        lea     rcx,[fs_label_units]
        mov     edx,11
        jmp     .utf16le

.ext:
        mov     rcx,[fs_ext_base]
        mov     rdx,[fs_total]
        lea     r8,[blk_read]
        xor     r9d,r9d
        call    fs_ext_super
        test    eax,eax
        jz      .error
        lea     rcx,[fs_ext_super_buf+0x78]
        mov     edx,16
        jmp     .raw
.xfs:
        mov     rcx,[fs_xfs_base]
        call    fs_sec_read
        test    eax,eax
        jnz     .error
        lea     rcx,[fs_sec_cache+108]
        mov     edx,12
        jmp     .raw
.iso:
        mov     rcx,[fs_iso_volume_desc]
        call    fs_iso_fetch
        test    eax,eax
        jnz     .error
        lea     rcx,[fs_iso_buffer+40]
        mov     edx,32
        cmp     dword [fs_iso_joliet],0
        je      .raw
        mov     edx,16
        mov     r8d,1
        jmp     .wide
.ntfs:
        mov     ecx,NTFS_VOLUME
        lea     rdx,[fs_ntfs_record]
        call    fs_ntfs_get_record
        test    eax,eax
        jnz     .error
        lea     rcx,[fs_ntfs_record]
        mov     edx,0x60                ; $VOLUME_NAME
        xor     r8d,r8d
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .error
        test    rdx,rdx
        jz      .empty
        mov     rcx,rdx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .error
        test    r8,r8
        jz      .error
        cmp     rdx,256
        ja      .error
        shr     edx,1
        jc      .error
        mov     rcx,r8
        jmp     .utf16le
.exfat:
        call    fs_exfat_label_entry
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .empty
        movzx   eax,byte [rdx+1]
        cmp     eax,11
        ja      .error
        lea     rcx,[rdx+2]
        mov     edx,eax
.utf16le:
        xor     r8d,r8d
.wide:
        call    fs_label_export_utf16
        jmp     .out
.raw:
        call    fs_label_export_bytes
        jmp     .out
.empty:
        mov     byte [fs_label_utf8],0
        xor     eax,eax
        jmp     .out
.error:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; Scan live root records in directory-sector order. A cyclic FAT chain
; is rejected with a moving checkpoint and a doubling comparison interval.
fs_exfat_label_entry:
        fs_enter
        mov     r12,[fs_root_cluster]
        mov     r13,r12
        mov     r14d,1
        xor     r15d,r15d
.cluster:
        lea     rax,[r12-2]
        cmp     rax,[fs_clusters]
        jae     .invalid
        mov     rcx,r12
        call    fs_cluster_lba
        mov     rbx,rax
        mov     rbp,[fs_spc]
.sector:
        mov     rcx,rbx
        call    fs_sec_read
        test    eax,eax
        jnz     .invalid
        lea     rdx,[fs_sec_cache]
        mov     ecx,FS_SECTOR_SIZE/32
.entry:
        cmp     byte [rdx],0
        je      .missing
        cmp     byte [rdx],0x83
        je      .found
        add     rdx,32
        loop    .entry
        inc     rbx
        dec     rbp
        jnz     .sector
        mov     ecx,r12d
        call    fs_exfat_fat_link
        test    eax,eax
        jnz     .invalid
        cmp     edx,-1
        je      .missing
        mov     r12d,edx
        cmp     r12,r13
        je      .invalid
        inc     r15
        cmp     r15,r14
        jb      .cluster
        mov     r13,r12
        shl     r14,1
        xor     r15d,r15d
        jmp     .cluster
.missing:
        xor     edx,edx
.found:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; EXT and XFS labels are byte strings. Preserve their encoding as stored.
fs_label_export_bytes:
        fs_enter
        mov     rsi,rcx
        mov     ecx,edx
        lea     rdi,[fs_label_utf8]
.byte:
        lodsb
        test    al,al
        jz      .done
        cmp     al,32
        jae     .store
        mov     al,'?'
.store:
        stosb
        loop    .byte
.done:
        call    fs_label_finish
        fs_leave
        ret

; RCX UTF-16 units, EDX count, R8D nonzero for big endian.
fs_label_export_utf16:
        fs_enter
        mov     rsi,rcx
        lea     r12,[rsi+rdx*2]
        lea     rdi,[fs_label_utf8]
        lea     r13,[rdi+VOLUME_LABEL_BYTES-1]
        mov     ebx,r8d
.unit:
        cmp     rsi,r12
        jae     .finish
        call    .read
        test    eax,eax
        jz      .finish
        lea     ebp,[rax-0xd800]
        cmp     ebp,0x800
        jae     .scalar
        cmp     ebp,0x400
        jae     .invalid
        cmp     rsi,r12
        jae     .invalid
        call    .read
        sub     eax,0xdc00
        cmp     eax,0x400
        jae     .invalid
        shl     ebp,10
        lea     eax,[rax+rbp+0x10000]
.scalar:
        cmp     eax,32
        jae     .emit
        mov     eax,'?'
.emit:
        call    fs_utf8_emit
        jc      .invalid
        jmp     .unit
.finish:
        call    fs_label_finish
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret
.read:
        movzx   eax,word [rsi]
        add     rsi,2
        test    ebx,ebx
        jz      .native
        rol     ax,8
.native:
        ret

fs_label_finish:
        lea     rcx,[fs_label_utf8]
.trim:
        cmp     rdi,rcx
        jbe     .done
        cmp     byte [rdi-1],' '
        jne     .done
        dec     rdi
        jmp     .trim
.done:
        mov     byte [rdi],0
        mov     rax,rdi
        sub     rax,rcx
        ret

fs_label_cp866:
        dw 0x0410, 0x0411, 0x0412, 0x0413, 0x0414, 0x0415, 0x0416, 0x0417
        dw 0x0418, 0x0419, 0x041a, 0x041b, 0x041c, 0x041d, 0x041e, 0x041f
        dw 0x0420, 0x0421, 0x0422, 0x0423, 0x0424, 0x0425, 0x0426, 0x0427
        dw 0x0428, 0x0429, 0x042a, 0x042b, 0x042c, 0x042d, 0x042e, 0x042f
        dw 0x0430, 0x0431, 0x0432, 0x0433, 0x0434, 0x0435, 0x0436, 0x0437
        dw 0x0438, 0x0439, 0x043a, 0x043b, 0x043c, 0x043d, 0x043e, 0x043f
        dw 0x2591, 0x2592, 0x2593, 0x2502, 0x2524, 0x2561, 0x2562, 0x2556
        dw 0x2555, 0x2563, 0x2551, 0x2557, 0x255d, 0x255c, 0x255b, 0x2510
        dw 0x2514, 0x2534, 0x252c, 0x251c, 0x2500, 0x253c, 0x255e, 0x255f
        dw 0x255a, 0x2554, 0x2569, 0x2566, 0x2560, 0x2550, 0x256c, 0x2567
        dw 0x2568, 0x2564, 0x2565, 0x2559, 0x2558, 0x2552, 0x2553, 0x256b
        dw 0x256a, 0x2518, 0x250c, 0x2588, 0x2584, 0x258c, 0x2590, 0x2580
        dw 0x0440, 0x0441, 0x0442, 0x0443, 0x0444, 0x0445, 0x0446, 0x0447
        dw 0x0448, 0x0449, 0x044a, 0x044b, 0x044c, 0x044d, 0x044e, 0x044f
        dw 0x0401, 0x0451, 0x0404, 0x0454, 0x0407, 0x0457, 0x040e, 0x045e
        dw 0x00b0, 0x2219, 0x00b7, 0x221a, 0x2116, 0x00a4, 0x25a0, 0x00a0
