; USB Mass Storage Bulk-Only Transport, SCSI transparent command set.
; One directly attached device, LUN 0.
USB_BULK_PIPE_SIZE = 16
USB_BULK_DCI       = 0
USB_BULK_PACKET    = 4
USB_BULK_INDEX     = 8
USB_BULK_CYCLE     = 12
USB_BULK_TRBS      = 64
USB_BOT_SECTORS    = 8
USB_BOT_STALL      = -2
XHCI_TRB_STALL     = 6
XHCI_TRB_RESET_EP  = 14
XHCI_TRB_SET_DEQ   = 16
XHCI_EP_RUNNING   = 1
XHCI_EP_HALTED    = 2
XHCI_EP_STOPPED   = 3
XHCI_EP_ERROR     = 4
USB_BOT_RESET     = 0xff21
USB_BOT_CBW_SIG    = 0x43425355
USB_BOT_CSW_SIG    = 0x53425355
USB_BOT_CDB        = 15
SCSI_READ10        = 0x28
SCSI_WRITE10       = 0x2a
SCSI_SYNC_CACHE10  = 0x35
SCSI_MODE_WP       = 0x80

; Find a complete pair of bulk endpoints on one alternate-zero BOT interface.
usb_bot_find:
        input_enter
        movzx   r12d, word [xhci_descriptor + 2]
        lea     rsi, [xhci_descriptor]
        add     r12, rsi
        add     rsi, 9
        xor     edi, edi
        lea     r13, [usb_bot_pipes]
.next:
        cmp     rsi, r12
        jae     .missing
        movzx   ebp, byte [rsi]
        mov     al, [rsi + 1]
        cmp     al, USB_DESCRIPTOR_INTERFACE
        jne     .endpoint
        xor     edi, edi
        cmp     byte [rsi + 3], 0
        jne     .advance
        cmp     word [rsi + 5], 0x0608
        jne     .advance
        cmp     byte [rsi + 7], 0x50
        jne     .advance
        mov     edi, 1
        movzx   eax, byte [rsi + 2]
        mov     [usb_bot_interface], eax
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
        shl     ecx, 4
        movzx   edx, word [rsi + 4]
        test    edx, edx
        jz      .advance
        cmp     edx, 1024
        ja      .advance
        mov     [r13 + rcx + USB_BULK_DCI], eax
        mov     [r13 + rcx + USB_BULK_PACKET], edx
        cmp     dword [r13], 0
        je      .advance
        cmp     dword [r13 + USB_BULK_PIPE_SIZE], 0
        jne     .found
.advance:
        add     rsi, rbp
        jmp     .next
.found:
        xor     eax, eax
        jmp     .out
.missing:
        mov     eax, 1
.out:
        input_leave
        ret

; During enumeration EBX = context size, R15D = addressed slot.
; EAX = 0 retained, 1 unmatched, -1 failed after matching.
usb_bot_attach:
        input_enter
        cmp     qword [usb_bot_capacity], 0
        jne     .unmatched
        call    usb_bot_find
        test    eax, eax
        jnz     .unmatched
        movzx   ebp, byte [xhci_descriptor + 5]
        test    ebp, ebp
        jz      .unmatched

        lea     rdi, [xhci_bulk_rings]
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
        mov     edx, 1
        xor     edi, edi
        xor     r10d, r10d
        lea     rsi, [usb_bot_pipes]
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
        mov     [r9 + 4], eax
        mov     eax, edi
        shl     eax, 12
        lea     rcx, [xhci_bulk_rings]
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
        test    eax, eax
        jnz     .failed
        mov     ecx, ebp
        shl     ecx, 16
        or      ecx, USB_SET_CONFIG
        mov     r8d, r15d
        call    xhci_control_request
        test    eax, eax
        jnz     .failed
        mov     [usb_bot_slot], r15d
        mov     rax, [xhci_current_device]
        mov     [usb_bot_control_device], rax
        mov     eax, [xhci_control_index]
        mov     [usb_bot_control_index], eax
        mov     eax, [xhci_control_cycle]
        mov     [usb_bot_control_cycle], eax
        mov     [usb_bot_context_size], ebx
        mov     edi, 3
.capacity:
        mov     qword [usb_bot_cbw + USB_BOT_CDB], 0x25
        mov     dword [usb_bot_cbw + USB_BOT_CDB + 8], 0
        mov     ecx, 8
        mov     edx, 10
        mov     r8d, 1
        call    usb_bot_command
        test    eax, eax
        jz      .size
        cmp     dword [usb_bot_slot], 0
        je      .failed
        mov     rax, 0x1200000003       ; REQUEST SENSE
        mov     [usb_bot_cbw + USB_BOT_CDB], rax
        mov     ecx, 18
        mov     edx, 6
        mov     r8d, 1
        call    usb_bot_command
        cmp     dword [usb_bot_slot], 0
        je      .failed
        dec     edi
        jnz     .capacity
        jmp     .failed
.size:
        cmp     edx, 8
        jne     .failed
        cmp     dword [usb_bot_data + 4], 0x00020000 ; 512 bytes, big endian
        jne     .failed
        mov     eax, [usb_bot_data]
        bswap   eax
        cmp     eax, -1                ; needs READ CAPACITY(16)
        je      .failed
        lea     r12, [rax + 1]
        call    usb_bot_probe_write
        cmp     dword [usb_bot_slot], 0
        je      .failed
        mov     [usb_bot_capacity], r12
        mov     [usb_bot_port], r13d
        inc     dword [xhci_retained_slots]
        xor     eax, eax
        jmp     .out
.unmatched:
        mov     eax, 1
        jmp     .out
.failed:
        mov     dword [usb_bot_slot], 0
        mov     eax, -1
.out:
        input_leave
        ret

; RCX buffer, EDX size, R8D direction (0 OUT, 1 IN). One queued TRB.
usb_bot_transfer:
        input_enter
        cmp     dword [usb_bot_slot], 0
        je      .absent
        mov     r13, rcx
        mov     r14d, edx
        mov     eax, r8d
        shl     eax, 4
        lea     r12, [usb_bot_pipes]
        add     r12, rax
        shl     eax, 8
        lea     rdi, [xhci_bulk_rings]
        add     rdi, rax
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
        mov     r8d, [usb_bot_slot]
        mov     r9d, [r12 + USB_BULK_DCI]
        mov     [rax + r8*4], r9d
        lea     rdx, [rbx + rsi]
        mov     ecx, XHCI_TRB_TRANSFER
        call    xhci_wait_event
        jmp     .out
.absent:
        mov     eax, BLK_ENOTREADY
.out:
        input_leave
        ret

; RCX = setup packet. Borrow the controller's EP0 submission window
; while using the retained storage slot's own ring state.
usb_bot_control:
        input_enter
        mov     r8d, [usb_bot_slot]
        test    r8d, r8d
        jz      .lost
        mov     r13, [xhci_current_device]
        mov     r14d, [xhci_control_index]
        mov     r15d, [xhci_control_cycle]
        mov     rax, [usb_bot_control_device]
        mov     [xhci_current_device], rax
        mov     eax, [usb_bot_control_index]
        mov     [xhci_control_index], eax
        mov     eax, [usb_bot_control_cycle]
        mov     [xhci_control_cycle], eax
        call    xhci_control_request
        mov     edx, [xhci_control_index]
        mov     [usb_bot_control_index], edx
        mov     edx, [xhci_control_cycle]
        mov     [usb_bot_control_cycle], edx
        mov     [xhci_control_index], r14d
        mov     [xhci_control_cycle], r15d
        mov     [xhci_current_device], r13
        jmp     .out
.lost:
        mov     eax, BLK_ENOTREADY
.out:
        input_leave
        ret

; ECX = direction. EAX = xHCI endpoint state, R8D = slot/DCI bits.
usb_bot_pipe_state:
        xor     eax, eax
        mov     r8d, [usb_bot_slot]
        test    r8d, r8d
        jz      .absent
        shl     ecx, 4
        lea     rdx, [usb_bot_pipes]
        mov     eax, [rdx + rcx + USB_BULK_DCI]
        shl     r8d, 8
        or      r8d, eax
        shl     r8d, 16
        imul    eax, [usb_bot_context_size]
        mov     rdx, [usb_bot_control_device]
        mov     eax, [rdx + rax]
        and     eax, 7
.absent:
        ret

; Stop a running pipe before restarting BOT. Halted, stopped and error
; contexts are already quiescent and can be repaired after the class reset.
usb_bot_stop_pipe:
        sub     rsp, 40
        call    usb_bot_pipe_state
        cmp     eax, XHCI_EP_RUNNING
        je      .stop
        sub     eax, XHCI_EP_HALTED
        cmp     eax, XHCI_EP_ERROR - XHCI_EP_HALTED
        ja      .lost
        xor     eax, eax
        jmp     .out
.stop:
        or      r8d, XHCI_TRB_STOP_EP shl 10
        xor     ecx, ecx
        xor     edx, edx
        call    xhci_command
        jmp     .out
.lost:
        mov     eax, BLK_ENOTREADY
.out:
        add     rsp, 40
        ret

; Clear one device pipe's HALT feature and rearm its host context.
usb_bot_clear_halt:
        input_enter
        mov     edi, ecx
        call    usb_bot_pipe_state
        test    eax, eax
        jz      .lost
        mov     ecx, r8d
        shr     ecx, 17
        and     ecx, 15                ; endpoint number from DCI
        mov     eax, edi
        shl     eax, 7
        or      ecx, eax
        shl     rcx, 32
        or      rcx, 0x0102            ; CLEAR_FEATURE(ENDPOINT_HALT)
        call    usb_bot_control
        test    eax, eax
        jnz     .out
        mov     ecx, edi
        call    usb_bot_pipe_state
        mov     r13d, r8d
        cmp     eax, XHCI_EP_HALTED
        je      .reset
        cmp     eax, XHCI_EP_STOPPED
        je      .dequeue
        cmp     eax, XHCI_EP_ERROR
        jne     .lost
        jmp     .dequeue
.reset:
        or      r8d, XHCI_TRB_RESET_EP shl 10
        xor     ecx, ecx
        xor     edx, edx
        call    xhci_command
        test    eax, eax
        jnz     .out
        cmp     dword [usb_bot_slot], 0
        je      .lost
.dequeue:
        mov     eax, edi
        shl     eax, 4
        lea     r12, [usb_bot_pipes]
        add     r12, rax
        shl     eax, 8
        lea     rcx, [xhci_bulk_rings]
        add     rcx, rax
        add     rcx, [xhci_dma_delta]
        mov     eax, [r12 + USB_BULK_INDEX]
        shl     eax, 4
        add     rcx, rax
        mov     eax, [r12 + USB_BULK_CYCLE]
        or      rcx, rax
        xor     edx, edx
        mov     r8d, r13d
        or      r8d, XHCI_TRB_SET_DEQ shl 10
        call    xhci_command
        jmp     .out
.lost:
        mov     eax, BLK_ENOTREADY
.out:
        input_leave
        ret

; BOT §5.3.4. Quiesce host DMA before the three USB control requests.
; The caller still fails the interrupted request, particularly WRITE.
usb_bot_reset_recovery:
        sub     rsp, 40
        mov     ecx, 1
        call    usb_bot_stop_pipe
        test    eax, eax
        jnz     .out
        xor     ecx, ecx
        call    usb_bot_stop_pipe
        test    eax, eax
        jnz     .out
        mov     ecx, [usb_bot_interface]
        shl     rcx, 32
        or      rcx, USB_BOT_RESET
        call    usb_bot_control
        test    eax, eax
        jnz     .out
        mov     ecx, 1
        call    usb_bot_clear_halt
        test    eax, eax
        jnz     .out
        xor     ecx, ecx
        call    usb_bot_clear_halt
.out:
        add     rsp, 40
        ret

; ECX data bytes, EDX CDB length, R8D direction (1 IN, 0 OUT).
; The caller supplies the CDB and any OUT data. EDX is the number of
; bytes processed when the CSW is valid and successful.
usb_bot_command:
        input_enter
        cmp     dword [usb_bot_slot], 0
        je      .command_failed
        mov     r12d, ecx
        mov     r14d, r8d
        xor     r13d, r13d
        mov     byte [usb_bot_cbw + 14], dl
        inc     dword [usb_bot_tag]
        mov     eax, [usb_bot_tag]
        mov     dword [usb_bot_cbw], USB_BOT_CBW_SIG
        mov     [usb_bot_cbw + 4], eax
        mov     [usb_bot_cbw + 8], ecx
        mov     eax, r14d
        shl     eax, 7
        mov     [usb_bot_cbw + 12], al
        lea     rcx, [usb_bot_cbw]
        mov     edx, 31
        xor     r8d, r8d
        call    usb_bot_transfer
        test    eax, eax
        jnz     .transport_failed
        test    ecx, ecx
        jnz     .transport_failed
        test    r12d, r12d
        jz      .status
        lea     rcx, [usb_bot_data]
        mov     edx, r12d
        mov     r8d, r14d
        call    usb_bot_transfer
        mov     r13d, ecx
        cmp     eax, USB_BOT_STALL
        je      .data_halted
        test    eax, eax
        jnz     .transport_failed
        cmp     r13d, r12d
        ja      .transport_failed
        test    r14d, r14d
        jnz     .status
        test    r13d, r13d
        jnz     .transport_failed
        jmp     .status
.data_halted:
        cmp     r13d, r12d
        ja      .transport_failed
        mov     ecx, r14d
        call    usb_bot_clear_halt
        test    eax, eax
        jnz     .transport_failed
.status:
        xor     edi, edi
.status_retry:
        lea     rcx, [usb_bot_csw]
        mov     edx, 13
        mov     r8d, 1
        call    usb_bot_transfer
        cmp     eax, USB_BOT_STALL
        jne     .status_result
        test    edi, edi
        jnz     .transport_failed
        inc     edi
        mov     ecx, 1
        call    usb_bot_clear_halt
        test    eax, eax
        jnz     .transport_failed
        jmp     .status_retry
.status_result:
        test    eax, eax
        jnz     .transport_failed
        test    ecx, ecx
        jnz     .transport_failed
        cmp     dword [usb_bot_csw], USB_BOT_CSW_SIG
        jne     .transport_failed
        mov     eax, [usb_bot_tag]
        cmp     eax, [usb_bot_csw + 4]
        jne     .transport_failed
        mov     edx, [usb_bot_csw + 8]
        cmp     edx, r12d
        ja      .transport_failed
        cmp     byte [usb_bot_csw + 12], 1
        je      .command_failed
        ja      .transport_failed
        cmp     edx, r13d
        jb      .transport_failed
        test    r14d, r14d
        jz      .processed
        cmp     edx, r13d
        jne     .transport_failed
.processed:
        mov     eax, r12d
        sub     eax, edx
        mov     edx, eax
        xor     eax, eax
        jmp     .out
.transport_failed:
        call    usb_bot_reset_recovery
        test    eax, eax
        jz      .command_failed
        call    usb_bot_media_lost
.command_failed:
        mov     eax, BLK_EIO
.out:
        input_leave
        ret

; Withdraw the backend before a cached filesystem read can use it again.
usb_bot_media_lost:
        mov     qword [usb_bot_capacity], 0
        mov     dword [usb_bot_slot], 0
        mov     dword [usb_bot_port], 0
        lea     rax, [blk_usb_read]
        cmp     [blk_backend], rax
        jne     .inactive
        mov     qword [blk_ready], 0
        ret
.inactive:
        ; With an initramfs, volume selection can leave USB in the saved slot.
        cmp     [blk_media+BLK_MEDIUM_BYTES+BLK_MEDIUM_READ], rax
        jne     .out
        mov     qword [blk_media+BLK_MEDIUM_BYTES+BLK_MEDIUM_READY], 0
.out:
        ret

; A missing or ambiguous mode header leaves the medium read-only.
; Require a successful flush before publishing write support.
usb_bot_probe_write:
        sub     rsp, 40
        mov     byte [usb_bot_readonly], 1
        mov     rax, 0x00000004003f081a ; MODE SENSE(6), DBD, all pages
        mov     [usb_bot_cbw + USB_BOT_CDB], rax
        mov     ecx, 4
        mov     edx, 6
        mov     r8d, 1
        call    usb_bot_command
        test    eax, eax
        jnz     .mode10
        cmp     edx, 4
        jne     .mode10
        cmp     byte [usb_bot_data], 3
        jb      .mode10
        test    byte [usb_bot_data + 2], SCSI_MODE_WP
        jmp     .protect
.mode10:
        cmp     dword [usb_bot_slot], 0
        je      .out
        mov     qword [usb_bot_cbw + USB_BOT_CDB], 0x003f085a
        mov     qword [usb_bot_cbw + USB_BOT_CDB + 8], 8
        mov     ecx, 8
        mov     edx, 10
        mov     r8d, 1
        call    usb_bot_command
        test    eax, eax
        jnz     .out
        cmp     edx, 8
        jne     .out
        movzx   eax, word [usb_bot_data]
        xchg    al, ah
        cmp     eax, 6
        jb      .out
        test    byte [usb_bot_data + 3], SCSI_MODE_WP
.protect:
        jnz     .out
        call    usb_bot_flush
        test    eax, eax
        jnz     .out
        mov     byte [usb_bot_readonly], 0
.out:
        add     rsp, 40
        ret

usb_bot_flush:
        mov     qword [usb_bot_cbw + USB_BOT_CDB], SCSI_SYNC_CACHE10
        mov     qword [usb_bot_cbw + USB_BOT_CDB + 8], 0
        xor     ecx, ecx
        mov     edx, 10
        xor     r8d, r8d
        jmp     usb_bot_command

; Public block ABI. The current FAT32 layer uses 512-byte sectors.
blk_usb_read:
        xor     r9d, r9d
        jmp     blk_usb_transfer

blk_usb_write:
        cmp     byte [usb_bot_readonly], 0
        jne     .protected
        mov     r9d, 1
        jmp     blk_usb_transfer
.protected:
        mov     eax, BLK_EPERM
        ret

blk_usb_transfer:
        input_enter
        cmp     dword [usb_bot_slot], 0
        je      .absent
        test    rdx, rdx
        jz      .fault
        test    r8, r8
        jz      .invalid
        mov     rax, rcx
        add     rax, r8
        jc      .range
        cmp     rax, [usb_bot_capacity]
        ja      .range
        mov     ebx, r9d
        mov     r12, rcx
        mov     r13, r8
        mov     rdi, rdx
.chunk:
        mov     r14d, USB_BOT_SECTORS
        cmp     r13, r14
        cmovb   r14, r13
        mov     r15d, r14d
        shl     r15d, 9
        mov     qword [usb_bot_cbw + USB_BOT_CDB], SCSI_READ10
        mov     qword [usb_bot_cbw + USB_BOT_CDB + 8], 0
        test    ebx, ebx
        jz      .request
        mov     byte [usb_bot_cbw + USB_BOT_CDB], SCSI_WRITE10
        mov     rsi, rdi
        lea     rdi, [usb_bot_data]
        mov     ecx, r15d
        shr     ecx, 3
        rep movsq
        mov     rdi, rsi
.request:
        mov     eax, r12d
        bswap   eax
        mov     [usb_bot_cbw + USB_BOT_CDB + 2], eax
        mov     [usb_bot_cbw + USB_BOT_CDB + 8], r14b
        mov     ecx, r15d
        mov     edx, 10
        mov     r8d, ebx
        xor     r8d, 1
        call    usb_bot_command
        test    eax, eax
        jnz     .out
        cmp     edx, r15d
        jne     .transfer_failed
        test    ebx, ebx
        jnz     .advance
        lea     rsi, [usb_bot_data]
        mov     ecx, r15d
        shr     ecx, 3
        rep movsq
.advance:
        add     r12, r14
        sub     r13, r14
        jnz     .chunk
        xor     eax, eax
        test    ebx, ebx
        jz      .out
        call    usb_bot_flush
        jmp     .out
.absent:
        mov     eax, BLK_ENOTREADY
        jmp     .out
.fault:
        mov     eax, BLK_EFAULT
        jmp     .out
.invalid:
        mov     eax, BLK_EINVAL
        jmp     .out
.range:
        mov     eax, BLK_EOVERFLOW
        jmp     .out
.transfer_failed:
        mov     eax, BLK_EIO
.out:
        input_leave
        ret

blk_usb_init:
        mov     rax, [usb_bot_capacity]
        test    rax, rax
        jz      .absent
        mov     [blk_capacity], rax
        lea     rax, [blk_usb_read]
        mov     [blk_backend], rax
        lea     rax, [blk_usb_write]
        mov     [blk_write_backend], rax
        mov     al, [usb_bot_readonly]
        mov     [blk_readonly], al
        mov     qword [blk_ready], 1
        xor     eax, eax
        ret
.absent:
        mov     eax, BLK_ENOTREADY
        ret
