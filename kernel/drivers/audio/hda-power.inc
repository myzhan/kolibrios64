; intel_hda/CODEC.INC snd_hda_set_power_state. Wait for the actual state,
; not just the requested state. Only wake widgets on the selected route.
HDA_GET_POWER = 0f0500h
HDA_POWER_POLLS = 500
HDA_POWER_ERROR = 1 shl 8

; Start D0 using the same undo log, without a synchronous settle loop.
; CF on failure, AL = 0 when ready. A pending caller must use GET only.
hda_power_start:
        mov     eax,1
        xor     edx,edx
        jmp     hda_power_wake.begin

; ECX NID, EDX additional settle time in microseconds for the audio group.
; CF set on a failed verb, a power error, or an expired 500-sample budget.
hda_power_d0:
        xor     r8d,r8d
hda_power_output:
; R8 points at the owning route's count, capacity and (NID, PS-Set) pairs.
hda_power_wake:
        xor     eax,eax
.begin:
        app_enter
        mov     ebp,eax
        mov     ebx,ecx
        mov     esi,edx
        test    r8,r8
        jz      .set
        mov     r12,r8
        mov     edx,HDA_GET_POWER
        call    hda_verb
        jc      .fail
        test    eax,HDA_POWER_ERROR
        jnz     .fail
        test    al,al
        jnz     .snapshot
        test    esi,esi
        jz      .return
        jmp     .wait
.snapshot:
        and     eax,0fh
        jz      .wait
        cmp     eax,3
        ja      .fail
        movzx   ecx,byte [r12]
        cmp     cl,[r12+1]
        jae     .fail
        mov     [r12+rcx*2+2],bl
        mov     [r12+rcx*2+3],al
        inc     byte [r12]
.set:
        mov     ecx,ebx
        mov     edx,HDA_SET_POWER
        call    hda_verb
        jc      .fail
.wait:
        mov     edi,HDA_POWER_POLLS
        test    esi,esi
        jz      .sample
        mov     eax,esi
.delay:
        call    pcm_io_delay
        jc      .fail
.sample:
        mov     ecx,ebx
        mov     edx,HDA_GET_POWER
        call    hda_verb
        jc      .fail
        test    eax,HDA_POWER_ERROR
        jnz     .fail
        test    al,al                  ; PS-Act[7:4] and PS-Set[3:0] both D0
        jz      .return
        test    ebp,ebp
        jnz     .return
        dec     edi
        jz      .fail
        mov     eax,1000
        jmp     .delay
.fail:
        app_leave
        stc
        ret
.return:
        app_leave
        clc
        ret

hda_power_restore:
        app_enter
        mov     rdi,rcx
        xor     r12d,r12d
.next:
        movzx   eax,byte [rdi]
        test    eax,eax
        jz      .done
        dec     byte [rdi]
        movzx   ebx,byte [rdi+rax*2]
        movzx   esi,byte [rdi+rax*2+1]
        mov     ebp,2
.try:
        mov     ecx,ebx
        lea     edx,[rsi+HDA_SET_POWER]
        call    hda_verb
        jc      .error
        mov     ecx,ebx
        mov     edx,HDA_GET_POWER
        call    hda_verb
        jc      .error
        test    eax,HDA_POWER_ERROR
        jnz     .error
        and     eax,0fh
        cmp     eax,esi
        je      .next
        cmp     eax,3
        ja      .error
        dec     ebp
        jnz     .try
.error:
        mov     r12d,FS_EIO
        jmp     .next
.done:
        mov     eax,r12d
        app_leave
        ret

; Recheck ownership after DMA preparation, before touching any stage.
; Each power-capable capture node has its own entry, independent of
; the playback and DP logs. The playback-owned AFG stays awake.
hda_power_input:
        app_enter
        lea     r12,[hda_input_path]
        mov     edi,[hda_input_depth]
        test    edi,edi
        jz      .fail
        cmp     edi,HDA_INPUT_LIMIT
        ja      .fail
        mov     ecx,[hda_capture_pin]
        call    hda_input_available
        jc      .fail
        mov     rsi,r12
        mov     ebx,edi
.check:
        movzx   ecx,byte [rsi+IN_NID]
        call    hda_input_available
        jc      .fail
        add     rsi,HDA_INPUT_STEP
        dec     ebx
        jnz     .check
.stage:
        test    dword [r12+IN_CAPS],400h
        jz      .next
        movzx   ecx,byte [r12+IN_NID]
        xor     edx,edx
        lea     r8,[hda_input_power]
        call    hda_power_wake
        jc      .fail
.next:
        add     r12,HDA_INPUT_STEP
        dec     edi
        jnz     .stage
        test    dword [hda_input_pin_wcaps],400h
        jz      .ready
        mov     ecx,[hda_capture_pin]
        xor     edx,edx
        lea     r8,[hda_input_power]
        call    hda_power_wake
        jc      .fail
.ready:
        app_leave
        clc
        ret
.fail:
        app_leave
        stc
        ret
