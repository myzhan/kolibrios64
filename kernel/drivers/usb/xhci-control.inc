; Read one standard descriptor through the default control endpoint.
; ECX = descriptor type, EDX = request size, R8D = slot. The caller
; validates the descriptor after the Status Stage completes.
XHCI_TRB_SETUP_STAGE  = 2
XHCI_TRB_DATA_STAGE   = 3
XHCI_TRB_STATUS_STAGE = 4
XHCI_TRB_ISP          = 1 shl 2
XHCI_TRB_IOC          = 1 shl 5
XHCI_TRB_IMMEDIATE    = 1 shl 6
XHCI_TRB_DIR_IN       = 1 shl 16
XHCI_TRB_TRT_IN       = 3 shl 16

xhci_get_descriptor:
        shl     ecx, 24                 ; wValue high byte
        or      ecx, 0x0680             ; GET_DESCRIPTOR, standard IN
        mov     rax, rdx
        shl     rax, 48
        or      rcx, rax
        jmp     xhci_control_request

; RCX = setup packet, R8D = slot. Supports no-data requests and exact
; length descriptor reads. Data buffers are serialized during boot.
xhci_control_request:
        input_enter
        mov     r12, rcx
        mov     r15d, r8d
        mov     r13, rcx
        shr     r13, 48
        cmp     r13d, 4096
        ja      .error
        mov     eax, [xhci_control_index]
        mov     r14, [xhci_current_device]
        add     r14, 4096
        mov     ebp, [xhci_control_cycle]
        ; Keep each control transfer contiguous. If the next one will not
        ; fit before the last TRB, link back to the start and toggle cycle.
        cmp     eax, (4096 / XHCI_TRB_BYTES) - 4
        jbe     .prepare
        shl     eax, 4
        lea     rdx, [r14 + rax]
        mov     rcx, r14
        add     rcx, [xhci_dma_delta]
        mov     [rdx], rcx
        mov     dword [rdx + 8], 0
        mov     ecx, ebp
        or      ecx, (XHCI_TRB_LINK shl 10) or XHCI_TRB_TOGGLE
        sfence
        mov     [rdx + 12], ecx
        xor     eax, eax
        mov     [xhci_control_index], eax
        xor     ebp, 1
        mov     [xhci_control_cycle], ebp
.prepare:
        shl     eax, 4
        add     r14, rax
        lea     rsi, [r14 + XHCI_TRB_BYTES]
        mov     ebx, ebp
        or      ebp, (XHCI_TRB_SETUP_STAGE shl 10) or XHCI_TRB_IMMEDIATE
        or      ebx, (XHCI_TRB_STATUS_STAGE shl 10) or XHCI_TRB_IOC or XHCI_TRB_DIR_IN
        test    r13d, r13d
        jz      .status
        xor     eax, eax
        mov     ecx, 4096 / 8
        lea     rdi, [xhci_descriptor]
        rep stosq
        lea     rax, [xhci_descriptor]
        add     rax, [xhci_dma_delta]
        mov     [rsi], rax
        mov     [rsi + 8], r13d
        mov     eax, [xhci_control_cycle]
        or      eax, (XHCI_TRB_DATA_STAGE shl 10) or XHCI_TRB_DIR_IN or XHCI_TRB_ISP
        mov     [rsi + 12], eax
        add     rsi, XHCI_TRB_BYTES
        or      ebp, XHCI_TRB_TRT_IN
        and     ebx, not XHCI_TRB_DIR_IN
        inc     dword [xhci_control_index]
.status:
        mov     qword [rsi], 0
        mov     dword [rsi + 8], 0
        mov     [rsi + 12], ebx
        mov     [r14], r12
        mov     dword [r14 + 8], 8
        sfence
        mov     [r14 + 12], ebp
        add     dword [xhci_control_index], 2
        sfence
        mov     rax, [xhci_doorbells]
        mov     dword [rax + r15*4], 1

        mov     ecx, XHCI_TRB_TRANSFER
        mov     rdx, rsi
        add     rdx, [xhci_dma_delta]
        mov     r8d, r15d
        mov     r9d, 1
        call    xhci_wait_event
        jmp     .out
.error:
        mov     eax, -1
.out:
        input_leave
        ret

; Read the device descriptor, then configuration zero. Full-speed
; devices may require an Evaluate Context after the initial eight bytes.
xhci_identify_device:
        input_enter
        mov     ecx, USB_DESCRIPTOR_DEVICE
        mov     edx, 8
        mov     r8d, r15d
        call    xhci_get_descriptor
        test    eax, eax
        jnz     .error
        cmp     word [xhci_descriptor], 0x0112
        jne     .error
        movzx   eax, byte [xhci_descriptor + 7]
        cmp     ebp, 512
        jne     .packet
        cmp     eax, 9                  ; SuperSpeed encodes log2(512)
        jne     .error
        jmp     .device
.packet:
        cmp     eax, ebp
        je      .device
        cmp     r14d, 1                 ; full-speed can change MaxPacket
        jne     .error
        cmp     eax, 16
        je      .evaluate
        cmp     eax, 32
        je      .evaluate
        cmp     eax, 64
        jne     .error
.evaluate:
        lea     r10, [xhci_input_ctx]
        mov     dword [r10 + 4], 2
        shl     eax, 16
        mov     [r10 + rbx*2 + 4], eax
        mov     r8d, r15d
        shl     r8d, 24
        or      r8d, XHCI_TRB_EVALUATE shl 10
        xor     edx, edx
        lea     rcx, [xhci_input_ctx]
        add     rcx, [xhci_dma_delta]
        call    xhci_command
        test    eax, eax
        jnz     .error
.device:
        mov     ecx, USB_DESCRIPTOR_DEVICE
        mov     edx, 18
        mov     r8d, r15d
        call    xhci_get_descriptor
        test    eax, eax
        jnz     .error
        cmp     word [xhci_descriptor], 0x0112
        jne     .error
        cmp     byte [xhci_descriptor + 17], 0
        je      .error
        mov     r12d, [xhci_descriptor + 8]

        mov     ecx, USB_DESCRIPTOR_CONFIG
        mov     edx, 9
        mov     r8d, r15d
        call    xhci_get_descriptor
        test    eax, eax
        jnz     .error
        cmp     word [xhci_descriptor], 0x0209
        jne     .error
        movzx   edi, word [xhci_descriptor + 2]
        cmp     edi, 9
        jb      .error
        mov     edx, edi
        mov     ecx, USB_DESCRIPTOR_CONFIG
        mov     r8d, r15d
        call    xhci_get_descriptor
        test    eax, eax
        jnz     .error
        cmp     word [xhci_descriptor], 0x0209
        jne     .error
        cmp     [xhci_descriptor + 2], di
        jne     .error

        lea     rdx, [xhci_descriptor + 9]
        sub     edi, 9
        xor     esi, esi
.descriptor:
        test    edi, edi
        jz      .record
        cmp     edi, 2
        jb      .error
        movzx   eax, byte [rdx]
        cmp     eax, 2
        jb      .error
        cmp     eax, edi
        ja      .error
        cmp     byte [rdx + 1], USB_DESCRIPTOR_INTERFACE
        jne     .next
        cmp     eax, 9
        jb      .error
        cmp     byte [rdx + 3], 0         ; only the default alternate setting
        jne     .next
        cmp     byte [rdx + 5], 8
        jne     .hid
        or      esi, USB_MASS_STORAGE
.hid:
        cmp     word [rdx + 5], 0x0103   ; HID class, boot subclass
        jne     .next
        cmp     byte [rdx + 7], 1
        jne     .mouse
        or      esi, USB_BOOT_KEYBOARD
.mouse:
        cmp     byte [rdx + 7], 2
        jne     .next
        or      esi, USB_BOOT_MOUSE
.next:
        add     rdx, rax
        sub     edi, eax
        jmp     .descriptor
.record:
        call    xhci_report_device
        xor     eax, eax
        jmp     .out
.error:
        mov     eax, -1
.out:
        input_leave
        ret

; Write one optional COM1 record with the IDs and recognized profiles.
xhci_report_device:
        input_enter
        sub     rsp, 64
        ; Extra space above the 32-byte call area holds the whole line.
        lea     rdi, [rsp + 32]
        mov     ebx, esi
        lea     rsi, [xhci_usb_record]
        mov     ecx, xhci_usb_record_end - xhci_usb_record
        rep movsb
        lea     rcx, [rsp + 32 + xhci_usb_port - xhci_usb_record]
        mov     edx, r13d
        mov     r8d, 2
        call    xhci_hex
        lea     rcx, [rsp + 32 + xhci_usb_vid - xhci_usb_record]
        movzx   edx, r12w
        mov     r8d, 4
        call    xhci_hex
        lea     rcx, [rsp + 32 + xhci_usb_pid - xhci_usb_record]
        mov     edx, r12d
        shr     edx, 16
        mov     r8d, 4
        call    xhci_hex
        lea     rcx, [rsp + 32 + xhci_usb_flags - xhci_usb_record]
        mov     edx, ebx
        mov     r8d, 2
        call    xhci_hex
        lea     rcx, [rsp + 32]
        mov     edx, CPU_PUTS_MAX
        call    cpu_com1_puts
        add     rsp, 64
        input_leave
        ret

xhci_hex:
        lea     r9, [xhci_hex_digits]
.next:
        mov     eax, edx
        and     eax, 15
        mov     al, [r9 + rax]
        dec     r8d
        mov     [rcx + r8], al
        shr     edx, 4
        test    r8d, r8d
        jnz     .next
        ret

xhci_hex_digits db '0123456789ABCDEF'
xhci_usb_record db 'K64-USB-DEVICE port='
xhci_usb_port   db '00 vid='
xhci_usb_vid    db '0000 pid='
xhci_usb_pid    db '0000 flags='
xhci_usb_flags  db '00', 13, 10, 0
xhci_usb_record_end:
