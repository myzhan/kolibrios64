; ISA Sound Blaster 16 playback. The ISA controller loops over two 8 KiB
; halves; the kernel polls DSP completion with ISA IRQ delivery masked.
SB16_HALF_BYTES = 8192
SB16_QUEUE_BYTES = 32768
SB16_TIMEOUT = 200                      ; 100 Hz ticks

sb16_init:
        app_enter
        mov     eax, [sb16_probed]
        test    eax, eax
        jnz     .cached
        lea     rbx, [sb16_bases]
.probe:
        movzx   edx, word [rbx]
        test    edx, edx
        jz      .absent
        mov     [sb16_base], dx
        add     edx, 6
        mov     al, 1
        out     dx, al
        mov     ecx, 32
.delay:
        out     0x80, al
        loop    .delay
        xor     eax, eax
        out     dx, al
        call    sb16_dsp_read
        cmp     eax, 0xaa
        jne     .next
        mov     al, 0xe1
        call    sb16_dsp_write
        test    eax, eax
        jnz     .next
        call    sb16_dsp_read
        cmp     eax, 4
        jne     .next
        call    sb16_dsp_read           ; consume the DSP minor version
        test    eax, eax
        js      .next
        mov     al, 0x81
        call    sb16_mixer_read
        shr     al, 5
        movzx   ecx, al
        cmp     ecx, 4
        ja      .next
        bt      dword [sb16_dma_choices], ecx
        jnc     .next
        bsr     ecx, ecx
        inc     ecx                     ; secondary 8237 channel selector (1..3)
        mov     [sb16_dma_channel], cl
        call    pmm_alloc_isa_dma
        test    eax, eax
        jnz     .out                    ; allow a retry when memory is released
        mov     [sb16_dma_buffer], rdx
        mov     dword [sb16_probed], 1
        jmp     .success
.next:
        add     rbx, 2
        jmp     .probe
.absent:
        mov     dword [sb16_probed], APP_ENOENT
        mov     eax, APP_ENOENT
        jmp     .out
.cached:
        js      .out
.success:
        xor     eax, eax
.out:
        app_leave
        ret

; The DSP uses offset C for commands and E/A for read-ready/data.
sb16_dsp_write:
        mov     r8b, al
        movzx   edx, word [sb16_base]
        add     edx, 0xc
        mov     r9d, 20000
.wait:
        in      al, dx
        test    al, 0x80
        jz      .send
        dec     r9d
        jnz     .wait
        mov     eax, FS_EIO
        ret
.send:
        mov     al, r8b
        out     dx, al
        xor     eax, eax
        ret

sb16_dsp_read:
        movzx   edx, word [sb16_base]
        add     edx, 0xe
        mov     ecx, 20000
.wait:
        in      al, dx
        test    al, 0x80
        jnz     .read
        loop    .wait
        mov     eax, FS_EIO
        ret
.read:
        sub     edx, 4
        in      al, dx
        movzx   eax, al
        ret

sb16_mixer_read:
        movzx   edx, word [sb16_base]
        add     edx, 4
        out     dx, al
        inc     edx
        in      al, dx
        ret

sb16_ack:
        movzx   edx, word [sb16_base]
        add     edx, 0xf
        in      al, dx
        ret

; Convert the native 48 kHz stream to 44.1 kHz, signed 16-bit stereo.
; The 147:160 phase and preceding samples are retained across writes.
; RSI is the validated input, R13D the byte count, R14D channels, R15 PID.
sb16_write:
        app_enter
        mov     r12, rsi
        call    sb16_tick
        mov     eax, [sb16_probed]
        test    eax, eax
        js      .out
        mov     rax, [sb16_owner]
        test    rax, rax
        jz      .capacity
        cmp     rax, r15
        jne     .busy
.capacity:
        cmp     dword [sb16_queued], SB16_QUEUE_BYTES - 4096
        ja      .busy
        mov     rcx, r12
        lea     rdx, [sb16_input]
        mov     r8, r13
        call    pcm_copy_from_user
        test    eax, eax
        jnz     .out
        mov     r14d,edx                ; normalized stereo bytes
        cmp     qword [sb16_owner], 0
        jne     .append
        mov     rax, [irq_tick_count]
        mov     [sb16_progress], rax
        mov     dword [sb16_phase], 13  ; the first input frame is emitted directly
.append:
        mov     [sb16_owner], r15
        lea     rsi, [sb16_input]
        lea     rdi, [sb16_queue]
        mov     ebx, [sb16_head]
        mov     r12d, [sb16_queued]
        add     ebx, r12d
        and     ebx, SB16_QUEUE_BYTES - 1
        mov     ecx,r14d
        lea     rbp, [sb16_phase]
        pcm_resample_44100 SB16_QUEUE_BYTES - 1
        mov     [sb16_queued], r12d
        mov     eax, r13d
        jmp     .out
.busy:
        mov     eax, FS_EBUSY
.out:
        app_leave
        ret

; Copy queued stereo frames to the indicated half (EDI = half index).
; Zero-fill an underfed half so DMA cannot replay its previous samples.
sb16_fill_half:
        mov     r10d, edi
        shl     edi, 13
        add     rdi, [sb16_dma_buffer]
        btr     dword [sb16_valid], r10d
        mov     r8d, SB16_HALF_BYTES
        cmp     r8d, [sb16_queued]
        cmova   r8d, [sb16_queued]
        test    r8d, r8d
        jz      .silence
        bts     dword [sb16_valid], r10d
        mov     eax, [sb16_head]
        lea     r9, [sb16_queue]
        lea     rsi, [r9 + rax]
        mov     ecx, SB16_QUEUE_BYTES
        sub     ecx, eax
        cmp     ecx, r8d
        cmova   ecx, r8d
        mov     edx, r8d
        sub     edx, ecx
        shr     ecx, 2
        rep     movsd
        mov     rsi, r9
        mov     ecx, edx
        shr     ecx, 2
        rep     movsd
        add     eax, r8d
        and     eax, SB16_QUEUE_BYTES - 1
        mov     [sb16_head], eax
        sub     [sb16_queued], r8d
.silence:
        mov     ecx, SB16_HALF_BYTES
        sub     ecx, r8d
        shr     ecx, 2
        xor     eax, eax
        rep     stosd
        mfence
        ret

; Read the high byte of the current DMA word address. The buffer is 16 KiB
; aligned, so address bit 12 of the DMA word selects its 8 KiB half.
sb16_dma_half:
        xor     eax, eax
        out     0xd8, al
        movzx   edx, byte [sb16_dma_channel]
        lea     edx, [rdx * 4 + 0xc0]
        in      al, dx
        in      al, dx
        shr     al, 4
        and     eax, 1
        ret

sb16_program_dma:
        movzx   ebx, byte [sb16_dma_channel]
        lea     eax, [rbx + 4]
        out     0xd4, al
        xor     eax, eax
        out     0xd8, al
        lea     eax, [rbx + 0x58]        ; single transfer, auto-init, read memory
        out     0xd6, al
        movzx   edx, byte [sb16_page_ports + rbx - 1]
        mov     eax, dword [sb16_dma_buffer]
        shr     eax, 16
        and     al, 0xfe
        out     dx, al
        lea     edx, [rbx * 4 + 0xc0]
        mov     eax, dword [sb16_dma_buffer]
        shr     eax, 1
        out     dx, al
        mov     al, ah
        out     dx, al
        add     edx, 2
        mov     ax, SB16_HALF_BYTES - 1  ; total 16 KiB in words, minus one
        out     dx, al
        mov     al, ah
        out     dx, al
        mov     eax, ebx
        out     0xd4, al
        ret

; Refill the consumed half when the DSP confirms a boundary. Read the
; DMA half too so a missed boundary cannot cause a write to an active half.
sb16_tick:
        app_enter
        cmp     qword [sb16_owner], 0
        je      .out
        cmp     byte [sb16_active], 0
        je      .start
        mov     al, 0x82
        call    sb16_mixer_read
        test    al, 2
        jz      .watch
        call    sb16_dma_half
        movzx   ebx, byte [sb16_half]
        cmp     eax, ebx
        jne     .boundary
        ; DMA may update just after the DSP raises completion. With no
        ; observable advance for two complete halves, restart safely.
        mov     rax, [irq_tick_count]
        sub     rax, [sb16_progress]
        cmp     rax, 10
        jb      .out
        call    sb16_stop
        jmp     .start
.boundary:
        mov     [sb16_half], al
        call    sb16_ack
        mov     edi, ebx
        call    sb16_fill_half
        cmp     dword [sb16_valid], 0
        je      .drained
.progress:
        mov     rax, [irq_tick_count]
        mov     [sb16_progress], rax
        jmp     .out
.watch:
        mov     rax, [irq_tick_count]
        sub     rax, [sb16_progress]
        cmp     rax, SB16_TIMEOUT
        jae     .fault
        jmp     .out
.start:
        cmp     dword [sb16_queued], 0
        je      .release
        cmp     dword [sb16_queued], 2 * SB16_HALF_BYTES
        jae     .prefill
        mov     rax, [irq_tick_count]
        cmp     rax, [sb16_progress]
        je      .out                    ; let back-to-back writes fill both halves
.prefill:
        xor     edi, edi
        call    sb16_fill_half
        mov     edi, 1
        call    sb16_fill_half
        call    sb16_program_dma
        lea     rsi, [sb16_commands]
        mov     ecx, sb16_commands.end - sb16_commands
.command:
        lodsb
        call    sb16_dsp_write
        test    eax, eax
        jnz     .fault
        loop    .command
        mov     byte [sb16_active], 1
        mov     byte [sb16_half], 0
        jmp     .progress
.fault:
        mov     dword [sb16_probed], FS_EIO
        mov     dword [sb16_queued], 0
.drained:
        call    sb16_stop
.release:
        mov     qword [sb16_owner], 0
        mov     dword [sb16_phase], 0
        mov     dword [sb16_previous_left], 0
        mov     dword [sb16_previous_right], 0
.out:
        app_leave
        ret

sb16_stop:
        mov     al, [sb16_dma_channel]
        or      al, 4
        out     0xd4, al
        mov     al, 0xd5                ; pause 16-bit DMA, retain mixer settings
        call    sb16_dsp_write
        call    sb16_ack
        mov     byte [sb16_active], 0
        mov     dword [sb16_valid], 0
        ret

sb16_pending:
        call    sb16_tick
        mov     eax, [sb16_probed]
        test    eax, eax
        js      .error
        mov     eax, [sb16_queued]
        add     eax, 4095
        shr     eax, 12
        popcnt  edx, [sb16_valid]
        add     eax, edx
.error:
        ret

sb16_bases dw 0x220, 0x240, 0x260, 0x280, 0x210, 0x230, 0x250, 0x270, 0
sb16_page_ports db 0x8b, 0x89, 0x8a
sb16_dma_choices dd (1 shl 1) or (1 shl 2) or (1 shl 4)
sb16_commands:
        db 0xd1, 0x41, 44100 shr 8, 44100 and 255
        db 0xb6, 0x30, (SB16_HALF_BYTES / 2 - 1) and 255, (SB16_HALF_BYTES / 2 - 1) shr 8
.end:
