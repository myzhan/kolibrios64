; Native fixed-width window caption text. The height setting scales the
; original glyph rows; smoothing blends horizontal edges into the title bar.
; Convert one UTF-8 scalar to a CP866 index. AL holds the leading byte,
; RSI points just after it in the NUL-terminated caption. An incomplete
; sequence never consumes the terminator or the following ASCII character.
app_caption_oem:
        cmp     al,0xc2
        jb      .unknown
        cmp     al,0xf4
        ja      .unknown
        mov     edx,1
        mov     r8d,0x80
        cmp     al,0xe0
        jb      .two
        inc     edx
        mov     r8d,0x800
        cmp     al,0xf0
        jb      .three
        inc     edx
        mov     r8d,0x10000
        and     eax,7
        jmp     .next
.three:
        and     eax,15
        jmp     .next
.two:
        and     eax,31
.next:
        movzx   r9d,byte [rsi]
        sub     r9d,0x80
        cmp     r9d,63
        ja      .unknown
        inc     rsi
        shl     eax,6
        or      eax,r9d
        dec     edx
        jnz     .next
        cmp     eax,r8d
        jb      .unknown
        cmp     eax,0xffff
        ja      .unknown
        lea     r8,[fs_label_cp866]
.lookup:
        cmp     [r8+rdx*2],ax
        je      .found
        inc     edx
        cmp     edx,128
        jb      .lookup
.unknown:
        mov     al,'?'
        ret
.found:
        lea     eax,[rdx+128]
        ret

; ECX = x, EDX = title-bar top, R9 = caption, R10D = non-ASCII flag.
app_caption_text:
        movzx   eax,byte [desktop_font_height]
        test    r10d,r10d
        jnz     .styled
        cmp     eax,VIDEO_FONT_HEIGHT
        jne     .styled
        cmp     byte [desktop_font_smoothing],0
        jne     .styled
        add     edx,4
        jmp     video_puts
.styled:
        cmp     dword [video_fb_state+VIDEO_FB_STATE.ready],0
        je      .unavailable
        app_enter
        mov     r12d,ecx
        mov     r13d,edx
        mov     r15,r9
        mov     ebp,eax
        mov     ecx,APP_WINDOW_TITLE_H
        sub     ecx,eax
        shr     ecx,1
        add     r13d,ecx
.glyph:
        movzx   eax,byte [r15]
        test    al,al
        jz      .done
        inc     r15
        cmp     eax,VIDEO_FONT_FIRST
        jb      .advance
        cmp     eax,128
        jb      .ascii
        lea     rsi,[text_cp866_font-128*16]
        jmp     .offset
.ascii:
        cmp     eax,VIDEO_FONT_LAST
        ja      .advance
        sub     eax,VIDEO_FONT_FIRST
        lea     rsi,[video_font]
.offset:
        shl     eax,4
        add     rsi,rax
        xor     ebx,ebx
.row:
        lea     r8d,[r13d+ebx]
        cmp     r8d,[video_fb_state+VIDEO_FB_STATE.height]
        jae     .advance
        mov     eax,[video_fb_state+VIDEO_FB_STATE.stride]
        imul    rax,r8
        add     rax,[video_fb_state+VIDEO_FB_STATE.fb_va]
        mov     rdi,rax
        mov     eax,ebx
        shl     eax,4
        xor     edx,edx
        div     ebp
        movzx   r9d,byte [rsi+rax]
        xor     r10d,r10d
.pixel:
        lea     ecx,[r12d+r10d]
        cmp     ecx,[video_fb_state+VIDEO_FB_STATE.width]
        jae     .next_row
        bt      r9d,r10d
        jc      .solid
        movzx   eax,byte [desktop_font_smoothing]
        test    eax,eax
        jz      .next_pixel
        ; Blend only pixels immediately adjacent to ink in the same glyph.
        mov     edx,[rdi+rcx*4]
        and     edx,0xfcfcfc
        shr     edx,2
        lea     edx,[rdx+rdx*2]
        mov     r8d,[app_colors+SC_GRAB_TEXT]
        and     r8d,0xfcfcfc
        shr     r8d,2
        add     edx,r8d
        mov     r8d,r9d
        shl     r8d,1
        bt      r8d,r10d
        jnc     .right
        cmp     eax,2
        jne     .draw
        and     edx,0xffff
        mov     eax,[rdi+rcx*4]
        and     eax,0xff0000
        or      edx,eax
        jmp     .draw
.right:
        mov     r8d,r9d
        shr     r8d,1
        bt      r8d,r10d
        jnc     .next_pixel
        cmp     eax,2
        jne     .draw
        mov     dl,[rdi+rcx*4]
        jmp     .draw
.solid:
        mov     edx,[app_colors+SC_GRAB_TEXT]
.draw:
        mov     [rdi+rcx*4],edx
.next_pixel:
        inc     r10d
        cmp     r10d,VIDEO_FONT_WIDTH
        jb      .pixel
.next_row:
        inc     ebx
        cmp     ebx,ebp
        jb      .row
.advance:
        add     r12d,VIDEO_FONT_WIDTH
        jmp     .glyph
.done:
        app_leave
.unavailable:
        ret

include '../../user/common/font866.inc'
