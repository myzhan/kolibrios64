; Experimental Gen9 BCS offload for private surfaces used in synchronous
; page flipping. One submission in flight, one context, no GT reset.
; Never program clocks, interrupt routing, global PAT or a busy engine.
include 'intel-cfl-blt-memory.inc'
include 'intel-cfl-blt-commands.inc'
BCS_TIMEOUT = 5                        ; 50 ms at the normal OS tick
BCS_MIN_BYTES = 512*1024

; Acquire only a free kernel forcewake bit. RDI is the mapped BCS page.
bcs_wake:
        push    rbx
        sub     rsp,32
        ; A previous masked clear can take effect after its posting
        ; read. Wait for deassertion without taking another owner's bit.
        mov     ebx,100
.clear:
        mov     eax,[rdi+0x2044]
        cmp     eax,-1
        je      .fail
        test    al,1
        jz      .acquire
        mov     ecx,10
        call    platform_delay_us
        jc      .fail
        dec     ebx
        jnz     .clear
        jmp     .fail
.acquire:
        mov     dword [rdi+0x1188],0x10001
        mov     ebx,100
.wait:
        mov     eax,[rdi+0x2044]
        cmp     eax,-1
        je      .release
        test    al,1
        jnz     .ok
        mov     ecx,10
        call    platform_delay_us
        jc      .release
        dec     ebx
        jnz     .wait
.release:
        call    bcs_sleep
.fail:
        add     rsp,32
        pop     rbx
        stc
        ret
.ok:
        add     rsp,32
        pop     rbx
        clc
        ret

bcs_sleep:
        mov     dword [rdi+0x1188],0x10000
        mov     eax,[rdi+0x2044]
        ret

; Foreground B command. B may be switched off while leaving both
; private buffers in the CPU flip rotation. Only F12 returns to GOP.
bcs_set:
        video_enter
        test    eax,eax
        jz      .off
        cmp     byte [cfl_flip_wanted],1
        jne     .bad
        cmp     byte [bcs_wedged],0
        jne     .bad
        cmp     byte [bcs_pending],0
        jne     .bad
        call    cfl_flip_native
        jc      .bad
        mov     rax,VIDEO_CANVAS_VA
        cmp     [video_canvas_ptr],rax
        jne     .bad
        cmp     byte [cfl_back_ready],1
        jne     .bad
        mov     eax,[cfl_back_bytes]
        cmp     [video_canvas_mapped],eax
        jb      .bad
        call    bcs_bind
        jc      .bad
        call    bcs_pair_bind
        jnc     .paired
        ; A first-time conflict leaves the existing single-surface path
        ; intact. A lost mapping in an active pair requires restoration.
        cmp     byte [cfl_pair_active],0
        je      .start
        call    cfl_flip_disable
        call    video_request_full_redraw
        jmp     .bad
.paired:
        mov     byte [cfl_pair_active],1
.start:
        mov     byte [bcs_wanted],1
        mov     byte [bcs_tested],0
        mov     byte [bcs_verified],0
        mov     byte [bcs_fault],0
        call    video_request_full_redraw
        jmp     .ok
.off:
        mov     byte [bcs_wanted],0
.ok:
        xor     eax,eax
        video_leave
        ret
.bad:
        mov     byte [bcs_fault],1
        mov     rax,VIDEO_ENOTSUP
        video_leave
        ret

; CF clear when submitted. CF set leaves the CPU path entirely in charge.
bcs_submit:
        cmp     byte [bcs_wanted],1
        jne     .no
        ; Only submit against a known inactive destination and the
        ; matching CPU mapping used by canaries and trial verification.
        mov     rax,CFL_BACK_VA
        cmp     dword [cfl_flip_target],CFL_BACK_SURF
        je      .target
        cmp     byte [cfl_pair_active],1
        jne     .no
        cmp     dword [cfl_flip_target],CFL_PAIR_SURF
        jne     .no
        mov     rax,CFL_PAIR_VA
.target:
        cmp     [video_gop_origin],rax
        jne     .no
        ; Fullscreen programs publish directly, outside the compositor.
        cmp     qword [app_fullscreen_owner],0
        jne     .no
        cmp     byte [bcs_verified],0
        je      .start
        cmp     byte [video_gop_present_kind],VIDEO_DIRTY_BANDS
        jne     .start
        cmp     dword [video_damage_bytes],BCS_MIN_BYTES
        jb      .no
.start:
        video_enter
        mov     rax,VIDEO_CANVAS_VA
        cmp     [video_canvas_ptr],rax
        jne     .reject
        mov     eax,[video_canvas_stride]
        imul    eax,[video_logical_height]
        cmp     eax,[bcs_pinned]
        jne     .reject
        call    bcs_bind
        jc      .reject
        call    bcs_commands
        jc      .cpu
        mov     rdi,[bcs_regs]
        call    bcs_wake
        jc      .reject
        ; PPAT index zero must already be coherent WB through LLC.
        mov     eax,[rdi+0x50e0]
        and     eax,15
        cmp     eax,7
        je      .idle
        cmp     eax,11
        jne     .release
.idle:
        test    dword [rdi+0x9c],0x200
        jz      .release
        cmp     dword [rdi+0x74],-1
        je      .release
        cmp     byte [bcs_owned],0
        jne     .check
        test    dword [rdi+0x29c],0x8000
        jnz     .release
        test    dword [rdi+0x3c],1
        jnz     .release
        cmp     dword [rdi+0x80],0
        jne     .release
        cmp     dword [rdi+0x34],0
        jne     .release
        cmp     dword [rdi+0x30],0
        jne     .release
        mov     dword [rdi+0x98],-1
        mov     dword [rdi+0x29c],0x88008000
        mov     dword [rdi+0x9c],0x01000000
        mov     dword [rdi+0x80],BCS_GGTT
        mov     byte [bcs_owned],1
.check:
        cmp     dword [rdi+0x80],BCS_GGTT
        jne     .release
        test    dword [rdi+0x29c],0x8000
        jz      .release
        mov     eax,[rdi+0x3a0]
        cmp     eax,-1
        je      .release
        and     eax,7
        cmp     eax,6
        je      .release
        mov     [bcs_csb],eax
        call    bcs_prepare
        call    bcs_publish_pixels
        mov     eax,[bcs_seq]
        and     eax,0xffff
        or      eax,0x10000
        mov     [bcs_id],eax
        mov     rdx,[irq_tick_count]
        mov     [bcs_start],rdx
        ; Invalidate the second descriptor, then post our sole LRCA.
        ; Legacy 48-bit PPGTT, privileged ring, force restore, valid.
        mov     dword [rdi+0x230],0
        mov     dword [rdi+0x230],0
        mov     [rdi+0x230],eax
        mov     dword [rdi+0x230],BCS_GGTT+4096+0x11d
        mov     eax,[rdi+0x234]
        mov     byte [bcs_pending],1
        mov     eax,[bcs_work]
        mov     [video_frame_bytes],rax
        video_leave
        clc
        ret
.release:
        call    bcs_sleep
.reject:
        mov     byte [bcs_fault],1
        mov     byte [bcs_wanted],0
.cpu:
        video_leave
.no:
        stc
        ret

; Poll from the BSP without spinning on the engine. A matching post-sync
; token alone is insufficient: also wait for this context's final CSB
; record and engine idle before reusing the ring or changing scanout.
bcs_poll:
        video_enter
        mov     rdi,[bcs_regs]
        mov     eax,[rdi+0x3a0]
        and     eax,7
        cmp     eax,6
        jae     .pending
        cmp     eax,[bcs_csb]
        je      .pending
        mov     ebx,eax
        mov     ecx,[rdi+rax*8+0x370]
        and     ecx,0x1f
        cmp     ecx,0x18
        jne     .pending
        mov     ecx,[rdi+rax*8+0x374]
        cmp     ecx,[bcs_id]
        jne     .pending
        mov     eax,[rdi+0x9c]
        cmp     eax,-1
        je      .pending
        test    eax,0x200
        jz      .pending
        mov     rdx,BCS_VA+BCS_FENCE
        clflush [rdx]
        mfence
        mov     eax,[rdx]
        cmp     eax,[bcs_seq]
        jne     .pending
        shl     ebx,8
        or      ebx,0x07000000
        mov     [rdi+0x3a0],ebx
        call    bcs_sleep
        mov     byte [bcs_pending],0
        cmp     byte [cfl_flip_wanted],0
        je      .discard
        cmp     byte [video_gop_seeded],0
        je      .discard
        ; Direct writers may have replaced a submitted canvas. Preserve
        ; their update and reseed both surfaces without showing the copy.
        cmp     byte [video_gpu_dirty],0
        jne     .discard
        cmp     byte [bcs_verified],0
        jne     .arm
        ; The first transfer to each private root is a full trial.
        ; Verify all pixels in normal RAM before exposing the surface.
        mov     rsi,VIDEO_CANVAS_VA
        mov     rdi,[video_gop_origin]
        mov     ecx,[cfl_back_bytes]
        shr     ecx,3
        cld
        repe    cmpsq
        jne     .mismatch
        mov     al,1
        cmp     dword [cfl_flip_target],CFL_PAIR_SURF
        jne     @f
        mov     al,2
@@:
        or      [bcs_tested],al
        cmp     byte [cfl_pair_active],0
        je      .verified
        cmp     byte [bcs_tested],3
        jne     .arm
.verified:
        mov     byte [bcs_verified],1
.arm:
        call    cfl_flip_commit
        video_leave
        stc
        ret
.pending:
        mov     rax,[irq_tick_count]
        sub     rax,[bcs_start]
        cmp     rax,BCS_TIMEOUT
        jae     .timeout
        video_leave
        stc
        ret
.timeout:
        ; Only the submitted destination can receive a late write.
        ; Keep the other private surface live until GOP is repainted.
        mov     eax,[cfl_flip_target]
        mov     [bcs_quarantine],eax
        call    bcs_sleep
        mov     byte [bcs_wedged],1
        mov     byte [bcs_pending],0
        call    cfl_flip_disable
.mismatch:
        mov     byte [bcs_fault],1
        mov     byte [bcs_wanted],0
.discard:
        call    video_request_full_redraw
        video_leave
        clc
        ret
