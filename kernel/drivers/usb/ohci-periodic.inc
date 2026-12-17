; OHCI HCCA scheduling, following the 32 periodic lists in drivers/usb/ohci.asm.
; ED and TD offsets match the UHCI keyboard slots, but NextED is at +12.
; TD completion must be consumed through DoneHead even for interrupt pipes:
; the controller may retire an interrupt IN and a BOT request in one frame.
OHCI_INTR_DONE = 52
OHCI_INTR_FLAGS = 56

ohci_periodic_init:
        input_enter
        mov     ebx,[rbp+ohci_dma]
        xor     edx,edx
        lea     rdi,[rbp+ohci_periodic]
        lea     eax,[rbx+ohci_periodic]
        mov     ecx,USB1_LEVELS*USB1_PERIOD_SLOTS
.link:
        mov     dword [rdi],0x4000
        mov     [rdi+12],edx
        mov     [rdi+USB1_INTR_PHYS],eax
        mov     edx,eax
        add     eax,USB1_INTR_BYTES
        add     rdi,USB1_INTR_BYTES
        loop    .link
        xor     ecx,ecx
.frame:
        mov     eax,ecx
        or      eax,32
        bsf     eax,eax
        inc     eax
        imul    eax,USB1_PERIOD_SLOTS*USB1_INTR_BYTES
        lea     eax,[rbx+rax+ohci_periodic-USB1_INTR_BYTES]
        mov     [rbp+ohci_hcca+rcx*4],eax
        inc     ecx
        cmp     ecx,32
        jb      .frame
        input_leave
        ret

; RSI = host. Return 1 for a control/bulk TD, 0 for periodic only,
; -1 for a malformed chain. Acknowledge WDH only after consuming the list.
ohci_drain_done:
        mov     r8,[rsi+ohci_regs]
        xor     eax,eax
        test    dword [r8+OhciInterruptStatusReg],2
        jz      .out
        lfence
        mov     edx,[rsi+ohci_hcca+0x84]
        and     edx,-16
        mov     ecx,USB1_LEVELS*USB1_PERIOD_SLOTS+1
.next:
        test    edx,edx
        jz      .ack
        sub     edx,[rsi+ohci_dma]
        cmp     edx,ohci_td
        jne     .interrupt
        test    eax,eax
        jnz     .bad
        inc     eax
        jmp     .link
.interrupt:
        lea     r9d,[rdx-ohci_periodic-USB1_INTR_TD]
        cmp     r9d,USB1_LEVELS*USB1_PERIOD_SLOTS*USB1_INTR_BYTES
        jae     .bad
        test    r9d,USB1_INTR_BYTES-1
        jnz     .bad
        mov     byte [rsi+rdx+OHCI_INTR_DONE-USB1_INTR_TD],1
.link:
        mov     edx,[rsi+rdx+8]
        dec     ecx
        jnz     .next
        test    edx,edx
        jnz     .bad
.ack:
        mov     dword [rsi+ohci_hcca+0x84],0
        mfence
        mov     dword [r8+OhciInterruptStatusReg],2
.out:
        ret
.bad:
        mov     byte [rsi+ohci_failed],1
        mov     dword [r8+OhciControlReg],0
        mov     eax,-1
        ret

; Use the controller's existing dummy TD as the empty tail. Carry is
; private to each ED. Skip until the TD, buffer and next link are visible.
ohci_keyboard_arm:
        mov     rax,[rbp+usb12_host]
        mov     edx,[rax+ohci_dma]
        add     edx,ohci_dummy
        mov     [r14+4],edx
        mov     [r14+USB1_INTR_TD+8],edx
        mov     byte [r14+OHCI_INTR_DONE],0
        mov     dword [r14+USB1_INTR_TD],0xf0000000 or OHCI_IN or OHCI_ROUND
        mov     eax,[r14+USB1_INTR_PHYS]
        lea     edx,[rax+USB1_INTR_REPORT]
        mov     [r14+USB1_INTR_TD+4],edx
        add     edx,[r14+USB1_INTR_LENGTH]
        dec     edx
        mov     [r14+USB1_INTR_TD+12],edx
        mov     edx,[r14+8]
        and     edx,2
        add     eax,USB1_INTR_TD
        or      eax,edx
        mov     [r14+8],eax
        mfence
        mov     eax,[r14+OHCI_INTR_FLAGS]
        mov     [r14],eax
        ret

; SKIP a removed ED, then let the controller finish any in-flight
; transaction. Quarantine its slot if ownership cannot be established.
ohci_keyboard_retire:
        input_enter
        mov     rsi,[rbp+usb12_host]
        mov     dword [r14],0x4000
        mfence
        mov     rdi,[rsi+ohci_regs]
        mov     ebx,[rdi+OhciFmNumberReg]
        call    ohci_drain_done
        mov     ecx,4
        call    xhci_delay_ms
        call    ohci_drain_done
        cmp     byte [rsi+ohci_failed],0
        jne     .out
        mov     eax,[rdi+OhciFmNumberReg]
        sub     ax,bx
        cmp     ax,2
        jb      .out
        cmp     dword [rdi+OhciDoneHeadReg],0
        jne     .out
        mov     qword [r14+USB1_INTR_OWNER],0
.out:
        input_leave
        ret
