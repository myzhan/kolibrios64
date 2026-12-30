; The BSP services BLIT and BLITTER without yielding. The active process
; is quiescent throughout, so the validated kernel aliases remain valid
; until the last copy. Never keep a projection across a syscall boundary.
; R13 = first user pixel, R14 = signed byte stride, EBX:EBP = clipped
; dimensions, RDI = first destination, ESI = backing stride in bytes.
assert DISPLAY_MAX_WIDTH <= 4096
assert MM_PAGE_SIZE = 4096
assert VIDEO_STRIPE_ROWS mod 8 = 0
app_window_upload:
        cmp     ebx,DISPLAY_MAX_WIDTH
        ja      app_h_blit.einval
        cmp     ebp,DISPLAY_MAX_HEIGHT
        ja      app_h_blit.einval
        mov     r12,r13
        xor     r15d,r15d
        shl     ebx,2
        lea     r9,[app_upload_pages]
        mov     qword [app_upload_last],-1
.check:
        ; Signed pitch, clipping and split pixels make the number of
        ; page spans per row variable. Index the validated list by stripe.
        test    r15d,VIDEO_STRIPE_ROWS-1
        jnz     .resolve
        mov     eax,r15d
        shr     eax,VIDEO_STRIPE_SHIFT
        mov     [app_upload_stripes+rax*8],r9
.resolve:
        mov     rcx,r12
        mov     edx,ebx
        call    app_check_range.collect
        test    eax,eax
        jnz     app_h_blit.out
        add     r12,r14
        inc     r15d
        cmp     r15d,ebp
        jb      .check

        ; No worker sees user VAs to dereference or consults a user
        ; page table. The source VA only supplies the in-page offset.
        mov     [app_upload_source],r13
        mov     [app_upload_step],r14
        mov     [app_upload_target],rdi
        mov     [app_upload_pitch],esi
        mov     [app_upload_width],ebx
        mov     byte [video_scan_task],VIDEO_SCAN_UPLOAD
        xor     r12d,r12d
        mov     r13d,ebp
        xor     r14d,r14d
        xor     r15d,r15d
        mov     eax,ebx
        imul    eax,ebp
        cmp     eax,VIDEO_HELPER_BYTES
        jb      .serial
        call    video_dispatch
        test    eax,eax
        jz      .serial
        mov     ebx,eax
        call    video_take_stripes
        call    video_join
        mov     ebx,[app_upload_width]
        jmp     .collect
.serial:
        call    app_upload_range
.collect:
        ; Only the BSP publishes damage. Reduce in row order even when
        ; helpers finished out of order, preserving the sparse merge order.
        mov     rcx,[app_window_running]
        cmp     byte [rcx+window_dirty],1
        je      app_h_blit.done
        mov     rax,rdi
        sub     rax,[rcx+window_pixels]
        xor     edx,edx
        div     esi
        shr     edx,2
        mov     r12d,edx
        mov     r13d,eax
        lea     r15,[app_upload_bands]
        xor     edi,edi                 ; pending run, or no changed rows
.reduce:
        cmp     dword [r15],-1
        je      .next
        test    rdi,rdi
        jz      .begin
        ; Consecutive bands with identical horizontal masks need just
        ; one scan and one set of damage requests. Compare actual row
        ; bounds, not band indices, to avoid bridging unchanged lines.
        mov     eax,[rdi+4]
        inc     eax
        cmp     eax,[r15]
        jne     .flush
        repeat 4
                mov     rax,[r15+16+(%-1)*8]
                cmp     rax,[rdi+16+(%-1)*8]
                jne     .flush
        end repeat
        mov     eax,[r15+4]
        mov     [rdi+4],eax
        jmp     .next
.flush:
        mov     rcx,rdi
        call    .publish
.begin:
        mov     rdi,r15
.next:
        add     r15,64
        sub     ebp,8
        ja      .reduce
        test    rdi,rdi
        jz      app_h_blit.published
        mov     rcx,rdi
        call    .publish
        jmp     app_h_blit.published

; Merge contiguous groups in each eight-row band. Bound fragmentation by
; joining everything after the seventh gap, then let the existing sparse
; damage tracker combine adjacent bands and earlier calls.
.publish:
        app_enter
        mov     rbp,rcx
        mov     r14d,ebx
        shr     r14d,2
        add     ebx,63
        shr     ebx,6
        xor     esi,esi
        mov     edi,APP_DAMAGE_LIMIT
.scan:
        bt      dword [rbp+16],esi
        jc      .run
        inc     esi
        cmp     esi,ebx
        jb      .scan
        jmp     .done
.run:
        imul    r10d,esi,16
        dec     edi
        jnz     .extend
        mov     esi,ebx
        jmp     .emit
.extend:
        inc     esi
        cmp     esi,ebx
        jae     .emit
        bt      dword [rbp+16],esi
        jc      .extend
.emit:
        imul    r8d,esi,16
        cmp     r8d,r14d
        cmova   r8d,r14d
        sub     r8d,r10d
        add     r10d,r12d
        mov     r11d,[rbp]
        mov     r9d,[rbp+4]
        sub     r9d,r11d
        inc     r9d
        add     r11d,r13d
        call    app_window_present
        cmp     esi,ebx
        jb      .scan
.done:
        app_leave
        ret

; R12D:R13D = local row bounds, R14D = cumulative bytes assigned to
; this CPU. Each stripe starts at an eight-row boundary. No two CPUs
; write the same destination bytes or share a band record.
app_upload_range:
        mov     eax,r13d
        sub     eax,r12d
        imul    eax,[app_upload_width]
        add     r14d,eax
        app_enter
        mov     ebp,r13d
        mov     r15d,r12d
        mov     ebx,[app_upload_width]
        mov     esi,[app_upload_pitch]
        mov     edi,esi
        imul    edi,r15d
        add     rdi,[app_upload_target]
        mov     r14,[app_upload_step]
        mov     r13,r14
        imul    r13,r15
        add     r13,[app_upload_source]
        shr     r12d,VIDEO_STRIPE_SHIFT
        mov     r12,[app_upload_stripes+r12*8]
        mov     rax,[app_window_running]
        cmp     byte [rax+window_dirty],1
        je      .direct
        sub     rsp,96
        movdqu  [rsp+32],xmm0
        movdqu  [rsp+48],xmm1
        movdqu  [rsp+64],xmm2
        movdqu  [rsp+80],xmm3
        movdqu  [rsp+96],xmm4
        movdqu  [rsp+112],xmm5
        lea     r11,[app_upload_bands+r15*8]
        cld
.band:
        pxor    xmm0,xmm0
        movdqu  [r11+16],xmm0
        movdqu  [r11+32],xmm0
        mov     dword [r11],-1       ; first changed row
.row:
        xor     r9d,r9d                 ; local byte offset
        mov     eax,r13d
        and     eax,4095
.page:
        mov     rdx,[r12]
        add     r12,8
        add     rdx,rax
        sub     rdx,r9
        lea     r10d,[r9+4096]
        sub     r10d,eax
        cmp     r10d,ebx
        cmova   r10d,ebx                ; exclusive row/page boundary
        test    r9d,63
        jnz     .fragment
.group:
        lea     eax,[r9+64]
        cmp     eax,r10d
        ja      .fragment
        ; SSE2, unaligned on both sides. Check every byte including X.
        ; The exact values compared stay in registers for a changed store.
        movdqu  xmm0,[rdx+r9]
        movdqu  xmm4,[rdi+r9]
        pxor    xmm4,xmm0
        movdqu  xmm1,[rdx+r9+16]
        movdqu  xmm5,[rdi+r9+16]
        pxor    xmm5,xmm1
        por     xmm4,xmm5
        movdqu  xmm2,[rdx+r9+32]
        movdqu  xmm5,[rdi+r9+32]
        pxor    xmm5,xmm2
        por     xmm4,xmm5
        movdqu  xmm3,[rdx+r9+48]
        movdqu  xmm5,[rdi+r9+48]
        pxor    xmm5,xmm3
        por     xmm4,xmm5
        pxor    xmm5,xmm5
        pcmpeqd xmm4,xmm5
        movmskps ecx,xmm4
        cmp     ecx,15
        je      .next
        movdqu  [rdi+r9],xmm0
        movdqu  [rdi+r9+16],xmm1
        movdqu  [rdi+r9+32],xmm2
        movdqu  [rdi+r9+48],xmm3
        ; For a changed first group, probe three more groups distributed
        ; across a complete 1 KiB chunk. Only promote if all 12 sampled
        ; pixels differ. A positive probe always copies AND invalidates
        ; the entire remainder. A negative one resumes the exact scan.
        test    r9d,1023
        jnz     .changed
        lea     ecx,[r9+1024]
        cmp     ecx,r10d
        ja      .changed
        movdqu  xmm0,[rdx+r9+336]
        movdqu  xmm1,[rdi+r9+336]
        pcmpeqd xmm0,xmm1
        movdqu  xmm2,[rdx+r9+672]
        movdqu  xmm3,[rdi+r9+672]
        pcmpeqd xmm2,xmm3
        por     xmm0,xmm2
        movdqu  xmm4,[rdx+r9+1008]
        movdqu  xmm5,[rdi+r9+1008]
        pcmpeqd xmm4,xmm5
        por     xmm0,xmm4
        movmskps ecx,xmm0
        test    ecx,ecx
        jnz     .changed
        push    rsi
        push    rdi
        lea     rsi,[rdx+rax]
        add     rdi,rax
        mov     ecx,960/8
        rep     movsq
        pop     rdi
        pop     rsi
        add     eax,960
        mov     ecx,r9d
        shr     ecx,9                    ; two mask bytes per KiB
        mov     word [r11+rcx+16],-1
        jmp     .bounds
.fragment:
        ; Page breaks can split even a single pixel. Resume comparison at
        ; the next 16-pixel boundary without ever loading outside a leaf.
        mov     eax,r9d
        or      eax,63
        inc     eax
        cmp     eax,r10d
        cmova   eax,r10d
        mov     ecx,eax
        sub     ecx,r9d
        push    rsi
        push    rdi
        lea     rsi,[rdx+r9]
        add     rdi,r9
        repe    cmpsb
        jne     .different
        pop     rdi
        pop     rsi
        jmp     .next
.different:
        dec     rsi
        dec     rdi
        inc     ecx
        rep     movsb
        pop     rdi
        pop     rsi
.changed:
        mov     ecx,r9d
        shr     ecx,6
        bts     dword [r11+16],ecx
.bounds:
        cmp     dword [r11],-1
        jne     @f
        mov     [r11],r15d
@@:
        mov     [r11+4],r15d            ; last changed row
.next:
        mov     r9d,eax
        cmp     eax,r10d
        jb      .group
        xor     eax,eax
        cmp     r9d,ebx
        jb      .page
        add     rdi,rsi
        add     r13,r14
        inc     r15d
        cmp     r15d,ebp
        je      .finish
        test    r15d,7
        jnz     .row
        add     r11,64
        jmp     .band
.finish:
        movdqu  xmm0,[rsp+32]
        movdqu  xmm1,[rsp+48]
        movdqu  xmm2,[rsp+64]
        movdqu  xmm3,[rsp+80]
        movdqu  xmm4,[rsp+96]
        movdqu  xmm5,[rsp+112]
        add     rsp,96
        app_leave
        ret

.direct:
        sub     ebp,r15d
        mov     r15,rsi
        sub     r15,rbx
        cld
.copy_row:
        mov     eax,r13d
        and     eax,4095
        mov     r8d,ebx
.copy_page:
        mov     rsi,[r12]
        add     r12,8
        add     rsi,rax
        mov     ecx,4096
        sub     ecx,eax
        cmp     ecx,r8d
        cmova   ecx,r8d
        sub     r8d,ecx
        rep     movsb
        xor     eax,eax
        test    r8d,r8d
        jnz     .copy_page
        add     rdi,r15
        add     r13,r14
        dec     ebp
        jnz     .copy_row
        app_leave
        ret
