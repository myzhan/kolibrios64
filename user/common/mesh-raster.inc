; Rasterize three screen vertices (x, y, inverse depth, light intensity).
; R8,R9,R10 hold CCW vertices before the screen Y flip. Edge equations
; advance one pixel at a time together with depth and Gouraud intensity.
macro bounds component, limit, low, high
        mov     eax, [r8+component]
        mov     edx, eax
        mov     ecx, [r9+component]
        cmp     eax, ecx
        cmovg   eax, ecx
        cmp     edx, ecx
        cmovl   edx, ecx
        mov     ecx, [r10+component]
        cmp     eax, ecx
        cmovg   eax, ecx
        cmp     edx, ecx
        cmovl   edx, ecx
        xor     ecx, ecx
        test    eax, eax
        cmovs   eax, ecx
if defined MESH_BANDS
        mov     ecx, [limit]
        dec     ecx
else
        mov     ecx, limit-1
end if
        cmp     edx, ecx
        cmovg   edx, ecx
        cmp     eax, edx
        jg      .done
        mov     [low], eax
        mov     [high], edx
end macro

macro edge slot, a, b, attr
        mov     ecx, [a+4]
        sub     ecx, [b+4]
        mov     edx, [b]
        sub     edx, [a]
        mov     [edge_dx+slot*4], ecx
        mov     [edge_dy+slot*4], edx
        mov     eax, [span_x]
        sub     eax, [a]
        imul    eax, ecx
        mov     ebx, [span_y]
        sub     ebx, [a+4]
        imul    ebx, edx
        add     eax, ebx
        mov     [edge_row+slot*4], eax
        movq    xmm0, qword [attr+8]
        cvtsi2ss xmm1, eax
        shufps  xmm1, xmm1, 0
        mulps   xmm1, xmm0
        addps   xmm3, xmm1
        cvtsi2ss xmm1, ecx
        shufps  xmm1, xmm1, 0
        mulps   xmm1, xmm0
        addps   xmm4, xmm1
        cvtsi2ss xmm1, edx
        shufps  xmm1, xmm1, 0
        mulps   xmm1, xmm0
        addps   xmm5, xmm1
end macro

triangle:
        mov     eax, [r10]
        sub     eax, [r8]
        mov     edx, [r9+4]
        sub     edx, [r8+4]
        imul    eax, edx
        mov     ecx, [r9]
        sub     ecx, [r8]
        mov     edx, [r10+4]
        sub     edx, [r8+4]
        imul    ecx, edx
        sub     eax, ecx
        jle     .done
        cvtsi2ss xmm6, eax
        shufps  xmm6, xmm6, 0
        xchg    r9, r10
if defined MESH_BANDS
        bounds  0, render_width, span_x, x_end
        bounds  4, band_rows, span_y, y_end
else
        bounds  0, VIEW_W, span_x, x_end
        bounds  4, VIEW_H, span_y, y_end
end if
        xorps   xmm3, xmm3
        xorps   xmm4, xmm4
        xorps   xmm5, xmm5
        edge    0, r9, r10, r8
        edge    1, r10, r8, r9
        edge    2, r8, r9, r10
        divps   xmm3, xmm6
        divps   xmm4, xmm6
        divps   xmm5, xmm6
        mov     r14, [color_table]
        mov     r15d, [span_y]
.scanline:
if defined MESH_BANDS
        mov     edi, r15d
        imul    edi, [render_width]
else
        imul    edi, r15d, VIEW_W
end if
        add     edi, [span_x]
        lea     rsi, [depth_buffer]
        lea     rsi, [rsi+rdi*4]
if defined MESH_BANDS
        lea     rax, [frame]
else
        imul    edi, r15d, CLIENT_W
        add     edi, [span_x]
        lea     rax, [frame + VIEW_Y*STRIDE + VIEW_X*4]
end if
        lea     rdi, [rax+rdi*4]
        mov     r8d, [edge_row]
        mov     r9d, [edge_row+4]
        mov     r10d, [edge_row+8]
        mov     ecx, [x_end]
        sub     ecx, [span_x]
        inc     ecx
        movaps  xmm0, xmm3
.pixel:
        mov     eax, r8d
        or      eax, r9d
        or      eax, r10d
        js      .skip
        comiss  xmm0, [rsi]
        jbe     .skip
        movss   [rsi], xmm0
        movaps  xmm1, xmm0
        shufps  xmm1, xmm1, 0x55
        cvtss2si eax, xmm1
        mov     eax, [r14+rax*4]
        mov     [rdi], eax
.skip:
        addps   xmm0, xmm4
        add     r8d, [edge_dx]
        add     r9d, [edge_dx+4]
        add     r10d, [edge_dx+8]
        add     rsi, 4
        add     rdi, 4
        dec     ecx
        jnz     .pixel
        addps   xmm3, xmm5
        mov     eax, [edge_dy]
        add     [edge_row], eax
        mov     eax, [edge_dy+4]
        add     [edge_row+4], eax
        mov     eax, [edge_dy+8]
        add     [edge_row+8], eax
        inc     r15d
        cmp     r15d, [y_end]
        jle     .scanline
.done:
        ret
