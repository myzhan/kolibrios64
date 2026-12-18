; Test-only model of the FM801 AC-link, period counter and DMA reads.
fm801_model_reset:
        sub     rsp, 40
        ; Missing primary codec. BUSY drops without returning valid data.
        call    fm801_reset
        cmp     eax, FS_EIO
        jne     .failed
        ; Standard VRA codec with DRA and another feature initially enabled.
        mov     word [fm801_model_codec + 0x04], 0x9a1a
        mov     word [fm801_model_codec + 0x7c], 0x4144
        mov     word [fm801_model_codec + 0x7e], 0x5361
        mov     word [fm801_model_codec + 0x28], 1
        mov     word [fm801_model_codec + 0x2a], 0x402
        call    fm801_reset
        test    eax, eax
        jnz     .failed
        cmp     word [fm801_model_codec + 0x2a], 0x401
        jne     .failed
        cmp     word [fm801_model_codec + 0x2c], 48000
        jne     .failed
        cmp     word [fm801_model_codec + 0x04], 0x9a1a
        jne     .failed
        ; A floating capability register is not an independent headphone amp.
        mov     word [fm801_model_codec], 0xffff
        call    fm801_reset
        test    eax, eax
        jnz     .failed
        cmp     word [fm801_model_codec + 0x04], 0x9a1a
        jne     .failed
        mov     word [fm801_model_codec], 0x0010
        ; AD1819A must preserve serial configuration and use its own SR0.
        mov     word [fm801_model_codec + 0x7e], 0x5303
        mov     word [fm801_model_codec + 0x74], 0x42
        mov     word [fm801_model_codec + 0x2c], 0
        mov     word [fm801_model_codec + 0x02], 0xffff
        mov     word [fm801_model_codec + 0x26], 0xffff
        call    fm801_reset
        test    eax,eax
        jnz     .failed
        cmp     word [fm801_model_regs + FM801_CODEC_COMMAND], 0x18
        jne     .failed
        cmp     word [fm801_model_codec + 0x04], 0
        jne     .failed
        cmp     word [fm801_model_codec + 0x02], 0
        jne     .failed
        add     rsp, 40
        ret
.failed:
        add     rsp, 40
        jmp     fm801_model_fail

fm801_model_command:
        cmp     word [fm801_model_regs + FM801_CODEC_CONTROL], 0
        jne     fm801_model_fail
        cmp     byte [fm801_model_pending], 0
        jne     fm801_model_fail
        mov     ecx, eax
        and     ecx, 0x7e
        test    ax, FM801_CODEC_READ
        jnz     .read
        mov     dx, [fm801_model_regs + FM801_CODEC_DATA]
        mov     [fm801_model_codec + rcx], dx
        ret
.read:
        cmp     word [fm801_model_codec + 0x7c], 0
        je      fm801_model_done
        mov     byte [fm801_model_pending], 3
        or      word [fm801_model_regs + FM801_CODEC_COMMAND], FM801_CODEC_BUSY
        ret

fm801_model_poll:
        cmp     byte [fm801_model_pending], 0
        je      fm801_model_done
        dec     byte [fm801_model_pending]
        jz      .valid
        cmp     byte [fm801_model_pending], 1
        jne     fm801_model_done
        and     word [fm801_model_regs + FM801_CODEC_COMMAND], not FM801_CODEC_BUSY
        ret
.valid:
        movzx   ecx, word [fm801_model_regs + FM801_CODEC_COMMAND]
        and     ecx, 0x7e
        mov     dx, [fm801_model_codec + rcx]
        mov     [fm801_model_regs + FM801_CODEC_DATA], dx
        mov     word [fm801_model_regs + FM801_CODEC_COMMAND], FM801_CODEC_VALID
        ret

fm801_model_start:
        mov     rdx, [fm801_ring]
        cmp     dword [fm801_model_regs + FM801_PLAY_BUFFER], edx
        jne     fm801_model_fail
        lea     eax, [rdx + FM801_PERIOD]
        cmp     dword [fm801_model_regs + FM801_PLAY_BUFFER + 4], eax
        jne     fm801_model_fail
        cmp     word [fm801_model_regs + FM801_PLAY_COUNT], FM801_PERIOD - 1
        jne     fm801_model_fail
        cmp     word [fm801_model_regs + FM801_IRQ_MASK], 0xc3
        jne     fm801_model_fail
        cmp     word [fm801_model_regs + FM801_CODEC_COMMAND], 0x02
        jne     fm801_model_fail
        cmp     word [fm801_model_codec + 0x74], 0x4a
        jne     fm801_model_fail
        cmp     word [fm801_model_codec + 0x78], 48000
        jne     fm801_model_fail
        cmp     word [fm801_model_codec + 0x2c], 0
        jne     fm801_model_fail
        cmp     word [fm801_model_codec + 0x26], 0
        jne     fm801_model_fail
        cmp     word [fm801_model_codec + 0x04], 0x0102
        jne     fm801_model_fail
        cmp     word [fm801_model_codec + 0x02], 0x0102
        jne     fm801_model_fail
        cmp     word [fm801_model_codec + 0x18], 0x0808
        jne     fm801_model_fail
        cmp     word [fm801_model_regs + FM801_PCM_VOLUME], 0
        jne     fm801_model_fail
        mov     dword [fm801_model_cursor], 0
        cmp     dword [rdx], 0x11223344
        jne     fm801_model_done
        mov     byte [fm801_model_fault], 1
        mov     word [fm801_model_regs + FM801_PLAY_COUNT], 0xffff
        ret

fm801_model_tick:
        cmp     byte [fm801_model_failed], 0
        jne     fm801_model_done
        cmp     byte [pcm_backend], PCM_FM801
        jne     fm801_model_done
        mov     rax, [irq_tick_count]
        xchg    rax, [fm801_model_last_tick]
        cmp     rax, [fm801_model_last_tick]
        je      fm801_model_done
        cmp     word [fm801_model_regs + FM801_PLAY_CONTROL], FM801_FORMAT or FM801_START or FM801_IMMEDIATE_STOP
        jne     .idle
        cmp     word [fm801_model_regs + FM801_PLAY_COUNT], 0xffff
        je      fm801_model_done
        mov     r8d, [fm801_model_cursor]
        mov     ecx, 480
.frame:
        mov     r9d, r8d
        and     r9d, FM801_PERIOD
        shr     r9d, 11
        mov     edx, [fm801_model_regs + FM801_PLAY_BUFFER + r9]
        mov     r9d, r8d
        and     r9d, FM801_PERIOD - 1
        mov     eax, [rdx + r9]
        test    eax, eax
        jz      .advance
        cmp     eax, 0x21ab21ab
        je      .mono
        cmp     eax, 0x1256fedc
        jne     fm801_model_fail
        inc     dword [fm801_model_stereo_frames]
        jmp     .advance
.mono:
        inc     dword [fm801_model_mono_frames]
.advance:
        add     r8d, 4
        and     r8d, FM801_RING_MASK
        jnz     .next
        mov     byte [fm801_model_wrapped], 1
.next:
        loop    .frame
        mov     [fm801_model_cursor], r8d
        and     r8d, FM801_PERIOD - 1
        xor     r8d, FM801_PERIOD - 1
        mov     word [fm801_model_regs + FM801_PLAY_COUNT], r8w
        ret
.idle:
        cmp     qword [fm801_owner], 0
        jne     fm801_model_fail
        cmp     byte [fm801_model_fault], 1
        jne     fm801_model_done
        cmp     byte [fm801_model_wrapped], 1
        jne     fm801_model_done
        cmp     dword [fm801_model_mono_frames], 12 * 1024
        jne     fm801_model_done
        cmp     dword [fm801_model_stereo_frames], 1024
        jne     fm801_model_done
        mov     byte [fm801_model_fault], 2
        sub     rsp, 40
        lea     rsi, [fm801_model_ok]
        call    com1_puts
        add     rsp, 40
fm801_model_done:
        ret
fm801_model_fail:
        mov     byte [fm801_model_failed], 1
        ret
fm801_model_ok db 'K64-FM801-MODEL-OK',13,10,0
