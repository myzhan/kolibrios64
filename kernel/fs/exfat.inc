; Native exFAT read path. Geometry is saved with the existing volume slot.
EXFAT_CONTIG = 1 shl 32
EXFAT_SET_ENTRY = 0x85
EXFAT_STREAM_ENTRY = 0xc0
EXFAT_NAME_ENTRY = 0xc1
EXFAT_UPCASE_ENTRY = 0x82
EXFAT_BITMAP_ENTRY = 0x81
EXFAT_VOLUME_DIRTY = 2
EXFAT_MEDIA_FAILURE = 4

; RCX partition start, RDX length, R8 sector reader.
fs_exfat_probe:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        mov     r14,r8
        call    fs_exfat_probe_boot
        test    eax,eax
        jnz     .out
        lea     rcx,[r12+12]
        mov     rdx,r13
        mov     r8,r14
        call    fs_exfat_probe_boot
.out:
        fs_leave
        ret

fs_exfat_probe_boot:
        sub     rsp,40
        cmp     rdx,24
        jb      .invalid
        mov     rax,r8
        lea     rdx,[fs_exfat_boot]
        mov     r8d,1
        call    rax
        test    eax,eax
        jnz     .invalid
        mov     rax,'EXFAT   '
        cmp     [fs_exfat_boot+3],rax
        sete    al
        movzx   eax,al
        jmp     .out
.invalid:
        xor     eax,eax
.out:
        add     rsp,40
        ret

fs_exfat_mount:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        xor     r14d,r14d
        call    .try
        test    eax,eax
        jz      .out
        mov     r14d,12
        call    .try
.out:
        fs_leave
        ret
.try:
        sub     rsp,40
        lea     rcx,[r12+r14]
        mov     rdx,r13
        lea     r8,[blk_read]
        call    fs_exfat_probe_boot
        test    eax,eax
        jz      .invalid
        lea     rdi,[fs_exfat_boot]
        cmp     word [rdi+510],0xaa55
        jne     .invalid
        lea     rsi,[rdi+11]
.reserved:
        cmp     byte [rsi],0
        jne     .invalid
        inc     rsi
        lea     rax,[rdi+64]
        cmp     rsi,rax
        jb      .reserved
        cmp     byte [rdi+105],1
        jne     .invalid
        cmp     byte [rdi+108],9
        jne     .invalid
        cmp     byte [rdi+109],16
        ja      .invalid
        cmp     byte [rdi+110],1
        jne     .invalid
        mov     rax,[rdi+72]
        cmp     rax,r13
        ja      .invalid
        cmp     rax,24
        jbe     .invalid
        mov     ebx,[rdi+80]
        cmp     ebx,24
        jb      .invalid
        mov     ebp,[rdi+84]
        mov     esi,[rdi+88]
        lea     rcx,[rbx+rbp]
        cmp     rcx,rsi
        ja      .invalid
        mov     r15d,[rdi+92]
        test    r15d,r15d
        jz      .invalid
        cmp     r15d,0xfffffff5
        ja      .invalid
        lea     rdx,[r15+2]
        mov     rcx,rbp
        shl     rcx,7
        cmp     rdx,rcx
        ja      .invalid
        mov     ebp,[rdi+96]
        cmp     ebp,2
        jb      .invalid
        cmp     rbp,rdx
        jae     .invalid
        movzx   ecx,byte [rdi+109]
        mov     rdx,r15
        shl     rdx,cl
        add     rdx,rsi
        cmp     rdx,rax
        ja      .invalid
        lea     rcx,[r12+r14]
        call    fs_exfat_check_boot
        test    eax,eax
        jnz     .invalid
        lea     rdi,[fs_ready]
        xor     eax,eax
        mov     ecx,FS_VOLUME_GEOMETRY/8
        rep     stosq
        mov     qword [fs_sec_valid],0
        mov     [fs_root_cluster],rbp
        mov     [fs_clusters],r15
        add     rbx,r12
        mov     [fs_current_fat_lba],rbx
        add     rsi,r12
        mov     [fs_data_lba],rsi
        mov     rax,[fs_exfat_boot+72]
        mov     [fs_total],rax
        movzx   ecx,byte [fs_exfat_boot+109]
        mov     eax,1
        shl     eax,cl
        mov     [fs_spc],rax
        mov     [fs_exfat_cluster_shift],ecx
        shl     rax,9
        imul    rax,r15
        mov     [fs_exfat_root_bytes],rax
        mov     byte [fs_stream_upcase_ready],0
        call    fs_exfat_upcase_load
        test    eax,eax
        jnz     .invalid
        mov     dword [fs_exfat_active],1
        mov     [fs_exfat_base],r12
        test    r14d,r14d
        jnz     .ready
        test    word [fs_exfat_boot+106],1 or EXFAT_VOLUME_DIRTY or EXFAT_MEDIA_FAILURE
        jnz     .ready
        call    blk_can_flush
        test    eax,eax
        jz      .ready
        mov     qword [fs_exfat_writable],1
.ready:
        mov     qword [fs_ready],1
        xor     eax,eax
        add     rsp,40
        ret
.invalid:
        mov     eax,FS_EIO
        add     rsp,40
        ret

; Validate the repeated checksum from one complete boot region.
fs_exfat_check_boot:
        fs_enter
        mov     r12,rcx
        xor     ebx,ebx
        xor     ebp,ebp
.sector:
        lea     rcx,[r12+rbp]
        lea     rdx,[fs_exfat_sector]
        mov     r8d,1
        call    blk_read
        test    eax,eax
        jnz     .out
        xor     ecx,ecx
        lea     rdx,[fs_exfat_sector]
        cmp     ebp,11
        je      .verify
.byte:
        test    ebp,ebp
        jnz     .sum
        cmp     ecx,106
        je      .skip
        cmp     ecx,107
        je      .skip
        cmp     ecx,112
        je      .skip
.sum:
        ror     ebx,1
        movzx   eax,byte [rdx+rcx]
        add     ebx,eax
.skip:
        inc     ecx
        cmp     ecx,512
        jb      .byte
        inc     ebp
        jmp     .sector
.verify:
        cmp     [rdx+rcx],ebx
        jne     .invalid
        add     ecx,4
        cmp     ecx,512
        jb      .verify
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX = stream locator, R9 = byte offset, RDX = destination, R8 = length.
; Read allocated data only. The caller enforces the stream's valid length.
fs_exfat_read_bytes:
        fs_enter
        mov     rbx,rcx
        mov     ebp,ecx
        mov     rdi,rdx
        mov     r12,r8
        mov     r13,r9
        mov     ecx,[fs_exfat_cluster_shift]
        add     ecx,FS_SECTOR_SHIFT
        mov     r14,r9
        shr     r14,cl
        cmp     r14,[fs_clusters]
        jae     .invalid
        mov     r15,[fs_spc]
        shl     r15,FS_SECTOR_SHIFT
        dec     r15
        and     r13,r15
        cmp     ebp,2
        jb      .invalid
        bt      rbx,32
        jc      .contiguous
        ; Advance to the start cluster, then follow the chain in order.
        mov     rsi,r14
.seek:
        test    rsi,rsi
        jz      .cluster
        call    .next_cluster
        test    eax,eax
        jnz     .out
        dec     rsi
        jmp     .seek
.contiguous:
        add     rbp,r14
.cluster:
        lea     rax,[rbp-2]
        cmp     rax,[fs_clusters]
        jae     .invalid
        imul    rax,[fs_spc]
        mov     rcx,r13
        shr     rcx,9
        add     rcx,[fs_data_lba]
        add     rcx,rax
        mov     [fs_exfat_io_lba],rcx
        call    fs_sec_read
        test    eax,eax
        jnz     .out
        mov     edx,r13d
        and     edx,511
        mov     ecx,512
        sub     ecx,edx
        cmp     rcx,r12
        cmova   rcx,r12
        sub     r12,rcx
        add     r13,rcx
        lea     rsi,[fs_sec_cache+rdx]
        rep     movsb
        test    r12,r12
        jz      .out
        cmp     r13,r15
        jbe     .cluster
        xor     r13d,r13d
        inc     r14
        cmp     r14,[fs_clusters]
        jae     .invalid
        bt      rbx,32
        jc      .next_linear
        call    .next_cluster
        test    eax,eax
        jz      .cluster
        jmp     .out
.next_linear:
        inc     rbp
        jmp     .cluster
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret
.next_cluster:
        sub     rsp,40
        mov     ecx,ebp
        call    fs_exfat_fat_link
        test    eax,eax
        jnz     .link_result
        mov     ebp,edx
        cmp     ebp,-1
        jne     .link_result
        mov     eax,FS_ENOENT
        jmp     .link_result
.link_result:
        add     rsp,40
        ret

; ECX current cluster. Return its raw FAT link in EDX.
fs_exfat_fat_link:
        fs_enter
        mov     ebx,ecx
        lea     rax,[rcx-2]
        cmp     rax,[fs_clusters]
        jae     .invalid
        shr     ecx,7
        add     rcx,[fs_current_fat_lba]
        call    fs_sec_read
        test    eax,eax
        jnz     .out
        and     ebx,127
        mov     edx,[fs_sec_cache+rbx*4]
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX = directory locator, RDX length, R8 offset. Return the next entry
; set in the common metadata scratch, R8 next offset, nonzero RDX if found.
fs_exfat_next:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        mov     r14,r8
.primary:
        cmp     r14,r13
        jae     .end
        lea     rdx,[fs_exfat_set]
        call    .entry
        cmp     eax,FS_ENOENT
        jne     .check
        cmp     r12,[fs_root_cluster]
        je      .end
.check:
        test    eax,eax
        jnz     .out
        mov     al,[fs_exfat_set]
        test    al,al
        jz      .end
        cmp     al,EXFAT_SET_ENTRY
        jne     .primary
        lea     rax,[r14-32]
        mov     [fs_exfat_set_pos],rax
        mov     rax,[fs_exfat_io_lba]
        mov     [fs_exfat_set_lbas],rax
        mov     r15d,1
        movzx   ebp,byte [fs_exfat_set+1]
        cmp     ebp,2
        jb      .invalid
        lea     rbx,[fs_exfat_set+32]
.secondary:
        cmp     r14,r13
        jae     .invalid
        mov     rdx,rbx
        call    .entry
        test    eax,eax
        jnz     .invalid
        mov     rax,[fs_exfat_io_lba]
        mov     [fs_exfat_set_lbas+r15*8],rax
        inc     r15d
        add     rbx,32
        dec     ebp
        jnz     .secondary
        call    fs_exfat_set_checksum
        lea     rsi,[fs_exfat_set]
        cmp     ax,[rsi+2]
        jne     .invalid
        cmp     byte [rsi+32],EXFAT_STREAM_ENTRY
        jne     .invalid
        movzx   r15d,byte [rsi+35]
        test    r15d,r15d
        jz      .invalid
        mov     [fs_stream_name_length],r15d
        lea     rsi,[fs_exfat_set+64]
        lea     rdi,[fs_lfn_disk_units]
.names:
        cmp     rsi,rbx
        jae     .invalid
        cmp     byte [rsi],EXFAT_NAME_ENTRY
        jne     .invalid
        mov     r11,rsi
        add     rsi,2
        mov     ecx,15
        cmp     ecx,r15d
        cmova   ecx,r15d
        sub     r15d,ecx
        rep     movsw
        lea     rsi,[r11+32]
        test    r15d,r15d
        jnz     .names
        mov     eax,[fs_stream_name_length]
        call    fs_stream_finish_name
        call    fs_exfat_object
        test    eax,eax
        jnz     .out
        mov     edx,1
        jmp     .out
.end:
        xor     eax,eax
        xor     edx,edx
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        mov     r8,r14
        fs_leave
        ret
.entry:
        sub     rsp,40
        mov     rcx,r12
        mov     r8d,32
        mov     r9,r14
        call    fs_exfat_read_bytes
        add     r14,32
        add     rsp,40
        ret

fs_exfat_object:
        lea     rdx,[fs_exfat_set]
        mov     r8,[rdx+56]             ; DataLength
        mov     r9,[rdx+40]             ; ValidDataLength
        cmp     r9,r8
        ja      .invalid
        cmp     r8,[fs_exfat_root_bytes]
        ja      .invalid
        movzx   ecx,byte [rdx+33]
        test    ecx,not 3
        jnz     .invalid
        mov     eax,[rdx+52]
        test    r8,r8
        jz      .empty
        cmp     eax,2
        jb      .invalid
        lea     r10,[rax-2]
        cmp     r10,[fs_clusters]
        jae     .invalid
        jmp     .store
.empty:
        test    eax,eax
        jnz     .invalid
        test    byte [rdx+4],FS_ATTR_DIRECTORY
        jnz     .invalid
.store:
        and     ecx,2
        shl     rcx,31
        or      rcx,rax
        mov     [fs_stream_object_id],rcx
        mov     [fs_stream_valid_bytes],r9
        mov     [fs_stream_object_bytes],r8
        mov     qword [fs_ent_buf],0
        mov     qword [fs_ent_buf+8],0
        mov     qword [fs_ent_buf+16],0
        mov     qword [fs_ent_buf+24],0
        mov     al,[rdx+4]
        and     al,0x37
        cmp     qword [fs_exfat_writable],0
        jne     .attrs
        or      al,FS_ATTR_READ_ONLY
.attrs:
        mov     [fs_ent_buf+11],al
        mov     eax,[rdx+8]
        mov     [fs_ent_buf+14],eax
        mov     eax,[rdx+12]
        mov     [fs_ent_buf+22],eax
        mov     ax,[rdx+18]
        mov     [fs_ent_buf+18],ax
        mov     al,[rdx+20]
        mov     [fs_ent_buf+13],al
        xor     eax,eax
        ret
.invalid:
        mov     eax,FS_EIO
        ret

; A volume-defined uppercase table gives exFAT its filename semantics.
; Cache a verified, expanded table until the next volume selection.
fs_exfat_upcase_load:
        cmp     byte [fs_stream_upcase_ready],0
        jne     .cached
        fs_enter
        xor     ebx,ebx
.find:
        cmp     rbx,[fs_exfat_root_bytes]
        jae     .invalid
        mov     rcx,[fs_root_cluster]
        lea     rdx,[fs_exfat_set]
        mov     r8d,32
        mov     r9,rbx
        call    fs_exfat_read_bytes
        test    eax,eax
        jnz     .invalid
        mov     al,[fs_exfat_set]
        test    al,al
        jz      .invalid
        add     rbx,32
        cmp     al,EXFAT_UPCASE_ENTRY
        jne     .find
        mov     r12,[fs_exfat_set+24]
        cmp     r12,2
        jb      .invalid
        cmp     r12,131072
        ja      .invalid
        test    r12b,1
        jnz     .invalid
        mov     ecx,[fs_exfat_set+20]
        mov     [fs_exfat_upcase_first],rcx
        mov     r13d,[fs_exfat_set+4]
        lea     rdx,[fs_exfat_upcase_disk]
        mov     r8,r12
        xor     r9d,r9d
        call    fs_exfat_read_bytes
        test    eax,eax
        jnz     .invalid
        lea     rsi,[fs_exfat_upcase_disk]
        xor     edx,edx
        xor     ecx,ecx
.sum:
        ror     edx,1
        movzx   eax,byte [rsi+rcx]
        add     edx,eax
        inc     rcx
        cmp     rcx,r12
        jb      .sum
        cmp     edx,r13d
        jne     .invalid
        lea     rdi,[fs_stream_upcase]
        lea     r12,[rsi+r12]
        xor     ebx,ebx
.expand:
        cmp     rsi,r12
        jae     .complete
        cmp     ebx,65536
        jae     .invalid
        lodsw
        cmp     ax,0xffff
        jne     .emit
        cmp     ebx,65535
        je      .emit
        cmp     rsi,r12
        jae     .invalid
        lodsw
        movzx   ecx,ax
        test    ecx,ecx
        jz      .invalid
        lea     edx,[rbx+rcx]
        cmp     edx,65536
        ja      .invalid
.identity:
        mov     eax,ebx
        stosw
        inc     ebx
        dec     ecx
        jnz     .identity
        jmp     .expand
.emit:
        stosw
        inc     ebx
        jmp     .expand
.complete:
        cmp     ebx,65536
        jne     .invalid
        mov     byte [fs_stream_upcase_ready],1
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret
.cached:
        xor     eax,eax
        ret

fs_exfat_root:
        mov     qword [fs_entry_lba],0
        mov     rax,[fs_root_cluster]
        mov     [fs_stream_object_id],rax
        mov     rax,[fs_exfat_root_bytes]
        mov     [fs_stream_object_bytes],rax
        mov     [fs_stream_valid_bytes],rax
        mov     qword [fs_ent_buf],0
        mov     qword [fs_ent_buf+8],0
        mov     qword [fs_ent_buf+16],0
        mov     qword [fs_ent_buf+24],0
        mov     byte [fs_ent_buf+11],FS_ATTR_DIRECTORY or FS_ATTR_READ_ONLY
        ret

; RCX stream locator, RDX destination, R8 count, R9 offset, R10 valid size.
fs_exfat_read_file:
        fs_enter
        mov     rdi,rdx
        mov     r12,r8
        xor     ebx,ebx
        sub     r10,r9
        jbe     .zero_tail
        cmp     r8,r10
        cmova   r8,r10
        mov     rbx,r8
        call    fs_exfat_read_bytes
        cmp     eax,FS_ENOENT
        jne     .read_result
        mov     eax,FS_EIO
.read_result:
        test    eax,eax
        jnz     .out
.zero_tail:
        add     rdi,rbx
        mov     rcx,r12
        sub     rcx,rbx
        xor     eax,eax
        rep     stosb
.out:
        fs_leave
        ret

fs_exfat_set_checksum:
        lea     r9,[fs_exfat_set]
        movzx   r8d,byte [r9+1]
        inc     r8d
        shl     r8d,5
        xor     ecx,ecx
        xor     eax,eax
.next:
        cmp     ecx,2
        je      .skip
        cmp     ecx,3
        je      .skip
        movzx   edx,byte [r9+rcx]
        ror     ax,1
        add     ax,dx
.skip:
        inc     ecx
        cmp     ecx,r8d
        jb      .next
        ret
