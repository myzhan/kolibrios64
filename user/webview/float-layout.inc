; Container margins stay fixed. Keep only the horizontal edge and bottom
; of each live float. An empty-alt placeholder can float without pixels.
float_bounds:
        push    rax
        push    rbx
        push    rcx
        push    rdx
        push    rsi
        push    rdi
        mov     eax,[margin]
        mov     [line_left],eax
        mov     eax,[right_margin]
        mov     [line_right],eax
        mov     dword [float_next],-1
        mov     qword [float_bottom],0
        lea     rsi,[float_boxes]
        mov     rdi,rsi
        mov     ecx,[float_count]
        mov     dword [float_count],0
.scan:
        test    ecx,ecx
        jz      .done
        mov     eax,[rsi+4]
        cmp     eax,[layout_y]
        jbe     .expired
        cmp     eax,[float_next]
        jae     .side
        mov     [float_next],eax
.side:
        mov     ebx,[rsi+8]
        lea     rdx,[float_bottom]
        cmp     eax,[rdx+rbx*4-4]
        jbe     .limit
        mov     [rdx+rbx*4-4],eax
.limit:
        mov     edx,[rsi]
        cmp     ebx,FLOAT_LEFT
        jne     .right
        cmp     edx,[line_left]
        jbe     .keep
        mov     [line_left],edx
        jmp     .keep
.right:
        cmp     edx,[line_right]
        jae     .keep
        mov     [line_right],edx
.keep:
        inc     dword [float_count]
        movsd
        movsd
        movsd
        jmp     .next
.expired:
        add     rsi,12
.next:
        dec     ecx
        jmp     .scan
.done:
        pop     rdi
        pop     rsi
        pop     rdx
        pop     rcx
        pop     rbx
        pop     rax
        ret

float_line_start:
        call    float_bounds
        push    rax
        mov     eax,[line_left]
        mov     [layout_x],eax
        pop     rax
        ret

; EAX minimum width on an empty line. Skip to the nearest bottom, not
; the lowest, since the opposite side may still have room beside it.
float_room:
        push    rdx
.retry:
        mov     edx,[line_left]
        add     edx,eax
        cmp     edx,[line_right]
        jbe     .done
        mov     edx,[float_next]
        cmp     edx,-1
        je      .done
        mov     [layout_y],edx
        call    float_line_start
        jmp     .retry
.done:
        pop     rdx
        ret

clear_all_floats:
        mov     eax,FLOAT_BOTH
; EAX side mask. Preserve the other side until its own bottom.
clear_floats:
        push    rax
        call    block_break
        pop     rax
        mov     edx,[layout_y]
        test    al,FLOAT_LEFT
        jz      .right
        cmp     edx,[float_bottom]
        cmovb   edx,[float_bottom]
.right:
        test    al,FLOAT_RIGHT
        jz      .done
        cmp     edx,[float_bottom+4]
        cmovb   edx,[float_bottom+4]
.done:
        mov     [layout_y],edx
        mov     byte [need_space],0
        jmp     float_line_start

; ECX width, EAX height. Shift the existing text and inline images when
; a left float arrives late. A form control has its own fixed coordinates.
place_float:
        ; Trim horizontal spacing before allowing an oversized margin to
        ; push painted pixels outside the containing block.
        mov     edx,[right_margin]
        sub     edx,[margin]
        sub     edx,ecx
        cmp     [float_margin+12],edx
        jbe     .right_space
        mov     [float_margin+12],edx
.right_space:
        sub     edx,[float_margin+12]
        cmp     [float_margin+4],edx
        jbe     .outer
        mov     [float_margin+4],edx
.outer:
        add     ecx,[float_margin+12]
        add     ecx,[float_margin+4]
        add     eax,[float_margin]
        add     eax,[float_margin+8]
        push    rax
        push    rcx
        cmp     dword [float_count],FLOAT_LIMIT
        jb      .fit
        call    clear_all_floats
.fit:
        cmp     byte [line_control_count],0
        jne     .break
        mov     eax,[layout_x]
        add     eax,[rsp]
        cmp     eax,[line_right]
        jbe     .reserve
.break:
        call    block_break
        mov     eax,[rsp]
        call    float_room
.reserve:
        pop     rcx
        pop     rax
        add     eax,[layout_y]
        imul    edx,[float_count],12
        lea     rbx,[float_boxes]
        add     rbx,rdx
        inc     dword [float_count]
        mov     [rbx+4],eax
        movzx   eax,byte [image_box_float]
        mov     [rbx+8],eax
        cmp     eax,FLOAT_RIGHT
        je      .right
        mov     edx,[line_left]
        lea     eax,[rdx+rcx]
        mov     [rbx],eax
        add     [layout_x],ecx
        mov     eax,ecx
        call    align_line_images
        mov     ecx,[line_start]
        imul    ebx,ecx,RECORD_SIZE
        add     rbx,[records]
.shift:
        cmp     ecx,[total_glyphs]
        jae     .position
        add     [rbx],ax
        add     rbx,RECORD_SIZE
        inc     ecx
        jmp     .shift
.right:
        mov     edx,[line_right]
        sub     edx,ecx
        mov     [rbx],edx
.position:
        test    r15,r15
        jz      float_bounds
        add     edx,[float_margin+12]
        mov     [r15+img_x],edx
        mov     eax,[layout_y]
        add     eax,[float_margin]
        mov     [r15+img_y],eax
        mov     eax,[link_id]
        mov     [r15+img_link],eax
        jmp     float_bounds
