; blkdev/cd_drv.inc:check_ATAPI_device_event, with one saved transport
; per physical drive. The desktop calls with interrupts disabled, just
; like the other block pollers. Do not change the active FS geometry.
ATAPI_EVENT_PERIOD = 100                ; one second at 100 Hz
ATAPI_EVENT_BYTES = 8
ATAPI_MMC_GET_EVENT = 0x4a
ATAPI_MEDIA_CLASS = 4
ATAPI_EVENT_EJECT = 1
atapi_poll_events:
        mov     rax,[irq_tick_count]
        cmp     rax,[atapi_event_due]
        jb      .idle
        add     rax,ATAPI_EVENT_PERIOD
        mov     [atapi_event_due],rax
        cmp     dword [blk_active_medium],BLK_MEDIA_SLOTS
        jae     .idle
        blk_enter
        mov     r12d,[blk_active_medium]
        xor     ebx,ebx
.next:
        imul    eax,ebx,BLK_MEDIUM_BYTES
        cmp     qword [blk_media+rax+BLK_MEDIUM_READ],atapi_read
        jne     .skip
        mov     ecx,ebx
        call    blk_select_medium
        call    atapi_poll_media
.skip:
        inc     ebx
        cmp     ebx,BLK_MAX_MEDIA
        jb      .next
        mov     ecx,r12d
        call    blk_select_medium
        blk_leave
.idle:
        ret

; Only the physical eject request is actionable. The existing TEST
; UNIT READY / READ CAPACITY path still owns discovery of a new disc.
atapi_poll_media:
        cmp     byte [ata_event_disabled],0
        jne     .idle
        cmp     byte [ata_packet_failed],0
        jne     .idle
        sub     rsp,40
        lea     rcx,[atapi_event_cdb]
        lea     rdx,[atapi_payload]
        mov     r8d,ATAPI_EVENT_BYTES
        call    qword [ata_packet_exec]
        test    eax,eax
        jnz     .failed
        test    byte [atapi_payload+3],1 shl ATAPI_MEDIA_CLASS
        jz      .disable                ; drive has no media event class
        test    byte [atapi_payload+2],0x80
        jnz     .protect                ; NEA: no event available
        ; MMC counts bytes after the length field. QEMU IDE and AHCI
        ; report only the four descriptor bytes. Both must transfer all
        ; eight bytes: a short header is accepted only with NEA set.
        cmp     word [atapi_payload],0x0600
        je      .descriptor
        cmp     word [atapi_payload],0x0400
        jne     .disable
.descriptor:
        cmp     byte [atapi_payload+2],ATAPI_MEDIA_CLASS
        jne     .disable
        test    byte [atapi_payload+5],1
        jnz     .done                   ; door already open
        cmp     byte [atapi_payload+4],0
        je      .protect
        cmp     byte [atapi_payload+4],ATAPI_EVENT_EJECT
        jne     .done
        xor     ecx,ecx
        call    atapi_control_tray      ; allow removal, eject, retire epoch/cache
        test    eax,eax
        jz      .done
.failed:
        ; GESN is optional. Do not repeatedly send a rejected command.
        ; A check condition may have consumed a media-change notification.
        call    atapi_request_sense
        cmp     eax,ATAPI_UNIT_ATTENTION
        je      .changed
        cmp     eax,ATAPI_NOT_READY
        je      .changed
.disable:
        mov     byte [ata_event_disabled],1
        call    atapi_release_lock
.done:
        add     rsp,40
.idle:
        ret
.changed:
        call    atapi_media_failed
        jmp     .done

; Original cd_find_lfn / prevent_medium_removal. Defer until the drive
; demonstrates that it can report a physical eject request. A rejected
; PREVENT must not disable ordinary reads or be repeated on every poll.
.protect:
        cmp     byte [ata_disc_lock],ATAPI_LOCK_PENDING
        jne     .done
        lea     rcx,[atapi_lock_cdb]
        xor     edx,edx
        xor     r8d,r8d
        call    qword [ata_packet_exec]
        test    eax,eax
        jnz     .rejected
        mov     byte [ata_disc_lock],ATAPI_LOCK_HELD
        jmp     .done
.rejected:
        mov     byte [ata_disc_lock],ATAPI_LOCK_REJECTED
        call    atapi_request_sense
        cmp     eax,ATAPI_UNIT_ATTENTION
        je      .changed
        cmp     eax,ATAPI_NOT_READY
        je      .changed
        jmp     .done

; Also release after failed I/O or loss of event support. The explicit
; tray operation always issues ALLOW, even for a firmware-locked drive.
atapi_release_lock:
        cmp     byte [ata_disc_lock],ATAPI_LOCK_HELD
        mov     byte [ata_disc_lock],0
        jne     .done
        lea     rcx,[atapi_unlock_cdb]
        xor     edx,edx
        xor     r8d,r8d
        jmp     qword [ata_packet_exec]
.done:
        ret

ATAPI_LOCK_PENDING = 1
ATAPI_LOCK_HELD = 2
ATAPI_LOCK_REJECTED = 3
; Use a volatile lock (01b), avoiding the persistent bit in the legacy
; 11b request so a machine reset can always release the disc.
atapi_lock_cdb db ATAPI_MMC_ALLOW_REMOVAL,0,0,0,1,11 dup 0

; Immediate (polled) delivery, media class only. The allocation length
; is a big-endian word at bytes 7..8. Pad to the largest packet size.
atapi_event_cdb db ATAPI_MMC_GET_EVENT,1,0,0,1 shl ATAPI_MEDIA_CLASS,0,0,0,ATAPI_EVENT_BYTES,7 dup 0
