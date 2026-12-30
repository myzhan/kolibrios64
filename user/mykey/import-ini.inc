; The original desktop stores decimal Set 1 codes with six side bits.
; Parse into numbered slots first so the file's section order is immaterial.
INI_SLOT_BYTES = HOTKEY_RECORD_BYTES + HOTKEY_NAME_BYTES
INI_INVALID = 4
INI_PRESENT = 5

startup_ini:
        mov     byte [ini_native], 1
        lea     rdi, [ini_original]
        call    ini_read
        cmp     rax, -3
        jne     import_ini.loaded
        ret

ini_read:
        lea     rsi, [ini_buffer]
        mov     edx, INI_CAPACITY
        jmp     load_bounded

import_ini:
        mov     byte [ini_native], 1
        lea     rdi, [entry]
        cmp     byte [rdi], 0
        jne     .read
        lea     rdi, [ini_original]
        call    ini_read
        cmp     rax, -3
        jne     .loaded
        ; Keep the old /MYKEY.INI import's short-name preferences.
        mov     byte [ini_native], 0
        lea     rdi, [ini_default]
.read:
        call    ini_read
.loaded:
        test    rax, rax
        jle     .failed
        lea     r12, [ini_buffer]
        lea     r13, [r12 + rax]
        mov     byte [r13], 0
        mov     rdi, r12
        mov     ecx, eax
        xor     eax, eax
        repne scasb
        je      .failed
        xor     r15d, r15d
        cmp     word [r12], 0xbbef
        jne     .validate_text
        cmp     byte [r12 + 2], 0xbf
        jne     .validate_text
        add     r12, 3
        inc     r15d                     ; explicit UTF-8 BOM
.validate_text:
        mov     rdi, r12
        mov     rsi, r13
        sub     rsi, r12
        call    qword [unicode_validate]
        test    eax, eax
        jz      .reset
        test    r15d, r15d
        jnz     .failed
        call    ini_decode_cp866
        xor     eax, eax
.reset:
        lea     rdi, [ini_slots]
        mov     ecx, INI_SLOTS * INI_SLOT_BYTES / 8
        rep stosq
        mov     dword [ini_count], INI_SLOTS
        xor     r14d, r14d
        xor     r15d, r15d
.line:
        cmp     r12, r13
        jae     .collect
        mov     rsi, r12
.scan:
        mov     al, [r12]
        inc     r12
        cmp     al, 10
        jne     .eof
        mov     byte [r12 - 1], 0
        jmp     .trim
.eof:
        cmp     r12, r13
        jb      .scan
.trim:
        call    ini_trim
        mov     al, [rsi]
        test    al, al
        jz      .line
        cmp     al, ';'
        je      .line
        cmp     al, '#'
        je      .line
        cmp     al, '['
        je      .section
        mov     rdi, rsi
.find_value:
        mov     al, [rdi]
        inc     rdi
        test    al, al
        jz      .line
        cmp     al, '='
        jne     .find_value
        mov     byte [rdi - 1], 0
        mov     rbx, rdi
        call    ini_trim
        mov     rbp, rsi
        mov     rsi, rbx
        call    ini_trim
        mov     rbx, rsi
        mov     rsi, rbp
        test    r15d, r15d
        jnz     .main
        test    r14, r14
        jz      .line
        lea     rdi, [ini_keycode]
        call    ini_equal
        je      .keycode
        lea     rdi, [ini_program]
        call    ini_equal
        je      .program
        lea     rdi, [ini_param]
        call    ini_equal
        je      .param
        lea     rdi, [ini_name]
        call    ini_equal
        jne     .line
        lea     rdi, [r14 + HOTKEY_RECORD_BYTES]
        mov     ecx, HOTKEY_NAME_BYTES - 1
        jmp     .field
.program:
        lea     rdi, [r14 + HOTKEY_PATH]
        jmp     .path_field
.param:
        lea     rdi, [r14 + HOTKEY_ARGS]
.path_field:
        mov     ecx, HOTKEY_PATH_BYTES - 1
.field:
        mov     rsi, rbx
        call    copy_bounded_text
        cmp     byte [rsi + rax], 0
        je      .line
        mov     byte [r14 + INI_INVALID], 1
        jmp     .line
.main:
        lea     rdi, [ini_keynum]
        call    ini_equal
        jne     .line
        mov     rsi, rbx
        call    ini_decimal
        cmp     eax, INI_SLOTS
        ja      .failed
        mov     [ini_count], eax
        jmp     .line
.keycode:
        mov     rsi, rbx
        call    ini_decimal
        mov     dword [r14 + HOTKEY_CHORD], 0
        cmp     eax, 0x3fff
        ja      .line
        movzx   edx, al
        test    edx, edx
        jz      .line
        cmp     edx, 0x80
        jae     .line
        cmp     edx, 0x1d
        je      .line
        cmp     edx, 0x2a
        je      .line
        cmp     edx, 0x36
        je      .line
        cmp     edx, 0x38
        je      .line
        cmp     edx, 0x3a
        je      .line
        shr     eax, 8
        shl     eax, HOTKEY_SIDE_SHIFT
        or      eax, edx
        mov     [r14 + HOTKEY_CHORD], eax
        jmp     .line
.section:
        xor     r14d, r14d
        xor     r15d, r15d
        cmp     byte [rdi - 1], ']'
        jne     .line
        mov     byte [rdi - 1], 0
        inc     rsi
        call    ini_trim
        call    ini_lower
        lea     rdi, [ini_main]
        call    ini_equal
        sete    r15b
        je      .line
        cmp     dword [rsi], 'hotk'
        jne     .line
        cmp     word [rsi + 4], 'ey'
        jne     .line
        add     rsi, 6
        call    ini_decimal
        cmp     eax, INI_SLOTS
        jae     .line
        imul    eax, INI_SLOT_BYTES
        lea     r14, [ini_slots]
        add     r14, rax
        mov     byte [r14 + INI_PRESENT], 1
        jmp     .line
.collect:
        lea     rdi, [ini_table]
        mov     ecx, HOTKEY_TABLE_BYTES / 8
        xor     eax, eax
        rep stosq
        mov     dword [ini_table], HOTKEY_MAGIC
        mov     dword [ini_table + 4], HOTKEY_LIMIT
        lea     r12, [ini_slots]
        mov     eax, [ini_count]
        imul    eax, INI_SLOT_BYTES
        lea     r13, [r12 + rax]
        xor     r14d, r14d               ; imported
        xor     r15d, r15d               ; skipped
.next_slot:
        cmp     r12, r13
        jae     .finish
        cmp     byte [r12 + INI_PRESENT], 0
        je      .advance
        mov     ebx, [r12 + HOTKEY_CHORD]
        test    ebx, ebx
        jz      .skip
        cmp     byte [r12 + INI_INVALID], 0
        jne     .skip
        cmp     r14d, HOTKEY_LIMIT
        jae     .skip
        lea     rbp, [ini_table + 8]
        mov     ecx, r14d
.duplicate:
        test    ecx, ecx
        jz      .resolve
        cmp     [rbp + HOTKEY_CHORD], ebx
        je      .skip
        add     rbp, HOTKEY_RECORD_BYTES
        dec     ecx
        jmp     .duplicate
.resolve:
        lea     rsi, [r12 + HOTKEY_PATH]
        call    ini_resolve
        test    rax, rax
        jz      .skip
        mov     [rbp + HOTKEY_CHORD], ebx
        mov     rsi, rax
        lea     rdi, [rbp + HOTKEY_PATH]
        mov     ecx, HOTKEY_PATH_BYTES - 1
        call    copy_bounded_text
        lea     rsi, [r12 + HOTKEY_ARGS]
        lea     rdi, [rbp + HOTKEY_ARGS]
        mov     ecx, HOTKEY_PATH_BYTES / 8
        rep movsq
        mov     eax, r14d
        imul    eax, HOTKEY_NAME_BYTES
        lea     rdi, [ini_table + HOTKEY_NAMES]
        add     rdi, rax
        ; RSI has advanced to the label stored just after the argument.
        mov     ecx, HOTKEY_NAME_BYTES / 8
        rep movsq
        inc     r14d
        jmp     .advance
.skip:
        inc     r15d
.advance:
        add     r12, INI_SLOT_BYTES
        jmp     .next_slot
.finish:
        cmp     dword [ini_count], 0
        je      .apply
        test    r14d, r14d
        jz      .no_bindings
.apply:
        lea     rsi, [ini_table]
        lea     rdi, [table]
        mov     ecx, HOTKEY_TABLE_BYTES / 8
        rep movsq
        mov     dword [selection], 0
        mov     dword [first_row], 0
        lea     rdi, [ini_message]
        lea     rsi, [ini_imported]
        mov     ecx, ini_imported.end - ini_imported
        rep movsb
        mov     eax, r14d
        call    format_decimal
        dec     rdi
        lea     rsi, [ini_skipped]
        mov     ecx, ini_skipped.end - ini_skipped
        rep movsb
        mov     eax, r15d
        call    format_decimal
        dec     rdi
        lea     rsi, [ini_save]
        mov     ecx, ini_save.end - ini_save
        rep movsb
        lea     rax, [ini_message]
        jmp     .message
.no_bindings:
        lea     rax, [ini_empty]
        jmp     .message
.failed:
        lea     rax, [ini_error]
.message:
        mov     [message], rax
        ret

; Trim whitespace in place. Return the first character in RSI and the end in RDI.
ini_trim:
.leading:
        mov     al, [rsi]
        test    al, al
        jz      .empty
        cmp     al, ' '
        ja      .start
        inc     rsi
        jmp     .leading
.start:
        mov     rdi, rsi
.end:
        cmp     byte [rdi], 0
        je      .trailing
        inc     rdi
        jmp     .end
.trailing:
        cmp     byte [rdi - 1], ' '
        ja      .done
        dec     rdi
        jmp     .trailing
.empty:
        mov     rdi, rsi
.done:
        mov     byte [rdi], 0
        ret

ini_lower:
        mov     rdx, rsi
.loop:
        mov     al, [rdx]
        test    al, al
        jz      .done
        cmp     al, 'A'
        jb      .next
        cmp     al, 'Z'
        ja      .next
        or      byte [rdx], 32
.next:
        inc     rdx
        jmp     .loop
.done:
        ret

; Compare case-insensitively with a lowercase ASCII literal. Preserve RSI/RDI.
ini_equal:
        xor     ecx, ecx
.loop:
        mov     al, [rsi + rcx]
        cmp     al, 'A'
        jb      .compare
        cmp     al, 'Z'
        ja      .compare
        or      al, 32
.compare:
        cmp     al, [rdi + rcx]
        jne     .done
        lea     ecx, [ecx + 1]
        test    al, al
        jnz     .loop
.done:
        ret

; Return EAX = -1 on an empty, malformed, or out of range decimal value.
ini_decimal:
        xor     eax, eax
        cmp     byte [rsi], 0
        je      .bad
.digit:
        movzx   edx, byte [rsi]
        inc     rsi
        sub     edx, '0'
        cmp     edx, 9
        ja      .bad
        imul    eax, 10
        add     eax, edx
        cmp     eax, 0x3fff
        ja      .bad
        cmp     byte [rsi], 0
        jne     .digit
        ret
.bad:
        mov     eax, -1
        ret

; Resolve legacy /sys and relative application names to native programs.
; A nominated path only qualifies when its executable header is native.
ini_resolve:
        cmp     byte [ini_native], 0
        je      .legacy_first
        call    .original
        test    rax, rax
        jnz     .done
        jmp     .legacy
.legacy_first:
        push    rsi
        call    .legacy
        pop     rsi
        test    rax, rax
        jnz     .done
.original:
        ; Relative original paths are rooted at /SYS/ even when the INI
        ; is in a settings directory. Preserve full paths with spaces.
        cmp     byte [rsi], '/'
        je      .verify
        cmp     word [rsi + 1], ':/'
        je      .verify
        push    rsi
        lea     rdi, [ini_path]
        mov     eax, '/SYS'
        stosd
        mov     al, '/'
        stosb
        mov     ecx, HOTKEY_PATH_BYTES - 6
        call    copy_bounded_text
        cmp     byte [rsi + rax], 0
        jne     .over
        lea     rsi, [ini_path]
        call    .verify
        pop     rsi
.done:
        ret
.over:
        pop     rsi
        jmp     .bad
.legacy:
        cmp     byte [rsi], 0
        je      .bad
        cmp     word [rsi + 1], ':/'
        je      .verify
        cmp     byte [rsi], '/'
        jne     .aliases
        mov     eax, [rsi]
        or      eax, 0x20202000
        cmp     eax, '/sys'
        jne     .verify
        cmp     byte [rsi + 4], '/'
        jne     .verify
        add     rsi, 5
.aliases:
        lea     r8, [ini_aliases]
.alias:
        mov     rdi, [r8]
        test    rdi, rdi
        jz      .basename
        call    ini_equal
        lea     r8, [r8 + 16]
        jne     .alias
        mov     rsi, [r8 - 8]
        jmp     .verify
.basename:
        mov     rdx, rsi
.scan:
        mov     al, [rdx]
        test    al, al
        jz      .basename_end
        inc     rdx
        cmp     al, '/'
        cmove   rsi, rdx
        jmp     .scan
.basename_end:
        sub     rdx, rsi
        jz      .bad
        cmp     edx, 12
        ja      .bad
        mov     r9d, edx
        lea     rdi, [ini_path]
        mov     rax, '/PROGRAM'
        stosq
        mov     ax, 'S/'
        stosw
        mov     ecx, r9d
        rep movsb
        cmp     r9d, 4
        jb      .extension
        mov     eax, [rdi - 4]
        or      eax, 0x20202000
        cmp     eax, '.bin'
        je      .terminate
.extension:
        cmp     r9d, 8
        ja      .bad
        mov     eax, '.BIN'
        stosd
.terminate:
        mov     byte [rdi], 0
        lea     rsi, [ini_path]
.verify:
        push    rsi
        mov     rdi, rsi
        xor     esi, esi
        mov     eax, 4                  ; file open
        syscall
        test    rax, rax
        js      .discard
        push    rax
        mov     rdi, rax
        lea     rsi, [ini_header]
        mov     edx, 8
        mov     eax, 5                  ; file read
        syscall
        pop     rdi
        push    rax
        mov     eax, 6                  ; file close
        syscall
        pop     rdx
        cmp     rdx, 8
        jne     .discard
        mov     rax, 'K64APP01'
        cmp     qword [ini_header], rax
        jne     .discard
        pop     rax
        ret
.discard:
        add     rsp, 8
.bad:
        xor     eax, eax
        ret

; Convert paths, arguments and labels together into native UTF-8.
; R12/R13 delimit the input and the converted output.
ini_decode_cp866:
        mov     rsi, r12
        lea     r12, [ini_utf8]
        mov     rdi, r12
        lea     r8, [ini_cp866]
.next:
        cmp     rsi, r13
        je      .done
        lodsb
        test    al, al
        js      .high
        stosb
        jmp     .next
.high:
        movzx   eax, al
        movzx   edx, word [r8 + rax * 2 - 256]
        mov     eax, edx
        cmp     edx, 0x800
        jb      .two
        shr     eax, 12
        or      eax, 0xe0
        stosb
        mov     eax, edx
        shr     eax, 6
        and     eax, 0x3f
        or      eax, 0x80
        jmp     .tail
.two:
        shr     eax, 6
        or      eax, 0xc0
.tail:
        stosb
        mov     eax, edx
        and     eax, 0x3f
        or      eax, 0x80
        stosb
        jmp     .next
.done:
        mov     r13, rdi
        mov     byte [rdi], 0
        ret

; Upper half of IBM code page 866.
ini_cp866:
        dw 0x0410, 0x0411, 0x0412, 0x0413, 0x0414, 0x0415, 0x0416, 0x0417
        dw 0x0418, 0x0419, 0x041a, 0x041b, 0x041c, 0x041d, 0x041e, 0x041f
        dw 0x0420, 0x0421, 0x0422, 0x0423, 0x0424, 0x0425, 0x0426, 0x0427
        dw 0x0428, 0x0429, 0x042a, 0x042b, 0x042c, 0x042d, 0x042e, 0x042f
        dw 0x0430, 0x0431, 0x0432, 0x0433, 0x0434, 0x0435, 0x0436, 0x0437
        dw 0x0438, 0x0439, 0x043a, 0x043b, 0x043c, 0x043d, 0x043e, 0x043f
        dw 0x2591, 0x2592, 0x2593, 0x2502, 0x2524, 0x2561, 0x2562, 0x2556
        dw 0x2555, 0x2563, 0x2551, 0x2557, 0x255d, 0x255c, 0x255b, 0x2510
        dw 0x2514, 0x2534, 0x252c, 0x251c, 0x2500, 0x253c, 0x255e, 0x255f
        dw 0x255a, 0x2554, 0x2569, 0x2566, 0x2560, 0x2550, 0x256c, 0x2567
        dw 0x2568, 0x2564, 0x2565, 0x2559, 0x2558, 0x2552, 0x2553, 0x256b
        dw 0x256a, 0x2518, 0x250c, 0x2588, 0x2584, 0x258c, 0x2590, 0x2580
        dw 0x0440, 0x0441, 0x0442, 0x0443, 0x0444, 0x0445, 0x0446, 0x0447
        dw 0x0448, 0x0449, 0x044a, 0x044b, 0x044c, 0x044d, 0x044e, 0x044f
        dw 0x0401, 0x0451, 0x0404, 0x0454, 0x0407, 0x0457, 0x040e, 0x045e
        dw 0x00b0, 0x2219, 0x00b7, 0x221a, 0x2116, 0x00a4, 0x25a0, 0x00a0

ini_original db '/SYS/SETTINGS/MYKEY.INI', 0
ini_default  db '/MYKEY.INI', 0
ini_main     db 'main', 0
ini_keynum   db 'keynum', 0
ini_keycode  db 'keycode', 0
ini_program  db 'path', 0
ini_param    db 'param', 0
ini_name     db 'name', 0
ini_files    db '/PROGRAMS/FILES.BIN', 0
ini_term     db '/PROGRAMS/TERM.BIN', 0
ini_eolite_bin db '/PROGRAMS/EOLITE.BIN', 0
ini_eolite   db 'file managers/eolite', 0
ini_kfar_bin db '/PROGRAMS/KFAR.BIN', 0
ini_kfar     db 'file managers/kfar', 0
ini_kfm      db 'file managers/kfm', 0
ini_kfm2_bin db '/PROGRAMS/KFM2.BIN', 0
ini_kfm2     db 'file managers/kfm2', 0
ini_terminal db 'terminal', 0
ini_dbgboard db 'develop/dbgboard', 0
ini_board    db '/PROGRAMS/BOARD.BIN', 0
ini_old_volume db '@volume', 0
ini_volume     db '/PROGRAMS/VOLUME.BIN', 0
ini_aliases  dq ini_eolite, ini_eolite_bin, ini_kfar, ini_kfar_bin, ini_kfm, ini_files
             dq ini_kfm2, ini_kfm2_bin, ini_terminal, ini_term, ini_dbgboard, ini_board
             dq ini_old_volume, ini_volume, 0
ini_imported db 'Imported '
.end:
ini_skipped  db '. Skipped '
.end:
ini_save     db '. F4 Save.', 0
.end:
ini_empty    db 'No usable shortcuts in the INI file.', 0
ini_error    db 'Could not read the MyKey INI file.', 0
