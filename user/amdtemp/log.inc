; Original AMDtemp parser.inc accepts -d and -s in either order.
; Parse completely before loading the selected service or starting the log.
log_arguments:
.leading:
        cmp     byte [rsi],' '
        jne     .option
        inc     rsi
        jmp     .leading
.option:
        cmp     byte [rsi],0
        je      .complete
        mov     ax,[rsi]
        or      ah,0x20
        lea     rdi,[driver_path]
        cmp     ax,'-d'
        je      .consume
        lea     rdi,[auto_path]
        cmp     ax,'-s'
        jne     .invalid
.consume:
        add     rsi,2
.space:
        cmp     byte [rsi],' '
        jne     .path
        inc     rsi
        jmp     .space
.path:
        mov     dl,' '
        cmp     byte [rsi],34
        jne     .copy
        mov     dl,34
        inc     rsi
.copy:
        xor     ecx,ecx
.char:
        mov     al,[rsi]
        test    al,al
        jz      .end
        inc     rsi
        cmp     al,dl
        je      .tail
        cmp     ecx,LOG_PATH_MAX
        jae     .invalid
        stosb
        inc     ecx
        jmp     .char
.end:
        cmp     dl,34
        je      .invalid
.tail:
        test    ecx,ecx
        jz      .invalid
        mov     byte [rdi],0
        jmp     .leading
.complete:
        cmp     byte [auto_path],0
        jne     log_toggle
        ret
.invalid:
        mov     byte [auto_path],0
        mov     byte [driver_path],0
        lea     rax,[log_usage]
        mov     [log_status],rax
        ret

log_toggle:
        xor     byte [log_active],1
        mov     qword [log_status],0
        cmp     byte [log_active],0
        je      .out
        cmp     dword [log_count],0
        jne     .out
        call    log_time
        mov     [log_start],rdx
        mov     [log_due],rdx
        mov     eax,[node]
        mov     [log_node],eax
.out:
        ret

log_time:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        ret

log_poll:
        cmp     byte [log_active],0
        je      .out
        call    log_time
        cmp     rdx,[log_due]
        jb      .out
        cmp     dword [log_count],LOG_POINTS
        jae     .full
        mov     rax,rdx
        sub     rax,[log_start]
        xor     edx,edx
        mov     ecx,LOG_INTERVAL
        div     rcx
        mov     r13d,eax
        inc     rax
        imul    rax,LOG_INTERVAL
        add     rax,[log_start]
        mov     [log_due],rax
        mov     edx,[log_node]
        call    read_temperature
        test    rax,rax
        jnz     .missing
        mov     ecx,[log_count]
        lea     rdx,[log_points]
        mov     [rdx+rcx*8],r13d
        mov     eax,dword [record+K10TEMP_TCTL]
        mov     [rdx+rcx*8+4],eax
        inc     dword [log_count]
        mov     qword [log_status],0
        cmp     byte [auto_path],0
        je      .out
        lea     rsi,[auto_path]
        jmp     log_export
.full:
        mov     byte [log_active],0
        lea     rax,[log_full]
        jmp     .status
.missing:
        lea     rax,[log_missing]
.status:
        mov     [log_status],rax
.out:
        ret

; RSI = output path. Graph requires four bounds and increasing X values.
; The FAT32 write replaces the complete file as one staged transaction.
log_export:
        mov     r12,rsi
        lea     r14,[log_points]
        mov     r13d,[log_count]
        mov     ecx,r13d
        mov     r15d,70000
        xor     r8d,r8d
.bounds:
        cmp     r15d,[r14+rcx*8-4]
        cmovl   r15d,[r14+rcx*8-4]
        cmp     r8d,[r14+rcx*8-4]
        cmovg   r8d,[r14+rcx*8-4]
        loop    .bounds
        push    r8
        lea     rdi,[log_bytes]
        mov     ax,'0 '
        stosw
        mov     eax,[r14+r13*8-8]
        inc     rax
        call    format_decimal
        dec     rdi
        mov     al,' '
        stosb
        pop     rax
        ; Custom sensors can report temperatures below zero. Keep all
        ; samples in Graph's visible range, with signed overflow guards.
        test    eax,eax
        jz      .zero
        call    format_millidegrees
        jmp     .maximum
.zero:
        mov     al,'0'
        stosb
.maximum:
        mov     al,' '
        stosb
        mov     eax,r15d
        add     eax,1000
        jno     .safe
        mov     eax,0x7fffffff
.safe:
        call    format_millidegrees
        mov     al,10
        stosb
.sample:
        mov     eax,[r14]
        call    format_decimal
        dec     rdi
        mov     al,' '
        stosb
        mov     eax,[r14+4]
        call    format_millidegrees
        mov     al,10
        stosb
        add     r14,8
        dec     r13d
        jnz     .sample
        lea     rdx,[log_bytes]
        mov     r10,rdi
        sub     r10,rdx
        mov     rsi,r12
        mov     edi,MUTATE_WRITE_FILE
        mov     eax,SYS_MUTATE
        syscall
        lea     rcx,[log_saved]
        lea     rdx,[log_write_error]
        test    rax,rax
        cmovs   rcx,rdx
        mov     [log_status],rcx
        ret

log_draw_status:
        cmp     byte [log_active],0
        je      .message
        canvas_text 20, 224, COLOR_TITLE, log_recording
        mov     eax,[log_node]
        add     al,'0'
        mov     word [value],ax
        canvas_text 140, 224, COLOR_TITLE, value
.message:
        mov     rcx,[log_status]
        test    rcx,rcx
        jz      .out
        mov     edi,20
        mov     esi,248
        mov     edx,COLOR_TEXT
        call    draw_text
.out:
        ret

log_open_prompt:
        cmp     dword [log_count],0
        je      .empty
        cmp     byte [log_path],0
        jne     .show
        lea     rsi,[log_default]
        lea     rdi,[log_path]
        mov     ecx,log_default_bytes+1
        rep movsb
        mov     dword [log_length],log_default_bytes
.show:
        mov     byte [log_prompt],1
        mov     byte [log_replace],1
        ret
.empty:
        lea     rax,[log_empty]
        mov     [log_status],rax
        ret

log_path_prompt:
        call    clear_canvas
        canvas_text 20, 16, COLOR_TITLE, log_save_title
        canvas_box 20, 55, 600, 26, COLOR_PANEL
        mov     eax,[log_length]
        sub     eax,73
        jnc     .path
        xor     eax,eax
.path:
        lea     rcx,[log_path]
        add     rcx,rax
        mov     edi,24
        mov     esi,60
        mov     edx,COLOR_TEXT
        call    draw_text
        canvas_text 20, 96, COLOR_MUTED, log_save_keys
        jmp     present_canvas

log_path_key:
        cmp     edx,1
        je      .cancel
        cmp     edx,0x1c
        je      .save
        mov     ecx,[log_length]
        cmp     edx,0xe
        je      .backspace
        cmp     al,32
        jb      .out
        cmp     al,126
        ja      .out
        cmp     byte [log_replace],0
        je      .append
        xor     ecx,ecx
.append:
        cmp     ecx,LOG_PATH_MAX
        jae     .out
        lea     rdx,[log_path]
        mov     [rdx+rcx],al
        inc     ecx
        jmp     .length
.backspace:
        test    ecx,ecx
        jz      .out
        dec     ecx
.length:
        lea     rdx,[log_path]
        mov     byte [rdx+rcx],0
        mov     [log_length],ecx
        mov     byte [log_replace],0
.out:
        ret
.cancel:
        mov     byte [log_prompt],0
        ret
.save:
        cmp     dword [log_length],0
        je      .out
        mov     byte [log_prompt],0
        lea     rsi,[log_path]
        jmp     log_export

log_default     db '/AMDTEMP.GRF',0
log_default_bytes = $-log_default-1
log_usage       db 'Usage: amdtemp [-d/path/to/sensor.sys] [-s/path.grf]',0
log_saved       db 'Graph log saved.',0
log_empty       db 'Start logging before saving.',0
log_full        db 'Log full. Save the recorded samples.',0
log_missing     db 'Log sensor unavailable. Retrying next minute.',0
log_write_error db 'Could not save Graph log. Samples retained.',0
log_recording   db 'Recording node',0
log_save_title  db 'Save temperature log',0
log_save_keys   db 'Enter Save or replace    Esc Cancel',0
