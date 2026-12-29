; Native gui/font.inc dtext and kernel.asm display_number. Decode once
; before drawing so aliased input and output work, including a user buffer
; crossing noncontiguous pages. The BSP serializes the two scratch areas.
assert DRAW_TEXT_MAX_GLYPHS*2 <= 4096
virtual at 0
        tx_flags        dd ?
        tx_ink          dd ?
        tx_background   dd ?
        tx_scale        dd ?
        tx_width        dd ?
        tx_height       dd ?
        tx_x            dd ?
        tx_y            dd ?
        tx_cell_w       dd ?
        tx_cell_h       dd ?
        tx_left         dd ?
        tx_right        dd ?
        tx_top          dd ?
        tx_bottom       dd ?
        tx_span         dd ?
        tx_glyph_y      dd ?
        tx_sub_y        dd ?
        tx_sm_left      dd ?
        tx_sm_right     dd ?
        tx_pixels       dq ?
        tx_codes        dq ?
        tx_bytes = ($+15) and -16
end virtual

app_draw_text:
        cld
        sub     rsp,tx_bytes
        lea     rbp,[rsp+32]
        mov     eax,[r12+CPU_FRAME_RDX]
        mov     [rbp+tx_flags],eax
        and     eax,0xffffff
        mov     [rbp+tx_ink],eax
        mov     eax,[r12+CPU_FRAME_R9]
        and     eax,0xffffff
        mov     [rbp+tx_background],eax
        mov     eax,[r12+CPU_FRAME_RSI]
        movsx   edx,ax
        sar     eax,16
        mov     [rbp+tx_x],eax
        mov     [rbp+tx_y],edx
        mov     eax,[rbp+tx_flags]
        shr     eax,24
        and     eax,7
        inc     eax
        mov     [rbp+tx_scale],eax
        mov     edx,6
        mov     ecx,9
        test    dword [rbp+tx_flags],DRAW_TEXT_UTF8
        jz      .font
        mov     edx,8
        mov     ecx,16
.font:
        imul    edx,eax
        imul    ecx,eax
        mov     [rbp+tx_cell_w],edx
        mov     [rbp+tx_cell_h],ecx
        test    dword [rbp+tx_flags],DRAW_TEXT_BUFFER
        jnz     .buffer
        mov     rax,[app_window_running]
        mov     edx,[rax+window_width]
        mov     ecx,[rax+window_height]
        mov     [rbp+tx_width],edx
        mov     [rbp+tx_height],ecx
        mov     rax,[rax+window_pixels]
        mov     [rbp+tx_pixels],rax
        jmp     .bounds
.buffer:
        test    dword [rbp+tx_flags],DRAW_TEXT_BACKGROUND
        jnz     .invalid
        mov     rcx,[r12+CPU_FRAME_R9]
        mov     edx,8
        xor     r8d,r8d
        call    app_check_range
        test    eax,eax
        jnz     .out
        mov     rcx,[r12+CPU_FRAME_R9]
        lea     rdx,[rbp+tx_width]
        mov     r8d,8
        call    app_copy_from_user
        test    eax,eax
        jnz     .out
        mov     eax,[rbp+tx_width]
        mov     edx,[rbp+tx_height]
        test    eax,eax
        jle     .invalid
        test    edx,edx
        jle     .invalid
        imul    rdx,rax                 ; two positive signed dwords
        shl     rdx,2
        mov     rcx,[r12+CPU_FRAME_R9]
        add     rcx,8
        mov     [rbp+tx_pixels],rcx
        mov     r8d,1
        call    app_check_range
        test    eax,eax
        jnz     .out
        or      dword [rbp+tx_ink],0xff000000
.bounds:
        xor     edx,edx
        mov     eax,[rbp+tx_y]
        cmp     eax,edx
        cmovg   edx,eax
        mov     [rbp+tx_top],edx
        add     eax,[rbp+tx_cell_h]
        cmp     eax,[rbp+tx_height]
        cmovg   eax,[rbp+tx_height]
        mov     [rbp+tx_bottom],eax
        cmp     eax,edx
        jle     .ok
        mov     eax,[rbp+tx_x]
        cmp     eax,[rbp+tx_width]
        jge     .ok
        xor     edx,edx
        cmp     eax,edx
        cmovg   edx,eax
        mov     [rbp+tx_left],edx
        lea     rdi,[app_bounce]
        cmp     dword [r12+CPU_FRAME_RDI],SYSTEM_DRAW_NUMBER
        je      .number
        ; Limit source reads to the characters needed at the right edge.
        mov     eax,[rbp+tx_width]
        movsxd  rcx,dword [rbp+tx_x]
        sub     rax,rcx
        mov     ecx,[rbp+tx_cell_w]
        lea     rax,[rax+rcx-1]
        xor     edx,edx
        div     rcx
        mov     r13d,[r12+CPU_FRAME_R8]
        test    dword [rbp+tx_flags],DRAW_TEXT_TERMINATED
        jz      .count
        mov     r13d,256
.count:
        cmp     r13d,eax
        cmova   r13d,eax
        cmp     r13d,DRAW_TEXT_MAX_GLYPHS
        ja      .overflow
        mov     [rbp+tx_codes],rdi
        mov     r12,[r12+CPU_FRAME_R10]
        call    app_text_decode
        test    eax,eax
        jnz     .out
        sub     rdi,[rbp+tx_codes]
        shr     edi,1
        jz      .ok
        jmp     .length
.number:
        call    app_text_number
        test    eax,eax
        jnz     .out
.length:
        imul    edi,[rbp+tx_cell_w]
        add     edi,[rbp+tx_x]
        cmp     edi,[rbp+tx_width]
        cmovg   edi,[rbp+tx_width]
        cmp     edi,[rbp+tx_left]
        jle     .ok
        mov     [rbp+tx_right],edi
        mov     r14d,[rbp+tx_top]
.row:
        mov     eax,r14d
        sub     eax,[rbp+tx_y]
        xor     edx,edx
        div     dword [rbp+tx_scale]
        mov     [rbp+tx_glyph_y],eax
        mov     [rbp+tx_sub_y],edx
        mov     r15d,[rbp+tx_left]
.chunk:
        mov     eax,[rbp+tx_right]
        sub     eax,r15d
        mov     edx,VIDEO_MAX_WIDTH
        cmp     eax,edx
        cmova   eax,edx
        mov     [rbp+tx_span],eax
        mov     r13d,[rbp+tx_width]
        imul    r13,r14
        add     r13,r15
        mov     rdi,[rbp+tx_pixels]
        lea     r13,[rdi+r13*4]
        mov     rdi,r13
        test    dword [rbp+tx_flags],DRAW_TEXT_BUFFER
        jz      .paint
        mov     rcx,r13
        lea     rdx,[app_image_row]
        lea     r8,[rax*4]
        call    app_copy_from_user
        test    eax,eax
        jnz     .out
        lea     rdi,[app_image_row]
.paint:
        call    app_text_row
        test    dword [rbp+tx_flags],DRAW_TEXT_BUFFER
        jz      .next
        mov     rcx,r13
        lea     rdx,[app_image_row]
        mov     r8d,[rbp+tx_span]
        shl     r8d,2
        call    fsys_copy_to_user
        test    eax,eax
        jnz     .out
.next:
        add     r15d,[rbp+tx_span]
        cmp     r15d,[rbp+tx_right]
        jb      .chunk
        inc     r14d
        cmp     r14d,[rbp+tx_bottom]
        jb      .row
        test    dword [rbp+tx_flags],DRAW_TEXT_BUFFER
        jnz     .ok
        ; Include the whole clipped glyph run, including any smoothed
        ; coverage and background fill. User buffer draws never reach here.
        mov     r10d,[rbp+tx_left]
        mov     r11d,[rbp+tx_top]
        mov     r8d,[rbp+tx_right]
        mov     r9d,[rbp+tx_bottom]
        sub     r8d,r10d
        sub     r9d,r11d
        add     rsp,tx_bytes
        jmp     app_h_blit.region
.ok:
        xor     eax,eax
        jmp     .out
.overflow:
        mov     eax,FS_EOVERFLOW
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
.out:
        add     rsp,tx_bytes
        jmp     app_h_blit.out

; Reuse the native path reader's page cursor (R12, EBX, RSI). It resolves
; each page on demand, including wide words split across a page boundary.
app_text_decode:
        sub     rsp,56
        xor     ebx,ebx
.next:
        test    r13d,r13d
        jz      .done
        dec     r13d
        call    fsys_copy_input.byte
        jc      .fault
        mov     edx,[rbp+tx_flags]
        and     edx,DRAW_TEXT_UTF8
        jz      .scalar
        cmp     edx,DRAW_TEXT_UTF16
        je      .utf16
        cmp     edx,DRAW_TEXT_UTF8
        je      .utf8
        ; ansi2uni_char from fs/parse_fn.inc.
        cmp     eax,20
        jne     .oem
        mov     eax,0xb6
        jmp     .scalar
.oem:
        cmp     eax,128
        jb      .scalar
        cmp     eax,0xb0
        jb      .cyrillic
        cmp     eax,0xe0
        jb      .unknown
        cmp     eax,0xf8
        jb      .cyrillic
.unknown:
        mov     eax,'_'
        jmp     .scalar
.cyrillic:
        lea     rdx,[fs_label_cp866]
        movzx   eax,word [rdx+rax*2-256]
        jmp     .scalar
.utf16:
        mov     r15d,eax
        call    fsys_copy_input.byte
        jc      .fault
        shl     eax,8
        or      eax,r15d
        jmp     .scalar
.utf8:
        cmp     eax,128
        jb      .scalar
        cmp     eax,0xc2
        jb      .invalid
        mov     r14d,1
        mov     dword [rsp+32],0x80
        cmp     eax,0xe0
        jb      .two
        inc     r14d
        mov     dword [rsp+32],0x800
        cmp     eax,0xf0
        jb      .three
        cmp     eax,0xf4
        ja      .invalid
        inc     r14d
        mov     dword [rsp+32],0x10000
        and     eax,7
        jmp     .start
.three:
        and     eax,15
        jmp     .start
.two:
        and     eax,31
.start:
        mov     r15d,eax
.more:
        call    fsys_copy_input.byte
        jc      .fault
        sub     eax,128
        cmp     eax,63
        ja      .invalid
        shl     r15d,6
        or      r15d,eax
        dec     r14d
        jnz     .more
        mov     eax,r15d
        cmp     eax,[rsp+32]
        jb      .invalid
        cmp     eax,0x10ffff
        ja      .invalid
        lea     edx,[eax-0xd800]
        cmp     edx,0x800
        jb      .invalid
.scalar:
        test    eax,eax
        jnz     .glyph
        test    dword [rbp+tx_flags],DRAW_TEXT_TERMINATED
        jnz     .done
.glyph:
        cmp     eax,APP_TEXT_UNICODE_COUNT
        jb      .store
        xor     eax,eax                 ; original font's fallback glyph
.store:
        stosw
        jmp     .next
.done:
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
        jmp     .out
.fault:
        mov     eax,APP_EFAULT
.out:
        add     rsp,56
        ret

; Original display_number writes the requested least significant digits
; backwards, then optionally skips leading zeroes while retaining one.
app_text_number:
        sub     rsp,56
        mov     r13d,[r12+CPU_FRAME_R8]
        test    r13d,0x3fc00000
        jnz     .invalid
        mov     eax,r13d
        cmp     al,1
        ja      .invalid
        cmp     ah,2
        ja      .invalid
        mov     r14d,r13d
        shr     r14d,16
        and     r14d,63
        jz      .invalid
        cmp     r14d,60
        ja      .invalid
        test    dword [rbp+tx_flags],DRAW_TEXT_TERMINATED or DRAW_TEXT_UTF16
        jnz     .invalid
        test    al,al
        jnz     .pointer
        test    r13d,DRAW_NUMBER_QWORD
        jnz     .invalid
        mov     eax,[r12+CPU_FRAME_R10]
        jmp     .convert
.pointer:
        mov     r15d,4
        test    r13d,DRAW_NUMBER_QWORD
        jz      .read
        mov     r15d,8
.read:
        mov     rcx,[r12+CPU_FRAME_R10]
        mov     edx,r15d
        xor     r8d,r8d
        call    app_check_range
        test    eax,eax
        jnz     .out
        mov     qword [rsp+32],0
        mov     rcx,[r12+CPU_FRAME_R10]
        lea     rdx,[rsp+32]
        mov     r8d,r15d
        call    app_copy_from_user
        test    eax,eax
        jnz     .out
        mov     rax,[rsp+32]
.convert:
        mov     ecx,10
        test    r13d,DRAW_NUMBER_HEX
        jz      .binary
        mov     ecx,16
.binary:
        test    r13d,DRAW_NUMBER_BINARY
        jz      .digits
        mov     ecx,2
.digits:
        lea     rsi,[.hex]
        lea     rdi,[rdi+r14*2]
        mov     r8d,r14d
.loop:
        xor     edx,edx
        div     rcx
        movzx   edx,byte [rsi+rdx]
        sub     rdi,2
        mov     [rdi],dx
        dec     r8d
        jnz     .loop
        test    r13d,DRAW_NUMBER_TRIM
        jz      .done
.trim:
        cmp     r14d,1
        je      .done
        cmp     word [rdi],'0'
        jne     .done
        add     rdi,2
        dec     r14d
        jmp     .trim
.done:
        mov     [rbp+tx_codes],rdi
        mov     edi,r14d
        xor     eax,eax
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
.out:
        add     rsp,56
        ret
.hex db '0123456789ABCDEF'

; Paint one horizontal chunk. RDI points to a window row or a private
; snapshot of the user row. R15D is the absolute first visible column.
app_text_row:
        push    r13
        push    r14
        mov     eax,r15d
        sub     eax,[rbp+tx_x]
        xor     edx,edx
        div     dword [rbp+tx_cell_w]
        mov     rsi,[rbp+tx_codes]
        lea     rsi,[rsi+rax*2]
        mov     r8d,edx                 ; clipped prefix inside first cell
        mov     r10d,[rbp+tx_span]
        mov     r11d,[rbp+tx_ink]
        mov     r12d,[rbp+tx_glyph_y]
        mov     ebx,[rbp+tx_scale]
.glyph:
        movzx   eax,word [rsi]
        add     rsi,2
        test    dword [rbp+tx_flags],DRAW_TEXT_UTF8
        jnz     .tall
        imul    eax,9
        lea     rcx,[app_text_small]
        mov     r9d,6
        jmp     .bits
.tall:
        shl     eax,4
        lea     rcx,[app_text_unicode]
        mov     r9d,8
.bits:
        add     rax,r12
        add     rcx,rax
        cmp     ebx,1
        jne     .scale
        cmp     byte [desktop_font_smoothing],0
        jne     .smooth
        movzx   ecx,byte [rcx]
        jmp     .start_bits
.smooth:
        call    app_text_smooth_row
        jmp     .start_bits
.scale:
        call    app_text_scaled_row
.start_bits:
        xor     edx,edx
.bit:
        mov     r13d,ebx
.repeat:
        test    r8d,r8d
        jz      .draw
        dec     r8d
        jmp     .advance
.draw:
        mov     r14d,ebx
        sub     r14d,r13d
        lea     r14d,[rdx+r14*8]
        bt      rcx,r14
        jc      .solid
        mov     eax,[rdi]
        test    dword [rbp+tx_flags],DRAW_TEXT_BACKGROUND
        cmovnz  eax,[rbp+tx_background]
        cmp     ebx,1
        jne     .store
        cmp     byte [desktop_font_smoothing],0
        je      .store
        bt      [rbp+tx_sm_left],edx
        jc      .edge
        bt      [rbp+tx_sm_right],edx
        jnc     .store
.edge:
        call    app_text_blend
        jmp     .store
.solid:
        mov     eax,r11d
.store:
        stosd
        dec     r10d
        jz      .done
.advance:
        dec     r13d
        jnz     .repeat
        inc     edx
        cmp     edx,r9d
        jb      .bit
        jmp     .glyph
.done:
        pop     r14
        pop     r13
        ret

include 'glyph-edges.inc'

; Copies of char.mt and charUni.mt in the native distribution.
        dw 0
app_text_small file '../../user/charsets/fonts/cp866-6x9.raw'
app_text_unicode file '../../user/charsets/fonts/Unicode-8x16.raw'
APP_TEXT_UNICODE_COUNT = ($ - app_text_unicode)/16
assert APP_TEXT_UNICODE_COUNT = 1419
        dd 0                   ; lookahead for the final Unicode glyph
