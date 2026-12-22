paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xeaeaea
        canvas_box 15,20,496,23,0x94aece
        canvas_box 16,21,494,21,0xffffff
        lea     rdi,[url]
        mov     edx,60
        http_paint_field 20,23,IDLE
        canvas_box 15,52,496,17,0x808080
        canvas_box 16,53,494,15,0xffffff
        ret

dl_bind dl_box, fill_box, native
dl_bind dl_text, draw_text, native
dl_bind dl_button, button, native
dl_bind dl_path, paint_path, native
dl_bind dl_present, present_canvas, native
dl_bind dl_format_progress, format_progress, native

assert EVENT_TICKS_PER_SECOND = 100
dl_ticks:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     rax,rdx
        ret

; Unsigned value * factor / divisor, keeping the full 128-bit product.
dl_scale:
        mov     rcx,rdx
        mov     rax,rdi
        mul     rsi
        div     rcx
        ret

; RDI = KB/s, RSI = prefix. Both decimal fields fit in progress_text[96].
format_progress:
        push    rdi
        lea     rdi, [progress_text]
        mov     ecx, 15
        call    copy_bounded_text
        add     rdi, rax
        mov     al, ' '
        stosb
        mov     rax, [total_read]
        call    format_decimal
        dec     rdi
        lea     rsi, [rate_sep]
        mov     ecx, rate_sep.end-rate_sep
        rep movsb
        pop     rax
        call    format_decimal
        dec     rdi
        lea     rsi, [rate_end]
        mov     ecx, rate_end.end-rate_end
        rep movsb
        ret

paint_path:
        mov     rcx,rdi
        mov     eax,47
        call    path_display_tail
        mov     edi,123
        mov     esi,147
        xor     edx,edx
        jmp     draw_text

; EDI x, RSI NUL-terminated label. Center the text in the original 148px button.
button:
        push    rdi
        push    rsi
        mov     esi, 102
        mov     edx, 148
        mov     r8d, 24
        mov     ecx, 0xc8c8c8
        call    fill_box
        pop     rcx
        mov     rdi, rcx
        xor     eax, eax
        push    rcx
        mov     ecx, 32
        repne scasb
        mov     eax, 31
        sub     eax, ecx
        shl     eax, 2
        pop     rcx
        pop     rdi
        add     edi, 74
        sub     edi, eax
        mov     esi, 106
        xor     edx, edx
        jmp     draw_text
speed_done db 'Received',0
speed_button db 'Start test',0
speed_hint db 'Network speed test. No file is saved.',0
speed_keys db 'Enter: run again    N: new URL    Esc: cancel or close',0
save_label db 'Download to:',0
auto_label db 'Close this window when download completes',0
start_button db 'Download',0
cancel_button db 'Cancel',0
open_button db 'Open file',0
dir_button db 'Show in folder',0
new_button db 'New download',0
check_text db 'x',0
rate_sep db ' bytes ('
.end:
rate_end db ' KB/s)',0
.end:
