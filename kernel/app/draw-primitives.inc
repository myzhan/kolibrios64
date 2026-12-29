; Native port of the client drawing paths in kernel/trunk/video/vesa20.inc.
; app_h_system entered with R12 pointing at the caller's frame. As for BLIT,
; composition handles occlusion, title bars, cursor and display scaling.
app_draw_primitive:
        mov     rdi,[app_window_running]
        mov     r10d,[rdi+window_width]
        mov     r11d,[rdi+window_height]
        mov     rdi,[rdi+window_pixels]
        mov     esi,[r12+CPU_FRAME_RSI]
        mov     ebx,[r12+CPU_FRAME_RDX]
        mov     r9d,[r12+CPU_FRAME_R10]
        cmp     eax,SYSTEM_DRAW_RECT
        je      .rect
        cmp     eax,SYSTEM_DRAW_LINE
        je      .line
.pixel:
        cmp     esi,r10d
        jae     app_h_blit.ok
        cmp     ebx,r11d
        jae     app_h_blit.ok
        mov     eax,esi
        mov     edx,ebx
        call    .store
        mov     r10d,esi
        mov     r11d,ebx
        mov     r8d,1
        mov     r9d,1
        jmp     app_h_blit.region

; EAX, EDX = checked client coordinates. An inverted pixel reads from the
; window's backing, even if another window currently covers this point.
.store:
        imul    edx,r10d
        add     eax,edx
        test    r9d,DRAW_INVERT
        jnz     .invert
        mov     edx,r9d
        and     edx,0xffffff
        mov     [rdi+rax*4],edx
        ret
.invert:
        xor     dword [rdi+rax*4],0xffffff
        ret

.rect:
        movzx   r12d,si
        movzx   r13d,bx
        shr     esi,16
        shr     ebx,16
        mov     r8d,r10d
        sub     r8d,esi
        jbe     app_h_blit.ok
        cmp     r12d,r8d
        cmova   r12d,r8d
        sub     r11d,ebx
        jbe     app_h_blit.ok
        cmp     r13d,r11d
        cmova   r13d,r11d
        test    r12d,r12d
        jz      app_h_blit.ok
        test    r13d,r13d
        jz      app_h_blit.ok
        mov     r14d,ebx
        mov     r15d,r13d
        imul    ebx,r10d
        add     ebx,esi
        lea     rdi,[rdi+rbx*4]
        sub     r10d,r12d
        mov     eax,r9d
        and     eax,0xffffff
        cld
.row:
        mov     ecx,r12d
        rep stosd
        lea     rdi,[rdi+r10*4]
        ; draw_bar_end_32 saturates only the low byte at zero.
        test    r9d,DRAW_GRADIENT
        jz      .next_row
        test    al,al
        jz      .next_row
        dec     al
.next_row:
        dec     r13d
        jnz     .row
        mov     r10d,esi
        mov     r11d,r14d
        mov     r8d,r12d
        mov     r9d,r15d
        jmp     app_h_blit.region

; __sys_draw_line advances along the longer axis, from low to high.
; Transform steep lines once, so every octant shares the 16.16 stepper.
.line:
        movzx   r12d,si
        movzx   r13d,bx
        shr     esi,16
        shr     ebx,16
        mov     eax,r12d
        sub     eax,esi
        jns     .dx
        neg     eax
.dx:
        mov     edx,r13d
        sub     edx,ebx
        jns     .dy
        neg     edx
.dy:
        mov     r8d,r10d                ; major-axis limit
        xor     ebp,ebp
        cmp     edx,eax
        jbe     .order
        inc     ebp
        mov     r8d,r11d
        xchg    esi,ebx
        xchg    r12d,r13d
.order:
        cmp     esi,r12d
        je      .pixel                  ; both deltas zero
        jb      .forward
        xchg    esi,r12d
        xchg    ebx,r13d
.forward:
        cmp     esi,r8d
        jae     app_h_blit.ok
        mov     r14d,r12d
        sub     r14d,esi
        mov     eax,r13d
        sub     eax,ebx
        mov     r15d,0
        jz      .axis                   ; horizontal or vertical
        ; Preserve the original signed division and unsigned remainder
        ; correction. Use a wide accumulator at the 16-bit coordinate edge.
        cdq
        shl     eax,16
        idiv    r14d
        shl     edx,1
        cmp     r14d,edx
        jb      .step
        inc     eax
.step:
        movsxd  r15,eax
.axis:
        ; Keep the original stepper continuous across up to eight damage
        ; regions. Accumulate actual clipped extents, including the forced
        ; endpoint, instead of scanning the entire box around a diagonal.
        sub     rsp,64
        mov     [rsp+56],r9d            ; color
        mov     [rsp+60],r10d           ; backing stride
        test    ebp,ebp
        cmovnz  r11d,r10d
        mov     [rsp+40],r11d           ; minor-axis limit
        lea     eax,[r12+1]
        cmp     r8d,eax
        cmova   r8d,eax
        mov     [rsp+44],r8d            ; exclusive major-axis end
        mov     eax,r8d
        sub     eax,esi
        test    r15,r15
        jz      .length
        add     eax,APP_DAMAGE_LIMIT-1
        xor     edx,edx
        mov     ecx,APP_DAMAGE_LIMIT
        div     ecx
        mov     ecx,32                  ; bound overhead for short lines
        cmp     eax,ecx
        cmovb   eax,ecx
.length:
        mov     [rsp+48],eax
        shl     rbx,16
.group:
        mov     r9d,[rsp+56]
        mov     r10d,[rsp+60]
        mov     r11d,[rsp+40]
        mov     r8d,[rsp+48]
        add     r8d,esi
        cmp     r8d,[rsp+44]
        cmova   r8d,[rsp+44]
        mov     dword [rsp+32],-1       ; first major coordinate
        mov     r14d,-1                 ; minimum minor coordinate
        xor     ecx,ecx                 ; maximum minor coordinate
.draw:
        lea     rdx,[rbx+0x8000]
        shr     rdx,16
        cmp     esi,r12d
        cmove   edx,r13d
        cmp     edx,r11d
        jae     .next
        cmp     dword [rsp+32],-1
        jne     .extend
        mov     [rsp+32],esi
.extend:
        mov     [rsp+36],esi
        cmp     r14d,edx
        cmova   r14d,edx
        cmp     ecx,edx
        cmovb   ecx,edx
        mov     eax,esi
        test    ebp,ebp
        jz      .plot
        xchg    eax,edx
.plot:
        call    .store
.next:
        inc     esi
        add     rbx,r15
        cmp     esi,r8d
        jb      .draw
        mov     r10d,[rsp+32]
        cmp     r10d,-1
        je      .advance
        mov     r11d,r14d
        mov     r8d,[rsp+36]
        lea     r9d,[rcx+1]
        inc     r8d
        sub     r8d,r10d
        sub     r9d,r11d
        test    ebp,ebp
        jz      .publish
        xchg    r10d,r11d
        xchg    r8d,r9d
.publish:
        call    app_window_present
.advance:
        cmp     esi,[rsp+44]
        jb      .group
        add     rsp,64
        jmp     app_h_blit.published
