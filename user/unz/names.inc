; Preserve the original bytes for local-header comparison. Lists,
; selectors, and FAT32 output use a separately decoded UTF-8 name.
ZIP_UNICODE_PATH = 0x7075

zip_decode_name:
        mov     word [rbp + member_path_length], 0
        lea     rdi, [rbp + member_name]
        movzx   ecx, word [rbp + member_length]
        xor     eax, eax
        repne scasb
        je      .unavailable
        test    word [rbp + member_flags], 0x800
        jnz     .flagged
        mov     eax, ZIP_UNICODE_PATH
        call    zip_find_extra
        test    eax, eax
        jnz     .legacy
        cmp     ecx, 6
        jb      .legacy
        cmp     byte [rdi], 1
        jne     .legacy
        mov     r9d, [rdi + 1]
        lea     r10, [rdi + 5]
        lea     r11d, [rcx - 5]
        call    zip_raw_name_crc
        cmp     eax, r9d
        jne     .legacy
        mov     rsi, r10
        mov     ecx, r11d
        call    zip_check_utf8
        test    eax, eax
        jnz     .legacy
        ; A Unicode spelling cannot turn a regular member into a
        ; directory or drop its directory marker.
        lea     rsi, [rbp + member_name]
        movzx   edx, word [rbp + member_length]
        cmp     byte [rsi + rdx - 1], '/'
        sete    al
        cmp     byte [r10 + r11 - 1], '/'
        sete    dl
        cmp     al, dl
        jne     .legacy
        mov     rsi, r10
        mov     ecx, r11d
        jmp     .copy
.flagged:
        lea     r10, [rbp + member_name]
        movzx   r11d, word [rbp + member_length]
        mov     rsi, r10
        mov     ecx, r11d
        call    zip_check_utf8
        test    eax, eax
        jnz     .unavailable
        mov     rsi, r10
        mov     ecx, r11d
.copy:
        lea     rdi, [rbp + member_path]
        rep movsb
        jmp     .finish
.legacy:
        lea     rsi, [rbp + member_name]
        lea     rdi, [rbp + member_path]
        lea     r8, [rdi + PATH_BYTES - 1]
        lea     r10, [zip_cp437]
        movzx   ecx, word [rbp + member_length]
.character:
        lodsb
        test    al, al
        js      .high
        cmp     rdi, r8
        jae     .unavailable
        stosb
        jmp     .next
.high:
        movzx   eax, al
        movzx   edx, word [r10 + rax*2 - 256]
        mov     eax, edx
        and     eax, 63
        or      eax, 0x80
        shl     eax, 8
        cmp     edx, 0x800
        jae     .three
        lea     r9, [rdi + 2]
        cmp     r9, r8
        ja      .unavailable
        shr     edx, 6
        or      edx, 0xc0
        or      eax, edx
        stosw
        jmp     .next
.three:
        lea     r9, [rdi + 3]
        cmp     r9, r8
        ja      .unavailable
        shr     edx, 6
        mov     r9d, edx
        and     r9d, 63
        or      r9d, 0x80
        shl     eax, 8
        shl     r9d, 8
        shr     edx, 6
        or      edx, 0xe0
        or      eax, r9d
        or      eax, edx
        stosw
        shr     eax, 16
        stosb
.next:
        dec     ecx
        jnz     .character
.finish:
        mov     byte [rdi], 0
        lea     rax, [rbp + member_path]
        sub     rdi, rax
        mov     [rbp + member_path_length], di
        ret
.unavailable:
        lea     rdi, [rbp + member_path]
        lea     rsi, [unavailable_name]
        mov     ecx, unavailable_name_end - unavailable_name
        rep movsb
        ret

zip_raw_name_crc:
        mov     eax, -1
        movzx   ecx, word [rbp + member_length]
        lea     rsi, [rbp + member_name]
        lea     r8, [crc32_table]
.next:
        movzx   edx, byte [rsi]
        inc     rsi
        xor     dl, al
        shr     eax, 8
        xor     eax, [r8 + rdx*4]
        dec     ecx
        jnz     .next
        not     eax
        ret

zip_check_utf8:
        test    ecx, ecx
        jz      zip_error
        cmp     ecx, PATH_BYTES
        jae     zip_error
        jmp     utf8_validate

include '../common/utf8.inc'

unavailable_name db '[Name unavailable]', 0
unavailable_name_end:

; Unicode mappings of the high half of IBM code page 437.
zip_cp437:
        dw 0x00c7, 0x00fc, 0x00e9, 0x00e2, 0x00e4, 0x00e0, 0x00e5, 0x00e7
        dw 0x00ea, 0x00eb, 0x00e8, 0x00ef, 0x00ee, 0x00ec, 0x00c4, 0x00c5
        dw 0x00c9, 0x00e6, 0x00c6, 0x00f4, 0x00f6, 0x00f2, 0x00fb, 0x00f9
        dw 0x00ff, 0x00d6, 0x00dc, 0x00a2, 0x00a3, 0x00a5, 0x20a7, 0x0192
        dw 0x00e1, 0x00ed, 0x00f3, 0x00fa, 0x00f1, 0x00d1, 0x00aa, 0x00ba
        dw 0x00bf, 0x2310, 0x00ac, 0x00bd, 0x00bc, 0x00a1, 0x00ab, 0x00bb
        dw 0x2591, 0x2592, 0x2593, 0x2502, 0x2524, 0x2561, 0x2562, 0x2556
        dw 0x2555, 0x2563, 0x2551, 0x2557, 0x255d, 0x255c, 0x255b, 0x2510
        dw 0x2514, 0x2534, 0x252c, 0x251c, 0x2500, 0x253c, 0x255e, 0x255f
        dw 0x255a, 0x2554, 0x2569, 0x2566, 0x2560, 0x2550, 0x256c, 0x2567
        dw 0x2568, 0x2564, 0x2565, 0x2559, 0x2558, 0x2552, 0x2553, 0x256b
        dw 0x256a, 0x2518, 0x250c, 0x2588, 0x2584, 0x258c, 0x2590, 0x2580
        dw 0x03b1, 0x00df, 0x0393, 0x03c0, 0x03a3, 0x03c3, 0x00b5, 0x03c4
        dw 0x03a6, 0x0398, 0x03a9, 0x03b4, 0x221e, 0x03c6, 0x03b5, 0x2229
        dw 0x2261, 0x00b1, 0x2265, 0x2264, 0x2320, 0x2321, 0x00f7, 0x2248
        dw 0x00b0, 0x2219, 0x00b7, 0x221a, 0x207f, 0x00b2, 0x25a0, 0x00a0
