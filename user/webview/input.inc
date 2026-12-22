browser_key:
        ; A release on one side must not clear the other side's modifier.
        test    r9b,INPUT_ACTIVITY_CTRL
        setnz   [control_down]
        test    r9b,8
        setnz   [alt_down]
        and     r9d,3
        mov     [shift_down],r9d
        mov     ecx,edx
        and     ecx,0x7f
        cmp     ecx,0x1d
        je      .out
        cmp     ecx,0x38
        je      .out
        cmp     ecx,0x2a
        je      .out
        cmp     ecx,0x36
        je      .out
.press:
        test    dl, 0x80
        jnz     .out
        ; A key can replace the field or navigate away before mouse-up.
        ; Do not reuse a drag anchor belonging to the previous contents.
        cmp     byte [drag_kind],DRAG_BOX
        jne     .popup
        mov     byte [drag_kind],0
.popup:
        cmp     byte [popup],4
        je      selection_menu_key
        cmp     byte [popup],3
        je      link_menu_key
        cmp     edx,0x16a
        je      history_back
        cmp     edx,0x169
        je      history_forward
        cmp     edx,0x132
        je      open_home
        cmp     edx,0x165
        je      find_prompt
        cmp     edx,0x167
        je      reload
        cmp     edx,0x168
        jne     .tab
        mov     eax,[phase]
        sub     eax,RESOLVE
        cmp     eax,RECEIVING-RESOLVE
        jbe     cancel_loading
        ret
.tab:
        cmp     qword [form_focus],0
        je      .normal_tab
        cmp     byte [alt_down],0
        jne     .normal_tab
        cmp     dl,0x3b
        jb      form_key
        cmp     dl,0x44
        jbe     .normal_tab
        cmp     dl,0x57
        jne     form_key
.normal_tab:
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
        mov     rax,[select_begin]
        cmp     rax,[select_end]
        jne     selection_clear
        cmp     byte [find_visible],0
        jne     find_close
        mov     eax, [phase]
        sub     eax, RESOLVE
        cmp     eax, RECEIVING-RESOLVE
        ja      quit
        jmp     cancel_loading
.shortcut:
        cmp     byte [control_down], 0
        je      .history
        cmp     byte [editing],2
        jne     .target
        cmp     dl,0x2f
        je      find_edit
        cmp     dl,0x1e
        je      find_all
        cmp     dl,0x2e
        je      find_publish
        cmp     dl,0x2d
        je      find_publish
        jmp     .browser
.target:
        cmp     byte [editing],1
        je      .address
        cmp     dl,0x1e
        je      selection_all
        cmp     dl,0x2e
        je      selection_copy
        jmp     .browser
.address:
        cmp     dl,0x1e                  ; Ctrl+A
        je      address_focus
        cmp     dl,0x2e                  ; Ctrl+C
        je      address_copy
        cmp     dl,0x2d                  ; Ctrl+X
        je      address_cut
        cmp     dl,0x2f                  ; Ctrl+V
        je      address_paste
.browser:
        cmp     dl,0x12                  ; Ctrl+E
        je      open_browser_settings
        cmp     dl,0x1c                  ; Ctrl+Enter
        jne     .commands
        cmp     byte [editing],1
        je      search_web
        ret
.commands:
        cmp     dl,0x0c                  ; Ctrl+minus
        je      smaller_font
        cmp     dl,0x4a
        je      smaller_font
        cmp     dl,0x0d                  ; Ctrl+equal or Ctrl+plus
        je      larger_font
        cmp     dl,0x4e
        je      larger_font
        cmp     dl,0x3f                    ; Ctrl+F5
        je      clear_browser_cache
        cmp     dl, 0x13                   ; Ctrl+R
        je      reload_or_stop
        cmp     dl, 0x18                   ; Ctrl+O
        je      browser_file_dialog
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
        je      reload_or_stop
        cmp     dl, 0x40                   ; F6 address
        je      address_focus
        cmp     dl, 0x3d
        je      find_next
        cmp     byte [editing], 2
        je      .find
        cmp     byte [editing], 1
        jne     .page
        cmp     dl, 0x1c
        je      submit_address
        jmp     box_key
.find:
        cmp     dl, 0x1c
        je      find_next
        jmp     find_edit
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
        xor     r8d,r8d
        call    page_font_size
        add     eax,r9d
        jmp     set_scroll
.up:
        xor     r8d,r8d
        call    page_font_size
        sub     eax,r9d
        jmp     set_scroll
.pgdn:
        add     eax,[page_view_h]
        sub     eax,38
        jmp     set_scroll
.pgup:
        sub     eax,[page_view_h]
        add     eax,38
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
        mov     qword [form_focus],0
        cmp     byte [popup],4
        je      selection_menu_click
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
        cmp     esi,294
        jae     .out
        cmp     esi, 24
        jb      browser_file_dialog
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
        cmp     esi,156
        jb      show_history
        cmp     esi,178
        jb      open_browser_settings
        cmp     esi,200
        jb      clear_browser_cache
        cmp     esi,222
        jb      open_download_manager
        cmp     esi,244
        jb      smaller_font
        cmp     esi,266
        jb      larger_font
        lea     rsi,[.netsurf]
        lea     rdx,[doc_url]
        jmp     launch_webview_tool
.netsurf db '/PROGRAMS/NETSURF.BIN',0
.normal:
        cmp     esi, 44
        jae     .tabs
        cmp     edi, 40
        jb      history_back
        cmp     edi, 74
        jb      history_forward
        cmp     edi, 113
        jb      reload_or_stop
        cmp     edi, CLIENT_W-85
        jb      address_click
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
        cmp     esi, TOP_Y
        jae     .body
        mov     eax, edi
        xor     edx, edx
        mov     ecx,[tab_width]
        div     ecx
        cmp     eax, [tab_total]
        jb      .tab
        jne     .out
        cmp     eax,TAB_MAX
        jae     .out
        cmp     edx,TAB_HEIGHT
        jb      new_tab
        ret
.tab:
        sub     ecx,TAB_CLOSE_SIZE+5
        cmp     edx,ecx
        jb      switch_tab
        jmp     close_tab_at
.body:
        cmp     esi, [page_bottom]
        jb      .document
        cmp     byte [find_visible],0
        jne     find_click
        mov     byte [editing],0
        jmp     open_encoding_menu
.document:
        mov     byte [editing],0
        cmp     edi, RIGHT_X
        jb      .link
        jmp     scrollbar_start
.link:
        jmp     form_click
.out:
        ret

; One hit test for clicks, hover and context menus. Preserve client X/Y.
; EAX link id, RBX image, R12 control. R13D is -1 for its label, positive
; for a details summary key. A link nested inside a label takes priority.
find_page_link:
        push    rdi
        push    rsi
        xor     ebx,ebx
        xor     r12d,r12d
        xor     r13d,r13d
        cmp     edi,RIGHT_X
        jae     .no_link
        sub     esi,TOP_Y
        cmp     esi,[page_view_h]
        jae     .no_link
        add     esi,[scroll_y]
        mov     rdx,[records]
        mov     ecx,[total_glyphs]
        lea     r8,[hit_metrics]
        call    frag_at
        test    eax,eax
        js      .controls
        imul    edx,eax,RECORD_SIZE
        add     rdx,[records]
        mov     ecx,eax
        movzx   eax,word [rdx+18]
        test    eax,eax
        jnz     .done
        mov     edx,[form_label_count]
        lea     r8,[form_labels]
.label:
        test    edx,edx
        jz      .no_link
        cmp     ecx,[r8+fl_first]
        jb      .next
        cmp     ecx,[r8+fl_last]
        jb      .target
.next:
        add     r8,FL_BYTES
        dec     edx
        jmp     .label
.controls:
        mov     edi,[rsp+8]
        mov     esi,[rsp]
        sub     esi,TOP_Y
        mov     r8d,[scroll_y]
        add     esi,r8d
        lea     rdx,[form_slots]
        mov     ecx,[form_count]
        mov     r9d,[page_view_h]
        call    form_control_at
        mov     r12,rax
        test    rax,rax
        jnz     .no_link
        mov     edi,[rsp+8]
        mov     esi,[rsp]
        sub     esi,TOP_Y
        add     esi,[scroll_y]
        call    find_image_link
        test    eax,eax
        jnz     .done
        test    rbx,rbx
        jz      .done
        movzx   edx,byte [rbx+img_label]
        dec     edx
        cmp     edx,[form_label_count]
        jae     .done
        imul    edx,FL_BYTES
        lea     r8,[form_labels]
        add     r8,rdx
.target:
        mov     r13d,[r8+fl_disclosure]
        test    r13d,r13d
        jnz     .no_link
        mov     r12,[r8+fl_target]
        test    r12,r12
        jz      .no_link
        mov     r13d,-1
.no_link:
        xor     eax,eax
.done:
        pop     rsi
        pop     rdi
        ret

clear_browser_cache:
        mov     edi,3
        call    disk_cache
        call    cache_clear
        mov     byte [popup],0
        mov     edi,SYSTEM_NOTIFY
        lea     rsi,[cache_notice]
        mov     edx,cache_notice.end-cache_notice
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
reload_or_stop:
        mov     eax,[phase]
        sub     eax,RESOLVE
        cmp     eax,RECEIVING-RESOLVE
        jbe     cancel_loading
reload:
        mov     byte [cache_refresh],1
        call    remember_scroll
        jmp     load_with_cache_policy
cancel_loading:
        call    release_download
        mov     byte [asset_mode],0
        mov     byte [assets_paused],1
        mov     dword [phase],IDLE
        lea     rax,[cancelled]
        mov     [message],rax
        ret

toggle_images:
        xor     byte [images_hidden],1
        call    cache_clear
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
        cmp     byte [editing],2
        je      find_close
        mov     byte [editing], 0
        mov     byte [popup], 0
        jmp     sync_address
include 'address-edit.inc'
address_focus:
        mov     qword [form_focus],0
        call    selection_clear
        mov     dword [focus_link],0
        mov     eax,[input_len]
        mov     [cursor],eax
        mov     dword [first_col],0
        mov     byte [editing], 1
        mov     byte [select_all], 1
        ret
cancelled db 'Loading cancelled',0

browser_file_dialog:
        ; The key releases can arrive while the picker has focus.
        mov     byte [control_down],0
        mov     byte [alt_down],0
        mov     dword [shift_down],0
        jmp     open_file_dialog

address_paste:
        lea     rdi,[address]
        mov     r9d,URL_MAX
        call    box_insert
        test    eax,eax
        jz      .done
        js      .failed
        mov     qword [message],0
        mov     dword [first_col],0
        ret
.failed:
        lea     rax,[address_paste_error]
        mov     [message],rax
.done:
        ret

address_copy:
        xor     eax,eax
        jmp     address_publish
address_cut:
        mov     eax,1
address_publish:
        cmp     byte [select_all],0
        je      .done
        call    box_range
        sub     edx,ecx
        jz      .done
        push    rax
        mov     edi,SYSTEM_CLIP_PUSH
        lea     rsi,[address]
        add     rsi,rcx
        mov     r10d,CLIPBOARD_TEXT
        mov     eax,SYS_SYSTEM
        syscall
        pop     rcx
        test    rax,rax
        js      .failed
        lea     rax,[address_copied]
        mov     [message],rax
        test    ecx,ecx
        jnz     box_erase
.done:
        ret
.failed:
        lea     rax,[link_copy_failed]
        mov     [message],rax
        ret
address_copied db 'Address copied.',0
address_paste_error db 'Paste needs a single line that fits the address bar.',0

; WebView's scroll_wv uses the Box_lib runner: pressing the track centers
; the thumb, but grabbing the thumb itself must keep the pointer offset.
; ESI = client Y, R8D = thumb height, R9D = travel, ECX = document range.
scrollbar_geometry:
        mov     esi,TOP_Y
        mov     r8d,[page_view_h]
        xor     r9d,r9d
        mov     ecx,[page_height]
        cmp     ecx,[page_view_h]
        jbe     .done
        mov     eax,[page_view_h]
        imul    eax,eax
        xor     edx,edx
        div     ecx
        mov     r8d,15
        cmp     eax,r8d
        cmova   r8d,eax
        mov     r9d,[page_view_h]
        sub     r9d,r8d
        sub     ecx,[page_view_h]
        mov     eax,[scroll_y]
        mul     r9d
        div     ecx
        add     esi,eax
.done:
        ret

scrollbar_start:
        mov     [drag_y],esi
        call    scrollbar_geometry
        test    r9d,r9d
        jz      .done
        mov     byte [drag_kind],DRAG_SCROLL
        mov     eax,[drag_y]
        sub     eax,esi
        cmp     eax,r8d
        jae     .track
        mov     [scroll_grab],eax
.done:
        ret
.track:
        shr     r8d,1
        mov     [scroll_grab],r8d
        jmp     scrollbar_move

; EAX packed client position, EDX buttons. CF skips a redundant paint.
scrollbar_poll:
        cmp     eax,-1
        je      .lost
        test    dl,1
        jnz     .move
        mov     byte [drag_kind],0
        shr     eax,16
        cmp     eax,[drag_y]
        je      .lost                   ; no motion: keep exact document offset
        jmp     .update
.move:
        shr     eax,16
        cmp     eax,[drag_y]
        je      .idle
.update:
        mov     [drag_y],eax
        call    scrollbar_geometry
        test    r9d,r9d
        jnz     scrollbar_move
.lost:
        mov     byte [drag_kind],0
        clc
        ret
.idle:
        stc
        ret

scrollbar_move:
        mov     eax,[drag_y]
        sub     eax,TOP_Y
        sub     eax,[scroll_grab]
        xor     edx,edx
        test    eax,eax
        cmovs   eax,edx
        cmp     eax,r9d
        cmova   eax,r9d
        ; Round up so truncation in scrollbar_geometry paints the exact
        ; requested pixel. Keep the full product for very long pages.
        mul     ecx
        lea     ecx,[r9-1]
        add     eax,ecx
        adc     edx,0
        div     r9d
        call    set_scroll
        clc
        ret
