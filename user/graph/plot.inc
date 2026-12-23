sample_plot:
        mov     dword [point_idx], 0
        xor     r12d, r12d
        lea     r13, [samples]
if defined TCC_GRAPH
        imul    eax, [series_count], (PLOT_R-PLOT_L+1)*4
        add     r13, rax
end if
.sample:
if defined TCC_GRAPH
        cmp     r12d, PLOT_R-PLOT_L
        je      .gap
end if
        cvtsi2sd xmm0, r12d
        divsd   xmm0, [pixels_x]
        mulsd   xmm0, [xrange]
        addsd   xmm0, [xmin]
        movsd   [sample_x], xmm0
        cmp     dword [plot_kind], 2
        jne     .points
        call    evaluate
        jc      .gap
        jmp     .limit
.points:
if defined TCC_GRAPH
        ; tcc_current only interpolates strictly between the two endpoints.
        lea     rdi, [points]
        ucomisd xmm0, [rdi]
        jbe     .gap
        mov     eax, [num_points]
        shl     eax, 4
        ucomisd xmm0, [rdi+rax-16]
        jae     .gap
end if
        call    interpolate
.limit:
        ucomisd xmm0, [ymin]
        jbe     .gap
        ucomisd xmm0, [ymax]
        jae     .gap
        call    y_pixel
        jmp     .save
.gap:
        mov     eax, -1
.save:
        mov     [r13+r12*4], eax
        inc     r12d
        cmp     r12d, PLOT_R-PLOT_L+1
        jb      .sample
        ret

interpolate:
        mov     ecx, [point_idx]
        mov     eax, ecx
        shl     eax, 4
        lea     rdi, [points]
        add     rdi, rax
        ucomisd xmm0, [rdi]
        jb      .edge
.next:
        lea     eax, [rcx+1]
        cmp     eax, [num_points]
        jae     .edge
        ucomisd xmm0, [rdi+16]
        jb      .between
        add     rdi, 16
        inc     ecx
        mov     [point_idx], ecx
        jmp     .next
.edge:
        movsd   xmm0, [rdi+8]
        ret
.between:
        subsd   xmm0, [rdi]
        movsd   xmm1, [rdi+16]
        subsd   xmm1, [rdi]
        divsd   xmm0, xmm1
        movsd   xmm1, [rdi+24]
        subsd   xmm1, [rdi+8]
        mulsd   xmm0, xmm1
        addsd   xmm0, [rdi+8]
        ret

x_pixel:
        maxsd   xmm0, [xmin]
        minsd   xmm0, [xmax]
        subsd   xmm0, [xmin]
        mulsd   xmm0, [xs]
        cvtsd2si eax, xmm0
        add     eax, PLOT_L
        ret
y_pixel:
        maxsd   xmm0, [ymin]
        minsd   xmm0, [ymax]
        movsd   xmm1, [ymax]
        subsd   xmm1, xmm0
        mulsd   xmm1, [ys]
        cvtsd2si eax, xmm1
        add     eax, PLOT_T
        ret

paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        cmp     dword [plot_kind], 0
        je      .note
        call    axes
if defined TCC_GRAPH
        lea     r13, [samples]
.series:
        mov     dword [have_last], 0
else
        mov     dword [have_last], 0
        lea     r13, [samples]
end if
        xor     r12d, r12d
.column:
        mov     edx, [r13+r12*4]
        test    edx, edx
        js      .gap
        lea     eax, [r12+PLOT_L]
        cmp     dword [have_last], 0
        je      .save
        push    rax
        push    rdx
        mov     edi, [last_x]
        mov     esi, [last_y]
        call    red_segment
        pop     rdx
        pop     rax
.save:
        mov     [last_x], eax
        mov     [last_y], edx
        mov     dword [have_last], 1
        jmp     .next
.gap:
        mov     dword [have_last], 0
.next:
        inc     r12d
        cmp     r12d, PLOT_R-PLOT_L+1
        jb      .column
if defined TCC_GRAPH
        add     r13, (PLOT_R-PLOT_L+1)*4
        cmp     r13, [series_end]
        jb      .series
end if
        jmp     .input
.note:
        mov     rcx, [note]
        mov     edi, 70
        mov     esi, CLIENT_H/2-25
        xor     edx, edx
        call    draw_text
.input:
        canvas_text 15,EDIT_Y+4,0,filename_label
        canvas_box 92,EDIT_Y,EDIT_WIDTH,21,0x808080
        canvas_box 93,EDIT_Y+1,EDIT_WIDTH-2,19,0xffffff
        mov     eax, [path_cursor]
        mov     edx, [path_left]
        cmp     edx, eax
        cmova   edx, eax
        mov     ecx, eax
        sub     ecx, edx
        cmp     ecx, PATH_COLUMNS
        jbe     .visible
        lea     edx, [rax-PATH_COLUMNS]
.visible:
        mov     [path_left], edx
        lea     rsi, [path]
        add     rsi, rdx
        lea     rdi, [path_view]
        mov     ecx, PATH_COLUMNS
        call    copy_bounded_text
        canvas_text 96,EDIT_Y+3,0,path_view
        mov     edi, [path_cursor]
        sub     edi, [path_left]
        lea     edi, [rdi*8+96]
        mov     esi, EDIT_Y+3
        mov     edx, 1
        mov     r8d, 15
        xor     ecx, ecx
        call    fill_box
        canvas_box CLIENT_W-70,EDIT_Y,50,21,0xc0c0c0
        canvas_text CLIENT_W-60,EDIT_Y+4,0,edit_label
        jmp     present_canvas

; Successive sample columns differ by one pixel, so every plotted segment
; lies inside the established plot rectangle.
red_segment:
        mov     r8d, eax
        mov     r9d, edx
        sub     eax, edi
        sub     edx, esi
        mov     r10d, 1
        jns     .dy
        neg     edx
        neg     r10d
.dy:
        neg     edx
        lea     ecx, [rax+rdx]
.pixel:
        imul    ebx, esi, CLIENT_W
        add     ebx, edi
        lea     r11, [frame]
        mov     dword [r11+rbx*4], 0xff0000
        cmp     edi, r8d
        jne     .step
        cmp     esi, r9d
        je      .done
.step:
        lea     ebx, [rcx+rcx]
        cmp     ebx, edx
        jl      .y
        add     ecx, edx
        inc     edi
.y:
        cmp     ebx, eax
        jg      .pixel
        add     ecx, eax
        add     esi, r10d
        jmp     .pixel
.done:
        ret

axes:
        canvas_box PLOT_L,PLOT_T,PLOT_R-PLOT_L+1,1,0
        canvas_box PLOT_L,PLOT_B,PLOT_R-PLOT_L+1,1,0
        canvas_box PLOT_L,PLOT_T,1,PLOT_B-PLOT_T+1,0
        canvas_box PLOT_R,PLOT_T,1,PLOT_B-PLOT_T+1,0
        xorpd   xmm0, xmm0
        call    x_pixel
        mov     [axis_x], eax
        mov     edi, eax
        mov     esi, PLOT_T
        mov     edx, 1
        mov     r8d, PLOT_B-PLOT_T+1
        xor     ecx, ecx
        call    fill_box
        xorpd   xmm0, xmm0
        call    y_pixel
        mov     [axis_y], eax
        mov     esi, eax
        mov     edi, PLOT_L
        mov     edx, PLOT_R-PLOT_L+1
        mov     r8d, 1
        xor     ecx, ecx
        call    fill_box
        xor     r12d, r12d
.axis:
        lea     rsi, [bounds]
        mov     eax, r12d
        shl     eax, 4
        add     rsi, rax
        movsd   xmm0, [rsi+8]
        subsd   xmm0, [rsi]
        movsd   xmm1, [one]
        ucomisd xmm0, xmm1
        jb      .small
.large:
        movapd  xmm2, xmm1
        mulsd   xmm2, [ten]
        ucomisd xmm2, xmm0
        ja      .choose
        movapd  xmm1, xmm2
        jmp     .large
.small:
        mulsd   xmm1, [tenth]
        ucomisd xmm1, xmm0
        ja      .small
.choose:
        movapd  xmm2, xmm1
        addsd   xmm2, xmm2
        ucomisd xmm2, xmm0
        ja      .scale
        movapd  xmm1, xmm2
        addsd   xmm2, xmm2
        ucomisd xmm2, xmm0
        ja      .scale
        movapd  xmm1, xmm2
.scale:
        divsd   xmm1, [twenty]
        movsd   [major_delta], xmm1
        mov     r13d, 2                 ; small, then major
.series:
        movsd   xmm1, [major_delta]
        cmp     r13d, 1
        je      .spacing
        divsd   xmm1, [five]
.spacing:
        movsd   [tick_delta], xmm1
        lea     rdi, [xs]
        mulsd   xmm1, [rdi+r12*8]
        ucomisd xmm1, [three]
        jbe     .end_series
        lea     rsi, [bounds]
        mov     eax, r12d
        shl     eax, 4
        add     rsi, rax
        fld     qword [rsi]
        fdiv    qword [tick_delta]
        frndint
        fmul    qword [tick_delta]
        fstp    qword [tick_val]
        movsd   xmm0, [rsi+8]
        movsd   [tick_end], xmm0
        mov     ebp, 256
.tick:
        movsd   xmm0, [tick_val]
        ucomisd xmm0, [tick_end]
        ja      .end_series
        test    r12d, r12d
        jnz     .tick_y
        call    x_pixel
        mov     r14d, eax
        mov     edi, eax
        mov     esi, [axis_y]
        mov     edx, 1
        mov     r8d, 5
        cmp     r13d, 1
        jne     .h
        mov     r8d, 9
.h:
        mov     ecx, r8d
        shr     ecx, 1
        sub     esi, ecx
        jmp     .mark
.tick_y:
        call    y_pixel
        mov     r14d, eax
        mov     esi, eax
        mov     edi, [axis_x]
        mov     edx, 5
        cmp     r13d, 1
        jne     .v
        mov     edx, 9
.v:
        mov     ecx, edx
        shr     ecx, 1
        sub     edi, ecx
        mov     r8d, 1
.mark:
        xor     ecx, ecx
        call    fill_box
        cmp     r13d, 1
        jne     .advance
        movsd   xmm0, [tick_val]
        lea     rdi, [label_buf]
        call    fixed_text
        imul    eax, 6
        test    r12d, r12d
        jnz     .label_y
        cvtsi2sd xmm0, eax
        movsd   xmm1, [major_delta]
        mulsd   xmm1, [xs]
        ucomisd xmm1, xmm0
        jbe     .advance
        mov     edi, r14d
        mov     edx, eax
        shr     edx, 1
        sub     edi, edx
        mov     esi, [axis_y]
        sub     esi, 13
        jmp     .label
.label_y:
        mov     edi, [axis_x]
        sub     edi, eax
        sub     edi, 6
        mov     esi, r14d
        sub     esi, 4
.label:
        call    axis_label
.advance:
        movsd   xmm0, [tick_val]
        movapd  xmm1, xmm0
        addsd   xmm0, [tick_delta]
        ucomisd xmm0, xmm1
        jbe     .end_series
        movsd   [tick_val], xmm0
        dec     ebp
        jnz     .tick
.end_series:
        dec     r13d
        jnz     .series
        inc     r12d
        cmp     r12d, 2
        jb      .axis
        ; Print the four numeric bounds, also when both axes lie offscreen.
        xor     r12d, r12d
.corner:
        lea     rdi, [label_buf]
        mov     al, '('
        stosb
        lea     rsi, [bounds]
        mov     ebx, r12d
        and     ebx, 1
        movsd   xmm0, [rsi+rbx*8]
        call    fixed_text
        mov     al, ','
        stosb
        lea     rsi, [bounds+16]
        mov     ebx, r12d
        shr     ebx, 1
        movsd   xmm0, [rsi+rbx*8]
        call    fixed_text
        mov     ax, ')'
        stosw
        lea     rsi, [label_buf]
        sub     rdi, rsi
        dec     edi
        imul    eax, edi, 6
        mov     edi, PLOT_L
        test    r12b, 1
        jz      .left
        mov     edi, PLOT_R
        sub     edi, eax
.left:
        mov     esi, PLOT_B+8
        test    r12b, 2
        jz      .print
        mov     esi, PLOT_T-9
.print:
        call    axis_label
        inc     r12d
        cmp     r12d, 4
        jb      .corner
        ret

; EDI/ESI start, EAX pixel width. Skip labels that would run off the canvas.
axis_label:
        test    edi, edi
        js      .done
        add     eax, edi
        cmp     eax, CLIENT_W
        ja      .done
        cmp     esi, CLIENT_H-9
        ja      .done
        imul    esi, STRIDE
        lea     r8, [frame]
        add     r8, rsi
        lea     r8, [r8+rdi*4]
        lea     rsi, [label_buf]
        xor     ebx, ebx
        call    draw_text6
.done:
        ret

; Format XMM0 with two decimal places, using an exponent for distant scales.
; Returns character count in EAX and RDI on the trailing NUL.
fixed_text:
        push    rdi
        movq    rax, xmm0
        btr     rax, 63
        jnc     .absolute
        mov     byte [rdi], '-'
        inc     rdi
.absolute:
        movq    xmm0, rax
        xor     ebx, ebx
        ucomisd xmm0, [max_label]
        jb      .tiny
.reduce:
        divsd   xmm0, [ten]
        inc     ebx
        ucomisd xmm0, [ten]
        jae     .reduce
        jmp     .fixed
.tiny:
        test    rax, rax
        jz      .fixed
        ucomisd xmm0, [label_min]
        jae     .fixed
.expand:
        mulsd   xmm0, [ten]
        dec     ebx
        ucomisd xmm0, [one]
        jb      .expand
.fixed:
        mulsd   xmm0, [hundred]
        cvtsd2si rax, xmm0
        xor     edx, edx
        mov     ecx, 100
        div     rcx
        push    rdx
        call    format_decimal
        dec     rdi
        mov     al, '.'
        stosb
        pop     rax
        xor     edx, edx
        mov     ecx, 10
        div     ecx
        add     al, '0'
        stosb
        lea     eax, [rdx+'0']
        stosb
        test    ebx, ebx
        jz      .end
        mov     al, 'e'
        stosb
        test    ebx, ebx
        jns     .exp
        mov     al, '-'
        stosb
        neg     ebx
.exp:
        mov     eax, ebx
        call    format_decimal
        dec     rdi
.end:
        mov     byte [rdi], 0
        mov     rax, rdi
        pop     rdx
        sub     rax, rdx
        ret

five dq 5.0
three dq 3.0
twenty dq 20.0
hundred dq 100.0
max_label dq 1.0e8
label_min dq 0.001
