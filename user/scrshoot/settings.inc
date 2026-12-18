; Screenshooter's delay unit is a centisecond. The absolute deadline
; survives unrelated key releases and pointer events between frames.
shot_timeout:
        xor     edi,edi
        xor     esi,esi
        mov     eax,SYS_WAIT_EVENT
        syscall
        mov     rsi,[shot_deadline]
        test    rsi,rsi
        jnz     .remaining
        mov     esi,[delay]
        test    esi,esi
        jnz     .set
        inc     esi
.set:
        add     rsi,rdx
        mov     [shot_deadline],rsi
.remaining:
        sub     rsi,rdx
        jnc     .done
        xor     esi,esi
.done:
        ret

; One '*' in the last component expands to exactly N digits. Never
; truncate a number to fit: stop at 10^N rather than reusing a name.
shot_expand:
        lea     rsi,[shot_pattern]
        lea     rdi,[path]
.prefix:
        lodsb
        cmp     al,'*'
        je      .digits
        stosb
        test    al,al
        jnz     .prefix
        ret
.digits:
        mov     ecx,[shot_digits]
        add     rdi,rcx
        mov     r8,rdi
        mov     eax,[sequence]
        mov     r9d,10
.next:
        xor     edx,edx
        div     r9d
        add     dl,'0'
        dec     rdi
        mov     [rdi],dl
        dec     ecx
        jnz     .next
        test    eax,eax
        jnz     .full
        mov     rdi,r8
        call    shot_copy
        clc
        ret
.full:
        stc
        ret

shot_copy:
        lodsb
        stosb
        test    al,al
        jnz     shot_copy
        ret

shot_begin_edit:
        lea     rsi,[shot_pattern]
        lea     rdi,[shot_edit]
        call    shot_copy
        mov     eax,[sequence]
        lea     rdi,[shot_first]
        call    format_decimal
        mov     eax,[shot_digits]
        test    eax,eax
        jnz     .digits
        mov     eax,4
.digits:
        lea     rdi,[shot_width_s]
        call    format_decimal
        mov     eax,[delay]
        lea     rdi,[shot_ticks]
        call    format_decimal
        mov     byte [shot_bad],0
        mov     al,1
shot_select_field:
        mov     [shot_field],al
        movzx   eax,al
        lea     rsi,[shot_fields]
        mov     rsi,[rsi+rax*8-8]
        jmp     field_from_string

include '../common/line-edit.inc'
include '../common/line-paste.inc'
include '../common/clipboard-snapshot.inc'
include '../common/clipboard-text.inc'
include '../common/fileio.inc'
include '../common/utf8.inc'
; Reuse the standalone UTF-8 scalar encoder and wide-cell viewport math.
include '../webview/field-text.inc'
shot_edit_key:
        movzx   ecx,byte [shot_field]
        lea     rdi,[shot_fields]
        mov     rdi,[rdi+rcx*8-8]
        mov     r9d,SHOT_PATH_MAX
        cmp     word [shot_keys],0
        jne     .control
        cmp     ecx,1
        je      webview_edit_key
        cmp     eax,127
        ja      .ignore
        mov     r9d,9
        cmp     al,32
        jb      line_edit_key
        cmp     al,'0'
        jb      .ignore
        cmp     al,'9'
        jbe     line_edit_key
.ignore:
        ret
.control:
        cmp     dl,0x1e                 ; Ctrl+A
        jne     .path
        mov     rsi,rdi
        jmp     field_from_string
.path:
        cmp     ecx,1
        jne     .ignore
        cmp     dl,0x2f                 ; Ctrl+V, including OEM text
        je      .paste
        cmp     byte [select_all],0
        je      .ignore
        cmp     dl,0x2e                 ; Ctrl+C
        jne     .ignore
        mov     rsi,rdi
        mov     edx,[input_len]
        mov     r10d,CLIP_UTF8
        mov     edi,SYSTEM_CLIP_PUSH_TEXT
        jmp     system_call
.paste:
        call    paste_line
        test    eax,eax
        jns     .ignore
        mov     byte [shot_bad],2
        ret

; Nine decimal digits fit in a dword. The initial counter can also
; display 1000000000 after the final valid nine-digit filename.
shot_parse:
        xor     eax,eax
        xor     ecx,ecx
.loop:
        movzx   edx,byte [rsi+rcx]
        test    edx,edx
        jz      .end
        cmp     ecx,9
        jae     .bad
        sub     edx,'0'
        cmp     edx,9
        ja      .bad
        imul    eax,eax,10
        add     eax,edx
        inc     ecx
        jmp     .loop
.end:
        clc
        ret
.bad:
        stc
        ret

shot_apply:
        mov     byte [shot_bad],1
        lea     rsi,[shot_ticks]
        call    shot_parse
        jc      .bad
        cmp     eax,99999
        ja      .bad
        mov     r12d,eax
        lea     rsi,[shot_first]
        call    shot_parse
        jc      .bad
        mov     r13d,eax
        lea     rsi,[shot_width_s]
        call    shot_parse
        jc      .bad
        test    eax,eax
        jz      .bad
        cmp     eax,9
        ja      .bad
        mov     r14d,eax
        lea     rsi,[shot_edit]
        cmp     byte [rsi],'/'
        jne     .bad
        xor     ecx,ecx
        xor     edx,edx
        xor     r8d,r8d
.path:
        mov     al,[rsi+rcx]
        test    al,al
        jz      .end
        inc     ecx
        mov     ah,al
        and     ah,0xc0
        cmp     ah,0x80
        je      .path
        inc     r8d
        cmp     r8d,SHOT_PATH_CHARS
        ja      .bad
        cmp     al,'*'
        je      .star
        cmp     al,'/'
        jne     .path
        test    edx,edx
        jz      .path
.bad:
        stc
        ret
.star:
        inc     edx
        cmp     edx,1
        je      .path
        jmp     .bad
.end:
        cmp     byte [rsi+rcx-1],'/'
        je      .bad
        test    edx,edx
        jnz     .numbered
        xor     r14d,r14d
        jmp     .accept
.numbered:
        add     r8d,r14d
        cmp     r8d,SHOT_PATH_CHARS+1
        ja      .bad
        mov     ecx,r14d
        mov     eax,1
.limit:
        imul    eax,eax,10
        loop    .limit
        cmp     r13d,eax
        jae     .bad
.accept:
        mov     [shot_digits],r14d
        mov     [sequence],r13d
        mov     [delay],r12d
        lea     rdi,[shot_pattern]
        call    shot_copy
        clc
        ret

shot_controls_paint:
        mov     eax,[sequence]
        lea     rdi,[number_text]
        call    format_decimal
        canvas_text 320,18,COLOR_MUTED,shot_current
        canvas_text 500,18,COLOR_TEXT,number_text
        canvas_box 24,278,192,30,COLOR_SELECTED
        canvas_text 38,285,COLOR_TEXT,shot_setup
        canvas_box 224,278,192,30,COLOR_SELECTED
        canvas_box 424,278,192,30,COLOR_SELECTED
        lea     rcx,[shot_auto_off]
        cmp     byte [shot_autosave],0
        jne     .auto
        cmp     byte [recording],0
        je      .label
.auto:
        lea     rcx,[shot_auto_on]
.label:
        mov     edi,238
        mov     esi,285
        mov     edx,COLOR_TEXT
        call    draw_text
        cmp     byte [recording],0
        jne     .recording
        canvas_text 436,285,COLOR_TEXT,shot_start
        ret
.recording:
        canvas_text 436,285,COLOR_TEXT,shot_stop
        ret

shot_settings_paint:
        canvas_text 24,16,COLOR_TITLE,shot_options
        xor     ebx,ebx
.row:
        imul    r12d,ebx,40
        add     r12d,60
        mov     r13d,COLOR_PANEL
        movzx   eax,byte [shot_field]
        dec     eax
        cmp     eax,ebx
        jne     .label
        mov     r13d,COLOR_SELECTED
.label:
        canvas_box 24,r12d,592,28,r13d
        mov     edi,32
        lea     esi,[r12+6]
        mov     edx,COLOR_TITLE
        lea     rcx,[shot_labels]
        mov     rcx,[rcx+rbx*8]
        call    draw_text
        lea     rsi,[shot_fields]
        mov     rsi,[rsi+rbx*8]
        cmp     r13d,COLOR_SELECTED
        jne     .display
        mov     rdi,rsi
        mov     ecx,[cursor]
        mov     edx,50
        xor     r8d,r8d
        call    field_window
        mov     r14d,edx
        lea     rsi,[rdi+rcx]
.display:
        mov     ecx,51
        call    copy_address_cells
        mov     edi,194
        lea     esi,[r12+6]
        mov     edx,COLOR_TEXT
        lea     rcx,[address_view]
        call    draw_text
        cmp     r13d,COLOR_SELECTED
        jne     .next
        cmp     byte [select_all],0
        jne     .next
        lea     r15d,[r14*8+194]
        canvas_box r15d,r12d,1,26,COLOR_TITLE
.next:
        inc     ebx
        cmp     ebx,4
        jb      .row
        canvas_box 24,252,128,30,COLOR_SELECTED
        canvas_text 36,259,COLOR_TEXT,shot_apply_text
        canvas_box 168,252,128,30,COLOR_SELECTED
        canvas_text 180,259,COLOR_TEXT,shot_cancel
        cmp     byte [shot_bad],0
        jne     .invalid
        canvas_text 24,224,COLOR_MUTED,shot_help
        jmp     present_canvas
.invalid:
        cmp     byte [shot_bad],2
        jne     .settings_error
        canvas_text 24,224,COLOR_TITLE,shot_clip_error
        jmp     present_canvas
.settings_error:
        canvas_text 24,224,COLOR_TITLE,shot_invalid
        jmp     present_canvas

shot_fields dq shot_edit,shot_first,shot_width_s,shot_ticks
shot_labels dq shot_file,shot_from,shot_count,shot_interval
shot_default db '/SHOT*.BMP',0
shot_file db 'Screenshot save path',0
shot_from db 'Start numeration',0
shot_count db 'Number of digits',0
shot_interval db 'Delay (1/100 s)',0
shot_options db 'Screenshooter settings',0
shot_apply_text db 'Apply (Enter)',0
shot_cancel db 'Cancel (Esc)',0
shot_help db 'Tab: next field. Ctrl+A/C/V: edit path. * inserts 1 to 9 digits.',0
shot_clip_error db 'Paste requires one line of text that fits the field.',0
shot_invalid db 'Check the absolute path, number width (1-9), first number and delay.',0
shot_current db 'Current photo number:',0
shot_setup db 'Settings (F3)',0
shot_auto_off db 'Autosave: off (F4)',0
shot_auto_on db 'Autosave: on (F4)',0
shot_start db 'Start autoshoot (F5)',0
shot_stop db 'Stop autoshoot (F5)',0
shot_running db 'Recording desktop frames',0
shot_need_pattern db 'Autoshoot needs a * in the file name. Press F3 for settings.',0
