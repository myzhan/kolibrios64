; Port of kernel/trunk/video/blitter.inc blit_32, copy ROP. A private
; snapshot makes all checks and the subsequent copy use the same values.
app_blitter:
        mov     rax,[r12+CPU_FRAME_RSI]
        test    rax,not BLIT_CLIENT_RELATIVE
        jnz     .unsupported
        mov     rcx,[r12+CPU_FRAME_RDX]
        mov     edx,BLIT_RECORD_BYTES
        xor     r8d,r8d
        call    app_check_range
        test    eax,eax
        jnz     app_h_blit.out
        lea     rbx,[app_bounce]
        mov     rcx,[r12+CPU_FRAME_RDX]
        mov     rdx,rbx
        mov     r8d,BLIT_RECORD_BYTES
        call    app_copy_from_user
        test    eax,eax
        jnz     app_h_blit.out
        cmp     dword [rbx+BLIT_RESERVED],0
        jne     app_h_blit.einval
        movsxd  r14,dword [rbx+BLIT_STRIDE]
        mov     rax,r14
        test    rax,rax
        jns     .pitch
        neg     rax
.pitch:
        mov     r9d,[rbx+BLIT_SRC_WIDTH]
        lea     rdx,[r9*4]
        cmp     rax,rdx
        jb      app_h_blit.einval

        mov     rsi,[app_window_running]
        mov     r10d,[rsi+window_width]
        movsxd  rcx,dword [rbx+BLIT_SRC_X]
        movsxd  rdx,dword [rbx+BLIT_DST_X]
        mov     r8d,[rbx+BLIT_WIDTH]
        call    .clip
        jle     app_h_blit.ok
        mov     edi,edx                 ; client x
        mov     ebp,r8d                 ; visible width
        lea     r13,[rcx*4]             ; first visible column, bytes

        movsxd  rcx,dword [rbx+BLIT_SRC_Y]
        movsxd  rdx,dword [rbx+BLIT_DST_Y]
        test    dword [r12+CPU_FRAME_RSI],BLIT_CLIENT_RELATIVE
        jnz     .client
        sub     rdx,APP_WINDOW_TITLE_H
.client:
        mov     r8d,[rbx+BLIT_HEIGHT]
        mov     r9d,[rbx+BLIT_SRC_HEIGHT]
        mov     r10d,[rsi+window_height]
        call    .clip
        jle     app_h_blit.ok
        mov     r15d,r8d                ; visible rows
        mov     rax,[rsi+window_pixels]
        mov     esi,[rsi+window_width]
        imul    edx,esi
        add     edi,edx
        lea     rdi,[rax+rdi*4]
        shl     esi,2

        ; A signed dword stride times an unsigned row index fits in
        ; signed 64 bits. Pitch >= row size keeps the last column in range.
        imul    rcx,r14
        add     r13,rcx
        mov     rax,[rbx+BLIT_PIXELS]
        test    rax,rax
        js      .fault
        add     r13,rax
        jo      .fault
        mov     r12,r13
        mov     ebx,ebp
        mov     ebp,r15d
.check:
        mov     rcx,r12
        lea     rdx,[rbx*4]
        xor     r8d,r8d
        call    app_check_range
        test    eax,eax
        jnz     app_h_blit.out
        add     r12,r14
        dec     r15d
        jnz     .check
        jmp     app_h_blit.region_start
.unsupported:
        mov     eax,APP_ENOTSUP
        jmp     app_h_blit.out
.fault:
        mov     eax,APP_EFAULT
        jmp     app_h_blit.out

; One axis of blit_clip. Advance both starts by max(0,-src,-dst),
; then intersect the remaining length with both available extents.
; RCX / RDX = signed source / destination, R8 = count, R9 / R10 = limits.
; Extend before arithmetic to handle INT_MIN offsets and unsigned sizes.
.clip:
        xor     eax,eax
        cmp     rcx,rax
        cmovl   rax,rcx
        cmp     rdx,rax
        cmovl   rax,rdx
        sub     rcx,rax
        sub     rdx,rax
        add     r8,rax
        sub     r9,rcx
        sub     r10,rdx
        cmp     r8,r9
        cmovg   r8,r9
        cmp     r8,r10
        cmovg   r8,r10
        test    r8,r8
        ret
