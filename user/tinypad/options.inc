; Match the options section and defaults of the original Tinypad.
options_load:
        mov     byte [auto_indent], 1
        call    options_read
        test    rax, rax
        js      .done
        mov     r13d, eax
        call    syntax_load
        xor     ebx, ebx
.next:
        mov     ecx, r13d
        call    option_key
        call    ini_value
        jc      .skip
        cmp     ecx, 1
        jne     .skip
        mov     al, [rsi]
        sub     al, '0'
        cmp     al, 1
        ja      .skip
        lea     rdi, [options]
        mov     [rdi+rbx], al
.skip:
        inc     ebx
        cmp     ebx, OPTION_COUNT
        jb      .next
.done:
        ret

options_read:
        lea     rdi, [options_path]
        lea     rsi, [options_ini]
        mov     edx, OPTIONS_CAP
        jmp     load_bounded

option_key:
        lea     rdi, [options_ini]
        lea     rsi, [options_section]
        lea     rdx, [option_keys]
        mov     rdx, [rdx+rbx*8]
        ret

; EBX identifies the toggled preference. Read the current file on each
; edit to preserve other keys and changes made by another editor window.
option_toggle:
        lea     rdi, [options]
        xor     byte [rdi+rbx], 1
        mov     qword [message], 0
        mov     eax, [zoom]
        call    set_zoom
        mov     byte [reveal], 1
        call    options_read
        xor     r13d, r13d
        cmp     rax, -3
        jne     .existing
        mov     r13d, 5                 ; exclusive create
        xor     eax, eax
.existing:
        test    rax, rax
        js      .failed
        mov     ecx, eax
        call    option_key
        lea     r8, [options]
        movzx   eax, byte [r8+rbx]
        lea     r8, [option_values]
        lea     r8, [r8+rax*2]
        mov     r9d, OPTIONS_CAP
        call    ini_store
        test    eax, eax
        js      .failed
        mov     r10d, eax
        lea     rdx, [options_ini]
        lea     rsi, [options_path]
        mov     edi, r13d
        mov     eax, SYS_MUTATE
        syscall
        test    rax, rax
        jnz     .failed
        ret
.failed:
        lea     rax, [option_unsaved]
        mov     [message], rax
        ret

paint_options:
        mov     rcx, [message]
        test    rcx, rcx
        jnz     .hint
        lea     rcx, [option_hint]
.hint:
        mov     edi, 12
        mov     esi, 275
        mov     edx, COLOR_TITLE
        call    draw_text
        xor     ebx, ebx
.next:
        lea     rax, [options]
        mov     edx, COLOR_MUTED
        cmp     byte [rax+rbx], 0
        je      .label
        mov     edx, COLOR_TITLE
.label:
        imul    edi, ebx, OPTION_W
        add     edi, 12
        mov     esi, 298
        lea     rcx, [option_names]
        mov     rcx, [rcx+rbx*8]
        call    draw_text
        inc     ebx
        cmp     ebx, OPTION_COUNT
        jb      .next
        jmp     present_canvas

paint_line_number:
        lea     eax, [r12+1]
        lea     rdi, [row_number]
        call    format_decimal
        lea     rcx, [row_number]
        sub     rdi, rcx
        dec     edi
        shl     edi, 3
        neg     edi
        add     edi, EDIT_X + GUTTER_W - 8
        mov     esi, r13d
        mov     edx, COLOR_MUTED
        cmp     r12d, [cursor_row]
        jne     .draw
        mov     edx, COLOR_TITLE
.draw:
        jmp     draw_text

options_path    db '/SETTINGS/TINYPAD.INI',0
options_section db 'options',0
option_values   db '0',0,'1',0
option_keys     dq key_indent, key_braces, key_numbers, key_optimize
key_indent      db 'auto_indent',0
key_braces      db 'auto_braces',0
key_numbers     db 'line_nums',0
key_optimize    db 'optim_save',0
option_names    dq name_indent, name_braces, name_numbers, name_optimize
name_indent     db '1 Auto indent',0
name_braces     db '2 Auto brackets',0
name_numbers    db '3 Line numbers',0
name_optimize   db '4 Optimize save',0
option_hint     db 'Options   Click or press 1-4 to toggle   Highlighted = on   Esc Back',0
option_unsaved  db 'Option changed for this window only. Cannot save TINYPAD.INI.',0

include '../common/fileio.inc'
include '../common/ini.inc'
include '../common/ini-edit.inc'
