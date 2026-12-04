; Optical drives register at boot, including empty trays. Allocate a volume
; at the first successful ISO mount. Keep its number across media changes.
fs_optical_discover:
        fs_enter
        mov     r15d,[fs_active_volume]
        test    r15d,r15d
        js      .out
        xor     r12d,r12d
.drive:
        mov     r13d,[fs_volume_count]
        cmp     r13d,FS_MAX_VOLUMES
        jae     .out
        imul    eax,r12d,BLK_MEDIUM_BYTES
        cmp     qword [blk_media+rax+BLK_MEDIUM_READ],atapi_read
        jne     .next
        xor     ecx,ecx
.assigned:
        cmp     ecx,r13d
        jae     .probe
        cmp     [fs_volume_medium+rcx],r12b
        je      .next
        inc     ecx
        jmp     .assigned
.probe:
        mov     [fs_volume_medium+r13],r12b
        mov     eax,r13d
        call    fs_select_volume
        call    fs_optical_mount_selected
        test    eax,eax
        jnz     .restore
        inc     dword [fs_volume_count]
.restore:
        mov     eax,r15d
        call    fs_select_volume
.next:
        inc     r12d
        cmp     r12d,BLK_MAX_MEDIA
        jb      .drive
.out:
        fs_leave
        ret

; Check the disc before a pathname operation. Only pathname operations
; may bind to a newly inserted disc; descriptor operations never remount.
fs_optical_mount_selected:
        fs_enter
        cmp     dword [fs_iso_blocks],0
        je      .probe
        call    atapi_check_medium
        test    eax,eax
        jz      .out
.probe:
        call    fs_optical_clear_live
        ; Drain an attention condition and read capacity before parsing
        ; descriptors. A transient not-ready state can be retried on open.
        call    atapi_measure
        test    eax,eax
        jnz     .publish
        mov     ecx,[ata_disc_session]
        call    fs_iso_mount
.publish:
        mov     ebx,eax
        mov     eax,[fs_active_volume]
        call    fs_store_geometry
        mov     eax,ebx
.out:
        fs_leave
        ret

; Forget filesystem state after a tray command on blk_active_medium.
; Keep the volume number even when the tray is empty.
fs_optical_forget_medium:
        fs_enter
        mov     edx,[blk_active_medium]
        xor     ebx,ebx
.next:
        cmp     ebx,[fs_volume_count]
        jae     .out
        cmp     [fs_volume_medium+rbx],dl
        je      .clear
        inc     ebx
        jmp     .next
.clear:
        imul    eax,ebx,FS_VOLUME_GEOMETRY
        lea     rdi,[fs_volume_geometry+rax]
        mov     ecx,FS_VOLUME_GEOMETRY/8
        xor     eax,eax
        rep     stosq
        cmp     ebx,[fs_active_volume]
        jne     .out
        call    fs_optical_clear_live
.out:
        fs_leave
        ret

fs_optical_clear_live:
        xor     eax,eax
        lea     rdi,[fs_ready]
        mov     ecx,FS_VOLUME_GEOMETRY/8
        rep     stosq
        mov     qword [fs_sec_valid],0
        mov     qword [fs_fat_sector_tag],-1
        mov     qword [fs_iso_cached],-1
        ret

; RBX descriptor. Caller has selected its volume. Preserve the buffer,
; length and seek mode living in the volatile argument registers.
FS_FD_DISC_EPOCH = FS_FD_ENTRY_OFFSET
fs_optical_validate_fd:
        cmp     qword [blk_backend],atapi_read
        je      .optical
        xor     eax,eax
        ret
.optical:
        mov     rax,[ata_disc_epoch]
        cmp     [rbx+FS_FD_DISC_EPOCH],rax
        jne     .stale
        sub     rsp,56
        mov     [rsp+32],rdx
        mov     [rsp+40],r8
        call    atapi_check_medium
        mov     rdx,[rsp+32]
        mov     r8,[rsp+40]
        add     rsp,56
        ret
.stale:
        mov     eax,FS_EIO
        ret
