; Commit pending per-disk media changes from the serialized desktop pump.
; Handle removals before inserts so the latter can reuse vacant slots.
fs_usb_poll:
        fs_enter
        call    ehci_poll_port
        call    uhci_poll_ports
        call    ohci_poll_ports
        call    usb1_poll_hubs
        call    usb1_keyboard_poll
        call    usb_bot_poll_media
        call    xhci2.usb_bot_poll_media
        lea     rbp,[usb_bot_units]
        mov     r12d,USB_BOT_UNIT_LIMIT
.remove:
        cmp     byte [rbp+usb_unit_fs_remove],0
        je      .next_remove
        call    fs_usb_unmount
.next_remove:
        add     rbp,USB_BOT_UNIT_BYTES
        dec     r12d
        jnz     .remove

        lea     rbp,[usb_bot_units]
        mov     r12d,USB_BOT_UNIT_LIMIT
.insert:
        cmp     byte [rbp+usb_unit_fs_insert],0
        je      .next_insert
        call    fs_usb_mount
.next_insert:
        add     rbp,USB_BOT_UNIT_BYTES
        dec     r12d
        jnz     .insert
        fs_leave
        ret

; RBP = retiring disk. Keep other disks and their file handles live.
fs_usb_unmount:
        fs_enter
        mov     r14d,[fs_active_volume]
        test    r14d,r14d
        js      .out
        mov     ebx,[rbp+usb_unit_medium]
        mov     byte [rbp+usb_unit_fs_remove],0
        sub     ebx,1
        jb      .out
        mov     r15d,[blk_active_medium]
        call    fs_removable_select
        mov     ecx,ebx
        call    fs_forget_removable_medium
        mov     rcx,rbp
        call    blk_usb_unbind
        call    fs_removable_restore
.out:
        fs_leave
        ret

; RBP = newly inserted disk. Leave the request pending if there is
; no free usable slot, so a later removal can make room for this disk.
fs_usb_mount:
        fs_enter
        mov     r14d,[fs_active_volume]
        test    r14d,r14d
        js      .out
        mov     r15d,[blk_active_medium]
        mov     eax,-1
        call    fs_removable_slot
        jc      .out
        call    fs_removable_select
        mov     rcx,rbp
        call    blk_usb_bind
        call    fs_scan_medium
        test    eax,eax
        jz      .restore
        mov     rcx,rbp
        call    blk_usb_unbind
.restore:
        call    fs_removable_restore
.out:
        fs_leave
        ret

; EAX = preferred slot (-1 for any). R15D = current block medium.
; EBX receives a reusable block slot, CF if all usable slots are occupied.
fs_removable_slot:
        sub     rsp,40
        mov     ebx,eax
        mov     ecx,r15d
        call    blk_save_medium
        cmp     ebx,BLK_MAX_MEDIA
        jae     .any
        call    .usable
        jnc     .out
.any:
        xor     ebx,ebx
.next:
        call    .usable
        jnc     .out
        inc     ebx
        cmp     ebx,BLK_MAX_MEDIA
        jb      .next
        stc
.out:
        lea     rsp,[rsp+40]
        ret
.usable:
        imul    eax,ebx,BLK_MEDIUM_BYTES
        cmp     qword [blk_media+rax+BLK_MEDIUM_READ],0
        jne     .busy
        imul    eax,ebx,AHCI_DEVICE_BYTES
        cmp     qword [ahci_devices+rax+AHCI_DEVICE_PORT],0
        jne     .busy
        cmp     dword [fs_volume_count],FS_MAX_VOLUMES
        jb      .free
        xor     edx,edx
        lea     rcx,[fs_volume_geometry]
.partition:
        cmp     [fs_volume_medium+rdx],bl
        jne     .advance
        cmp     qword [rcx],0
        je      .free
.advance:
        add     rcx,FS_VOLUME_GEOMETRY
        inc     edx
        cmp     edx,FS_MAX_VOLUMES
        jb      .partition
.busy:
        stc
        ret
.free:
        clc
        ret

; EBX = changed medium, R14D/R15D = saved volume and block medium.
fs_removable_select:
        mov     al,[fs_write_failed]
        mov     [fs_volume_failed+r14],al
        mov     dword [fs_active_volume],-1
        mov     ecx,ebx
        jmp     blk_select_medium

fs_removable_restore:
        inc     qword [fs_media_generation]
fs_removable_restore_state:
        sub     rsp,40
        mov     qword [fs_sec_valid],0
        mov     qword [fs_fat_sector_tag],-1
        mov     qword [fs_iso_cached],-1
        mov     eax,r14d
        call    fs_select_volume
        mov     ecx,r15d
        call    blk_select_medium
        add     rsp,40
        ret
