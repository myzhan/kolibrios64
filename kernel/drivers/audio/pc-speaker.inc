; PIT channel 2 square-wave output. The boot LAPIC calibration has finished
; using this channel before the desktop can request a note.
pc_speaker_play:
        cmp     rcx, 0x8c
        ja      .invalid
        mov     r8d, ecx
        and     r8d, 15
        dec     r8d
        cmp     r8d, 11
        ja      .invalid
        test    rdx, rdx
        jz      .invalid
        cmp     rdx, 255
        ja      .invalid
        mov     r9, [irq_tick_count]
        mov     rax, [pc_speaker_deadline]
        sub     rax, r9
        ja      .done                   ; current note still has ticks to run
        add     r9, rdx
        mov     [pc_speaker_deadline], r9
        mov     [pc_speaker_owner], r10
        mov     byte [pc_speaker_bound],0
        lea     rdx, [pc_speaker_divisors]
        movzx   edx, word [rdx + r8*2]
        shr     ecx, 4
        shr     edx, cl
        mov     dword [pc_speaker_count],0
.program:
        cmp     byte [pc_speaker_muted],0
        jne     .silent
        mov     al, 0xb6
        out     0x43, al
        mov     eax, edx
        out     0x42, al
        mov     al, ah
        out     0x42, al
        in      al, 0x61
        or      al, 3
        out     0x61, al
.silent:
        xor     eax, eax
.done:
        ret
.invalid:
        mov     rax, APP_EINVAL
        ret

; ECX = mute flag. Keep note deadlines running while the output is muted.
pc_speaker_mute:
        mov     [pc_speaker_muted],cl
        test    ecx,ecx
        jz      .done
        in      al,0x61
        and     al,0xfc
        out     0x61,al
.done:
        ret

; Validate all notes before replacing the current sound. A zero divisor
; means a rest. RDX is the submitting process. The driver owns the copy
; for the full playback duration. R8 selects the sequence lifetime.
pc_speaker_sequence_start:
        lea     rsi,[pc_speaker_pending]
        mov     r9d,ecx
        mov     rdi,rsi
.validate:
        cmp     byte [rdi],0
        je      .invalid
        add     rdi,3
        loop    .validate
        lea     rdi,[pc_speaker_sequence]
        lea     ecx,[r9+r9*2]
        rep movsb
        mov     [pc_speaker_count],r9d
        mov     [pc_speaker_owner],rdx
        cmp     r8,SPEAKER_SEQUENCE_BOUND
        sete    [pc_speaker_bound]
        mov     dword [pc_speaker_index],0
        jmp     pc_speaker_next
.invalid:
        mov     rax,APP_EINVAL
        ret

pc_speaker_next:
        mov     eax,[pc_speaker_index]
        inc     dword [pc_speaker_index]
        lea     eax,[rax+rax*2]
        lea     rdx,[pc_speaker_sequence+rax]
        movzx   eax,byte [rdx]
        add     rax,[irq_tick_count]
        mov     [pc_speaker_deadline],rax
        movzx   edx,word [rdx+1]
        test    edx,edx
        jnz     pc_speaker_play.program
        in      al,0x61
        and     al,0xfc
        out     0x61,al
        xor     eax,eax
        ret

pc_speaker_tick:
        mov     rax, [pc_speaker_deadline]
        test    rax, rax
        jz      .done
        cmp     [irq_tick_count], rax
        jb      .done
        mov     eax,[pc_speaker_index]
        cmp     eax,[pc_speaker_count]
        jb      pc_speaker_next
        in      al, 0x61
        and     al, 0xfc
        out     0x61, al
        mov     qword [pc_speaker_deadline], 0
        mov     qword [pc_speaker_owner], 0
.done:
        ret

; RCX = exiting PID. Ordinary notes and buffered sequences may outlive
; the submitter. Bound sequences stop even on forced window close.
pc_speaker_release_task:
        cmp     byte [pc_speaker_bound],0
        je      .done
        cmp     [pc_speaker_owner],rcx
        jne     .done
        mov     edx,SPEAKER_STOP
        jmp     pc_speaker_control
.done:
        ret

; RCX = process, EDX = SPEAKER_STATUS or SPEAKER_STOP.
; Return the current note's remaining time plus any queued note lengths.
pc_speaker_control:
        xor     eax, eax
        cmp     qword [pc_speaker_deadline], 0
        je      .out
        cmp     [pc_speaker_owner], rcx
        jne     .busy
        mov     rax, [pc_speaker_deadline]
        sub     rax, [irq_tick_count]
        jnc     .queued
        xor     eax, eax
.queued:
        mov     ecx, [pc_speaker_index]
        lea     r9, [pc_speaker_sequence]
.next:
        cmp     ecx, [pc_speaker_count]
        jae     .stop
        lea     r8d, [rcx + rcx*2]
        movzx   r8d, byte [r9 + r8]
        add     rax, r8
        inc     ecx
        jmp     .next
.stop:
        test    edx, edx
        jz      .out
        mov     r8, rax
        in      al, 0x61
        and     al, 0xfc
        out     0x61, al
        mov     qword [pc_speaker_deadline], 0
        mov     qword [pc_speaker_owner], 0
        mov     dword [pc_speaker_count], 0
        mov     rax, r8
.out:
        ret
.busy:
        mov     rax, FS_EBUSY
        ret

; Original PLAYNOTE.INC contra octave reloads, C through B.
pc_speaker_divisors dw 0x4742, 0x4342, 0x3f7c, 0x3bec, 0x388f, 0x3562
                    dw 0x3264, 0x2f8f, 0x2ce4, 0x2a5f, 0x2802, 0x25bf
