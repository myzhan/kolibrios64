; GESN descriptor, sense key (nonzero forces a check condition),
; expected packet count, disabled flag and retired epoch count.
atapi_event_cases:
        db 0,2,0x80,16,0,0,0,0, 0,1,0,0  ; header only, NEA
        db 0,6,4,16,0,2,0,0,    0,1,0,0  ; unchanged
        db 0,6,4,16,1,1,0,0,    0,1,0,0  ; tray already open
        db 0,6,4,16,2,2,0,0,    0,1,0,0  ; insertion is not an eject
        db 0,4,4,16,0,2,0,0,    0,1,0,0  ; QEMU counts only descriptor bytes
        db 0,2,4,16,1,2,0,0,    0,1,1,0  ; incomplete descriptor
        db 0,6,3,16,1,2,0,0,    0,1,1,0  ; wrong class
        db 0,6,4,8,1,2,0,0,     0,1,1,0  ; no media event support
        db 0,6,4,16,1,2,0,0,    5,2,1,0  ; illegal request
        db 0,6,4,16,1,2,0,0,    6,2,0,1  ; unit attention
        db 0,6,4,16,1,2,0,0,    0,3,0,1  ; unlock then eject
atapi_event_cases_end:

atapi_event_probe:
        blk_enter
        sub     rsp,16
        mov     rbx,[ata_packet_exec]
        mov     rbp,[ata_disc_epoch]
        mov     r13,[ata_capacity]
        mov     r14,[blk_capacity]
        mov     r15d,[ata_disc_session]
        mov     al,[ata_event_disabled]
        mov     [rsp+32],al
        mov     al,[ata_disc_lock]
        mov     [rsp+33],al
        mov     byte [ata_disc_lock],0
        lea     rax,[atapi_event_packet]
        mov     [ata_packet_exec],rax
        lea     r12,[atapi_event_cases]
.next:
        mov     byte [ata_packet_failed],0
        mov     byte [ata_event_disabled],0
        mov     byte [atapi_fixture_counts],0
        mov     [ata_disc_epoch],rbp
        mov     qword [ata_cached_block],16
        call    atapi_poll_media
        cmp     byte [r12+10],0
        je      .check
        call    atapi_poll_media          ; disabled feature must stay silent
.check:
        mov     al,[atapi_fixture_counts]
        cmp     al,[r12+9]
        jne     .fail
        mov     al,[ata_event_disabled]
        cmp     al,[r12+10]
        jne     .fail
        movzx   eax,byte [r12+11]
        cmp     al,[ata_packet_failed]
        jne     .fail
        add     rax,rbp
        cmp     rax,[ata_disc_epoch]
        jne     .fail
        cmp     byte [r12+11],0
        je      .advance
        cmp     qword [ata_cached_block],-1
        jne     .fail
.advance:
        add     r12,12
        lea     rax,[atapi_event_cases_end]
        cmp     r12,rax
        jb      .next
        mov     rax,[ata_capacity]
        or      rax,[blk_capacity]
        jnz     .fail
        cmp     dword [ata_disc_session],0
        jnz     .fail
        mov     byte [ata_packet_failed],0
        lea     rax,[atapi_lock_packet]
        mov     [ata_packet_exec],rax
        mov     byte [ata_disc_lock],ATAPI_LOCK_PENDING
        mov     dword [atapi_fixture_counts],0
        call    atapi_poll_media
        call    atapi_poll_media
        cmp     byte [ata_disc_lock],ATAPI_LOCK_REJECTED
        jne     .fail
        cmp     dword [atapi_fixture_counts],0x00010102 ; two events, one lock + sense
        jne     .fail
        mov     byte [ata_disc_lock],ATAPI_LOCK_PENDING
        call    atapi_poll_media
        call    atapi_poll_media
        cmp     byte [ata_disc_lock],ATAPI_LOCK_HELD
        jne     .fail
        cmp     dword [atapi_fixture_counts],0x00010204
        jne     .fail
        call    atapi_media_failed
        cmp     byte [ata_disc_lock],0
        jne     .fail
        cmp     dword [atapi_fixture_counts],0x01010204
        jne     .fail
        xor     eax,eax
        jmp     .restore
.fail:
        mov     eax,BLK_EIO
.restore:
        mov     [ata_packet_exec],rbx
        mov     [ata_disc_epoch],rbp
        mov     [ata_capacity],r13
        mov     [blk_capacity],r14
        mov     [ata_disc_session],r15d
        mov     byte [ata_packet_failed],0
        mov     dl,[rsp+33]
        mov     [ata_disc_lock],dl
        mov     dl,[rsp+32]
        mov     [ata_event_disabled],dl
        mov     qword [ata_cached_block],-1
        add     rsp,16
        blk_leave
        ret

atapi_event_packet:
        inc     byte [atapi_fixture_counts]
        cmp     byte [atapi_fixture_counts],1
        jne     .other
        cmp     dword [rcx],0x014a
        jne     .bad
        cmp     dword [rcx+4],16
        jne     .bad
        cmp     qword [rcx+8],8
        jne     .bad
        cmp     r8d,8
        jne     .bad
        cmp     byte [r12+8],0
        jne     .error
        mov     rax,[r12]
        mov     [rdx],rax
        test    byte [rdx+2],0x80
        jz      .ok
        mov     r9d,8
        mov     r8d,4
        jmp     atapi_short_packet
.other:
        cmp     byte [r12+8],0
        jne     .sense
        test    r8d,r8d
        jnz     .bad
        test    rdx,rdx
        jnz     .bad
        cmp     byte [atapi_fixture_counts],2
        jne     .eject
        cmp     qword [rcx],0x1e        ; PREVENT ALLOW MEDIUM REMOVAL
        jne     .bad
        jmp     .ok
.eject:
        mov     rax,0x020000001b        ; START STOP UNIT, LoEj=1, Start=0
        cmp     [rcx],rax
        jne     .bad
        jmp     .ok
.sense:
        cmp     byte [rcx],ATAPI_MMC_REQUEST_SENSE
        jne     .bad
        mov     dword [rdx],0x72
        mov     al,[r12+8]
        mov     [rdx+1],al
.ok:
        xor     eax,eax
        ret
.bad:
        mov     byte [atapi_fixture_counts],0x80
.error:
        mov     eax,BLK_EIO
        ret

atapi_fixture_event_pio db 'K64-ATAPI-EVENT-PIO',13,10,0
atapi_fixture_event_sata db 'K64-ATAPI-EVENT-SATA',13,10,0
atapi_fixture_restore_ok db 'K64-ATAPI-RESTORE-OK',13,10,0
atapi_fixture_restore_error db 'K64-ATAPI-RESTORE-FAIL',13,10,0


atapi_lock_packet:
        cmp     byte [rcx],0x4a
        jne     .control
        inc     byte [atapi_fixture_counts]
        mov     dword [rdx],0x10800200
        jmp     .ok
.control:
        cmp     byte [rcx],3
        jne     .prevent
        inc     byte [atapi_fixture_counts+2]
        mov     dword [rdx],0x0572
        jmp     .ok
.prevent:
        or      rdx,r8
        jnz     .bad
        cmp     qword [rcx+8],0
        jne     .bad
        cmp     qword [rcx],0x1e
        je      .release
        mov     rax,0x010000001e
        cmp     [rcx],rax
        jne     .bad
        inc     byte [atapi_fixture_counts+1]
        cmp     byte [atapi_fixture_counts+1],1
        je      .error
        jmp     .ok
.release:
        inc     byte [atapi_fixture_counts+3]
.ok:
        xor     eax,eax
        ret
.bad:
        mov     dword [atapi_fixture_counts],-1
.error:
        mov     eax,BLK_EIO
        ret
