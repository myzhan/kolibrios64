; Report live bindings from their owning subsystems in native records.
; No driver entry points or kernel addresses occur in the exported buffer.
driver_snapshot:
        app_enter
        mov     r13,rdi
        lea     r12,[driver_sources]
        xor     r14d,r14d
.source:
        mov     rdx,[r12+8]
        mov     r8,[r12+16]
        xor     r10d,r10d                ; optional name returned by the probe
        call    qword [r12]
        test    eax,eax
        jz      .advance
        mov     [r13+DRIVER_RECORD_COUNT],eax
        mov     eax,[r12+24]
        mov     [r13+DRIVER_RECORD_CLASS],eax
        lea     rsi,[r12+32]
        test    r10,r10
        cmovnz  rsi,r10
        lea     rdi,[r13+DRIVER_RECORD_NAME]
        xor     eax,eax
        mov     ecx,4
        rep stosq
        lea     rdi,[r13+DRIVER_RECORD_NAME]
        mov     ecx,DRIVER_RECORD_SIZE-DRIVER_RECORD_NAME-1
.copy_name:
        lodsb
        test    al,al
        jz      .record_ready
        stosb
        loop    .copy_name
.record_ready:
        add     r13,DRIVER_RECORD_SIZE
        inc     r14d
.advance:
        add     r12,64
        lea     rax,[driver_sources.end]
        cmp     r12,rax
        jb      .source
        ; Include registered services, never half-loaded or retiring ones.
        lea     r12,[service_slots]
        mov     ebx,DRIVER_SERVICE_LIMIT
.service:
        cmp     dword [r12+service_state],SERVICE_IDLE
        jb      .skip
        mov     dword [r13+DRIVER_RECORD_CLASS],DRIVER_CLASS_PLATFORM
        mov     dword [r13+DRIVER_RECORD_COUNT],1
        lea     rdi,[r13+DRIVER_RECORD_NAME]
        lea     rsi,[r12+service_name]
        movsq
        movsq
        xor     eax,eax
        stosq
        stosq
        inc     r14d
        add     r13,DRIVER_RECORD_SIZE
.skip:
        add     r12,SERVICE_BYTES
        dec     ebx
        jnz     .service
        mov     eax,r14d
        app_leave
        ret

driver_count_flag:
        xor     eax,eax
        test    [rdx],r8b
        setnz   al
        ret

driver_count_byte:
        xor     eax,eax
        cmp     [rdx],r8b
        sete    al
        ret

; The PCI host counters include quarantined controllers whose schedules
; cannot be freed. Only list controllers still accepting transfers.
macro usb_host_probe label_,counter_,stride_
label_:
        mov     ecx,[counter_]
        xor     eax,eax
        test    ecx,ecx
        jz      .done
.next:
        cmp     byte [rdx],1
        adc     eax,0
        add     rdx,stride_
        dec     ecx
        jnz     .next
.done:
        ret
end macro
usb_host_probe driver_count_ehci,ehci_host_count,EHCI_HOST_BYTES
usb_host_probe driver_count_uhci,uhci_host_count,UHCI_HOST_BYTES
usb_host_probe driver_count_ohci,ohci_host_count,OHCI_HOST_BYTES

; Count independent Boot and report keyboards, including those on a
; composite xHCI endpoint. One bound interface is one keyboard.
driver_count_usb_pointers:
        xor     eax,eax
        lea     rdx,[xhci_all_endpoints]
        mov     ecx,XHCI_TOTAL_ENDPOINTS + USB1_KEY_LIMIT
.next:
        movzx   r8d,byte [rdx+XHCI_HID_POINTER]
        add     eax,r8d
        add     rdx,XHCI_HID_ENDPOINT_SIZE
        loop    .next
        ret

driver_count_usb_keyboards:
        mov     eax,[usb1_typing_count]
        lea     rdx,[xhci_all_endpoints]
        mov     r8d,XHCI_HOST_LIMIT
.host:
        xor     ecx,ecx
.next:
        cmp     dword [rdx+XHCI_HID_SLOT],0
        je      .skip
        cmp     ecx,XHCI_KEYBOARD_LIMIT
        jb      .keyboard
        test    dword [rdx+XHCI_HID_LAYOUT],4
        jz      .skip
.keyboard:
        inc     eax
.skip:
        add     rdx,XHCI_HID_ENDPOINT_SIZE
        inc     ecx
        cmp     ecx,XHCI_HID_ENDPOINTS
        jb      .next
        dec     r8d
        jnz     .host
        ret

driver_count_usb_storage:
        sub     rsp,40
        call    driver_count_slots
        add     rsp,40
        xor     r11d,r11d
        jmp     driver_count_usb12

driver_count_usb_hubs:
        sub     rsp,40
        call    driver_count_slots
        mov     [rsp+32],eax
        lea     rdx,[xhci2.xhci_hubs+XHCI_HUB_SLOT]
        mov     r8,(XHCI_HUB_BYTES shl 32) or XHCI_HUB_LIMIT
        call    driver_count_slots
        add     eax,[rsp+32]
        add     rsp,40
        mov     r11d,1

; Count one device per bound port, not one per LUN. Nested hubs have a
; live slot but must not be reported as disks.
driver_count_usb12:
        sub     rsp,40
        lea     rdx,[ehci_bot]
        mov     ecx,[ehci_port_count]
        call    .range
        lea     rdx,[ohci_bot]
        mov     ecx,[ohci_port_count]
        call    .range
        lea     rdx,[uhci_bot]
        mov     ecx,[uhci_port_count]
        call    .range
        lea     rdx,[usb1_children]
        mov     ecx,USB1_CHILD_LIMIT
        add     rsp,40
.range:
        test    ecx,ecx
        jz      .done
.next:
        cmp     dword [rdx+usb_bot_slot],0
        je      .skip
        cmp     qword [rdx+usb1_keyboard],0
        jne     .skip
        cmp     byte [rdx+usb1_hub_ports],0
        setne   r9b
        cmp     r9b,r11b
        jne     .skip
        inc     eax
.skip:
        add     rdx,USB_BOT_DEVICE_BYTES
        dec     ecx
        jnz     .next
.done:
        ret

driver_count_slots:
        xor     eax,eax
        mov     ecx,r8d
        shr     r8,32
.slot:
        cmp     dword [rdx],0
        setne   r9b
        movzx   r9d,r9b
        add     eax,r9d
        add     rdx,r8
        dec     ecx
        jnz     .slot
        ret

driver_count_display_gop:
        xor     eax,eax
        cmp     dword [video_gop_width],0
        je      .none
        cmp     byte [video_gpu_online],0
        sete    al
.none:
        ret

driver_count_acpi:
        xor     eax,eax
        mov     cx,[acpi_pm1_port]
        or      cx,[acpi_reset_port]
        setnz   al
        ret

driver_count_block:
        xor     eax,eax
        xor     ecx,ecx
        lea     r8,[blk_media]
.slot:
        cmp     ecx,[blk_active_medium]
        je      .selected
        cmp     qword [r8+BLK_MEDIUM_READY],0
        je      .next
        cmp     [r8+BLK_MEDIUM_READ],rdx
        jmp     .match
.selected:
        cmp     qword [blk_ready],0
        je      .next
        cmp     [blk_backend],rdx
.match:
        sete    r9b
        movzx   r9d,r9b
        add     eax,r9d
.next:
        add     r8,BLK_MEDIUM_BYTES
        inc     ecx
        cmp     ecx,BLK_MEDIA_SLOTS
        jb      .slot
        ret

driver_count_dword:
        mov     eax,[rdx]
        ret

; All PCM drivers share a single active backend.
driver_count_pcm:
        movzx   eax,byte [pcm_backend]
        test    eax,eax
        jz      .done
        lea     rdx,[pcm_driver_names]
.next:
        cmp     [rdx],al
        je      .found
        add     rdx,32
        lea     rcx,[pcm_driver_names.end]
        cmp     rdx,rcx
        jb      .next
        xor     eax,eax
.done:
        ret
.found:
        lea     r10,[rdx+1]
        mov     eax,1
        ret

macro pcm_driver_name backend*,name*
        local row
row:
        db backend,name,0
        db (32-($-row)) dup 0
end macro

pcm_driver_names:
        pcm_driver_name PCM_AC97,'AC97 PCM'
        pcm_driver_name PCM_HDA,'Intel HDA'
        pcm_driver_name PCM_SB16,'Sound Blaster 16'
        pcm_driver_name PCM_ES137X,'Ensoniq AudioPCI'
        pcm_driver_name PCM_CMI8X38,'C-Media CMI8x38'
        pcm_driver_name PCM_FM801,'ForteMedia FM801'
        pcm_driver_name PCM_VIA_AC97,'VIA AC97'
        pcm_driver_name PCM_EMU10K1X,'Creative EMU10K1X'
        pcm_driver_name PCM_GEODE,'Geode AC97'
.end:

driver_count_network:
        xor     eax,eax
        cmp     byte [net_ready],0
        je      .none
        mov     eax,[net_driver_kind]
        call    net_device_name
        mov     r10,rcx
        mov     eax,1
.none:
        ret

include '../../user/common/net-device.inc'

macro driver_row probe*,argument*,option*,category*,name*
        local label
        dq probe,argument,option
        dd category,0
label:
        db name,0
        db (32-($-label)) dup 0
end macro

align 8
driver_sources:
        driver_row driver_count_display_gop,0,0,DRIVER_CLASS_DISPLAY,'UEFI GOP'
        driver_row driver_count_flag,video_gpu_online,1,DRIVER_CLASS_DISPLAY,'VirtIO GPU'
        driver_row driver_count_flag,input_ps2_devices,INPUT_PS2_KBD,DRIVER_CLASS_INPUT,'PS/2 keyboard'
        driver_row driver_count_flag,input_ps2_devices,INPUT_PS2_MOUSE,DRIVER_CLASS_INPUT,'PS/2 mouse'
        driver_row driver_count_usb_keyboards,0,0,DRIVER_CLASS_INPUT,'USB HID keyboard'
        driver_row driver_count_usb_pointers,0,0,DRIVER_CLASS_INPUT,'USB HID pointer'
        driver_row driver_count_flag,i2c_online,INPUT_PS2_MOUSE,DRIVER_CLASS_INPUT,'I2C HID pointer'
        driver_row driver_count_byte,serial_mouse_state,1,DRIVER_CLASS_INPUT,'Serial mouse'
        driver_row driver_count_block,blk_ramdisk_read,0,DRIVER_CLASS_STORAGE,'Boot RAM disk'
        driver_row driver_count_block,blk_virtio_read,0,DRIVER_CLASS_STORAGE,'VirtIO block'
        driver_row driver_count_block,ata_read,0,DRIVER_CLASS_STORAGE,'PCI IDE ATA'
        driver_row driver_count_block,ahci_read,0,DRIVER_CLASS_STORAGE,'SATA AHCI'
        driver_row driver_count_block,atapi_read,0,DRIVER_CLASS_STORAGE,'ATAPI optical'
        driver_row driver_count_block,blk_tmpdisk_read,0,DRIVER_CLASS_STORAGE,'Temporary disk'
        driver_row driver_count_block,blk_image_read,0,DRIVER_CLASS_STORAGE,'File-backed disk'
        driver_row driver_count_flag,sdhci_online,1,DRIVER_CLASS_STORAGE,'SDHCI'
        driver_row driver_count_usb_storage,usb_bot_all_devices+usb_bot_slot,(USB_BOT_DEVICE_BYTES shl 32) or (XHCI_HOST_LIMIT * USB_BOT_LIMIT),DRIVER_CLASS_STORAGE,'USB mass storage BOT'
        driver_row driver_count_network,0,0,DRIVER_CLASS_NETWORK,'Ethernet'
        driver_row driver_count_pcm,0,0,DRIVER_CLASS_AUDIO,'PCM'
        driver_row driver_count_byte,mpu401_present,1,DRIVER_CLASS_AUDIO,'MPU-401 MIDI UART'
        driver_row driver_count_dword,xhci_host_count,0,DRIVER_CLASS_USB,'PCI xHCI'
        driver_row driver_count_ehci,ehci_hosts+ehci_failed,0,DRIVER_CLASS_USB,'PCI EHCI'
        driver_row driver_count_uhci,uhci_hosts+uhci_failed,0,DRIVER_CLASS_USB,'PCI UHCI'
        driver_row driver_count_ohci,ohci_hosts+ohci_failed,0,DRIVER_CLASS_USB,'PCI OHCI'
        driver_row driver_count_usb_hubs,xhci_hubs+XHCI_HUB_SLOT,(XHCI_HUB_BYTES shl 32) or XHCI_HUB_LIMIT,DRIVER_CLASS_USB,'USB hub'
        driver_row driver_count_slots,usb_serial_ftdi+usb_serial_slot,((xhci2.usb_serial_ftdi-usb_serial_ftdi) shl 32) or 2,DRIVER_CLASS_SERIAL,'FTDI UART'
        driver_row driver_count_slots,usb_serial_acm+usb_serial_slot,((xhci2.usb_serial_acm-usb_serial_acm) shl 32) or 2,DRIVER_CLASS_SERIAL,'CDC-ACM UART'
        driver_row driver_count_acpi,0,0,DRIVER_CLASS_PLATFORM,'ACPI power'
        driver_row driver_count_dword,platform_aml_registry+12,0,DRIVER_CLASS_PLATFORM,'ACPI EC'
        driver_row driver_count_dword,platform_aml_registry,0,DRIVER_CLASS_PLATFORM,'ACPI battery'
        driver_row driver_count_dword,platform_aml_registry+4,0,DRIVER_CLASS_PLATFORM,'ACPI adapter'
.end:
assert (driver_sources.end-driver_sources)/64 + DRIVER_SERVICE_LIMIT <= DRIVER_RECORD_LIMIT
