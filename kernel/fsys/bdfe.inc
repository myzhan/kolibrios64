; Pack one batch of native long records into the original file manager's
; folder entry format. The private descriptor no longer needs the path
; buffer, so reuse it without growing the syscall stack or allocating pages.
; EAX = encoding, RDI = native byte count. EAX = status, R8 = output bytes.
assert (FSYS_BOUNCE_SIZE / UTF8_DIRENT_LONG_SIZE) * BDFE_UNICODE_SIZE <= FS_PATH_MAX
assert BDFE_UNICODE_SIZE-BDFE_NAME >= (FS_LFN_MAX_UNITS+1)*2
assert BDFE_OEM_SIZE-BDFE_NAME > FS_LFN_MAX_UNITS
fsys_pack_bdfe:
        fsys_enter
        mov     r14d,eax
        mov     r15d,BDFE_OEM_SIZE
        cmp     eax,BDFE_CP866
        jbe     .stride
        mov     r15d,BDFE_UNICODE_SIZE
.stride:
        lea     rbp,[fsys_bounce]
        lea     r12,[rbp+rdi]
        lea     rbx,[fsys_path_buf]
.next:
        mov     rdi,rbx
        mov     ecx,r15d
        shr     ecx,3
        xor     eax,eax
        rep stosq
        movzx   eax,byte [rbp]
        mov     [rbx+BDFE_ATTRIBUTES],eax
        mov     [rbx+BDFE_ENCODING],r14d
        mov     rax,[rbp+8]
        mov     [rbx+BDFE_SIZE],rax
        lea     rdi,[rbx+BDFE_CREATED]
        mov     eax,[rbp+UTF8_DIRENT_CREATED]
        xor     edx,edx
        cmp     byte [rbp+UTF8_DIRENT_CREATE_FRACTION],100
        setae   dl
        call    .date
        movzx   eax,word [rbp+UTF8_DIRENT_ACCESSED]
        shl     eax,16
        xor     edx,edx
        call    .date
        mov     eax,[rbp+UTF8_DIRENT_MODIFIED]
        xor     edx,edx
        call    .date

        ; Short-only FAT entries carry a padded 8.3 alias, not a long name.
        lea     rdi,[rbp+UTF8_DIRENT_NAME]
        cmp     byte [rdi],0
        jne     .length
        cmp     byte [rbp+16],0          ; stat without a name or alias
        je      .advance
        lea     rsi,[rbp+16]
        lea     r13,[rdi+UTF8_DIRENT_LONG_NAME_BYTES-1]
        lea     r10,[rsi+8]
        call    .part
        lea     rsi,[rbp+24]
        cmp     byte [rsi],' '
        je      .terminate
        mov     al,'.'
        stosb
        lea     r10,[rsi+3]
        call    .part
.terminate:
        mov     byte [rdi],0
        lea     rdi,[rbp+UTF8_DIRENT_NAME]
.length:
        mov     rsi,rdi
        mov     ecx,UTF8_DIRENT_LONG_NAME_BYTES
        xor     eax,eax
        repne scasb
        jne     .overflow
        sub     rdi,rsi
        lea     rdx,[rdi-1]
        lea     rdi,[rbx+BDFE_NAME]
        cmp     r14d,BDFE_UTF8
        jne     .decode
        cmp     edx,BDFE_UNICODE_SIZE-BDFE_NAME
        jae     .overflow
        mov     ecx,edx
        rep movsb
        jmp     .advance
.decode:
        call    fsys_encode_component
        test    eax,eax
        jnz     .out
.advance:
        add     rbx,r15
        add     rbp,UTF8_DIRENT_LONG_SIZE
        cmp     rbp,r12
        jb      .next
        lea     r8,[fsys_path_buf]
        sub     rbx,r8
        mov     r8,rbx
        xor     eax,eax
        jmp     .out
.overflow:
        mov     eax,FS_EOVERFLOW
.out:
        fsys_leave
        ret

; Original BDFE time/date byte layout. A zero date means unavailable.
.date:
        test    eax,0xffff0000
        jz      .skip_date
        mov     ecx,eax
        and     ecx,31
        lea     ecx,[rdx+rcx*2]
        mov     [rdi],cl
        shr     eax,5
        mov     ecx,eax
        and     ecx,63
        mov     [rdi+1],cl
        shr     eax,6
        mov     ecx,eax
        and     ecx,31
        mov     [rdi+2],cl
        shr     eax,5
        mov     ecx,eax
        and     ecx,31
        mov     [rdi+4],cl
        shr     eax,5
        mov     ecx,eax
        and     ecx,15
        mov     [rdi+5],cl
        shr     eax,4
        add     eax,1980
        mov     [rdi+6],ax
.skip_date:
        add     rdi,8
        ret

; At most eight CP866 bytes, a dot and three extension bytes can be
; expanded here, so even the longest alias fits the long-name area.
.part:
        cmp     rsi,r10
        jae     .end_part
        movzx   eax,byte [rsi]
        inc     rsi
        cmp     eax,' '
        je      .end_part
        test    eax,eax
        jz      .end_part
        cmp     eax,128
        jb      .ascii
        lea     rdx,[fs_label_cp866]
        movzx   eax,word [rdx+rax*2-256]
        sub     rsp,40
        call    fs_utf8_emit
        add     rsp,40
        jmp     .part
.ascii:
        stosb
        jmp     .part
.end_part:
        ret

; R12 syscall frame, RDX destination. Reuse the selected filesystem's
; 64-bit stat result and the same timestamp/encoding logic as READ_BDFE_AT.
fsys_bdfe_stat:
        fsys_enter
        mov     rbx,r12                 ; fs_device_directory returns R12D
        mov     r15,rdx
        cmp     qword [rbx+CPU_FRAME_R9],BDFE_UTF8
        ja      .invalid
        cmp     qword [rbx+CPU_FRAME_R10],BDFE_INFO_SIZE
        jb      .overflow
        mov     rcx,[rbx+CPU_FRAME_RSI]
        call    fsys_copy_mutation_path
        test    eax,eax
        jnz     .out
        lea     rdi,[fsys_bounce]
        xor     eax,eax
        mov     ecx,UTF8_DIRENT_LONG_SIZE/8
        rep stosq
        xor     r14d,r14d               ; no label for files or devices
        lea     rcx,[fsys_path_buf]
        call    fs_device_directory
        test    r12d,r12d
        jnz     .device
        lea     rdx,[fsys_stat_buf]
        call    fs_stat
        test    eax,eax
        jnz     .out
        lea     rcx,[fsys_path_buf]
        call    fs_path_volume
        test    eax,eax
        jnz     .out
.root:
        cmp     byte [rcx],0
        je      .volume
        cmp     byte [rcx],'/'
        jne     .entry
        inc     rcx
        jmp     .root
.entry:
        mov     eax,[fsys_stat_buf+8]
        mov     dword [fsys_bounce],eax
        mov     rax,qword [fsys_stat_buf]
        mov     qword [fsys_bounce+8],rax
        mov     eax,[fsys_stat_buf+FILE_STAT_MODIFIED]
        mov     dword [fsys_bounce+UTF8_DIRENT_MODIFIED],eax
        ; fs_stat resolves the entry and populates native metadata once.
        mov     eax,dword [fs_ent_buf+14]
        mov     dword [fsys_bounce+UTF8_DIRENT_CREATED],eax
        mov     ax,word [fs_ent_buf+18]
        mov     word [fsys_bounce+UTF8_DIRENT_ACCESSED],ax
        mov     al,byte [fs_ent_buf+13]
        mov     byte [fsys_bounce+UTF8_DIRENT_CREATE_FRACTION],al
        jmp     .pack
.device:
        ; Use the first mounted partition only to identify its backing
        ; medium. A device capacity includes the partition table and gaps.
        movzx   eax,byte [fs_volume_medium+rdx]
        cmp     eax,[blk_active_medium]
        je      .active
        imul    eax,BLK_MEDIUM_BYTES
        mov     rax,[blk_media+rax+BLK_MEDIUM_CAPACITY]
        jmp     .disk
.active:
        mov     rax,[blk_capacity]
.disk:
        mov     byte [fsys_bounce],FS_ATTR_DIRECTORY
        jmp     .bytes
.volume:
        mov     byte [fsys_bounce],BDFE_VOLUME
        mov     r14d,[rbx+CPU_FRAME_R9]
        mov     rax,[fs_total]
.bytes:
        mov     rcx,rax
        shr     rcx,64-FS_SECTOR_SHIFT
        jnz     .overflow
        shl     rax,FS_SECTOR_SHIFT
        mov     qword [fsys_bounce+8],rax
        test    r14d,r14d
        jz      .pack
        lea     rcx,[fsys_path_buf]
        call    fs_volume_label
        test    eax,eax
        js      .out
        cmp     eax,UTF8_DIRENT_LONG_NAME_BYTES
        jae     .overflow
        mov     rsi,rdx
        lea     rdi,[fsys_bounce+UTF8_DIRENT_NAME]
        lea     ecx,[rax+1]
        rep movsb
.pack:
        mov     eax,r14d
        mov     edi,UTF8_DIRENT_LONG_SIZE
        call    fsys_pack_bdfe
        test    eax,eax
        jnz     .out
        mov     r13d,BDFE_INFO_SIZE
        test    r14d,r14d
        jz      .publish
        lea     rdi,[fsys_path_buf+BDFE_NAME]
        mov     ecx,BDFE_UNICODE_SIZE-BDFE_NAME
        xor     eax,eax
        cmp     r14d,BDFE_UTF16LE
        je      .wide
        repne scasb
        jmp     .length
.wide:
        shr     ecx,1
        repne scasw
.length:
        lea     r13,[fsys_path_buf]
        sub     rdi,r13
        mov     r13,rdi
.publish:
        cmp     r13,[rbx+CPU_FRAME_R10]
        ja      .overflow
        mov     rcx,r15
        mov     rdx,r13
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .out
        mov     rcx,r15
        lea     rdx,[fsys_path_buf]
        mov     r8,r13
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .out
        mov     [rbx+CPU_FRAME_RDX],r13
        jmp     .out
.invalid:
        mov     eax,FS_EINVAL
        jmp     .out
.overflow:
        mov     eax,FS_EOVERFLOW
.out:
        fsys_leave
        ret

; RCX local path on a writable volume, R12 syscall frame. Copy and
; validate all requested fields before making any filesystem changes.
fsys_bdfe_set:
        fsys_enter
        mov     r13,rcx
.root:
        cmp     byte [rcx],0
        je      .denied
        cmp     byte [rcx],'/'
        jne     .record
        inc     rcx
        jmp     .root
.record:
        cmp     qword [r12+CPU_FRAME_R10],BDFE_SET_BYTES
        jb      .short
        mov     r14,[r12+CPU_FRAME_R9]
        cmp     r14,FILE_INFO_SET_ALL
        ja      .invalid
        test    r14d,r14d
        jnz     .copy
        mov     r14d,FILE_INFO_SET_ALL
.copy:
        lea     rbx,[fsys_bounce]
        mov     rcx,[r12+CPU_FRAME_RDX]
        mov     rdx,rbx
        mov     r8d,BDFE_SET_BYTES
        call    app_copy_from_user
        test    eax,eax
        jnz     .out
        lea     r15,[fsys_stat_buf]
        mov     eax,[rbx+BDFE_ATTRIBUTES]
        and     eax,FILE_INFO_EDITABLE
        mov     [r15+FILE_INFO_ATTRIBUTES],eax
        mov     dword [r15+FILE_INFO_CREATED],0
        mov     qword [r15+FILE_INFO_ACCESSED],0
        test    r14d,FILE_INFO_SET_CREATED
        jz      .accessed
        lea     rcx,[rbx+BDFE_CREATED]
        call    fsys_bdfe_pack_date
        jc      .invalid
        mov     [r15+FILE_INFO_CREATED],eax
        test    byte [rbx+BDFE_CREATED],1
        jz      .accessed
        mov     byte [r15+FILE_INFO_CREATE_FRACTION],100
.accessed:
        test    r14d,FILE_INFO_SET_ACCESSED
        jz      .modified
        mov     dword [rbx+BDFE_ACCESSED],0
        lea     rcx,[rbx+BDFE_ACCESSED]
        call    fsys_bdfe_pack_date
        jc      .invalid
        shr     eax,16
        mov     [r15+FILE_INFO_ACCESSED],ax
.modified:
        test    r14d,FILE_INFO_SET_MODIFIED
        jz      .apply
        lea     rcx,[rbx+BDFE_MODIFIED]
        call    fsys_bdfe_pack_date
        jc      .invalid
        mov     [r15+FILE_INFO_MODIFIED],eax
.apply:
        mov     rcx,r13
        mov     rdx,r15
        mov     r8d,r14d
        call    fs_set_file_info
        jmp     .out
.denied:
        mov     eax,FS_EPERM
        jmp     .out
.short:
        mov     eax,FS_EOVERFLOW
        jmp     .out
.invalid:
        mov     eax,FS_EINVAL
.out:
        fsys_leave
        ret

; RCX points at an 8-byte BDFE time/date pair. Reject values that
; would wrap silently when reduced to the packed FAT bit fields.
fsys_bdfe_pack_date:
        fsys_enter
        mov     rbp,rcx
        mov     eax,[rbp]
        and     eax,0xffffff
        or      eax,[rbp+4]
        jz      .valid
        movzx   edi,word [rbp+6]
        lea     eax,[rdi-1980]
        cmp     eax,127
        ja      .invalid
        movzx   esi,byte [rbp+5]
        lea     eax,[rsi-1]
        cmp     eax,11
        ja      .invalid
        call    gregorian_month_days
        movzx   edx,byte [rbp+4]
        test    edx,edx
        jz      .invalid
        cmp     edx,eax
        ja      .invalid
        lea     eax,[rdi-1980]
        shl     eax,4
        or      eax,esi
        shl     eax,5
        or      eax,edx
        movzx   edx,byte [rbp+2]
        cmp     edx,23
        ja      .invalid
        shl     eax,5
        or      eax,edx
        movzx   edx,byte [rbp+1]
        cmp     edx,59
        ja      .invalid
        shl     eax,6
        or      eax,edx
        movzx   edx,byte [rbp]
        cmp     edx,59
        ja      .invalid
        shr     edx,1
        shl     eax,5
        or      eax,edx
.valid:
        fsys_leave
        clc
        ret
.invalid:
        fsys_leave
        stc
        ret

; Shared by BDFE output and function 30.5. RSI/EDX UTF-8 component,
; R14D encoding (OEM or UTF-16LE), RDI destination advanced, R13 scratch.
fsys_encode_component:
        ; The VFAT decoder rejects malformed UTF-8, validates surrogate
        ; pairs and supplies up to 255 units. Exact 13-unit slots have
        ; no terminator, so bound the scan by the actual slot count.
        mov     rcx,rsi
        sub     rsp,40
        call    fs_lfn_prepare
        add     rsp,40
        test    eax,eax
        jnz     .out
        lea     rsi,[fs_lfn_units]
        movzx   ecx,byte [fs_lfn_slots]
        imul    ecx,FS_LFN_SLOT_UNITS
        lea     r13,[rsi+rcx*2]
.unit:
        cmp     rsi,r13
        jae     .done
        lodsw
        test    ax,ax
        jz      .done
        cmp     r14d,BDFE_UTF16LE
        jne     .oem
        stosw
        jmp     .unit
.oem:
        cmp     ax,128
        jb      .store
        movzx   edx,ax
        sub     edx,0xd800
        cmp     edx,0x400
        jae     .lookup
        add     rsi,2                    ; one replacement per scalar
        jmp     .unknown
.lookup:
        lea     rdx,[fs_label_cp866]
        xor     ecx,ecx
.search:
        cmp     [rdx+rcx*2],ax
        je      .found
        inc     ecx
        cmp     ecx,128
        jb      .search
.unknown:
        mov     al,'_'
        jmp     .store
.found:
        lea     eax,[rcx+128]
.store:
        stosb
        jmp     .unit
.done:
        xor     eax,eax
.out:
        ret
