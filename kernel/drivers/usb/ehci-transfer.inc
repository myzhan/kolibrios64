; EHCI 1.0 high-speed QH and qTD layout as in drivers/usb/ehci.asm.
; EAX = endpoint characteristics, EDX = first qTD offset from the QH.
; The asynchronous list has a single head linking to itself.
ehci_queue:
        lea     rdi,[r15+ehci_qh]
        mov     r8d,[r15+ehci_dma]
        add     edx,r8d
        or      r8d,2
        mov     [rdi],r8d
        or      eax,[rbp+usb12_addr]
        or      eax,0x4000a000        ; RL=4, head, high speed
        mov     [rdi+4],eax
        mov     dword [rdi+8],1 shl 30
        mov     dword [rdi+12],0
        mov     [rdi+16],edx
        mov     dword [rdi+20],1
        add     rdi,24
        xor     eax,eax
        mov     ecx,(ehci_setup-ehci_qh-24)/8
        rep stosq
        ret

; RDI = last qTD. Stop the schedule before reusing any descriptor even
; on errors. A stuck controller never gets another DMA submission.
ehci_execute:
        input_enter
        cmp     byte [r15+ehci_failed],0
        jne     .error
        mov     rsi,[r15+ehci_regs]
        mov     rbx,[rbp+usb12_port]
        mov     eax,[rbx]
        and     eax,7
        cmp     eax,5                 ; attached, enabled, no connect change
        jne     .error
        mfence
        mov     eax,[r15+ehci_dma]
        mov     [rsi+0x18],eax
        mov     dword [rsi],0x10021
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        add     rax,[xhci_tsc_hz]
        mov     r12,rax
        mov     ebx,-1
.poll:
        mov     eax,[r15+ehci_qh+24]
        test    al,0x40
        jnz     .halt
        mov     eax,[rdi+8]
        test    al,0x80
        jz      .complete
        pause
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        cmp     rax,r12
        jb      .poll
        jmp     .stop
.complete:
        test    al,0x7c
        jnz     .halt
        xor     ebx,ebx
        jmp     .stop
.halt:
        test    al,0x3c
        jnz     .stop
        mov     ebx,XHCI_TRANSFER_STALL
.stop:
        mov     dword [rsi],0x10001
        lea     rcx,[rsi+4]
        mov     edx,0x9000           ; asynchronous status and halted
        xor     r8d,r8d
        call    xhci_wait_tsc
        test    eax,eax
        jnz     .stuck
        mov     dword [rsi+4],0x3f
        lfence
        mov     ecx,[r15+ehci_data_td+8]
        shr     ecx,16
        and     ecx,0x7fff
        mov     eax,ebx
        jmp     .out
.stuck:
        mov     byte [r15+ehci_failed],1
        mov     dword [rsi],0
.error:
        mov     eax,-1
.out:
        input_leave
        ret

; RCX = setup packet. Supports no-data requests and IN data up to 4 KiB.
ehci_control:
        input_enter
        mov     r15,[rbp+usb12_host]
        cmp     byte [r15+ehci_failed],0
        jne     .error
        mov     [r15+ehci_setup],rcx
        shr     rcx,48
        cmp     ecx,4096
        ja      .error
        mov     ebx,ecx
        mov     eax,0x404000         ; EP0, 64 bytes, toggle from TD
        mov     edx,ehci_setup_td-ehci_qh
        call    ehci_queue
        mov     eax,[r15+ehci_dma]
        lea     edx,[rax+ehci_status_td-ehci_qh]
        lea     rdi,[r15+ehci_status_td]
        mov     dword [rdi],1
        mov     dword [rdi+4],1
        mov     dword [rdi+8],0x80000d80 ; IN DATA1
        test    ebx,ebx
        jz      .setup
        mov     dword [rdi+8],0x80000c80 ; OUT DATA1
        mov     [r15+ehci_data_td],edx
        mov     [r15+ehci_data_td+4],edx
        shl     ebx,16
        or      ebx,0x80000d80
        mov     [r15+ehci_data_td+8],ebx
        lea     ecx,[rax+ehci_buffer-ehci_qh]
        mov     [r15+ehci_data_td+12],ecx
        lea     edx,[rax+ehci_data_td-ehci_qh]
.setup:
        mov     [r15+ehci_setup_td],edx
        mov     dword [r15+ehci_setup_td+4],1
        mov     dword [r15+ehci_setup_td+8],0x80e80
        add     eax,ehci_setup-ehci_qh
        mov     [r15+ehci_setup_td+12],eax
        call    ehci_execute
        test    eax,eax
        jnz     .out
        test    ecx,ecx
        jz      .out
.error:
        mov     eax,-1
.out:
        input_leave
        ret

; Same calling convention as usb_bot_transfer. The QH overlay retains the
; next toggle, including the short IN packet case.
ehci_bulk:
        input_enter
        mov     r15,[rbp+usb12_host]
        cmp     byte [r15+ehci_failed],0
        jne     .error
        cmp     edx,4096
        ja      .error
        mov     r12,rcx
        mov     r13d,edx
        mov     r14d,r8d
        imul    eax,r14d,USB_BULK_PIPE_SIZE
        mov     eax,dword [rbp+usb_bot_pipes+rax+USB_BULK_DCI]
        shr     eax,1
        shl     eax,8
        or      eax,512 shl 16
        mov     edx,ehci_data_td-ehci_qh
        call    ehci_queue
        lea     rbx,[rbp+usb12_toggle]
        lea     rbx,[rbx+r14*4]
        mov     eax,[rbx]
        mov     [r15+ehci_qh+24],eax
        test    r14d,r14d
        jnz     .submit
        mov     rsi,r12
        lea     rdi,[r15+ehci_buffer]
        mov     ecx,r13d
        rep movsb
.submit:
        lea     rdi,[r15+ehci_data_td]
        mov     dword [rdi],1
        mov     dword [rdi+4],1
        mov     eax,r13d
        shl     eax,16
        mov     edx,r14d
        shl     edx,8
        or      eax,edx
        or      eax,0xc80
        mov     [rdi+8],eax
        mov     eax,[r15+ehci_dma]
        add     eax,ehci_buffer-ehci_qh
        mov     [rdi+12],eax
        call    ehci_execute
        test    eax,eax
        jnz     .out
        sub     r13d,ecx
        jc      .error
        mov     edx,[r15+ehci_qh+24]
        and     edx,0x80000000
        mov     [rbx],edx
        test    r14d,r14d
        jz      .out
        mov     edx,ecx
        mov     ecx,r13d
        lea     rsi,[r15+ehci_buffer]
        mov     rdi,r12
        rep movsb
        mov     ecx,edx
        jmp     .out
.error:
        mov     eax,-1
.out:
        input_leave
        ret
