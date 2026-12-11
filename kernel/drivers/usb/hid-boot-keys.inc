; Turn changes in an eight-byte Boot keyboard report into Set 1 events.
; AL holds the raw byte at the shared decoder entry.
xhci_emit_key:
        sub     rsp, 40
        mov     [rsp + 32], edx
        test    edx, INPUT_RAW_E0_FLAG
        jz      .scan
        mov     al, INPUT_SCANCODE_E0
        call    input_keyboard_irq.decode
.scan:
        mov     al, [rsp + 32]
        call    input_keyboard_irq.decode
        add     rsp, 40
        ret

; RCX = source report, RDX = comparison report, R8D = break mask (or 0).
xhci_boot_key_diff:
        input_enter
        lea     r12, [rcx + 2]
        lea     r13, [rdx + 2]
        mov     r14d, r8d
        xor     ebx, ebx
.next:
        movzx   eax, byte [r12 + rbx]
        cmp     eax, 4
        jb      .advance
        cmp     eax, (xhci_hid_set1_end - xhci_hid_set1) / 2
        jae     .advance
        mov     rdi, r13
        mov     ecx, 6
        repne scasb
        je      .advance
        lea     rdx, [xhci_hid_set1]
        movzx   edx, word [rdx + rax*2]
        test    edx, edx
        jz      .advance
        test    r14d, r14d
        jnz     .release
        cmp     edx, INPUT_SC_CAPS
        je      .emit
        cmp     edx, 0x45              ; NumLock
        je      .emit
        cmp     edx, 0x46              ; ScrollLock
        je      .emit
        mov     [xhci_repeat_scan], edx
        mov     rcx, [irq_tick_count]
        add     rcx, 40
        mov     [xhci_repeat_at], rcx
        jmp     .emit
.release:
        cmp     [xhci_repeat_scan], edx
        jne     .break
        mov     dword [xhci_repeat_scan], 0
.break:
        or      edx, r14d
.emit:
        call    xhci_emit_key
.advance:
        inc     ebx
        cmp     ebx, 6
        jb      .next
        input_leave
        ret

xhci_boot_keyboard:
        input_enter
        mov     rsi, rcx
        mov     rbx, [rsi]
        cmp     rbx, [xhci_boot_keys]
        je      .out
        ; HID ErrorRollOver, POSTFail and ErrorUndefined preserve held keys.
        mov     ecx, 2
.validate:
        movzx   eax, byte [rsi + rcx]
        dec     eax
        cmp     eax, 2
        jbe     .out
        inc     ecx
        cmp     ecx, 8
        jb      .validate
        lea     rcx, [xhci_boot_keys]
        mov     rdx, rsi
        mov     r8d, INPUT_SCANCODE_BREAK
        call    xhci_boot_key_diff

        movzx   r13d, bl
        movzx   r12d, byte [xhci_boot_keys]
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
        ; Shift sides stay distinct. The input ABI merges Ctrl and Alt.
        mov     rax, [input_kbd_mods]
        and     eax, INPUT_MOD_CAPS or INPUT_MOD_NUM or INPUT_MOD_SCROLL
        xor     edx, edx
        test    r13b, 0x02
        setnz   dl
        or      eax, edx
        test    r13b, 0x20
        setnz   dl
        shl     edx, 1
        or      eax, edx
        test    r13b, 0x11
        setnz   dl
        shl     edx, 2
        or      eax, edx
        test    r13b, 0x44
        setnz   dl
        shl     edx, 3
        or      eax, edx
        mov     [input_kbd_mods], rax

        mov     rcx, rsi
        lea     rdx, [xhci_boot_keys]
        xor     r8d, r8d
        call    xhci_boot_key_diff
        mov     [xhci_boot_keys], rbx
.out:
        input_leave
        ret

xhci_boot_repeat:
        mov     edx, [xhci_repeat_scan]
        test    edx, edx
        jz      .out
        mov     rax, [irq_tick_count]
        cmp     rax, [xhci_repeat_at]
        jb      .out
        add     rax, 4
        mov     [xhci_repeat_at], rax
        jmp     xhci_emit_key
.out:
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
        dw 0x57, 0x58, 0x137, 0x46, 0, 0x152, 0x147, 0x149
        dw 0x153, 0x14f, 0x151, 0x14d, 0x14b, 0x150, 0x148, 0x45
        dw 0x135, 0x37, 0x4a, 0x4e, 0x11c, 0x4f, 0x50, 0x51
        dw 0x4b, 0x4c, 0x4d, 0x47, 0x48, 0x49, 0x52, 0x53
        dw 0x56, 0x15d
xhci_hid_set1_end:

; Update the Boot output report through EP0. One outstanding request owns
; the DMA byte until completion or a Disable Slot fence.
xhci_keyboard_led_poll:
        mov     r8d,[xhci_hid_endpoints + XHCI_HID_SLOT]
        test    r8d,r8d
        jz      .idle
        cmp     byte [xhci_keyboard_led_failed],0
        jne     .idle
        mov     rax,[irq_tick_count]
        cmp     qword [xhci_keyboard_led_pending],0
        je      .value
        cmp     rax,[xhci_keyboard_led_deadline]
        jb      .idle
        mov     byte [xhci_keyboard_led_failed],1
.idle:
        ret
.value:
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
        cmp     cl,[xhci_keyboard_led_sent]
        je      .idle
        input_enter
        mov     [xhci_keyboard_led_data],cl
        mov     r13,[xhci_current_device]
        mov     r14,[xhci_control_index]
        mov     rax,[xhci_keyboard_control]
        mov     [xhci_current_device],rax
        mov     rax,[xhci_keyboard_cursor]
        mov     [xhci_control_index],rax
        mov     ecx,[xhci_keyboard_iface]
        shl     rcx,32
        mov     rax,(1 shl 48) or (0x0200 shl 16) or 0x0921
        or      rcx,rax
        lea     rdx,[xhci_keyboard_led_data]
        call    xhci_control_submit
        mov     rcx,[xhci_control_index]
        mov     [xhci_keyboard_cursor],rcx
        mov     [xhci_current_device],r13
        mov     [xhci_control_index],r14
        test    eax,eax
        jnz     .failed
        mov     [xhci_keyboard_led_pending],rdx
        mov     rax,[irq_tick_count]
        add     rax,100
        mov     [xhci_keyboard_led_deadline],rax
        jmp     .out
.failed:
        mov     byte [xhci_keyboard_led_failed],1
.out:
        input_leave
        ret

xhci_keyboard_led_event:
        mov     rax,[xhci_keyboard_led_pending]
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
        mov     byte [xhci_keyboard_led_failed],1
        ret
.complete:
        mov     qword [xhci_keyboard_led_pending],0
        shr     r8d,24
        cmp     r8d,XHCI_TRB_SUCCESS
        jne     .bad
        mov     al,[xhci_keyboard_led_data]
        mov     [xhci_keyboard_led_sent],al
.out:
        ret
.bad:
        mov     byte [xhci_keyboard_led_failed],1
        ret
