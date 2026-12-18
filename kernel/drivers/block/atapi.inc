; SCSI/MMC over the ATA PACKET transports. Expose the optical drive's
; 512..4096-byte data blocks through the kernel's 512-byte block ABI.
ATAPI_BLOCK_BYTES = 2048                ; ISO 9660 logical sector
ATAPI_MAX_BLOCK = 4096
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
ATAPI_NOT_READY = 2
ATAPI_UNIT_ATTENTION = 6
ATAPI_NO_MEDIUM = 0x3a
ATAPI_READY_RETRIES = 5
ATAPI_READ_ATTEMPTS = 10
; Match blkdev/ahci.inc ATAPI_MAX_XFER. Stay within the 16-bit
; packet transfer limit, including non-DMA PACKET on an AHCI controller.
ATAPI_SATA_MAX_XFER = (AHCI_PRDT_LIMIT-1)*4096
ATAPI_READ_BYTES = AHCI_DMA_BYTES-AHCI_DMA_BUFFER
assert ATAPI_READ_BYTES >= ATAPI_MAX_BLOCK
assert ATAPI_SATA_MAX_XFER < 65536
ATAPI_SESSION_BYTES = 12

; RCX = transport packet routine. Decode IDENTIFY PACKET, then measure
; the inserted disc. Empty drives do not consume a filesystem slot.
atapi_setup:
        blk_enter
        mov     [ata_packet_exec],rcx
        mov     byte [ata_read_single],0
        mov     byte [ata_event_disabled],0
        mov     byte [ata_disc_lock],0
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
        call    atapi_release_lock
        mov     qword [ata_cached_block],-1
        mov     qword [ata_capacity],0
        mov     qword [blk_capacity],0
        mov     dword [ata_disc_session],0
        mov     byte [ata_packet_failed],1
        call    atapi_wait_ready
        test    eax,eax
        jnz     .absent
        lea     rcx,[atapi_capacity_cdb]
        lea     rdx,[atapi_payload]
        mov     r8d,8
        call    qword [ata_packet_exec]
        test    eax,eax
        jnz     .absent
        call    atapi_decode_capacity
        test    rax,rax
        jz      .absent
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

; Like ahci_atapi_read_capacity in blkdev/ahci.inc, handle power-of-two
; logical blocks from 512 to 4096 bytes. Fail closed on malformed geometry
; since an incorrect packet length would also break PIO data phases.
; Return the sector count in 512-byte units, or zero on failure.
atapi_decode_capacity:
        mov     edx,[atapi_payload+4]
        bswap   edx
        cmp     edx,BLK_SECTOR_SIZE
        jb      .invalid
        cmp     edx,ATAPI_MAX_BLOCK
        ja      .invalid
        lea     eax,[rdx-1]
        test    eax,edx
        jnz     .invalid
        mov     eax,[atapi_payload]
        bswap   eax
        cmp     eax,-1                  ; READ CAPACITY(16) would be required
        je      .invalid
        shr     edx,ATAPI_SUBBLOCK_SHIFT
        bsf     ecx,edx
        mov     [ata_block_shift],cl
        mov     [ata_block_ratio],dl
        inc     rax
        shl     rax,cl
        ret
.invalid:
        xor     eax,eax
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
        ; TOC LBA is in device blocks. The ISO reader expects 2 KiB units.
        mov     cl,[ata_block_shift]
        shl     rax,cl
        test    al,ATAPI_BLOCK_RATIO-1
        jnz     .success
        shr     rax,ATAPI_BLOCK_SHIFT-ATAPI_SUBBLOCK_SHIFT
        mov     edx,eax
        cmp     rax,rdx
        jne     .success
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

; Port of ahci_atapi_wait_ready in trunk/blkdev/ahci.inc, shared by
; both PACKET transports. Only a fresh media probe may retry attention.
atapi_wait_ready:
        blk_enter
        mov     ebx,ATAPI_READY_RETRIES
.retry:
        call    atapi_test_unit
        test    eax,eax
        jz      .out
        call    atapi_request_sense
        dec     ebx
        jz      .absent
        cmp     eax,ATAPI_UNIT_ATTENTION
        je      .retry
        cmp     eax,ATAPI_NOT_READY
        jne     .absent
        cmp     dl,ATAPI_NO_MEDIUM
        jne     .starting
        ; A just-closed AHCI tray can report the previous empty state once
        ; ahead of the media-change attention. Confirm once without delay.
        cmp     ebx,ATAPI_READY_RETRIES-1
        je      .retry
        jmp     .absent
.starting:
        mov     edi,20                 ; let the spindle start for 200 ms
.spinup:
        call    ata_wait_10ms
        jc      .absent
        dec     edi
        jnz     .spinup
        jmp     .retry
.absent:
        mov     eax,BLK_ENOENT
.out:
        blk_leave
        ret

atapi_test_unit:
        lea     rcx,[atapi_ready_cdb]
        xor     edx,edx
        xor     r8d,r8d
        jmp     qword [ata_packet_exec]

; REQUEST SENSE specifies an allocation length, not a fixed transfer.
; In particular a descriptor response without descriptors is just 8 bytes.
; GET EVENT may return a header alone if no event is available.
; RCX CDB, RDX private input, R8D actual, R9D requested. All other
; commands retain the exact-length contract, including READ(10).
atapi_short_packet:
        cmp     byte [rcx],ATAPI_MMC_GET_EVENT
        jne     .sense
        cmp     r9d,ATAPI_EVENT_BYTES
        jne     .invalid
        cmp     r8d,4
        jne     .invalid
        cmp     word [rdx],0x0200
        jne     .invalid
        test    byte [rdx+2],0x80
        jnz     .pad
        jmp     .invalid
.sense:
        cmp     byte [rcx],ATAPI_MMC_REQUEST_SENSE
        jne     .invalid
        cmp     r9d,ATAPI_SENSE_BYTES
        jne     .invalid
        cmp     byte [rcx+4],ATAPI_SENSE_BYTES
        jne     .invalid
        cmp     r8d,8
        jb      .invalid
        cmp     r8d,r9d
        jae     .invalid
        movzx   eax,byte [rdx+7]        ; additional sense length
        add     eax,8
        cmp     eax,r8d
        ja      .invalid
        mov     cl,[rdx]
        and     cl,0x7e
        cmp     cl,0x72
        je      .pad
        cmp     cl,0x70
        jne     .invalid
        cmp     eax,14                  ; ASC and ASCQ must both be present
        jb      .invalid
.pad:
        ; Never copy stale DMA bytes to the caller after a short reply.
        mov     byte [rdx+r8],0
        inc     r8d
        cmp     r8d,r9d
        jb      .pad
        xor     eax,eax
        ret
.invalid:
        mov     eax,BLK_EIO
        ret

; EAX sense key or negative error, DL additional sense code, DH qualifier.
; Fixed (70h/71h) and descriptor (72h/73h) responses use different offsets.
atapi_request_sense:
        sub     rsp,40
        lea     rcx,[atapi_sense_cdb]
        lea     rdx,[atapi_payload]
        mov     r8d,ATAPI_SENSE_BYTES
        call    qword [ata_packet_exec]
        test    eax,eax
        jnz     .out
        mov     al,[atapi_payload]
        and     al,0x7e                ; ignore VALID and current/deferred
        cmp     al,0x72
        je      .descriptor
        cmp     al,0x70
        jne     .invalid
        cmp     byte [atapi_payload+7],6
        jb      .invalid               ; ASC/ASCQ are outside the valid bytes
        movzx   edx,word [atapi_payload+12]
        movzx   eax,byte [atapi_payload+2]
        jmp     .key
.descriptor:
        movzx   edx,word [atapi_payload+2]
        movzx   eax,byte [atapi_payload+1]
.key:
        and     eax,15
        jmp     .out
.invalid:
        mov     eax,BLK_EIO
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
        test    eax,eax
        jz      .ok
        call    atapi_media_failed
        add     rsp,40
.unavailable:
        mov     eax,BLK_EIO
        ret
.ok:
        add     rsp,40
        ret

atapi_media_failed:
        mov     qword [ata_cached_block],-1
        cmp     byte [ata_packet_failed],0
        jne     .done
        inc     qword [ata_disc_epoch]
        mov     byte [ata_packet_failed],1
        jmp     atapi_release_lock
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
        mov     byte [ata_disc_lock],0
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

; ReadCDWRetr_1 from trunk/blkdev/cd_drv.inc, with the AHCI driver's
; REQUEST SENSE check before repeating any read. Never cross a disc change.
; RCX = READ(10) CDB, RDX = data, R8D = length. Only a rejected batch
; returns BLK_ENOTSUP, asking the caller to rebuild it as single blocks.
atapi_read_packet:
        blk_enter
        mov     r12,rcx
        mov     r13,rdx
        mov     r14d,r8d
        mov     ebx,ATAPI_READ_ATTEMPTS
.retry:
        mov     rcx,r12
        mov     rdx,r13
        mov     r8d,r14d
        call    qword [ata_packet_exec]
        test    eax,eax
        jz      .out
        cmp     eax,BLK_EIO
        jne     .fail
        call    atapi_request_sense
        cmp     eax,5                   ; illegal request
        je      .illegal
        cmp     eax,3                   ; medium error
        je      .recover
        cmp     eax,4                   ; hardware error
        je      .recover
        cmp     eax,11                  ; aborted command
        jne     .fail
.recover:
        dec     ebx
        jnz     .retry
        jmp     .fail
.illegal:
        cmp     dx,0x24                 ; invalid field in CDB
        jne     .fail
        movzx   eax,byte [ata_block_ratio]
        shl     eax,ATAPI_SUBBLOCK_SHIFT
        cmp     r14d,eax
        jbe     .fail
        mov     eax,BLK_ENOTSUP
        jmp     .out
.fail:
        mov     eax,BLK_EIO
.out:
        blk_leave
        ret

atapi_read:
        blk_enter
        sub     rsp,32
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
        cmp     dword [blk_active_medium],BLK_MAX_MEDIA
        jae     .io
        mov     dword [rsp+56],ATAPI_READ_BYTES/BLK_SECTOR_SIZE
        cmp     qword [ata_packet_exec],atapi_sata_packet
        jne     .next
        cmp     byte [ata_read_single],0
        jne     .next
        cmp     r14,ATAPI_READ_BYTES/BLK_SECTOR_SIZE
        jbe     .next
        ; Acquire pages before encoding the CDB. On allocation failure
        ; the reported batch size still includes the fixed bounce page.
        call    ahci_medium
        mov     rbp,rax
        mov     [rsp+64],r14
        mov     eax,ATAPI_SATA_MAX_XFER/BLK_SECTOR_SIZE
        cmp     r14,rax
        cmova   r14,rax
        call    ahci_reserve_batch
        mov     [rsp+56],eax
        mov     r14,[rsp+64]
.next:
        mov     rax,r12
        mov     cl,[ata_block_shift]
        shr     rax,cl
        mov     [rsp+48],rax            ; optical block LBA
        movzx   edx,byte [ata_block_ratio]
        lea     ebp,[rdx-1]
        and     ebp,r12d
        jnz     .partial
        cmp     r14,rdx
        jb      .partial
        ; Limit the batch in sector units before converting it to CDB
        ; blocks. Direct reads never exceed the transport DMA buffer.
        mov     eax,[rsp+56]
        cmp     r14,rax
        cmovb   eax,r14d
        shr     eax,cl
        cmp     byte [ata_read_single],0
        je      .limit
        mov     eax,1
.limit:
        mov     ecx,eax
        mov     ebx,edx
        imul    ebx,ecx
        mov     r15,r13
        jmp     .read
.partial:
        ; Cache one complete device block for subsequent 512-byte slices.
        mov     ebx,edx
        sub     ebx,ebp
        cmp     rbx,r14
        cmova   rbx,r14
        mov     edx,[blk_active_medium]
        imul    edx,edx,ATAPI_MAX_BLOCK
        lea     r15,[atapi_cached_data+rdx]
        cmp     rax,[ata_cached_block]
        je      .slice
        mov     qword [ata_cached_block],-1
        mov     ecx,1
.read:
        xor     eax,eax
        mov     [rsp+32],rax
        mov     [rsp+40],rax
        mov     byte [rsp+32],ATAPI_MMC_READ10
        mov     eax,[rsp+48]
        bswap   eax
        mov     [rsp+34],eax
        movzx   r8d,byte [ata_block_ratio]
        imul    r8d,ecx
        shl     r8d,ATAPI_SUBBLOCK_SHIFT
        xchg    cl,ch
        mov     [rsp+39],cx
        lea     rcx,[rsp+32]
        mov     rdx,r15
        call    atapi_read_packet
        cmp     eax,BLK_ENOTSUP
        jne     .result
        mov     byte [ata_read_single],1
        jmp     .next                   ; same LBA and destination
.result:
        test    eax,eax
        jnz     .fail
        mov     ecx,ebx
        shl     ecx,ATAPI_SUBBLOCK_SHIFT
        cmp     r15,r13
        je      .advance
        mov     rax,[rsp+48]
        mov     [ata_cached_block],rax
.slice:
        mov     rdi,r13
        mov     rsi,r15
        shl     ebp,ATAPI_SUBBLOCK_SHIFT
        add     rsi,rbp
        mov     ecx,ebx
        shl     ecx,ATAPI_SUBBLOCK_SHIFT
        mov     eax,ecx
        rep     movsb
        mov     ecx,eax
.advance:
        add     r13,rcx
        add     r12,rbx
        sub     r14,rbx
        jnz     .next
        ; Queue protection only for a disc actually used for data.
        cmp     byte [ata_disc_lock],0
        jne     .success
        mov     byte [ata_disc_lock],ATAPI_LOCK_PENDING
.success:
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
        add     rsp,32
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

include 'atapi-events.inc'
include 'atapi-audio.inc'
