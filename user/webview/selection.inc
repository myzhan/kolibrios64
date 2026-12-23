; Selection boundaries are pointers between layout records. The same
; half-open span drives highlighting, forward/backward drags and copying.
selection_clear:
        mov     byte [drag_kind],0
        mov     qword [select_begin],0
        mov     qword [select_end],0
        ret

selection_all:
        mov     byte [drag_kind],0
        mov     dword [focus_link],0
        mov     rax,[records]
        mov     [select_begin],rax
        imul    ecx,[total_glyphs],RECORD_SIZE
        add     rax,rcx
        mov     [select_end],rax
        ret

selection_start:
        call    selection_clear
        mov     dword [focus_link],0
        mov     [select_link],eax
        mov     [drag_x],edi
        mov     [drag_y],esi
        mov     byte [drag_kind],DRAG_SELECTION
        call    selection_locate
        mov     [select_anchor],rax
        ret

; EAX packed client coordinates, EDX live buttons. Only poll during
; a drag. Return the link id only after an unmodified selection gesture
; ends over the original link. WebView.cmm chooses its destination.
selection_poll:
        cmp     eax,-1
        je      .stop
        movzx   edi,ax
        shr     eax,16
        mov     esi,eax
        test    dl,1
        jz      .position
        mov     eax,[scroll_y]
        cmp     esi,TOP_Y
        jb      .up
        cmp     esi,[page_bottom]
        jb      .position
        add     eax,8
        jmp     .scroll
.up:
        sub     eax,8
.scroll:
        push    rdx
        call    set_scroll
        pop     rdx
        jmp     .move
.position:
        cmp     edi,[drag_x]
        jne     .move
        cmp     esi,[drag_y]
        jne     .move
        test    dl,1
        jz      .release
        jmp     .done
.move:
        mov     [drag_x],edi
        mov     [drag_y],esi
        push    rdx
        push    rdi
        push    rsi
        call    selection_locate
        mov     rcx,[select_anchor]
        cmp     rax,rcx
        je      .store
        mov     dword [select_link],0
        ja      .store
        xchg    rax,rcx
.store:
        mov     [select_begin],rcx
        mov     [select_end],rax
        pop     rsi
        pop     rdi
        pop     rdx
        test    dl,1
        jnz     .done
.release:
        mov     byte [drag_kind],0
        cmp     dword [select_link],0
        je      .done
        call    find_page_link
        cmp     eax,[select_link]
        je      .clicked
.stop:
        mov     byte [drag_kind],0
.done:
        xor     eax,eax
.clicked:
        ret

selection_copy:
        mov     rdi,[select_end]
        sub     rdi,[select_begin]
        jbe     .done
        ; At most one newline and three UTF-8 bytes per BMP glyph.
        mov     rax,rdi
        xor     edx,edx
        mov     ecx,RECORD_SIZE/4
        div     rcx
        lea     rdi,[rax+WEBVIEW_HEAP_BYTES]
        call    k64_image_resize
        test    rax,rax
        js      .failed
        lea     rdi,[rax+WEBVIEW_HEAP_BYTES]
        push    rdi
        mov     rsi,[select_begin]
        mov     rcx,[select_end]
        call    selection_encode
        pop     rsi
        mov     rdx,rdi
        sub     rdx,rsi
        jz      .shrink
        mov     edi,SYSTEM_CLIP_PUSH
        mov     r10d,CLIPBOARD_TEXT
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .error
        lea     rax,[copied_text]
        jmp     .message
.error:
        lea     rax,[link_copy_failed]
.message:
        mov     [message],rax
.shrink:
        mov     edi,WEBVIEW_HEAP_BYTES
        jmp     k64_image_resize
.failed:
        lea     rax,[link_copy_failed]
        mov     [message],rax
.done:
        ret
copied_text db 'Selection copied.',0

selection_menu:
        mov     eax,RIGHT_X-148
        cmp     edi,eax
        cmova   edi,eax
        mov     [selection_x],edi
        mov     eax,[page_bottom]
        sub     eax,24
        cmp     esi,eax
        cmova   esi,eax
        mov     [selection_y],esi
        mov     byte [popup],4
        ret
selection_menu_click:
        mov     byte [popup],0
        sub     edi,[selection_x]
        cmp     edi,148
        jae     .out
        sub     esi,[selection_y]
        cmp     esi,24
        jb      selection_copy
.out:
        ret
selection_menu_key:
        mov     byte [popup],0
        cmp     dl,0x1c
        je      selection_copy
        cmp     byte [control_down],0
        je      .done
        cmp     dl,0x2e
        je      selection_copy
.done:
        ret
paint_selection_menu:
        canvas_box [selection_x],[selection_y],148,24,0x555555
        mov     edi,[selection_x]
        mov     esi,[selection_y]
        inc     edi
        inc     esi
        canvas_box edi,esi,146,22,0xc8def7
        mov     edi,[selection_x]
        mov     esi,[selection_y]
        add     edi,8
        add     esi,4
        canvas_text edi,esi,0,selection_label
        jmp     present_canvas
selection_label db 'Copy      Ctrl+C',0
