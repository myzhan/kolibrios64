; The input decoder only queues launches. The desktop loop handles file
; access and process creation outside keyboard interrupt context.
HOTKEY_QUEUE_SIZE = 16
HOTKEY_KEY_COUNT = HOTKEY_RAW_MASK + 1
HOTKEY_VOLUME_BASE = HOTKEY_LIMIT
HOTKEY_MEDIA_BASE = HOTKEY_VOLUME_BASE + PCM_VOLUME_TOGGLE + 1
HOTKEY_CLASSIC_BASE = HOTKEY_MEDIA_BASE + PCM_VOLUME_TOGGLE + 1

; EAX make code. Return modifier bit index or -1.
desktop_hotkey_modifier:
        mov     edx, eax
        cmp     edx, 0x1d
        je      .left_ctrl
        cmp     edx, 0x11d
        je      .right_ctrl
        cmp     edx, 0x38
        je      .left_alt
        cmp     edx, 0x138
        je      .right_alt
        cmp     edx, 0x2a
        je      .left_shift
        cmp     edx, 0x36
        je      .right_shift
        mov     edx, -1
        ret
.left_ctrl:
        mov     edx, 2
        ret
.right_ctrl:
        mov     edx, 3
        ret
.left_alt:
        mov     edx, 4
        ret
.right_alt:
        mov     edx, 5
        ret
.left_shift:
        xor     edx, edx
        ret
.right_shift:
        mov     edx, 1
        ret

; R10D is the decoded Set 1 event. Preserve R8 and R10. CF marks a
; consumed event, including repeats and release of a matched key.
desktop_hotkey_input:
        call    desktop_angle_key
        mov     eax, r10d
        and     eax, HOTKEY_RAW_MASK
        jz      .pass
        call    desktop_hotkey_modifier
        test    edx, edx
        js      .key
        test    r10b, INPUT_SCANCODE_BREAK
        jnz     .release_modifier
        mov     eax,[desktop_hotkey_mods]
        bts     [desktop_hotkey_mods], edx
        jc      .pass
        mov     byte [desktop_layout_pending],0
        call    app_hotkey_modifier
        jc      .consume
        mov     ecx,[desktop_hotkey_mods]
        test    ecx,48
        jnz     .pass
        cmp     ecx,3                   ; both Shift keys, without Ctrl or Alt
        je      .cycle_layout
        test    ecx,3
        jz      .pass
        test    ecx,12
        jz      .pass
        test    eax,3
        jz      .cycle_layout
        test    eax,12
        jnz     .pass
.cycle_layout:
        ; A bare chord changes layout on release. Ctrl+Shift+S and other
        ; application shortcuts must keep the current keymap.
        mov     byte [desktop_layout_pending],1
        jmp     .pass
.release_modifier:
        btr     [desktop_hotkey_mods], edx
        jnc     .pass
        cmp     byte [desktop_layout_pending],0
        je      .notify_release
        mov     byte [desktop_layout_pending],0
        push    rdx
        call    desktop_keyboard_cycle
        pop     rdx
.notify_release:
        call    app_hotkey_modifier
        pushfq
        cmp     edx,4
        jb      .modifier_done
        test    dword [desktop_hotkey_mods],48
        jnz     .modifier_done
        test    byte [desktop_switch_release_pending],1
        jz      .modifier_done
        mov     eax,[desktop_hotkey_write]
        mov     [desktop_switch_release_at],eax
        mov     byte [desktop_switch_release_pending],2
.modifier_done:
        popfq
        ret
.key:
        lea     rcx, [desktop_hotkey_down]
        movzx   edx, byte [rcx + rax]
        test    r10b, INPUT_SCANCODE_BREAK
        jnz     .release
        mov     byte [desktop_layout_pending],0
        cmp     edx, 3                 ; a held built-in volume chord may repeat
        je      .repeat_volume
        test    edx, edx
        jnz     .previous
        mov     byte [rcx + rax], 1
        cmp     byte [desktop_super_down],0
        je      .plain_make
        mov     byte [desktop_super_used],1
.plain_make:
        call    app_hotkey_key
        jnc     .unclaimed
        mov     byte [rcx+rax],2
        jmp     .consume
.unclaimed:
        cmp     eax, 0x3a              ; Caps Lock keeps its normal role
        je      .pass
        cmp     eax, 0x12a             ; synthetic Shift around Print Screen
        je      .pass
        cmp     eax, 0x136
        je      .pass
        mov     edx, [desktop_hotkey_mods]
        shl     edx, HOTKEY_SIDE_SHIFT
        or      eax, edx
        cmp     qword [desktop_menu_flag], 0
        jne     .find
        mov     rdx, [app_window_front]
        test    rdx, rdx
        jz      .find
        mov     rdx, [rdx + task_pid]
        cmp     rdx, [desktop_hotkey_owner]
        jne     .find
        cmp     dword [desktop_hotkey_captured], 0
        jne     .pass
        cmp     byte [desktop_hotkey_capture_mode], HOTKEY_CAPTURE_EITHER
        jne     .record
        call    desktop_hotkey_generic
.record:
        mov     [desktop_hotkey_captured], eax
        jmp     .pass
.find:
        call    desktop_hotkey_find
        jc      .enqueue
        test    eax, HOTKEY_SIDE_MASK
        jz      .classic
        ; Exact bindings take precedence over the matching generic one,
        ; regardless of which slot was configured first.
        call    desktop_hotkey_generic
        call    desktop_hotkey_find
        jc      .enqueue
.classic:
        mov     edx,eax
        and     edx,HOTKEY_RAW_MASK
        cmp     edx,0x15b
        je      .super
        cmp     edx,0x15c
        je      .super
        call    desktop_classic_hotkey
        jc      .enqueue
        cmp     eax,HOTKEY_CTRL or 1
        jne     .volume
        cmp     qword [app_fullscreen_owner],0
        jne     .pass
        mov     byte [desktop_menu_key_pending],1
        mov     byte [rcx+1],2
        jmp     .consume
.super:
        mov     eax,edx
        mov     byte [rcx+rax],2
        jmp     desktop_super_key
.volume:
        mov     edx,eax
        and     edx,HOTKEY_GROUP_MASK
        cmp     edx,HOTKEY_ALT
        jne     .volume_only
        bt      dword [desktop_hotkey_mods],4  ; left Alt; preserve AltGr characters
        jnc     .volume_only
        call    desktop_keyboard_alt_layout
        jnc     .volume_only
        mov     eax,r10d
        and     eax,HOTKEY_RAW_MASK
        mov     byte [rcx+rax],2
        jmp     .consume
.volume_only:
        call    desktop_hotkey_volume_chord
        jnc     .pass
        jmp     .enqueue_volume
.repeat_volume:
        call    desktop_hotkey_generic
        call    desktop_hotkey_volume_chord
        jnc     .consume
.enqueue_volume:
        and     eax, HOTKEY_RAW_MASK
        mov     byte [rcx + rax], 3
        jmp     .queue
.enqueue:
        and     eax, HOTKEY_RAW_MASK
        mov     byte [rcx + rax], 2
.queue:
        call    desktop_hotkey_queue_event
        jmp     .consume
.release:
        mov     byte [rcx + rax], 0
        call    app_hotkey_key
        jc      .consume
        cmp     eax,0x15b
        je      .super_release
        cmp     eax,0x15c
        jne     .previous
.super_release:
        cmp     byte [desktop_super_down],0
        jne     desktop_super_key
.previous:
        cmp     edx, 2
        jae     .consume
.pass:
        clc
        ret
.consume:
        stc
        ret

; R11B = action, CF clear on return. Modifier release remains visible to apps.
desktop_hotkey_queue_event:
        mov     eax, [desktop_hotkey_write]
        mov     edx, eax
        sub     edx, [desktop_hotkey_read]
        cmp     edx, HOTKEY_QUEUE_SIZE
        jae     .done
        and     eax, HOTKEY_QUEUE_SIZE - 1
        lea     rdx, [desktop_hotkey_queue]
        mov     [rdx + rax], r11b
        inc     dword [desktop_hotkey_write]
.done:
        clc
        ret

; EAX is an exact chord. Return the same key with either-side groups.
desktop_hotkey_generic:
        and     eax, HOTKEY_RAW_MASK
        mov     edx, [desktop_hotkey_mods]
        test    edx, 3
        jz      .ctrl
        or      eax, HOTKEY_SHIFT
.ctrl:
        test    edx, 12
        jz      .alt
        or      eax, HOTKEY_CTRL
.alt:
        test    edx, 48
        jz      .done
        or      eax, HOTKEY_ALT
.done:
        ret

; EAX chord, CF set and R11D slot returned on match.
desktop_hotkey_find:
        lea     rdx, [desktop_hotkey_table + 8]
        xor     r11d, r11d
.next:
        cmp     eax, [rdx + HOTKEY_CHORD]
        je      .found
        add     rdx, HOTKEY_RECORD_BYTES
        inc     r11d
        cmp     r11d, HOTKEY_LIMIT
        jb      .next
        clc
        ret
.found:
        stc
        ret

desktop_hotkey_pump:
        mov     eax, [desktop_hotkey_read]
        cmp     byte [desktop_switch_release_pending],2
        jne     .queued
        cmp     eax,[desktop_switch_release_at]
        jne     .queued
        mov     byte [desktop_switch_release_pending],0
        jmp     desktop_switch_commit
.queued:
        cmp     eax, [desktop_hotkey_write]
        je      .done
        inc     dword [desktop_hotkey_read]
        and     eax, HOTKEY_QUEUE_SIZE - 1
        lea     rdx, [desktop_hotkey_queue]
        movzx   eax, byte [rdx + rax]
        cmp     eax,HOTKEY_CLASSIC_BASE
        jae     desktop_classic_hotkey_pump
        cmp     eax, HOTKEY_VOLUME_BASE
        jae     desktop_volume_hotkey
        imul    eax, HOTKEY_RECORD_BYTES
        lea     rcx, [desktop_hotkey_table + 8 + HOTKEY_PATH]
        add     rcx, rax
        lea     rdx, [rcx + HOTKEY_PATH_BYTES]
        mov     qword [desktop_menu_flag], 0
        or      byte [app_window_dirty],APP_OVERLAY
        xor     r8d, r8d
        xor     r9d, r9d
        xor     r10d, r10d
        jmp     app_task_start_path
.done:
        ret

desktop_hotkey_restore:
        desktop_enter
        lea     rcx, [desktop_hotkey_path]
        xor     edx, edx
        call    fs_open
        test    eax, eax
        jnz     .done
        mov     ebp, edx
        mov     ecx, ebp
        lea     rdx, [desktop_hotkey_stage]
        mov     r8d, HOTKEY_TABLE_BYTES + 1
        call    fs_read
        test    eax, eax
        jnz     .close
        cmp     edx, HOTKEY_TABLE_BYTES
        je      .validate
        call    desktop_hotkey_upgrade
        test    eax, eax
        jnz     .close
.validate:
        call    desktop_hotkey_validate
        test    eax, eax
        jnz     .close
        call    desktop_hotkey_publish
.close:
        mov     ecx, ebp
        call    fs_close
.done:
        desktop_leave
        ret

; Expand a prior native table in place. EDX is the exact byte count.
desktop_hotkey_upgrade:
        cmp     dword [desktop_hotkey_stage + 4], HOTKEY_OLD_LIMIT
        jne     .bad
        cmp     edx, HOTKEY_TABLE_V1_BYTES
        je      .v1
        cmp     edx, HOTKEY_TABLE_V2_BYTES
        jne     .bad
        cmp     dword [desktop_hotkey_stage], HOTKEY_MAGIC_V2
        jne     .bad
        jmp     .expand
.v1:
        cmp     dword [desktop_hotkey_stage], HOTKEY_MAGIC_V1
        jne     .bad
.expand:
        lea     rdi, [desktop_hotkey_stage + HOTKEY_NAMES]
        mov     ecx, HOTKEY_LIMIT * HOTKEY_NAME_BYTES / 8
        xor     eax, eax
        rep stosq
        cmp     edx, HOTKEY_TABLE_V1_BYTES
        je      .records
        lea     rsi, [desktop_hotkey_stage + HOTKEY_TABLE_V1_BYTES]
        lea     rdi, [desktop_hotkey_stage + HOTKEY_NAMES]
        mov     r8d, HOTKEY_OLD_LIMIT
.label:
        mov     r9, rdi
        mov     ecx, HOTKEY_OLD_NAME_BYTES / 8
        rep movsq
        mov     rdi, r9
        mov     ecx, HOTKEY_OLD_NAME_BYTES
        repne scasb
        jne     .bad
        lea     rdi, [r9 + HOTKEY_NAME_BYTES]
        dec     r8d
        jnz     .label
.records:
        lea     rdi, [desktop_hotkey_stage + HOTKEY_TABLE_V1_BYTES]
        mov     ecx, (HOTKEY_NAMES - HOTKEY_TABLE_V1_BYTES) / 8
        rep stosq
        mov     dword [desktop_hotkey_stage], HOTKEY_MAGIC
        mov     dword [desktop_hotkey_stage + 4], HOTKEY_LIMIT
        ret
.bad:
        mov     eax, APP_EINVAL
        ret

; Check the complete staged image before committing or publishing it.
desktop_hotkey_validate:
        lea     r9, [desktop_hotkey_stage]
        cmp     dword [r9], HOTKEY_MAGIC
        jne     .bad
        cmp     dword [r9 + 4], HOTKEY_LIMIT
        jne     .bad
        add     r9, 8
        lea     r11, [desktop_hotkey_stage + HOTKEY_NAMES]
        mov     r10d, HOTKEY_LIMIT
.row:
        mov     rdi, r11
        mov     ecx, HOTKEY_NAME_BYTES
        xor     eax, eax
        repne scasb
        jne     .bad
        mov     eax, [r9 + HOTKEY_CHORD]
        test    eax, eax
        jz      .next
        test    eax, not HOTKEY_COMBINED_MASK
        jnz     .bad
        test    eax, HOTKEY_SIDE_MASK
        jz      .raw
        test    eax, HOTKEY_GROUP_MASK
        jnz     .bad
.raw:
        and     eax, HOTKEY_RAW_MASK
        jz      .bad
        cmp     eax, 0x3a
        je      .bad
        cmp     eax, 0x12a
        je      .bad
        cmp     eax, 0x136
        je      .bad
        call    desktop_hotkey_modifier
        test    edx, edx
        jns     .bad
        cmp     byte [r9 + HOTKEY_PATH], '/'
        je      .strings
        cmp     word [r9 + HOTKEY_PATH + 1], ':/'
        jne     .bad
.strings:
        lea     rdi, [r9 + HOTKEY_PATH]
        xor     eax, eax
        mov     ecx, HOTKEY_PATH_BYTES
        repne scasb
        jne     .bad
        lea     rdi, [r9 + HOTKEY_ARGS]
        mov     ecx, HOTKEY_PATH_BYTES
        repne scasb
        jne     .bad
        mov     eax, [r9 + HOTKEY_CHORD]
        lea     rdx, [desktop_hotkey_stage + 8]
.duplicate:
        cmp     rdx, r9
        je      .next
        cmp     eax, [rdx + HOTKEY_CHORD]
        je      .bad
        add     rdx, HOTKEY_RECORD_BYTES
        jmp     .duplicate
.next:
        add     r9, HOTKEY_RECORD_BYTES
        add     r11, HOTKEY_NAME_BYTES
        dec     r10d
        jnz     .row
        xor     eax, eax
        ret
.bad:
        mov     eax, APP_EINVAL
        ret

desktop_hotkey_publish:
        lea     rsi, [desktop_hotkey_stage]
        lea     rdi, [desktop_hotkey_table]
        mov     ecx, HOTKEY_TABLE_BYTES / 8
        rep movsq
        mov     eax, [desktop_hotkey_write]
        mov     [desktop_hotkey_read], eax
        ret

; System service. R12 is the caller's saved syscall frame.
desktop_hotkey_system:
        desktop_enter
        mov     r13, [r12 + CPU_FRAME_RDX]
        mov     rax, [r12 + CPU_FRAME_RSI]
        cmp     rax, HOTKEY_CAPTURE
        je      .capture
        cmp     rax, HOTKEY_CAPTURE_READ
        je      .captured
        cmp     rax, HOTKEY_READ_FULL
        je      .read_full
        cmp     rax, HOTKEY_READ_NAMED
        je      .read_named
        cmp     rax, HOTKEY_READ
        je      .read_old
        mov     r14d, HOTKEY_TABLE_BYTES
        cmp     rax, HOTKEY_SAVE_FULL
        je      .copy
        mov     r14d, HOTKEY_TABLE_V2_BYTES
        cmp     rax, HOTKEY_SAVE_NAMED
        je      .copy
        cmp     rax, HOTKEY_SAVE
        jne     .bad
        mov     r14d, HOTKEY_TABLE_V1_BYTES
.copy:
        mov     rcx, r13
        lea     rdx, [desktop_hotkey_stage]
        mov     r8d, r14d
        call    app_copy_from_user
        test    eax, eax
        jnz     .out
        cmp     r14d, HOTKEY_TABLE_BYTES
        je      .validate
        mov     edx, r14d
        call    desktop_hotkey_upgrade
        test    eax, eax
        jnz     .out
        ; An older editor only replaces the slots its table represents.
        lea     rsi, [desktop_hotkey_table + HOTKEY_TABLE_V1_BYTES]
        lea     rdi, [desktop_hotkey_stage + HOTKEY_TABLE_V1_BYTES]
        mov     ecx, (HOTKEY_NAMES - HOTKEY_TABLE_V1_BYTES) / 8
        rep movsq
        lea     rsi, [desktop_hotkey_table + HOTKEY_NAMES + HOTKEY_OLD_LIMIT * HOTKEY_NAME_BYTES]
        lea     rdi, [desktop_hotkey_stage + HOTKEY_NAMES + HOTKEY_OLD_LIMIT * HOTKEY_NAME_BYTES]
        mov     ecx, (HOTKEY_LIMIT - HOTKEY_OLD_LIMIT) * HOTKEY_NAME_BYTES / 8
        rep movsq
.validate:
        call    desktop_hotkey_validate
        test    eax, eax
        jnz     .out
        lea     rcx, [desktop_hotkey_path]
        lea     rdx, [desktop_hotkey_stage]
        mov     r8d, HOTKEY_TABLE_BYTES
        xor     r9d, r9d
        call    fs_write_file
        test    eax, eax
        jnz     .out
        call    desktop_hotkey_publish
        jmp     .ok
.read_old:
        mov     r14d, HOTKEY_TABLE_V1_BYTES
        jmp     .legacy_prefix
.read_named:
        mov     r14d, HOTKEY_TABLE_V2_BYTES
.legacy_prefix:
        lea     rsi, [desktop_hotkey_table]
        lea     rdi, [desktop_hotkey_stage]
        mov     ecx, HOTKEY_TABLE_V1_BYTES / 8
        rep movsq
        mov     dword [desktop_hotkey_stage + 4], HOTKEY_OLD_LIMIT
        mov     dword [desktop_hotkey_stage], HOTKEY_MAGIC_V1
        lea     r15, [desktop_hotkey_stage]
        cmp     r14d, HOTKEY_TABLE_V1_BYTES
        je      .read
        mov     dword [desktop_hotkey_stage], HOTKEY_MAGIC_V2
        lea     rsi, [desktop_hotkey_table + HOTKEY_NAMES]
        mov     r8d, HOTKEY_OLD_LIMIT
.legacy_label:
        mov     ecx, (HOTKEY_OLD_NAME_BYTES - 1)
        rep movsb
        mov     ecx, HOTKEY_OLD_NAME_BYTES - 1
        ; If the next byte continues a UTF-8 scalar, omit that scalar.
        mov     al, [rsi]
        and     al, 0xc0
        cmp     al, 0x80
        jne     .terminate
        mov     rdx, rdi
.cut:
        dec     rdx
        mov     al, [rdx]
        and     al, 0xc0
        cmp     al, 0x80
        loopz   .cut
        mov     byte [rdx], 0
.terminate:
        mov     byte [rdi], 0
        inc     rdi
        add     rsi, HOTKEY_NAME_BYTES - (HOTKEY_OLD_NAME_BYTES - 1)
        dec     r8d
        jnz     .legacy_label
        jmp     .read
.read_full:
        lea     r15, [desktop_hotkey_table]
        mov     r14d, HOTKEY_TABLE_BYTES
.read:
        mov     rcx, r13
        mov     edx, r14d
        mov     r8d, 1
        call    fsys_check_range
        test    eax, eax
        jnz     .out
        mov     rcx, r13
        mov     rdx, r15
        mov     r8d, r14d
        call    fsys_copy_to_user
        jmp     .out
.capture:
        mov     rax, [app_task_running]
        mov     rax, [rax + task_pid]
        test    r13, r13
        jz      .stop
        cmp     r13, HOTKEY_CAPTURE_EITHER
        ja      .bad
        mov     rcx, [app_window_front]
        cmp     rcx, [app_window_running]
        jne     .bad
        mov     [desktop_hotkey_owner], rax
        mov     [desktop_hotkey_capture_mode], r13b
        jmp     .clear
.stop:
        cmp     [desktop_hotkey_owner], rax
        jne     .ok
        mov     qword [desktop_hotkey_owner], 0
.clear:
        mov     dword [desktop_hotkey_captured], 0
        jmp     .ok
.captured:
        mov     rax, [app_task_running]
        mov     rax, [rax + task_pid]
        cmp     rax, [desktop_hotkey_owner]
        jne     .ok
        xor     eax, eax
        xchg    eax, [desktop_hotkey_captured]
        jmp     .out
.bad:
        mov     eax, APP_EINVAL
        jmp     .out
.ok:
        xor     eax, eax
.out:
        cdqe
        desktop_leave
        ret

desktop_hotkey_path db '/MYKEY.DAT', 0
