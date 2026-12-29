; Diff an opaque client against the already composed canvas. This is
; upstream of the two-frame flip history and of the GOP shadow. An equal
; tile needs no canvas store or new damage, even if the window moved.
; Compare complete dwords, including X. Never read beyond a clipped span.
APP_TILE_W = 16
APP_TILE_H = 8

; RBP client, R10D:R11D origin, R8D:R9D visible size. Enter only for
; packed, unscaled surfaces. Offscreen columns retain the backing stride.
app_client_surface:
        test    r8d,r8d
        jz      .out
        test    r9d,r9d
        jz      .out
        app_enter
        cld
        mov     r14d,r11d
        mov     rsi,[rbp+window_pixels]
        mov     eax,r10d
        shl     eax,2
        sub     rsi,rax
        add     r8d,r10d
        call    app_client_span
        app_leave
.out:
        ret

; Same entry as the packed loop in app_client_span. Compare 64 bytes
; per tile row with SSE2. Stop on the first differing row. Batch adjacent
; changed tiles as one copy and one damage request per horizontal run.
app_client_tiles:
        app_enter
        sub     rsp,64
        movdqu  [rsp+48],xmm0
        movdqu  [rsp+64],xmm1
        movdqu  [rsp+80],xmm2
        mov     r12d,r8d
        mov     r13d,r10d
        mov     r15d,r9d
        mov     ebp,[rbp+window_width]
        shl     ebp,2
        cld
.band:
        mov     eax,APP_TILE_H
        cmp     eax,r15d
        cmova   eax,r15d
        mov     [rsp+32],eax
        mov     dword [rsp+36],-1
        xor     ebx,ebx
.tile:
        lea     r8,[rsi+rbx*4]
        lea     r9,[rdi+rbx*4]
        mov     edx,[rsp+32]
        lea     eax,[rbx+APP_TILE_W]
        cmp     eax,r12d
        ja      .short
.row:
        movdqu  xmm0,[r8]
        movdqu  xmm1,[r9]
        pxor    xmm0,xmm1
        repeat 3
                movdqu  xmm1,[r8+%*16]
                movdqu  xmm2,[r9+%*16]
                pxor    xmm1,xmm2
                por     xmm0,xmm1
        end repeat
        pxor    xmm1,xmm1
        pcmpeqd xmm0,xmm1
        movmskps eax,xmm0
        cmp     eax,15
        jne     .changed
        add     r8,rbp
        mov     ecx,[video_canvas_stride]
        add     r9,rcx
        dec     edx
        jnz     .row
        jmp     .equal
.short:
        mov     ecx,r12d
        sub     ecx,ebx
.tail:
        mov     eax,[r8+rcx*4-4]
        cmp     eax,[r9+rcx*4-4]
        jne     .changed
        dec     ecx
        jnz     .tail
        add     r8,rbp
        mov     ecx,[video_canvas_stride]
        add     r9,rcx
        dec     edx
        jnz     .short
.equal:
        cmp     dword [rsp+36],-1
        je      .next
        call    .run
        mov     dword [rsp+36],-1
        jmp     .next
.changed:
        cmp     dword [rsp+36],-1
        jne     .next
        mov     [rsp+36],ebx
.next:
        add     ebx,APP_TILE_W
        cmp     ebx,r12d
        jb      .tile
        mov     ebx,r12d
        cmp     dword [rsp+36],-1
        je      .advance
        call    .run
.advance:
        mov     eax,[rsp+32]
        add     r14d,eax
        sub     r15d,eax
        jz      .done
        mov     edx,ebp
        imul    edx,eax
        add     rsi,rdx
        imul    eax,[video_canvas_stride]
        add     rdi,rax
        jmp     .band
.done:
        movdqu  xmm0,[rsp+48]
        movdqu  xmm1,[rsp+64]
        movdqu  xmm2,[rsp+80]
        add     rsp,64
        app_leave
        ret

; Copy [run start, EBX). Restore band bases before tail-calling the
; damage collector. Keep old damage intact when multiple paints coalesce.
.run:
        mov     r10d,[rsp+44]
        mov     r9d,[rsp+40]
        mov     r8d,ebx
        sub     r8d,r10d
        mov     edx,r9d
        push    rsi
        push    rdi
        lea     rsi,[rsi+r10*4]
        lea     rdi,[rdi+r10*4]
        lea     ecx,[r8*4]
        mov     eax,ebp
        sub     eax,ecx
        mov     r11d,[video_canvas_stride]
        sub     r11d,ecx
.copy:
        mov     ecx,r8d
        rep     movsd
        add     rsi,rax
        add     rdi,r11
        dec     edx
        jnz     .copy
        pop     rdi
        pop     rsi
        add     r10d,r13d
        mov     r11d,r14d
        jmp     video_damage_rect
