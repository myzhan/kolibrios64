; Test-only model of the FM801 AC-link, period counter and DMA reads.
fm801_model_codec_read:
        cmp     word [fm801_model_regs + FM801_CODEC_COMMAND], 0xfc
        jne     fm801_model_fail
        cmp     word [fm801_model_regs + FM801_CODEC_CONTROL], 0
        jne     fm801_model_fail
        mov     word [fm801_model_regs + FM801_CODEC_COMMAND], FM801_CODEC_VALID
        mov     word [fm801_model_regs + FM801_CODEC_DATA], 0x4144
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
        cmp     word [fm801_model_regs + FM801_CODEC_COMMAND], 0x18
        jne     fm801_model_fail
        cmp     word [fm801_model_regs + FM801_CODEC_DATA], 0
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
