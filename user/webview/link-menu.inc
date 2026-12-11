; Store a resolved link since image arrivals can rebuild the layout while
; the menu is open. The actions never depend on the old layout indices.
auxiliary_click:
        mov     byte [popup],0
        push    rdx
        push    rdi
        push    rsi
        call    find_page_link
        call    read_link_reference
        jc      .invalid
        call    resolve_link_target
        jc      .invalid
        pop     rcx
        pop     rdi
        pop     rdx
        test    edx,POLL_MIDDLE_PRESS
        jnz     open_target_tab
        mov     eax,CLIENT_W-LINK_MENU_W
        cmp     edi,eax
        cmova   edi,eax
        mov     [link_menu_x],edi
        mov     eax,BOTTOM_Y-LINK_MENU_H
        cmp     ecx,eax
        cmova   ecx,eax
        mov     [link_menu_y],ecx
        call    link_http_scheme
        cmp     eax,1
        sete    [link_menu_http]
        lea     rdi,[link_menu_target]
        mov     ecx,URL_MAX
        call    copy_bounded_text
        mov     [link_menu_length],eax
        mov     dword [link_menu_selection],0
        mov     dword [focus_link],0
        mov     byte [editing],0
        mov     byte [popup],3
        ret
.invalid:
        add     rsp,24
        ret

open_target_tab:
        push    rsi
        call    allocate_tab
        pop     rsi
        jnc     navigate
        lea     rax,[link_tab_limit]
        mov     [message],rax
        ret

link_menu_click:
        mov     byte [popup],0
        sub     edi,[link_menu_x]
        cmp     edi,LINK_MENU_W
        jae     .done
        sub     esi,[link_menu_y]
        dec     esi
        cmp     esi,LINK_MENU_ROW*LINK_MENU_ROWS
        jae     .done
        mov     eax,esi
        xor     edx,edx
        mov     ecx,LINK_MENU_ROW
        div     ecx
        jmp     link_menu_action
.done:
        ret

link_menu_key:
        cmp     dl,1
        je      .dismiss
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
        and     eax,LINK_MENU_ROWS-1
        mov     [link_menu_selection],eax
.done:
        ret
.dismiss:
        mov     byte [popup],0
        ret

link_menu_action:
        mov     byte [popup],0
        lea     rsi,[link_menu_target]
        test    eax,eax
        jz      open_target_tab
        cmp     eax,1
        je      .window
        cmp     eax,2
        je      .copy
        cmp     byte [link_menu_http],0
        je      .download_type
        call    download_link_argument
        jc      .argument_limit
        lea     rsi,[link_downloader]
        lea     rdx,[link_spawn_target]
        jmp     .spawn
.window:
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
        mov     r8d,LINK_MENU_H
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
        cmp     r12d,3
        jne     .label
        cmp     byte [link_menu_http],0
        jne     .label
        mov     edx,0x707070
.label:
        lea     rcx,[link_menu_labels]
        mov     rcx,[rcx+r12*8]
        call    draw_text
        inc     r12d
        cmp     r12d,LINK_MENU_ROWS
        jb      .row
        jmp     present_canvas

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
