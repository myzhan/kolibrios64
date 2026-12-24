; RSI..R15 bounds the original file. Keep tag names in that buffer so full
; closing names, including namespace prefixes, can be matched without copying.
parse_book:
        xor     eax, eax
        mov     [depth], eax
        mov     [flags], eax
        mov     [sink], eax
        mov     [length], eax
        mov     [section_count], eax
        mov     [toc_index], eax
        mov     [anchor_count], eax
        mov     [link_count], eax
        mov     [external_count], eax
        mov     [description_len], eax
        mov     [have_root], eax
        mov     [have_body], eax
        mov     [encoding], eax
        mov     [is_plain], eax
        mov     byte [description], 0
        mov     rsi, [raw_ptr]
        mov     r15, [raw_end]
        lea     rax, [rsi+3]
        cmp     rax, r15
        ja      .leading
        cmp     word [rsi], 0xbbef
        jne     .leading
        cmp     byte [rsi+2], 0xbf
        jne     .leading
        add     rsi, 3
.leading:
        call    skip_ws
        cmp     rsi, r15
        jae     .bad
        cmp     byte [rsi], '<'
        je      .next
        ; A file explicitly named .fb2 must contain a FictionBook root.
        lea     rdi, [filename]
        mov     ecx, PROCESS_PATH_BYTES
        xor     eax, eax
        repne scasb
        lea     rax, [filename+5]
        cmp     rdi, rax
        jb      .plain
        mov     eax, [rdi-5]
        or      eax, 0x202000
        cmp     eax, '.fb2'
        je      .bad
.plain:
        mov     dword [sink], 1
        mov     dword [is_plain], 1
        jmp     .char
.next:
        cmp     rsi, r15
        jae     .end
        cmp     byte [rsi], '<'
        jne     .char
        cmp     dword [is_plain], 0
        jne     .char
        inc     rsi
        cmp     rsi, r15
        jae     .bad
        cmp     byte [rsi], '?'
        je      .instruction
        cmp     byte [rsi], '!'
        je      .special
        cmp     byte [rsi], '/'
        je      .close
        mov     r12, rsi
        call    scan_name
        jz      .bad
        mov     r13d, ecx
        mov     ebx, [depth]
        cmp     ebx, MAX_DEPTH
        jae     .bad
        lea     rdi, [stack_names]
        mov     [rdi+rbx*8], r12
        lea     rdi, [stack_lens]
        mov     [rdi+rbx*4], r13d
        lea     rdi, [stack_mode]
        mov     eax, [sink]
        mov     [rdi+rbx*4], eax
        lea     rdi, [stack_flags]
        mov     eax, [flags]
        mov     [rdi+rbx*4], eax
        call    tag_kind
        lea     rdi, [stack_kind]
        mov     [rdi+rbx*4], eax
        test    ebx, ebx
        jnz     .nested
        cmp     eax, TAG_ROOT
        jne     .bad
        cmp     [have_root], ebx
        jne     .bad
        inc     dword [have_root]
.nested:
        lea     rdi, [stack_link]
        mov     dword [rdi+rbx*4], 0
        inc     dword [depth]
        call    open_tag
        jc      .bad
        call    read_attributes
        jc      .bad
        test    eax, eax
        jz      .next
        jmp     .pop
.close:
        inc     rsi
        mov     r12, rsi
        call    scan_name
        jz      .bad
        mov     ebx, [depth]
        dec     ebx
        js      .bad
        lea     rdi, [stack_lens]
        cmp     ecx, [rdi+rbx*4]
        jne     .bad
        lea     rdi, [stack_names]
        mov     rdi, [rdi+rbx*8]
        push    rsi
        mov     rsi, r12
        repe cmpsb
        pop     rsi
        jne     .bad
        call    skip_ws
        cmp     rsi, r15
        jae     .bad
        lodsb
        cmp     al, '>'
        jne     .bad
.pop:
        dec     dword [depth]
        mov     ebx, [depth]
        lea     rdi, [stack_link]
        mov     ecx, [rdi+rbx*4]
        test    ecx, ecx
        jz      .closed_link
        dec     ecx
        imul    ecx, 24
        lea     rdi, [links]
        mov     eax, [length]
        mov     [rdi+rcx+16], eax
.closed_link:
        lea     rdi, [stack_kind]
        mov     eax, [rdi+rbx*4]
        cmp     eax, TAG_PAR
        jb      .restore
        cmp     eax, TAG_EMPTY
        ja      .restore
        mov     eax, 10
        call    emit_book_char
        jc      .bad
.restore:
        mov     ebx, [depth]
        lea     rdi, [stack_flags]
        mov     eax, [rdi+rbx*4]
        mov     [flags], eax
        lea     rdi, [stack_mode]
        mov     eax, [rdi+rbx*4]
        mov     [sink], eax
        jmp     .next
.instruction:
        lea     rax, [rsi+2]
        cmp     rax, r15
        ja      .bad
        cmp     word [rsi], '?>'
        je      .skip2
        lea     rax, [rsi+4]
        cmp     rax, r15
        ja      .pi_next
        cmp     dword [rsi], '1251'
        jne     .pi_next
        mov     dword [encoding], 1
.pi_next:
        inc     rsi
        jmp     .instruction
.skip2:
        add     rsi, 2
        jmp     .next
.special:
        lea     rax, [rsi+3]
        cmp     rax, r15
        ja      .bad
        cmp     word [rsi+1], '--'
        jne     .cdata
        add     rsi, 3
.comment:
        lea     rax, [rsi+3]
        cmp     rax, r15
        ja      .bad
        cmp     word [rsi], '--'
        jne     .comment_next
        cmp     byte [rsi+2], '>'
        je      .skip3
.comment_next:
        inc     rsi
        jmp     .comment
.cdata:
        lea     rax, [rsi+8]
        cmp     rax, r15
        ja      .bad
        cmp     dword [rsi], '![CD'
        jne     .bad
        cmp     dword [rsi+4], 'ATA['
        jne     .bad
        add     rsi, 8
.literal:
        lea     rax, [rsi+3]
        cmp     rax, r15
        ja      .bad
        cmp     word [rsi], ']]'
        jne     .literal_char
        cmp     byte [rsi+2], '>'
        je      .skip3
.literal_char:
        call    decode
        jc      .bad
        call    emit_book_char
        jc      .bad
        jmp     .literal
.skip3:
        add     rsi, 3
        jmp     .next
.char:
        cmp     dword [sink], 0
        jne     .content
        ; Outside the root only XML whitespace is legal.
        cmp     dword [depth], 0
        jne     .ignore
        cmp     byte [rsi], 32
        ja      .bad
.ignore:
        inc     rsi
        jmp     .next
.content:
        cmp     dword [is_plain], 0
        jne     .ordinary
        cmp     byte [rsi], '&'
        jne     .ordinary
        call    entity
        jmp     .decoded
.ordinary:
        call    decode
.decoded:
        jc      .bad
        cmp     eax, 32
        jae     .write
        cmp     dword [is_plain], 1
        jne     .space
        cmp     eax, 10
        je      .write
        cmp     eax, 13
        je      .next
.space:
        mov     eax, 32
.write:
        call    emit_book_char
        jc      .bad
        jmp     .next
.end:
        cmp     dword [depth], 0
        jne     .bad
        mov     eax, [have_body]
        or      eax, [is_plain]
        ret
.bad:
        xor     eax, eax
        ret

skip_ws:
        cmp     rsi, r15
        jae     .end
        cmp     byte [rsi], 32
        ja      .end
        inc     rsi
        jmp     skip_ws
.end:
        ret

scan_name:
        xor     ecx, ecx
.next:
        cmp     rsi, r15
        jae     .end
        mov     al, [rsi]
        cmp     al, 32
        jbe     .end
        cmp     al, '/'
        je      .end
        cmp     al, '>'
        je      .end
        cmp     al, '<'
        je      .end
        inc     ecx
        inc     rsi
        jmp     .next
.end:
        test    ecx, ecx
        ret

TAG_ROOT = 1
TAG_BODY = 2
TAG_DESC = 3
TAG_BINARY = 4
TAG_PAR = 5
TAG_TITLE = 6
TAG_EMPTY = 7
TAG_BOLD = 8
TAG_ITALIC = 9
TAG_LINK = 10
TAG_STRIKE = 11
; Look up the local name while preserving R12 and R13 (qualified name).
tag_kind:
        mov     r8, r12
        mov     r9d, r13d
        xor     ecx, ecx
.prefix:
        cmp     ecx, r13d
        jae     .lookup
        cmp     byte [r12+rcx], ':'
        jne     .next_char
        lea     r8, [r12+rcx+1]
        mov     r9d, r13d
        sub     r9d, ecx
        dec     r9d
.next_char:
        inc     ecx
        jmp     .prefix
.lookup:
        lea     r10, [tag_table]
.scan:
        movzx   ecx, byte [r10]
        test    ecx, ecx
        jz      .unknown
        cmp     ecx, r9d
        jne     .more
        xor     edx, edx
.equal:
        mov     al, [r8+rdx]
        cmp     al, [r10+rdx+2]
        jne     .more
        inc     edx
        cmp     edx, ecx
        jb      .equal
        movzx   eax, byte [r10+1]
        ret
.more:
        lea     r10, [r10+rcx+2]
        jmp     .scan
.unknown:
        xor     eax, eax
        ret

open_tag:
        cmp     eax, TAG_BODY
        jne     .desc
        cmp     dword [depth], 2
        jne     .done
        mov     dword [sink], 1
        mov     dword [have_body], 1
        jmp     .newline
.desc:
        cmp     eax, TAG_DESC
        jne     .binary
        cmp     dword [depth], 2
        jne     .done
        mov     dword [sink], 2
        jmp     .done
.binary:
        cmp     eax, TAG_BINARY
        jne     .title
        mov     dword [sink], 0
        jmp     .done
.title:
        cmp     eax, TAG_TITLE
        jne     .par
        or      dword [flags], TITLE or BOLD
        mov     eax, 10
        call    emit_book_char
        jc      .ret
        cmp     dword [sink], 1
        jne     .done
        mov     ecx, [section_count]
        cmp     ecx, MAX_SECTIONS
        jae     .done
        lea     rdi, [section_start]
        mov     eax, [length]
        mov     [rdi+rcx*4], eax
        inc     dword [section_count]
        jmp     .done
.par:
        cmp     eax, TAG_PAR
        je      .newline
        cmp     eax, TAG_EMPTY
        je      .newline
        cmp     eax, TAG_BOLD
        jne     .italic
        or      dword [flags], BOLD
        jmp     .done
.italic:
        cmp     eax, TAG_ITALIC
        jne     .link
        or      dword [flags], ITALIC
        jmp     .done
.link:
        cmp     eax, TAG_LINK
        jne     .strike
        or      dword [flags], LINK
        jmp     .done
.strike:
        cmp     eax, TAG_STRIKE
        jne     .done
        or      dword [flags], STRIKE
.done:
        clc
.ret:
        ret
.newline:
        mov     eax, 10
        jmp     emit_book_char

; Write one CP1251 character or paragraph break, folding XML whitespace.
emit_book_char:
        mov     ecx, [sink]
        test    ecx, ecx
        jz      .done
        cmp     ecx, 2
        je      .description
        mov     ecx, [length]
        mov     rdi, [text_ptr]
        cmp     ecx, TEXT_MAX
        jae     .full
        jmp     .filter
.description:
        mov     ecx, [description_len]
        cmp     ecx, 4095
        jae     .done
        lea     rdi, [description]
.filter:
        cmp     al, 32
        je      .space
        cmp     al, 10
        jne     .store
        test    ecx, ecx
        jz      .done
        cmp     byte [rdi+rcx-1], 10
        je      .done
        jmp     .store
.space:
        test    ecx, ecx
        jz      .done
        cmp     byte [rdi+rcx-1], 32
        jbe     .done
.store:
        mov     [rdi+rcx], al
        cmp     dword [sink], 2
        je      .meta
        mov     rdi, [style_ptr]
        mov     eax, [flags]
        mov     [rdi+rcx], al
        inc     dword [length]
        jmp     .done
.meta:
        mov     byte [rdi+rcx+1], 0
        inc     dword [description_len]
.done:
        clc
        ret
.full:
        stc
        ret

entity:
        inc     rsi
        mov     rdi, rsi
        xor     ecx, ecx
.scan:
        cmp     rsi, r15
        jae     .bad
        lodsb
        cmp     al, ';'
        je      .name
        inc     ecx
        cmp     ecx, 12
        jb      .scan
.bad:
        stc
        ret
.name:
        test    ecx, ecx
        jz      .bad
        cmp     byte [rdi], '#'
        je      .numeric
        mov     eax, '&'
        cmp     ecx, 3
        jne     .two
        cmp     word [rdi], 'am'
        jne     .bad
        cmp     byte [rdi+2], 'p'
        je      .ok
        jmp     .bad
.two:
        cmp     ecx, 2
        jne     .four
        mov     al, '<'
        cmp     word [rdi], 'lt'
        je      .ok
        mov     al, '>'
        cmp     word [rdi], 'gt'
        je      .ok
        jmp     .bad
.four:
        cmp     ecx, 4
        jne     .bad
        mov     al, 34
        cmp     dword [rdi], 'quot'
        je      .ok
        mov     al, 39
        cmp     dword [rdi], 'apos'
        je      .ok
        mov     al, 32
        cmp     dword [rdi], 'nbsp'
        jne     .bad
.ok:
        clc
        ret
.numeric:
        inc     rdi
        dec     ecx
        jz      .bad
        mov     r8d, 10
        cmp     byte [rdi], 'x'
        jne     .start
        mov     r8d, 16
        inc     rdi
        dec     ecx
        jz      .bad
.start:
        xor     eax, eax
.digit:
        movzx   edx, byte [rdi]
        inc     rdi
        sub     edx, '0'
        cmp     edx, 9
        jbe     .add
        or      edx, 32
        sub     edx, 'a'-'0'-10
        cmp     edx, 10
        jb      .bad
.add:
        cmp     edx, r8d
        jae     .bad
        imul    eax, r8d
        add     eax, edx
        cmp     eax, 0x10ffff
        ja      .bad
        loop    .digit
        jmp     to_cp1251

decode:
        movzx   eax, byte [rsi]
        inc     rsi
        test    eax, eax
        jz      .bad
        cmp     eax, 128
        jb      .ok
        cmp     dword [encoding], 1
        je      .ok
        cmp     eax, 0xc2
        jb      .bad
        mov     ecx, 1
        mov     edx, 0x80
        cmp     eax, 0xe0
        jb      .two
        inc     ecx
        mov     edx, 0x800
        cmp     eax, 0xf0
        jb      .three
        cmp     eax, 0xf5
        jae     .bad
        inc     ecx
        mov     edx, 0x10000
        and     eax, 7
        jmp     .bytes
.three:
        and     eax, 15
        jmp     .bytes
.two:
        and     eax, 31
.bytes:
        cmp     rsi, r15
        jae     .bad
        movzx   edi, byte [rsi]
        inc     rsi
        sub     edi, 128
        cmp     edi, 64
        jae     .bad
        shl     eax, 6
        or      eax, edi
        loop    .bytes
        cmp     eax, edx
        jb      .bad
        jmp     to_cp1251
.bad:
        stc
        ret
.ok:
        clc
        ret

to_cp1251:
        test    eax, eax
        jz      decode.bad
        cmp     eax, 128
        jb      decode.ok
        cmp     eax, 0x10ffff
        ja      decode.bad
        lea     edx, [rax-0xd800]
        cmp     edx, 0x800
        jb      decode.bad
        lea     edx, [rax-0x410]
        cmp     edx, 64
        jae     .other
        lea     eax, [rdx+0xc0]
        jmp     decode.ok
.other:
        lea     rdi, [unicode_map]
        lea     r8, [unicode_end]
.next:
        movzx   edx, word [rdi]
        cmp     edx, eax
        je      .found
        ja      .missing
        add     rdi, 3
        cmp     rdi, r8
        jb      .next
.missing:
        mov     eax, '?'
        jmp     decode.ok
.found:
        movzx   eax, byte [rdi+2]
        jmp     decode.ok

tag_table:
        db 11,TAG_ROOT,'FictionBook'
        db 4,TAG_BODY,'body'
        db 11,TAG_DESC,'description'
        db 6,TAG_BINARY,'binary'
        db 10,TAG_BINARY,'stylesheet'
        db 9,TAG_BINARY,'coverpage'
        db 1,TAG_PAR,'p'
        db 1,TAG_PAR,'v'
        db 8,TAG_PAR,'subtitle'
        db 7,TAG_PAR,'section'
        db 6,TAG_PAR,'stanza'
        db 10,TAG_PAR,'book-title'
        db 10,TAG_PAR,'first-name'
        db 11,TAG_PAR,'middle-name'
        db 9,TAG_PAR,'last-name'
        db 5,TAG_PAR,'genre'
        db 10,TAG_PAR,'annotation'
        db 4,TAG_PAR,'date'
        db 11,TAG_PAR,'text-author'
        db 5,TAG_TITLE,'title'
        db 10,TAG_EMPTY,'empty-line'
        db 6,TAG_BOLD,'strong'
        db 8,TAG_ITALIC,'emphasis'
        db 8,TAG_ITALIC,'epigraph'
        db 1,TAG_LINK,'a'
        db 13,TAG_STRIKE,'strikethrough'
        db 0
