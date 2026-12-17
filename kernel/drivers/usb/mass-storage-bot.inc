; USB Mass Storage Bulk-Only Transport, SCSI transparent command set.
; Each interface has its own rings and one command in flight.
; Capacity and block bindings belong to individual logical units.
USB_BOT_LIMIT      = 4
USB_BOT_MAX_LUN    = 15
; Share usbhdN numbering across hosts, even when the first host has no disks.
USB_BOT_UNIT_LIMIT = (XHCI_HOST_LIMIT * USB_BOT_LIMIT + EHCI_PORT_LIMIT + UHCI_PORT_LIMIT + OHCI_PORT_LIMIT + USB1_CHILD_LIMIT) * (USB_BOT_MAX_LUN + 1)
USB_BOT_SECTORS    = 8

virtual at 0
usb_unit_device        rq 1
usb_unit_capacity      rq 1
usb_unit_poll_due      rq 1
usb_unit_medium        rd 1          ; physical slot plus one; zero is unbound
usb_unit_number        rd 1          ; usbhdN
usb_unit_lun           rb 1
usb_unit_readonly      rb 1
usb_unit_fs_insert     rb 1
usb_unit_fs_remove     rb 1
usb_unit_removable     rb 1
usb_unit_detached      rb 1
usb_unit_host          rb 1
align 8
USB_BOT_UNIT_BYTES = $
end virtual

virtual at 0
usb_bot_rings          rb 8192
usb_bot_data           rb 4096
usb_bot_cbw            rb 31
usb_bot_csw            rb 13
align 8
usb_bot_control_device rq 1
usb_bot_control_index  rd 1
usb_bot_control_cycle  rd 1
usb_bot_context_size   rd 1
usb_bot_interface      rd 1
usb_bot_slot           rd 1
usb_bot_retired_slot   rd 1
usb_bot_tag            rd 1
usb_bot_lun            rb 1          ; LUN for the serialized command
usb_bot_probe_readonly rb 1
usb_bot_check_condition rb 1
usb_bot_transport           rb 1
align 8
usb_bot_pipes          rb 2*USB_BULK_PIPE_SIZE
align 4096
USB_BOT_DEVICE_BYTES = $
end virtual
XHCI_EP_RUNNING   = 1
XHCI_EP_HALTED    = 2
XHCI_EP_STOPPED   = 3
XHCI_EP_ERROR     = 4
USB_BOT_RESET     = 0xff21
USB_BOT_GET_MAX_LUN = 0x000100000000fea1
USB_BOT_CBW_SIG    = 0x43425355
USB_BOT_CSW_SIG    = 0x53425355
USB_BOT_CDB        = 15
SCSI_READ10        = 0x28
SCSI_WRITE10       = 0x2a
SCSI_READ16        = 0x88
SCSI_WRITE16       = 0x8a
SCSI_CAPACITY10    = 0x25
SCSI_CAPACITY16    = 0x109e           ; SERVICE ACTION IN(16), READ CAPACITY
SCSI_SYNC_CACHE10  = 0x35
SCSI_MODE_WP       = 0x80

; During enumeration EBX = context size, R15D = addressed slot.
; EAX = 0 retained, 1 unmatched, -1 failed after matching.
usb_bot_attach:
        input_enter
        lea     rbp,[usb_bot_devices]
        mov     edi,USB_BOT_LIMIT
.free:
        cmp     dword [rbp+usb_bot_slot],0
        jne     .next
        cmp     dword [rbp+usb_bot_retired_slot],0
        jne     .next
        jmp     .candidate
.next:
        add     rbp,USB_BOT_DEVICE_BYTES
        dec     edi
        jnz     .free
        jmp     .unmatched
.candidate:
        lea     rcx, [rbp+usb_bot_pipes]
        mov     edx, 0x500608
        mov     r8d, 0xffffff
        call    xhci_bulk_find
        test    eax, eax
        jnz     .unmatched
        mov     [rbp+usb_bot_interface], edx
        movzx   r14d, byte [xhci_descriptor + 5]
        test    r14d, r14d
        jz      .unmatched

        mov     [rbp+usb_bot_slot],r15d
        lea     rcx, [rbp+usb_bot_pipes]
        lea     rdx, [rbp+usb_bot_rings]
        call    xhci_bulk_configure
        test    eax, eax
        jnz     .failed
        mov     ecx, r14d
        shl     ecx, 16
        or      ecx, USB_SET_CONFIG
        mov     r8d, r15d
        call    xhci_control_request
        test    eax, eax
        jnz     .failed
        mov     ecx,[rbp+usb_bot_interface]
        shl     rcx,32
        mov     rax,USB_BOT_GET_MAX_LUN
        or      rcx,rax
        mov     r8d,r15d
        call    xhci_control_request_optional
        test    eax,eax
        jz      .max_lun
        cmp     eax,XHCI_TRANSFER_STALL
        jne     .failed
        call    xhci_control_continue
        test    eax,eax
        jnz     .failed
        xor     r13d,r13d             ; a single-LUN interface may stall
        jmp     .control_state
.max_lun:
        test    ecx,ecx
        jnz     .failed
        movzx   r13d,byte [xhci_descriptor]
        cmp     r13d,USB_BOT_MAX_LUN
        ja      .failed
.control_state:
        mov     rax, [xhci_current_device]
        mov     [rbp+usb_bot_control_device], rax
        mov     eax, [xhci_control_index]
        mov     [rbp+usb_bot_control_index], eax
        mov     eax, [xhci_control_cycle]
        mov     [rbp+usb_bot_control_cycle], eax
        mov     [rbp+usb_bot_context_size], ebx
        xor     r14d,r14d
        mov     byte [rbp+usb_bot_lun],0
.probe:
        call    usb_bot_probe_unit
        cmp     dword [rbp+usb_bot_slot],0
        je      .failed
        test    eax,eax
        jnz     .next_lun
        inc     r14d
.next_lun:
        inc     byte [rbp+usb_bot_lun]
        cmp     [rbp+usb_bot_lun],r13b
        jbe     .probe
        test    r14d,r14d
        jz      .failed
        inc     dword [xhci_retained_slots]
        xor     eax,eax
        jmp     .out
.unmatched:
        mov     eax,1
        jmp     .out
.failed:
        call    usb_bot_media_lost
        mov     eax,-1
.out:
        input_leave
        ret

; Discover the selected LUN even when its card slot is empty.
usb_bot_probe_unit:
        input_enter
        xor     r14d,r14d
        mov     rax,0x2400000012      ; INQUIRY, 36-byte standard response
        mov     qword [rbp+usb_bot_cbw+USB_BOT_CDB],rax
        mov     ecx,36
        mov     edx,6
        mov     r8d,1
        call    usb_bot_command
        test    eax,eax
        jnz     .capacity
        cmp     edx,2
        jb      .capacity
        test    byte [rbp+usb_bot_data],0xe0 ; unsupported or disconnected LUN
        jnz     .failed
        movzx   r14d,byte [rbp+usb_bot_data+1]
        shr     r14d,7                ; removable-media bit
.capacity:
        call    usb_bot_probe_capacity
        mov     r12,rax
        or      rax,r14
        jz      .failed
        cmp     dword [rbp+usb_bot_slot],0
        je      .failed

        lea     rax,[usb_bot_units]
        xor     edx,edx
.free:
        cmp     qword [rax+usb_unit_device],0
        je      .register
        add     rax,USB_BOT_UNIT_BYTES
        inc     edx
        cmp     edx,USB_BOT_UNIT_LIMIT
        jb      .free
        jmp     .failed
.register:
        mov     [rax+usb_unit_device],rbp
        mov     [rax+usb_unit_number],edx
        mov     byte [rax+usb_unit_host],XHCI_INSTANCE
        mov     [rax+usb_unit_removable],r14b
        mov     byte [rax+usb_unit_detached],0
        mov     cl,[rbp+usb_bot_lun]
        mov     [rax+usb_unit_lun],cl
        mov     rcx,[irq_tick_count]
        mov     [rax+usb_unit_poll_due],rcx
        mov     r8,rax
        mov     rax,r12
        call    usb_bot_publish_medium
        xor     eax,eax
        jmp     .out
.failed:
        mov     eax,BLK_ENOTREADY
.out:
        input_leave
        ret

; Return the sector count, or zero when the medium is unavailable.
; The transport keeps the selected LUN and discovered write-protect bit.
usb_bot_probe_capacity:
        input_enter
        mov     edi,3
.capacity:
        mov     qword [rbp+usb_bot_cbw + USB_BOT_CDB],SCSI_CAPACITY10
        mov     dword [rbp+usb_bot_cbw + USB_BOT_CDB + 8],0
        mov     ecx,8
        mov     edx,10
        mov     r8d,1
        call    usb_bot_command
        test    eax,eax
        jz      .size
        cmp     byte [rbp+usb_bot_check_condition],0
        je      .failed
        call    usb_bot_request_sense
        cmp     eax,0x3a              ; medium absent: wait for the next poll
        je      .failed
        dec     edi
        jnz     .capacity
        jmp     .failed
.size:
        cmp     edx,8
        jne     .failed
        mov     eax,dword [rbp+usb_bot_data]
        bswap   eax
        cmp     eax,-1
        je      .capacity16
        cmp     dword [rbp+usb_bot_data+4],0x00020000 ; 512 bytes, big endian
        jne     .failed
        jmp     .last_lba
.capacity16:
        mov     qword [rbp+usb_bot_cbw+USB_BOT_CDB],SCSI_CAPACITY16
        mov     qword [rbp+usb_bot_cbw+USB_BOT_CDB+8],0
        mov     byte [rbp+usb_bot_cbw+USB_BOT_CDB+13],32
        mov     ecx,32
        mov     edx,16
        mov     r8d,1
        call    usb_bot_command
        test    eax,eax
        jnz     .failed
        cmp     edx,32
        jne     .failed
        cmp     dword [rbp+usb_bot_data+8],0x00020000
        jne     .failed
        mov     rax,qword [rbp+usb_bot_data]
        bswap   rax
.last_lba:
        inc     rax
        je      .failed
        mov     r12,rax
        call    usb_bot_probe_write
        cmp     dword [rbp+usb_bot_slot],0
        je      .failed

        mov     rax,r12
        jmp     .out
.failed:
        xor     eax,eax
.out:
        input_leave
        ret

; R8 = unit, RAX = capacity. An empty slot retains only its logical identity.
usb_bot_publish_medium:
        mov     [r8+usb_unit_capacity],rax
        test    rax,rax
        jz      .done
        mov     cl,[rbp+usb_bot_probe_readonly]
        mov     [r8+usb_unit_readonly],cl
        mov     byte [r8+usb_unit_fs_insert],1
.done:
        ret

; Query one due removable LUN per pass, on the serialized desktop path.
usb_bot_poll_media:
if XHCI_INSTANCE = 0
        cmp     dword [ohci_port_count],0
        jne     .active
        cmp     dword [uhci_port_count],0
        jne     .active
        cmp     dword [ehci_port_count],0
        jne     .active
end if
        cmp     byte [xhci_online],0
        je      .done
.active:
        mov     rax,[irq_tick_count]
        cmp     rax,[usb_bot_poll_due]
        jb      .done
        input_enter
        lea     rdx,[rax+2]
        mov     [usb_bot_poll_due],rdx
        mov     ecx,[usb_bot_poll_index]
        mov     edx,USB_BOT_UNIT_LIMIT
.next:
        imul    ebx,ecx,USB_BOT_UNIT_BYTES
        lea     rsi,[usb_bot_units]
        add     rbx,rsi
        inc     ecx
        cmp     ecx,USB_BOT_UNIT_LIMIT
        jb      .indexed
        xor     ecx,ecx
.indexed:
        mov     rbp,[rbx+usb_unit_device]
        test    rbp,rbp
        jz      .advance
        cmp     byte [rbx+usb_unit_host],XHCI_INSTANCE
        jne     .advance
        cmp     byte [rbx+usb_unit_removable],0
        je      .advance
        cmp     byte [rbx+usb_unit_fs_remove],0
        jne     .advance
        cmp     rax,[rbx+usb_unit_poll_due]
        jae     .probe
.advance:
        dec     edx
        jnz     .next
        jmp     .out
.probe:
        mov     [usb_bot_poll_index],ecx
        add     rax,IRQ_TICK_HZ
        mov     [rbx+usb_unit_poll_due],rax
        mov     al,[rbx+usb_unit_lun]
        mov     [rbp+usb_bot_lun],al
        mov     qword [rbp+usb_bot_cbw+USB_BOT_CDB],0 ; TEST UNIT READY
        xor     ecx,ecx
        mov     edx,6
        xor     r8d,r8d
        call    usb_bot_command
        test    eax,eax
        jnz     .sense
        cmp     qword [rbx+usb_unit_capacity],0
        jne     .out
        call    usb_bot_probe_capacity
        cmp     [rbx+usb_unit_device],rbp
        jne     .out
        mov     r8,rbx
        call    usb_bot_publish_medium
        jmp     .out
.sense:
        mov     r8,rbx
        call    usb_bot_check_medium
.out:
        input_leave
.done:
        ret

; Return the additional sense code, or -1 if unavailable.
usb_bot_request_sense:
        sub     rsp,40
        mov     rax,0x1200000003      ; REQUEST SENSE
        mov     qword [rbp+usb_bot_cbw+USB_BOT_CDB],rax
        mov     ecx,18
        mov     edx,6
        mov     r8d,1
        call    usb_bot_command
        test    eax,eax
        jnz     .unknown
        cmp     edx,4
        jb      .unknown
        mov     al,[rbp+usb_bot_data]
        and     al,0x7e               ; ignore VALID and current/deferred bits
        cmp     al,0x72
        je      .descriptor
        cmp     al,0x70
        jne     .unknown
        cmp     edx,14
        jb      .unknown
        cmp     byte [rbp+usb_bot_data+7],6
        jb      .unknown
        movzx   eax,byte [rbp+usb_bot_data+12]
        jmp     .out
.descriptor:
        movzx   eax,byte [rbp+usb_bot_data+2]
        jmp     .out
.unknown:
        mov     eax,-1
.out:
        add     rsp,40
        ret

; R8 = current unit. Consume a failed command's sense before another SCSI
; command can replace it, including when the first failure is a read/write.
usb_bot_check_medium:
        cmp     byte [rbp+usb_bot_check_condition],0
        je      .done
        cmp     byte [r8+usb_unit_removable],0
        je      .done
        input_enter
        mov     rbx,r8
        call    usb_bot_request_sense
        cmp     eax,0x3a              ; medium not present
        je      .withdraw
        cmp     eax,0x28              ; medium may have changed
        jne     .out
        mov     qword [rbx+usb_unit_poll_due],0
.withdraw:
        mov     r8,rbx
        call    usb_bot_withdraw_medium
.out:
        input_leave
.done:
        ret

; RCX buffer, EDX size, R8D direction (0 OUT, 1 IN). One queued TRB.
usb_bot_transfer:
if XHCI_INSTANCE = 0
        cmp     byte [rbp+usb_bot_transport],USB12_OHCI
        je      ohci_bulk
        cmp     byte [rbp+usb_bot_transport],USB12_UHCI
        je      uhci_bulk
        cmp     byte [rbp+usb_bot_transport],USB12_EHCI
        je      ehci_bulk
end if
        input_enter
        cmp     dword [rbp+usb_bot_slot], 0
        je      .absent
        mov     r13, rcx
        mov     r14d, edx
        imul    eax, r8d, USB_BULK_PIPE_SIZE
        lea     r12, [rbp+usb_bot_pipes]
        add     r12, rax
        imul    eax, r8d, 4096
        lea     rdi, [rbp+usb_bot_rings]
        add     rdi, rax
        mov     rcx, r13
        mov     edx, r14d
        mov     r8d, [rbp+usb_bot_slot]
        mov     r9, r12
        mov     r10, rdi
        call    xhci_bulk_submit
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
        mov     r8d, [rbp+usb_bot_slot]
        test    r8d, r8d
        jz      .lost
        mov     r13, [xhci_current_device]
        mov     r14d, [xhci_control_index]
        mov     r15d, [xhci_control_cycle]
        mov     rax, [rbp+usb_bot_control_device]
        mov     [xhci_current_device], rax
        mov     eax, [rbp+usb_bot_control_index]
        mov     [xhci_control_index], eax
        mov     eax, [rbp+usb_bot_control_cycle]
        mov     [xhci_control_cycle], eax
        call    xhci_control_request
        mov     edx, [xhci_control_index]
        mov     [rbp+usb_bot_control_index], edx
        mov     edx, [xhci_control_cycle]
        mov     [rbp+usb_bot_control_cycle], edx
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
        mov     r8d, [rbp+usb_bot_slot]
        test    r8d, r8d
        jz      .absent
        imul    ecx, USB_BULK_PIPE_SIZE
        lea     rdx, [rbp+usb_bot_pipes]
        mov     eax, [rdx + rcx + USB_BULK_DCI]
        shl     r8d, 8
        or      r8d, eax
        shl     r8d, 16
        imul    eax, [rbp+usb_bot_context_size]
        mov     rdx, [rbp+usb_bot_control_device]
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
if XHCI_INSTANCE = 0
        cmp     byte [rbp+usb_bot_transport],0
        jne     usb12_clear_halt
end if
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
        cmp     dword [rbp+usb_bot_slot], 0
        je      .lost
.dequeue:
        imul    eax, edi, USB_BULK_PIPE_SIZE
        lea     r12, [rbp+usb_bot_pipes]
        add     r12, rax
        imul    eax, edi, 4096
        lea     rcx, [rbp+usb_bot_rings]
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
if XHCI_INSTANCE = 0
        cmp     byte [rbp+usb_bot_transport],0
        jne     usb12_reset_recovery
end if
        sub     rsp, 40
        mov     ecx, 1
        call    usb_bot_stop_pipe
        test    eax, eax
        jnz     .out
        xor     ecx, ecx
        call    usb_bot_stop_pipe
        test    eax, eax
        jnz     .out
        mov     ecx, [rbp+usb_bot_interface]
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
        mov     byte [rbp+usb_bot_check_condition],0
        cmp     dword [rbp+usb_bot_slot], 0
        je      .command_failed
        mov     r12d, ecx
        mov     r14d, r8d
        xor     r13d, r13d
        mov     al,[rbp+usb_bot_lun]
        mov     [rbp+usb_bot_cbw+13],al
        mov     byte [rbp+usb_bot_cbw + 14], dl
        inc     dword [rbp+usb_bot_tag]
        mov     eax, [rbp+usb_bot_tag]
        mov     dword [rbp+usb_bot_cbw], USB_BOT_CBW_SIG
        mov     dword [rbp+usb_bot_cbw + 4], eax
        mov     dword [rbp+usb_bot_cbw + 8], ecx
        mov     eax, r14d
        shl     eax, 7
        mov     [rbp+usb_bot_cbw + 12], al
        lea     rcx, [rbp+usb_bot_cbw]
        mov     edx, 31
        xor     r8d, r8d
        call    usb_bot_transfer
        test    eax, eax
        jnz     .transport_failed
        test    ecx, ecx
        jnz     .transport_failed
        test    r12d, r12d
        jz      .status
        lea     rcx, [rbp+usb_bot_data]
        mov     edx, r12d
        mov     r8d, r14d
        call    usb_bot_transfer
        mov     r13d, ecx
        cmp     eax, XHCI_TRANSFER_STALL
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
        lea     rcx, [rbp+usb_bot_csw]
        mov     edx, 13
        mov     r8d, 1
        call    usb_bot_transfer
        cmp     eax, XHCI_TRANSFER_STALL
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
        cmp     dword [rbp+usb_bot_csw], USB_BOT_CSW_SIG
        jne     .transport_failed
        mov     eax, [rbp+usb_bot_tag]
        cmp     eax, dword [rbp+usb_bot_csw + 4]
        jne     .transport_failed
        mov     edx, dword [rbp+usb_bot_csw + 8]
        cmp     edx, r12d
        ja      .transport_failed
        cmp     byte [rbp+usb_bot_csw + 12], 1
        je      .check_condition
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
        jmp     .command_failed
.check_condition:
        mov     byte [rbp+usb_bot_check_condition],1
.command_failed:
        mov     eax, BLK_EIO
.out:
        input_leave
        ret

; Withdraw the backend before a cached filesystem read can use it again.
usb_bot_media_lost:
        xor     eax,eax
        xchg    eax,[rbp+usb_bot_slot]
        test    eax,eax
        jz      .done
        mov     [rbp+usb_bot_retired_slot],eax
        lea     r8,[usb_bot_units]
        mov     r9d,USB_BOT_UNIT_LIMIT
.next:
        cmp     [r8+usb_unit_device],rbp
        jne     .advance
        mov     byte [r8+usb_unit_detached],1
        call    usb_bot_withdraw_medium
        cmp     dword [r8+usb_unit_medium],0
        jne     .advance
        mov     qword [r8+usb_unit_device],0
.advance:
        add     r8,USB_BOT_UNIT_BYTES
        dec     r9d
        jnz     .next
.done:
        ret

; R8 = logical unit. Keep its name until the USB device itself goes away.
usb_bot_withdraw_medium:
        mov     byte [r8+usb_unit_fs_insert],0
        mov     qword [r8+usb_unit_capacity],0
        mov     edx,[r8+usb_unit_medium]
        sub     edx,1
        jb      .done
        mov     byte [r8+usb_unit_fs_remove],1
        cmp     edx,[blk_active_medium]
        jne     .saved
        mov     qword [blk_ready],0
.saved:
        imul    edx,BLK_MEDIUM_BYTES
        mov     qword [blk_media+rdx+BLK_MEDIUM_READY],0
.done:
        ret

; ECX = route prefix, EDX = route mask. Leave other disks attached.
usb_bot_remove_branch:
        input_enter
        mov     ebx,ecx
        mov     edi,edx
        lea     rbp,[usb_bot_devices]
        mov     r12d,USB_BOT_LIMIT
.next:
        mov     eax,[rbp+usb_bot_slot]
        test    eax,eax
        jz      .advance
        mov     eax,[xhci_slot_paths+rax*4]
        and     eax,edi
        cmp     eax,ebx
        jne     .advance
        call    usb_bot_media_lost
.advance:
        add     rbp,USB_BOT_DEVICE_BYTES
        dec     r12d
        jnz     .next
        input_leave
        ret

; ECX = slot whose Disable Slot command completed. Only then may a
; replacement reuse a device's transfer rings and command buffers.
usb_bot_release_slot:
        lea     rax,[usb_bot_devices]
        mov     edx,USB_BOT_LIMIT
.next:
        cmp     [rax+usb_bot_retired_slot],ecx
        jne     .advance
        mov     dword [rax+usb_bot_retired_slot],0
        ret
.advance:
        add     rax,USB_BOT_DEVICE_BYTES
        dec     edx
        jnz     .next
        ret

; A missing or ambiguous mode header leaves the medium read-only.
; Require a successful flush before publishing write support.
usb_bot_probe_write:
        sub     rsp, 40
        mov     byte [rbp+usb_bot_probe_readonly], 1
        mov     rax, 0x00000004003f081a ; MODE SENSE(6), DBD, all pages
        mov     qword [rbp+usb_bot_cbw + USB_BOT_CDB], rax
        mov     ecx, 4
        mov     edx, 6
        mov     r8d, 1
        call    usb_bot_command
        test    eax, eax
        jnz     .mode10
        cmp     edx, 4
        jne     .mode10
        cmp     byte [rbp+usb_bot_data], 3
        jb      .mode10
        test    byte [rbp+usb_bot_data + 2], SCSI_MODE_WP
        jmp     .protect
.mode10:
        cmp     dword [rbp+usb_bot_slot], 0
        je      .out
        mov     qword [rbp+usb_bot_cbw + USB_BOT_CDB], 0x003f085a
        mov     qword [rbp+usb_bot_cbw + USB_BOT_CDB + 8], 8
        mov     ecx, 8
        mov     edx, 10
        mov     r8d, 1
        call    usb_bot_command
        test    eax, eax
        jnz     .out
        cmp     edx, 8
        jne     .out
        movzx   eax, word [rbp+usb_bot_data]
        xchg    al, ah
        cmp     eax, 6
        jb      .out
        test    byte [rbp+usb_bot_data + 3], SCSI_MODE_WP
.protect:
        jnz     .out
        call    usb_bot_flush
        test    eax, eax
        jnz     .out
        mov     byte [rbp+usb_bot_probe_readonly], 0
.out:
        add     rsp, 40
        ret

usb_bot_flush:
        ; A zero LBA and length synchronize the full logical unit.
        mov     qword [rbp+usb_bot_cbw + USB_BOT_CDB], SCSI_SYNC_CACHE10
        mov     qword [rbp+usb_bot_cbw + USB_BOT_CDB + 8], 0
        xor     ecx, ecx
        mov     edx, 10
        xor     r8d, r8d
        jmp     usb_bot_command

if XHCI_INSTANCE = 0
; Public block ABI. The current FAT32 layer uses 512-byte sectors.
blk_usb_read:
        xor     r9d, r9d
        jmp     blk_usb_transfer

blk_usb_flush:
        mov     r9d,2
        jmp     blk_usb_transfer

blk_usb_write:
        mov     r9d, 1
blk_usb_transfer:
        input_enter
        mov     eax,[blk_active_medium]
        mov     r10,[blk_usb_context+rax*8]
        test    r10,r10
        jz      usb_bot_transfer_unit.absent
        ; Preserve the public backend identity for flush, mount and disk info.
        cmp     byte [r10+usb_unit_host],1
        je      xhci2.usb_bot_transfer_unit
end if
usb_bot_transfer_unit:
        mov     rbp,[r10+usb_unit_device]
        test    rbp,rbp
        jz      .absent
        cmp     dword [rbp+usb_bot_slot],0
        je      .absent
        test    r9d,r9d
        jz      .validate
        cmp     byte [r10+usb_unit_readonly],0
        jne     .protected
.validate:
        mov     al,[r10+usb_unit_lun]
        mov     [rbp+usb_bot_lun],al
        cmp     r9d,2
        je      .flush
        test    rdx, rdx
        jz      .fault
        test    r8, r8
        jz      .invalid
        mov     rax, rcx
        add     rax, r8
        jc      .range
        cmp     rax,[r10+usb_unit_capacity]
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
        test    ebx, ebx
        jz      .cdb
        mov     rsi, rdi
        lea     rdi, [rbp+usb_bot_data]
        mov     ecx, r15d
        shr     ecx, 3
        rep movsq
        mov     rdi, rsi
.cdb:
        mov     qword [rbp+usb_bot_cbw+USB_BOT_CDB],0
        mov     qword [rbp+usb_bot_cbw+USB_BOT_CDB+8],0
        lea     rax,[r12+r14-1]
        shr     rax,32
        jnz     .cdb16
        lea     eax,[rbx*2+SCSI_READ10]
        mov     [rbp+usb_bot_cbw+USB_BOT_CDB],al
        mov     eax, r12d
        bswap   eax
        mov     dword [rbp+usb_bot_cbw + USB_BOT_CDB + 2], eax
        mov     [rbp+usb_bot_cbw + USB_BOT_CDB + 8], r14b
        mov     edx, 10
        jmp     .request
.cdb16:
        lea     eax,[rbx*2+SCSI_READ16]
        mov     [rbp+usb_bot_cbw+USB_BOT_CDB],al
        mov     rax,r12
        bswap   rax
        mov     qword [rbp+usb_bot_cbw+USB_BOT_CDB+2],rax
        mov     [rbp+usb_bot_cbw+USB_BOT_CDB+13],r14b
        mov     edx,16
.request:
        mov     ecx, r15d
        mov     r8d, ebx
        xor     r8d, 1
        call    usb_bot_command
        test    eax, eax
        jnz     .command_failed
        cmp     edx, r15d
        jne     .transfer_failed
        test    ebx, ebx
        jnz     .advance
        lea     rsi, [rbp+usb_bot_data]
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
.flush:
        call    usb_bot_flush
        test    eax,eax
        jz      .out
.command_failed:
        cmp     byte [rbp+usb_bot_check_condition],0
        je      .out
        mov     eax,[blk_active_medium]
        mov     r8,[blk_usb_context+rax*8]
        call    usb_bot_check_medium
        mov     eax,BLK_EIO
        jmp     .out
.protected:
        mov     eax,BLK_EPERM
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

if XHCI_INSTANCE = 0
; Select the next initialized, unbound disk for a physical-medium slot.
blk_usb_init:
        lea     rcx,[usb_bot_units]
        mov     edx,USB_BOT_UNIT_LIMIT
.next:
        cmp     qword [rcx+usb_unit_capacity],0
        je      .advance
        cmp     byte [rcx+usb_unit_fs_insert],0
        je      .advance
        cmp     dword [rcx+usb_unit_medium],0
        je      blk_usb_bind
.advance:
        add     rcx,USB_BOT_UNIT_BYTES
        dec     edx
        jnz     .next
        mov     eax,BLK_ENOENT
        ret

; RCX = ready BOT disk. Associate it with the active physical-medium slot.
blk_usb_bind:
        mov     eax,[blk_active_medium]
        mov     [blk_usb_context+rax*8],rcx
        inc     eax
        mov     [rcx+usb_unit_medium],eax
        mov     byte [rcx+usb_unit_fs_insert],0
        mov     rax,[rcx+usb_unit_capacity]
        mov     [blk_capacity],rax
        mov     qword [blk_backend],blk_usb_read
        mov     qword [blk_write_backend],blk_usb_write
        mov     al,[rcx+usb_unit_readonly]
        mov     [blk_readonly],al
        mov     qword [blk_ready],1
        xor     eax,eax
        ret

; RCX = BOT disk bound to the active physical-medium slot.
blk_usb_unbind:
        mov     eax,[blk_active_medium]
        mov     qword [blk_usb_context+rax*8],0
        mov     dword [rcx+usb_unit_medium],0
        mov     byte [rcx+usb_unit_fs_remove],0
        cmp     byte [rcx+usb_unit_detached],0
        je      .clear_backend
        mov     qword [rcx+usb_unit_device],0
.clear_backend:
        xor     eax,eax
        mov     [blk_ready],rax
        mov     [blk_backend],rax
        mov     [blk_write_backend],rax
        mov     [blk_capacity],rax
        mov     [blk_readonly],al
        ret

end if

; Controller initialization failed before any disk could be bound.
usb_bot_abandon_init:
        lea     rax,[usb_bot_units]
        mov     ecx,USB_BOT_UNIT_LIMIT
.next:
        cmp     byte [rax+usb_unit_host],XHCI_INSTANCE
        jne     .advance
        mov     qword [rax+usb_unit_device],0
        mov     qword [rax+usb_unit_capacity],0
        mov     byte [rax+usb_unit_fs_insert],0
.advance:
        add     rax,USB_BOT_UNIT_BYTES
        dec     ecx
        jnz     .next
        ret
