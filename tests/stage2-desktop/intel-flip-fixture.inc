; Replace only missing device resources: MMIO pages, PCI GGMS and vblank.
; Bind real kernel pages through the production VMM and validate every PTE.
fixture_flip_map:
        inc     dword [fixture_flip_maps]
        xor     eax,eax
        ret
fixture_flip_resolve:
        cmp     byte [fixture_flip_bad_leaf],0
        je      mm_vmm_resolve
        cmp     esi,24
        jne     mm_vmm_resolve
        mov     eax,-1
        ret

fixture_flip_alloc:
        video_enter
        inc     byte [fixture_flip_tries]
        cmp     byte [fixture_flip_tries],1
        je      .new
        ; A retained page replaced by another owner must not be cleared.
        mov     rbx,[fixture_gtt+32]
        mov     qword [fixture_gtt+32],0x23450001
        call    cfl_back_alloc
        jnc     .failed
        cmp     qword [fixture_gtt+32],0x23450001
        jne     .failed
        mov     [fixture_gtt+32],rbx
        call    cfl_back_alloc
        jc      .failed
        jmp     .again
.new:
        mov     qword [fixture_gtt+4096],0x12345001
        call    cfl_back_alloc
        jnc     .failed
        cmp     qword [fixture_gtt+4096],0x12345001
        jne     .failed
        cmp     dword [fixture_flip_maps],0
        jne     .failed
        mov     qword [fixture_gtt+4096],0
        mov     byte [fixture_flip_bad_leaf],1
        call    cfl_back_alloc
        jnc     .failed
        cmp     dword [fixture_flip_maps],0
        jne     .failed
        cmp     dword [cfl_back_bytes],0
        jne     .failed
        xor     eax,eax
        lea     rdi,[fixture_gtt]
        mov     ecx,8100
        cld
        repe scasq
        jne     .failed
        mov     byte [fixture_flip_bad_leaf],0
        call    cfl_back_alloc
        jc      .failed
        cmp     dword [fixture_flip_maps],0
        jne     .failed
        cmp     dword [fixture_tlb+8],1
        jne     .failed
        cmp     dword [cfl_back_bytes],3840*2160*4
        jne     .failed
        mov     rsi,CFL_BACK_VA
        xor     ebx,ebx
        sub     rsp,64
.leaf:
        mov     rcx,rsi
        lea     rdx,[rsp+32]
        call    mm_vmm_resolve
        test    eax,eax
        jnz     .wrong
        mov     rax,[rsp+80]
        or      rax,1
        cmp     rax,[fixture_gtt+rbx*8]
        jne     .wrong
        add     rsi,4096
        inc     ebx
        cmp     ebx,8100
        jb      .leaf
        add     rsp,64
        lea     rsi,[.ok]
        call    com1_puts
.again:
        video_leave
        clc
        ret
.wrong:
        add     rsp,64
.failed:
        lea     rsi,[.bad]
        call    com1_puts
        video_leave
        stc
        ret
.ok db 'CFL-GGTT-OK',13,10,0
.bad db 'CFL-GGTT-FAIL',13,10,0

; A real VGA device cannot scan out the Intel plane. Keep the simulated
; primary in the unused GOP shadow and show the selected surface on VGA.
; The first poll always observes the previous live address. The second
; activation deliberately stalls until timeout to check rollback.
fixture_flip_vblank:
        video_enter
        cmp     byte [bcs_wedged],0
        je      .cpu
        cmp     byte [fixture_mirror_seen],0
        je      .expire
.cpu:
        cmp     byte [fixture_flip_tries],2
        jne     .normal
        cmp     dword [cfl_flip_target],CFL_BACK_SURF
        jne     .normal
.expire:
        mov     rax,[irq_tick_count]
        sub     rax,CFL_FLIP_TIMEOUT
        mov     [cfl_flip_start],rax
        jmp     .out
.normal:
        xor     byte [fixture_flip_delay],1
        jnz     .out
        mov     rdi,[cfl_pipe_base]
        mov     eax,[rdi+CFL_PLANE_SURF]
        mov     [rdi+CFL_PLANE_LIVE],eax
        cmp     byte [cfl_flip_copy],0
        je      .out
        mov     rsi,[video_gop_origin]
        mov     rdi,[video_gop_va]
        mov     ecx,3840*2160/2
        cld
        rep     movsq
        sfence
        lea     rsi,[.latched]
        call    com1_puts
.out:
        video_leave
        ret
.latched db 13,10,'CFL-LATCH',13,10,0

; Verify both complete buffers before arming, even on partial damage.
fixture_flip_pixels:
        video_enter
        sfence
        mov     rdi,[cfl_pipe_base]
        mov     eax,[rdi+CFL_PLANE_LIVE]
        cmp     eax,[cfl_flip_target]
        je      .failed
        mov     rdi,[video_gop_origin]
        mov     rsi,[video_canvas_ptr]
        mov     ecx,3840*2160/2
        cld
        repe    cmpsq
        jne     .failed
        mov     rax,[fixture_compare_bytes]
        cmp     rax,[video_frame_bytes]
        jne     .failed
        cmp     byte [video_gop_present_kind],VIDEO_DIRTY_BANDS
        jne     .full
        cmp     eax,[video_damage_bytes]
        jne     .failed
        lea     rsi,[.bands]
        jmp     .print
.full:
        cmp     eax,3840*2160*4
        jne     .failed
        lea     rsi,[.seed]
        jmp     .print
.failed:
        lea     rsi,[.bad]
.print:
        call    com1_puts
        video_leave
        ret
.seed db 'CFL-FLIP-FULL',13,10,0
.bands db 'CFL-FLIP-BANDS',13,10,0
.bad db 'CFL-FLIP-FAIL',13,10,0

; After the copy timeout, leave the firmware restore request unlatched.
; Damage the live private surface and verify CPU repair goes only there.
fixture_flip_mirror:
        cmp     byte [bcs_wedged],0
        je      cfl_flip_mirror
        video_enter
        cmp     edx,0x16000000
        jne     .bad
        cmp     dword [bcs_quarantine],0x10000000
        jne     .bad
        mov     rax,CFL_PAIR_VA
        xor     dword [rax+4096],1
        call    cfl_flip_mirror
        mov     rsi,[video_canvas_ptr]
        mov     rdi,CFL_PAIR_VA
        mov     ecx,3840*2160/2
        cld
        repe    cmpsq
        jne     .bad
        mov     rax,CFL_BACK_VA
        cmp     dword [rax+4096],0x66778899
        jne     .bad
        mov     rdi,[cfl_pipe_base]
        mov     eax,[cfl_surface]
        cmp     [rdi+CFL_PLANE_SURF],eax
        jne     .bad
        mov     [rdi+CFL_PLANE_LIVE],eax
        mov     byte [fixture_mirror_seen],1
        lea     rsi,[.ok]
        call    com1_puts
        video_leave
        ret
.bad:
        lea     rsi,[.fail]
        call    com1_puts
        video_leave
        ret
.ok db 'BCS-MIRROR-OK',13,10,0
.fail db 'BCS-FAIL',13,10,0
