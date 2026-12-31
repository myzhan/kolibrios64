;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;                                                              ;;
;; Copyright (C) KolibriOS team 2025-2025. All rights reserved. ;;
;; Distributed under terms of the GNU General Public License v2 ;;
;;                                                              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
; RDX = dx, RCX = upward-positive dy. The sources own their button masks.
input_pointer:
if defined K64_RUNTIME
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
        ; y -= dy (relative Y is up positive, screen Y is down)
        mov     rax, [input_mouse_y]
        sub     rax, rcx
if defined K64_RUNTIME
        test    r8,r8
        jnz     .clamp_y
        cmp     byte [input_pointer_settings+POINTER_WRAP*8],0
        je      .clamp_y
        cqo
        mov     ecx,[video_pointer_height]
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
        mov     edx, [video_pointer_height]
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
        mov     eax,[video_pointer_height]
        dec     eax
        cmp     ecx,eax
        cmova   ecx,eax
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
        mov     r10d,[input_usb_pointer_buttons]
        or      r10b,[input_numpad_button]
        or      r10b,[serial_mouse_buttons]
        or      r10b,[input_session_buttons]
        ret
else
        mov     [input_mouse_buttons],r10
        or      [input_test_mouse_buttons],r10
        inc     qword [input_test_mouse_count]
        ret
end if
