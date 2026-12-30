; Turn changes in a Boot or descriptor keyboard report into Set 1 events.
; USB already has the complete Set 1 event including the E0 flag.
xhci_emit_key:
        jmp     input_key.usb

; R15 = endpoint, RCX = source bitmap, RDX = comparison bitmap.
; R8D = break mask (or 0). Emit only the first make and last break.
xhci_boot_key_diff:
        input_enter
        mov     r12,rcx
        mov     r13,rdx
        mov     r14d,r8d
        xor     ebx,ebx
.word:
        mov     rsi,[r13+rbx*8]
        not     rsi
        and     rsi,[r12+rbx*8]
.next:
        bsf     rax,rsi
        jz      .next_word
        btr     rsi,rax
        mov     edi,ebx
        shl     edi,6
        add     eax,edi
        cmp     eax, (xhci_hid_set1_end - xhci_hid_set1) / 2
        jae     .next_word             ; modifiers are handled separately
        lea     rdx, [xhci_hid_set1]
        movzx   edx, word [rdx + rax*2]
        test    edx, edx
        jz      .advance
        lea     rdi,[xhci_key_owners]
        test    r14d, r14d
        jnz     .release
        inc     byte [rdi+rax]
        cmp     edx, INPUT_SC_CAPS
        je      .make
        cmp     edx, 0x45              ; NumLock
        je      .make
        cmp     edx, 0x46              ; ScrollLock
        je      .make
        cmp     edx, INPUT_SC_PAUSE    ; no repeat, preserve any other repeating key
        je      .make
        mov     [r15+KBD_REPEAT_SCAN], edx
        mov     rcx, [irq_tick_count]
        add     rcx, 40
        mov     [r15+KBD_REPEAT_AT], rcx
.make:
        cmp     byte [rdi+rax],1
        jne     .advance
        jmp     .emit
.release:
        cmp     [r15+KBD_REPEAT_SCAN], edx
        jne     .break
        mov     dword [r15+KBD_REPEAT_SCAN], 0
.break:
        dec     byte [rdi+rax]
        jnz     .advance
        or      edx, r14d
.emit:
        call    xhci_emit_key
.advance:
        jmp     .next
.next_word:
        inc     ebx
        cmp     ebx,2
        jb      .word
        input_leave
        ret

; Normalize the fixed Boot array to the same bitmap as descriptor reports.
xhci_boot_keyboard:
        input_enter
        xor     eax,eax
        mov     [rsp],rax
        mov     [rsp+8],rax
        mov     al,[rcx]
        mov     [rsp+15],al
        mov     edx,2
.next:
        movzx   eax,byte [rcx+rdx]
        test    eax,eax
        jz      .advance
        cmp     eax,4
        jb      .out                   ; preserve state on rollover/POST errors
        cmp     eax,(xhci_hid_set1_end - xhci_hid_set1) / 2
        jae     .advance
        bts     qword [rsp],rax
.advance:
        inc     edx
        cmp     edx,8
        jb      .next
        mov     rcx,rsp
        call    xhci_keyboard_update
.out:
        input_leave
        ret

; Preserve the packet for other applications sharing this endpoint.
xhci_keyboard_report:
        imul    eax,edi,XHCI_LAYOUT_STRIDE
        mov     r8,XHCI_LAYOUT_BASE
        add     r8,rax
; RCX report, EDX actual length, R8 selected layout bank, R12 endpoint.
usb_keyboard_report:
        input_enter
        mov     [rsp+32],rcx
        mov     ebx,edx
        mov     rdi,rcx
        mov     esi,edx
        mov     rdx,r8
        mov     rcx,rsp
        call    hid_keyboard_decode
        test    eax,eax
        jz      .out
        mov     rcx,rsp
        call    xhci_keyboard_update
.out:
        mov     rcx,[rsp+32]
        mov     edx,ebx
        input_leave
        ret

xhci_keyboard_update:
        input_enter
        mov     r15,r12
        mov     rsi,rcx
        ; Both callers pass a temporary bitmap. USB 31h and 32h share
        ; Set 1 code 2Bh. Fold after merging report IDs, before diffing
        ; or counting keyboard owners. Keep the per-ID holds independent.
        btr     qword [rsi],0x32
        jnc     .normalized
        bts     qword [rsi],0x31
.normalized:
        mov     rbx,[rsi]
        mov     rbp,[rsi+8]
        cmp     rbx,[r15+KBD_KEYS]
        jne     .diff
        cmp     rbp,[r15+KBD_KEYS+8]
        je      .out
.diff:
        lea     rcx, [r15+KBD_KEYS]
        mov     rdx, rsi
        mov     r8d, INPUT_SCANCODE_BREAK
        call    xhci_boot_key_diff

        movzx   r13d, byte [rsi+15]
        movzx   r12d, byte [r15+KBD_KEYS+15]
        ; Compare the old and new union, keeping left/right modifiers distinct.
        lea     rax,[xhci_all_endpoints]
        mov     ecx,XHCI_TOTAL_ENDPOINTS + USB1_KEY_LIMIT
.merge:
        cmp     rax,r15
        je      .own
        or      r12b,[rax+KBD_KEYS+15]
        or      r13b,[rax+KBD_KEYS+15]
.own:
        add     rax,XHCI_HID_ENDPOINT_SIZE
        dec     ecx
        jnz     .merge
        xor     r12d, r13d
        xor     edi, edi
.modifier:
        bt      r12d, edi
        jnc     .next
        lea     rdx, [xhci_hid_modifiers]
        movzx   edx, word [rdx + rdi*2]
        bt      r13d, edi
        jc      .emit
        or      edx, INPUT_SCANCODE_BREAK
.emit:
        call    xhci_emit_key
.next:
        inc     edi
        cmp     edi, 8
        jb      .modifier
        mov     rcx, rsi
        lea     rdx, [r15+KBD_KEYS]
        xor     r8d, r8d
        call    xhci_boot_key_diff
        mov     [r15+KBD_KEYS], rbx
        mov     [r15+KBD_KEYS+8],rbp
.out:
        input_leave
        ret

xhci_keyboard_poll:
        input_enter
        lea     r12,[xhci_hid_endpoints]
        mov     ebx,XHCI_HID_ENDPOINTS
.next:
        cmp     dword [r12+XHCI_HID_SLOT],0
        je      .advance
        cmp     ebx,XHCI_HID_ENDPOINTS-XHCI_KEYBOARD_LIMIT
        ja      .led
        test    dword [r12+XHCI_HID_LAYOUT],4
        jz      .advance
.led:
        call    xhci_keyboard_led_poll
        call    usb_keyboard_repeat
.advance:
        add     r12,XHCI_HID_ENDPOINT_SIZE
        dec     ebx
        jnz     .next
        input_leave
        ret

; R12 points to an entry in the combined keyboard array.
usb_keyboard_repeat:
        mov     edx,[r12+KBD_REPEAT_SCAN]
        test    edx,edx
        jz      .done
        mov     rax,[irq_tick_count]
        cmp     rax,[r12+KBD_REPEAT_AT]
        jb      .done
        add     rax,4
        mov     [r12+KBD_REPEAT_AT],rax
        ; A second keyboard holding the same key takes over on release.
        lea     rcx,[xhci_all_endpoints]
.earlier:
        cmp     rcx,r12
        je      .emit
        cmp     [rcx+KBD_REPEAT_SCAN],edx
        je      .done
        add     rcx,XHCI_HID_ENDPOINT_SIZE
        jmp     .earlier
.emit:
        jmp     xhci_emit_key
.done:
        ret

xhci_hid_modifiers:
        dw 0x1d, 0x2a, 0x38, 0x15b, 0x11d, 0x36, 0x138, 0x15c
xhci_hid_set1:
        dw 0, 0, 0, 0
        dw 0x1e, 0x30, 0x2e, 0x20, 0x12, 0x21, 0x22, 0x23
        dw 0x17, 0x24, 0x25, 0x26, 0x32, 0x31, 0x18, 0x19
        dw 0x10, 0x13, 0x1f, 0x14, 0x16, 0x2f, 0x11, 0x2d
        dw 0x15, 0x2c, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07
        dw 0x08, 0x09, 0x0a, 0x0b, 0x1c, 0x01, 0x0e, 0x0f
        dw 0x39, 0x0c, 0x0d, 0x1a, 0x1b, 0x2b, 0x2b, 0x27
        dw 0x28, 0x29, 0x33, 0x34, 0x35, 0x3a, 0x3b, 0x3c
        dw 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x43, 0x44
        dw 0x57, 0x58, 0x137, 0x46, INPUT_SC_PAUSE, 0x152, 0x147, 0x149
        dw 0x153, 0x14f, 0x151, 0x14d, 0x14b, 0x150, 0x148, 0x45
        dw 0x135, 0x37, 0x4a, 0x4e, 0x11c, 0x4f, 0x50, 0x51
        dw 0x4b, 0x4c, 0x4d, 0x47, 0x48, 0x49, 0x52, 0x53
        dw 0x56, 0x15d, 0x15e
xhci_hid_set1_end:

; A keyboard owns its EP0 output buffer until completion or Disable Slot.
; ZF = no update. Finish one consistent lock-state snapshot even if
; a key changes between reports. The next poll then starts a new cycle.
usb_keyboard_led_value:
        movzx   ecx,byte [r12+KBD_LED_DATA]
        cmp     byte [r12+KBD_LED_NEXT],0
        jne     .out
        mov     edx,[input_kbd_mods]
        mov     ecx,edx
        and     ecx,INPUT_MOD_NUM
        shr     ecx,5
        mov     eax,edx
        and     eax,INPUT_MOD_CAPS
        shr     eax,3
        or      ecx,eax
        and     edx,INPUT_MOD_SCROLL
        shr     edx,4
        or      ecx,edx
        cmp     cl,[r12+KBD_LED_SENT]
.out:
        ret

; R12 endpoint, RDI descriptor bank, ESI snapshot, RDX DMA buffer.
; Strip the cursor from the result before forming the control request.
usb_keyboard_led_report:
        sub     rsp,40
        movzx   ecx,byte [r12+KBD_LED_NEXT]
        call    hid_keyboard_leds
        mov     edx,eax
        shr     edx,16
        mov     [r12+KBD_LED_NEXT],dl
        movzx   eax,ax
        add     rsp,40
        ret

xhci_keyboard_led_poll:
        mov     r8d,[r12+XHCI_HID_SLOT]
        test    r8d,r8d
        jz      .idle
        cmp     byte [r12+KBD_LED_FAILED],0
        jne     .idle
        cmp     qword [r12+KBD_LED_PENDING],0
        je      .value
.idle:
        ret
.value:
        call    usb_keyboard_led_value
        je      .idle
        mov     r9,[r12+XHCI_HID_CONTROL]
        cmp     byte [r9+HID_CTL_STATE],HID_CTL_READY
        jne     .idle
        input_enter
        mov     r15,r9
        mov     [r12+KBD_LED_DATA],cl
        mov     eax,XHCI_HID_ENDPOINTS
        sub     eax,ebx                 ; reverse poll cursor to keyboard index
        lea     rbx,[r12+KBD_LED_DATA]
        mov     ebp,1                   ; Boot LED byte, report ID zero
        cmp     dword [r12+XHCI_HID_LAYOUT],0
        je      .submit
        mov     esi,ecx
        lea     rbx,[xhci_keyboard_outputs]
        mov     edx,eax
        shl     edx,4
        add     rbx,rdx
        imul    eax,XHCI_LAYOUT_STRIDE
        mov     rdi,XHCI_LAYOUT_BASE
        add     rdi,rax
        mov     rdx,rbx
        call    usb_keyboard_led_report
        test    eax,eax
        jz      .failed
        mov     ebp,eax
.submit:
        mov     r8d,[r12+XHCI_HID_SLOT]
        mov     r13,[xhci_current_device]
        mov     r14,[xhci_control_index]
        mov     rax,[r15+HID_CTL_DEVICE]
        mov     [xhci_current_device],rax
        mov     rax,[r15+HID_CTL_CURSOR]
        mov     [xhci_control_index],rax
        mov     ecx,[r12+KBD_IFACE]
        shl     rcx,32
        movzx   eax,bpl
        shl     rax,48
        or      rcx,rax
        shr     ebp,8
        shl     ebp,16
        or      ebp,(0x0200 shl 16) or 0x0921
        or      rcx,rbp
        mov     rdx,rbx
        call    xhci_control_submit
        mov     rcx,[xhci_control_index]
        mov     [r15+HID_CTL_CURSOR],rcx
        mov     [xhci_current_device],r13
        mov     [xhci_control_index],r14
        test    eax,eax
        jnz     .failed
        mov     byte [r15+HID_CTL_STATE],HID_CTL_LED
        mov     [r12+KBD_LED_PENDING],rdx
        mov     rax,[irq_tick_count]
        add     rax,100
        mov     [r15+HID_CTL_DEADLINE],rax
        jmp     .out
.failed:
        mov     byte [r12+KBD_LED_FAILED],1
.out:
        input_leave
        ret

xhci_keyboard_led_event:
        mov     rax,[r12+KBD_LED_PENDING]
        test    rax,rax
        jz      .out
        cmp     rdx,rax
        je      .complete
        sub     rax,2 * XHCI_TRB_BYTES
        cmp     rdx,rax
        jb      .out
        add     rax,XHCI_TRB_BYTES
        cmp     rdx,rax
        ja      .out
        shr     r8d,24
        jmp     .bad
.complete:
        shr     r8d,24
        cmp     r8d,XHCI_TRB_SUCCESS
        jne     .bad
        mov     qword [r12+KBD_LED_PENDING],0
        mov     r9,[r12+XHCI_HID_CONTROL]
        mov     byte [r9+HID_CTL_STATE],HID_CTL_READY
        cmp     byte [r12+KBD_LED_NEXT],0
        jne     .out
        mov     al,[r12+KBD_LED_DATA]
        mov     [r12+KBD_LED_SENT],al
.out:
        ret
.bad:
        mov     byte [r12+KBD_LED_FAILED],1
        mov     r9,[r12+XHCI_HID_CONTROL]
        mov     byte [r9+HID_CTL_STATE],HID_CTL_BLOCKED
        cmp     r8d,XHCI_TRB_STALL
        jne     .out
        mov     qword [r12+KBD_LED_PENDING],0
        mov     byte [r9+HID_CTL_STATE],HID_CTL_STALLED
        ret
