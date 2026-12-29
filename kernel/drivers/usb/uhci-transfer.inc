; UHCI 1.1 control and bulk transfers, following drivers/usb/uhci.asm.
UHCI_SETUP_PID = 0x2d
UHCI_IN_PID = 0x69
UHCI_OUT_PID = 0xe1
UHCI_DATA1 = 1 shl 19
UHCI_ACTIVE = 1 shl 23
UHCI_SPD = 1 shl 29

; EAX token (endpoint, starting toggle, PID), ECX request bytes,
; EDX buffer offset within the DMA region, R8D validated max packet size.
; Return EAX status, ECX residual and EDX next toggle. The BSP serializes
; submissions and publishes the first TD only after the entire list exists.
uhci_submit:
        mov     r10,[xhci_tsc_hz]       ; one second for control transfers
.timed:                                 ; R10 = budget in TSC ticks
        input_enter
        mov     r11,[rbp+usb12_host]
        cmp     byte [r11+uhci_failed],0
        jne     .error
        cmp     ecx,4096
        ja      .error
        cmp     r8d,8
        jb      .error
        cmp     r8d,64
        ja      .error
        mov     r12d,eax
        mov     r13d,ecx
        mov     r14d,r8d
        mov     ebx,[rbp+usb12_addr]
        shl     ebx,8
        or      r12d,ebx
        add     edx,[r11+uhci_dma]
        mov     ebx,[r11+uhci_dma]
        add     ebx,uhci_td-uhci_frames
        lea     rdi,[r11+uhci_td]
        mov     r9d,0x18800700          ; three retries, active, invalid length
        cmp     byte [rbp+usb1_low_speed],0
        je      .speed
        or      r9d,UHCI_LS
.speed:
        cmp     r12b,UHCI_IN_PID
        jne     .build
        or      r9d,UHCI_SPD
.build:
        mov     eax,r14d
        cmp     ecx,eax
        cmovb   eax,ecx
        mov     [rdi+12],edx
        add     edx,eax
        sub     ecx,eax
        dec     eax                     ; length zero is encoded as 0x7ff
        shl     eax,21
        or      eax,r12d
        mov     [rdi+8],eax
        mov     [rdi+4],r9d
        xor     r12d,UHCI_DATA1
        mov     dword [rdi],1
        test    ecx,ecx
        jz      .dispatch
        add     ebx,16
        lea     eax,[rbx+4]             ; depth-first traversal
        mov     [rdi],eax
        add     rdi,16
        jmp     .build
.dispatch:
        mov     edx,dword [rbp+usb12_port]
        in      ax,dx
        and     eax,7
        cmp     eax,5
        jne     .error
        lea     rsi,[r11+uhci_td]
        mov     eax,[r11+uhci_dma]
        add     eax,uhci_td-uhci_frames
        mfence
        mov     [r11+uhci_qh+4],eax
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        add     rax,r10
        mov     r15,rax
.poll:
        mov     eax,[rsi+4]
        test    eax,UHCI_ACTIVE
        jnz     .wait
        test    eax,1 shl 22
        jnz     .stall
        test    eax,0x360000
        jnz     .abort
        inc     eax
        and     eax,0x7ff
        mov     edx,[rsi+8]
        shr     edx,21
        inc     edx
        and     edx,0x7ff
        cmp     eax,edx
        ja      .abort
        sub     r13d,eax
        jc      .abort
        cmp     eax,edx
        jb      .short
        cmp     rsi,rdi
        je      .complete
        add     rsi,16
        jmp     .poll
.complete:
        ; Wait for QH writeback without consuming the final length twice.
        test    dword [r11+uhci_qh+4],1
        jnz     .ok
        pause
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        cmp     rax,r15
        jb      .complete
        jmp     .abort
.wait:
        pause
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        cmp     rax,r15
        jb      .poll
.abort:
        mov     ebx,-1
        jmp     .retire
.stall:
        mov     ebx,XHCI_TRANSFER_STALL
        jmp     .retire
.short:
        cmp     byte [rsi+8],UHCI_IN_PID
        jne     .abort
        xor     ebx,ebx
.retire:
        ; A short IN leaves the QH pointing to the stopped descriptor.
        ; Fence off this frame before reclaiming the rest of the chain.
        mov     dword [r11+uhci_qh+4],1
        mfence
        mov     edx,[r11+uhci_base]
        add     edx,6
        in      ax,dx
        mov     cx,ax
        mov     r8d,100000
.frame:
        in      ax,dx
        cmp     ax,cx
        jne     .retired
        pause
        dec     r8d
        jnz     .frame
        mov     byte [r11+uhci_failed],1
        sub     edx,6
        xor     eax,eax
        out     dx,ax
.error:
        mov     eax,-1
        jmp     .out
.retired:
        mov     eax,ebx
        test    eax,eax
        jnz     .out
.ok:
        lfence
        mov     edx,[rsi+8]
        not     edx
        and     edx,UHCI_DATA1
        mov     ecx,r13d
        xor     eax,eax
.out:
        input_leave
        ret

; EP0 setup packet in RCX. Control OUT payloads use the host bounce page.
uhci_control:
        input_enter
        mov     r11,[rbp+usb12_host]
        cmp     byte [r11+uhci_failed],0
        jne     .bad
        mov     [r11+uhci_setup],rcx
        mov     rbx,rcx
        shr     rbx,48
        cmp     ebx,4096
        ja      .bad
        mov     eax,UHCI_SETUP_PID
        mov     ecx,8
        mov     edx,uhci_setup-uhci_frames
        mov     r8d,8
        call    uhci_submit
        test    eax,eax
        jnz     .out
        mov     eax,UHCI_IN_PID or UHCI_DATA1
        test    ebx,ebx
        jz      .status
        test    byte [r11+uhci_setup],0x80
        jnz     .data
        mov     eax,UHCI_OUT_PID or UHCI_DATA1
.data:
        mov     ecx,ebx
        mov     edx,uhci_buffer-uhci_frames
        movzx   r8d,byte [rbp+usb12_ep0]
        call    uhci_submit
        test    eax,eax
        jnz     .out
        mov     ebx,ecx
        mov     eax,UHCI_OUT_PID or UHCI_DATA1
        test    byte [r11+uhci_setup],0x80
        jnz     .status
        mov     eax,UHCI_IN_PID or UHCI_DATA1
.status:
        xor     ecx,ecx
        mov     edx,uhci_setup-uhci_frames
        mov     r8d,8
        call    uhci_submit
        test    eax,eax
        jnz     .out
        ; HID report descriptors may end in a short IN. Return the
        ; residual in EDX so the parser never reads stale bounce bytes.
        mov     edx,ebx
        test    ebx,ebx
        jz      .out
        cmp     dword [r11+uhci_setup],0x22000681
        je      .out
.bad:
        mov     eax,-1
.out:
        input_leave
        ret

uhci_bulk:
        input_enter
        mov     r11,[rbp+usb12_host]
        cmp     edx,4096
        ja      .bad
        cmp     byte [r11+uhci_failed],0
        jne     .bad
        mov     r12,rcx
        mov     r13d,edx
        mov     r14d,r8d
        imul    eax,r14d,USB_BULK_PIPE_SIZE
        lea     rbx,[rbp+usb_bot_pipes+rax]
        mov     eax,UHCI_IN_PID
        test    r14d,r14d
        jnz     .packet
        mov     rsi,r12
        lea     rdi,[r11+uhci_buffer]
        mov     ecx,r13d
        rep movsb
        mov     eax,UHCI_OUT_PID
.packet:
        mov     edx,[rbx+USB_BULK_DCI]
        shr     edx,1
        shl     edx,15
        or      eax,edx
        or      eax,[rbp+usb12_toggle+r14*4]
        mov     r8d,[rbx+USB_BULK_PACKET]
        mov     edx,uhci_buffer-uhci_frames
        mov     ecx,r13d
        ; The disk may leave its CSW pending while committing a write or
        ; draining its cache. Give just that IN transfer five seconds. A
        ; timeout still runs BOT reset recovery without replaying the write.
        mov     r10,[xhci_tsc_hz]
        lea     r9,[rbp+usb_bot_csw]
        cmp     r12,r9
        jne     .submit
        mov     r9b,[rbp+usb_bot_cbw+USB_BOT_CDB]
        cmp     r9b,SCSI_WRITE10
        je      .commit
        cmp     r9b,SCSI_WRITE16
        je      .commit
        cmp     r9b,SCSI_SYNC_CACHE10
        jne     .submit
.commit:
        imul    r10,r10,5
.submit:
        call    uhci_submit.timed
        test    eax,eax
        jnz     .out
        sub     r13d,ecx
        jc      .bad
        mov     [rbp+usb12_toggle+r14*4],edx
        test    r14d,r14d
        jz      .out
        mov     edx,ecx
        mov     ecx,r13d
        mov     r11,[rbp+usb12_host]
        lea     rsi,[r11+uhci_buffer]
        mov     rdi,r12
        rep movsb
        mov     ecx,edx
        jmp     .out
.bad:
        mov     eax,-1
.out:
        input_leave
        ret
