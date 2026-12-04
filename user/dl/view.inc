paint:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xeaeaea
        canvas_box 15,20,496,23,0x94aece
        canvas_box 16,21,494,21,0xffffff
        mov     eax, [cursor]
        mov     edx, [first_col]
        cmp     edx, eax
        cmova   edx, eax
        mov     ecx, eax
        sub     ecx, edx
        cmp     ecx, 60
        jbe     .view
        lea     edx, [rax-60]
.view:
        mov     [first_col], edx
        lea     rsi, [url]
        add     rsi, rdx
        lea     rdi, [name_view]
        mov     ecx, 60
        call    copy_bounded_text
        canvas_text 20,23,0,name_view
        cmp     dword [phase], IDLE
        jne     .progress
        mov     edi, [cursor]
        sub     edi, [first_col]
        lea     edi, [rdi*8+20]
        mov     esi, 23
        mov     edx, 1
        mov     r8d, 16
        xor     ecx, ecx
        call    fill_box
.progress:
        canvas_box 15,52,496,17,0x808080
        canvas_box 16,53,494,15,0xffffff
        mov     edx, 494
        mov     ecx, 0x74da00
        cmp     dword [phase], COMPLETE
        je      .bar
        mov     ecx, 0xf55353
        cmp     dword [phase], FAILED
        je      .bar
        cmp     dword [phase], IDLE
        je      .status
        cmp     byte [has_length], 0
        je      .status
        mov     rcx, [expected]
        test    rcx, rcx
        jz      .status
        mov     rax, [total_read]
        mov     edx, 494
        mul     rdx
        div     rcx
        mov     edx, eax
        mov     ecx, 0x297ffd
.bar:
        test    edx, edx
        jz      .status
        mov     edi, 16
        mov     esi, 53
        mov     r8d, 15
        call    fill_box
.status:
        cmp     dword [phase], RECEIVING
        jne     .message
        lea     rsi, [downloading]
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
        push    rdi
        xor     edi, edi
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        sub     rdx, [start_ticks]
        mov     r10, rdx
        test    r10, r10
        mov     ecx, 1
        cmovz   r10, rcx
        mov     rax, [total_read]
        mov     ecx, EVENT_TICKS_PER_SECOND
        mul     rcx
        div     r10
        shr     rax, 10
        pop     rdi
        call    format_decimal
        dec     rdi
        lea     rsi, [rate_end]
        mov     ecx, rate_end.end-rate_end
        rep movsb
        lea     rcx, [progress_text]
        jmp     .status_text
.message:
        mov     rcx, [message]
.status_text:
        mov     edi, 15
        mov     esi, 74
        xor     edx, edx
        call    draw_text
        cmp     dword [phase], COMPLETE
        jne     .main
        mov     edi, 15
        lea     rsi, [open_button]
        call    button
        mov     edi, 189
        lea     rsi, [dir_button]
        call    button
        mov     edi, 363
        lea     rsi, [new_button]
        call    button
        jmp     .controls
.main:
        lea     rsi, [start_button]
        mov     eax, [phase]
        sub     eax, RESOLVE
        cmp     eax, RECEIVING-RESOLVE
        ja      .idle
        lea     rsi, [cancel_button]
.idle:
        mov     edi, 189
        call    button
.controls:
        canvas_box 15,137,496,1,0xffffff
        canvas_box 15,138,496,1,0x909090
        canvas_text 15,147,0,save_label
        lea     rsi, [explicit_path]
        cmp     byte [rsi], 0
        jne     .path
        lea     rsi, [save_dir]
.path:
        lea     rdi, [path_view]
        mov     ecx, 47
        call    copy_bounded_text
        canvas_text 123,147,0,path_view
        canvas_box 15,173,14,14,0x808080
        canvas_box 16,174,12,12,0xffffff
        cmp     byte [autoclose], 0
        je      .label
        canvas_text 18,171,0,check_text
.label:
        canvas_text 35,171,0,auto_label
        jmp     present_canvas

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
