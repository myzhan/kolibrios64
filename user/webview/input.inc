browser_key:
        mov     ecx, edx
        and     ecx, 0x7f
        cmp     ecx, 0x1d
        jne     .alt
        test    dl, 0x80
        setz    [control_down]
        ret
.alt:
        cmp     ecx, 0x38
        jne     .shift
        test    dl, 0x80
        setz    [alt_down]
        ret
.shift:
        cmp     ecx,0x2a
        je      .left_shift
        cmp     ecx,0x36
        jne     .press
        mov     ecx,1
        jmp     .shift_state
.left_shift:
        xor     ecx,ecx
.shift_state:
        test    dl,0x80
        jnz     .release_shift
        bts     [shift_down],ecx
        ret
.release_shift:
        btr     [shift_down],ecx
        ret
.press:
        test    dl, 0x80
        jnz     .out
        cmp     byte [popup],3
        je      link_menu_key
        cmp     dl,15
        jne     .escape
        cmp     dword [shift_down],0
        jne     previous_tab
.escape:
        cmp     dl, 1
        jne     .shortcut
        cmp     byte [popup], 0
        jne     remove_focus
        cmp     byte [editing], 0
        jne     remove_focus
        mov     eax, [phase]
        sub     eax, RESOLVE
        cmp     eax, RECEIVING-RESOLVE
        ja      quit
        call    release_download
        mov     byte [asset_mode], 0
        mov     byte [assets_paused], 1
        mov     dword [phase], IDLE
        lea     rax, [cancelled]
        mov     [message], rax
        ret
.shortcut:
        cmp     byte [control_down], 0
        je      .history
        cmp     dl, 0x13                   ; Ctrl+R
        je      reload
        cmp     dl, 0x18                   ; Ctrl+O
        je      open_file_dialog
        cmp     dl, 0x14
        je      new_tab
        cmp     dl, 0x31                   ; Ctrl+N
        je      new_browser_window
        cmp     dl, 0x24                   ; Ctrl+J
        je      open_download_manager
        cmp     dl, 0x23                   ; Ctrl+H
        je      show_history
        cmp     dl, 0x4b
        je      history_back
        cmp     dl, 0x4d
        je      history_forward
        cmp     dl, 0x16
        je      view_source
        cmp     dl, 0x11
        je      close_tab
        cmp     dl, 0x21
        je      find_prompt
        cmp     dl, 0x26
        je      address_focus
        cmp     dl, 15
        jne     .history
        mov     eax, [tab_index]
        inc     eax
        cmp     eax, [tab_total]
        jb      switch_tab
        xor     eax, eax
        jmp     switch_tab
.history:
        cmp     byte [alt_down], 0
        je      .focus
        cmp     dl, 0x4b
        je      history_back
        cmp     dl, 0x4d
        je      history_forward
        cmp     dl, 0x47
        je      open_home
.focus:
        cmp     dl, 0x3c                   ; F2
        je      edit_source
        cmp     dl, 0x57                   ; F11
        je      toggle_images
        cmp     dl, 0x3f                   ; F5 refresh
        je      reload
        cmp     dl, 0x40                   ; F6 address
        je      address_focus
        cmp     dl, 0x3d
        je      find_next
        cmp     byte [editing], 2
        je      .find
        cmp     byte [editing], 1
        jne     .page
        cmp     dl, 0x1c
        je      .go
        lea     rdi, [address]
        mov     r9d, URL_MAX
        jmp     line_edit_key
.go:
        lea     rsi, [address]
        jmp     navigate
.find:
        cmp     dl, 0x1c
        je      find_next
        mov     ecx, [find_len]
        lea     rdi, [find_text]
        cmp     dl, 0xe
        jne     .append
        test    ecx, ecx
        jz      .out
        dec     ecx
        jmp     .term
.append:
        cmp     al, 32
        jb      .out
        cmp     al, 126
        ja      .out
        cmp     ecx, 63
        jae     .out
        mov     [rdi+rcx], al
        inc     ecx
.term:
        mov     byte [rdi+rcx], 0
        mov     [find_len], ecx
        mov     dword [find_from], 0
        ret
.page:
        mov     eax, [scroll_y]
        cmp     dl, 0x50
        je      .down
        cmp     dl, 0x48
        je      .up
        cmp     dl, 0x51
        je      .pgdn
        cmp     dl, 0x49
        je      .pgup
        cmp     dl, 0x47
        je      .home
        cmp     dl, 0x4f
        je      .end
        cmp     dl, 0xe
        je      history_back
        cmp     dl, 15
        je      .link
        cmp     dl, 0x1c
        jne     .out
        mov     eax, [focus_link]
        jmp     open_link
.link:
        mov     eax, [focus_link]
        inc     eax
        cmp     eax, [link_count]
        jbe     .selected
        mov     eax, 1
        cmp     dword [link_count], 0
        je      .out
.selected:
        mov     [focus_link], eax
        mov     rcx, [records]
        mov     edx, [total_glyphs]
.look:
        test    edx, edx
        jz      .out
        cmp     [rcx+18], ax
        je      .show
        add     rcx, RECORD_SIZE
        dec     edx
        jmp     .look
.show:
        mov     eax, [rcx+4]
        sub     eax, 20
        jmp     set_scroll
.down:
        add     eax, 19
        jmp     set_scroll
.up:
        sub     eax, 19
        jmp     set_scroll
.pgdn:
        add     eax, VIEW_HEIGHT-38
        jmp     set_scroll
.pgup:
        sub     eax, VIEW_HEIGHT-38
        jmp     set_scroll
.home:
        xor     eax, eax
        jmp     set_scroll
.end:
        mov     eax, [page_height]
        jmp     set_scroll
.out:
        ret

previous_tab:
        mov     eax,[tab_index]
        test    eax,eax
        cmovz   eax,[tab_total]
        dec     eax
        jmp     switch_tab

click_page:
        cmp     byte [popup],3
        je      link_menu_click
        cmp     byte [popup],2
        je      encoding_menu_click
        cmp     byte [popup], 0
        je      .normal
        mov     byte [popup], 0
        cmp     edi, CLIENT_W-181
        jb      .normal
        sub     esi, 36
        cmp     esi,162
        jae     .out
        cmp     esi, 24
        jb      open_file_dialog
        cmp     esi, 46
        jb      open_home
        cmp     esi, 68
        jb      find_prompt
        cmp     esi,90
        jb      new_tab
        cmp     esi,112
        jb      view_source
        cmp     esi,134
        jb      edit_source
        jmp     show_history
.normal:
        cmp     esi, 44
        jae     .tabs
        cmp     edi, 40
        jb      history_back
        cmp     edi, 74
        jb      history_forward
        cmp     edi, 113
        jb      reload
        cmp     edi, CLIENT_W-85
        jb      address_focus
        cmp     edi, CLIENT_W-46
        jae     .menu
        mov     edi, 1
        lea     rsi, [downloads_path]
        mov     eax, 11
        syscall
        lea     rsi, [files_program]
        lea     rdx, [downloads_path]
        xor     edi, edi
        mov     eax, 10
        syscall
        ret
.menu:
        mov     byte [popup], 1
        ret
.tabs:
        mov     byte [editing], 0
        cmp     esi, TOP_Y
        jae     .body
        mov     eax, edi
        xor     edx, edx
        mov     ecx, 158
        div     ecx
        cmp     eax, [tab_total]
        jb      .tab
        jne     .out
        cmp     edx, 32
        jb      new_tab
        ret
.tab:
        cmp     edx, 135
        jb      switch_tab
        push    rax
        call    switch_tab
        pop     rax
        jmp     close_tab
.body:
        cmp     esi, BOTTOM_Y
        jae     open_encoding_menu
        cmp     edi, RIGHT_X
        jb      .link
        sub     esi, TOP_Y
        mov     eax, [page_height]
        imul    eax, esi
        xor     edx, edx
        mov     ecx, VIEW_HEIGHT
        div     ecx
        sub     eax, VIEW_HEIGHT/2
        jmp     set_scroll
.link:
        call    find_page_link
        jmp     open_link
.out:
        ret

; Find a link at client coordinates, using the document's scroll position.
find_page_link:
        cmp     edi,RIGHT_X
        jae     .miss
        sub     esi,TOP_Y
        cmp     esi,VIEW_HEIGHT
        jae     .miss
        add     esi, [scroll_y]
        mov     rbx, [records]
        mov     ecx, [total_glyphs]
.hit:
        test    ecx, ecx
        jz      find_image_link
        movzx   eax, word [rbx+18]
        test    eax, eax
        jz      .next
        movzx   edx, word [rbx]
        sub     edx, edi
        neg     edx
        mov     r8d, 8
        mov     r9d, 19
        test    byte [rbx+16], STYLE_MEDIUM
        jz      .big
        mov     r8d, 12
        mov     r9d, 22
.big:
        test    byte [rbx+16], STYLE_BIG
        jz      .width
        mov     r8d, 16
        mov     r9d, 32
.width:
        cmp     edx, r8d
        jae     .next
        mov     edx, esi
        sub     edx, [rbx+4]
        cmp     edx, r9d
        jb      .found
.next:
        add     rbx, RECORD_SIZE
        dec     ecx
        jmp     .hit
.miss:
        xor     eax,eax
.found:
        ret

reload:
        call    remember_scroll
        jmp     load_current
toggle_images:
        xor     byte [images_hidden],1
        jmp     reload
new_browser_window:
        lea     rsi,[browser_program]
        jmp     launch_browser_tool
open_download_manager:
        lea     rsi,[link_downloader]
launch_browser_tool:
        xor     edx,edx
        jmp     launch_webview_tool
open_home:
        lea     rsi, [home_uri]
        jmp     navigate
remove_focus:
        mov     byte [editing], 0
        mov     byte [popup], 0
        jmp     sync_address
address_focus:
        mov     byte [editing], 1
        mov     byte [select_all], 1
        ret
find_prompt:
        mov     byte [editing], 2
        mov     byte [find_text], 0
        mov     dword [find_len], 0
        mov     dword [find_from], 0
        ret
find_next:
        mov     r9d, [find_len]
        test    r9d, r9d
        jz      find_prompt
        mov     r10d, [total_glyphs]
        sub     r10d, r9d
        js      .missing
        inc     r10d
        mov     r11d, [find_from]
        mov     ebx, r10d
.try:
        cmp     r11d, r10d
        jb      .start
        xor     r11d, r11d
.start:
        imul    eax, r11d, RECORD_SIZE
        mov     rsi, [records]
        add     rsi, rax
        lea     rdi, [find_text]
        mov     ecx, r9d
.match:
        movzx   eax, word [rsi+2]
        movzx   edx, byte [rdi]
        cmp     eax, edx
        je      .char
        or      eax, 32
        or      edx, 32
        cmp     eax, 'a'
        jb      .next
        cmp     eax, 'z'
        ja      .next
        cmp     eax, edx
        jne     .next
.char:
        add     rsi, RECORD_SIZE
        inc     rdi
        loop    .match
        imul    eax, r11d, RECORD_SIZE
        mov     rsi, [records]
        add     rsi, rax
        inc     r11d
        mov     [find_from], r11d
        mov     byte [editing], 0
        lea     rax, [match_text]
        mov     [message], rax
        mov     eax, [rsi+4]
        sub     eax, 16
        jmp     set_scroll
.next:
        inc     r11d
        dec     ebx
        jnz     .try
.missing:
        mov     byte [editing], 0
        lea     rax, [no_match]
        mov     [message], rax
        ret
cancelled db 'Loading cancelled',0
match_text db 'Match found',0
no_match db 'Text not found',0
