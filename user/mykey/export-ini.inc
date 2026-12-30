; The original MyKey v0.2 WriteIni stores low Set 1 byte plus six
; side-specific modifier bits. Do not silently weaken E0 or generic chords.
; Count, validate and encode the entire snapshot before replacing the file.
assert 64 + HOTKEY_LIMIT * (128 + 49 + HOTKEY_NAME_BYTES + HOTKEY_PATH_BYTES * 2) <= INI_CAPACITY

export_ini:
        xor     r12d, r12d
        xor     r13d, r13d
.count:
        mov     eax, r12d
        call    record_at
        mov     ebx, [rbp + HOTKEY_CHORD]
        test    ebx, ebx
        jnz     .binding
        cmp     byte [rbp + HOTKEY_PATH], 0
        jne     .invalid
        cmp     byte [rbp + HOTKEY_ARGS], 0
        jne     .invalid
        cmp     byte [r14], 0
        jne     .invalid
        jmp     .advance
.binding:
        test    ebx, not (HOTKEY_SIDE_MASK or 0x7f)
        jnz     .unsupported
        cmp     byte [rbp + HOTKEY_PATH], 0
        je      .invalid
        lea     rdx, [table + 8]
.duplicate:
        cmp     rdx, rbp
        jae     .unique
        cmp     ebx, [rdx + HOTKEY_CHORD]
        je      .invalid
        add     rdx, HOTKEY_RECORD_BYTES
        jmp     .duplicate
.unique:
        inc     r13d
.advance:
        inc     r12d
        cmp     r12d, HOTKEY_LIMIT
        jb      .count
        lea     rdi, [ini_buffer]
        lea     rsi, [export_main]
        call    copy_key_label
        mov     eax, r13d
        call    format_decimal
        dec     rdi
        xor     r12d, r12d
        xor     r13d, r13d
.row:
        mov     eax, r12d
        call    record_at
        cmp     dword [rbp + HOTKEY_CHORD], 0
        je      .next
        lea     rsi, [export_section]
        call    copy_key_label
        mov     eax, r13d
        call    format_decimal
        dec     rdi
        lea     rsi, [export_name]
        call    copy_key_label
        mov     rsi, r14
        call    copy_key_label
        lea     rsi, [export_code]
        call    copy_key_label
        mov     eax, [rbp + HOTKEY_CHORD]
        movzx   edx, al
        shr     eax, HOTKEY_SIDE_SHIFT
        shl     eax, 8
        or      eax, edx
        call    format_decimal
        dec     rdi
        lea     rsi, [export_caption]
        call    copy_key_label
        push    rdi
        call    format_chord
        pop     rdi
        lea     rsi, [chord_label]
        call    copy_key_label
        lea     rsi, [export_path]
        call    copy_key_label
        lea     rsi, [rbp + HOTKEY_PATH]
        call    copy_key_label
        lea     rsi, [export_params]
        call    copy_key_label
        lea     rsi, [rbp + HOTKEY_ARGS]
        call    copy_key_label
        inc     r13d
.next:
        inc     r12d
        cmp     r12d, HOTKEY_LIMIT
        jb      .row
        mov     ax, 0x0a0d
        stosw
        lea     rsi, [ini_buffer]
        mov     rax, rdi
        sub     rax, rsi
        lea     rdi, [ini_utf8]
        mov     r9d, CLIP_UTF8
        mov     r8d, CLIP_CP866
        mov     r10d, INI_CAPACITY
        call    clipboard_convert
        jc      .unsupported
        mov     r10d, eax
        xor     edi, edi
        lea     rsi, [ini_original]
        lea     rdx, [ini_buffer]
        mov     eax, 11                   ; replace
        syscall
        test    rax, rax
        lea     rax, [export_success]
        jns     .status
        lea     rax, [export_failed]
        jmp     .status
.invalid:
        lea     rax, [failed]
        jmp     .status
.unsupported:
        lea     rax, [export_unsupported]
.status:
        mov     [message], rax
        ret

export_prompt db 'Replace /SYS/SETTINGS/MYKEY.INI? ENTER Export, ESC Cancel.',0
export_success db 'INI exported. F4 saves active shortcuts.',0
export_failed db 'Could not write /SYS/SETTINGS/MYKEY.INI.',0
export_unsupported db 'INI needs plain scan codes, exact modifiers and CP866. Use F4.',0
export_main db '[main]',13,10,'keynum=',0
export_section db 13,10,13,10,'[hotkey',0
export_name db ']',13,10,'name=',0
export_code db 13,10,'keycode=',0
export_caption db 13,10,'keycode_name=',0
export_path db 13,10,'path=',0
export_params db 13,10,'param=',0
