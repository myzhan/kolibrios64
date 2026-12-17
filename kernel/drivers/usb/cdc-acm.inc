; CDC-ACM asynchronous serial using the default data alternate setting.
ACM_SET_LINE_CODING = 0x2021
ACM_SET_LINE_STATE = 0x2221
ACM_SEND_BREAK = 0x2321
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
        lea     rcx,[usb_acm_notify_pipe]
        mov     edx,[r12+usb_serial_control_iface]
        call    usb_cdc_notify_find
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
        lea     rcx,[usb_acm_notify_pipe]
        mov     edx,dword [r12+usb_serial_pipes+USB_BULK_PIPE_SIZE+USB_BULK_DCI]
        lea     r8,[usb_acm_notify_ring]
        call    usb_cdc_notify_configure
        mov     qword [usb_acm_notify_trb],0
        mov     byte [usb_acm_tail],0
        mov     dword [usb_acm_modem],SERIAL_AGAIN
        mov     byte [usb_acm_outputs],0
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
        mov     edx,ACM_DTR_RTS
        call    usb_acm_line_state
.out:
        input_leave
        ret

usb_acm_break:
        mov     r8d,ACM_SEND_BREAK
        test    edx,edx
        jz      .submit
        or      r8d,0xffff0000          ; hold until explicitly released
.submit:
        jmp     usb_serial_break_request

usb_acm_end:
        cmp     byte [rcx+usb_serial_break_active],0
        je      .lines
        sub     rsp,40
        mov     [rsp+32],rcx
        xor     edx,edx
        call    usb_acm_break
        mov     rcx,[rsp+32]
        add     rsp,40
        test    eax,eax
        jnz     .failed
.lines:
        xor     edx,edx
        jmp     usb_acm_line_state
.failed:
        ret

; CDC writes both lines together. Preserve the unmasked line from the
; last acknowledged request, even if a later control transfer stalls.
usb_acm_set_modem:
        movzx   eax,byte [usb_acm_outputs]
        xor     edx,eax
        and     edx,r8d
        xor     edx,eax
usb_acm_line_state:
        sub     rsp,40
        mov     [rsp+32],dl
        shl     edx,16
        or      edx,ACM_SET_LINE_STATE
        mov     eax,[rcx+usb_serial_control_iface]
        shl     rax,32
        or      rdx,rax
        call    usb_serial_control_optional
        test    eax,eax
        jnz     .out
        mov     dl,[rsp+32]
        mov     [usb_acm_outputs],dl
.out:
        add     rsp,40
        ret

usb_acm_get_modem:
        mov     eax,APP_EINVAL
        cmp     dword [usb_acm_notify_pipe+USB_BULK_DCI],0
        je      .out
        mov     eax,[usb_acm_modem]
.out:
        ret

; Listen throughout the slot lifetime. A device can report carrier only
; once on configuration, before the first application opens COM6.
usb_acm_notify_poll:
        mov     r8d,[usb_serial_acm+usb_serial_slot]
        test    r8d,r8d
        jz      .idle
        cmp     dword [usb_acm_notify_pipe+USB_BULK_DCI],0
        je      .idle
        cmp     qword [usb_acm_notify_trb],0
        jne     .idle
        sub     rsp,40
        cmp     byte [usb_acm_notify_pipe+CDC_NOTIFY_FAULT],0
        je      .submit
        lea     rcx,[usb_acm_notify_pipe]
        lea     rdx,[usb_serial_acm+usb_serial_slot]
        mov     r8,[usb_serial_acm+usb_serial_control_dev]
        lea     r9,[usb_serial_acm+usb_serial_control_index]
        lea     r10,[usb_acm_notify_ring]
        call    usb_cdc_notify_recover
        test    eax,eax
        jnz     .done
        mov     r8d,[usb_serial_acm+usb_serial_slot]
.submit:
        lea     rcx,[usb_acm_notify_data]
        mov     edx,[usb_acm_notify_pipe+USB_BULK_PACKET]
        lea     r9,[usb_acm_notify_pipe]
        lea     r10,[usb_acm_notify_ring]
        call    xhci_bulk_submit
        mov     [usb_acm_notify_trb],rdx
.done:
        add     rsp,40
.idle:
        ret

; SERIAL_STATE (0x20) may span an 8-byte header and a separate bitmap.
; Ignore stale completions and unrelated notifications on this interface.
usb_acm_notify_event:
        test    rdx,rdx
        jz      .out
        cmp     rdx,[usb_acm_notify_trb]
        jne     .out
        mov     qword [usb_acm_notify_trb],0
        mov     eax,r8d
        shr     eax,24
        cmp     eax,XHCI_TRB_SUCCESS
        je      .length
        cmp     eax,XHCI_TRB_SHORT
        jne     .failed
.length:
        mov     byte [usb_acm_notify_pipe+CDC_NOTIFY_RETRIED],0
        and     r8d,0xffffff
        mov     edx,[usb_acm_notify_pipe+USB_BULK_PACKET]
        sub     edx,r8d
        jb      .clear
        lea     rcx,[usb_acm_notify_data]
        xor     eax,eax
        xchg    al,[usb_acm_tail]
        test    eax,eax
        jz      .header
        cmp     edx,eax
        jne     .header
        cmp     eax,2
        je      .bitmap
        movzx   ecx,byte [usb_acm_low]
        jmp     .signals
.header:
        cmp     edx,8
        jb      .out
        cmp     dword [rcx],0x000020a1
        jne     .out
        movzx   eax,word [rcx+4]
        cmp     eax,[usb_serial_acm+usb_serial_control_iface]
        jne     .out
        cmp     word [rcx+6],2
        jne     .out
        cmp     edx,10
        je      .whole
        ja      .out
        test    r8d,r8d
        jnz     .out
        mov     byte [usb_acm_tail],2
        cmp     edx,8
        je      .out
        mov     al,[rcx+8]
        mov     [usb_acm_low],al
        mov     byte [usb_acm_tail],1
        ret
.whole:
        add     rcx,8
.bitmap:
        movzx   ecx,word [rcx]
.signals:
        ; DCD, DSR and ring become the corresponding MSR bits. CDC has no CTS.
        mov     eax,ecx
        and     eax,1
        shl     eax,7
        mov     edx,ecx
        and     edx,2
        shl     edx,4
        or      eax,edx
        mov     edx,ecx
        and     edx,8
        shl     edx,3
        or      eax,edx
        ; Convert break, framing, parity and overrun to UART LSR bits 4..1.
        mov     edx,ecx
        and     edx,4
        shl     edx,2
        test    cl,16
        jz      .parity
        or      edx,8
.parity:
        test    cl,32
        jz      .overrun
        or      edx,4
.overrun:
        test    cl,64
        jz      .save
        or      edx,2
.save:
        mov     rcx,[usb_serial_acm+usb_serial_port]
        cmp     qword [rcx+serial_owner],0
        je      .cache
        or      [rcx+serial_errors],edx
.cache:
        shl     edx,8
        or      eax,edx
        mov     [usb_acm_modem],eax
.out:
        ret
.failed:
        ; Failure of the optional interrupt pipe must leave bulk I/O live.
        mov     byte [usb_acm_tail],0
        mov     dword [usb_acm_modem],SERIAL_AGAIN
        lea     rcx,[usb_acm_notify_pipe]
        jmp     usb_cdc_notify_fault
.clear:
        mov     byte [usb_acm_tail],0
        ret
