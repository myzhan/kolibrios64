;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; The mouse IRQ handler: the 3 byte packet state machine.
;;
;; input_mouse_irq is a leaf called by irq_dispatch with RCX = frame
;; (unused) inside the interrupt frame: IF = 0, caller saved registers
;; only, no heap, no unbounded wait, no serial output, no EOI. One call
;; consumes at most one data byte; the packet counter advances only on
;; a complete valid packet.
;;
;; Byte 1 must carry the sync bit 3; a byte without it is a bad packet:
;; dropped, counted, state machine reset. Bits 0..2 are the buttons,
;; bits 4/5 the sign of the X/Y deltas (a set sign bit means the delta
;; byte is negative, delta = byte - 256), bits 6/7 the X/Y overflow
;; flags: either one set means the movement counters saturated and the
;; deltas are unreliable, so the whole packet is dropped and counted
;; like a sync failure. The empty-OBF check makes a phantom delivery
;; from a masked-RTE pending edge harmless, exactly like in the
;; keyboard handler.
;;
;; Source filter: status bit 5 (AUX) marks a mouse-sourced byte; the
;; mouse leaf never consumes a keyboard byte (bit 5 clear): it returns
;; without reading 0x60 and without touching any counter. The byte
;; keeps OBF full, so the 8042 keeps IRQ 1 asserted (a masked keyboard
;; RTE latches the edge in the IOAPIC IRR); the keyboard leaf consumes
;; it on its own delivery. Symmetric to the keyboard source filter.
;;
;; Coordinates accumulate in screen space (X right, Y down; the PS/2
;; Y delta is up-positive, hence the subtraction) and clamp to the
;; current desktop geometry. Nothing is drawn here.
;;

input_mouse_irq:
        i8042_read_irq_byte 1, .out
        movzx   r9d, al
        mov     rax, [input_mouse_state]
        cmp     rax, 1
        je      .byte2
        cmp     rax, 2
        je      .byte3
if defined K64_RUNTIME
        cmp     eax,3
        je      .byte4
end if
        ; byte 1: the sync bit is mandatory, overflow bits 6/7 poison
        ; the whole packet
        test    r9d, INPUT_MOUSE_SYNC
        jz      .bad
        test    r9d, INPUT_MOUSE_OVERFLOW
        jnz     .bad
        mov     [input_mouse_b1], r9
        mov     qword [input_mouse_state], 1
        ret
.byte2:
        mov     [input_mouse_b2], r9
        mov     qword [input_mouse_state], 2
        ret
.byte3:
if defined K64_RUNTIME
        cmp     byte [input_mouse_wheel_id],0
        je      .complete
        mov     [input_mouse_b3],r9b
        mov     qword [input_mouse_state],3
        ret
.byte4:
        mov     eax,r9d
        call    input_ps2_mouse_extension
        movzx   r9d,byte [input_mouse_b3]
.complete:
end if
        ; complete packet: b1 in r10, b2 in r11, b3 in r9
        mov     r10, [input_mouse_b1]
        mov     r11, [input_mouse_b2]
        ; evidence: the raw packet, b1 | b2 << 8 | b3 << 16
        mov     rax, r9
        shl     rax, 16
        shl     r11, 8
        or      rax, r11
        or      rax, r10
        mov     [input_test_mouse_last], rax
        ; evidence: every button ever seen, OR accumulated
        mov     rax, r10
        and     eax, 7
        or      [input_test_mouse_buttons], rax
        ; X delta, sign extended through b1 bit 4
        mov     rdx, r11
        shr     rdx, 8                  ; r11 was shifted, recover b2
        test    r10, INPUT_MOUSE_SIGN_X
        jz      .dx_ready
        sub     rdx, 256
.dx_ready:
        ; Y delta, sign extended through b1 bit 5
        mov     rcx, r9
        test    r10, INPUT_MOUSE_SIGN_Y
        jz      .dy_ready
        sub     rcx, 256
.dy_ready:
if defined K64_RUNTIME
        and     r10d,7
        or      r10b,[input_ps2_side_buttons]
        call    .motion
        jmp     .finish_packet
; RDX = dx, RCX = upward-positive dy, R10D = PS/2 buttons.
.motion:
        mov     [input_pointer_physical],r10b
.relative:
        cmp     qword [input_pointer_settings+POINTER_SPEED*8],4
        jne     .scale
        cmp     qword [input_pointer_settings+POINTER_SENSITIVITY*8],3
        je      .unscaled
.scale:
        push    rsi
        push    rcx
        mov     rax,rdx
        call    input_pointer_scale
        xchg    rax,[rsp]
        call    input_pointer_scale
        mov     rcx,rax
        pop     rdx
        pop     rsi
.unscaled:
        call    .combined_buttons
        mov     eax, r10d
        xor     eax, [input_mouse_buttons]
        or      rax, rdx
        or      rax, rcx
        mov     r11,rax                ; movement or button transition
        mov     r8,[input_mad_mouse_owner]
        jz      .no_activity
        inc     qword [input_activity_sequence]
.no_activity:
end if
        ; x += dx
        mov     rax, [input_mouse_x]
        add     rax, rdx
if defined K64_RUNTIME
        test    r8,r8
        jnz     .clamp_x
        cmp     byte [input_pointer_settings+POINTER_WRAP*8],0
        je      .clamp_x
        push    rcx
        mov     ecx,[video_logical_width]
        cqo
        idiv    rcx
        lea     rax,[rdx+rcx]
        test    rdx,rdx
        cmovns  rax,rdx
        pop     rcx
        jmp     .x_store
.clamp_x:
end if
        test    rax, rax
        jns     .x_high
        xor     eax, eax
        jmp     .x_store
.x_high:
if defined K64_RUNTIME
        mov     edx, [video_logical_width]
        dec     edx
        cmp     rax, rdx
        cmova   rax, rdx
else
        cmp     rax, INPUT_MOUSE_XMAX
        jle     .x_store
        mov     rax, INPUT_MOUSE_XMAX
end if
.x_store:
        mov     [input_mouse_x], rax
        ; y -= dy (PS/2 Y is up positive, screen Y is down)
        mov     rax, [input_mouse_y]
        sub     rax, rcx
if defined K64_RUNTIME
        test    r8,r8
        jnz     .clamp_y
        cmp     byte [input_pointer_settings+POINTER_WRAP*8],0
        je      .clamp_y
        cqo
        mov     ecx,[video_logical_height]
        idiv    rcx
        lea     rax,[rdx+rcx]
        test    rdx,rdx
        cmovns  rax,rdx
        jmp     .y_store
.clamp_y:
end if
        test    rax, rax
        jns     .y_high
        xor     eax, eax
        jmp     .y_store
.y_high:
if defined K64_RUNTIME
        mov     edx, [video_logical_height]
        dec     edx
        cmp     rax, rdx
        cmova   rax, rdx
else
        cmp     rax, INPUT_MOUSE_YMAX
        jle     .y_store
        mov     rax, INPUT_MOUSE_YMAX
end if
.y_store:
        mov     [input_mouse_y], rax
if defined K64_RUNTIME
        test    r8,r8
        jz      .buttons
        test    r11,r11
        jz      .buttons
        mov     rdx,[input_mouse_x]
        mov     rcx,rax
        call    input_mad_mouse_jump
        mov     [input_mouse_x],rdx
        mov     [input_mouse_y],rcx
        jmp     .buttons
; EDX/ECX = logical X/Y from an absolute USB device, R10D = USB buttons.
.absolute:
        mov     qword [input_mouse_transition],0
        mov     [input_usb_pointer_buttons],r10d
        call    .combined_buttons
        cmp     qword [input_mad_mouse_owner],0
        je      .absolute_position
        call    input_mad_mouse_jump
.absolute_position:
        mov     eax,r10d
        xor     eax,[input_mouse_buttons]
        mov     r8,[input_mouse_x]
        xor     r8,rdx
        or      rax,r8
        mov     r8,[input_mouse_y]
        xor     r8,rcx
        or      rax,r8
        jz      .packet_done
        mov     [input_mouse_x],rdx
        mov     [input_mouse_y],rcx
        inc     qword [input_activity_sequence]
.buttons:
        mov     qword [input_mouse_transition],0
        ; Preserve complete clicks even if both edges precede the next POLL.
        mov     edx, r10d
        mov     rcx, [input_mouse_buttons]
        mov     [input_mouse_buttons], rdx
        xor     ecx, edx
        jz      .packet_done
        call    input_mouse_publish_buttons
.packet_done:
        ret
.combined_buttons:
        movzx   r10d,byte [input_pointer_physical]
        or      r10d,[input_usb_pointer_buttons]
        or      r10b,[input_numpad_button]
        or      r10b,[serial_mouse_buttons]
        or      r10b,[input_session_buttons]
        ret
.finish_packet:
        xor     eax,eax
        xchg    al,[input_mouse_wheel]
        test    al,al
        jz      .horizontal_wheel
        call    input_mouse_publish_wheel
.horizontal_wheel:
        xor     eax,eax
        xchg    al,[input_mouse_hwheel]
        test    al,al
        jz      .count
        call    input_mouse_publish_hwheel
.count:
end if
        mov     qword [input_mouse_state], 0
        inc     qword [input_test_mouse_count]
        ret
.bad:
        inc     qword [input_mouse_bad]
        mov     qword [input_mouse_state], 0
.out:
        ret
