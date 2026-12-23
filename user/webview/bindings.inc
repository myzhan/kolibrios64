; Native handlers may use every general register. Preserve the SysV
; nonvolatile set and translate legacy input registers and status flags.
WV_NATIVE = 0
WV_FIRST = 1             ; EDI -> EAX
WV_PAIR = WV_FIRST+2     ; also ESI -> EDX
WV_DRAG = WV_PAIR+4      ; return !CF
WV_CHANGED = WV_FIRST+8  ; return !ZF
WV_URLMODE = 16

macro wv_bind entry, target, mode
        entry:
        push    rbp
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        sub     rsp,8
        if mode and 2
                mov     edx,esi
                mov     eax,edi
        else if mode and 1
                mov     eax,edi
        else if mode = WV_URLMODE
                mov     edx,esi
                mov     rsi,rdi
        end if
        call    target
        if mode = WV_CHANGED
                setne   al
                movzx   eax,al
        else if mode = WV_DRAG
                setnc   al
                movzx   eax,al
        end if
        add     rsp,8
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        pop     rbp
        ret
end macro

wv_bind wv_load_settings, load_settings, WV_NATIVE
wv_bind wv_initialize_view, initialize_view, WV_NATIVE
wv_bind wv_cache_clear, cache_clear, WV_NATIVE
wv_bind wv_remember_scroll, remember_scroll, WV_NATIVE
wv_bind wv_load_with_cache_policy, load_with_cache_policy, WV_NATIVE
wv_bind wv_release_download, release_download, WV_NATIVE
wv_bind wv_notify_cache_clear, notify_cache_clear, WV_NATIVE
wv_bind wv_persist_page_font, persist_page_font, WV_NATIVE
wv_bind wv_layout_document, layout_document, WV_NATIVE
wv_bind wv_open_file_dialog, open_file_dialog, WV_NATIVE
wv_bind wv_selection_clear, selection_clear, WV_NATIVE
wv_bind wv_sync_address, sync_address, WV_NATIVE
wv_bind wv_find_rebuild, find_rebuild, WV_NATIVE
wv_bind wv_history_back, history_back, WV_NATIVE
wv_bind wv_history_forward, history_forward, WV_NATIVE
wv_bind wv_find_reset, find_reset, WV_NATIVE
wv_bind wv_open_browser_settings, open_browser_settings, WV_NATIVE
wv_bind wv_encode_search, encode_search, WV_NATIVE
wv_bind wv_new_tab, new_tab, WV_NATIVE
wv_bind wv_new_browser_window, new_browser_window, WV_NATIVE
wv_bind wv_open_download_manager, open_download_manager, WV_NATIVE
wv_bind wv_show_history, show_history, WV_NATIVE
wv_bind wv_view_source, view_source, WV_NATIVE
wv_bind wv_close_tab, close_tab, WV_NATIVE
wv_bind wv_address_focus, address_focus, WV_NATIVE
wv_bind wv_edit_source, edit_source, WV_NATIVE
wv_bind wv_find_select, find_select, WV_NATIVE
wv_bind wv_find_scroll, find_scroll, WV_NATIVE
wv_bind wv_selection_all, selection_all, WV_NATIVE
wv_bind wv_selection_copy, selection_copy, WV_NATIVE
wv_bind wv_address_copy, address_copy, WV_NATIVE
wv_bind wv_address_cut, address_cut, WV_NATIVE
wv_bind wv_address_paste, address_paste, WV_NATIVE
wv_bind wv_find_all, find_all, WV_NATIVE
wv_bind wv_open_netsurf, open_netsurf, WV_NATIVE
wv_bind wv_open_downloads_folder, open_downloads_folder, WV_NATIVE
wv_bind wv_open_encoding_menu, open_encoding_menu, WV_NATIVE
wv_bind wv_pump_images, pump_images, WV_NATIVE
wv_bind wv_paint, paint, WV_NATIVE
wv_bind wv_receive_launch, receive_launch, WV_NATIVE
wv_bind wv_advance_download, advance_download, WV_NATIVE
wv_bind wv_display_document, display_document, WV_NATIVE
wv_bind wv_browser_launch, browser_launch, WV_NATIVE
wv_bind wv_history_prepare, history_prepare, WV_NATIVE
wv_bind wv_disk_cache, disk_cache, WV_NATIVE
wv_bind wv_navigate_with_mode, navigate_with_mode, WV_URLMODE
wv_bind wv_poll_file_dialog, poll_file_dialog, WV_NATIVE
wv_bind wv_clear_hover, clear_hover, WV_CHANGED
wv_bind wv_refresh_hover, refresh_hover, WV_CHANGED
wv_bind wv_context_hover, context_hover, WV_CHANGED
wv_bind wv_selection_poll, selection_poll, WV_PAIR
wv_bind wv_link_at, find_page_link, WV_NATIVE
wv_bind wv_image_link_y, image_link_y, WV_NATIVE
wv_bind wv_open_alternate, open_alternate, WV_PAIR
wv_bind wv_box_drag, box_drag, WV_DRAG
wv_bind wv_scrollbar_poll, scrollbar_poll, WV_DRAG
wv_bind wv_set_scroll, set_scroll, WV_FIRST
wv_bind wv_switch_tab, switch_tab, WV_FIRST
wv_bind wv_close_tab_at, close_tab_at, WV_FIRST
wv_bind wv_open_link, open_link, WV_FIRST
wv_bind wv_line_height, browser_line_height, WV_NATIVE
wv_bind wv_auxiliary_click, auxiliary_click, WV_NATIVE
wv_bind wv_address_click, address_click, WV_NATIVE
wv_bind wv_selection_menu_click, selection_menu_click, WV_NATIVE
wv_bind wv_link_menu_click, link_menu_click, WV_NATIVE
wv_bind wv_encoding_menu_click, encoding_menu_click, WV_NATIVE
wv_bind wv_find_position, find_position, WV_NATIVE
wv_bind wv_scrollbar_start, scrollbar_start, WV_NATIVE
wv_bind wv_form_click, form_click, WV_NATIVE
wv_bind wv_selection_menu_key, selection_menu_key, WV_PAIR
wv_bind wv_link_menu_key, link_menu_key, WV_PAIR
wv_bind wv_form_key, form_key, WV_PAIR
wv_bind wv_find_edit, find_edit, WV_PAIR
wv_bind wv_find_publish, find_publish, WV_PAIR
wv_bind wv_box_key, box_key, WV_PAIR

load_settings:
        call    load_http_proxy
        jmp     load_browser_settings

browser_line_height:
        xor     r8d,r8d
        call    page_font_size
        mov     eax,r9d
        ret

pass_browser_key:
        mov     byte [key_fallback],1
        ret

wait_browser:
        mov     eax,SYS_WAIT_EVENT
        syscall
        ret

read_browser_key:
        mov     edi,SYSTEM_READ_KEY_EVENT
        mov     eax,SYS_SYSTEM
        syscall
        movzx   r9d,r9b
        shl     r9,48
        movzx   edx,dx
        shl     rdx,32
        or      rdx,r9
        mov     eax,eax
        or      rax,rdx
        ret

read_side:
        mov     edi,SYSTEM_POINTER_EXT
        mov     eax,SYS_SYSTEM
        syscall
        and     eax,edx
        and     eax,POINTER_BUTTON_SIDE or POINTER_BUTTON_EXTRA
        ret

; Focus changes can keep a key release in a different window.
read_click_modifiers:
        mov     edi,SYSTEM_INPUT_ACTIVITY
        mov     eax,SYS_SYSTEM
        syscall
        mov     eax,edx
        ret

read_pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        jmp     pack_pointer
read_wheel:
        mov     edi,SYSTEM_POINTER_SCROLL
        mov     eax,SYS_SYSTEM
        syscall
pack_pointer:
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret
