; Walk primary records first, then logical data volumes in extended
; partitions. Use the same walker for ATA discovery and real mounts.
FS_MBR_TABLE_OFFSET = 446
FS_MBR_RECORD_SIZE = 16
FS_MBR_RECORDS = 4
FS_EBR_LIMIT = 256

; RSI = sector zero, RCX = capacity, RDX = reader, R8 = visitor.
; Visitor: RCX = first LBA, RDX = length, R8 = reader; nonzero stops.
fs_mbr_scan:
        fs_enter
        sub     rsp, FS_MBR_RECORDS * FS_MBR_RECORD_SIZE
        mov     rbp, rcx
        mov     r12, rdx
        mov     r13, r8
        call    fs_partition_scale
        mov     [rsp+32+FS_MBR_RECORDS*FS_MBR_RECORD_SIZE],rax
        mov     rcx,rax
        mov     rax,rbp
        xor     edx,edx
        div     rcx
        mov     rbp,rax
        add     rsi, FS_MBR_TABLE_OFFSET
        lea     rdi, [rsp + 32]
        mov     ecx, FS_MBR_RECORDS * FS_MBR_RECORD_SIZE / 8
        cld
        rep     movsq
        mov     r15, rdi
        xor     ebx, ebx
.pass:
        lea     r14, [rsp + 32]
.record:
        mov     rsi, r14
        call    fs_mbr_record
        test    eax, eax
        jz      .next
        test    ebx, ebx
        jnz     .extended
        call    fs_mbr_is_data
        jmp     .wanted
.extended:
        call    fs_mbr_is_extended
.wanted:
        test    eax, eax
        jz      .next
        mov     r9, rcx
        lea     r10, [rcx + rdx]
        cmp     r10, rbp
        ja      .next
        lea     rdi, [rsp + 32]
.overlap:
        cmp     rdi, r14
        je      .next_record
        cmp     byte [rdi + 4], 0
        je      .next_record
        mov     ecx, [rdi + 8]
        cmp     rcx, r10
        jae     .next_record
        mov     edx, [rdi + 12]
        test    edx, edx
        jz      .next_record
        add     rcx, rdx
        cmp     r9, rcx
        jb      .next
.next_record:
        add     rdi, FS_MBR_RECORD_SIZE
        cmp     rdi, r15
        jb      .overlap

        mov     rcx, r9
        mov     rdx, r10
        sub     rdx, r9
        mov     r8, r12
        test    ebx, ebx
        jnz     .logical
        imul    rcx,[rsp+32+FS_MBR_RECORDS*FS_MBR_RECORD_SIZE]
        imul    rdx,[rsp+32+FS_MBR_RECORDS*FS_MBR_RECORD_SIZE]
        call    r13
        jmp     .visited
.logical:
        mov     r9, r13
        call    fs_ebr_scan
.visited:
        test    eax, eax
        jnz     .out
.next:
        add     r14, FS_MBR_RECORD_SIZE
        cmp     r14, r15
        jb      .record
        inc     ebx
        cmp     ebx, 2
        jb      .pass
        xor     eax, eax
.out:
        add     rsp, FS_MBR_RECORDS * FS_MBR_RECORD_SIZE
        fs_leave
        ret

; Validate one record and return type, relative start and length.
fs_mbr_record:
        test    byte [rsi], 0x7f
        jnz     .invalid
        mov     ecx, [rsi + 8]
        mov     edx, [rsi + 12]
        test    ecx, ecx
        jz      .invalid
        test    edx, edx
        jz      .invalid
        movzx   eax, byte [rsi + 4]
        ret
.invalid:
        xor     eax, eax
        ret

fs_mbr_is_data:
        cmp     eax,0x07                  ; IFS, including exFAT
        je      .yes
        cmp     eax,0x83                  ; Linux filesystem
        je      .yes
        sub     eax, 0x0b
        cmp     eax, 1
        setbe   al
        movzx   eax, al
        ret
.yes:
        mov     eax,1
        ret

fs_mbr_is_extended:
        cmp     eax, 0x05
        je      .yes
        cmp     eax, 0x0f
        je      .yes
        cmp     eax, 0xc5
        je      .yes
        cmp     eax, 0xd5
        je      .yes
        xor     eax, eax
        ret
.yes:
        mov     eax, 1
        ret

; RCX = container start, RDX = length, R8 = reader, R9 = visitor.
; Consecutive EBRs must advance. The next EBR may not sit inside a
; published partition. Both link and volume bounds stay in the container.
fs_ebr_scan:
        fs_enter
        sub     rsp, FS_SECTOR_SIZE + 32
        mov     r12, r8
        mov     r13, r9
        mov     rbp, rcx
        mov     r14, rcx
        lea     r15, [rcx + rdx]
        mov     ebx, FS_EBR_LIMIT
        call    fs_partition_scale
        mov     [rsp+32+FS_SECTOR_SIZE],rax
.sector:
        mov     rcx, r14
        imul    rcx,[rsp+32+FS_SECTOR_SIZE]
        lea     rdx, [rsp + 32]
        mov     r8d, 1
        call    r12
        test    eax, eax
        jnz     .done
        cmp     word [rsp + 32 + FS_BPB_SIG], FS_BPB_SIG_VALUE
        jne     .done
        xor     r8d, r8d               ; volume start
        xor     r9d, r9d               ; volume length
        xor     r10d, r10d             ; next EBR (container-relative record)
        xor     r11d, r11d             ; indicates a data record was seen
        xor     edi, edi               ; indicates a link record was seen
        lea     rsi, [rsp + 32 + FS_MBR_TABLE_OFFSET]
.entry:
        cmp     byte [rsi + 4], 0
        je      .advance
        call    fs_mbr_record
        test    eax, eax
        jz      .done
        call    fs_mbr_is_extended
        test    eax, eax
        jnz     .link
        test    r11d, r11d
        jnz     .done
        inc     r11d
        movzx   eax, byte [rsi + 4]
        call    fs_mbr_is_data
        test    eax, eax
        jz      .advance
        lea     r8, [r14 + rcx]
        mov     r9, rdx
        jmp     .advance
.link:
        test    edi, edi
        jnz     .done
        inc     edi
        add     rcx, rbp
        cmp     rcx, r14
        jbe     .advance
        lea     rax, [rcx + rdx]
        cmp     rax, r15
        cmovbe  r10, rcx
.advance:
        add     rsi, FS_MBR_RECORD_SIZE
        lea     rax, [rsp + 32 + FS_MBR_TABLE_OFFSET + FS_MBR_RECORDS * FS_MBR_RECORD_SIZE]
        cmp     rsi, rax
        jb      .entry
        test    r9, r9
        jz      .next
        mov     rax, r15
        test    r10, r10
        cmovnz  rax, r10
        lea     rdx, [r8 + r9]
        cmp     rdx, rax
        ja      .next
        mov     [rsp + 32], r10
        mov     rcx, r8
        mov     rdx, r9
        imul    rcx,[rsp+32+FS_SECTOR_SIZE]
        imul    rdx,[rsp+32+FS_SECTOR_SIZE]
        mov     r8, r12
        call    r13
        test    eax, eax
        jnz     .out
        mov     r10, [rsp + 32]
.next:
        test    r10, r10
        jz      .done
        mov     r14, r10
        dec     ebx
        jnz     .sector
.done:
        xor     eax, eax
.out:
        add     rsp, FS_SECTOR_SIZE + 32
        fs_leave
        ret
