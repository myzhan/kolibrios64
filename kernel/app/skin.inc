; Uncompressed KolibriOS SKIN v1. Validate all source ranges before changing
; the live palette or raster. The desktop and syscall handlers run on the BSP.
SKIN_STRIDE = DISPLAY_MAX_WIDTH + 2*APP_WINDOW_BUTTON_W
SKIN_PIXELS = SKIN_STRIDE * APP_WINDOW_TITLE_H
app_default_skin file '../desktop/assets/default.skn'
app_default_skin_end:

; RCX = kernel path. Use the same bounded reader for boot settings and
; native 48.8/13. Reading one byte past the cap detects oversized files.
app_skin_load:
        app_enter
        xor     edx,edx
        call    fs_open
        test    eax,eax
        jnz     .out
        mov     ebx,edx
        mov     ecx,edx
        lea     rdx,[app_skin_input]
        mov     r8d,SKIN_MAX_BYTES+1
        call    fs_read
        mov     r13d,edx
        mov     r15d,eax
        mov     ecx,ebx
        call    fs_close
        test    r15d,r15d
        cmovnz  eax,r15d
        test    eax,eax
        jnz     .out
        cmp     r13d,SKIN_MAX_BYTES
        ja      .invalid
        cmp     r13d,4
        jb      .invalid
        lea     r14,[app_skin_input]
        mov     rcx,r14
        mov     edx,r13d
        cmp     dword [r14],'KPCK'
        jne     .install
        call    app_kpck_header
        test    eax,eax
        jnz     .out
        cmp     ebx,SKIN_MAX_BYTES
        ja      .invalid
        lea     r15,[app_skin_decoded]
        call    app_kpck_decode
        test    eax,eax
        jnz     .out
        mov     rcx,r15
        mov     edx,ebx
.install:
        call    app_skin_install
        jmp     .out
.invalid:
        mov     eax,APP_EINVAL
.out:
        app_leave
        ret

; RCX = immutable kernel copy, EDX = byte length.
app_skin_install:
        app_enter
        cld
        mov     r12,rcx
        mov     r13d,edx
        cmp     edx,20
        jb      .bad
        cmp     dword [rcx],'SKIN'
        jne     .bad
        cmp     dword [rcx+4],1
        jne     .bad
        mov     r14d,[rcx+8]
        lea     rax,[r14+40]
        cmp     rax,r13
        ja      .bad
        add     r14,r12
        mov     eax,[r14]
        dec     eax
        cmp     eax,255
        ja      .bad
        mov     edx,[r14+36]
        cmp     edx,SC_BASE_SIZE
        jb      .bad
        cmp     edx,SC_MAX_SIZE
        ja      .bad
        lea     rax,[r14+rdx+40]
        sub     rax,r12
        cmp     rax,r13
        ja      .bad
        ; Resolve the two right-anchored controls. Preserve the separate
        ; native maximize slot between minimize and close.
        mov     esi,[r12+12]
        xor     ebx,ebx
.buttons:
        lea     rax,[rsi+4]
        cmp     rax,r13
        ja      .bad
        mov     ecx,[r12+rsi]
        test    ecx,ecx
        jz      .buttons_done
        dec     ecx
        cmp     ecx,1
        ja      .bad
        bts     ebx,ecx
        jc      .bad
        lea     rax,[rsi+12]
        cmp     rax,r13
        ja      .bad
        movsx   edx,word [r12+rsi+4]
        neg     edx
        movzx   eax,word [r12+rsi+8]
        test    eax,eax
        jz      .bad
        cmp     edx,eax
        jl      .bad
        movzx   eax,word [r12+rsi+10]
        test    eax,eax
        jz      .bad
        movzx   edi,word [r12+rsi+6]
        add     eax,edi
        cmp     eax,[r14]
        ja      .bad
        lea     rdi,[app_skin_buttons]
        mov     [rdi+rcx*4],edx
        add     esi,12
        jmp     .buttons
.buttons_done:
        cmp     ebx,3
        jne     .bad
        mov     eax,[app_skin_buttons]
        cmp     eax,[app_skin_buttons+4]
        jae     .bad
        mov     esi,[r12+16]
        xor     ebx,ebx
.maps:
        lea     rax,[rsi+4]
        cmp     rax,r13
        ja      .bad
        mov     eax,[r12+rsi]
        test    eax,eax
        jz      .maps_done
        movzx   ecx,ax
        dec     ecx
        cmp     ecx,2
        ja      .bad
        shr     eax,16
        cmp     eax,1
        ja      .bad
        lea     ecx,[rax+rcx*2]
        bts     ebx,ecx
        jc      .bad
        lea     rax,[rsi+8]
        cmp     rax,r13
        ja      .bad
        mov     edi,[r12+rsi+4]
        lea     rax,[rdi+8]
        cmp     rax,r13
        ja      .bad
        mov     eax,[r12+rdi+4]
        cmp     eax,[r14]
        jne     .bad
        mov     edx,[r12+rdi]
        test    edx,edx
        jz      .bad
        cmp     edx,APP_SCREEN_W
        ja      .bad
        cmp     ecx,2
        jb      .size
        cmp     ecx,4
        jae     .size
        cmp     edx,[app_skin_buttons+4]
        jb      .bad
.size:
        imul    eax,edx
        lea     eax,[rax+rax*2+8]
        add     rax,rdi
        cmp     rax,r13
        ja      .bad
        lea     rdx,[app_skin_sources]
        add     rdi,r12
        mov     [rdx+rcx*8],rdi
        add     esi,8
        jmp     .maps
.maps_done:
        cmp     ebx,63
        jne     .bad
        ; SKIN_PARAMS.margin stores right, left, bottom, top as words.
        ; Publish only after validating every source and control.
        mov     rax,[r14+4]
        mov     byte [app_drag_title_valid],0
        mov     [app_skin_margins],rax
        lea     rdi,[app_colors]
        mov     ecx,SC_MAX_SIZE/4
        xor     eax,eax
        rep     stosd
        lea     rdi,[app_colors]
        mov     ecx,[r14+36]
        lea     rsi,[r14+40]
        rep     movsb
        lea     rdi,[app_skin_pixels]
        xor     ebp,ebp
.state:
        xor     r15d,r15d
.row:
        mov     eax,[r14]
        imul    eax,r15d
        xor     edx,edx
        mov     ecx,APP_WINDOW_TITLE_H
        div     ecx
        mov     r13d,eax
        lea     r12,[app_skin_sources]
        lea     r12,[r12+rbp*8]
        mov     rsi,[r12]
        call    .source
        mov     ebx,DISPLAY_MAX_WIDTH
        call    .span
        mov     rsi,[r12+32]
        call    .source
.tile:
        test    ebx,ebx
        jz      .controls
        call    .span
        jmp     .tile
.controls:
        mov     rsi,[r12+16]
        call    .source
        mov     ebx,[app_skin_buttons]
        sub     ecx,ebx
        lea     rax,[app_skin_tile_width]
        mov     [rax+rbp*4],ecx
        call    .scale
        lea     rsi,[rsi+rcx*2]
        add     rsi,rcx
        mov     ecx,ebx
        call    .scale
        inc     r15d
        cmp     r15d,APP_WINDOW_TITLE_H
        jb      .row
        inc     ebp
        cmp     ebp,2
        jb      .state
        xor     eax,eax
        jmp     .out
.bad:
        mov     rax,APP_EINVAL
.out:
        app_leave
        ret

; Return the 24-bit source row in RSI and its width in ECX.
.source:
        mov     ecx,[rsi]
        mov     eax,r13d
        imul    eax,ecx
        lea     eax,[rax+rax*2+8]
        add     rsi,rax
        ret
.span:
        mov     r8d,ecx
        cmp     r8d,ebx
        cmova   r8d,ebx
        sub     ebx,r8d
        mov     r9,rsi
.pixel:
        movzx   eax,byte [r9+2]
        shl     eax,16
        mov     ax,[r9]
        stosd
        add     r9,3
        dec     r8d
        jnz     .pixel
        ret
.scale:
        xor     r8d,r8d
.sample:
        mov     eax,r8d
        imul    eax,ecx
        xor     edx,edx
        mov     r9d,APP_WINDOW_BUTTON_W
        div     r9d
        lea     edx,[rax+rax*2]
        movzx   eax,byte [rsi+rdx+2]
        shl     eax,16
        mov     ax,[rsi+rdx]
        stosd
        inc     r8d
        cmp     r8d,APP_WINDOW_BUTTON_W
        jb      .sample
        ret

; RBP = window, R12D/R13D = position, R9D = width.
app_skin_draw:
        mov     byte [app_drag_title_valid],0
        app_enter
        cld
        mov     ebx,r9d
        lea     rsi,[app_skin_pixels]
        mov     r9d,[app_skin_tile_width]
        cmp     rbp,[app_window_front]
        jne     .inactive
        add     rsi,SKIN_PIXELS*4
        mov     r9d,[app_skin_tile_width+4]
.inactive:
        lea     rdi,[app_skin_title]
        mov     r10d,APP_WINDOW_TITLE_H
.line:
        mov     r11,rsi
        lea     ecx,[rbx-3*APP_WINDOW_BUTTON_W]
        rep     movsd
        lea     rsi,[r11+DISPLAY_MAX_WIDTH*4]
        mov     ecx,APP_WINDOW_BUTTON_W
        rep     movsd
        ; The original two-button skins have no maximize tile. Extend
        ; the edges of the minimize tile across its glyph, then stamp
        ; the native maximize/restore outline into the blank center.
        cmp     r9d,APP_WINDOW_BUTTON_W
        jae     .wide
        ; Narrow glyphs can reach both edges. Use the unmodified base
        ; behind the extra control so neither edge repeats the glyph.
        lea     rsi,[r11+rbx*4-2*APP_WINDOW_BUTTON_W*4]
        mov     ecx,APP_WINDOW_BUTTON_W
        rep     movsd
        jmp     .symbol
.wide:
        lea     rsi,[r11+DISPLAY_MAX_WIDTH*4]
        mov     ecx,4
        rep     movsd
        mov     eax,[rsi]
        mov     ecx,APP_WINDOW_BUTTON_W-8
        rep     stosd
        lea     rsi,[r11+(DISPLAY_MAX_WIDTH+APP_WINDOW_BUTTON_W-4)*4]
        mov     ecx,4
        rep     movsd
.symbol:
        mov     eax,APP_WINDOW_TITLE_H
        sub     eax,r10d
        lea     r8,[app_skin_max_icon]
        cmp     byte [rbp+window_mode],APP_WINDOW_MAX
        jne     .icon
        lea     r8,[app_skin_restore_icon]
.icon:
        movzx   eax,word [r8+rax*2]
        mov     edx,[app_colors+SC_GRAB_TEXT]
.mark:
        test    eax,eax
        jz      .close
        bsf     ecx,eax
        btr     eax,ecx
        mov     [rdi+rcx*4-(APP_WINDOW_BUTTON_W-7)*4],edx
        jmp     .mark
.close:
        lea     rsi,[r11+(DISPLAY_MAX_WIDTH+APP_WINDOW_BUTTON_W)*4]
        mov     ecx,APP_WINDOW_BUTTON_W
        rep     movsd
        dec     r10d
        jnz     .line
        lea     rcx,[app_skin_title]
        mov     edx,r12d
        mov     r8d,r13d
        mov     r9d,ebx
        mov     dword [rsp+32],APP_WINDOW_TITLE_H
        call    video_blit_rect
        app_leave
        ret

app_skin_max_icon:
        dw 6 dup 0,0x1ff,0x1ff,5 dup 0x101,0x1ff,10 dup 0
assert $ - app_skin_max_icon = APP_WINDOW_TITLE_H * 2
app_skin_restore_icon:
        dw 5 dup 0,0x1fc,0x1fc,0x104,0x17f,3 dup 0x141,0x1c1,0x41,0x7f,9 dup 0
assert $ - app_skin_restore_icon = APP_WINDOW_TITLE_H * 2
