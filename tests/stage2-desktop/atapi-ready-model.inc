; Drive the actual readiness loop before returning the PACKET transport to
; the controller. Table: response, key, ASC, additional bytes, failed TURs,
; expected TURs, expected 10 ms ticks, expected failure.
atapi_ready_cases:
        db 0xf0,2,0x04,10,2, 3,40,0    ; spinning up, fixed sense + VALID
        db 0x70,2,0x3a,10,5, 2, 0,1    ; confirmed empty, no spin-up delay
        db 0x70,2,0x3a,10,2, 3, 0,0    ; stale no-medium, attention, ready
        db 0x71,6,0x28,10,1, 2, 0,0    ; attention, retry immediately
        db 0x72,2,0x04, 0,1, 2,20,0    ; descriptor-format sense
        db 0x73,2,0x3a, 0,5, 2, 0,1
        db 0x70,2,0x04,10,5, 5,80,1    ; bounded spin-up
        db 0x70,2,0x04, 4,5, 1, 0,1    ; truncated fixed sense
        db 0x70,5,0x20,10,5, 1, 0,1    ; illegal request
        db 0xff,2,0x04,10,5, 1, 0,1    ; invalid sense response
        db 0x00,2,0x04,10,5, 1, 0,1    ; failed REQUEST SENSE
        db 0x70,2,0x04,10,5, 1, 1,1    ; unavailable timer
atapi_ready_end:

atapi_ready_probe:
        blk_enter
        mov     rbp,[ata_packet_exec]
        lea     rax,[atapi_ready_packet]
        mov     [ata_packet_exec],rax
        lea     r12,[atapi_ready_cases]
.next:
        mov     dword [atapi_fixture_counts],0
        call    atapi_wait_ready
        test    eax,eax
        setnz   al
        cmp     al,[r12+7]
        jne     .fail
        mov     al,[r12+6]
        cmp     byte [atapi_fixture_counts+1],al
        jne     .fail
        mov     al,[r12+5]
        cmp     byte [atapi_fixture_counts],al
        jne     .fail
        add     al,[r12+7]
        dec     al                      ; one sense per failed TEST UNIT READY
        cmp     byte [atapi_fixture_counts+2],al
        jne     .fail
        add     r12,8
        lea     rax,[atapi_ready_end]
        cmp     r12,rax
        jb      .next
        lea     rsi,[atapi_ready_ok]
        call    com1_puts
.fail:
        mov     [ata_packet_exec],rbp
        blk_leave
        ret

atapi_ready_packet:
        cmp     byte [rcx],ATAPI_MMC_REQUEST_SENSE
        je      .sense
        cmp     byte [rcx],ATAPI_MMC_TEST_UNIT_READY
        jne     .invalid
        test    r8d,r8d
        jnz     .invalid
        inc     byte [atapi_fixture_counts]
        mov     al,[atapi_fixture_counts]
        cmp     al,[r12+4]
        jbe     .error
        xor     eax,eax
        ret
.sense:
        inc     byte [atapi_fixture_counts+2]
        cmp     r8d,18
        jne     .invalid
        cmp     byte [rcx+4],18
        jne     .invalid
        mov     al,[r12]
        test    al,al
        jz      .error
        mov     [rdx],al
        and     al,0x7e
        cmp     al,0x72
        je      .descriptor
        mov     al,[r12+1]
        mov     [rdx+2],al
        mov     al,[r12+2]
        mov     [rdx+12],al
        mov     al,[r12+3]
        mov     [rdx+7],al
        cmp     word [r12+1],0x3a02
        jne     .done
        cmp     byte [r12+4],2
        jne     .done
        cmp     byte [atapi_fixture_counts+2],2
        jne     .done
        mov     byte [rdx+2],6
        mov     byte [rdx+12],0x28
.done:
        xor     eax,eax
        ret
.descriptor:
        mov     ax,[r12+1]
        mov     [rdx+1],ax
        xor     eax,eax
        ret
.invalid:
        mov     byte [atapi_fixture_counts+2],0x80
.error:
        mov     eax,BLK_EIO
        ret

atapi_ready_tick:
        lea     rax,[atapi_ready_packet]
        cmp     [ata_packet_exec],rax
        jne     ata_wait_10ms
        inc     byte [atapi_fixture_counts+1]
        cmp     byte [r12+6],1
        je      .failed
        clc
        ret
.failed:
        stc
        ret

atapi_ready_ok db 'K64-ATAPI-READY-OK',13,10,0
