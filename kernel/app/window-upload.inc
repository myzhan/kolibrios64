; The BSP services BLIT and BLITTER without yielding. The active process
; is quiescent throughout, so the validated kernel aliases remain valid
; until the last copy. Never keep a projection across a syscall boundary.
; R13 = first user pixel, R14 = signed byte stride, EBX:EBP = clipped
; dimensions, RDI = first destination, ESI = backing stride in bytes.
assert DISPLAY_MAX_WIDTH <= 4096
assert MM_PAGE_SIZE = 4096
app_window_upload:
        cmp     ebx,DISPLAY_MAX_WIDTH
        ja      app_h_blit.einval
        cmp     ebp,DISPLAY_MAX_HEIGHT
        ja      app_h_blit.einval
        mov     r12,r13
        mov     r15d,ebp
        shl     ebx,2
        lea     r9,[app_upload_pages]
        mov     qword [app_upload_last],-1
.check:
        mov     rcx,r12
        mov     edx,ebx
        call    app_check_range.collect
        test    eax,eax
        jnz     app_h_blit.out
        add     r12,r14
        dec     r15d
        jnz     .check

        ; A full repaint is already pending during surface creation.
        ; Do not read the old backing in that case.
        mov     rax,[app_window_running]
        cmp     byte [rax+window_dirty],1
        je      .direct
        sub     rsp,144
        movdqu  [rsp+80],xmm0
        movdqu  [rsp+96],xmm1
        movdqu  [rsp+112],xmm2
        movdqu  [rsp+128],xmm3
        movdqu  [rsp+144],xmm4
        movdqu  [rsp+160],xmm5
        mov     rcx,[rax+window_pixels]
        mov     rax,rdi
        sub     rax,rcx
        xor     edx,edx
        div     esi
        shr     edx,2
        mov     [rsp+32],edx            ; destination X
        mov     [rsp+36],eax            ; destination Y
        lea     r12,[app_upload_pages]
        xor     r15d,r15d
        cld
.band:
        pxor    xmm0,xmm0
        movdqu  [rsp+48],xmm0
        movdqu  [rsp+64],xmm0
        mov     dword [rsp+40],-1       ; first changed row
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
        jmp     .changed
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
        bts     dword [rsp+48],ecx
        cmp     dword [rsp+40],-1
        jne     @f
        mov     [rsp+40],r15d
@@:
        mov     [rsp+44],r15d            ; last changed row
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
        je      .flush
        test    r15d,7
        jnz     .row
.flush:
        cmp     dword [rsp+40],-1
        je      .advance
        mov     rcx,rsp
        call    .publish
.advance:
        cmp     r15d,ebp
        jb      .band
        movdqu  xmm0,[rsp+80]
        movdqu  xmm1,[rsp+96]
        movdqu  xmm2,[rsp+112]
        movdqu  xmm3,[rsp+128]
        movdqu  xmm4,[rsp+144]
        movdqu  xmm5,[rsp+160]
        add     rsp,144
        jmp     app_h_blit.published

; Merge contiguous groups in each eight-row band. Bound fragmentation by
; joining everything after the seventh gap, then let the existing sparse
; damage tracker combine adjacent bands and earlier calls.
.publish:
        app_enter
        mov     rbp,rcx
        mov     r13d,ebx
        shr     r13d,2
        add     ebx,63
        shr     ebx,6
        xor     esi,esi
        mov     edi,APP_DAMAGE_LIMIT
.scan:
        bt      dword [rbp+48],esi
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
        bt      dword [rbp+48],esi
        jc      .extend
.emit:
        imul    r8d,esi,16
        cmp     r8d,r13d
        cmova   r8d,r13d
        sub     r8d,r10d
        add     r10d,[rbp+32]
        mov     r11d,[rbp+40]
        mov     r9d,[rbp+44]
        sub     r9d,r11d
        inc     r9d
        add     r11d,[rbp+36]
        call    app_window_present
        cmp     esi,ebx
        jb      .scan
.done:
        app_leave
        ret

.direct:
        lea     r12,[app_upload_pages]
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
        jmp     app_h_blit.done
