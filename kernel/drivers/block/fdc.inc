; Original function 16. The source is a pinned, contiguous 1,440 KiB
; firmware image, never a caller-supplied buffer. IRQ6 stays masked.
FDC_DOR = 0x3f2
FDC_MSR = 0x3f4
FDC_FIFO = 0x3f5
FDC_CCR = 0x3f7
FDC_TRACK = 18 * 512

; RCX = drive number (1 or 2). Return 0 only after complete readback.
; R12D drive, R13D cylinder, R14D head, R15 source, RBP ISA bounce buffer.
fdc_save_image:
        blk_enter
        dec     rcx
        cmp     rcx, 1
        ja      .fail
        cmp     qword [blk_ramdisk_bytes], BLK_FLOPPY_BYTES
        jne     .fail
        mov     r12d, ecx
        mov     r15, [blk_ramdisk_base]
        test    r15, r15
        jz      .fail
        mov     dx, FDC_MSR
        in      al, dx
        cmp     al, 0xff
        je      .fail
        lock bts dword [fdc_busy], 0
        jc      .fail
        mov     rbp, [fdc_buffer]
        test    rbp, rbp
        jnz     .reset
        call    pmm_alloc_isa_dma
        test    eax, eax
        jnz     .unlock_error
        mov     rbp, rdx
        mov     [fdc_buffer], rdx
.reset:
        mov     dx, FDC_DOR
        xor     eax, eax
        out     dx, al
        call    ata_wait_10ms
        jc      .stop
        mov     ecx, r12d
        mov     eax, 0x10
        shl     eax, cl
        or      eax, r12d
        or      al, 0x0c
        mov     dx, FDC_DOR
        out     dx, al
        mov     dx, FDC_CCR
        xor     eax, eax                 ; 500 kbit/s
        out     dx, al
        mov     ebx, 55
.spinup:
        call    ata_wait_10ms
        jc      .stop
        dec     ebx
        jnz     .spinup
        mov     ebx, 4
.reset_status:
        mov     al, 8
        call    fdc_send
        jc      .stop
        call    fdc_receive
        jc      .stop
        call    fdc_receive
        jc      .stop
        dec     ebx
        jnz     .reset_status
        mov     al, 3                    ; specify, DMA enabled
        call    fdc_send
        jc      .stop
        mov     al, 0xdf
        call    fdc_send
        jc      .stop
        mov     al, 2
        call    fdc_send
        jc      .stop
        xor     r13d, r13d
        mov     al, 7                    ; recalibrate
        call    fdc_seek
        jc      .stop
        mov     al, 4                    ; sense drive status
        call    fdc_send
        jc      .stop
        mov     eax, r12d
        call    fdc_send
        jc      .stop
        call    fdc_receive
        jc      .stop
        test    al, 0x40                 ; write protected
        jnz     .stop
        ; Check the final track before issuing the first write. This
        ; also clears the disk-change latch through a physical seek.
        mov     r13d, 79
        mov     al, 15
        call    fdc_seek
        jc      .stop
        mov     r14d, 1
        mov     bl, 0x46
        call    fdc_track_io
        jc      .stop
        xor     r13d, r13d
.cylinder:
        ; Seeking may clear the disk-change latch. Check it first.
        mov     dx, FDC_CCR
        in      al, dx
        test    al, 0x80
        jnz     .stop
        mov     al, 15
        call    fdc_seek
        jc      .stop
        xor     r14d, r14d
.head:
        mov     rsi, r15
        mov     rdi, rbp
        mov     ecx, FDC_TRACK / 8
        cld
        rep     movsq
        mov     bl, 0x45
        call    fdc_track_io
        jc      .stop
        ; Invalidate the buffer before reading the track back.
        mov     rdi, rbp
        xor     eax, eax
        mov     ecx, FDC_TRACK / 8
        rep     stosq
        mov     bl, 0x46
        call    fdc_track_io
        jc      .stop
        mov     rsi, r15
        mov     rdi, rbp
        mov     ecx, FDC_TRACK / 8
        repe    cmpsq
        jne     .stop
        add     r15, FDC_TRACK
        xor     r14d, 1
        jnz     .head
        inc     r13d
        cmp     r13d, 80
        jb      .cylinder
        xor     ebx, ebx
        jmp     .off
.stop:
        mov     ebx, 1
.off:
        mov     al, 6
        out     0x0a, al                 ; mask DMA channel 2, including timeout
        mov     dx, FDC_DOR
        mov     al, 0x0c
        test    ebx, ebx
        jz      .motor
        xor     eax, eax                 ; reset pending command on failure
.motor:
        out     dx, al
        mov     dword [fdc_busy], 0
        mov     eax, ebx
        jmp     .out
.unlock_error:
        mov     dword [fdc_busy], 0
.fail:
        mov     eax, 1
.out:
        blk_leave
        ret

; AL = recalibrate or seek. Wait for the selected drive to become idle,
; then consume Sense Interrupt Status and verify the reported cylinder.
fdc_seek:
        mov     bl, al
        call    fdc_send
        jc      .error
        mov     eax, r12d
        call    fdc_send
        jc      .error
        cmp     bl, 7
        je      .wait
        mov     eax, r13d
        call    fdc_send
        jc      .error
.wait:
        mov     ebx, 150
.poll:
        call    ata_wait_10ms
        jc      .error
        mov     dx, FDC_MSR
        in      al, dx
        bt      eax, r12d
        jnc     .sense
        dec     ebx
        jnz     .poll
.error:
        stc
        ret
.sense:
        mov     al, 8
        call    fdc_send
        jc      .error
        call    fdc_receive
        jc      .error
        and     al, 0xf8
        cmp     al, 0x20
        jne     .error
        call    fdc_receive
        jc      .error
        cmp     al, r13b
        jne     .error
        clc
        ret

; BL = MFM read (46h) or write (45h). Program the primary 8237 for a
; single track. The aligned 16 KiB allocation cannot cross a 64 KiB page.
fdc_track_io:
        mov     dx, FDC_CCR
        in      al, dx                   ; digital input register
        test    al, 0x80
        jnz     .error
        mov     al, 6
        out     0x0a, al
        in      al, 8                    ; consume previous terminal count
        xor     eax, eax
        out     0x0c, al
        mov     eax, ebp
        out     4, al
        shr     eax, 8
        out     4, al
        shr     eax, 8
        out     0x81, al
        mov     eax, FDC_TRACK - 1
        out     5, al
        shr     eax, 8
        out     5, al
        mov     al, 0x46
        cmp     bl, 0x46
        je      .mode
        mov     al, 0x4a
.mode:
        out     0x0b, al
        mov     al, 2
        out     0x0a, al
        mov     al, bl
        call    fdc_send
        jc      .error
        lea     eax, [r12 + r14*4]
        call    fdc_send
        jc      .error
        mov     eax, r13d
        call    fdc_send
        jc      .error
        mov     eax, r14d
        call    fdc_send
        jc      .error
        mov     al, 1
        call    fdc_send
        jc      .error
        mov     al, 2
        call    fdc_send
        jc      .error
        mov     al, 18
        call    fdc_send
        jc      .error
        mov     al, 0x1b
        call    fdc_send
        jc      .error
        mov     al, 0xff
        call    fdc_send
        jc      .error
        call    fdc_receive
        jc      .error
        and     al, 0xd8                 ; abnormal, equipment or not ready
        mov     bh, al
        call    fdc_receive
        jc      .error
        or      bh, al
        call    fdc_receive
        jc      .error
        or      bh, al
        mov     ecx, 4
.result:
        call    fdc_receive
        jc      .error
        loop    .result
        test    bh, bh
        jnz     .error
        in      al, 8
        test    al, 4
        jz      .error
        clc
        ret
.error:
        stc
        ret

; FIFO handshakes, CF = timeout. Preserve RCX and nonvolatile registers.
fdc_send:
        mov     r9b, al
        xor     r11d, r11d
        jmp     fdc_fifo_wait
fdc_receive:
        mov     r11b, 0x40
fdc_fifo_wait:
        ata_poll_begin 2, 10000000
.retry:
        mov     dx, FDC_MSR
        in      al, dx
        test    al, 0x80
        jz      .busy
        and     al, 0x40
        cmp     al, r11b
        je      .ready
.busy:
        ata_poll_continue .retry
        stc
        ret
.ready:
        mov     dx, FDC_FIFO
        test    r11b, r11b
        jnz     .read
        mov     al, r9b
        out     dx, al
        ret
.read:
        in      al, dx
        ret
