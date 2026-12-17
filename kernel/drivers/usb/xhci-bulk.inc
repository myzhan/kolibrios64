USB_BULK_PIPE_SIZE = 20
USB_BULK_DCI       = 0
USB_BULK_PACKET    = 4
USB_BULK_INDEX     = 8
USB_BULK_CYCLE     = 12
USB_BULK_BURST     = 16
USB_BULK_TRBS      = 64
USB_DESC_SS_ENDPOINT_COMPANION = 0x30

; Find a complete pair of bulk endpoints on one alternate-zero interface.
; RCX = output pipe records, EDX = interface class/subclass/protocol,
; R8D = comparison mask. Return EAX status and EDX interface number.
xhci_bulk_find:
        mov     r9d, -1
; R9W selects interface (low byte) and alternate setting (high byte).
xhci_bulk_find_interface:
        lea     r11,[xhci_descriptor]
usb_bulk_find_interface:
        input_enter
        mov     r13, rcx
        mov     r14d, edx
        mov     r15d, r8d
        movzx   r12d, word [r11 + 2]
        mov     rsi, r11
        add     r12, rsi
        add     rsi, 9
        xor     edi, edi
.next:
        cmp     rsi, r12
        jae     .missing
        movzx   ebp, byte [rsi]
        mov     al, [rsi + 1]
        cmp     al, USB_DESCRIPTOR_INTERFACE
        jne     .endpoint
        xor     edi, edi
        cmp     r9d,-1
        jne     .specific
        cmp     byte [rsi + 3], 0
        jne     .advance
        jmp     .class
.specific:
        cmp     [rsi+2],r9w
        jne     .advance
.class:
        mov     eax, [rsi + 5]
        and     eax, r15d
        cmp     eax, r14d
        jne     .advance
        mov     edi, 1
        movzx   eax, byte [rsi + 2]
        mov     ebx, eax
        mov     dword [r13], 0
        mov     dword [r13 + USB_BULK_PIPE_SIZE], 0
        jmp     .advance
.endpoint:
        cmp     al, USB_DESC_ENDPOINT
        jne     .advance
        test    edi, edi
        jz      .advance
        cmp     ebp, 7
        jb      .advance
        movzx   eax, byte [rsi + 3]
        and     eax, 3
        cmp     eax, 2
        jne     .advance
        movzx   eax, byte [rsi + 2]
        mov     ecx, eax
        and     eax, 15
        jz      .advance
        shr     ecx, 7
        lea     eax, [rax*2 + rcx]
        imul    ecx, USB_BULK_PIPE_SIZE
        movzx   edx, word [rsi + 4]
        test    edx, edx
        jz      .advance
        cmp     edx, 1024
        ja      .advance
        mov     [r13 + rcx + USB_BULK_DCI], eax
        mov     [r13 + rcx + USB_BULK_PACKET], edx
        mov     byte [r13 + rcx + USB_BULK_BURST], 0
        ; The SuperSpeed companion must immediately follow its endpoint.
        lea     rdx, [rsi + rbp]
        lea     rax, [rdx + 6]
        cmp     rax, r12
        ja      .pair
        cmp     byte [rdx], 6
        jne     .pair
        cmp     byte [rdx + 1], USB_DESC_SS_ENDPOINT_COMPANION
        jne     .pair
        mov     al, [rdx + 2]
        cmp     al, 15
        ja      .pair
        mov     [r13 + rcx + USB_BULK_BURST], al
.pair:
        cmp     dword [r13], 0
        je      .advance
        cmp     dword [r13 + USB_BULK_PIPE_SIZE], 0
        jne     .found
.advance:
        add     rsi, rbp
        jmp     .next
.found:
        mov     edx, ebx
        xor     eax, eax
        jmp     .out
.missing:
        mov     eax, 1
.out:
        input_leave
        ret

; Build a pair of Bulk Out and Bulk In endpoint contexts. RCX = pipe
; records, RDX = two pages for the rings, EBX = context bytes, R15D = slot.
xhci_bulk_configure:
        input_enter
        mov     r13, rcx
        mov     r14, rdx
        mov     rdi, r14
        xor     eax, eax
        mov     ecx, 8192 / 8
        rep stosq
        lea     rdi, [xhci_input_ctx]
        mov     ecx, 4096 / 8
        rep stosq
        lea     r12, [xhci_input_ctx]
        mov     rax, [xhci_current_device]
        mov     edx, [rax]
        and     edx, not (31 shl 27)
        mov     [r12 + rbx], edx
        mov     edx, [rax + 4]
        mov     [r12 + rbx + 4], edx
        mov     edx, [rax + 8]
        mov     [r12 + rbx + 8], edx
        movzx   r11d, byte [rax + 6]   ; Slot Context Root Hub Port Number
        lea     rcx, [xhci_port_protocol]
        movzx   r11d, byte [rcx + r11*2]
        mov     edx, 1
        xor     edi, edi
        xor     r10d, r10d
        mov     rsi, r13
.pipe:
        mov     eax, [rsi + USB_BULK_DCI]
        bts     edx, eax
        cmp     eax, r10d
        cmova   r10d, eax
        inc     eax
        imul    eax, ebx
        lea     r9, [r12 + rax]
        mov     eax, [rsi + USB_BULK_PACKET]
        shl     eax, 16
        or      eax, (2 shl 3) or (3 shl 1)
        mov     ecx, edi
        shl     ecx, 5                 ; Bulk Out = 2, Bulk In = 6
        or      eax, ecx
        cmp     r11b, 3
        jb      .endpoint
        movzx   ecx, byte [rsi + USB_BULK_BURST]
        shl     ecx, 8
        or      eax, ecx
.endpoint:
        mov     [r9 + 4], eax
        mov     eax, edi
        shl     eax, 12
        mov     rcx, r14
        add     rcx, rax
        add     rcx, [xhci_dma_delta]
        or      rcx, 1
        mov     [r9 + 8], rcx
        mov     dword [r9 + 16], 512
        mov     dword [rsi + USB_BULK_INDEX], 0
        mov     dword [rsi + USB_BULK_CYCLE], 1
        add     rsi, USB_BULK_PIPE_SIZE
        inc     edi
        cmp     edi, 2
        jb      .pipe
        shl     r10d, 27
        or      [r12 + rbx], r10d
        mov     [r12 + 4], edx
        mov     rcx, r12
        add     rcx, [xhci_dma_delta]
        xor     edx, edx
        mov     r8d, r15d
        shl     r8d, 24
        or      r8d, XHCI_TRB_CONFIGURE shl 10
        call    xhci_command
        input_leave
        ret
; RCX = buffer, EDX = length, R8D = slot, R9 = bulk pipe and R10 = ring.
; Return RDX = submitted TRB's physical address. Caller owns completion.
xhci_bulk_submit:
        input_enter
        mov     r13, rcx
        mov     r14d, edx
        mov     r15d, r8d
        mov     r12, r9
        mov     rdi, r10
        mov     rsi, [xhci_dma_delta]
        mov     eax, [r12 + USB_BULK_INDEX]
        shl     eax, 4
        lea     rbx, [rdi + rax]
        lea     rax, [rsi + r13]
        mov     [rbx], rax
        mov     [rbx + 8], r14d
        mov     ecx, [r12 + USB_BULK_CYCLE]
        inc     dword [r12 + USB_BULK_INDEX]
        cmp     dword [r12 + USB_BULK_INDEX], USB_BULK_TRBS - 1
        jb      .publish
        lea     rax, [rdi + rsi]
        mov     [rbx + XHCI_TRB_BYTES], rax
        mov     eax, ecx
        or      eax, (XHCI_TRB_LINK shl 10) or XHCI_TRB_TOGGLE
        mov     [rbx + XHCI_TRB_BYTES + 12], eax
        mov     dword [r12 + USB_BULK_INDEX], 0
        xor     dword [r12 + USB_BULK_CYCLE], 1
.publish:
        or      ecx, (XHCI_TRB_NORMAL shl 10) or XHCI_TRB_IOC or XHCI_TRB_ISP
        sfence
        mov     [rbx + 12], ecx
        sfence
        mov     rax, [xhci_doorbells]
        mov     r8d, r15d
        mov     r9d, [r12 + USB_BULK_DCI]
        mov     [rax + r8*4], r9d
        lea     rdx, [rbx + rsi]
        input_leave
        ret
