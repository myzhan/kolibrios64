; Substitute only the completion bytes of a real QEMU REQUEST SENSE.
; The transports still build the CDB, issue it, and count real DMA/DRQ
; bytes first. Poison everything beyond the synthetic transfer.
atapi_fixture_reply:
        mov     qword [rdx],0
        mov     qword [rdx+8],-1
        mov     word [rdx+16],-1
        mov     dword [rdx],0x01040272    ; descriptor: NOT READY, becoming ready
        mov     eax,8
        cmp     byte [atapi_fixture_short],1
        je      .out
        cmp     byte [atapi_fixture_short],2
        je      .fixed
        cmp     byte [atapi_fixture_short],3
        je      .truncated
        mov     byte [rdx+7],2            ; claims an absent descriptor
        ret
.truncated:
        mov     eax,6
        ret
.fixed:
        mov     dword [rdx],0x000600f0    ; fixed + VALID: unit attention
        mov     byte [rdx+7],6
        mov     word [rdx+12],0x28
        mov     eax,14
.out:
        ret

atapi_short_probe:
        blk_enter
        mov     byte [atapi_fixture_short],1
        call    atapi_request_sense
        cmp     eax,2
        jne     .fail
        cmp     dx,0x104
        jne     .fail
        cmp     qword [atapi_payload+8],0
        jne     .fail
        cmp     word [atapi_payload+16],0
        jne     .fail
        mov     byte [atapi_fixture_short],2
        call    atapi_request_sense
        cmp     eax,6
        jne     .fail
        cmp     dx,0x28
        jne     .fail
        cmp     dword [atapi_payload+14],0
        jne     .fail
        mov     byte [atapi_fixture_short],3
        call    atapi_request_sense
        cmp     eax,BLK_EIO
        jne     .fail
        mov     byte [atapi_fixture_short],4
        call    atapi_request_sense
        cmp     eax,BLK_EIO
        jne     .fail
        ; A short sector must still fail even when the bytes resemble
        ; a valid descriptor response. Do not zero-pad user data.
        lea     rcx,[atapi_fixture_short_read]
        lea     rdx,[atapi_payload]
        mov     dword [rdx],0x01040272
        mov     dword [rdx+4],0
        mov     byte [rdx+8],0x55
        mov     r8d,8
        mov     r9d,ATAPI_BLOCK_BYTES
        call    atapi_short_packet
        cmp     eax,BLK_EIO
        jne     .fail
        cmp     byte [atapi_payload+8],0x55
        jne     .fail
        xor     eax,eax
        jmp     .out
.fail:
        mov     eax,BLK_EIO
.out:
        mov     byte [atapi_fixture_short],0
        blk_leave
        ret
atapi_fixture_short_read db ATAPI_MMC_READ10,15 dup 0
