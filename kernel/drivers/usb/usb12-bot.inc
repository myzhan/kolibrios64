; Directly addressed USB 1.x / 2.0 root-port devices. Reuse the space
; reserved for xHCI transfer rings, which these controllers never access.
USB12_EHCI = 1
USB12_UHCI = 2
USB12_OHCI = 3
virtual at usb_bot_rings
usb12_port       rq 1
usb12_due        rq 1
usb12_toggle     rd 2
usb12_addr       rd 1
usb12_phase      rb 1
usb12_ep0        rb 1
align 8
usb12_host       rq 1
usb1_parent      rq 1           ; 0 for root ports
usb1_number      rd 1           ; one-based downstream port
usb1_address     rd 1           ; fixed address outside the root port range
usb1_depth       rb 1
usb1_hub_ports   rb 1
usb1_retries     rb 1
usb1_reset_polls rb 1
usb1_low_speed   rb 1
align 8
usb1_keyboard    rq 1           ; active HID interfaces
usb1_hid_mask    rd 1           ; interrupt IN endpoints claimed on this device
usb1_configured  rb 1
usb1_config      rb 4096        ; preserve descriptors during EP0 requests
assert $ <= usb_bot_data
end virtual

usb12_control:
        cmp     byte [rbp+usb_bot_transport],USB12_OHCI
        je      ohci_control
        cmp     byte [rbp+usb_bot_transport],USB12_UHCI
        je      uhci_control
        jmp     ehci_control

usb12_clear_halt:
        input_enter
        mov     ebx,ecx
        imul    eax,ebx,USB_BULK_PIPE_SIZE
        mov     ecx,dword [rbp+usb_bot_pipes+rax+USB_BULK_DCI]
        shr     ecx,1
        test    ebx,ebx
        jz      .request
        or      ecx,0x80
.request:
        shl     rcx,32
        or      rcx,0x0102
        call    usb12_control
        test    eax,eax
        jnz     .out
        lea     rdx,[rbp+usb12_toggle]
        mov     dword [rdx+rbx*4],0
.out:
        input_leave
        ret

usb12_reset_recovery:
        sub     rsp,40
        mov     ecx,[rbp+usb_bot_interface]
        shl     rcx,32
        or      rcx,USB_BOT_RESET
        call    usb12_control
        test    eax,eax
        jnz     .out
        mov     ecx,1
        call    usb12_clear_halt
        test    eax,eax
        jnz     .out
        xor     ecx,ecx
        call    usb12_clear_halt
.out:
        add     rsp,40
        ret

; RBP port record, R12D bus address,
; R15 controller descriptor buffer. Return count of registered LUNs.
usb12_enumerate:
        input_enter
        mov     byte [rbp+usb12_ep0],8
        mov     dword [rbp+usb12_addr],0
        mov     ecx,r12d
        shl     ecx,16
        or      ecx,0x500
        call    usb12_control
        test    eax,eax
        jnz     .bad
        mov     ecx,2
        call    xhci_delay_ms
        mov     [rbp+usb12_addr],r12d
        cmp     byte [rbp+usb_bot_transport],USB12_EHCI
        je      .device
        ; Learn the EP0 packet size before asking for all 18 bytes.
        mov     rcx,0x0008000001000680
        call    usb12_control
        test    eax,eax
        jnz     .bad
        movzx   eax,byte [r15+7]
        cmp     eax,8
        jb      .bad
        cmp     eax,64
        ja      .bad
        lea     edx,[rax-1]
        test    eax,edx
        jnz     .bad
        cmp     byte [rbp+usb1_low_speed],0
        je      .packet_ok
        cmp     al,8
        jne     .bad
.packet_ok:
        mov     [rbp+usb12_ep0],al
.device:
        mov     rcx,0x0012000001000680
        call    usb12_control
        test    eax,eax
        jnz     .bad
        cmp     word [r15],0x0112
        jne     .bad
        movzx   r13d,byte [r15+4]
        mov     al,64
        cmp     byte [rbp+usb_bot_transport],USB12_EHCI
        je      .ep0
        mov     al,[rbp+usb12_ep0]
.ep0:
        cmp     byte [r15+7],al
        jne     .bad
        mov     rcx,0x0009000002000680
        call    usb12_control
        test    eax,eax
        jnz     .bad
        movzx   edi,word [r15+2]
        cmp     edi,9
        jb      .bad
        cmp     edi,4096
        ja      .bad
        mov     ecx,edi
        shl     rcx,48
        or      rcx,0x02000680
        call    usb12_control
        test    eax,eax
        jnz     .bad
        lea     r11,[r15]
        call    usb_validate_config
        test    eax,eax
        jnz     .bad
        cmp     byte [rbp+usb_bot_transport],USB12_EHCI
        je      .class
        call    usb1_keyboard_bind
        cmp     qword [rbp+usb1_keyboard],0
        jne     .no_luns
        cmp     byte [rbp+usb1_low_speed],0
        jne     .bad
.class:
        cmp     r13d,9                 ; hub device class
        jne     .storage
        cmp     byte [rbp+usb_bot_transport],USB12_EHCI
        je      .bad                    ; no EHCI split transactions here
        call    usb1_hub_bind
        mov     edi,eax                 ; may have no disks yet
        jmp     .done
.storage:
        lea     rcx,[rbp+usb_bot_pipes]
        mov     edx,0x500608
        mov     r8d,0xffffff
        mov     r9d,-1
        lea     r11,[r15]
        call    usb_bulk_find_interface
        test    eax,eax
        jnz     .bad
        lea     rsi,[rbp+usb_bot_pipes]
        mov     ecx,2
.packet:
        mov     eax,[rsi+USB_BULK_PACKET]
        cmp     byte [rbp+usb_bot_transport],USB12_EHCI
        jne     .full
        cmp     eax,512
        jne     .bad
        jmp     .next_pipe
.full:
        cmp     eax,8
        jb      .bad
        cmp     eax,64
        ja      .bad
        lea     ebx,[rax-1]
        test    eax,ebx
        jnz     .bad
.next_pipe:
        add     rsi,USB_BULK_PIPE_SIZE
        loop    .packet
        mov     [rbp+usb_bot_interface],edx
        movzx   ecx,byte [r15+5]
        test    ecx,ecx
        jz      .bad
        shl     ecx,16
        or      ecx,USB_SET_CONFIG
        call    usb12_control
        test    eax,eax
        jnz     .bad
        mov     qword [rbp+usb12_toggle],0
        mov     ecx,[rbp+usb_bot_interface]
        shl     rcx,32
        mov     rax,USB_BOT_GET_MAX_LUN
        or      rcx,rax
        call    usb12_control
        xor     esi,esi
        cmp     eax,XHCI_TRANSFER_STALL
        je      .probe
        test    eax,eax
        jnz     .bad
        movzx   esi,byte [r15]
        cmp     esi,USB_BOT_MAX_LUN
        ja      .bad
.probe:
        mov     [rbp+usb_bot_slot],r12d
        mov     byte [rbp+usb_bot_lun],0
        xor     edi,edi
.lun:
        call    usb_bot_probe_unit
        test    eax,eax
        jnz     .next
        inc     edi
.next:
        cmp     dword [rbp+usb_bot_slot],0
        je      .bad
        inc     byte [rbp+usb_bot_lun]
        cmp     [rbp+usb_bot_lun],sil
        jbe     .lun
        test    edi,edi
        jnz     .done
        mov     dword [rbp+usb_bot_slot],0
.bad:
.no_luns:
        xor     edi,edi
.done:
        mov     eax,edi
        input_leave
        ret
