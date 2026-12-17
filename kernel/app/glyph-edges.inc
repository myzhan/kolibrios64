; Native port of kernel/trunk/gui/font.inc drawChar. Work one output
; scanline at a time: never store beyond the clipped row, even when a tall
; diagonal reaches into another source row. Font rows are LSB first.

; RCX points at the current source row. For each empty pixel, the original
; left/right checks require one ink neighbour, and a diagonal connection
; above or below which is not a three-pixel horizontal stroke. Suppress
; edges alongside continuous vertical strokes.
app_text_smooth_row:
        push    r8
        push    r9
        movzx   r8d,word [rcx-1]
        movzx   r9d,word [rcx+1]
        movzx   ecx,word [rcx]
        mov     r13d,r8d
        and     r13d,r9d                ; occupied both above and below
        xor     r14d,r14d
iterate row, r8d,r9d
        mov     eax,row
        mov     edx,row
        shl     eax,1
        shr     edx,1
        and     eax,edx
        not     eax
        and     eax,row
        or      r14d,eax
end iterate
        not     r13d
        and     r13d,ecx
iterate <towards,away,mask>, shr,shl,tx_sm_left, shl,shr,tx_sm_right
        mov     eax,r13d
        towards eax,1
        mov     edx,ecx
        away    edx,1
        not     edx
        and     eax,edx
        and     eax,r14d
        mov     [rbp+mask],eax
end iterate
        pop     r9
        pop     r8
        ret

; EAX background, R11D ink. antiAliasing weights the ink by 1/4;
; subpixelLeft and subpixelRight use mirrored 11/16,5/16,2/16 weights.
; Round only after combining channels and retain the buffer's high byte.
app_text_blend:
        push    rcx
        push    r8
        mov     r14d,0x040404
        cmp     byte [desktop_font_smoothing],1
        je      .channels
        mov     r14d,0x0b0502
        bt      [rbp+tx_sm_left],edx
        jnc     .channels
        mov     r14d,0x02050b
.channels:
        mov     r8d,r11d
repeat 3
        movzx   ecx,r8b
        movzx   r13d,al
        sub     ecx,r13d
        movzx   r13d,r14b
        imul    ecx,r13d
        sar     ecx,4
        add     al,cl
        ror     eax,8
        shr     r8d,8
        shr     r14d,8
end repeat
        ror     eax,8
        mov     r13d,1                  ; unscaled repetition count
        pop     r8
        pop     rcx
        ret

; Expand each source bit into EBX horizontal pixels. Each byte of RCX
; represents one subcolumn across all eight source bits. The initial
; square covers every subcolumn; diagonal triangles add edge pixels.
app_text_scaled_row:
        push    rsi
        push    rdi
        push    r8
        push    r9
        push    r10
        push    r11
        push    r12
        mov     rsi,rcx
        movzx   eax,byte [rsi]
        mov     r11,0x0101010101010101
        imul    r11,rax
        ; For each edge, measure distance from its end of this source row.
        mov     rdi,-1
        mov     edx,[rbp+tx_sub_y]
        call    .edge
        mov     edi,1
        mov     edx,ebx
        dec     edx
        sub     edx,[rbp+tx_sub_y]
        call    .edge
        ; A high triangle extends for two rows per step. Its tail can
        ; cross the glyph row boundary by up to multiplier-2 pixels.
        cmp     ebx,2
        jbe     .done
        test    r12d,r12d
        jz      .below
        dec     rsi
        mov     rdi,-1
        mov     edx,[rbp+tx_sub_y]
        add     edx,ebx
        call    .edge
        inc     rsi
.below:
        mov     eax,9
        cmp     r9d,6
        je      .height
        mov     eax,16
.height:
        dec     eax
        cmp     r12d,eax
        jae     .done
        inc     rsi
        mov     edi,1
        lea     edx,[rbx*2-1]
        sub     edx,[rbp+tx_sub_y]
        call    .edge
.done:
        mov     rcx,r11
        pop     r12
        pop     r11
        pop     r10
        pop     r9
        pop     r8
        pop     rdi
        pop     rsi
        ret

; RSI source row, RDI direction (+1 down or -1 up), EDX distance.
; A triangle needs a blank cell adjoining an ink pixel horizontally
; and a filled cell on the row in the chosen direction. Test both sides
; in parallel across the row, matching checkLeftDown..checkRightUp.
.edge:
        push    r9
        push    r12
        lea     r12,[.columns]
        lea     rax,[rsi+rdi]
        movzx   r8d,word [rax]          ; adjacent row
        mov     rax,rsi
        sub     rax,rdi
        movzx   r9d,word [rax]          ; opposite row
        sub     rax,rdi
        movzx   r10d,word [rax]         ; two rows opposite
iterate <side,other>, shl,shr, shr,shl
        movzx   eax,word [rsi]
        mov     r13d,eax
        side    r13d,1
        not     eax
        and     r13d,eax
        and     r13d,r8d
        ; Suppress corners of solid blocks.
        mov     eax,r8d
        other   eax,1
        mov     ecx,r9d
        side    ecx,1
        or      eax,ecx
        mov     ecx,r8d
        side    ecx,1
        and     eax,ecx
        not     eax
        and     r13d,eax
        ; High triangles follow a two-row stroke at the ink neighbour,
        ; with open space around the far end of the stroke.
        mov     eax,r10d
        other   eax,1
        mov     ecx,r10d
        side    ecx,1
        or      eax,ecx
        or      eax,r9d
        mov     ecx,r8d
        side    ecx,1
        or      eax,ecx
        not     eax
        mov     r14d,r9d
        side    r14d,1
        and     r14d,eax
        and     r14d,r13d
        and     r13d,255
        and     r14d,255
        ; All qualifying cells contribute the low triangle. A high
        ; triangle additionally fills two consecutive rows per step.
iterate <mask,shift>, r13,0, r14,1
        mov     eax,edx
        shr     eax,shift
        inc     eax
        cmp     eax,ebx
        jae     @f
        mov     ecx,ebx
        sub     ecx,eax
        imul    mask,[r12+rcx*8]
        match =shr,side
                lea     ecx,[rax*8]
                shl     mask,cl
        end match
        or      r11,mask
@@:
end iterate
end iterate
        pop     r12
        pop     r9
        ret
.columns dq 0,1,0x101,0x10101,0x1010101,0x101010101,0x10101010101,0x1010101010101
