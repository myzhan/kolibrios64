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
        driver_row driver_count_flag,input_usb_devices,INPUT_PS2_KBD,DRIVER_CLASS_INPUT,'USB HID keyboard'
        driver_row driver_count_flag,input_usb_devices,INPUT_PS2_MOUSE,DRIVER_CLASS_INPUT,'USB HID pointer'
        driver_row driver_count_byte,serial_mouse_state,1,DRIVER_CLASS_INPUT,'Serial mouse'
        driver_row driver_count_block,blk_ramdisk_read,0,DRIVER_CLASS_STORAGE,'Boot RAM disk'
        driver_row driver_count_block,blk_virtio_read,0,DRIVER_CLASS_STORAGE,'VirtIO block'
        driver_row driver_count_block,ata_read,0,DRIVER_CLASS_STORAGE,'PCI IDE ATA'
        driver_row driver_count_block,ahci_read,0,DRIVER_CLASS_STORAGE,'SATA AHCI'
        driver_row driver_count_block,atapi_read,0,DRIVER_CLASS_STORAGE,'ATAPI optical'
        driver_row driver_count_block,blk_tmpdisk_read,0,DRIVER_CLASS_STORAGE,'Temporary disk'
        driver_row driver_count_block,blk_image_read,0,DRIVER_CLASS_STORAGE,'File-backed disk'
        driver_row driver_count_flag,sdhci_online,1,DRIVER_CLASS_STORAGE,'SDHCI'
        driver_row driver_count_slots,usb_bot_devices+usb_bot_slot,(USB_BOT_DEVICE_BYTES shl 32) or USB_BOT_LIMIT,DRIVER_CLASS_STORAGE,'USB mass storage BOT'
        driver_row driver_count_network,0,0,DRIVER_CLASS_NETWORK,'Ethernet'
        driver_row driver_count_byte,pcm_backend,PCM_AC97,DRIVER_CLASS_AUDIO,'AC97 PCM'
        driver_row driver_count_byte,pcm_backend,PCM_HDA,DRIVER_CLASS_AUDIO,'Intel HDA'
        driver_row driver_count_byte,pcm_backend,PCM_SB16,DRIVER_CLASS_AUDIO,'Sound Blaster 16'
        driver_row driver_count_byte,pcm_backend,PCM_ES137X,DRIVER_CLASS_AUDIO,'Ensoniq AudioPCI'
        driver_row driver_count_byte,pcm_backend,PCM_CMI8X38,DRIVER_CLASS_AUDIO,'C-Media CMI8x38'
        driver_row driver_count_byte,pcm_backend,PCM_FM801,DRIVER_CLASS_AUDIO,'ForteMedia FM801'
        driver_row driver_count_byte,pcm_backend,PCM_VIA_AC97,DRIVER_CLASS_AUDIO,'VIA AC97'
        driver_row driver_count_flag,xhci_online,1,DRIVER_CLASS_USB,'PCI xHCI'
        driver_row driver_count_slots,xhci_hubs+XHCI_HUB_SLOT,(XHCI_HUB_BYTES shl 32) or XHCI_HUB_LIMIT,DRIVER_CLASS_USB,'USB hub'
        driver_row driver_count_slots,usb_serial_ftdi+usb_serial_slot,1,DRIVER_CLASS_SERIAL,'FT232 UART'
        driver_row driver_count_slots,usb_serial_acm+usb_serial_slot,1,DRIVER_CLASS_SERIAL,'CDC-ACM UART'
        driver_row driver_count_acpi,0,0,DRIVER_CLASS_PLATFORM,'ACPI power'
.end:
assert (driver_sources.end-driver_sources)/64 <= DRIVER_RECORD_LIMIT
