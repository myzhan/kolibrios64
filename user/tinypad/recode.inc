; Keys follow the six entries in Tinypad's original Encoding menu.
; A source is explicit so a misinterpreted file can be corrected on open.
recode_from db CLIP_CP866, CLIP_CP1251, CLIP_CP866, CLIP_KOI8R, CLIP_CP1251, CLIP_KOI8R
recode_to   db CLIP_CP1251, CLIP_CP866, CLIP_KOI8R, CLIP_CP866, CLIP_KOI8R, CLIP_CP1251
recode_1 db '1 CP866 > CP1251',0
recode_2 db '2 CP1251 > CP866',0
recode_3 db '3 CP866 > KOI8-R',0
recode_4 db '4 KOI8-R > CP866',0
recode_5 db '5 CP1251 > KOI8-R',0
recode_6 db '6 KOI8-R > CP1251',0
recode_labels dq recode_1, recode_2, recode_3, recode_4, recode_5, recode_6
codec_866 db 'CP866',0
codec_1251 db 'CP1251',0
codec_koi db 'KOI8-R',0
codec_labels dq codec_866, codec_1251, codec_koi
recode_failed db 'Cannot represent all characters. Document unchanged.',0
recode_ok db 'Document converted.',0
input_failed db 'Character unavailable in this encoding.',0

; Each legacy code page has one byte per cell. Keep the actual bytes in the
; document, and maintain a separate lookup for the OEM font and search.
init_display_maps:
        mov     ebx, CLIP_CP1251
.page:
        mov     r12d, 128
.byte:
        mov     [typed_byte], r12b
        lea     rsi, [typed_byte]
        lea     rdi, [typed_byte+1]
        mov     eax, 1
        mov     r9d, ebx
        mov     r8d, CLIP_CP866
        mov     r10d, 1
        call    clipboard_convert
        mov     al, 0
        jc      .store
        mov     al, [typed_byte]
.store:
        lea     rdi, [display_maps]
        mov     edx, ebx
        sub     edx, CLIP_CP1251
        shl     edx, 7
        add     rdi, rdx
        mov     [rdi+r12-128], al
        inc     r12d
        cmp     r12d, 256
        jb      .byte
        inc     ebx
        cmp     ebx, CLIP_KOI8R
        jbe     .page
        ret

; AL = document byte. Return the font byte, zero for an unavailable glyph.
; Preserve the caller's scan counters and pointers.
display_byte:
        cmp     al, 128
        jb      .done
        cmp     byte [doc_codec], CLIP_CP866
        je      .done
        movzx   r11d, byte [doc_codec]
        sub     r11d, CLIP_CP1251
        shl     r11d, 7
        movzx   eax, al
        add     eax, r11d
        lea     r11, [display_maps]
        mov     al, [r11+rax-128]
.done:
        ret

; RSI = OEM keyboard input, EAX byte count. Used before modifying a selection.
encode_input:
        lea     rdi, [candidate]
        mov     r10d, eax
        mov     r9d, CLIP_CP866
        movzx   r8d, byte [doc_codec]
        jmp     clipboard_convert

; EBX = menu index. All six conversions preserve offsets. The shared
; converter commits only after checking every character in the document.
recode_document:
        lea     rsi, [buffer]
        lea     rdi, [candidate]
        lea     rax, [recode_from]
        movzx   r9d, byte [rax+rbx]
        lea     rax, [recode_to]
        movzx   r8d, byte [rax+rbx]
        mov     eax, [length]
        mov     r10d, FILE_CAPACITY
        call    clipboard_convert
        jc      .failed
        mov     [doc_codec], r8b
        ; All three encodings agree on ASCII. Avoid a save prompt for a
        ; change of input encoding on an empty or ASCII-only document.
        lea     rsi, [buffer]
        mov     ecx, [length]
.scan:
        test    ecx, ecx
        jz      .success
        lodsb
        test    al, al
        js      .modified
        dec     ecx
        jmp     .scan
.modified:
        mov     qword [build_owner], 0
        mov     byte [dirty], 1
.success:
        lea     rax, [recode_ok]
        ret
.failed:
        lea     rax, [recode_failed]
        ret

paint_recoding:
        xor     ebx, ebx
.next:
        mov     eax, ebx
        xor     edx, edx
        mov     ecx, 3
        div     ecx
        imul    edi, edx, RECODE_W
        add     edi, 12
        imul    esi, eax, 23
        add     esi, 275
        lea     rcx, [recode_labels]
        mov     rcx, [rcx+rbx*8]
        lea     rax, [recode_from]
        mov     al, [rax+rbx]
        mov     edx, COLOR_MUTED
        cmp     al, [doc_codec]
        jne     .draw
        mov     edx, COLOR_TITLE
.draw:
        call    draw_text
        inc     ebx
        cmp     ebx, 6
        jb      .next
        jmp     present_canvas
