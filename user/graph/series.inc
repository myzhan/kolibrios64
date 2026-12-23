; Each series uses the same coordinate system. Compile and sample one at
; a time, keeping only screen-space columns for subsequent repaints.
load_series:
        mov     dword [series_count], 0
        mov     rax, [file_end]
        push    rax
.next:
        call    skip_space
        cmp     rsi, [file_end]
        jae     .done
        cmp     byte [rsi], ';'
        jne     .start
        inc     rsi
        jmp     .next
.start:
        cmp     dword [series_count], SERIES_MAX
        jae     .bad
        mov     rdi, rsi
.scan:
        cmp     rdi, [file_end]
        jae     .parse
        cmp     byte [rdi], ';'
        je      .parse
        inc     rdi
        jmp     .scan
.parse:
        mov     [file_end], rdi
        mov     dword [num_ops], 0
        mov     dword [num_points], 0
        call    read_series
        jc      .bad
        call    sample_plot
        inc     dword [series_count]
        mov     rsi, [file_end]
        mov     rax, [rsp]
        mov     [file_end], rax
        jmp     .next
.done:
        cmp     dword [series_count], 0
        je      .bad
        imul    eax, [series_count], (PLOT_R-PLOT_L+1)*4
        lea     rdi, [samples]
        add     rax, rdi
        mov     [series_end], rax
        pop     rax
        clc
        ret
.bad:
        pop     qword [file_end]
        stc
        ret

; Append to the 63-byte native title, preserving a complete count if it fits.
append_details:
        lea     rdi, [title_buf+8]
        add     rdi, rax
        cmp     eax, 26
        ja      .return
        mov     r9d, [series_count]
        lea     rsi, [function_count]
        cmp     r9d, 1
        jne     .count
        cmp     dword [plot_kind], 2
        je      .formula
        mov     r9d, [num_points]
        lea     rsi, [point_count]
.count:
        mov     ecx, 22
        call    copy_bounded_text
        add     rdi, rax
        mov     eax, r9d
        call    format_decimal
        mov     word [rdi-1], '.'
        jmp     .length
.formula:
        lea     rsi, [function_text]
        mov     ecx, 20
        call    copy_bounded_text
        add     rdi, rax
        mov     rsi, [expr_ptr]
        lea     rdx, [title_buf+63]
.char:
        cmp     rdi, rdx
        jae     .end
        lodsb
        cmp     al, 32
        jb      .end
        cmp     al, ';'
        je      .end
        stosb
        jmp     .char
.end:
        mov     byte [rdi], 0
        inc     rdi
.length:
        lea     rax, [title_buf+9]
        sub     rdi, rax
        mov     eax, edi
.return:
        ret

show_help:
        canvas_box 0,0,CLIENT_W,CLIENT_H,0xffffff
        canvas_text 16,24,0,usage
        canvas_text 16,56,0,description
        canvas_text 16,88,0,option
        canvas_text 16,120,0,example
        call    present_canvas
.wait:
        mov     eax, SYS_WAIT_EVENT
        mov     edi, EVENT_KEY
        mov     rsi, EVENT_FOREVER
        syscall
        test    eax, EVENT_KEY
        jz      .wait
        mov     eax, SYS_READ_KEY
        syscall
        test    dl, 0x80
        jnz     .wait
        jmp     quit

function_count db '. Functions loaded: ',0
point_count db '. Number of points: ',0
function_text db '. Function y=',0
usage db 'Usage: graph [OPTION] [FILENAME]',0
description db 'Draw functions and point lists from a file.',0
option db '-h, --help    Show help. Press a key to close.',0
example db 'Example: -2 2 -3 4  =x^2-1; =x; -2 1 2 -1',0

; Shell sort by X. Move both coordinates together, in 16-byte records.
sort_points:
        lea     rdi, [points]
        mov     ecx, [num_points]
        shl     ecx, 4
        mov     edx, ecx
.gap:
        shr     edx, 1
        and     edx, -16
        jz      .done
        mov     r8d, edx
.next:
        movupd  xmm0, [rdi+r8]
        mov     eax, r8d
.shift:
        cmp     eax, edx
        jb      .insert
        mov     r9d, eax
        sub     r9d, edx
        movupd  xmm1, [rdi+r9]
        ucomisd xmm0, xmm1
        jae     .insert
        movupd  [rdi+rax], xmm1
        mov     eax, r9d
        jmp     .shift
.insert:
        movupd  [rdi+rax], xmm0
        add     r8d, 16
        cmp     r8d, ecx
        jb      .next
        jmp     .gap
.done:
        ret

; RSI is the first unread byte, including when the parser reaches EOF.
syntax_location:
        lea     rdx, [input]
        mov     eax, 1
        mov     r10d, 1
.scan:
        cmp     rdx, rsi
        jae     .format
        cmp     rdx, [file_end]
        jae     .format
        inc     r10d
        cmp     byte [rdx], 10
        jne     .next
        inc     eax
        mov     r10d, 1
.next:
        inc     rdx
        jmp     .scan
.format:
        lea     rdi, [title_buf]
        mov     r11d, eax
        lea     rsi, [syntax_prefix]
        mov     ecx, syntax_byte-syntax_prefix
        rep movsb
        mov     eax, r11d
        call    format_decimal
        dec     rdi
        lea     rsi, [syntax_byte]
        mov     ecx, syntax_end-syntax_byte
        rep movsb
        mov     eax, r10d
        call    format_decimal
        mov     word [rdi-1], '.'
        lea     rax, [title_buf]
        ret
syntax_prefix db 'Syntax error in file: at line '
syntax_byte db ', at byte '
syntax_end:
