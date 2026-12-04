; Microsoft/Logitech 1200-baud 7N1 serial mouse. COM1 belongs to diagnostics.
; Probe one spare UART at a time. The desktop timer advances the power-up
; handshake, so an absent device does not stall input or scheduling.
serial_mouse_config:
        cmp     rdx,-1
        je      .status
        cmp     rdx,1
        ja      input_pointer_config.invalid
        test    edx,edx
        jnz     .enable
        cmp     byte [serial_mouse_phase],0
        je      .off
        call    serial_mouse_restore
.off:
        mov     byte [serial_mouse_state],0
        mov     byte [serial_mouse_phase],0
        cmp     byte [serial_mouse_buttons],0
        je      .status
        mov     byte [serial_mouse_buttons],0
        xor     edx,edx
        xor     ecx,ecx
        movzx   r10d,byte [input_pointer_physical]
        call    input_mouse_irq.unscaled
        jmp     .status
.enable:
        cmp     byte [serial_mouse_state],1
        je      .status
        cmp     byte [serial_mouse_state],2
        je      .status
        mov     byte [serial_mouse_index],0
        mov     byte [serial_mouse_state],2
        mov     byte [serial_mouse_phase],0
.status:
        movzx   eax,byte [serial_mouse_state]
        ret

serial_mouse_poll:
        cmp     byte [serial_mouse_state],1
        je      .active
        cmp     byte [serial_mouse_state],2
        jne     .done
        movzx   eax,byte [serial_mouse_phase]
        test    eax,eax
        jz      .find
        movzx   edx,word [serial_mouse_port]
        cmp     eax,3
        je      .identify
        mov     rax,[irq_tick_count]
        cmp     rax,[serial_mouse_deadline]
        jb      .done
        add     dx,4
        cmp     byte [serial_mouse_phase],1
        jne     .rts
        mov     al,1                    ; DTR supplies power, RTS still low
        out     dx,al
        mov     byte [serial_mouse_phase],2
        jmp     .deadline
.rts:
        mov     al,3
        out     dx,al
        mov     byte [serial_mouse_phase],3
.deadline:
        mov     rax,[irq_tick_count]
        add     rax,20
        mov     [serial_mouse_deadline],rax
.done:
        ret
.find:
        movzx   eax,byte [serial_mouse_index]
        cmp     eax,3
        jb      .port
        mov     byte [serial_mouse_state],3
        ret
.port:
        inc     byte [serial_mouse_index]
        lea     rdx,[serial_mouse_ports]
        movzx   edx,word [rdx+rax*2]
        call    serial_uart_in_use
        jc      .done
        mov     [serial_mouse_port],dx
        add     dx,5
        in      al,dx
        cmp     al,0xff
        je      .done
        ; Save modem control, framing, divisor and interrupt mask. An
        ; unsuccessful probe or explicit disable restores the original UART.
        dec     dx
        in      al,dx
        mov     [serial_mouse_mcr],al
        dec     dx
        in      al,dx
        mov     [serial_mouse_lcr],al
        or      al,0x80
        out     dx,al
        sub     dx,3
        in      al,dx
        mov     [serial_mouse_div],al
        mov     al,96
        out     dx,al
        inc     dx
        in      al,dx
        mov     [serial_mouse_div+1],al
        xor     eax,eax
        out     dx,al
        add     dx,2
        mov     al,2
        out     dx,al
        sub     dx,2
        in      al,dx
        mov     [serial_mouse_ier],al
        xor     eax,eax
        out     dx,al
        add     dx,3
        out     dx,al
        inc     dx
        mov     ecx,32
.drain:
        in      al,dx
        test    al,1
        jz      .powered_off
        sub     dx,5
        in      al,dx
        add     dx,5
        loop    .drain
.powered_off:
        mov     byte [serial_mouse_phase],1
        jmp     .deadline
.identify:
        add     dx,5
        in      al,dx
        test    al,1
        jz      .timeout
        sub     dx,5
        in      al,dx
        cmp     al,'M'
        jne     .timeout
        mov     byte [serial_mouse_identity],1
        mov     byte [serial_mouse_phase],4
        mov     byte [serial_mouse_state],1
        mov     byte [serial_mouse_offset],0
        ret
.timeout:
        mov     rax,[irq_tick_count]
        cmp     rax,[serial_mouse_deadline]
        jb      .done
        call    serial_mouse_restore
        mov     byte [serial_mouse_phase],0
        ret
.active:
        push    rbx
        mov     ebx,48
.read:
        movzx   edx,word [serial_mouse_port]
        add     dx,5
        in      al,dx
        test    al,1
        jz      .read_done
        test    al,0x1e
        jz      .good
        mov     byte [serial_mouse_offset],0
.good:
        sub     dx,5
        in      al,dx
        call    serial_mouse_byte
        dec     ebx
        jnz     .read
.read_done:
        pop     rbx
        ret

serial_mouse_restore:
        movzx   edx,word [serial_mouse_port]
        add     dx,3
        mov     al,0x82
        out     dx,al
        sub     dx,3
        mov     al,[serial_mouse_div]
        out     dx,al
        inc     dx
        mov     al,[serial_mouse_div+1]
        out     dx,al
        add     dx,2
        mov     al,[serial_mouse_lcr]
        and     al,0x7f
        out     dx,al
        sub     dx,2
        mov     al,[serial_mouse_ier]
        out     dx,al
        add     dx,2
        mov     al,[serial_mouse_lcr]
        out     dx,al
        inc     dx
        mov     al,[serial_mouse_mcr]
        out     dx,al
        ret

; 'M' can be followed by '3' and a serial PnP identity record. The
; description can contain bit 6, just like a motion packet's header.
; Consume the optional record before interpreting any movement.
serial_mouse_byte:
        cmp     byte [serial_mouse_identity],0
        je      .report
        cmp     byte [serial_mouse_identity],1
        jne     .identity_body
        cmp     al,'3'
        je      .done
        cmp     al,8
        je      .identity_start
        cmp     al,'('
        jne     .identity_complete
.identity_start:
        inc     al                       ; 6-bit or ASCII closing delimiter
        mov     [serial_mouse_identity_end],al
        mov     byte [serial_mouse_identity],2
        jmp     .identity_deadline
.identity_body:
        mov     rcx,[irq_tick_count]
        cmp     rcx,[serial_mouse_deadline]
        ja      .identity_complete
        cmp     al,[serial_mouse_identity_end]
        jne     .identity_deadline
        mov     byte [serial_mouse_identity],0
        ret
.identity_deadline:
        mov     rcx,[irq_tick_count]
        add     rcx,20
        mov     [serial_mouse_deadline],rcx
        ret
.identity_complete:
        mov     byte [serial_mouse_identity],0
.report:
        test    al,0x40
        jz      .data
        mov     [serial_mouse_packet],al
        mov     byte [serial_mouse_offset],1
        ret
.data:
        movzx   ecx,byte [serial_mouse_offset]
        test    ecx,ecx
        jz      .done
        cmp     ecx,3
        je      .logitech
        and     al,0x3f
        cmp     ecx,1
        jne     .last
        mov     [serial_mouse_packet+1],al
        inc     byte [serial_mouse_offset]
.done:
        ret
.last:
        movzx   edx,byte [serial_mouse_packet]
        mov     ecx,edx
        shl     dl,6
        or      dl,[serial_mouse_packet+1]
        movsx   rdx,dl
        shl     cl,4
        and     cl,0xc0
        or      cl,al
        movsx   rcx,cl
        neg     rcx
        movzx   eax,byte [serial_mouse_packet]
        mov     r8d,eax
        shr     eax,5
        and     eax,1
        shr     r8d,3
        and     r8d,2
        or      eax,r8d
        and     byte [serial_mouse_buttons],4
        or      [serial_mouse_buttons],al
        mov     byte [serial_mouse_offset],3
        movzx   r10d,byte [input_pointer_physical]
        jmp     input_mouse_irq.relative
.logitech:
        mov     byte [serial_mouse_offset],0
        and     byte [serial_mouse_buttons],3
        shr     al,3
        and     al,4
        or      [serial_mouse_buttons],al
        xor     edx,edx
        xor     ecx,ecx
        movzx   r10d,byte [input_pointer_physical]
        jmp     input_mouse_irq.unscaled

serial_mouse_ports dw 0x2f8,0x3e8,0x2e8
