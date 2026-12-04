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
        and     eax, INPUT_MOD_CAPS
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
        dw 0x57, 0x58, 0, 0x46, 0, 0x152, 0x147, 0x149
        dw 0x153, 0x14f, 0x151, 0x14d, 0x14b, 0x150, 0x148, 0x45
        dw 0x135, 0x37, 0x4a, 0x4e, 0x11c, 0x4f, 0x50, 0x51
        dw 0x4b, 0x4c, 0x4d, 0x47, 0x48, 0x49, 0x52, 0x53
        dw 0x56, 0x15d
xhci_hid_set1_end:
