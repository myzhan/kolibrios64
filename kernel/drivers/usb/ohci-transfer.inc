; One general TD per control stage or bulk request. A TD spans at most
; one bounce page. Wait for HCCA DoneHead before reusing any descriptor.
OHCI_OUT = 1 shl 19
OHCI_IN  = 2 shl 19
OHCI_ROUND = 1 shl 18

; EAX direction, ECX length, EDX physical buffer, R8D ED flags (endpoint
; and max packet), R9D initial toggle carry. Nonzero endpoint means bulk.
; Return EAX status, ECX residual bytes, EDX next carry.
ohci_submit:
        input_enter
        mov     rsi,[rbp+usb12_host]
        cmp     byte [rsi+ohci_failed],0
        jne     .error
        mov     rbx,[rbp+usb12_port]
        mov     ebx,[rbx]
        and     ebx,0x10203
        cmp     ebx,3
        jne     .error
        mov     r12,[rsi+ohci_regs]
        lea     rdi,[rsi+ohci_ctrl_ed]
        mov     r13d,2
        test    r8d,0x780
        jz      .prepare
        lea     rdi,[rsi+ohci_bulk_ed]
        mov     r13d,4
.prepare:
        mov     r14d,ecx
        mov     ebx,[rsi+ohci_dma]
        add     ebx,ohci_dummy-ohci_hcca
        mov     [rdi+4],ebx
        mov     [rsi+ohci_td+8],ebx
        sub     ebx,16
        or      ebx,r9d
        mov     [rdi+8],ebx
        or      eax,0xf0000000
        mov     [rsi+ohci_td],eax
        xor     eax,eax
        test    ecx,ecx
        jz      .zero
        lea     eax,[rdx+rcx-1]
        jmp     .publish
.zero:
        xor     edx,edx
.publish:
        mov     [rsi+ohci_td+4],edx
        mov     [rsi+ohci_td+12],eax
        cmp     byte [rbp+usb1_low_speed],0
        je      .speed
        or      r8d,1 shl 13
.speed:
        or      r8d,[rbp+usb12_addr]
        mfence
        mov     [rdi],r8d
        mfence
        mov     [r12+OhciCommandStatusReg],r13d
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        add     rax,[xhci_tsc_hz]
        mov     rbx,rax
.wait:
        mov     eax,[r12+OhciInterruptStatusReg]
        test    eax,0x10
        jnz     .fatal
        test    eax,2
        jnz     .done
.timeout_check:
        pause
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        cmp     rax,rbx
        jb      .wait
        ; A hub can vanish before its parent reports the disconnect.
        ; Quiesce both asynchronous lists before reclaiming the sole TD.
        mov     dword [rdi],0x4000
        mfence
        mov     dword [r12+OhciControlReg],0x80
        mov     ebx,[r12+OhciFmNumberReg]
        mov     ecx,4
        call    xhci_delay_ms
        mov     eax,[r12+OhciFmNumberReg]
        sub     ax,bx
        cmp     ax,2
        jb      .fatal
        test    dword [r12+OhciInterruptStatusReg],0x10
        jnz     .fatal
        call    ohci_drain_done
        test    eax,eax
        js      .fatal
        cmp     dword [r12+OhciDoneHeadReg],0
        jne     .fatal
        mov     dword [r12+OhciControlCurrentEDReg],0
        mov     dword [r12+OhciBulkCurrentEDReg],0
        mov     dword [r12+OhciControlReg],0xb4
        jmp     .error
.fatal:
        ; Do not recycle descriptors if DMA ownership is uncertain.
        mov     byte [rsi+ohci_failed],1
        mov     dword [r12+OhciControlReg],0
        jmp     .error
.done:
        call    ohci_drain_done
        test    eax,eax
        js      .fatal
        jnz     .complete
        ; A stalled hub can take a full second to disappear. Keep
        ; interrupt IN queues moving without reentering the control pipe.
        call    usb1_ohci_pending
        jmp     .timeout_check
.complete:
        mov     dword [rdi],0x4000
        mov     eax,[rsi+ohci_td]
        shr     eax,28
        cmp     eax,4
        je      .stall
        test    eax,eax
        jnz     .error
        mov     edx,[rdi+8]
        and     edx,2
        mov     ecx,[rsi+ohci_td+4]
        test    ecx,ecx
        jz      .out
        neg     ecx
        add     ecx,[rsi+ohci_td+12]
        inc     ecx
        cmp     ecx,r14d
        jbe     .out
.error:
        mov     eax,-1
        jmp     .out
.stall:
        mov     eax,XHCI_TRANSFER_STALL
.out:
        input_leave
        ret

ohci_control:
        input_enter
        mov     r15,[rbp+usb12_host]
        cmp     byte [r15+ohci_failed],0
        jne     .bad
        mov     rbx,rcx
        shr     rbx,48
        cmp     ebx,4096
        ja      .bad
        mov     [r15+ohci_setup],rcx
        movzx   esi,byte [rbp+usb12_ep0]
        shl     esi,16
        xor     eax,eax
        mov     ecx,8
        mov     edx,[r15+ohci_dma]
        add     edx,ohci_setup-ohci_hcca
        mov     r8d,esi
        xor     r9d,r9d
        call    ohci_submit
        test    eax,eax
        jnz     .out
        mov     eax,OHCI_IN
        test    ebx,ebx
        jz      .status
        or      eax,OHCI_ROUND
        test    byte [r15+ohci_setup],0x80
        jnz     .data
        mov     eax,OHCI_OUT
.data:
        mov     ecx,ebx
        mov     edx,[r15+ohci_dma]
        add     edx,ohci_buffer-ohci_hcca
        mov     r8d,esi
        mov     r9d,2
        call    ohci_submit
        test    eax,eax
        jnz     .out
        mov     ebx,ecx
        mov     eax,OHCI_OUT
        test    byte [r15+ohci_setup],0x80
        jnz     .status
        mov     eax,OHCI_IN
.status:
        xor     ecx,ecx
        mov     r8d,esi
        mov     r9d,2
        call    ohci_submit
        test    eax,eax
        jnz     .out
        ; HID report descriptors may end in a short IN. Return the
        ; residual in EDX so the parser never reads stale bounce bytes.
        mov     edx,ebx
        test    ebx,ebx
        jz      .out
        cmp     dword [r15+ohci_setup],0x22000681
        je      .out
.bad:
        mov     eax,-1
.out:
        input_leave
        ret

ohci_bulk:
        input_enter
        mov     r15,[rbp+usb12_host]
        cmp     byte [r15+ohci_failed],0
        jne     .bad
        cmp     edx,4096
        ja      .bad
        mov     r12,rcx
        mov     r13d,edx
        mov     r14d,r8d
        imul    eax,r14d,USB_BULK_PIPE_SIZE
        lea     rbx,[rbp+usb_bot_pipes+rax]
        mov     eax,OHCI_IN or OHCI_ROUND
        test    r14d,r14d
        jnz     .request
        mov     rsi,r12
        lea     rdi,[r15+ohci_buffer]
        mov     ecx,r13d
        rep movsb
        mov     eax,OHCI_OUT
.request:
        mov     r8d,[rbx+USB_BULK_DCI]
        shr     r8d,1
        shl     r8d,7
        mov     edx,[rbx+USB_BULK_PACKET]
        shl     edx,16
        or      r8d,edx
        mov     r9d,[rbp+usb12_toggle+r14*4]
        mov     edx,[r15+ohci_dma]
        add     edx,ohci_buffer-ohci_hcca
        mov     ecx,r13d
        call    ohci_submit
        test    eax,eax
        jnz     .out
        mov     [rbp+usb12_toggle+r14*4],edx
        test    r14d,r14d
        jz      .out
        mov     edx,ecx
        sub     r13d,ecx
        mov     ecx,r13d
        lea     rsi,[r15+ohci_buffer]
        mov     rdi,r12
        rep movsb
        mov     ecx,edx
        jmp     .out
.bad:
        mov     eax,-1
.out:
        input_leave
        ret
