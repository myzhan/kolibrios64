; SCSI/MMC over the ATA PACKET transports. Expose the optical drive's
; 2048-byte data blocks through the kernel's 512-byte block ABI.
ATAPI_BLOCK_BYTES = 2048
ATAPI_BLOCK_SHIFT = 11
ATAPI_SUBBLOCK_SHIFT = 9
ATAPI_BLOCK_RATIO = ATAPI_BLOCK_BYTES / BLK_SECTOR_SIZE
ATAPI_IDENTIFY = 0xa1
ATAPI_PACKET = 0xa0
ATAPI_SATA_SIGNATURE = 0xeb140101
ATAPI_MMC_READ_CAPACITY = 0x25
ATAPI_MMC_READ10 = 0x28
ATAPI_MMC_READ_TOC = 0x43
ATAPI_MMC_START_STOP = 0x1b
ATAPI_MMC_ALLOW_REMOVAL = 0x1e
ATAPI_MMC_REQUEST_SENSE = 0x03
ATAPI_MMC_TEST_UNIT_READY = 0x00
ATAPI_SENSE_BYTES = 18
ATAPI_SESSION_BYTES = 12

; RCX = transport packet routine. Decode IDENTIFY PACKET, then measure
; the inserted disc. Empty drives do not consume a filesystem slot.
atapi_setup:
        blk_enter
        mov     [ata_packet_exec],rcx
        mov     qword [ata_disc_epoch],1
        mov     ax,[ata_ident]
        and     ax,0xdf00
        cmp     ax,0x8500               ; packet device, peripheral type 5
        jne     .absent
        movzx   eax,byte [ata_ident]
        and     eax,3
        cmp     eax,1
        ja      .absent
        lea     eax,[rax*2+6]
        mov     [ata_packet_words],al
        xor     eax,eax
        test    word [ata_ident+49*2],1 shl 8
        setnz   al
        jz      .features
        test    word [ata_ident+62*2],1 shl 15
        jz      .features
        or      al,4                    ; DMA direction is device to host
.features:
        mov     [ata_packet_features],al
        call    atapi_measure
        xor     eax,eax
        jmp     .out
.absent:
        mov     eax,BLK_ENOENT
.out:
        blk_leave
        ret

atapi_measure:
        blk_enter
        mov     qword [ata_capacity],0
        mov     qword [blk_capacity],0
        mov     dword [ata_disc_session],0
        mov     byte [ata_packet_failed],1
        mov     ebx,5
.retry:
        call    atapi_test_unit
        test    eax,eax
        jz      .capacity
        call    atapi_request_sense
        sub     eax,2                   ; becoming ready or unit attention
        jz      .retry_ready
        cmp     eax,4
        jne     .absent
.retry_ready:
        dec     ebx
        jnz     .retry
        jmp     .absent
.capacity:
        lea     rcx,[atapi_capacity_cdb]
        lea     rdx,[atapi_payload]
        mov     r8d,8
        call    qword [ata_packet_exec]
        test    eax,eax
        jnz     .absent
        cmp     dword [atapi_payload+4],0x00080000
        jne     .absent
        mov     eax,[atapi_payload]
        bswap   eax
        cmp     eax,-1                  ; READ CAPACITY(16) would be required
        je      .absent
        inc     rax
        shl     rax,ATAPI_BLOCK_SHIFT-ATAPI_SUBBLOCK_SHIFT
        mov     [ata_capacity],rax
        mov     [blk_capacity],rax
        call    atapi_read_session
        test    eax,eax
        jnz     .absent
        mov     byte [ata_packet_failed],0
        xor     eax,eax
        jmp     .out
.absent:
        mov     qword [ata_capacity],0
        mov     qword [blk_capacity],0
        mov     eax,BLK_ENOENT
.out:
        blk_leave
        ret

; MMC format 1 returns the first track's LBA in the last complete
; session. Try the legacy SFF-8020i encoding only when needed.
atapi_read_session:
        blk_enter
        lea     rbx,[atapi_session_cdb]
        call    .query
        cmp     eax,BLK_ENOTSUP
        jne     .out
        lea     rbx,[atapi_legacy_session_cdb]
        call    .query
        cmp     eax,BLK_ENOTSUP
        jne     .out
        xor     eax,eax                 ; readers without TOC use session zero
.out:
        blk_leave
        ret
.query:
        sub     rsp,40
        mov     rcx,rbx
        lea     rdx,[atapi_payload]
        mov     r8d,ATAPI_SESSION_BYTES
        call    qword [ata_packet_exec]
        test    eax,eax
        jz      .decode
        call    atapi_request_sense
        cmp     eax,2                   ; medium went away after READ CAPACITY
        je      .changed
        cmp     eax,6                   ; a replacement must be measured again
        je      .changed
        jmp     .unsupported
.decode:
        cmp     word [atapi_payload],0x0a00
        jne     .unsupported           ; a truncated format 0 TOC is not format 1
        mov     al,[atapi_payload+2]
        test    al,al
        jz      .unsupported
        cmp     al,[atapi_payload+3]
        ja      .unsupported
        mov     eax,[atapi_payload+8]
        bswap   eax
        test    eax,eax
        jz      .success
        test    byte [atapi_payload+5],4 ; the last session starts with a data track
        jz      .success
        lea     rdx,[rax+16]            ; room for a volume descriptor
        shl     rdx,ATAPI_BLOCK_SHIFT-ATAPI_SUBBLOCK_SHIFT
        cmp     rdx,[ata_capacity]
        jae     .success
        mov     [ata_disc_session],eax
.success:
        xor     eax,eax
        jmp     .done
.changed:
        mov     eax,BLK_ENOTREADY
        jmp     .done
.unsupported:
        mov     eax,BLK_ENOTSUP
.done:
        add     rsp,40
        ret

atapi_test_unit:
        lea     rcx,[atapi_ready_cdb]
        xor     edx,edx
        xor     r8d,r8d
        jmp     qword [ata_packet_exec]

atapi_request_sense:
        sub     rsp,40
        lea     rcx,[atapi_sense_cdb]
        lea     rdx,[atapi_payload]
        mov     r8d,ATAPI_SENSE_BYTES
        call    qword [ata_packet_exec]
        test    eax,eax
        jnz     .out
        movzx   eax,byte [atapi_payload+2]
        and     eax,15
.out:
        add     rsp,40
        ret

; Fail cached filesystem operations after a media change or drive error.
; Unit attention retires every descriptor of the current disc.
atapi_check_medium:
        cmp     byte [ata_packet_failed],0
        jne     .unavailable
        sub     rsp,40
        call    atapi_test_unit
        add     rsp,40
        test    eax,eax
        jz      .ok
        call    atapi_media_failed
.unavailable:
        mov     eax,BLK_EIO
.ok:
        ret

atapi_media_failed:
        cmp     byte [ata_packet_failed],0
        jne     .done
        inc     qword [ata_disc_epoch]
        mov     byte [ata_packet_failed],1
.done:
        ret

; ECX zero ejects, one loads. Use PACKET even with an empty tray.
atapi_control_tray:
        blk_enter
        test    ecx,ecx
        jnz     .load
        lea     rcx,[atapi_unlock_cdb]
        call    .control
        test    eax,eax
        jnz     .out
        lea     rcx,[atapi_eject_cdb]
        jmp     .start_stop
.load:
        lea     rcx,[atapi_load_cdb]
.start_stop:
        call    .control
        test    eax,eax
        jnz     .out
        call    atapi_media_failed
        mov     qword [ata_capacity],0
        mov     qword [blk_capacity],0
        mov     dword [ata_disc_session],0
        xor     eax,eax
.out:
        blk_leave
        ret
.control:
        xor     edx,edx
        xor     r8d,r8d
        jmp     qword [ata_packet_exec]

atapi_publish:
        mov     rax,[ata_capacity]
        mov     [blk_capacity],rax
        mov     qword [blk_backend],atapi_read
        mov     qword [blk_write_backend],0
        mov     byte [blk_readonly],1
        mov     qword [blk_ready],1
        xor     eax,eax
        ret

atapi_read:
        blk_enter
        sub     rsp,16
        mov     r12,rcx
        mov     r13,rdx
        mov     r14,r8
        test    r13,r13
        jz      .fault
        test    r14,r14
        jz      .invalid
        cmp     byte [ata_packet_failed],0
        jne     .io
        mov     rax,r12
        add     rax,r14
        jc      .range
        cmp     rax,[ata_capacity]
        ja      .range
.next:
        mov     ebp,r12d
        and     ebp,ATAPI_BLOCK_RATIO-1
        mov     ebx,ATAPI_BLOCK_RATIO
        sub     ebx,ebp
        cmp     rbx,r14
        cmova   rbx,r14
        xor     eax,eax
        mov     [rsp+32],rax
        mov     [rsp+40],rax
        mov     byte [rsp+32],ATAPI_MMC_READ10
        mov     rax,r12
        shr     rax,ATAPI_BLOCK_SHIFT-ATAPI_SUBBLOCK_SHIFT
        bswap   eax
        mov     [rsp+34],eax
        mov     byte [rsp+40],1          ; CDB byte 8: one logical block
        lea     r15,[atapi_payload]
        cmp     ebx,ATAPI_BLOCK_RATIO
        cmove   r15,r13                  ; aligned full blocks skip the extra copy
        lea     rcx,[rsp+32]
        mov     rdx,r15
        mov     r8d,ATAPI_BLOCK_BYTES
        call    qword [ata_packet_exec]
        test    eax,eax
        jnz     .fail
        mov     ecx,ebx
        shl     ecx,ATAPI_SUBBLOCK_SHIFT
        cmp     r15,r13
        je      .advance
        mov     rdi,r13
        mov     rsi,r15
        shl     ebp,ATAPI_SUBBLOCK_SHIFT
        add     rsi,rbp
        push    rcx
        rep     movsb
        pop     rcx
.advance:
        add     r13,rcx
        add     r12,rbx
        sub     r14,rbx
        jnz     .next
        xor     eax,eax
        jmp     .out
.fault:
        mov     eax,BLK_EFAULT
        jmp     .out
.invalid:
        mov     eax,BLK_EINVAL
        jmp     .out
.range:
        mov     eax,BLK_EOVERFLOW
        jmp     .out
.fail:
        call    atapi_media_failed
.io:
        mov     eax,BLK_EIO
.out:
        add     rsp,16
        blk_leave
        ret

atapi_ready_cdb db ATAPI_MMC_TEST_UNIT_READY, 15 dup 0
atapi_capacity_cdb db ATAPI_MMC_READ_CAPACITY, 15 dup 0
atapi_sense_cdb db ATAPI_MMC_REQUEST_SENSE, 0, 0, 0, ATAPI_SENSE_BYTES, 11 dup 0
atapi_session_cdb db ATAPI_MMC_READ_TOC, 0, 1, 5 dup 0, ATAPI_SESSION_BYTES, 7 dup 0
atapi_legacy_session_cdb db ATAPI_MMC_READ_TOC, 7 dup 0, ATAPI_SESSION_BYTES, 0x40, 6 dup 0
atapi_unlock_cdb db ATAPI_MMC_ALLOW_REMOVAL, 15 dup 0
atapi_eject_cdb db ATAPI_MMC_START_STOP, 3 dup 0, 2, 11 dup 0
atapi_load_cdb db ATAPI_MMC_START_STOP, 3 dup 0, 3, 11 dup 0
