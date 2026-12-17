; Probe the controller and each device with the other port disabled.
; EAX reports usable ports: bit 0 keyboard, bit 1 mouse.
INPUT_PS2_KBD = 1
INPUT_PS2_MOUSE = 2
INPUT_KBD_DISABLE_SCAN = 0xf5
INPUT_KBD_SCAN_SET = 0xf0
INPUT_KBD_ENABLE_SCAN = 0xf4
INPUT_MOUSE_ID_WHEEL = 3
INPUT_MOUSE_ID_EXPLORER = 4

; The xHCI driver calls this after ownership and before HID enumeration.
; The foundation also calls it when xHCI is absent or cannot start.
input_ps2_probe_once:
if ~ defined K64_NO_PS2
        cmp     byte [input_ps2_probed], 0
        jne     .done
        sub     rsp, 40
        call    input_ps2_probe
        mov     [input_ps2_devices], al
        mov     byte [input_ps2_probed], 1
        add     rsp, 40
.done:
end if
        ret

input_ps2_probe:
        input_enter
        xor     r13d, r13d
        in      al, INPUT_PS2_STATUS
        cmp     al, 0xff
        je      .none
        mov     r8b, INPUT_PS2_CMD_DISABLE_KBD
        call    input_ps2_cmd
        test    eax, eax
        jnz     .none
        mov     r8b, INPUT_PS2_CMD_DISABLE_AUX
        call    input_ps2_cmd
        test    eax, eax
        jnz     .none
        call    input_ps2_flush
        mov     r8b, INPUT_PS2_CMD_READ_CCB
        call    input_ps2_cmd
        test    eax, eax
        jnz     .none
        call    input_ps2_read_data
        test    eax, eax
        js      .none
        cmp     al, 0xff
        je      .none
        ; Mask controller IRQs while negotiating. Use set 2 on the wire
        ; and enable the i8042 translator for the set 1 keyboard decoder.
        or      eax, 0x70
        and     eax, not 3
        mov     r12d, eax
        call    .write_ccb
        test    eax, eax
        jnz     .none

        mov     r8b, INPUT_PS2_CMD_ENABLE_AUX
        call    input_ps2_cmd
        test    eax, eax
        jnz     .isolate_aux
        mov     r9b, INPUT_MOUSE_CMD_RESET
        call    input_ps2_mouse_ack
        test    eax, eax
        jnz     .isolate_aux
        call    input_ps2_read_data
        cmp     eax, INPUT_MOUSE_RESET_OK
        jne     .isolate_aux
        call    input_ps2_read_data
        cmp     eax, INPUT_MOUSE_ID_STANDARD
        jne     .isolate_aux
        mov     [input_mouse_id], rax
        mov     r9b, INPUT_MOUSE_CMD_DEFAULT
        call    input_ps2_mouse_ack
        test    eax, eax
        jnz     .isolate_aux
        lea     rsi,[input_ps2_wheel_rates]
        call    .read_mouse_protocol
        test    eax,eax
        jz      .enable_aux
        cmp     eax,INPUT_MOUSE_ID_EXPLORER
        je      .save_protocol
        cmp     eax,INPUT_MOUSE_ID_WHEEL
        jne     .reset_aux
        lea     rsi,[input_ps2_explorer_rates]
        call    .read_mouse_protocol
        cmp     eax,INPUT_MOUSE_ID_EXPLORER
        je      .save_protocol
        cmp     eax,INPUT_MOUSE_ID_WHEEL
        jne     .reset_aux
.save_protocol:
        mov     [input_mouse_wheel_id],al
        jmp     .enable_aux
.reset_aux:
        mov     byte [input_mouse_wheel_id],0
        mov     r9b,INPUT_MOUSE_CMD_RESET
        call    input_ps2_mouse_ack
        test    eax,eax
        jnz     .isolate_aux
        call    input_ps2_read_data
        cmp     eax,INPUT_MOUSE_RESET_OK
        jne     .isolate_aux
        call    input_ps2_read_data
        test    eax,eax
        jnz     .isolate_aux
.enable_aux:
        mov     r9b, INPUT_MOUSE_CMD_ENABLE
        call    input_ps2_mouse_ack
        test    eax, eax
        jnz     .isolate_aux
        or      r13d, INPUT_PS2_MOUSE
.isolate_aux:
        mov     r8b, INPUT_PS2_CMD_DISABLE_AUX
        call    input_ps2_cmd
        test    eax, eax
        jnz     .none
        call    input_ps2_flush
        mov     r8b, INPUT_PS2_CMD_ENABLE_KBD
        call    input_ps2_cmd
        test    eax, eax
        jnz     .enable_ports
        mov     r9b, INPUT_KBD_DISABLE_SCAN
        call    input_ps2_keyboard_ack
        test    eax, eax
        jnz     .enable_ports
        mov     r9b, INPUT_KBD_SCAN_SET
        call    input_ps2_keyboard_ack
        test    eax, eax
        jnz     .enable_ports
        mov     r9b, 2
        call    input_ps2_keyboard_ack
        test    eax, eax
        jnz     .enable_ports
        mov     r9b, INPUT_KBD_ENABLE_SCAN
        call    input_ps2_keyboard_ack
        test    eax, eax
        jnz     .enable_ports
        or      r13d, INPUT_PS2_KBD
.enable_ports:
        ; One final command byte disables absent clocks and enables the
        ; interrupt sources only for devices that answered.
        call    input_ps2_flush
        or      r12d, r13d
        mov     eax, r13d
        shl     eax, 4
        not     eax
        and     r12d, eax
        call    .write_ccb
        test    eax, eax
        jnz     .none
        mov     eax, r13d
        input_leave
        ret
.none:
        xor     eax, eax
        input_leave
        ret
.write_ccb:
        mov     r8b, INPUT_PS2_CMD_WRITE_CCB
        call    input_ps2_cmd
        test    eax, eax
        jnz     .write_done
        mov     r8b, r12b
        call    input_ps2_write_data
.write_done:
        ret

.read_mouse_protocol:
        sub     rsp,40
        mov     ebx,3
.rate:
        mov     r9b,0xf3
        call    input_ps2_mouse_ack
        test    eax,eax
        jnz     .rate_error
        mov     r9b,[rsi]
        inc     rsi
        call    input_ps2_mouse_ack
        test    eax,eax
        jnz     .rate_error
        dec     ebx
        jnz     .rate
        mov     r9b,0xf2
        call    input_ps2_mouse_ack
        test    eax,eax
        jnz     .rate_error
        call    input_ps2_read_data
        add     rsp,40
        ret
.rate_error:
        mov     eax,-1
        add     rsp,40
        ret

input_ps2_wheel_rates db 200,100,80
input_ps2_explorer_rates db 200,200,80

; AL = fourth packet byte. Tagged six-bit wheel packets leave the side
; buttons at their previous state. The usual Explorer byte carries both.
input_ps2_mouse_extension:
        cmp     byte [input_mouse_wheel_id],INPUT_MOUSE_ID_EXPLORER
        jne     .vertical
        mov     edx,eax
        and     edx,0xc0
        cmp     edx,0x40
        je      .horizontal
        cmp     edx,0x80
        je      .vertical_tag
        mov     edx,eax
        and     edx,0x30
        shr     edx,1
        mov     [input_ps2_side_buttons],dl
        shl     al,4
        sar     al,4
        cmp     byte [input_pointer_settings+POINTER_PS2_LEGACY_WHEELS*8],0
        je      .vertical
        ; The original dual-wheel driver interprets even untagged
        ; displacements as horizontal double steps.
        test    al,1
        jnz     .vertical
        sar     al,1
        jmp     .store_horizontal
.vertical_tag:
        shl     al,2
        sar     al,2
.vertical:
        mov     [input_mouse_wheel],al
        ret
.horizontal:
        shl     al,2
        sar     al,2
        neg     al                     ; native horizontal positive to the right
.store_horizontal:
        mov     [input_mouse_hwheel],al
        ret

; R9B = command or argument. Follow the keyboard resend response.
input_ps2_keyboard_ack:
        mov     r10d, INPUT_ACK_RETRY
.retry:
        mov     r8b, r9b
        call    input_ps2_write_data
        test    eax, eax
        jnz     .error
        call    input_ps2_read_data
        cmp     eax, INPUT_MOUSE_ACK
        je      .ok
        cmp     eax, INPUT_MOUSE_RESEND
        jne     .error
        dec     r10d
        jnz     .retry
.error:
        mov     eax, INPUT_EIO
        ret
.ok:
        xor     eax, eax
        ret

; Only open IOAPIC routes for input devices that negotiated successfully.
input_ps2_enable_irqs:
        input_enter
        test    byte [input_ps2_devices], INPUT_PS2_KBD
        jz      .mouse
        mov     ecx, INPUT_IOAPIC_IDX_KBD_LO
        mov     edx, INPUT_RTE_KBD_LIVE
        call    input_ioapic_write
.mouse:
        test    byte [input_ps2_devices], INPUT_PS2_MOUSE
        jz      .out
        mov     ecx, INPUT_IOAPIC_IDX_MOUSE_LO
        mov     edx, INPUT_RTE_MOUSE_LIVE
        call    input_ioapic_write
.out:
        ; An edge raised while the route was masked can leave a stale
        ; byte blocking the 8042 output buffer. Drain it with IF still clear.
        cmp     byte [input_ps2_devices], 0
        je      .done
        call    input_ps2_flush
.done:
        input_leave
        ret
