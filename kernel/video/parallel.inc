; The BSP owns layer order and presentation. Borrow idle scheduler lanes
; for one client or one output at a time, never preempt a user slice.
VIDEO_MAX_HELPERS = 3
VIDEO_STRIPE_SHIFT = 4
VIDEO_STRIPE_ROWS = 1 shl VIDEO_STRIPE_SHIFT
VIDEO_HELPER_BYTES = 512*1024

; EAX = bytes in [R12D,R13D). Return the number of offers in EAX.
video_dispatch:
        video_enter
        xor     ebx,ebx
        cmp     eax,VIDEO_HELPER_BYTES
        jb      .out
        ; Client uploads and tile composition touch only WB memory.
        cmp     byte [video_scan_task],VIDEO_SCAN_UPLOAD
        je      .lanes
        cmp     byte [video_scan_task],VIDEO_SCAN_TILES
        je      .lanes
        cmp     byte [video_gop_wc],1
        jne     .out
.lanes:
        cmp     byte [app_smp_enabled],1
        jne     .out
        cmp     qword [app_smp_pending_cpu],0
        jne     .out
        cmp     dword [smp_online_count],2
        jb      .out
        mov     [video_smp_cursor],r12d
        mov     [video_smp_end],r13d
        mov     esi,eax
.offer:
        call    app_smp_find_lane
        jc      .out
        ; Slot zero is reserved for the BSP. Publish each helper's
        ; private scaled row before handing over its state page.
        lea     eax,[rbx+1]
        imul    eax,VIDEO_SCANOUT_COLUMNS*4
        mov     [r14+APP_SMP_VIDEO_ROW],eax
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
        call    video_scan_range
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
        cmp     byte [video_scan_task],VIDEO_SCAN_SHUFFLE
        jne     .publish
        ; A helper without SSSE3 must decline before claiming a stripe.
        mov     eax,1
        cpuid
        bt      ecx,9
        jnc     .done
        jmp     .take
.publish:
        cmp     byte [video_scan_task],VIDEO_SCAN_PUBLISH
        jne     .take
        ; The BSP validated its own cache line size and instruction set.
        ; A differing AP can decline before claiming any source rows.
        mov     eax,1
        cpuid
        test    edx,1 shl 19
        jz      .done
        cmp     bh,8
        jne     .done
        cmp     byte [bcs_flushopt],0
        je      .take
        mov     eax,7
        xor     ecx,ecx
        cpuid
        bt      ebx,23
        jnc     .done
.take:
        call    video_take_stripes
        ; Complete this CPU's WC stores or CLFLUSHOPT before publishing DONE.
        sfence
.done:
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
        xor     r8d,r8d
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
        inc     r8d
.skip:
        test    ebx,ebx
        jnz     .next
        ; A client upload is not a compose or output job. Even an
        ; unchanged submission can use helpers without creating a frame.
        cmp     byte [video_scan_task],VIDEO_SCAN_UPLOAD
        je      .done
        ; Count only helpers that completed work. Composition can run
        ; several jobs before one presentation, so keep its peak per job.
        cmp     byte [video_scan_task],VIDEO_SCAN_TILES
        jne     .output
        cmp     r8d,[video_tile_helpers]
        jbe     .done
        mov     [video_tile_helpers],r8d
.done:
        ret
.output:
        mov     [video_frame_helpers],r8d
        ret
