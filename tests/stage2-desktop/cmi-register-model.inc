; Isolated fixture, never included by the production kernel.
cmi_model_started:
        cmp     eax, CMI_ENABLE
        jne     .out
        mov     rdx, [cmi_ring]
        cmp     dword [cmi_model_regs + CMI_DMA_BASE], edx
        jne     .fail
        cmp     dword [cmi_model_regs + CMI_DMA_COUNT], (CMI_DMA_FRAMES - 1) or ((CMI_BLOCK / 4 - 1) shl 16)
        jne     .fail
        cmp     dword [cmi_model_regs + CMI_CLOCK], CMI_CLOCK_48K
        jne     .fail
        cmp     dword [cmi_model_regs + CMI_FORMAT], 3
        jne     .fail
        cmp     dword [cmi_model_regs + CMI_INTERRUPT], 0
        jne     .fail
        cmp     byte [cmi_model_regs + CMI_MIXER_ROUTE], 0
        jne     .fail
        cmp     dword [cmi_model_mixer + 0x30], 0xf8f8f8f8
        jne     .fail
        mov     dword [cmi_model_cursor], 0
        cmp     dword [rdx], 0x11223344
        jne     .out
        mov     byte [cmi_model_fault], 1
        mov     word [cmi_model_regs + CMI_DMA_COUNT], 0xffff
.out:
        ret
.fail:
        mov     byte [cmi_model_failed], 1
        ret

cmi_model_mix:
        movzx   edx, byte [cmi_model_regs + CMI_MIXER_INDEX]
        mov     [cmi_model_mixer + rdx], al
        ret

cmi_model_tick:
        cmp     byte [cmi_model_failed], 0
        jne     .done
        cmp     byte [pcm_backend], PCM_CMI8X38
        jne     .done
        cmp     dword [cmi_model_regs + CMI_CONTROL], CMI_ENABLE
        jne     .idle
        cmp     word [cmi_model_regs + CMI_DMA_COUNT], 0xffff
        je      .done
        mov     rdx, [cmi_ring]
        mov     r8d, [cmi_model_cursor]
        mov     ecx, 256
.frame:
        mov     eax, [rdx + r8*4]
        test    eax, eax
        jz      .advance
        cmp     eax, 0x21ab21ab
        je      .mono
        cmp     eax, 0x1256fedc
        jne     .bad
        inc     dword [cmi_model_stereo_frames]
        jmp     .advance
.mono:
        inc     dword [cmi_model_mono_frames]
.advance:
        inc     r8d
        and     r8d, CMI_DMA_FRAMES - 1
        jnz     .next
        mov     byte [cmi_model_wrapped], 1
.next:
        loop    .frame
        mov     [cmi_model_cursor], r8d
        xor     r8d, CMI_DMA_FRAMES - 1
        mov     word [cmi_model_regs + CMI_DMA_COUNT], r8w
        ret
.idle:
        cmp     qword [cmi_owner], 0
        jne     .bad
        cmp     byte [cmi_model_fault], 1
        jne     .done
        cmp     byte [cmi_model_wrapped], 1
        jne     .done
        cmp     dword [cmi_model_mono_frames], 12 * 1024
        jne     .done
        cmp     dword [cmi_model_stereo_frames], 1024
        jne     .done
        mov     byte [cmi_model_fault], 2
        sub     rsp, 40
        lea     rsi, [cmi_model_ok]
        call    com1_puts
        add     rsp, 40
.done:
        ret
.bad:
        mov     byte [cmi_model_failed], 1
        ret

cmi_model_ok db 'K64-CMI-MODEL-OK',13,10,0
