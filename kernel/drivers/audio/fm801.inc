; ForteMedia FM801 with the primary AC'97 codec and native stereo PCM.
FM801_ID = 0x08011319
FM801_PCM_VOLUME = 0x00
FM801_FM_VOLUME = 0x02
FM801_I2S_VOLUME = 0x04
FM801_PLAY_CONTROL = 0x08
FM801_PLAY_COUNT = 0x0a
FM801_PLAY_BUFFER = 0x0c
FM801_CAPTURE_CONTROL = 0x14
FM801_CODEC_CONTROL = 0x22
FM801_I2S_MODE = 0x24
FM801_CODEC_COMMAND = 0x2a
FM801_CODEC_DATA = 0x2c
FM801_GENERAL_CONTROL = 0x54
FM801_IRQ_MASK = 0x56
FM801_IRQ_STATUS = 0x5a
FM801_START = 0x20
FM801_IMMEDIATE_STOP = 0x80
FM801_FORMAT = 0xca00             ; 48 kHz, signed 16-bit stereo
FM801_PLAY_IRQ = 0x0100
FM801_ALL_IRQ = 0xc300
FM801_CODEC_READ = 0x0080
FM801_CODEC_VALID = 0x0100
FM801_CODEC_BUSY = 0x0200
FM801_PERIOD = 8192
FM801_RING = 2 * FM801_PERIOD
FM801_RING_MASK = FM801_RING - 1
FM801_WRITE_BLOCK = 4096

macro fm801_in offset, accumulator
        mov     edx, [fm801_base]
        add     edx, offset
        in      accumulator, dx
end macro

macro fm801_out offset, accumulator
        mov     edx, [fm801_base]
        add     edx, offset
        out     dx, accumulator
end macro

fm801_init:
        app_enter
        mov     eax, [fm801_probed]
        test    eax, eax
        jnz     .cached
        xor     r12d, r12d
        mov     r15d, APP_ENOENT
.scan:
        mov     ecx, r12d
        call    pci_next_function
        test    eax, eax
        jz      .finish
        lea     r12d, [rdx + 1]
        cmp     eax, FM801_ID
        jne     .scan
        mov     ebx, r8d
        lea     ecx, [rbx + 0x10]
        call    pci_cfg_read
        test    al, 1
        jz      .scan
        and     eax, -4
        jz      .scan
        cmp     eax, 0xff80
        ja      .scan
        mov     [fm801_base], eax
        lea     ecx, [rbx + 4]
        call    pci_cfg_read
        movzx   r13d, ax
        mov     edx, r13d
        and     edx, -5                ; block bus mastering until DMA is configured
        or      edx, 0x401
        call    pci_cfg_write
        call    fm801_reset
        test    eax, eax
        jnz     .failure
        call    pmm_alloc_pci_dma16k
        test    eax, eax
        jnz     .no_memory
        mov     [fm801_ring], rdx
        lea     ecx, [rbx + 4]
        mov     edx, r13d
        or      edx, 0x405
        call    pci_cfg_write
        mov     r15d, 1
        jmp     .finish
.no_memory:
        mov     eax, APP_ENOMEM
.failure:
        mov     r15d, eax
        lea     ecx, [rbx + 4]
        mov     edx, r13d
        call    pci_cfg_write
        jmp     .scan
.finish:
        mov     [fm801_probed], r15d
        mov     eax, r15d
.cached:
        cmp     eax, 1
        jne     .out
        xor     eax, eax
.out:
        app_leave
        ret

fm801_reset:
        app_enter
        mov     eax, 0xc3
        fm801_out FM801_IRQ_MASK, ax
        xor     eax, eax
        fm801_out FM801_PLAY_CONTROL, ax
        fm801_out FM801_CAPTURE_CONTROL, ax
        mov     eax, FM801_ALL_IRQ
        fm801_out FM801_IRQ_STATUS, ax
        fm801_in FM801_GENERAL_CONTROL, al
        movzx   ebx, al
        or      al, 1
        fm801_out FM801_GENERAL_CONTROL, al
        mov     eax, 10
        call    pcm_io_delay
        jc      .failed
        mov     eax, ebx
        and     al, 0xfe
        fm801_out FM801_GENERAL_CONTROL, al
        mov     eax, 0x60             ; cold reset and AC-link warm reset
        fm801_out FM801_CODEC_CONTROL, ax
        mov     eax, 100
        call    pcm_io_delay
        jc      .failed
        xor     eax, eax
        fm801_out FM801_CODEC_CONTROL, ax
        xor     eax, eax
        fm801_out FM801_PCM_VOLUME, ax
        mov     eax, 0x9f1f
        fm801_out FM801_FM_VOLUME, ax
        mov     eax, 0x8808
        fm801_out FM801_I2S_VOLUME, ax
        mov     eax, 3
        fm801_out FM801_I2S_MODE, ax
        lea     rsi, [fm801_codec_read]
        lea     rdi, [fm801_codec_write]
        call    ac97_setup_playback
        jmp     .out
.failed:
        mov     eax, FS_EIO
.out:
        app_leave
        ret

; fm801.asm codec_io_r16: wait for the command port, then wait for
; fresh data. The first vendor read also covers power-on link settling.
fm801_codec_read:
        push    rbx
        sub     rsp, 32
        mov     ebx, eax
        call    fm801_codec_idle
        jc      .out
        mov     eax, ebx
        or      al, FM801_CODEC_READ
        fm801_out FM801_CODEC_COMMAND, ax
        mov     ebx, 750
.poll:
        mov     eax, 1000
        call    pcm_io_delay
        jc      .out
        fm801_in FM801_CODEC_COMMAND, ax
        and     eax, FM801_CODEC_VALID or FM801_CODEC_BUSY
        cmp     eax, FM801_CODEC_VALID
        je      .valid
        dec     ebx
        jnz     .poll
        stc
        jmp     .out
.valid:
        fm801_in FM801_CODEC_DATA, ax
        clc
.out:
        lea     rsp, [rsp + 32]
        pop     rbx
        ret

; fm801.asm codec_io_w16: latch data before issuing the register number.
fm801_codec_write:
        push    rbx
        sub     rsp, 32
        mov     ebx, eax
        call    fm801_codec_idle
        jc      .out
        mov     eax, ebx
        fm801_out FM801_CODEC_DATA, ax
        shr     eax, 16
        fm801_out FM801_CODEC_COMMAND, ax
        mov     eax, 10
        call    pcm_io_delay
        jc      .out
        call    fm801_codec_idle
.out:
        lea     rsp, [rsp + 32]
        pop     rbx
        ret

fm801_codec_idle:
        push    rbx
        sub     rsp, 32
        mov     ebx, 200
.wait:
        fm801_in FM801_CODEC_COMMAND, ax
        test    ax, FM801_CODEC_BUSY
        jz      .ready
        mov     eax, 10
        call    pcm_io_delay
        jc      .done
        dec     ebx
        jnz     .wait
        stc
        jmp     .done
.ready:
        clc
.done:
        lea     rsp, [rsp + 32]
        pop     rbx
        ret

; The 16-bit countdown reloads at each period boundary. Poll within one
; period (42.67 ms) so its cyclic difference gives an unambiguous cursor.
fm801_pending:
        cmp     qword [fm801_owner], 0
        je      .idle
        mov     r8, [irq_tick_count]
        mov     rax, r8
        xchg    rax, [fm801_last_poll]
        mov     r9, r8
        sub     r9, rax
        cmp     r9, 4
        jae     .fault
        mov     ecx, 3
.read_count:
        fm801_in FM801_PLAY_COUNT, ax
        movzx   eax, ax
        cmp     eax, FM801_PERIOD
        jb      .cursor
        loop    .read_count
        jmp     .fault
.cursor:
        xor     eax, FM801_PERIOD - 1
        and     eax, -4
        mov     r9d, [fm801_play_pos]
        mov     ecx, eax
        sub     ecx, r9d
        and     ecx, FM801_PERIOD - 1
        mov     r10d, [fm801_write_pos]
        sub     r10d, r9d
        and     r10d, FM801_RING_MASK
        sub     r10d, ecx
        jbe     fm801_stop
        test    ecx, ecx
        jz      .timeout
        mov     [fm801_last_motion], r8
        lea     r11d, [r9 + rcx]
        and     r11d, FM801_RING_MASK
        mov     [fm801_play_pos], r11d
        xor     r11d, r9d
        test    r11d, FM801_PERIOD
        jz      .clear
        mov     eax, dword [fm801_ring]
        test    r9d, FM801_PERIOD
        jnz     .rearm_second
        fm801_out FM801_PLAY_BUFFER, eax
        jmp     .ack
.rearm_second:
        add     eax, FM801_PERIOD
        fm801_out FM801_PLAY_BUFFER + 4, eax
.ack:
        mov     eax, FM801_PLAY_IRQ
        fm801_out FM801_IRQ_STATUS, ax
.clear:
        shr     ecx, 2
        mov     rdx, [fm801_ring]
.zero:
        mov     dword [rdx + r9], 0
        add     r9d, 4
        and     r9d, FM801_RING_MASK
        dec     ecx
        jnz     .zero
.count:
        lea     eax, [r10 + FM801_WRITE_BLOCK - 1]
        shr     eax, 12
        ret
.timeout:
        sub     r8, [fm801_last_motion]
        cmp     r8, 2 * EVENT_TICKS_PER_SECOND
        jb      .count
.fault:
        sub     rsp, 40
        call    fm801_stop
        add     rsp, 40
        mov     eax, FS_EIO
        ret
.idle:
        xor     eax, eax
        ret

fm801_stop:
        mov     eax, FM801_FORMAT or FM801_IMMEDIATE_STOP
        fm801_out FM801_PLAY_CONTROL, ax
        mov     eax, FM801_PLAY_IRQ
        fm801_out FM801_IRQ_STATUS, ax
        xor     eax, eax
        mov     [fm801_owner], rax
        ret

; R13D user byte count, R14D channels, R15 owner, RSI validated PCM.
fm801_write:
        app_enter
        call    fm801_pending
        test    eax, eax
        js      .out
        xor     ebx, ebx
        cmp     qword [fm801_owner], 0
        je      .copy
        cmp     [fm801_owner], r15
        jne     .busy
        mov     ebx, [fm801_write_pos]
        mov     eax, [fm801_play_pos]
        sub     eax, ebx
        sub     eax, 4
        and     eax, FM801_RING_MASK
        cmp     eax, FM801_WRITE_BLOCK
        jb      .busy
.copy:
        mov     rcx, rsi
        lea     rdx, [fm801_input]
        mov     r8, r13
        call    pcm_copy_from_user
        test    eax, eax
        jnz     .out
        mov     r14d,edx                ; normalized stereo bytes
        mov     rdi, [fm801_ring]
        cmp     qword [fm801_owner], 0
        jne     .append
        xor     eax, eax
        mov     ecx, FM801_RING / 4
        cld
        rep     stosd
        mov     rdi, [fm801_ring]
        mov     dword [fm801_play_pos], 0
.append:
        lea     rsi, [fm801_input]
        mov     ecx,r14d
.frame:
        mov     eax,[rsi]
        mov     [rdi + rbx], eax
        add     ebx, 4
        and     ebx, FM801_RING_MASK
        add     rsi,4
        sub     ecx,4
        jnz     .frame
        mov     [fm801_write_pos], ebx
        mfence
        cmp     qword [fm801_owner], 0
        jne     .done
        mov     eax, FM801_FORMAT
        fm801_out FM801_PLAY_CONTROL, ax
        mov     eax, FM801_PERIOD - 1
        fm801_out FM801_PLAY_COUNT, ax
        mov     eax, dword [fm801_ring]
        fm801_out FM801_PLAY_BUFFER, eax
        add     eax, FM801_PERIOD
        fm801_out FM801_PLAY_BUFFER + 4, eax
        mov     rax, [irq_tick_count]
        mov     [fm801_last_poll], rax
        mov     [fm801_last_motion], rax
        mov     [fm801_owner], r15
        mov     eax, FM801_FORMAT or FM801_START or FM801_IMMEDIATE_STOP
        fm801_out FM801_PLAY_CONTROL, ax
.done:
        mov     eax, r13d
        jmp     .out
.busy:
        mov     eax, FS_EBUSY
.out:
        app_leave
        ret
