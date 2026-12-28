; Intel HDA analog capture. The original intel_hda/hda_generic.inc
; omits input routes. Use the playback codec's verb transport, but never
; reprogram a DAC, shared mixer, selector, or a playback pin.
HDA_IN_TAG = 2
HDA_IN_BDL = HDA_BDL + HDA_SLOTS * 16
assert HDA_IN_BDL + HDA_SLOTS * 16 <= 4096
assert PCM_CAPTURE_BYTES = HDA_BUF_BYTES
include 'capture-api.inc'

hda_capture_control:
        app_enter
        mov     r12,rcx
        mov     r13,r8
        mov     r14,HDA_MMIO
        lea     r15,[r14+80h]           ; first dedicated input stream
        test    rcx,rcx
        jz      .denied
        cmp     rdx,PCM_CAPTURE_GAIN_CAPS
        ja      .invalid
        cmp     rdx,PCM_CAPTURE_START
        je      .start
        cmp     r12,[hda_capture_owner]
        jne     .denied
        cmp     rdx,PCM_CAPTURE_STOP
        je      .stop
        ja      .gain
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
        mov     eax,[r14+30h]
        call    hda_hot_poll
        test    eax,eax
        js      .fault
        jz      .read
        ; A mux change (including rollback) can leave samples from
        ; intermediate inputs in the ring. Skip to the current page,
        ; then discard that page as soon as the DMA engine leaves it.
        mov     byte [hda_hot_drop],1
        mov     ebp,[r14+30h]
        mov     ebx,[r15+4]
        and     ebx,HDA_RING_BYTES-1
        jmp     .resync
.read:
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
        cmp     byte [hda_hot_drop],0
        jne     .skip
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
        mov     eax,HDA_BUF_BYTES
        jmp     .advance
.skip:
        mov     byte [hda_hot_drop],0
        xor     eax,eax
.advance:
        add     esi,HDA_BUF_BYTES
        and     esi,HDA_RING_BYTES-1
        sub     ebx,esi
        and     ebx,HDA_RING_BYTES-1
        mov     [hda_capture_unread],ebx
        mov     [hda_capture_next],esi
        mov     [hda_capture_time],ebp
        jmp     .out
.overrun:
        ; A slow consumer can lose a lap. Drop stale data and resume at
        ; the current DMA page, waiting until it is complete.
        mov     byte [hda_hot_drop],0
.resync:
        mov     eax,ebx
        and     eax,HDA_BUF_BYTES-1
        mov     [hda_capture_unread],eax
        and     ebx,-HDA_BUF_BYTES
        mov     [hda_capture_next],ebx
        mov     [hda_capture_time],ebp
.empty:
        xor     eax,eax
        jmp     .out
.gain:
        call    hda_input_gain
        jc      .fault                  ; could not confirm rollback
        jmp     .out
.start:
        cmp     r13,PCM_CAPTURE_MIC
        je      .claim
        cmp     r13,PCM_CAPTURE_LINE
        jne     .invalid
.claim:
        cmp     byte [hda_dp_only],0
        jne     .missing                ; no analog group or ADC to search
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
        call    hda_hot_prepare
        call    hda_capture_run
        test    eax,eax
        jnz     .fault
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

; Reuse only the input descriptor and its BDL, never the output stream.
hda_capture_run:
        sub     rsp,40
        lea     rdx,[r14+80h]
        mov     byte [rdx+2],HDA_IN_TAG shl 4
        mov     rax,[hda_dma]
        add     rax,HDA_IN_BDL
        call    hda_program_descriptor
        add     rsp,40
        mov     dword [hda_capture_next],0
        mov     dword [hda_capture_unread],0
        mov     eax,[r14+30h]
        mov     [hda_capture_time],eax
        mov     [hda_hot_time],eax
        mfence
        mov     byte [r14+80h],2
        test    byte [r14+80h],2
        jz      .fault
        xor     eax,eax
        ret
.fault:
        mov     eax,FS_EIO
        ret

include 'hda-input-find.inc'
include 'hda-input-route.inc'
include 'hda-input-apply.inc'
include 'hda-input-gain.inc'
include 'hda-input-pin.inc'
include 'hda-input-hot.inc'
include 'hda-input-cross.inc'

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
        call    hda_input_restore
        test    eax,eax
        cmovnz  esi,eax
        call    hda_capture_clear
        mov     eax,esi
        app_leave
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
