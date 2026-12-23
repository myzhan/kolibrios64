; Store a resolved link since image arrivals can rebuild the layout while
; the menu is open. The actions never depend on the old layout indices.
auxiliary_click:
        mov     byte [popup],0
        test    edx,POLL_MIDDLE_PRESS
        jz      .page
        cmp     esi,TAB_Y
        jb      .page
        cmp     esi,TOP_Y
        jae     .page
        mov     eax,edi
        xor     edx,edx
        mov     ecx,[tab_width]
        div     ecx
        jmp     close_tab_at
.page:
        cmp     esi,TOP_Y
        jb      .done
        cmp     esi,[page_bottom]
        jae     .done
        cmp     edi,RIGHT_X
        jae     .done
        push    rdx
        call    find_page_link
        pop     rdx
        ; As in WebView.c, links take priority over a selection. A right
        ; click elsewhere offers Copy, image actions or the page menu.
        test    eax,eax
        jnz     .link
        test    edx,POLL_RIGHT_PRESS
        jz      .done
        mov     rcx,[select_begin]
        cmp     rcx,[select_end]
        jne     selection_menu
        test    rbx,rbx
        jnz     .link
        mov     byte [context_kind],CONTEXT_PAGE
        mov     dword [link_menu_rows],4
        mov     ecx,esi
        jmp     .position
.done:
        ret
.link:
        push    rdx
        push    rdi
        push    rsi
        mov     byte [context_kind],CONTEXT_LINK
        mov     dword [link_menu_rows],LINK_MENU_ROWS
        test    eax,eax
        jnz     .read_link
        mov     esi,[rbx+img_tag]
        mov     ecx,[rbx+img_src_len]
        mov     eax,[raw_size]
        sub     eax,esi
        jc      .invalid
        cmp     ecx,eax
        ja      .invalid
        cmp     ecx,URL_MAX
        ja      .invalid
        add     rsi,[raw]
        lea     rdi,[reference]
        mov     eax,URL_MAX
        call    decode_attribute_text
        test    eax,eax
        jle     .invalid
        lea     rsi,[reference]
        ; Inline data has no external file to open or download.
        mov     eax,[rsi]
        or      eax,0x20202020
        cmp     eax,'data'
        jne     .image
        cmp     byte [rsi+4],':'
        je      .invalid
.image:
        mov     byte [context_kind],CONTEXT_IMAGE
        mov     dword [link_menu_rows],3
        jmp     .resolve
.read_link:
        call    read_link_reference
        jc      .invalid
.resolve:
        call    resolve_link_target
        jc      .invalid
        pop     rcx
        pop     rdi
        pop     rdx
        push    rdi
        push    rcx
        call    link_http_scheme
        cmp     eax,2
        jne     .ordinary
        cmp     byte [proxy_address],0
        setne   [link_menu_http]
        jmp     .target
.ordinary:
        cmp     eax,1
        sete    [link_menu_http]
.target:
        lea     rdi,[link_menu_target]
        mov     ecx,URL_MAX
        call    copy_bounded_text
        mov     [link_menu_length],eax
        pop     rcx
        pop     rdi
.position:
        mov     eax,CLIENT_W-LINK_MENU_W
        cmp     edi,eax
        cmova   edi,eax
        mov     [link_menu_x],edi
        imul    edx,[link_menu_rows],LINK_MENU_ROW
        mov     eax,[page_bottom]
        sub     eax,2
        sub     eax,edx
        cmp     ecx,eax
        cmova   ecx,eax
        mov     [link_menu_y],ecx
        mov     dword [link_menu_selection],0
        mov     dword [focus_link],0
        mov     byte [editing],0
        mov     byte [popup],3
        ret
.invalid:
        add     rsp,24
        ret

; EAX one-based link id, EDX context action (0 tab, 1 window).
; Share the context menu's absolute URL, Guide action checks, tab limit
; and full-length URL fallback with pointer and keyboard shortcuts.
open_alternate:
        push    rdx
        call    read_link_reference
        jc      .invalid
        call    resolve_link_target
        jc      .invalid
        lea     rdi,[link_menu_target]
        mov     ecx,URL_MAX
        call    copy_bounded_text
        mov     [link_menu_length],eax
        mov     byte [context_kind],CONTEXT_LINK
        pop     rax
        jmp     link_menu_action
.invalid:
        pop     rdx
        ret

; A linked image can be the entire anchor and have no text record.
image_link_y:
        lea     rsi,[images]
        mov     ecx,[img_count]
.next:
        test    ecx,ecx
        jz      .missing
        cmp     [rsi+img_link],edi
        jne     .skip
        cmp     dword [rsi+img_view_h],0
        je      .skip
        mov     eax,[rsi+img_y]
        ret
.skip:
        add     rsi,IMG_BYTES
        dec     ecx
        jmp     .next
.missing:
        mov     eax,-1
        ret

open_target_tab:
        push    rsi
        call    allocate_tab
        pop     rsi
        jnc     navigate
        ret

; Only pointer events update the highlighted row. A repaint must not
; undo a keyboard selection while the mouse stays still.
context_hover:
        movzx   edi,ax
        shr     eax,16
        mov     esi,eax
        call    context_row
        jc      .outside
        cmp     eax,[link_menu_selection]
        mov     [link_menu_selection],eax
        ret
.outside:
        xor     eax,eax
        ret

link_menu_click:
        mov     byte [popup],0
        call    context_row
        jnc     link_menu_action
        ret

context_row:
        sub     edi,[link_menu_x]
        dec     edi
        cmp     edi,LINK_MENU_W-2
        jae     .outside
        sub     esi,[link_menu_y]
        dec     esi
        imul    eax,[link_menu_rows],LINK_MENU_ROW
        cmp     esi,eax
        jae     .outside
        mov     eax,esi
        xor     edx,edx
        mov     ecx,LINK_MENU_ROW
        div     ecx
        clc
        ret
.outside:
        stc
        ret

link_menu_key:
        cmp     dl,1
        je      .dismiss
        cmp     byte [context_kind],CONTEXT_PAGE
        jne     .navigate
        cmp     dl,0x3c
        je      .shortcut
        cmp     byte [control_down],0
        je      .navigate
        cmp     dl,0x4b
        je      .shortcut
        cmp     dl,0x4d
        je      .shortcut
        cmp     dl,0x16
        jne     .navigate
.shortcut:
        mov     byte [popup],0
        jmp     pass_browser_key
.navigate:
        mov     eax,[link_menu_selection]
        cmp     dl,0x1c
        je      link_menu_action
        cmp     dl,0x48
        je      .up
        cmp     dl,0x50
        jne     .done
        inc     eax
        jmp     .select
.up:
        dec     eax
.select:
        cmp     eax,[link_menu_rows]
        jb      .store
        test    eax,eax
        mov     eax,0
        jns     .store
        mov     eax,[link_menu_rows]
        dec     eax
.store:
        mov     [link_menu_selection],eax
.done:
        ret
.dismiss:
        mov     byte [popup],0
        ret

link_menu_action:
        mov     byte [popup],0
        cmp     byte [context_kind],CONTEXT_PAGE
        jne     .target
        test    eax,eax
        jz      history_back
        cmp     eax,1
        je      history_forward
        cmp     eax,2
        je      view_source
        jmp     edit_source
.target:
        lea     rsi,[link_menu_target]
        cmp     byte [context_kind],CONTEXT_LINK
        je      .link
        cmp     eax,2
        je      .copy
        cmp     byte [link_menu_http],0
        jne     .image_download
        test    eax,eax
        jnz     .download_type
        call    link_http_scheme
        test    eax,eax
        jnz     .download_type
        call    local_image_path
        jc      .download_type
        lea     rdx,[img_path]
        lea     rsi,[image_viewer]
        jmp     .spawn
.image_download:
        mov     [link_menu_selection],eax
        jmp     .download
.link:
        cmp     eax,1
        ja      .normal
        call    guide_action
        jc      .done
.normal:
        test    eax,eax
        jz      open_target_tab
        cmp     eax,1
        je      .window
        cmp     eax,2
        je      .copy
        cmp     byte [link_menu_http],0
        je      .download_type
.download:
        call    download_link_argument
        jc      .argument_limit
        lea     rsi,[link_downloader]
        lea     rdx,[link_spawn_target]
        jmp     .spawn
.window:
        cmp     dword [link_menu_length],URL_MAX-5
        ja      .full_url
        lea     rdi,[link_spawn_target]
        mov     dword [rdi],'-new'
        mov     byte [rdi+4],' '
        add     rdi,5
        mov     ecx,URL_MAX-5
        call    copy_bounded_text
        lea     rsi,[link_spawn_target]
.full_url:
        ; IPC_JOIN_EXTERNAL also recognizes a child of this browser
        ; when the URL leaves no room for the "-new " prefix.
        mov     rdx,rsi
        lea     rsi,[link_browser]
.spawn:
        xor     edi,edi
        mov     eax,10                  ; process spawn
        syscall
        test    rax,rax
        jns     .done
        lea     rax,[link_launch_failed]
        jmp     .message
.copy:
        mov     edx,[link_menu_length]
        mov     edi,SYSTEM_CLIP_PUSH
        mov     r10d,CLIPBOARD_TEXT
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .clipboard_error
        lea     rax,[link_copied]
        jmp     .message
.clipboard_error:
        lea     rax,[link_copy_failed]
        jmp     .message
.download_type:
        lea     rax,[link_download_type]
        jmp     .message
.argument_limit:
        lea     rax,[link_argument_limit]
.message:
        mov     [message],rax
.done:
        ret

; DL treats a literal vertical bar as the start of its output-path argument.
; Send only a request URL and keep it within the downloader's URL capacity.
download_link_argument:
        lea     rdi,[link_spawn_target]
        mov     ecx,URL_MAX
        cmp     byte [context_kind],CONTEXT_LINK
        je      .next
        mov     eax,'-ei '
        cmp     dword [link_menu_selection],0
        je      .flag
        mov     eax,'-es '
.flag:
        stosd
        sub     ecx,4
.next:
        lodsb
        test    al,al
        jz      .done
        cmp     al,'#'
        je      .done
        test    ecx,ecx
        jz      .full
        cmp     al,'|'
        je      .pipe
        cmp     al,' '
        je      .space
        stosb
        dec     ecx
        jmp     .next
.pipe:
        mov     eax,'%7C'
        jmp     .escape
.space:
        mov     eax,'%20'
.escape:
        cmp     ecx,3
        jb      .full
        stosw
        shr     eax,16
        stosb
        sub     ecx,3
        jmp     .next
.done:
        mov     byte [rdi],0
        clc
        ret
.full:
        stc
        ret

paint_link_menu:
        mov     edi,[link_menu_x]
        mov     esi,[link_menu_y]
        mov     edx,LINK_MENU_W
        imul    r8d,[link_menu_rows],LINK_MENU_ROW
        add     r8d,2
        mov     ecx,0x555555
        call    fill_box
        xor     r12d,r12d
.row:
        mov     edi,[link_menu_x]
        inc     edi
        imul    esi,r12d,LINK_MENU_ROW
        add     esi,[link_menu_y]
        inc     esi
        mov     edx,LINK_MENU_W-2
        mov     r8d,LINK_MENU_ROW
        mov     ecx,0xf2f2f2
        cmp     [link_menu_selection],r12d
        jne     .background
        mov     ecx,0xc8def7
.background:
        call    fill_box
        mov     edi,[link_menu_x]
        add     edi,8
        imul    esi,r12d,LINK_MENU_ROW
        add     esi,[link_menu_y]
        add     esi,3
        xor     edx,edx
        cmp     byte [context_kind],CONTEXT_PAGE
        je      .page
        mov     eax,[link_menu_rows]
        sub     eax,1
        cmp     byte [context_kind],CONTEXT_LINK
        je      .check
        dec     eax
.check:
        cmp     r12d,eax
        jne     .label
        cmp     byte [link_menu_http],0
        jne     .label
        mov     edx,0x707070
.label:
        lea     rcx,[link_menu_labels]
        cmp     byte [context_kind],CONTEXT_LINK
        je      .text
        lea     rcx,[image_menu_labels]
        jmp     .text
.page:
        lea     rcx,[page_menu_labels]
.text:
        mov     rcx,[rcx+r12*8]
        call    draw_text
        cmp     byte [context_kind],CONTEXT_PAGE
        jne     .next
        mov     edi,[link_menu_x]
        add     edi,LINK_MENU_W-8-6*8
        imul    esi,r12d,LINK_MENU_ROW
        add     esi,[link_menu_y]
        add     esi,3
        xor     edx,edx
        lea     rcx,[page_menu_keys]
        mov     rcx,[rcx+r12*8]
        call    draw_text
        cmp     r12d,1
        jne     .next
        mov     edi,[link_menu_x]
        add     edi,4
        mov     esi,[link_menu_y]
        add     esi,LINK_MENU_ROW*2
        mov     edx,LINK_MENU_W-8
        mov     r8d,1
        mov     ecx,0xaaaaaa
        call    fill_box
.next:
        inc     r12d
        cmp     r12d,[link_menu_rows]
        jb      .row
        jmp     present_canvas

page_menu_labels dq page_back,page_forward,page_view,page_edit
page_menu_keys dq page_back_key,page_forward_key,page_view_key,page_edit_key
page_back db 'Back',0
page_forward db 'Forward',0
page_view db 'View source',0
page_edit db 'Edit source',0
page_back_key db 'Ctrl+<',0
page_forward_key db 'Ctrl+>',0
page_view_key db 'Ctrl+U',0
page_edit_key db '    F2',0

image_menu_labels dq image_open_label,image_save_label,image_copy_label
image_open_label db 'Open image',0
image_save_label db 'Save image',0
image_copy_label db 'Copy image address',0
image_viewer db '/PROGRAMS/KIV.BIN',0
link_menu_labels dq link_new_tab,link_new_window,link_copy,link_download
link_new_tab db 'Open in new tab',0
link_new_window db 'Open in new window',0
link_copy db 'Copy link address',0
link_download db 'Download link',0
link_browser db '/PROGRAMS/WEBVIEW.BIN',0
link_downloader db '/PROGRAMS/DL.BIN',0
link_copied db 'Link copied.',0
link_copy_failed db 'Cannot copy link.',0
link_download_type db 'Downloads require an HTTP link.',0
link_argument_limit db 'Download address exceeds the URL limit.',0
link_launch_failed db 'Cannot open link in another app.',0
link_tab_limit db 'All tabs are in use.',0
