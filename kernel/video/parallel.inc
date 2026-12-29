; The BSP owns composition and presentation. Borrow only idle scheduler
; lanes for large native WC submissions, never preempt a user slice.
VIDEO_MAX_HELPERS = 3
VIDEO_STRIPE_ROWS = 16
VIDEO_HELPER_BYTES = 512*1024

video_dispatch:
        video_enter
        xor     ebx,ebx
        cmp     byte [video_gop_wc],1
        jne     .out
        cmp     byte [app_smp_enabled],1
        jne     .out
        cmp     qword [app_smp_pending_cpu],0
        jne     .out
        cmp     dword [smp_online_count],2
        jb      .out
        mov     ecx,[video_logical_height]
        xor     edx,edx
        mov     eax,[video_canvas_stride]
        imul    eax,ecx
        cmp     byte [video_gop_present_kind],VIDEO_DIRTY_BANDS
        jne     .size
        ; Use actual covered bytes, ignoring empty rows between updates.
        ; Bound work stealing to the first through last damaged row.
        xor     eax,eax
        mov     edx,ecx
        xor     r8d,r8d
        xor     r9d,r9d
.row:
        mov     r10d,[video_damage_rows+r8*8+4]
        sub     r10d,[video_damage_rows+r8*8]
        jbe     .skip
        add     eax,r10d
        cmp     edx,r8d
        cmova   edx,r8d
        lea     r9d,[r8+1]
.skip:
        inc     r8d
        cmp     r8d,ecx
        jb      .row
        mov     ecx,r9d
.size:
        cmp     eax,VIDEO_HELPER_BYTES
        jb      .out
        mov     [video_smp_cursor],edx
        mov     [video_smp_end],ecx
        mov     esi,eax
.offer:
        call    app_smp_find_lane
        jc      .out
        mov     [video_scan_workers+rbx*8],r14
        mov     dword [r14+APP_SMP_STATE],APP_SMP_VIDEO
        mfence
        mov     rax,IRQ_LAPIC_VA
        lapic_ipi rax,edx,SMP_IPI_VECTOR
        inc     ebx
        cmp     ebx,VIDEO_MAX_HELPERS
        jae     .out
        sub     esi,VIDEO_HELPER_BYTES
        cmp     esi,VIDEO_HELPER_BYTES
        jae     .offer
.out:
        mov     eax,ebx
        video_leave
        ret

; The BSP also takes work, so a delayed IPI never owns a required stripe.
video_take_stripes:
        sub     rsp,40
.next:
        mov     r12d,VIDEO_STRIPE_ROWS
        lock xadd [video_smp_cursor],r12d
        cmp     r12d,[video_smp_end]
        jae     .out
        lea     r13d,[r12+VIDEO_STRIPE_ROWS]
        cmp     r13d,[video_smp_end]
        cmova   r13d,[video_smp_end]
        call    video_native_range
        jmp     .next
.out:
        add     rsp,40
        ret

; Called with interrupts disabled on the AP idle stack. Claim the job
; before accessing any frame data. DONE reserves the lane until collection.
video_smp_enter_ap:
        mov     eax,APP_SMP_VIDEO
        mov     edx,APP_SMP_PAINTING
        lock cmpxchg [r12+APP_SMP_STATE],edx
        jne     smp_ap_idle
        mov     r15,r12
        sub     rsp,64
        movdqu  [rsp+32],xmm0
        movdqu  [rsp+48],xmm1
        xor     r14d,r14d
        call    video_take_stripes
        sfence
        movdqu  xmm0,[rsp+32]
        movdqu  xmm1,[rsp+48]
        add     rsp,64
        mov     r12,r15
        mov     [r12+APP_SMP_VIDEO_BYTES],r14d
        mov     dword [r12+APP_SMP_STATE],APP_SMP_VIDEO_DONE
        jmp     smp_ap_idle

; Withdraw unclaimed offers atomically. Never recycle a live writer's
; canvas or shadow, even if it took the last stripe before the BSP.
video_join:
.next:
        dec     ebx
        mov     rcx,[video_scan_workers+rbx*8]
        mov     eax,APP_SMP_VIDEO
        mov     edx,APP_SMP_IDLE
        lock cmpxchg [rcx+APP_SMP_STATE],edx
        je      .skip
.wait:
        cmp     dword [rcx+APP_SMP_STATE],APP_SMP_VIDEO_DONE
        je      .collect
        pause
        jmp     .wait
.collect:
        mov     eax,[rcx+APP_SMP_VIDEO_BYTES]
        mov     dword [rcx+APP_SMP_STATE],APP_SMP_IDLE
        test    eax,eax
        jz      .skip
        add     r14d,eax
        inc     dword [video_frame_helpers]
.skip:
        test    ebx,ebx
        jnz     .next
        ret
