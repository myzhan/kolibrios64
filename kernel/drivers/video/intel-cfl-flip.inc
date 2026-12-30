; Gen9 synchronous primary plane flips. Keep at most one armed surface.
; PLANE_SURF is the request, PLANE_SURFLIVE identifies the scanout the
; display actually latched. Neither a changed frame count nor readback of
; the request alone permits reuse of the front buffer.
CFL_PLANE_SURF = 0x19c
CFL_PLANE_LIVE = 0x1ac
CFL_FLIP_TIMEOUT = 10                  ; 100 ms, two periods at 20 Hz

; Use a native canvas with the firmware pixel order and physical pitch. Recheck after every geometry
; change, including changes to the effective bounds with unchanged GOP.
cfl_flip_native:
        cmp     byte [video_gop_wc],1
        jne     .bad
        cmp     byte [app_tasks_ready],1
        jne     .bad
        cmp     byte [video_gop_viewport],GOP_VIEW_SAFE
        je      .bad
        cmp     dword [video_gop_format],VIDEO_FMT_BGRX
        ja      .bad
        test    byte [video_gop_pitch],15
        jnz     .bad
        mov     eax,[video_logical_width]
        cmp     eax,[video_gop_pitch]
        ja      .bad
        cmp     eax,[video_gop_width]
        jne     .bad
        mov     ecx,[video_limit_width]
        test    ecx,ecx
        jz      .stride
        cmp     ecx,eax
        jb      .bad
.stride:
        shl     eax,2
        test    eax,63
        jnz     .bad
        cmp     eax,[video_canvas_stride]
        jne     .bad
        mov     edx,[video_logical_height]
        cmp     edx,[video_gop_height]
        jne     .bad
        mov     ecx,[video_limit_height]
        test    ecx,ecx
        jz      .ok
        cmp     ecx,edx
        jb      .bad
.ok:
        clc
        ret
.bad:
        stc
        ret

; RDI = adopted primary plane. Never take over another surface, change
; asynchronous mode, touch an encrypted surface or reprogram compression.
cfl_flip_plane:
        sub     rsp,40
        call    cfl_frame
        test    eax,eax
        jz      .bad
        mov     rdi,[cfl_pipe_base]
        cmp     rdi,[cfl_flip_pipe]
        jne     .bad
        mov     rax,[cfl_regs]
        test    dword [rax+0x43208],0x80000000
        jnz     .bad
        mov     eax,[rdi+0x180]
        ; As in cfl_match_pipe, bit 20 selects RGBX in memory.
        ; Revalidate it on every arm, including a firmware restore.
        and     eax,0x8f109f03
        cmp     dword [video_gop_format],VIDEO_FMT_RGBX
        jne     @f
        xor     eax,0x100000
@@:
        cmp     eax,0x84000000
        jne     .bad
        cmp     dword [rdi+0x1a4],0
        jne     .bad
        mov     eax,[rdi+0x188]
        and     eax,0xfff
        shl     eax,4
        cmp     eax,[video_gop_pitch]
        jne     .bad
        mov     eax,[video_gop_height]
        dec     eax
        shl     eax,16
        add     eax,[video_gop_width]
        dec     eax
        cmp     eax,[rdi+0x190]
        jne     .bad
        mov     eax,[rdi+CFL_PLANE_SURF]
        cmp     eax,[cfl_surface]
        je      .live
        cmp     byte [cfl_back_ready],0
        je      .bad
        cmp     eax,CFL_BACK_SURF
        je      .live
        cmp     byte [cfl_flip_owned],0
        je      .bad
        cmp     byte [cfl_pair_ready],0
        je      .bad
        cmp     eax,CFL_PAIR_SURF
        jne     .bad
.live:
        mov     edx,[rdi+CFL_PLANE_LIVE]
        cmp     edx,[cfl_surface]
        je      .ok
        cmp     byte [cfl_back_ready],0
        je      .bad
        cmp     edx,CFL_BACK_SURF
        je      .ok
        cmp     byte [cfl_flip_owned],0
        je      .bad
        cmp     byte [cfl_pair_ready],0
        je      .bad
        cmp     edx,CFL_PAIR_SURF
        jne     .bad
.ok:
        add     rsp,40
        clc
        ret
.bad:
        add     rsp,40
        stc
        ret

; Called by the foreground display command with EAX = 0/1.
cfl_flip_set:
        video_enter
        test    eax,eax
        jnz     .enable
        call    cfl_cursor_release_private
        mov     byte [bcs_wanted],0
        xor     eax,eax
        jmp     .set
.enable:
        cmp     byte [bcs_wedged],0
        jne     .fail
        cmp     byte [bcs_pending],0
        jne     .fail
        cmp     byte [cfl_flip_wanted],1
        je      .ok
        cmp     byte [cfl_flip_pending],0
        jne     .fail
        test    byte [cfl_sink],4
        jz      .fail
        cmp     byte [cfl_phase],CFL_IDLE
        jne     .fail
        call    cfl_flip_native
        jc      .fail
        test    dword [cfl_surface],4095
        jnz     .fail
        mov     rax,[cfl_pipe_base]
        mov     [cfl_flip_pipe],rax
        call    cfl_flip_plane
        jc      .fail
        cmp     eax,[cfl_surface]
        jne     .fail
        cmp     edx,eax
        jne     .fail
        call    cfl_back_alloc
        jc      .fail
        call    cfl_cursor_private
        mov     eax,1
.set:
        mov     byte [cfl_pair_active],0
        mov     [cfl_flip_wanted],al
        mov     byte [cfl_flip_fault],0
        call    video_request_full_redraw
.ok:
        xor     eax,eax
        jmp     .out
.fail:
        mov     byte [cfl_flip_fault],1
        mov     rax,VIDEO_ENOTSUP
.out:
        video_leave
        ret

; Poll also on idle passes. Never spin for vblank. A missed latch must
; repair the firmware surface even if no application submits another frame.
cfl_flip_poll:
        cmp     byte [bcs_pending],0
        jne     bcs_poll
        cmp     byte [cfl_flip_pending],0
        je      .ready
        video_enter
        call    cfl_flip_plane
        jc      .lost
        cmp     eax,[cfl_flip_target]
        jne     .lost
        cmp     eax,edx
        je      .latched
        mov     rax,[irq_tick_count]
        sub     rax,[cfl_flip_start]
        cmp     rax,CFL_FLIP_TIMEOUT
        jae     .lost
        video_leave
        stc
        ret
.latched:
        cmp     byte [cfl_flip_copy],0
        jne     .count
        mov     byte [cfl_flip_owned],0
        jmp     .complete
.count:
        mov     byte [cfl_flip_confirmed],1
        ; No later GOP submission can pass a pending flip. Annotate its
        ; original ring slot with time to first observed live address.
        mov     ecx,dword [video_frame_count]
        dec     ecx
        and     ecx,FRAME_SAMPLE_COUNT-1
        imul    ecx,FRAME_SAMPLE_BYTES
        lea     rcx,[video_frame_samples+rcx]
        test    byte [rcx+40],8
        jz      .complete
        lfence
        rdtsc
        shl     rdx,32
        or      rax,rdx
        sub     rax,[rcx]
        jbe     .complete
        mov     rdx,rax
        shr     rdx,48
        jnz     .complete
        shl     rax,16
        or      [rcx+40],rax
.complete:
        mov     byte [cfl_flip_pending],0
        ; A second private root needs its own full trial. In single
        ; mode a return to GOP makes the private surface writable.
        cmp     byte [bcs_wanted],0
        je      .out
        cmp     byte [bcs_verified],0
        jne     .out
        cmp     qword [app_fullscreen_owner],0
        jne     .out
        mov     byte [video_gpu_dirty],1
.out:
        video_leave
.ready:
        clc
        ret
.lost:
        call    cfl_flip_disable
        call    video_request_full_redraw
        video_leave
        clc
        ret

cfl_flip_disable:
        mov     byte [cfl_pair_active],0
        mov     byte [bcs_wanted],0
        mov     byte [cfl_flip_fault],1
        mov     byte [cfl_flip_wanted],0
        mov     byte [cfl_flip_pending],0
        mov     byte [cfl_flip_confirmed],0
        jmp     cfl_cursor_release_private

; Return CF clear to stream to the inactive surface. On fallback the
; firmware framebuffer and its shadow must be seeded as a pair.
cfl_flip_begin:
        video_enter
        cmp     byte [cfl_flip_wanted],0
        je      .direct
        call    cfl_flip_native
        jc      .direct
        call    cfl_flip_plane
        jc      .lost
        cmp     eax,edx
        jne     .lost
        mov     ecx,CFL_BACK_SURF
        mov     rax,CFL_BACK_VA
        cmp     edx,ecx
        jne     .target
        cmp     byte [cfl_pair_active],0
        je      .firmware
        mov     ecx,CFL_PAIR_SURF
        mov     rax,CFL_PAIR_VA
        jmp     .target
.firmware:
        mov     ecx,[cfl_surface]
        mov     rax,[video_gop_va]
.target:
        mov     [cfl_flip_target],ecx
        mov     [video_gop_origin],rax
        cmp     byte [video_gop_seeded],0
        je      .fresh
        cmp     byte [cfl_flip_copy],0
        jne     .merge
.fresh:
        mov     byte [video_gop_present_kind],1
        mov     byte [cfl_flip_confirmed],0
.merge:
        call    cfl_flip_merge
        mov     byte [video_gop_seeded],1
        mov     byte [cfl_flip_copy],1
        video_leave
        clc
        ret
.lost:
        call    cfl_flip_disable
.direct:
        cmp     byte [cfl_flip_copy],0
        je      .out
        mov     byte [video_gop_seeded],0
        mov     byte [cfl_flip_copy],0
        mov     byte [cfl_flip_confirmed],0
.out:
        video_leave
        stc
        ret

; Called after all writers have fenced. Validate the latch again before
; arming a different surface. A direct render has repaired the original
; framebuffer, so it is now safe to restore the firmware address.
cfl_flip_commit:
        video_enter
        call    cfl_flip_plane
        jc      .lost
        cmp     byte [cfl_flip_copy],0
        je      .restore
        cmp     eax,edx
        jne     .lost
        cmp     eax,[cfl_flip_target]
        je      .lost
        mov     byte [cfl_flip_owned],1
        jmp     .arm
.restore:
        mov     ecx,[cfl_surface]
        mov     [cfl_flip_target],ecx
        cmp     eax,ecx
        jne     .arm
        cmp     edx,ecx
        je      .released
        ; A previous return request was not latched within the deadline.
        ; Keep both owned surfaces current without spinning or rearming.
        call    cfl_flip_mirror
        jmp     .out
.released:
        mov     byte [cfl_flip_owned],0
        jmp     .out
.arm:
        mov     eax,[cfl_flip_target]
        mov     [rdi+CFL_PLANE_SURF],eax
        cmp     [rdi+CFL_PLANE_SURF],eax
        jne     .lost
        mov     rax,[irq_tick_count]
        mov     [cfl_flip_start],rax
        mov     byte [cfl_flip_pending],1
        jmp     .out
.lost:
        call    cfl_flip_disable
        cmp     byte [cfl_flip_copy],0
        je      .out
        call    video_request_full_redraw
.out:
        video_leave
        ret

; Each buffer is one update behind. Union THIS frame with the immediately
; preceding damage, saving only the unmerged input for next time. Reusing
; the union as history would make damage grow monotonically.
cfl_flip_merge:
        cmp     byte [video_gop_present_kind],VIDEO_DIRTY_BANDS
        je      .partial
        mov     dword [cfl_old_end],0
        ret
.partial:
        mov     r8d,[video_damage_top]
        mov     r9d,[video_damage_end]
        mov     r10d,[cfl_old_top]
        mov     r11d,[cfl_old_end]
        mov     [cfl_old_top],r8d
        mov     [cfl_old_end],r9d
        test    r11d,r11d
        jnz     .union
        ; Previous update was full. Save the new bands and seed the
        ; second buffer in full even for a one-pixel change.
        mov     ecx,r9d
        sub     ecx,r8d
        shl     ecx,VIDEO_ROW_SHIFT-3
        shl     r8d,VIDEO_ROW_SHIFT
        lea     rsi,[video_damage_rows+r8]
        lea     rdi,[cfl_old_rows+r8]
        cld
        rep     movsq
        mov     byte [video_gop_present_kind],1
        ret
.union:
        sub     rsp,72
        mov     r12d,r8d
        mov     r13d,r9d
        mov     r14d,r10d
        mov     r15d,r11d
        mov     ebx,r12d
        cmp     ebx,r14d
        cmova   ebx,r14d
        mov     [video_damage_top],ebx
        mov     ebp,r13d
        cmp     ebp,r15d
        cmovb   ebp,r15d
        mov     [video_damage_end],ebp
.row:
        mov     eax,ebx
        shl     eax,VIDEO_ROW_SHIFT
        lea     rdi,[video_damage_rows+rax]
        lea     rsi,[cfl_old_rows+rax]
        cmp     ebx,r12d
        jb      .empty
        cmp     ebx,r13d
        jb      .swap
.empty:
        repeat VIDEO_SPANS
                mov     qword [rdi+(%-1)*8],0
        end repeat
.swap:
        ; The outgoing row is the exact unmerged update. Keep a private
        ; copy while inserting all of the previous frame's intervals.
        repeat VIDEO_SPANS
                mov     rax,[rsi+(%-1)*8]
                mov     [rsp+32+(%-1)*8],rax
                mov     rax,[rdi+(%-1)*8]
                mov     [rsi+(%-1)*8],rax
        end repeat
        cmp     ebx,r14d
        jb      .next
        cmp     ebx,r15d
        jae     .next
        xor     esi,esi
.span:
        mov     r8d,[rsp+36+rsi]
        test    r8d,r8d
        jz      .next
        mov     r10d,[rsp+32+rsi]
        call    video_span_insert
        add     [video_damage_bytes],eax
        add     esi,8
        cmp     esi,VIDEO_ROW_BYTES
        jb      .span
.next:
        inc     ebx
        cmp     ebx,ebp
        jb      .row
        add     rsp,72
        ret

; Emergency fallback for a stalled return to the firmware plane. Keep
; the pinned surface up to date until the hardware reports the original
; live address again. This rare path must also support a scaled canvas.
cfl_flip_mirror:
        ; EDX is PLANE_SURFLIVE, which can name either private scanout.
        ; Never let CPU repair race a late write from a timed-out engine.
        cmp     edx,[bcs_quarantine]
        je      .skip
        mov     r8,CFL_BACK_VA
        cmp     edx,CFL_BACK_SURF
        je      .selected
        cmp     edx,CFL_PAIR_SURF
        jne     .skip
        mov     r8,CFL_PAIR_VA
.selected:
        sub     rsp,56
        mov     [rsp+48],r8
        mov     ecx,[video_gop_width]
        mov     edx,[video_gop_height]
        mov     r9d,[video_gop_pitch]
        mov     eax,[video_gop_format]
        mov     [rsp+32],eax
        movzx   eax,byte [video_gop_viewport]
        mov     [rsp+40],eax
        call    video_render_scanout
        mov     rdx,[rsp+48]
        mov     ecx,[cfl_back_bytes]
.flush:
        sub     ecx,64
        clflush [rdx+rcx]
        jnz     .flush
        mfence
        add     rsp,56
.skip:
        ret
