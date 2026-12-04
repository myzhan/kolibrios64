; Copy and attenuate the signed samples before channel expansion,
; resampling or DMA. The caller's source buffer stays untouched.
pcm_copy_from_user:
        sub     rsp, 40
        mov     [rsp + 32], rdx
        call    app_copy_from_user
        test    eax, eax
        jnz     .done
        mov     edx, [pcm_volume_level]
        cmp     dword [pcm_volume_mute], 0
        jne     .muted
        cmp     edx, PCM_VOLUME_MAX
        je      .done
        mov     edx, [pcm_volume_gain + rdx*4]
        jmp     .scale
.muted:
        xor     edx, edx
.scale:
        mov     r8, [rsp + 32]
        mov     ecx, r13d
        shr     ecx, 1
.sample:
        movsx   eax, word [r8]
        imul    eax, edx
        mov     r9d, eax
        sar     r9d, 31
        and     r9d, 65535
        add     eax, r9d
        sar     eax, 16
        mov     [r8], ax
        add     r8, 2
        dec     ecx
        jnz     .sample
        xor     eax, eax
.done:
        add     rsp, 40
        ret

pcm_volume_control:
        cmp     rcx, PCM_VOLUME_GET
        je      .get
        cmp     rcx, PCM_VOLUME_SET
        je      .set
        mov     edx, [pcm_volume_level]
        xor     r8d, r8d
        cmp     rcx, PCM_VOLUME_UP
        je      .up
        cmp     rcx, PCM_VOLUME_DOWN
        je      .down
        cmp     rcx, PCM_VOLUME_TOGGLE
        je      .toggle
        cmp     rcx, PCM_VOLUME_UNMUTE
        jne     .invalid
        jmp     .apply
.up:
        cmp     edx, PCM_VOLUME_MAX
        je      .get
        inc     edx
        jmp     .apply
.down:
        test    edx, edx
        jz      .get
        dec     edx
        jmp     .apply
.toggle:
        mov     r8d, [pcm_volume_mute]
        xor     r8d, 1
        jmp     .apply
.set:
        cmp     rdx, PCM_VOLUME_MAX
        ja      .invalid
        cmp     r8, 1
        ja      .invalid
.apply:
        shl     r8, 32
        or      rdx, r8
        cmp     rdx, qword [pcm_volume_level]
        je      .get
        mov     qword [pcm_volume_level], rdx
        inc     qword [pcm_volume_sequence]
        sub     rsp, 40
        lea     rcx, [pcm_volume_path]
        lea     rdx, [pcm_volume_level]
        mov     r8d, 8
        xor     r9d, r9d
        call    fs_write_file
        add     rsp, 40
        test    eax, eax
        jnz     .error
.get:
        mov     rax, qword [pcm_volume_level]
        ret
.invalid:
        mov     eax, APP_EINVAL
.error:
        cdqe
        ret

; Read the original two-dword record, plus one byte to detect trailing data.
pcm_volume_restore:
        app_enter
        sub     rsp, 16
        lea     rcx, [pcm_volume_path]
        xor     edx, edx
        call    fs_open
        test    eax, eax
        jnz     .done
        mov     ebx, edx
        mov     ecx, edx
        lea     rdx, [rsp+32]
        mov     r8d, 9
        call    fs_read
        mov     r12d, eax
        mov     r13d, edx
        mov     ecx, ebx
        call    fs_close
        or      eax, r12d
        jnz     .done
        cmp     r13d, 8
        jne     .done
        cmp     dword [rsp+32], PCM_VOLUME_MAX
        ja      .done
        cmp     dword [rsp+36], 1
        ja      .done
        mov     rax, [rsp+32]
        mov     qword [pcm_volume_level], rax
.done:
        add     rsp, 16
        app_leave
        ret

align 4
; Q16 factors for 4.79 dB steps from -47.90 dB to unity.
pcm_volume_gain dd 264, 458, 795, 1380, 2396, 4159, 7219, 12531, 21751, 37755, 65536
pcm_volume_path db '/SETTINGS/VOLUME.DAT', 0
