; Keyboard and toolbar dispatch live in webview.cmm.
open_downloads_folder:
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

open_netsurf:
        lea     rsi,[.netsurf]
        lea     rdx,[doc_url]
        jmp     launch_webview_tool
.netsurf db '/PROGRAMS/NETSURF.BIN',0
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

notify_cache_clear:
        mov     edi,SYSTEM_NOTIFY
        lea     rsi,[cache_notice]
        mov     edx,cache_notice.end-cache_notice
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        ret

new_browser_window:
        lea     rsi,[browser_program]
        jmp     launch_browser_tool
open_download_manager:
        lea     rsi,[link_downloader]
launch_browser_tool:
        xor     edx,edx
        jmp     launch_webview_tool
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

; Clipboard operations share the native UTF-8 field selection.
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
