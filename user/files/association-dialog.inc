ASSOC_LIST_Y = 54
ASSOC_ROW_H = 16
ASSOC_ACTION_Y = 256

begin_association:
        lea     rsi, [target]
        call    association_resolve
        ; Keep the configured viewer chain first. EXIF is an explicit
        ; Open with choice only, not a fallback for failed launches.
        mov     eax,dword [assoc_ext]
        cmp     eax,'jpg'
        je      .exif
        cmp     eax,'jpe'
        je      .exif
        cmp     eax,'jpeg'
        jne     .editors
        cmp     byte [assoc_ext+4],0
        jne     .editors
.exif:
        lea     rsi,[assoc_exif]
        call    association_offer
.editors:
        lea     rsi, [assoc_cedit]
        call    association_offer
        lea     rsi, [assoc_tinypad]
        call    association_offer
        lea     rsi, [assoc_heed]
        call    association_offer
        mov     byte [assoc_choosing], 1
        mov     byte [assoc_remember], 0
        mov     dword [assoc_selected], 0
        mov     qword [assoc_message], 0
        ret

association_key:
        cmp     edx, 1
        je      .cancel
        cmp     edx, 0x1c
        je      association_launch
        cmp     edx, 0x11c
        je      association_launch
        cmp     edx, 0x3d
        je      association_browse
        cmp     edx, 0x39
        je      association_toggle
        cmp     edx, 0x3e
        je      association_path_prompt
        mov     eax, [assoc_selected]
        cmp     edx, 0x150
        je      .next
        cmp     edx, 0x148
        jne     .out
        test    eax, eax
        jz      .out
        dec     eax
        jmp     .select
.next:
        inc     eax
        cmp     eax, [assoc_count]
        jae     .out
.select:
        mov     [assoc_selected], eax
        mov     qword [assoc_message], 0
.out:
        ret
.cancel:
        mov     byte [assoc_choosing], 0
        ret

association_click:
        movzx   ecx, ax
        cmp     ecx, 24
        jb      .out
        cmp     ecx, 616
        jae     .out
        shr     eax, 16
        cmp     eax, ASSOC_ACTION_Y
        jae     .action
        sub     eax, ASSOC_LIST_Y
        cmp     eax, ASSOC_LIMIT * ASSOC_ROW_H
        jae     .out
        shr     eax, 4
        cmp     eax, [assoc_count]
        jae     .out
        mov     [assoc_selected], eax
        mov     qword [assoc_message], 0
        ret
.action:
        cmp     eax, ASSOC_ACTION_Y + 24
        jae     .out
        cmp     ecx, 250
        jb      association_toggle
        cmp     ecx, 425
        jb      association_path_prompt
        cmp     ecx, 528
        jb      association_browse
        jmp     association_launch
.out:
        ret

association_toggle:
        cmp     byte [assoc_ext], 0
        je      .no_ext
        xor     byte [assoc_remember], 1
        mov     qword [assoc_message], 0
        ret
.no_ext:
        lea     rax, [text_no_extension]
        mov     [assoc_message], rax
        ret

association_browse:
        call    open_file_dialog
        test    rax,rax
        jns     .out
        lea     rax,[text_browse_failed]
        mov     [assoc_message],rax
.out:
        ret

association_path_prompt:
        mov     byte [prompt_mode], EDIT_ASSOC_PATH
        xor     edi,edi
        xor     esi,esi
        dialog_call od_edit_begin
        mov     [prompt_length],eax
        ret

association_add_path:
        lea     rsi, [prompt_line]
        call    association_offer
        test    eax, eax
        js      association_bad_path
        mov     [assoc_selected], eax
        mov     qword [assoc_message], 0
        ret
association_bad_path:
        lea     rax, [text_bad_program]
        mov     [assoc_message], rax
        ret

association_launch:
        push    r12
        mov     eax, [assoc_selected]
        imul    eax, eax, ASSOC_PATH_BYTES
        lea     r12, [assoc_entries]
        add     r12, rax
        mov     rsi, r12
        lea     rdx, [target]
        call    association_spawn
        test    rax, rax
        js      .failed
        mov     byte [assoc_choosing], 0
        cmp     byte [assoc_remember], 0
        je      .out
        call    association_save_default
        test    rax, rax
        jz      .out
        lea     rax, [text_assoc_save_failed]
        mov     [message], rax
        jmp     .out
.failed:
        lea     rax, [text_assoc_launch_failed]
        mov     [assoc_message], rax
.out:
        pop     r12
        ret

; R12 = chosen executable. Read the latest configuration and only
; replace this extension's value, using the transactional file API.
association_save_default:
        call    association_load
        cmp     rax, -3
        jne     .loaded
        xor     eax, eax
.loaded:
        test    rax, rax
        js      .out
        mov     ecx, eax
        lea     rdi, [assoc_ini]
        lea     rsi, [assoc_root]
        lea     rdx, [assoc_ext]
        mov     r8, r12
        mov     r9d, ASSOC_INI_CAP
        call    ini_store
        test    eax, eax
        js      .out
        mov     r10d, eax
        mov     rsi, [assoc_ini_path]
        lea     rdx, [assoc_ini]
        xor     edi, edi
        mov     eax, SYS_MUTATE
        syscall
.out:
        ret

macro assoc_label x, y, color, label
        mov     edi, x
        mov     esi, y
        mov     edx, color
        lea     rcx, [label]
        call    draw_text
end macro

paint_association:
        assoc_label 24, 12, COLOR_TITLE, text_open_with
        assoc_label 24, 32, COLOR_MUTED, target
        xor     r12d, r12d
        lea     r13, [assoc_entries]
.row:
        cmp     r12d, [assoc_count]
        jae     .footer
        cmp     r12d, [assoc_selected]
        jne     .label
        mov     eax, r12d
        shl     eax, 4
        add     eax, ASSOC_LIST_Y
        imul    eax, STRIDE
        lea     rdi, [frame]
        add     rdi, rax
        mov     eax, COLOR_SELECT
        mov     ecx, CLIENT_W * ASSOC_ROW_H
        rep     stosd
.label:
        mov     edi, 24
        mov     esi, r12d
        shl     esi, 4
        add     esi, ASSOC_LIST_Y
        mov     edx, COLOR_TEXT
        mov     rcx, r13
        call    draw_text
        inc     r12d
        add     r13, ASSOC_PATH_BYTES
        jmp     .row
.footer:
        mov     edi, 24
        mov     esi, ASSOC_ACTION_Y
        mov     edx, COLOR_TEXT
        lea     rcx, [text_assoc_once]
        lea     rax, [text_assoc_always]
        cmp     byte [assoc_remember], 0
        cmovne  rcx, rax
        call    draw_text
        assoc_label 280, ASSOC_ACTION_Y, COLOR_TEXT, text_assoc_path
        assoc_label 432, ASSOC_ACTION_Y, COLOR_TEXT, text_assoc_browse
        assoc_label 552, ASSOC_ACTION_Y, COLOR_TEXT, text_assoc_open
        mov     rcx, [assoc_message]
        test    rcx, rcx
        jz      .hint
        mov     edi, 24
        mov     esi, 278
        mov     edx, COLOR_TITLE
        call    draw_text
.hint:
        assoc_label 24, 298, COLOR_MUTED, text_assoc_hint
        ret

assoc_exif              db '/PROGRAMS/EXIF.BIN',0
text_open_with          db 'Open with',0
text_program_path      db 'Native program path',0
text_assoc_hint        db 'UP/DOWN Select  SPACE Remember  F3 Browse  F4 Path  ENTER Open  ESC Cancel',0
text_assoc_once        db '[ ] Always use this program',0
text_assoc_always      db '[x] Always use this program',0
text_browse_failed     db 'Could not open the file picker.',0
text_assoc_browse      db 'Browse...',0
text_assoc_path        db 'Program path...',0
text_assoc_open        db 'Open',0
text_no_extension      db 'A default requires a file extension.',0
text_bad_program       db 'Use an absolute native program path.',0
text_assoc_save_failed db 'Opened the file, but could not save the default.',0
text_assoc_launch_failed db 'Could not launch this program.',0
