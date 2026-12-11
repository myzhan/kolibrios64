; NTFS 3 data volumes. The disk format uses 48-bit record numbers and
; signed relative cluster runs. File and index records are fixup-checked
; before any attributes or directory keys are interpreted.
NTFS_MAX_RECORD = 65536
NTFS_STANDARD_INFO = 0x10
NTFS_VOLUME_INFO = 0x70
NTFS_LOG_FILE = 2
NTFS_VOLUME = 3
NTFS_ATTRIBUTE_LIST = 0x20
NTFS_FILE_NAME = 0x30
NTFS_DATA = 0x80
NTFS_INDEX_ROOT = 0x90
NTFS_INDEX_ALLOCATION = 0xa0
NTFS_BITMAP = 0xb0
NTFS_ROOT = 5
NTFS_UPCASE = 10
NTFS_FIRST_USER = 16
NTFS_INDEX_NAME = 1

; RCX first LBA, RDX partition sectors, R8 reader.
fs_ntfs_probe:
        sub     rsp,40
        cmp     rdx,16
        jb      .invalid
        mov     rax,r8
        lea     rdx,[fs_ntfs_boot]
        mov     r8d,1
        call    rax
        test    eax,eax
        jnz     .invalid
        mov     rax,'NTFS    '
        cmp     [fs_ntfs_boot+3],rax
        jne     .invalid
        cmp     word [fs_ntfs_boot+510],0xaa55
        sete    al
        movzx   eax,al
        jmp     .out
.invalid:
        xor     eax,eax
.out:
        add     rsp,40
        ret

fs_ntfs_mount:
        fs_enter
        mov     r12,rcx
        mov     r13,rdx
        lea     r8,[blk_read]
        call    fs_ntfs_probe
        test    eax,eax
        jz      .invalid
        lea     rbx,[fs_ntfs_boot]
        cmp     word [rbx+11],512
        jne     .invalid
        cmp     word [rbx+14],0
        jne     .invalid
        cmp     dword [rbx+16],0
        jne     .invalid
        cmp     word [rbx+22],0
        jne     .invalid
        cmp     dword [rbx+32],0
        jne     .invalid
        mov     r14,[rbx+0x28]
        cmp     r14,16
        jb      .invalid
        cmp     r14,r13
        ja      .invalid
        mov     rax,r14
        shr     rax,55
        jnz     .invalid
        movzx   ebp,byte [rbx+13]
        test    ebp,ebp
        jz      .invalid
        lea     eax,[rbp-1]
        test    ebp,eax
        jnz     .invalid
        bsf     r15d,ebp
        mov     cl,r15b
        mov     rax,r14
        shr     rax,cl
        cmp     [rbx+0x30],rax
        jae     .invalid
        cmp     [rbx+0x38],rax
        jae     .invalid
        lea     rdi,[fs_ready]
        mov     ecx,FS_VOLUME_GEOMETRY/8
        xor     eax,eax
        rep     stosq
        mov     [fs_total],r14
        mov     [fs_ntfs_base],r12
        mov     [fs_spc],rbp
        mov     [fs_ntfs_cluster_shift],r15d
        mov     ecx,r15d
        mov     rax,r14
        shr     rax,cl
        mov     [fs_clusters],rax
        add     r15d,9
        mov     ecx,r15d
        mov     rax,[rbx+0x30]
        shl     rax,cl
        mov     [fs_ntfs_mft_offset],rax
        mov     rax,[rbx+0x38]
        shl     rax,cl
        mov     [fs_ntfs_mirror_offset],rax
        movsx   ecx,byte [rbx+0x40]
        call    .record_size
        test    eax,eax
        jz      .invalid
        mov     [fs_ntfs_record_bytes],eax
        movsx   ecx,byte [rbx+0x44]
        call    .record_size
        test    eax,eax
        jz      .invalid
        mov     [fs_ntfs_index_bytes],eax
        call    fs_ntfs_mft_reset
        mov     byte [fs_stream_upcase_ready],0
        mov     qword [fs_sec_valid],0
        call    fs_ntfs_mft_load
        test    eax,eax
        jnz     .out
        mov     ecx,NTFS_ROOT
        lea     rdx,[fs_ntfs_record]
        call    fs_ntfs_get_record
        test    eax,eax
        jnz     .out
        test    word [fs_ntfs_record+22],2
        jz      .invalid
        mov     dword [fs_ntfs_active],1
        call    fs_ntfs_probe_write
        mov     qword [fs_ready],1
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret
.record_size:
        test    ecx,ecx
        js      .exponent
        test    ecx,ecx
        jz      .bad_size
        lea     eax,[rcx-1]
        test    ecx,eax
        jnz     .bad_size
        mov     eax,ecx
        mov     ecx,r15d
        shl     eax,cl
        jmp     .size_check
.exponent:
        neg     ecx
        cmp     ecx,16
        ja      .bad_size
        mov     eax,1
        shl     eax,cl
.size_check:
        cmp     eax,512
        jb      .bad_size
        cmp     eax,NTFS_MAX_RECORD
        ja      .bad_size
        ret
.bad_size:
        xor     eax,eax
        ret

fs_ntfs_bytes_read:
        mov     r10,[fs_ntfs_base]
        jmp     fs_volume_bytes_read

; RCX buffer, EDX byte length. Restore the words at each 512-byte boundary.
fs_ntfs_fixup:
        mov     r8d,edx
        shr     r8d,9
        inc     r8d
        cmp     r8w,[rcx+6]
        jne     .invalid
        movzx   eax,word [rcx+4]
        cmp     eax,8
        jb      .invalid
        test    eax,1
        jnz     .invalid
        lea     edx,[rax+r8*2]
        cmp     edx,510
        ja      .invalid
        lea     r9,[rcx+rax]
        mov     ax,[r9]
        lea     rdx,[rcx+510]
.next:
        add     r9,2
        cmp     [rdx],ax
        jne     .invalid
        mov     r10w,[r9]
        mov     [rdx],r10w
        add     rdx,512
        dec     r8d
        cmp     r8d,1
        ja      .next
        xor     eax,eax
        ret
.invalid:
        mov     eax,FS_EIO
        ret

; RCX buffer. Validate a record and its attribute area.
fs_ntfs_check_record:
        fs_enter
        mov     rbx,rcx
        cmp     dword [rbx],'FILE'
        jne     .invalid
        mov     edx,[fs_ntfs_record_bytes]
        call    fs_ntfs_fixup
        test    eax,eax
        jnz     .out
        test    word [rbx+22],1
        jz      .invalid
        mov     eax,[rbx+24]
        cmp     eax,[fs_ntfs_record_bytes]
        ja      .invalid
        movzx   ecx,word [rbx+20]
        cmp     ecx,42
        jb      .invalid
        test    ecx,7
        jnz     .invalid
        movzx   edx,word [rbx+4]
        movzx   r8d,word [rbx+6]
        lea     edx,[rdx+r8*2]
        cmp     ecx,edx
        jb      .invalid
        add     ecx,4
        cmp     ecx,eax
        ja      .invalid
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX record reference, RDX destination. Zero sequence means the caller
; addressed a fixed metadata record by number.
fs_ntfs_get_record:
        xor     r8d,r8d
; R8 = required full base reference for an extension record, or zero.
fs_ntfs_get_record_checked:
        fs_enter
        mov     rbx,rcx
        mov     rdi,rdx
        mov     r12,r8
        call    fs_ntfs_mft_load
        test    eax,eax
        jnz     .out
        mov     r9,rbx
        shl     r9,16
        shr     r9,16
        mov     r8d,[fs_ntfs_record_bytes]
        imul    r9,r8
        jo      .invalid
        mov     rcx,r9
        mov     rdx,rdi
        call    fs_ntfs_mft_read
        test    eax,eax
        jnz     .out
        mov     rcx,rdi
        call    fs_ntfs_check_record
        test    eax,eax
        jnz     .out
        cmp     [rdi+32],r12
        jne     .invalid
        shr     rbx,48
        test    ebx,ebx
        jz      .out
        cmp     bx,[rdi+16]
        je      .out
        mov     eax,FS_ENOENT
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX checked FILE record, EDX type, R8D 0 for unnamed, 1 for $I30.
; EAX status, RDX = attribute pointer or zero when absent.
fs_ntfs_attribute:
        mov     r9d,-1
; R9D = exact instance number, or -1 to accept any matching instance.
fs_ntfs_attribute_instance:
        mov     eax,[rcx+24]
        lea     r11,[rcx+rax]
        movzx   eax,word [rcx+20]
        add     rcx,rax
.next:
        lea     rax,[rcx+4]
        cmp     rax,r11
        ja      .invalid
        cmp     dword [rcx],-1
        je      .absent
        lea     rax,[rcx+24]
        cmp     rax,r11
        ja      .invalid
        mov     r10d,[rcx+4]
        cmp     r10d,24
        jb      .invalid
        test    r10d,7
        jnz     .invalid
        lea     rax,[rcx+r10]
        cmp     rax,r11
        ja      .invalid
        cmp     byte [rcx+8],1
        ja      .invalid
        jne     .type
        cmp     r10d,64
        jb      .invalid
.type:
        cmp     [rcx],edx
        jne     .advance
        cmp     r9d,-1
        je      .name
        cmp     [rcx+14],r9w
        jne     .advance
.name:
        movzx   eax,byte [rcx+9]
        test    r8d,r8d
        jnz     .named
        test    eax,eax
        jz      .found
        jmp     .advance
.named:
        cmp     eax,4
        jne     .advance
        movzx   eax,word [rcx+10]
        cmp     eax,24
        jb      .invalid
        add     eax,8
        cmp     eax,r10d
        ja      .invalid
        mov     r10,0x0030003300490024
        cmp     [rcx+rax-8],r10
        je      .found
        mov     r10d,[rcx+4]
.advance:
        add     rcx,r10
        jmp     .next
.found:
        mov     rdx,rcx
        xor     eax,eax
        ret
.absent:
        xor     eax,eax
        xor     edx,edx
        ret
.invalid:
        mov     eax,FS_EIO
        xor     edx,edx
        ret

; RCX attribute. Return EAX status, RDX length and R8 resident data if any.
fs_ntfs_attr_info:
        xor     r8d,r8d
        cmp     byte [rcx+8],0
        jne     .nonresident
        movzx   r9d,word [rcx+20]
        cmp     r9d,24
        jb      .invalid
        mov     edx,[rcx+16]
        lea     rax,[rdx+r9]
        mov     r10d,[rcx+4]
        cmp     rax,r10
        ja      .invalid
        lea     r8,[rcx+r9]
        xor     eax,eax
        ret
.nonresident:
        cmp     qword [rcx+16],0
        jne     .unsupported
        mov     rdx,[rcx+48]
        cmp     [rcx+56],rdx
        ja      .invalid
        xor     eax,eax
        ret
.unsupported:
        mov     eax,FS_ENOTSUP
        ret
.invalid:
        mov     eax,FS_EIO
        ret

; RCX attribute, RDX virtual cluster. Return RDX physical cluster (-1
; for a sparse run) and R8 clusters remaining in the mapped run.
fs_ntfs_map_run:
        fs_enter
        mov     r12,rdx
        mov     r13,[rcx+24]
        mov     r14,[rcx+16]
        cmp     r12,r14
        jb      .invalid
        cmp     r12,r13
        ja      .invalid
        mov     eax,[rcx+4]
        lea     rdi,[rcx+rax]
        movzx   eax,word [rcx+32]
        cmp     eax,64
        jb      .invalid
        lea     rsi,[rcx+rax]
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        mov     rax,-1
        shr     rax,cl
        cmp     r13,rax
        jae     .invalid
        inc     r13
        xor     ebx,ebx
.next:
        mov     rcx,rsi
        mov     rdx,rdi
        mov     r8,rbx
        call    fs_ntfs_decode_run
        test    eax,eax
        jnz     .out
        test    r9,r9
        jz      .invalid
        mov     rsi,rcx
        mov     rbx,r8
        mov     rax,r13
        sub     rax,r14
        cmp     r9,rax
        ja      .invalid
        mov     r8,r12
        sub     r8,r14
        cmp     r8,r9
        jb      .found
        add     r14,r9
        jmp     .next
.found:
        cmp     rdx,-1
        je      .length
        add     rdx,r8
.length:
        sub     r9,r8
        mov     r8,r9
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX next mapping pair, RDX limit, R8 preceding physical cluster.
; Return the advanced cursor, physical cluster (or -1), updated physical
; accumulator and cluster count in RCX, RDX, R8 and R9 respectively.
; A zero count denotes the end marker.
fs_ntfs_decode_run:
        fs_enter
        mov     rsi,rcx
        mov     rdi,rdx
        mov     r12,r8
        cmp     rsi,rdi
        jae     .invalid
        movzx   eax,byte [rsi]
        inc     rsi
        test    eax,eax
        jz      .end
        mov     ebp,eax
        shr     ebp,4
        and     eax,15
        dec     eax
        cmp     eax,8
        jae     .invalid
        cmp     ebp,8
        ja      .invalid
        lea     ebx,[rax+1]
        add     eax,ebp
        lea     rdx,[rsi+rax+1]
        cmp     rdx,rdi
        ja      .invalid
        mov     ecx,ebx
        call    .little
        add     rsi,rbx
        test    rax,rax
        jz      .invalid
        mov     r13,rax
        mov     rdx,-1
        test    ebp,ebp
        jz      .return
        mov     ecx,ebp
        call    .little
        add     rsi,rbp
        mov     ecx,8
        sub     ecx,ebp
        shl     ecx,3
        shl     rax,cl
        sar     rax,cl
        add     r12,rax
        jo      .invalid
        cmp     r12,[fs_clusters]
        jae     .invalid
        mov     rax,[fs_clusters]
        sub     rax,r12
        cmp     r13,rax
        ja      .invalid
        mov     rdx,r12
        jmp     .return
.end:
        xor     r13d,r13d
        xor     edx,edx
.return:
        mov     rcx,rsi
        mov     r8,r12
        mov     r9,r13
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret
.little:
        xor     eax,eax
.byte:
        movzx   r9d,byte [rsi+rcx-1]
        shl     rax,8
        or      rax,r9
        dec     ecx
        jnz     .byte
        ret

; RCX attribute, RDX output, R8 length, R9 byte offset.
fs_ntfs_attr_read:
        xor     r10d,r10d
; R10D selects a type and an optional $I30 name (bit 0) in the
; loaded attribute list. Zero keeps this read inside the base extent.
fs_ntfs_attr_read_listed:
        fs_enter
        sub     rsp,16
        mov     [rsp+32],r10d
        mov     rbx,rcx
        mov     rdi,rdx
        mov     r12,r8
        mov     r13,r9
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        mov     rax,r13
        add     rax,r12
        jc      .invalid
        cmp     rax,rdx
        ja      .invalid
        test    r8,r8
        jz      .nonresident
        lea     rsi,[r8+r13]
        mov     rcx,r12
        rep     movsb
        jmp     .done
.nonresident:
        test    word [rbx+12],0x40ff   ; compression or encryption
        jnz     .unsupported
        mov     r14,[rbx+56]
.next:
        test    r12,r12
        jz      .done
        cmp     r13,r14
        jae     .uninitialized
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        mov     rdx,r13
        shr     rdx,cl
        mov     rcx,rbx
        mov     r10d,[rsp+32]
        call    fs_ntfs_attr_map
        test    eax,eax
        jnz     .out
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        mov     r15,1
        shl     r15,cl
        dec     r15
        and     r15,r13
        shl     r8,cl
        sub     r8,r15
        mov     rsi,r14
        sub     rsi,r13
        cmp     rsi,r8
        cmova   rsi,r8
        cmp     rsi,r12
        cmova   rsi,r12
        cmp     rdx,-1
        je      .sparse
        mov     rax,rdx
        shl     rax,cl
        add     rax,r15
        mov     rcx,rax
        mov     rdx,rdi
        mov     r8,rsi
        call    fs_ntfs_bytes_read
        test    eax,eax
        jnz     .out
        add     rdi,rsi
        jmp     .advance
.sparse:
        xor     eax,eax
        mov     rcx,rsi
        rep     stosb
.advance:
        add     r13,rsi
        sub     r12,rsi
        jmp     .next
.uninitialized:
        xor     eax,eax
        mov     rcx,r12
        rep     stosb
.done:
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

; RCX base attribute, RDX VCN, R10D attribute-list selector.
; Result is the containing logical run from the base or a continuation.
fs_ntfs_attr_map:
        cmp     rdx,[rcx+24]
        jbe     fs_ntfs_map_run
        test    r10d,r10d
        jz      fs_ntfs_map_run
        fs_enter
        mov     rbx,rcx
        mov     r12,rdx
        mov     rcx,rdx
        lea     rdx,[fs_ntfs_data_extent]
        mov     r8d,r10d
        mov     r9d,r10d
        and     r9d,1
        and     r8d,not 1
        call    fs_ntfs_list_find
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        cmp     byte [rdx+8],1
        jne     .invalid
        mov     ax,[rbx+12]
        cmp     ax,[rdx+12]
        jne     .invalid
        mov     rcx,rdx
        mov     rdx,r12
        call    fs_ntfs_map_run
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; Root names are stored using the volume's $UpCase collation table.
fs_ntfs_upcase_load:
        cmp     byte [fs_stream_upcase_ready],0
        jne     .cached
        fs_enter
        mov     ecx,NTFS_UPCASE
        lea     rdx,[fs_ntfs_record]
        call    fs_ntfs_get_record
        test    eax,eax
        jnz     .out
        mov     ecx,NTFS_UPCASE
        mov     r8d,1
        call    fs_ntfs_file_data
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     rbx,rdx
        mov     rcx,rdx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        cmp     rdx,131072
        jne     .invalid
        mov     rcx,rbx
        lea     rdx,[fs_stream_upcase]
        mov     r8d,131072
        xor     r9d,r9d
        xor     r10d,r10d
        cmp     dword [fs_ntfs_list_bytes],0
        mov     eax,NTFS_DATA
        cmovne  r10d,eax
        call    fs_ntfs_attr_read_listed
        test    eax,eax
        jnz     .out
        mov     byte [fs_stream_upcase_ready],1
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret
.cached:
        xor     eax,eax
        ret

fs_ntfs_root_object:
        mov     ecx,NTFS_ROOT
        jmp     fs_ntfs_object

; RCX reference. Publish one object using the common stream scratch.
fs_ntfs_object:
        fs_enter
        mov     r12,rcx
        lea     rdx,[fs_ntfs_record]
        call    fs_ntfs_get_record
        test    eax,eax
        jnz     .out
        lea     rdi,[fs_ent_buf]
        mov     ecx,4
        xor     eax,eax
        rep     stosq
        mov     [fs_stream_object_id],r12
        mov     qword [fs_stream_object_bytes],0
        mov     qword [fs_stream_valid_bytes],0
        cmp     qword [fs_ntfs_writable],0
        jne     .record_type
        mov     byte [fs_ent_buf+11],FS_ATTR_READ_ONLY
.record_type:
        test    word [fs_ntfs_record+22],2
        jnz     .directory
        mov     rcx,r12
        xor     r8d,r8d
        call    fs_ntfs_file_data
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .times
        mov     rcx,rdx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        mov     [fs_stream_object_bytes],rdx
        jmp     .times
.directory:
        or      byte [fs_ent_buf+11],FS_ATTR_DIRECTORY
.times:
        lea     rcx,[fs_ntfs_record]
        mov     edx,NTFS_STANDARD_INFO
        xor     r8d,r8d
        call    fs_ntfs_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .out
        mov     rcx,rdx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        cmp     rdx,36
        jb      .invalid
        test    r8,r8
        jz      .invalid
        mov     rbx,r8
        mov     al,[rbx+32]
        and     al,FILE_INFO_EDITABLE
        or      [fs_ent_buf+11],al
        mov     rax,[rbx]
        call    fs_ntfs_fat_time
        mov     [fs_ent_buf+14],eax
        test    eax,eax
        jz      .modified_time
        mov     rax,[rbx]
        xor     edx,edx
        mov     ecx,20000000
        div     rcx
        mov     eax,edx
        xor     edx,edx
        mov     ecx,100000
        div     ecx
        mov     [fs_ent_buf+13],al
.modified_time:
        mov     rax,[rbx+8]
        call    fs_ntfs_fat_time
        mov     [fs_ent_buf+22],eax
        mov     rax,[rbx+24]
        call    fs_ntfs_fat_time
        shr     eax,16
        mov     [fs_ent_buf+18],ax
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RAX FILETIME to the packed native timestamp.
fs_ntfs_fat_time:
        xor     edx,edx
        mov     ecx,10000000
        div     rcx
        mov     rcx,11644473600
        sub     rax,rcx
        jb      .unknown
        mov     rdx,rax
        shr     rdx,32
        cmp     rdx,2
        jae     .unknown
        test    eax,eax
        jns     .convert
        inc     edx
.convert:
        jmp     fs_ext_fat_time
.unknown:
        xor     eax,eax
        ret

; RCX reference, RDX destination, R8 length, R9 offset.
fs_ntfs_read_file:
        fs_enter
        mov     r12,rdx
        mov     r13,r8
        mov     r14,r9
        mov     r15,rcx
        lea     rdx,[fs_ntfs_record]
        call    fs_ntfs_get_record
        test    eax,eax
        jnz     .out
        mov     rcx,r15
        mov     r8d,1
        call    fs_ntfs_file_data
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     rcx,rdx
        mov     rdx,r12
        mov     r8,r13
        mov     r9,r14
        xor     r10d,r10d
        cmp     dword [fs_ntfs_list_bytes],0
        mov     eax,NTFS_DATA
        cmovne  r10d,eax
        call    fs_ntfs_attr_read_listed
        jmp     .out
.invalid:
        mov     eax,FS_EIO
.out:
        fs_leave
        ret

; RCX directory reference, R8 position (block selector and offset),
; R9D permits DOS aliases for lookup, but not directory listings.
; EAX status, RDX nonzero for an entry, R8 next position.
NTFS_INDEX_FIND_NAME = 2
NTFS_INDEX_FIND_INSERT = 3
NTFS_INDEX_CHECK_EMPTY = 4
NTFS_INDEX_MAX_DEPTH = 64
NTFS_INDEX_PATH_ENTRY = 16

; RCX directory reference, R8D prepared UTF-16 length. Return the
; checked destination leaf and insertion address using the same output
; registers as exact lookup, plus RCX = index header. For an external
; leaf, R11 is the root child entry and the external path is recorded.
fs_ntfs_find_index_insert:
        mov     r9d,NTFS_INDEX_FIND_INSERT
        jmp     fs_ntfs_next

; RCX = directory reference. Verify the chain of terminal child keys.
fs_ntfs_check_empty_index:
        mov     r9d,NTFS_INDEX_CHECK_EMPTY
        jmp     fs_ntfs_next

; RCX directory reference, RDX checked FILE_NAME value, R8 file reference.
; Reuse traversal to return an exact key without loading its target FILE.
fs_ntfs_find_index_key:
        mov     r9d,NTFS_INDEX_FIND_NAME
fs_ntfs_next:
        fs_enter
        sub     rsp,96
        mov     r12,rcx
        mov     r13,r8
        mov     [rsp+68],r9d
        cmp     r9d,NTFS_INDEX_FIND_INSERT
        je      .prepare_insert
        cmp     r9d,NTFS_INDEX_CHECK_EMPTY
        je      .prepare_empty
        cmp     r9d,NTFS_INDEX_FIND_NAME
        jne     .directory
        mov     [rsp+80],rdx
        mov     [rsp+88],r8
        xor     r13d,r13d
        jmp     .directory
.prepare_insert:
        mov     [rsp+88],r8d            ; name length
        mov     qword [rsp+128],0      ; selected child entry in the root
        mov     dword [fs_ntfs_insert_ancestors],0
.prepare_empty:
        mov     dword [rsp+112],0      ; descent depth
        xor     r13d,r13d
.directory:
        lea     rdx,[fs_ntfs_directory]
        call    fs_ntfs_get_record
        test    eax,eax
        jnz     .out
        test    word [fs_ntfs_directory+22],2
        jz      .invalid

        mov     rcx,r12
        lea     rdx,[fs_ntfs_directory]
        call    fs_ntfs_load_attribute_list
        test    eax,eax
        jnz     .out
        mov     ecx,NTFS_INDEX_ROOT
        lea     rdx,[fs_ntfs_index_root_record]
        call    fs_ntfs_directory_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     rax,r12
        cmp     dword [fs_ntfs_list_bytes],0
        cmovne  rax,[fs_ntfs_selected_ref]
        mov     [rsp+96],rax          ; owner of the resident index root
        lea     rcx,[fs_ntfs_directory]
        lea     rax,[fs_ntfs_index_root_record]
        cmp     rdx,rax
        cmovae  rcx,rax
        mov     [rsp+104],rcx         ; buffer holding its owner record
        mov     rcx,rdx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        test    r8,r8
        jz      .invalid
        cmp     rdx,32
        jb      .invalid
        cmp     dword [r8],NTFS_FILE_NAME
        jne     .invalid
        cmp     dword [r8+4],1          ; COLLATION_FILE_NAME
        jne     .invalid
        mov     eax,[fs_ntfs_index_bytes]
        cmp     eax,[r8+8]
        jne     .invalid
        add     r8,16
        sub     rdx,16
        mov     [rsp+32],r8
        mov     [rsp+40],rdx
        mov     dword [rsp+64],0
        mov     qword [rsp+56],0
        test    byte [r8+12],1
        jnz     .load_index_allocation
        cmp     dword [rsp+68],NTFS_INDEX_CHECK_EMPTY
        jne     .select_block
.load_index_allocation:
        mov     ecx,NTFS_INDEX_ALLOCATION
        lea     rdx,[fs_ntfs_index_alloc_record]
        call    fs_ntfs_directory_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .no_index_allocation
        cmp     byte [rdx+8],1
        jne     .invalid
        cmp     word [rdx+12],0
        jne     .invalid
        cmp     qword [rdx+16],0
        jne     .unsupported
        mov     [rsp+48],rdx
        mov     rax,[rdx+48]
        xor     edx,edx
        mov     ecx,[fs_ntfs_index_bytes]
        div     rcx
        test    rdx,rdx
        jnz     .invalid
        mov     ecx,0xfffffffe
        cmp     rax,rcx
        ja      .unsupported
        mov     [rsp+64],eax
        mov     ecx,NTFS_BITMAP
        lea     rdx,[fs_ntfs_index_bitmap_record]
        call    fs_ntfs_directory_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jz      .invalid
        mov     [rsp+56],rdx
        jmp     .select_block
.no_index_allocation:
        mov     rax,[rsp+32]
        test    byte [rax+12],1
        jnz     .invalid
        mov     ecx,NTFS_BITMAP
        lea     rdx,[fs_ntfs_index_bitmap_record]
        call    fs_ntfs_directory_attribute
        test    eax,eax
        jnz     .out
        test    rdx,rdx
        jnz     .invalid
.select_block:
        mov     rbx,r13
        shr     rbx,32
        jnz     .allocated
        mov     rbp,[rsp+32]           ; index header
        mov     rdx,[rsp+40]           ; bytes available at header
        jmp     .header
.allocated:
        cmp     ebx,[rsp+64]
        ja      .end
        dec     ebx
        mov     r9d,ebx
        shr     r9d,3
        lea     rdx,[rsp+72]
        mov     rcx,[rsp+56]
        mov     r8d,1
        xor     r10d,r10d
        cmp     dword [fs_ntfs_list_bytes],0
        mov     eax,NTFS_BITMAP or NTFS_INDEX_NAME
        cmovne  r10d,eax
        call    fs_ntfs_attr_read_listed
        test    eax,eax
        jnz     .out
        and     ebx,7
        movzx   eax,byte [rsp+72]
        bt      eax,ebx
        jc      .read_index
        cmp     dword [rsp+68],NTFS_INDEX_FIND_INSERT
        je      .invalid              ; a tree child must be allocated
        cmp     dword [rsp+68],NTFS_INDEX_CHECK_EMPTY
        je      .invalid
        jmp     .next_block
.read_index:
        mov     rbx,r13
        shr     rbx,32
        dec     rbx
        mov     r8d,[fs_ntfs_index_bytes]
        imul    rbx,r8
        mov     r9,rbx
        mov     rcx,[rsp+48]
        lea     rdx,[fs_ntfs_index]
        xor     r10d,r10d
        cmp     dword [fs_ntfs_list_bytes],0
        mov     eax,NTFS_INDEX_ALLOCATION or NTFS_INDEX_NAME
        cmovne  r10d,eax
        call    fs_ntfs_attr_read_listed
        test    eax,eax
        jnz     .out
        lea     rcx,[fs_ntfs_index]
        cmp     dword [rcx],'INDX'
        jne     .invalid
        ; The fixup array must fit between the node header and its keys.
        movzx   eax,word [rcx+4]
        cmp     eax,40
        jb      .invalid
        movzx   edx,word [rcx+6]
        lea     eax,[rax+rdx*2-24]
        cmp     [rcx+24],eax
        jb      .invalid
        mov     edx,[fs_ntfs_index_bytes]
        call    fs_ntfs_fixup
        test    eax,eax
        jnz     .out
        mov     edx,[fs_ntfs_index_bytes]
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        mov     eax,1
        shl     eax,cl
        cmp     eax,edx
        jbe     .vcn
        mov     ecx,9
.vcn:
        shr     rbx,cl
        cmp     rbx,[fs_ntfs_index+16]
        jne     .invalid
        lea     rbp,[fs_ntfs_index+24]
        sub     edx,24
.header:
        mov     qword [rsp+120],0      ; first larger key in this node
        test    byte [rbp+12],0xfe
        jnz     .invalid
        mov     eax,[rbp+8]             ; allocated bytes from header
        cmp     rax,rdx
        ja      .invalid
        mov     r15d,[rbp+4]            ; occupied bytes from header
        cmp     r15d,eax
        ja      .invalid
        mov     eax,[rbp]               ; offset to first entry
        cmp     eax,16
        jb      .invalid
        test    eax,7
        jnz     .invalid
        mov     r14d,r13d
        test    r14d,r14d
        cmovz   r14d,eax
        cmp     r14d,eax
        jb      .invalid
.entry:
        mov     eax,r14d
        add     rax,16
        cmp     rax,r15
        ja      .invalid
        lea     rsi,[rbp+r14]
        movzx   edi,word [rsi+8]
        cmp     edi,16
        jb      .invalid
        test    edi,7
        jnz     .invalid
        lea     rax,[r14+rdi]
        cmp     rax,r15
        ja      .invalid
        test    word [rsi+12],not 3
        jnz     .invalid
        add     r14, rdi
        test    byte [rsi+12],2
        jz      .entry_name
        cmp     dword [rsp+68],NTFS_INDEX_FIND_INSERT
        je      .insert_end
        cmp     dword [rsp+68],NTFS_INDEX_CHECK_EMPTY
        je      .insert_end
        jmp     .next_block
.entry_name:
        movzx   edx,word [rsi+10]
        cmp     edx,66
        jb      .invalid
        lea     eax,[rdx+16]
        test    byte [rsi+12],1
        jz      .key
        add     eax,8
.key:
        cmp     eax,edi
        ja      .invalid
        movzx   ecx,byte [rsi+16+64]
        test    ecx,ecx
        jz      .invalid
        lea     eax,[rcx*2+66]
        cmp     eax,edx
        ja      .invalid
        cmp     byte [rsi+16+65],3
        ja      .invalid
        cmp     dword [rsp+68],NTFS_INDEX_CHECK_EMPTY
        je      .nonempty
        cmp     dword [rsp+68],NTFS_INDEX_FIND_INSERT
        je      .insert_key
        cmp     dword [rsp+68],NTFS_INDEX_FIND_NAME
        je      .find_name
        cmp     byte [rsi+16+65],2
        jne     .reference
        cmp     dword [rsp+68],0
        je      .entry                 ; DOS alias of a listed Windows name
.reference:
        mov     rax,[rsi]
        mov     rdx,rax
        shl     rax,16
        shr     rax,16
        cmp     rax,NTFS_FIRST_USER
        jb      .entry                 ; reserved system records and dot
        mov     rax,rdx
        shr     rax,48
        jz      .invalid
        test    dword [rsi+16+56],0x400
        jnz     .entry                 ; reparse-point targets are unsupported
        mov     rbx,rdx
        mov     eax,ecx
        lea     rdi,[fs_lfn_disk_units]
        add     rsi,16+66
        rep     movsw
        call    fs_stream_finish_name
        cmp     dword [rsp+68],0
        je      .object
        call    fs_stream_name_equal
        test    eax,eax
        jz      .entry
.object:
        mov     rcx,rbx
        call    fs_ntfs_object
        cmp     eax,FS_ENOENT
        je      .entry
        test    eax,eax
        jnz     .out
        shr     r13,32
        shl     r13,32
        or      r13,r14
        mov     edx,1
        jmp     .out
.insert_key:
        mov     al,[rsi+12]
        cmp     al,[rbp+12]
        jne     .invalid
        lea     rcx,[rsi+16]
        mov     edx,[rsp+88]
        call    fs_ntfs_create_collate
        test    eax,eax
        jz      .exists
        jg      .insert_lower_key
        cmp     qword [rsp+120],0
        jne     .entry
        mov     [rsp+120],rsi
        jmp     .entry
.insert_lower_key:
        cmp     qword [rsp+120],0      ; reject a reversed search boundary
        jne     .invalid
        jmp     .entry
.insert_end:
        cmp     r14,r15
        jne     .invalid
        cmp     word [rsi+10],0
        jne     .invalid
        movzx   eax,byte [rbp+12]
        lea     ecx,[rax*8+16]
        cmp     edi,ecx
        jne     .invalid
        or      eax,2
        cmp     [rsi+12],ax
        jne     .invalid
        cmp     dword [rsp+68],NTFS_INDEX_CHECK_EMPTY
        je      .empty_node
        mov     rdx,[rsp+120]
        test    rdx,rdx
        cmovz   rdx,rsi
        test    byte [rbp+12],1
        jz      .insert_leaf
        inc     dword [rsp+112]
        cmp     dword [rsp+112],NTFS_INDEX_MAX_DEPTH
        ja      .invalid
        cmp     dword [rsp+112],1
        jne     .remember_index_branch
        mov     [rsp+128],rdx
        jmp     .insert_child
.remember_index_branch:
        mov     ecx,[rsp+112]
        sub     ecx,2
        imul    ecx,NTFS_INDEX_PATH_ENTRY
        lea     r9,[fs_ntfs_insert_path]
        mov     rax,r13
        shr     rax,32
        dec     rax
        mov     r8d,[fs_ntfs_index_bytes]
        imul    rax,r8
        mov     [r9+rcx],rax          ; original branch stream offset
        lea     rax,[fs_ntfs_index]
        mov     r8,rdx
        sub     r8,rax
        mov     [r9+rcx+8],r8         ; selected child entry within the block
        jmp     .insert_child
.empty_node:
        test    byte [rbp+12],1
        jz      .empty_bitmap
        inc     dword [rsp+112]
        cmp     dword [rsp+112],NTFS_INDEX_MAX_DEPTH
        ja      .invalid
        mov     rdx,rsi
.insert_child:
        movzx   eax,word [rdx+8]
        mov     rax,[rdx+rax-8]       ; VCN from the selected child pointer
        mov     ecx,[fs_ntfs_cluster_shift]
        add     ecx,9
        mov     edx,[fs_ntfs_index_bytes]
        bsf     r8d,edx
        mov     edx,9
        cmp     ecx,r8d
        cmova   ecx,edx              ; sector units for sub-cluster blocks
        sub     r8d,ecx
        mov     ecx,r8d
        mov     edx,1
        shl     edx,cl
        dec     edx
        test    rax,rdx
        jnz     .invalid
        shr     rax,cl
        mov     edx,[rsp+64]
        cmp     rax,rdx               ; compare the zero-based block ordinal
        jae     .invalid
        inc     eax
        mov     r13,rax
        shl     r13,32
        jmp     .select_block
.empty_bitmap:
        mov     rbx,[rsp+56]
        test    rbx,rbx
        jz      .end
        cmp     word [rbx+12],0
        jne     .invalid
        mov     rcx,rbx
        call    fs_ntfs_attr_info
        test    eax,eax
        jnz     .out
        test    r8,r8
        jnz     .empty_bitmap_size
        cmp     rdx,[rbx+56]
        jne     .invalid
        cmp     rdx,[rbx+40]
        ja      .invalid
.empty_bitmap_size:
        mov     eax,[rsp+64]
        add     rax,7
        shr     rax,3
        cmp     rdx,rax
        jb      .invalid
        mov     r14,rdx
        xor     r12d,r12d
        mov     r15d,[rsp+112]
        ; Every set bit must correspond to one of the visited nodes.
.empty_bitmap_read:
        test    r14,r14
        jz      .empty_bitmap_done
        mov     ebp,FS_SECTOR_SIZE
        cmp     rbp,r14
        cmova   rbp,r14
        mov     rcx,rbx
        lea     rdx,[fs_ntfs_index]
        mov     r8,rbp
        mov     r9,r12
        call    fs_ntfs_attr_read
        test    eax,eax
        jnz     .out
        lea     rsi,[fs_ntfs_index]
        mov     rcx,rbp
.empty_bitmap_count:
        movzx   eax,byte [rsi]
        popcnt  eax,eax
        sub     r15d,eax
        jc      .invalid
        inc     rsi
        dec     rcx
        jnz     .empty_bitmap_count
        add     r12,rbp
        sub     r14,rbp
        jmp     .empty_bitmap_read
.empty_bitmap_done:
        test    r15d,r15d
        jnz     .invalid
        jmp     .end
.insert_leaf:
        mov     rcx,rbp
        mov     rax,r13
        shr     rax,32
        jz      .find_root
        mov     r11,[rsp+128]
        mov     eax,[rsp+112]
        dec     eax
        mov     [fs_ntfs_insert_ancestors],eax
        jmp     .find_allocated
.find_name:
        mov     rax,[rsp+88]
        cmp     [rsi],rax
        jne     .entry
        mov     rdx,[rsp+80]
        lea     r9,[rsi+16]
        mov     rax,[rdx]
        cmp     [r9],rax
        jne     .entry
        movzx   ecx,byte [rdx+64]
        lea     eax,[rcx*2+66]
        cmp     [rsi+10],ax
        jne     .entry
        lea     rsi,[rdx+64]
        lea     rdi,[r9+64]
        lea     ecx,[rcx*2+2]
        repe    cmpsb
        jne     .entry
        mov     rdx,r9                ; FILE_NAME value in the matching key
        mov     rax,r13
        shr     rax,32
        jnz     .find_allocated
.find_root:
        mov     r9,[rsp+104]         ; containing FILE record
        mov     r11,[rsp+96]          ; its reference, possibly an extension
        xor     r10d,r10d
        xor     eax,eax
        jmp     .out
.find_allocated:
        lea     r9,[fs_ntfs_index]    ; containing INDX block
        mov     r10,[rsp+48]          ; $INDEX_ALLOCATION first extent
        xor     eax,eax
        jmp     .out
.next_block:
        shr     r13,32
        inc     r13
        shl     r13,32
        jmp     .select_block
.end:
        xor     edx,edx
        xor     eax,eax
        jmp     .out
.exists:
        mov     eax,FS_EEXIST
        jmp     .out
.nonempty:
        mov     eax,FS_EBUSY
        jmp     .out
.invalid:
        mov     eax,FS_EIO
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        mov     r8,r13
        add     rsp,96
        fs_leave
        ret

; ECX $I30 attribute type, RDX extension-record scratch.
fs_ntfs_directory_attribute:
        cmp     dword [fs_ntfs_list_bytes],0
        je      .local
        mov     r8d,ecx
        mov     r9d,NTFS_INDEX_NAME
        xor     ecx,ecx
        jmp     fs_ntfs_list_find
.local:
        mov     edx,ecx
        lea     rcx,[fs_ntfs_directory]
        mov     r8d,NTFS_INDEX_NAME
        jmp     fs_ntfs_attribute
