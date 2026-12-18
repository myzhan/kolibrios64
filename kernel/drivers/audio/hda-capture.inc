; Intel HDA analog capture. The original intel_hda/hda_generic.inc
; omits input routes. Use the playback codec's verb transport, but never
; reprogram a DAC, shared mixer, selector, or a playback pin.
HDA_IN_TAG = 2
HDA_IN_BDL = HDA_BDL + HDA_SLOTS * 16
assert HDA_IN_BDL + HDA_SLOTS * 16 <= 4096
assert PCM_CAPTURE_BYTES = HDA_BUF_BYTES

hda_capture_control:
        app_enter
        mov     r12,rcx
        mov     r13,r8
        mov     r14,HDA_MMIO
        lea     r15,[r14+80h]           ; first dedicated input stream
        test    rcx,rcx
        jz      .denied
        cmp     rdx,PCM_CAPTURE_STOP
        ja      .invalid
        cmp     rdx,PCM_CAPTURE_START
        je      .start
        cmp     r12,[hda_capture_owner]
        jne     .denied
        cmp     rdx,PCM_CAPTURE_STOP
        je      .stop
        cmp     r9,PCM_CAPTURE_BYTES
        jb      .invalid
        mov     rcx,r13
        mov     edx,PCM_CAPTURE_BYTES
        mov     r8d,1
        call    fsys_check_range
        test    eax,eax
        jnz     .out
        test    byte [r15+3],18h
        jnz     .fault
        mov     ebp,[r14+30h]
        mov     ebx,[r15+4]            ; LPIB excludes the DMA-owned page
        and     ebx,HDA_RING_BYTES-1
        mov     eax,ebp
        sub     eax,[hda_capture_time]
        cmp     eax,HDA_RING_BYTES*125
        jae     .overrun
        mov     esi,[hda_capture_next]
        mov     eax,ebx
        sub     eax,esi
        and     eax,HDA_RING_BYTES-1
        ; If less data is available than was left behind at the last
        ; successful read, the producer overtook us between two polls.
        cmp     eax,[hda_capture_unread]
        jb      .overrun
        cmp     eax,HDA_BUF_BYTES
        jb      .empty
        cmp     eax,HDA_RING_BYTES-HDA_BUF_BYTES
        jae     .overrun
        mov     eax,esi
        shr     eax,12
        mov     rdx,[hda_capture_samples+rax*8]
        mov     rcx,r13
        mov     r8d,PCM_CAPTURE_BYTES
        lfence
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .out
        mov     eax,[r14+30h]
        sub     eax,ebp
        cmp     eax,HDA_BUF_BYTES*125
        jae     .fault
        add     esi,HDA_BUF_BYTES
        and     esi,HDA_RING_BYTES-1
        sub     ebx,esi
        and     ebx,HDA_RING_BYTES-1
        mov     [hda_capture_unread],ebx
        mov     [hda_capture_next],esi
        mov     [hda_capture_time],ebp
        mov     eax,HDA_BUF_BYTES
        jmp     .out
.overrun:
        ; A slow consumer can lose a lap. Drop stale data and resume at
        ; the current DMA page, waiting until it is complete.
        mov     eax,ebx
        and     eax,HDA_BUF_BYTES-1
        mov     [hda_capture_unread],eax
        and     ebx,-HDA_BUF_BYTES
        mov     [hda_capture_next],ebx
        mov     [hda_capture_time],ebp
.empty:
        xor     eax,eax
        jmp     .out
.start:
        cmp     r13,PCM_CAPTURE_MIC
        je      .claim
        cmp     r13,PCM_CAPTURE_LINE
        jne     .invalid
.claim:
        cmp     qword [hda_capture_owner],0
        jne     .busy
        cmp     byte [hda_capture_dead],0
        jne     .io
        test    word [r14],0f00h
        jz      .missing
        call    hda_capture_find
        test    eax,eax
        jnz     .out
        mov     rdx,r15
        call    hda_reset_descriptor
        test    eax,eax
        jnz     .out
        mov     rsi,[hda_dma]
        add     rsi,HDA_IN_BDL
        xor     ebx,ebx
.page:
        call    pmm_alloc_page
        test    eax,eax
        jnz     .nomem
        mov     [hda_capture_samples+rbx*8],rdx
        mov     [rsi],rdx
        mov     dword [rsi+8],HDA_BUF_BYTES
        mov     dword [rsi+12],0
        mov     rdi,rdx
        mov     ecx,HDA_BUF_BYTES/8
        xor     eax,eax
        rep stosq
        add     rsi,16
        inc     ebx
        cmp     ebx,HDA_SLOTS
        jb      .page
        mov     [hda_capture_owner],r12
        call    hda_capture_connect
        test    eax,eax
        jnz     .fault
        mov     rdx,r15
        mov     byte [rdx+2],HDA_IN_TAG shl 4
        mov     rax,[hda_dma]
        add     rax,HDA_IN_BDL
        call    hda_program_descriptor
        mov     dword [hda_capture_next],0
        mov     dword [hda_capture_unread],0
        mov     eax,[r14+30h]
        mov     [hda_capture_time],eax
        mfence
        mov     byte [r15],2
        test    byte [r15],2
        jz      .fault
        xor     eax,eax
        jmp     .out
.fault:
        mov     rcx,r12
        call    hda_capture_release
.io:
        mov     eax,FS_EIO
        jmp     .out
.stop:
        call    hda_capture_release
        jmp     .out
.nomem:
        call    hda_capture_clear
        mov     eax,APP_ENOMEM
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
        jmp     .out
.denied:
        mov     eax,APP_EPERM
        jmp     .out
.missing:
        mov     eax,APP_ENOENT
        jmp     .out
.busy:
        mov     eax,FS_EBUSY
.out:
        app_leave
        ret

; R13 requested source. Accept ADC -> pin or ADC -> selector/mixer -> pin.
; Inspect all capabilities before changing pin control or amplifier gain.
hda_capture_find:
        app_enter
        mov     ebx,[hda_first_node]
.adc:
        mov     ecx,ebx
        mov     edx,HDA_GET_PARAMETER+9
        call    hda_verb
        jc      .io
        mov     ebp,eax
        and     eax,0f00301h
        cmp     eax,0100101h            ; stereo analog ADC with connection list
        jne     .next
        mov     ecx,ebx
        test    ebp,10h
        cmovz   ecx,[hda_group]
        mov     edx,HDA_GET_PARAMETER+0ah
        call    hda_verb
        jc      .io
        and     eax,020040h
        cmp     eax,020040h
        jne     .next
        mov     ecx,ebx
        mov     edx,HDA_GET_PARAMETER+0eh
        call    hda_verb
        jc      .io
        and     eax,7fh
        cmp     eax,1
        jne     .next
        mov     ecx,ebx
        mov     edx,HDA_GET_CONNECTION
        call    hda_verb
        jc      .io
        movzx   esi,ax
        call    hda_capture_route
        test    eax,eax
        js      .io
        jz      .next
        mov     [hda_capture_adc],ebx
        mov     byte [hda_capture_amp],0
        call    hda_power_input
        jc      .io
        mov     ecx,[hda_capture_pin]
        mov     edx,0f0700h             ; GET_PIN_WIDGET_CONTROL in D0
        call    hda_verb
        jc      .io
        mov     [hda_capture_ctl],al
        xor     eax,eax
        jmp     .out
.next:
        inc     ebx
        cmp     ebx,[hda_end_node]
        jb      .adc
        mov     eax,APP_ENOENT
        jmp     .out
.io:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

include 'hda-input-route.inc'

hda_capture_connect:
        app_enter
        call    hda_input_apply
        test    eax,eax
        jnz     .io
        mov     ebx,[hda_capture_adc]
        mov     ecx,ebx
        mov     edx,HDA_GET_PARAMETER+9
        call    hda_verb
        jc      .io
        mov     ebp,eax
        test    ebp,2
        jz      .pin
        mov     ecx,ebx
        mov     edx,0a2000h             ; GET input amp left, index 0
        call    hda_verb
        jc      .io
        mov     [hda_capture_left],al
        mov     ecx,ebx
        mov     edx,0a0000h
        call    hda_verb
        jc      .io
        mov     [hda_capture_right],al
        mov     ecx,ebx
        test    ebp,8
        cmovz   ecx,[hda_group]
        mov     edx,HDA_GET_PARAMETER+0dh
        call    hda_verb
        jc      .io
        and     eax,7fh
        lea     edx,[rax+HDA_SET_AMP+7000h]
        mov     byte [hda_capture_amp],1
        mov     ecx,ebx
        call    hda_verb
        jc      .io
.pin:
        mov     ecx,[hda_capture_pin]
        mov     edx,HDA_SET_PIN+20h
        call    hda_verb
        jc      .io
        mov     ecx,ebx
        mov     edx,HDA_SET_FORMAT+HDA_FORMAT
        call    hda_verb
        jc      .io
        mov     ecx,ebx
        mov     edx,HDA_SET_TAG+(HDA_IN_TAG shl 4)
        call    hda_verb
        jc      .io
        xor     eax,eax
        jmp     .out
.io:
        mov     eax,FS_EIO
.out:
        app_leave
        ret

hda_capture_release:
        test    rcx,rcx
        jz      .idle
        cmp     rcx,[hda_capture_owner]
        jne     .idle
        app_enter
        mov     qword [hda_capture_owner],0
        mov     r14,HDA_MMIO
        lea     rdx,[r14+80h]
        call    hda_reset_descriptor
        test    eax,eax
        setnz   [hda_capture_dead]
        mov     esi,eax
        mov     ebx,[hda_capture_adc]
        mov     ecx,ebx
        mov     edx,HDA_SET_TAG
        call    .restore
        mov     ecx,[hda_capture_pin]
        movzx   edx,[hda_capture_ctl]
        or      edx,HDA_SET_PIN
        call    .restore
        cmp     byte [hda_capture_amp],0
        je      .clean
        mov     ecx,ebx
        movzx   edx,[hda_capture_left]
        or      edx,HDA_SET_AMP+6000h
        call    .restore
        mov     ecx,ebx
        movzx   edx,[hda_capture_right]
        or      edx,HDA_SET_AMP+5000h
        call    .restore
.clean:
        call    hda_input_restore
        test    eax,eax
        cmovnz  esi,eax
        call    hda_capture_clear
        mov     eax,esi
        app_leave
        ret
.restore:
        sub     rsp,40
        call    hda_verb
        jnc     .done
        mov     esi,FS_EIO
.done:
        add     rsp,40
        ret
.idle:
        xor     eax,eax
        ret

; Free only after DMA is quiescent, otherwise quarantine the pages.
hda_capture_clear:
        app_enter
        xor     ebx,ebx
.next:
        mov     rdi,[hda_capture_samples+rbx*8]
        test    rdi,rdi
        jz      .out
        mov     rdx,rdi
        mov     ecx,HDA_BUF_BYTES/8
        xor     eax,eax
        rep stosq
        cmp     byte [hda_capture_dead],0
        jne     .keep
        mov     rcx,rdx
        call    pmm_free_page
        mov     qword [hda_capture_samples+rbx*8],0
.keep:
        inc     ebx
        cmp     ebx,HDA_SLOTS
        jb      .next
.out:
        app_leave
        ret
