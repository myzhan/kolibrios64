; R13 = user byte count, R14 = channels. The syscall validates at most
; 1024 frames. Return EDX = stereo bytes in the backend's 4 KiB staging
; area, preserving R13 so writes still acknowledge the original size.
pcm_copy_from_user:
        sub     rsp,40
        mov     [rsp+32],rdx
        call    app_copy_from_user
        mov     r8,[rsp+32]
        add     rsp,40
        test    eax,eax
        jnz     .done
        mov     edx,r13d
        cmp     r14d,2
        je      .stereo
        mov     ecx,edx
        shr     ecx,1
.expand:
        dec     ecx
        movzx   eax,word [r8+rcx*2]
        imul    eax,0x10001
        mov     [r8+rcx*4],eax
        test    ecx,ecx
        jnz     .expand
        add     edx,edx
.stereo:
        xor     eax,eax
        xor     r9d,r9d
        xor     r10d,r10d
        cmp     dword [pcm_volume_mute],0
        jne     .scale
        mov     ecx,[pcm_volume_level]
        lea     r11,[pcm_volume_gain]
        mov     ecx,[r11+rcx*4]
        cmp     byte [pcm_backend],PCM_AC97
        je      .hardware
        cmp     byte [pcm_backend],PCM_FM801
        je      .hardware
        cmp     byte [pcm_backend],PCM_VIA_AC97
        je      .hardware
        cmp     byte [pcm_backend],PCM_EMU10K1X
        jne     .software
        ; The AC-link master already attenuates these samples. The
        ; separately saved desktop volume still applies in software.
.hardware:
        mov     r9d,[ac97_mixer_trim]
        imul    r9,rcx
        shr     r9,16
        mov     r10d,r9d
        jmp     .unity
.software:
        lea     r11,[pcm_mixer_gain]
        mov     r9d,[pcm_mixer_levels]
        mov     r10d,[pcm_mixer_levels+4]
        mov     r9d,[r11+r9*4]
        mov     r10d,[r11+r10*4]
        imul    r9,rcx
        imul    r10,rcx
        shr     r9,16
        shr     r10,16
.unity:
        cmp     r9d,65536
        jne     .scale
        cmp     r10d,65536
        je      .done
.scale:
        mov     ecx,edx
.sample:
        movsx   eax,word [r8]
        imul    eax,r9d
        mov     r11d,eax
        sar     r11d,31
        and     r11d,65535
        add     eax,r11d
        sar     eax,16
        mov     [r8],ax
        xchg    r9d,r10d
        add     r8,2
        sub     ecx,2
        jnz     .sample
        xor     eax,eax
.done:
        ret

; Infinity Mixer uses linked AC97 controls and separate HDA channels.
; ICH, VIA, FM801 and EMU10K1X apply attenuation in the analog mixer.
; Other backends continue to use software attenuation.
pcm_mixer_control:
        app_enter
        cmp     rcx,PCM_MIXER_DOWN
        ja      .bad
        cmp     rdx,1
        ja      .bad
        mov     ebx,ecx
        mov     esi,edx
        call    pcm_prepare
        test    eax,eax
        jnz     .error
        cmp     ebx,PCM_MIXER_GET
        je      .get
        lea     rdi,[pcm_mixer_levels]
        mov     eax,[rdi+rsi*4]
        cmp     ebx,PCM_MIXER_UP
        jne     .down
        cmp     eax,PCM_MIXER_MAX
        je      .get
        inc     eax
        jmp     .set
.down:
        test    eax,eax
        jz      .get
        dec     eax
.set:
        cmp     byte [pcm_backend],PCM_AC97
        je      .ich
        cmp     byte [pcm_backend],PCM_VIA_AC97
        je      .via
        cmp     byte [pcm_backend],PCM_FM801
        je      .fm801
        cmp     byte [pcm_backend],PCM_EMU10K1X
        jne     .single
        lea     r8,[emu_codec_read]
        lea     r9,[emu_codec_write]
        jmp     .stereo
.fm801:
        lea     r8,[fm801_codec_read]
        lea     r9,[fm801_codec_write]
.stereo:
        ; Preserve the other channel's level, including across restart.
        mov     ebx,eax
        mov     edx,[rdi]
        test    esi,esi
        cmovz   edx,eax
        cmovz   eax,[rdi+4]
        shl     edx,8
        or      edx,eax
        mov     eax,0x1f1f
        sub     eax,edx
        call    ac97_set_stereo
        test    eax,eax
        jnz     .error
        mov     eax,ebx
        jmp     .single
.via:
        lea     r8,[via_codec_read]
        lea     r9,[via_codec_write]
        mov     ebx,eax
        mov     eax,PCM_MIXER_MAX
        sub     eax,ebx
        imul    eax,eax,0x101
        call    ac97_set_stereo
        test    eax,eax
        jnz     .error
        mov     eax,ebx
        jmp     .link
.ich:
        mov     ebx,eax
        mov     ebp,65536
        mov     eax,PCM_MIXER_MAX
        sub     eax,ebx
        cmp     byte [ac97_qemu_ich],0
        je      .analog
        ; Pick the lowest linear setting that can deliver this gain.
        ; Software trims only the remainder, preserving quiet levels
        ; below one hardware step without applying the attenuation twice.
        imul    eax,dword [pcm_mixer_gain+rbx*4],63
        lea     ecx,[rax+65535]
        shr     ecx,16
        xor     edx,edx
        div     ecx
        mov     ebp,eax
        mov     eax,63
        sub     eax,ecx
.analog:
        call    ac97_set_attenuation
        test    eax,eax
        jnz     .error
        mov     [ac97_mixer_trim],ebp
        mov     eax,ebx
        jmp     .link
.single:
        mov     [rdi+rsi*4],eax
        jmp     .notify
.link:
        mov     [rdi],eax
        mov     [rdi+4],eax
.notify:
        inc     qword [pcm_volume_sequence]
.get:
        mov     rax,qword [pcm_mixer_levels]
        jmp     .out
.bad:
        mov     eax,APP_EINVAL
.error:
        cdqe
.out:
        app_leave
        ret

align 4
; Q16 attenuation in 1.5 dB steps, as in the original AC97 conversion.
pcm_mixer_gain:
        dd 310, 369, 438, 521, 619, 735, 874, 1039
        dd 1234, 1467, 1744, 2072, 2463, 2927, 3479, 4135
        dd 4915, 5841, 6942, 8250, 9806, 11654, 13851, 16462
        dd 19565, 23253, 27636, 32846, 39037, 46396, 55142, 65536
assert $ - pcm_mixer_gain = 4*(PCM_MIXER_MAX+1)

include 'cd-volume.inc'

pcm_volume_control:
        cmp     rcx,PCM_CD_GET
        jae     pcm_cd_control
        cmp     rcx,PCM_MIXER_GET
        jae     pcm_mixer_control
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
