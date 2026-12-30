; One pending scene per display. Checking readiness never consumes a frame
; or clears pending damage. EDX holds the pipe counter for a hardware grant.
; R8D = 0 software, 1 live pipe, 2 stalled pipe, 3 forced. CF = wait.
video_frame_due:
        sub     rsp,40
        xor     r8d,r8d
        cmp     byte [cfl_active],0
        je      .timer
        call    cfl_frame
        xor     r8d,r8d
        test    eax,eax
        jz      .timer
        inc     r8d
        cmp     edx,[cfl_last_frame]
        jne     .grant
        inc     r8d
.timer:
        mov     rcx,[video_gop_next_frame]
        test    rcx,rcx
        jz      .force
        cmp     rcx,-1
        je      .wait
        cmp     qword [desktop_tick_cycles],0
        je      .coarse
        call    desktop_read_tsc
        cmp     rax,[video_frame_deadline]
        jae     .grant
.coarse:
        cmp     [irq_tick_count],rcx
        jb      .wait
.force:
        mov     r8d,3
.grant:
        add     rsp,40
        clc
        ret
.wait:
        add     rsp,40
        stc
        ret

; Advance the software cadence from the previous slot. A late frame never
; creates a backlog. A valid DP counter takes precedence over this clock.
video_frame_grant:
        mov     [video_frame_source],r8d
        cmp     r8d,1
        jne     .clock
        mov     [cfl_last_frame],edx
.clock:
        mov     r9d,60000               ; millihertz without pipe timings
        cmp     byte [cfl_active],0
        je      .rate
        mov     r9d,[cfl_refresh]
        cmp     r9d,20000
        jb      .default
        cmp     r9d,240000
        jbe     .rate
.default:
        mov     r9d,60000
.rate:
        mov     rax,[irq_tsc_hz]
        imul    rax,1000
        xor     edx,edx
        div     r9
        mov     [video_frame_budget],rax
        mov     rcx,rax
        cmp     r8d,2
        je      .stamp                  ; already on watchdog, keep nominal rate
        cmp     byte [cfl_active],0
        je      .stamp
        ; Allow a quarter period for scanout jitter before falling back.
        shr     rax,2
        add     rcx,rax
.stamp:
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        mov     [video_frame_begin],rax
        test    r8d,1
        jnz     .rebase
        mov     rdx,[video_frame_deadline]
        cmp     rdx,rax
        ja      .rebase
        add     rdx,rcx
        cmp     rdx,rax
        ja      .save
.rebase:
        lea     rdx,[rax+rcx]
.save:
        mov     [video_frame_deadline],rdx
        ; Independent tick watchdog for an unusable TSC. With no calibrated
        ; cycles use the closest whole service interval for the output.
        mov     eax,100000
        lea     edx,[r9+1]
        shr     edx,1
        add     eax,edx
        xor     edx,edx
        div     r9d
        test    eax,eax
        jnz     .ticks
        inc     eax
.ticks:
        cmp     qword [desktop_tick_cycles],0
        je      .save_ticks
        add     eax,2
.save_ticks:
        add     rax,[irq_tick_count]
        mov     [video_gop_next_frame],rax
        mov     byte [video_frame_avx2_used],0
        mov     qword [video_frame_bytes],0
        mov     dword [video_frame_helpers],0
        ret

; Record after WC stores have drained. All fields are durations, no
; address or user data is exposed. Serialized on the BSP with syscalls.
video_frame_record:
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        mov     ecx,dword [video_frame_count]
        and     ecx,FRAME_SAMPLE_COUNT-1
        ; All scanout workers have joined. Replace the bit on wrap, even
        ; for scalar frames, GPU submissions and frames with no damage.
        assert FRAME_SAMPLE_COUNT = 64
        btr     [video_frame_avx2_mask],rcx
        cmp     byte [video_frame_avx2_used],0
        je      @f
        bts     [video_frame_avx2_mask],rcx
@@:
        imul    ecx,FRAME_SAMPLE_BYTES
        lea     rcx,[video_frame_samples+rcx]
        mov     [rcx],rax
        mov     r8,[video_compose_cycles]
        mov     qword [video_compose_cycles],0
        mov     [rcx+8],r8
        mov     rdx,rax
        sub     rdx,[video_frame_begin]
        mov     [rcx+16],rdx
        mov     rdx,[video_motion_start]
        mov     qword [video_motion_start],0
        test    rdx,rdx
        jz      .flags
        sub     rax,rdx
        mov     rdx,rax
.flags:
        mov     [rcx+24],rdx
        mov     rax,[video_frame_bytes]
        mov     [rcx+32],rax
        mov     eax,[video_frame_source]
        cmp     byte [video_gop_present_kind],VIDEO_DIRTY_BANDS
        jne     .kind
        or      eax,4
.kind:
        cmp     byte [cfl_flip_copy],0
        je      .helpers
        or      eax,8
        cmp     byte [bcs_pending],0
        je      .helpers
        or      eax,16
.helpers:
        ; Composition precedes video_frame_grant and can include several
        ; clients. Publish its peak independently from scanout helpers.
        assert VIDEO_MAX_HELPERS <= 3
        mov     edx,[video_tile_helpers]
        mov     dword [video_tile_helpers],0
        shl     edx,5
        or      eax,edx
        or      eax,0x80
        mov     edx,[video_frame_helpers]
        shl     edx,8
        or      eax,edx
        mov     [rcx+40],rax
        inc     qword [video_frame_count]
        ret
