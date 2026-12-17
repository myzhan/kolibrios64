; Use QEMU's real PRO/100 MDI first. Only scripted samples replace the
; register readback, leaving the ready loop and Clause 22 logic intact.
eepro_model_read:
        cmp     byte [eepro_model_mode], 0
        jne     .script
        in      eax, dx
        ret
.script:
        cmp     byte [eepro_model_mode], 1
        jne     .reply
        xor     eax, eax                  ; busy controller, no ready bit
        ret
.reply:
        movzx   eax, byte [eepro_model_command + 2]
        and     eax, 31
        cmp     eax, 1
        jne     .data
        inc     byte [eepro_model_bmsr_reads]
        test    byte [eepro_model_bmsr_reads], 1
        jz      .data
        mov     eax, EEPRO_MDI_READY or 0x7809 ; first read is latch-low
        ret
.data:
        movzx   eax, word [eepro_model_phy + rax*2]
        or      eax, EEPRO_MDI_READY
        ret

eepro_model_probe:
        sub     rsp, 40
        ; A live chip must already have answered on PHY 1.
        cmp     byte [eepro_mdi_fault], 0
        jne     .fail
        cmp     byte [net_carrier_down], 0
        jne     .fail
        cmp     dword [eepro_model_command], EEPRO_MDI_READ or (1 shl 21) or (5 shl 16)
        jne     .fail
        mov     byte [eepro_model_mode], 1
        call    eepro_media
        cmp     byte [eepro_mdi_fault], 1
        jne     .fail
        cmp     byte [net_carrier_down], 0
        jne     .fail

        mov     byte [eepro_model_mode], 2
        call    eepro_media
        cmp     byte [net_carrier_down], 1
        jne     .fail
        cmp     byte [eepro_model_bmsr_reads], 2
        jne     .fail
        mov     ecx, 64
        call    eepro_send
        cmp     byte [net_tx_busy], 0
        jne     .fail
        mov     word [eepro_model_phy + 2], 0xffff
        call    eepro_media
        cmp     byte [net_carrier_down], 1
        jne     .fail
        cmp     byte [net_carrier_recovered], 0
        jne     .fail

        mov     word [eepro_model_phy + 2], 0x782d
        call    eepro_media
        cmp     eax, 2                    ; 100 full wins over 10 full
        jne     .fail
        cmp     edx, 100
        jne     .fail
        cmp     byte [net_carrier_down], 0
        jne     .fail
        cmp     byte [net_carrier_recovered], 1
        jne     .fail
        mov     byte [net_carrier_recovered], 0
        mov     word [eepro_model_phy + 10], 0xc1
        call    eepro_media
        cmp     eax, 1                    ; 100 half wins over 10 full
        jne     .fail
        cmp     edx, 100
        jne     .fail
        mov     word [eepro_model_phy], 0x100
        call    eepro_media
        cmp     eax, 2                    ; forced 10 full
        jne     .fail
        cmp     edx, 10
        jne     .fail
        cmp     byte [net_carrier_recovered], 0
        jne     .fail
        mov     byte [eepro_model_mode], 0
        call    eepro_model_transmit
        jc      .fail
        lea     rsi, [eepro_model_ok]
        call    com1_puts
        clc
        jmp     .out
.fail:
        lea     rsi, [eepro_model_error]
        call    com1_puts
        stc
.out:
        lea     rsp, [rsp + 40]
        ret

eepro_model_ok db 'K64-PRO100-MDI-OK',13,10,0
eepro_model_error db 'K64-PRO100-MDI-FAIL',13,10,0

; Queue one real frame, then delay the next CU start, reject one SCB
; command and append more frames. The full batch wraps slot 15 to slot 0.
eepro_model_transmit:
        app_enter
        lea     rdi, [net_tx_frame]
        mov     eax, 0xaa005452
        stosd
        mov     ax, 0x01bb
        stosw
        lea     rsi, [net_mac]
        mov     ecx, 6
        rep movsb
        mov     ax, 0xb588
        stosw
        ; The PCI function is still masked. Exercise real SCB status and
        ; command bytes before installing a route in the desktop kernel.
        call    eepro_irq_masked
        jne     .fail
        call    eepro_irq_enable
        jne     .fail
        xor     r12d, r12d
        call    .send
        call    .drain
        jc      .fail
        call    .completion
        jc      .fail
        mov     byte [eepro_model_reject], 1
        call    .send
        mov     byte [eepro_model_reject], 0
        cmp     dword [eepro_tx_issued], 1
        jne     .fail
        mov     byte [eepro_model_hold], 0x80
.fill:
        cmp     byte [net_tx_busy], 0
        jne     .fail
        call    .send
        cmp     r12d, 17
        jb      .fill
        cmp     byte [net_tx_busy], 1
        jne     .fail
        call    .send                   ; full queue must ignore one extra send
        cmp     dword [eepro_tx_tail], 17
        jne     .fail
        mov     byte [eepro_model_hold], 0
        call    .drain
        jc      .fail
        call    .completion
        jc      .fail
        dec     r12d
        call    .send
        call    .drain
        jc      .fail
        call    .completion
        jc      .fail
        call    eepro_irq_disable
        call    eepro_irq_masked
        jne     .fail
        cmp     dword [eepro_tx_head], 18
        jne     .fail
        cmp     byte [net_tx_busy], 0
        jne     .fail
        app_leave
        clc
        ret
.fail:
        app_leave
        stc
        ret
.completion:
        nic_port 3
        in      al,dx
        test    al,al
        jnz     .bad_irq
        call    eepro_irq_ack
        test    al,0x80                ; command completed with interrupt
        jz      .bad_irq
        call    eepro_irq_ack
        test    al,0x80
        jnz     .bad_irq
        clc
        ret
.bad_irq:
        stc
        ret
.send:
        sub     rsp, 40
        lea     rdi, [net_tx_frame + 14]
        mov     eax, r12d
        lea     ecx, [r12 + 46]
        cmp     eax, 15
        jne     .payload
        mov     ecx, 1500
.payload:
        lea     edx, [rcx + 14]
        rep stosb
        mov     ecx, edx
        call    eepro_send
        inc     r12d
        add     rsp, 40
        ret
.drain:
        sub     rsp, 40
        mov     r13d, 100000
.poll:
        call    eepro_reap
        mov     eax, [eepro_tx_head]
        cmp     eax, [eepro_tx_tail]
        je      .done
        dec     r13d
        jnz     .poll
        stc
.done:
        lea     rsp, [rsp + 40]
        ret
