; PCI IDE transport. RCX = 16-byte CDB, RDX = kernel buffer,
; R8D = expected data-in byte count (even, under 64 KiB).
atapi_pio_packet:
        blk_enter
        mov     r12,rcx
        mov     rdi,rdx
        mov     r14,rdx                ; start of data across all DRQ phases
        mov     r13d,r8d
        mov     dx,[ata_io]
        add     dx,6
        mov     al,[ata_drive]
        or      al,0xa0
        out     dx,al
        call    ata_delay
        ; An earlier command can leave ERR set until REQUEST SENSE.
        call    .phase
        test    eax,eax
        jnz     .out
        test    bl,8
        jnz     .error
        mov     dx,[ata_io]
        inc     dx
        xor     eax,eax
        out     dx,al                    ; feature = PIO
        inc     dx
        out     dx,al                    ; no overlap or tag
        inc     dx
        out     dx,al
        inc     dx
        mov     eax,r13d
        out     dx,al                    ; phase byte limit, low then high
        inc     dx
        mov     al,ah
        out     dx,al
        add     dx,2
        mov     al,ATAPI_PACKET
        out     dx,al
        call    ata_delay
        mov     ah,8
        call    ata_wait
        test    eax,eax
        jnz     .out
        mov     dx,[ata_io]
        add     dx,2
        in      al,dx
        and     al,3                    ; C/D = 1, I/O = 0: send CDB
        cmp     al,1
        jne     .error
        mov     dx,[ata_io]
        mov     rsi,r12
        movzx   ecx,byte [ata_packet_words]
        rep     outsw
.next:
        call    ata_delay
        call    .phase
        test    eax,eax
        jnz     .out
        test    bl,0x21
        jnz     .error
        mov     dx,[ata_io]
        add     dx,2
        in      al,dx
        and     al,3
        test    bl,8
        jz      .complete
        cmp     al,2                    ; C/D = 0, I/O = 1: receive data
        jne     .error
        add     dx,2
        in      al,dx
        mov     bl,al
        inc     dx
        in      al,dx
        mov     bh,al
        movzx   ecx,bx
        test    ecx,ecx
        jz      .error
        cmp     ecx,r13d
        ja      .error
        test    cl,1
        jnz     .error
        sub     r13d,ecx
        shr     ecx,1
        mov     dx,[ata_io]
        rep     insw
        jmp     .next
.complete:
        cmp     al,3
        jne     .error
        test    r13d,r13d
        jz      .full
        mov     rcx,r12
        mov     rdx,r14
        mov     r8,rdi
        sub     r8,r14
        lea     r9d,[r8+r13]
        call    atapi_short_packet
        jmp     .out
.full:
        xor     eax,eax
        jmp     .out
.error:
        mov     eax,BLK_EIO
.out:
        blk_leave
        ret
.phase:
        ata_poll_begin 10, 200000
.poll:
        mov     dx,[ata_control]
        in      al,dx
        cmp     al,0xff
        je      .failed
        test    al,0x80
        jz      .phase_ready
        ata_poll_continue .poll
.failed:
        mov     eax,BLK_EIO
        ret
.phase_ready:
        mov     bl,al
        xor     eax,eax
        ret
