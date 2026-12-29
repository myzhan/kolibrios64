; UHCI interrupt queues follow drivers/usb/uhci.asm: 1,2,4,8,16,32 ms,
; followed by the asynchronous control/bulk QH. Horizontal links remain
; immutable while running. A bound HID interface owns one vertical TD.
UHCI_LS = 1 shl 26
USB1_LEVELS = 6
USB1_PERIOD_SLOTS = 8
USB1_INTR_BYTES = 128
USB1_INTR_TD = 16
USB1_INTR_REPORT = 64
USB1_INTR_LENGTH = 32
USB1_INTR_OWNER = 40
USB1_INTR_PHYS = 48
USB1_KEY_PORT = 0
USB1_KEY_QUEUE = 8
USB1_KEY_RETRIES = 16
USB1_KEY_TYPING = 17
USB1_KEY_BANK = 24

; R13 host. Each level leads to the next shorter period.
uhci_periodic_init:
        input_enter
        mov     ebx,[r13+uhci_dma]
        lea     edx,[rbx+uhci_qh+2]
        lea     rdi,[r13+uhci_periodic]
        lea     eax,[rbx+uhci_periodic]
        mov     ecx,USB1_LEVELS*USB1_PERIOD_SLOTS
.link:
        mov     [rdi],edx
        mov     dword [rdi+4],1
        mov     [rdi+USB1_INTR_PHYS],eax
        lea     edx,[rax+2]
        add     eax,USB1_INTR_BYTES
        add     rdi,USB1_INTR_BYTES
        loop    .link
        xor     ecx,ecx
.frame:
        mov     eax,ecx
        or      eax,1 shl (USB1_LEVELS-1)
        bsf     eax,eax
        inc     eax
        imul    eax,USB1_PERIOD_SLOTS*USB1_INTR_BYTES
        lea     eax,[rbx+rax+uhci_periodic-USB1_INTR_BYTES+2]
        mov     [r13+uhci_frames+rcx*4],eax
        inc     ecx
        cmp     ecx,1024
        jb      .frame
        input_leave
        ret

; R15 validated configuration, EDI size, R12D assigned address. Save a
; copy because GET_DESCRIPTOR on EP0 overwrites the host bounce page.
usb1_keyboard_bind:
        input_enter
        mov     dword [rbp+usb1_hid_mask],0
        mov     byte [rbp+usb1_configured],0
        mov     ecx,edi
        mov     rsi,r15
        lea     rdi,[rbp+usb1_config]
        rep movsb
        lea     rsi,[rbp+usb1_config+9]
        xor     ebx,ebx
.scan:
        cmp     rsi,rdi
        jae     .finish
        movzx   ecx,byte [rsi]
        cmp     byte [rsi+1],4
        jne     .child
        xor     ebx,ebx
        xor     r13d,r13d
        cmp     byte [rsi+3],0
        jne     .next
        cmp     byte [rsi+5],3
        jne     .next
        mov     rbx,rsi
        jmp     .next
.child:
        test    rbx,rbx
        jz      .next
        cmp     byte [rsi+1],0x21
        jne     .endpoint
        cmp     ecx,9
        jb      .next
        movzx   edx,byte [rsi+5]
        lea     eax,[rdx+rdx*2+6]
        cmp     eax,ecx
        ja      .next
        lea     r8,[rsi+6]
.descriptor:
        test    edx,edx
        jz      .next
        cmp     byte [r8],0x22
        je      .length
        add     r8,3
        dec     edx
        jmp     .descriptor
.length:
        movzx   eax,word [r8+1]
        cmp     eax,4096
        ja      .next
        mov     r13d,eax
        jmp     .next
.endpoint:
        cmp     byte [rsi+1],5
        jne     .next
        cmp     ecx,7
        jb      .next
        movzx   eax,byte [rsi+2]
        sub     eax,0x81
        cmp     eax,14
        ja      .next
        bt      [rbp+usb1_hid_mask],eax
        jc      .next
        cmp     byte [rsi+3],3
        jne     .next
        movzx   edx,word [rsi+4]
        test    edx,edx
        jz      .next
        cmp     edx,64
        ja      .next
        cmp     byte [rbp+usb1_low_speed],0
        je      .add
        cmp     edx,8
        ja      .next
.add:
        call    usb1_keyboard_add
        movzx   ecx,byte [rsi]
        xor     ebx,ebx
.next:
        add     rsi,rcx
        jmp     .scan
.finish:
        cmp     byte [rbp+usb1_configured],0
        je      .out
        lea     rsi,[rbp+usb1_config]
        movzx   ecx,word [rsi+2]
        mov     rdi,r15
        rep movsb
.out:
        input_leave
        ret

; RBX interface, RSI interrupt endpoint, R13D report descriptor length.
usb1_keyboard_add:
        input_enter
        mov     edi,r13d
        mov     [rsp+32],eax
        mov     [rsp+36],edx
        movzx   eax,byte [rsi+6]
        bsr     eax,eax
        jz      .out
        mov     ecx,USB1_LEVELS-1
        cmp     eax,ecx
        cmova   eax,ecx
        imul    eax,USB1_PERIOD_SLOTS*USB1_INTR_BYTES
        mov     r14,[rbp+usb12_host]
        cmp     byte [rbp+usb_bot_transport],USB12_OHCI
        je      .ohci
        lea     r14,[r14+rax+uhci_periodic]
        jmp     .slots
.ohci:
        lea     r14,[r14+rax+ohci_periodic]
.slots:
        mov     ecx,USB1_PERIOD_SLOTS
.slot:
        cmp     qword [r14+USB1_INTR_OWNER],0
        je      .free
        add     r14,USB1_INTR_BYTES
        loop    .slot
        jmp     .out
.free:
        lea     r13,[usb1_keys]
        mov     ecx,USB1_KEY_LIMIT
.key:
        cmp     qword [r13+USB1_KEY_PORT],0
        je      .configure
        add     r13,XHCI_HID_ENDPOINT_SIZE
        loop    .key
        jmp     .out
.configure:
        mov     rsi,rbx
        movzx   ebx,byte [rsi+2]
        mov     eax,[rsp+36]
        mov     [r13+XHCI_HID_LENGTH],eax
        call    usb1_hid_protocol
        test    eax,eax
        js      .out
        mov     [r13+XHCI_HID_LAYOUT],eax
        test    eax,1
        jz      .profile
        mov     byte [r13+XHCI_HID_POINTER],1
.profile:
        cmp     byte [r13+XHCI_HID_POINTER],0
        je      .keys
        inc     dword [usb1_pointer_count]
        jmp     .report_keys
.keys:
        test    eax,eax
        jz      .typing
.report_keys:
        test    eax,4
        jnz     .typing
        mov     byte [r13+KBD_LED_FAILED],1
        jmp     .publish
.typing:
        mov     byte [r13+USB1_KEY_TYPING],1
        inc     dword [usb1_typing_count]
.publish:
        mov     [r13+USB1_KEY_PORT],rbp
        mov     [r13+USB1_KEY_QUEUE],r14
        mov     [r13+KBD_IFACE],ebx
        mov     byte [r13+KBD_LED_SENT],0xff
        mov     byte [r13+KBD_LED_NEXT],0
        inc     qword [rbp+usb1_keyboard]
        mov     [rbp+usb_bot_slot],r12d
        mov     [r14+USB1_INTR_OWNER],r13
        mov     eax,[rsp+32]
        bts     [rbp+usb1_hid_mask],eax
        inc     eax
        shl     eax,7
        or      eax,r12d
        mov     edx,[r13+XHCI_HID_LENGTH]
        mov     [r14+USB1_INTR_LENGTH],edx
        cmp     byte [rbp+usb_bot_transport],USB12_OHCI
        jne     .uhci
        shl     edx,16
        or      eax,edx
        cmp     byte [rbp+usb1_low_speed],0
        je      .full
        or      eax,1 shl 13
.full:
        mov     [r14+OHCI_INTR_FLAGS],eax
        mov     dword [r14+8],0
        call    ohci_keyboard_arm
        jmp     .bound
.uhci:
        shl     eax,8
        or      eax,UHCI_IN_PID
        dec     edx
        shl     edx,21
        or      eax,edx
        mov     dword [r14+USB1_INTR_TD],1
        mov     [r14+USB1_INTR_TD+8],eax
        mov     eax,[r14+USB1_INTR_PHYS]
        add     eax,USB1_INTR_REPORT
        mov     [r14+USB1_INTR_TD+12],eax
        call    uhci_keyboard_arm
.bound:
        inc     dword [usb1_key_count]
        call    xhci_merge_devices
.out:
        input_leave
        ret

uhci_keyboard_arm:
        mov     eax,0x188007ff
        cmp     byte [rbp+usb1_low_speed],0
        je      .publish
        or      eax,UHCI_LS
.publish:
        mov     [r14+USB1_INTR_TD+4],eax
        mov     eax,[r14+USB1_INTR_PHYS]
        add     eax,USB1_INTR_TD
        mfence
        mov     [r14+4],eax
        ret

; Cancel the QH before releasing key ownership. The DMA region is pinned,
; and the slot cannot be reused until a controller frame has elapsed.
usb1_keyboard_disconnect:
        input_enter
        lea     r12,[usb1_keys]
        mov     edi,USB1_KEY_LIMIT
.next:
        cmp     [r12+USB1_KEY_PORT],rbp
        jne     .skip
        call    usb1_keyboard_remove
.skip:
        add     r12,XHCI_HID_ENDPOINT_SIZE
        dec     edi
        jnz     .next
        input_leave
        ret

usb1_keyboard_remove:
        input_enter
        mov     r14,[r12+USB1_KEY_QUEUE]
        cmp     byte [rbp+usb_bot_transport],USB12_OHCI
        jne     .uhci
        call    ohci_keyboard_retire
        jmp     .release
.uhci:
        mov     dword [r14+4],1
        mfence
        mov     r13,[rbp+usb12_host]
        mov     edx,[r13+uhci_base]
        add     edx,6
        in      ax,dx
        mov     bx,ax
        mov     ecx,2
        call    xhci_delay_ms
        mov     edx,[r13+uhci_base]
        add     edx,6
        in      ax,dx
        cmp     ax,bx
        je      .release
        mov     qword [r14+USB1_INTR_OWNER],0
.release:
        mov     r8,[r12+USB1_KEY_BANK]
        call    usb_hid_release_input
        cmp     byte [r12+XHCI_HID_POINTER],0
        je      .keys
        dec     dword [usb1_pointer_count]
.keys:
        cmp     byte [r12+USB1_KEY_TYPING],0
        je      .clear
        dec     dword [usb1_typing_count]
.clear:
        mov     rdi,r12
        mov     ecx,XHCI_HID_ENDPOINT_SIZE/8
        xor     eax,eax
        rep stosq
        dec     qword [rbp+usb1_keyboard]
        jnz     .remain
        mov     [rbp+usb_bot_slot],eax
.remain:
        dec     dword [usb1_key_count]
        call    xhci_merge_devices
        input_leave
        ret

; RSI = OHCI controller with periodic completions only. A hub status
; request or disk transfer still owns the synchronous TD and DoneHead.
; Only decode successful packets already retired by ohci_drain_done.
; No LED control, stall recovery, repeats or disconnects in this path.
usb1_ohci_pending:
        input_enter
        mov     r13,rsi
        jmp     usb1_keyboard_poll.start

usb1_keyboard_poll:
        cmp     dword [usb1_key_count],0
        je      .return
        input_enter
        xor     r13d,r13d
.start:
        lea     r12,[usb1_keys]
        mov     edi,USB1_KEY_LIMIT
.next:
        mov     rbp,[r12+USB1_KEY_PORT]
        test    rbp,rbp
        jz      .advance
        mov     r14,[r12+USB1_KEY_QUEUE]
        test    r13,r13
        jz      .poll
        cmp     r13,[rbp+usb12_host]
        jne     .advance
        cmp     byte [r14+OHCI_INTR_DONE],0
        je      .advance
        test    dword [r14+USB1_INTR_TD],0xf0000000
        jnz     .advance
        jmp     .retired
.poll:
        cmp     byte [rbp+usb_bot_transport],USB12_OHCI
        jne     .uhci
        mov     rsi,[rbp+usb12_host]
        call    ohci_drain_done
        test    eax,eax
        js      .drop
        cmp     byte [r14+OHCI_INTR_DONE],0
        je      .repeat
.retired:
        mov     dword [r14],0x4000
        mfence
        mov     eax,[r14+USB1_INTR_TD]
        shr     eax,28
        jnz     .ohci_fault
        mov     byte [r12+USB1_KEY_RETRIES],0
        mov     edx,[r14+USB1_INTR_LENGTH]
        mov     eax,[r14+USB1_INTR_TD+4]
        test    eax,eax
        jz      .report
        sub     eax,[r14+USB1_INTR_PHYS]
        sub     eax,USB1_INTR_REPORT
        mov     edx,eax
        jmp     .report
.ohci_fault:
        cmp     eax,4
        sete    al
        movzx   eax,al
        shl     eax,22
        jmp     .retry
.uhci:
        mov     eax,[r14+USB1_INTR_TD+4]
        test    eax,UHCI_ACTIVE
        jnz     .repeat
        lfence
        test    eax,0x760000
        jnz     .fault
        test    dword [r14+4],1
        jz      .repeat
        xor     dword [r14+USB1_INTR_TD+8],UHCI_DATA1
        mov     byte [r12+USB1_KEY_RETRIES],0
        lea     edx,[rax+1]
        and     edx,0x7ff
.report:
        test    edx,edx
        jz      .arm
        cmp     edx,[r14+USB1_INTR_LENGTH]
        ja      .arm
        lea     rcx,[r14+USB1_INTR_REPORT]
        cmp     dword [r12+XHCI_HID_LAYOUT],0
        jne     .decode
        cmp     byte [r12+XHCI_HID_POINTER],0
        je      .boot_keys
        call    usb_boot_pointer
        jmp     .arm
.boot_keys:
        cmp     edx,8
        jne     .arm
        call    xhci_boot_keyboard
        jmp     .arm
.decode:
        test    dword [r12+XHCI_HID_LAYOUT],2
        jz      .keys
        mov     r8,[r12+USB1_KEY_BANK]
        call    usb_consumer_report
.keys:
        test    dword [r12+XHCI_HID_LAYOUT],4
        jz      .pointer
        mov     r8,[r12+USB1_KEY_BANK]
        call    usb_keyboard_report
.pointer:
        test    dword [r12+XHCI_HID_LAYOUT],1
        jz      .arm
        mov     r8,[r12+USB1_KEY_BANK]
        call    usb_pointer_report
.arm:
        cmp     byte [rbp+usb_bot_transport],USB12_OHCI
        jne     .arm_uhci
        call    ohci_keyboard_arm
        jmp     .repeat
.arm_uhci:
        call    uhci_keyboard_arm
.repeat:
        test    r13,r13
        jnz     .advance
        call    usb_keyboard_repeat
        cmp     byte [r12+KBD_LED_FAILED],0
        jne     .advance
        call    usb_keyboard_led_value
        je      .advance
        mov     [r12+KBD_LED_DATA],cl
        mov     rax,[rbp+usb12_host]
        cmp     byte [rbp+usb_bot_transport],USB12_OHCI
        je      .led_ohci
        cmp     byte [rax+uhci_failed],0
        jne     .drop
        lea     rdx,[rax+uhci_buffer]
        jmp     .led_send
.led_ohci:
        cmp     byte [rax+ohci_failed],0
        jne     .drop
        lea     rdx,[rax+ohci_buffer]
.led_send:
        call    usb1_keyboard_leds
        test    eax,eax
        jnz     .led_failed
        cmp     byte [r12+KBD_LED_NEXT],0
        jne     .advance
        mov     al,[r12+KBD_LED_DATA]
        mov     [r12+KBD_LED_SENT],al
        jmp     .advance
.led_failed:
        mov     byte [r12+KBD_LED_FAILED],1
        jmp     .advance
.fault:
        mov     dword [r14+4],1
        mfence
.retry:
        ; An input error can hide the release of a key or modifier. Reset
        ; all report IDs owned by this endpoint before rearming the TD.
        mov     ebx,eax
        mov     r8,[r12+USB1_KEY_BANK]
        call    usb_hid_release_input
        mov     eax,ebx
        inc     byte [r12+USB1_KEY_RETRIES]
        cmp     byte [r12+USB1_KEY_RETRIES],3
        jae     .drop
        test    eax,1 shl 22
        jz      .arm
        cmp     byte [rbp+usb_bot_transport],USB12_OHCI
        jne     .clear_uhci
        mov     ecx,[r14+OHCI_INTR_FLAGS]
        shr     ecx,7
        mov     dword [r14+8],0
        jmp     .clear
.clear_uhci:
        mov     ecx,[r14+USB1_INTR_TD+8]
        shr     ecx,15
        and     dword [r14+USB1_INTR_TD+8],not UHCI_DATA1
.clear:
        and     ecx,15
        or      ecx,0x80
        shl     rcx,32
        or      rcx,0x0102
        call    usb12_control
        test    eax,eax
        jnz     .drop
        jmp     .arm
.drop:
        call    usb1_keyboard_remove
.advance:
        add     r12,XHCI_HID_ENDPOINT_SIZE
        dec     edi
        jnz     .next
        input_leave
.return:
        ret
