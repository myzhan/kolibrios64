; The legacy hosts share the xHCI descriptor parser and input
; decoders. Map a bank only for a selected report interface. Pages are
; reused when the endpoint slot is reassigned, just like xHCI.
USB1_LAYOUT_BASE = 0xffffc0001f000000
assert USB1_KEY_LIMIT * XHCI_LAYOUT_STRIDE <= 0x1000000

; RSI interface descriptor, EBX interface number, EDI descriptor length,
; R13 free endpoint, R15 host buffer. R12D is the assigned bus address.
; Return EAX = 0 (Boot), bits 1/2/4 (pointer/media/keys), -1 (unsupported).
usb1_hid_protocol:
        input_enter
        mov     r14d,[r13+XHCI_HID_LENGTH]
        xor     r12d,r12d
        ; R12D holds the required report bit for Boot-capable interfaces.
        cmp     word [rsi+6],0x0201
        jne     .keyboard
        cmp     r14d,3
        setae   r12b
        jmp     .profile
.keyboard:
        cmp     word [rsi+6],0x0101
        jne     .profile
        cmp     r14d,8
        jb      .profile
        mov     r12d,4
.profile:
        test    edi,edi
        jnz     .configure
        test    r12d,r12d
        jz      .bad
.configure:
        cmp     byte [rbp+usb1_configured],0
        jne     .idle
        movzx   ecx,byte [rbp+usb1_config+5]
        test    ecx,ecx
        jz      .bad
        shl     ecx,16
        or      ecx,USB_SET_CONFIG
        call    usb12_control
        test    eax,eax
        jnz     .bad
        mov     byte [rbp+usb1_configured],1
.idle:
        mov     ecx,ebx
        shl     rcx,32
        or      rcx,USB_SET_IDLE
        call    usb12_control
        cmp     eax,XHCI_TRANSFER_STALL
        je      .descriptor
        test    eax,eax
        jnz     .bad
.descriptor:
        xor     esi,esi
        test    edi,edi
        jz      .boot
        mov     ecx,edi
        shl     rcx,48
        mov     eax,ebx
        shl     rax,32
        or      rcx,rax
        or      rcx,0x22000681
        call    usb12_control
        test    eax,eax
        jnz     .boot
        mov     rsi,r15
        mov     ecx,edi
        sub     ecx,edx
        jbe     .boot_only
        mov     r8d,r14d
        call    xhci_mouse_report_layout
        cmp     r12d,1
        jne     .layout
        test    eax,8                   ; auxiliary buttons without X/Y
        jnz     .boot_only
.layout:
        and     eax,7
        mov     esi,eax
        jz      .boot
        test    r12d,r12d
        jz      .save
        test    esi,r12d
        jz      .boot_only
.save:
        lea     rcx,[usb1_keys]
        mov     rax,r13
        sub     rax,rcx
        xor     edx,edx
        mov     ecx,XHCI_HID_ENDPOINT_SIZE
        div     ecx
        lea     r8,[usb1_layout_mapped]
        lea     r8,[r8+rax*4]
        imul    eax,XHCI_LAYOUT_STRIDE
        mov     rcx,USB1_LAYOUT_BASE
        add     rcx,rax
        mov     [r13+USB1_KEY_BANK],rcx
        call    usb_save_report_layout
        test    eax,eax
        jnz     .boot_only
        test    r12d,r12d
        jz      .report                 ; report-only devices have no SET_PROTOCOL
        test    esi,3
        jnz     .extended
        push    rsi
        sub     rsp,8
        lea     rdi,[xhci_report_scratch]
        call    hid_keyboard_extended
        add     rsp,8
        pop     rsi
        test    eax,eax
        jz      .boot
.extended:
        mov     ecx,ebx
        shl     rcx,32
        or      rcx,USB_SET_BOOT or (1 shl 16)
        call    usb12_control
        test    eax,eax
        jz      .report
        cmp     eax,XHCI_TRANSFER_STALL
        jne     .bad
        jmp     .boot
.boot_only:
        xor     esi,esi
.boot:
        test    r12d,r12d
        jz      .bad
        mov     ecx,ebx
        shl     rcx,32
        or      rcx,USB_SET_BOOT
        call    usb12_control
        test    eax,eax
        jz      .fixed
        cmp     eax,XHCI_TRANSFER_STALL
        jne     .bad
        test    esi,esi                 ; default report mode after reset
        jz      .bad
.report:
        mov     eax,esi
        jmp     .out
.fixed:
        mov     eax,8
        cmp     r12d,1
        jne     .length
        mov     byte [r13+XHCI_HID_POINTER],1
        ; Some Boot devices append optional bytes. Match xHCI's cap
        ; without requesting more than this interrupt endpoint can send.
        cmp     eax,r14d
        cmova   eax,r14d
.length:
        mov     [r13+XHCI_HID_LENGTH],eax
        xor     eax,eax
        jmp     .out
.bad:
        mov     eax,-1
.out:
        input_leave
        ret

; R12 endpoint, CL lock state, RDX control bounce page. SET_REPORT
; includes the report ID in wValue and the payload for numbered reports.
usb1_keyboard_leds:
        input_enter
        mov     eax,1
        cmp     dword [r12+XHCI_HID_LAYOUT],0
        jne     .numbered
        mov     [rdx],cl
        jmp     .submit
.numbered:
        mov     rdi,[r12+USB1_KEY_BANK]
        mov     esi,ecx
        call    usb_keyboard_led_report
        test    eax,eax
        jz      .unsupported
.submit:
        mov     ecx,[r12+KBD_IFACE]
        shl     rcx,32
        movzx   edx,al
        shl     rdx,48
        or      rcx,rdx
        and     eax,0xff00
        shl     eax,8
        or      rcx,0x02000921
        or      rcx,rax
        call    usb12_control
        jmp     .out
.unsupported:
        mov     eax,-1
.out:
        input_leave
        ret
