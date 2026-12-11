; CDC-ACM asynchronous serial using the default data alternate setting.
ACM_SET_LINE_CODING = 0x2021
ACM_SET_LINE_STATE = 0x2221
ACM_LINE_CODING_BYTES = 7
ACM_DTR_RTS = 3

usb_acm_attach:
        input_enter
        lea     r12,[usb_serial_acm]
        cmp     dword [r12+usb_serial_ring_owner],0
        jne     .unmatched
        movzx   ebp,byte [xhci_descriptor+5]
        test    ebp,ebp
        jz      .unmatched
        mov     rcx,r12
        call    usb_acm_find
        test    eax,eax
        jnz     .unmatched
        mov     ecx,ebp
        shl     ecx,16
        or      ecx,USB_SET_CONFIG
        mov     r8d,r15d
        call    xhci_control_request
        test    eax,eax
        jnz     .failed
        mov     rcx,r12
        call    usb_serial_configure_pipes
        test    eax,eax
        jnz     .failed
        mov     rcx,r12
        call    usb_serial_publish
        xor     eax,eax
        jmp     .out
.unmatched:
        mov     eax,1
        jmp     .out
.failed:
        mov     eax,-1
.out:
        input_leave
        ret

; Use the Union descriptor to bind a communications interface to its own
; bulk pair. Skip vendor protocol 0xff (used by RNDIS) and other subclasses.
usb_acm_find:
        input_enter
        mov     r12,rcx
        lea     rsi,[xhci_descriptor+9]
        movzx   eax,word [xhci_descriptor+2]
        lea     rdi,[rsi+rax-9]
        mov     ebp,-1
.next:
        cmp     rsi,rdi
        jae     .unmatched
        movzx   ebx,byte [rsi]
        cmp     byte [rsi+1],USB_DESCRIPTOR_INTERFACE
        jne     .functional
        mov     ebp,-1
        cmp     byte [rsi+3],0
        jne     .advance
        cmp     word [rsi+5],0x0202    ; Communications / Abstract Control Model
        jne     .advance
        cmp     byte [rsi+7],2         ; original protocols 0, 1 or 2
        ja      .advance
        movzx   ebp,byte [rsi+2]
        jmp     .advance
.functional:
        cmp     ebp,-1
        je      .advance
        cmp     ebx,5
        jb      .advance
        cmp     word [rsi+1],0x0624    ; class-specific Interface, Union
        jne     .advance
        cmp     [rsi+3],bpl
        jne     .advance
        movzx   r9d,byte [rsi+4]        ; interface, alternate 0
        lea     rcx,[r12+usb_serial_pipes]
        mov     edx,0x0a
        mov     r8d,0xff
        call    xhci_bulk_find_interface
        test    eax,eax
        jz      .found
.advance:
        add     rsi,rbx
        jmp     .next
.unmatched:
        mov     eax,1
        jmp     .out
.found:
        mov     [r12+usb_serial_control_iface],ebp
.out:
        input_leave
        ret

; RCX = device, EDX = baud, R8D = native 16550 framing.
usb_acm_program:
        mov     [xhci_descriptor],edx
        mov     eax,r8d
        and     eax,3
        add     eax,5
        mov     [xhci_descriptor+6],al
        xor     edx,edx
        test    r8b,SERIAL_EXTRA_STOP
        jz      .stop
        mov     dl,2
        cmp     al,5
        jne     .stop
        mov     dl,1
.stop:
        mov     [xhci_descriptor+4],dl
        xor     eax,eax
        test    r8b,SERIAL_PARITY_ODD
        jz      .parity
        mov     eax,r8d
        shr     eax,4
        and     eax,3
        inc     eax
.parity:
        mov     [xhci_descriptor+5],al
        mov     edx,[rcx+usb_serial_control_iface]
        shl     rdx,32
        mov     rax,(ACM_LINE_CODING_BYTES shl 48) or ACM_SET_LINE_CODING
        or      rdx,rax
        jmp     usb_serial_control

usb_acm_begin:
        input_enter
        mov     r12,rcx
        call    usb_acm_program
        test    eax,eax
        jnz     .out
        mov     rcx,r12
        mov     edx,ACM_SET_LINE_STATE or (ACM_DTR_RTS shl 16)
        call    usb_acm_line_state
.out:
        input_leave
        ret

usb_acm_end:
        mov     edx,ACM_SET_LINE_STATE
usb_acm_line_state:
        mov     eax,[rcx+usb_serial_control_iface]
        shl     rax,32
        or      rdx,rax
        jmp     usb_serial_control
