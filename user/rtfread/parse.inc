; RSI input, raw_len length. R15 is always one past the last readable byte.
parse_rtf:
        mov     r15d, [raw_len]
        cmp     r15d, 7
        jb      .bad
        add     r15, rsi
        cmp     dword [rsi], 0x74725c7b ; "{\rt"
        jne     .bad
        cmp     word [rsi+4], 'f1'
        jne     .bad
        xor     eax, eax
        mov     [n_tokens], eax
        mov     [depth], eax
        mov     [fallback], eax
        mov     [n_colors], eax
        mov     qword [style], 0
        mov     qword [style+8], 0
        mov     byte [s_size], 24
        mov     byte [s_uc], 1
        mov     dword [s_page], 1252
        lea     rdi, [colors]
        mov     ecx, 256
        mov     eax, 0x303030
        rep stosd
.scan:
        cmp     rsi, r15
        jae     .bad
        lodsb
        cmp     al, '{'
        je      .push
        cmp     al, '}'
        je      .pop
        cmp     al, 92
        je      .control
        cmp     byte [s_mode], 2
        jne     .ordinary
        cmp     al, ';'
        je      .palette
        jmp     .scan
.ordinary:
        cmp     al, 32
        jb      .scan
.literal:
        cmp     byte [s_mode], 0
        jne     .scan
        cmp     dword [fallback], 0
        je      .ansi
        dec     dword [fallback]
        jmp     .scan
.ansi:
        movzx   eax, al
        cmp     eax, 128
        jb      .emit
        lea     rdx, [from1252-128]
        cmp     dword [s_page], 1251
        jne     .decode
        lea     rdx, [from1251-128]
.decode:
        mov     al, [rdx+rax]
.emit:
        mov     ecx, [n_tokens]
        cmp     ecx, TOKEN_MAX
        jae     .bad
        shl     ecx, 4
        add     rcx, [tokens]
        mov     [rcx], al
        mov     eax, dword [style]
        mov     [rcx+1], eax            ; flags, color, align, half-points
        mov     ax, [s_indent]
        mov     [rcx+5], ax
        mov     al, byte [s_left]
        mov     [rcx+7], al
        mov     al, byte [s_right]
        mov     [rcx+8], al
        inc     dword [n_tokens]
        jmp     .scan
.push:
        mov     eax, [depth]
        cmp     eax, 128
        jae     .bad
        shl     eax, 4
        lea     rdi, [styles]
        mov     rdx, qword [style]
        mov     [rdi+rax], rdx
        mov     rdx, qword [style+8]
        mov     [rdi+rax+8], rdx
        inc     dword [depth]
        jmp     .scan
.pop:
        mov     eax, [depth]
        test    eax, eax
        jz      .bad
        dec     eax
        mov     [depth], eax
        shl     eax, 4
        lea     rdi, [styles]
        mov     rdx, [rdi+rax]
        mov     qword [style], rdx
        mov     rdx, [rdi+rax+8]
        mov     qword [style+8], rdx
        cmp     dword [depth], 0
        jne     .scan
.trailing:
        cmp     rsi, r15
        jae     .ok
        lodsb
        cmp     al, ' '
        ja      .bad
        jmp     .trailing
.ok:
        xor     eax, eax
        ret
.bad:
        mov     eax, -1
        ret

.control:
        cmp     rsi, r15
        jae     .bad
        mov     r12, rsi
        lodsb
        cmp     al, "'"
        je      .hex
        cmp     al, '*'
        je      .skip
        cmp     al, 92
        je      .literal
        cmp     al, '{'
        je      .literal
        cmp     al, '}'
        je      .literal
        cmp     al, '~'
        je      .space
        cmp     al, '_'
        je      .hyphen
        or      al, 32
        sub     al, 'a'
        cmp     al, 25
        ja      .scan
.word:
        cmp     rsi, r15
        jae     .bad
        mov     al, [rsi]
        or      al, 32
        sub     al, 'a'
        cmp     al, 25
        ja      .parameter
        inc     rsi
        jmp     .word
.parameter:
        mov     r13, rsi
        sub     r13, r12                ; control word length
        xor     r14d, r14d              ; signed argument
        xor     ebx, ebx                ; 0 no argument, 1 positive, -1 negative
        cmp     byte [rsi], '-'
        jne     .digits
        mov     ebx, -1
        inc     rsi
.digits:
        cmp     rsi, r15
        jae     .bad
        movzx   eax, byte [rsi]
        sub     eax, '0'
        cmp     eax, 9
        ja      .number_end
        test    ebx, ebx
        jnz     .have_sign
        inc     ebx
.have_sign:
        cmp     r14d, 214748363
        ja      .bad
        imul    r14d, 10
        add     r14d, eax
        inc     rsi
        jmp     .digits
.number_end:
        cmp     byte [rsi], ' '
        jne     .lookup
        inc     rsi
.lookup:
        cmp     ebx, -1
        jne     .find
        neg     r14d
.find:
        lea     rdi, [controls]
.record:
        movzx   ecx, byte [rdi]
        test    ecx, ecx
        jz      .scan
        lea     rdx, [rdi+1+rcx]
        cmp     rcx, r13
        jne     .next_record
        xor     eax, eax
.compare:
        mov     cl, [r12+rax]
        cmp     cl, [rdi+rax+1]
        jne     .next_record
        inc     eax
        cmp     rax, r13
        jb      .compare
        movzx   eax, byte [rdx]
        cmp     al, 1                   ; bin must also skip opaque data in ignored groups
        je      .binary
        cmp     byte [s_mode], 1
        je      .scan
        lea     rcx, [control_handlers]
        jmp     qword [rcx+rax*8]
.next_record:
        lea     rdi, [rdx+1]
        jmp     .record
.binary:
        test    r14d, r14d
        js      .bad
        add     rsi, r14
        cmp     rsi, r15
        ja      .bad
        jmp     .scan
.hex:
        lea     rax, [rsi+2]
        cmp     rax, r15
        ja      .bad
        lodsb
        call    hex_digit
        jc      .bad
        mov     bl, al
        shl     bl, 4
        lodsb
        call    hex_digit
        jc      .bad
        or      al, bl
        jmp     .literal
.skip:
        mov     byte [s_mode], 1
        jmp     .scan
.colortbl:
        mov     byte [s_mode], 2
        xor     eax, eax
        mov     [red], eax
        mov     [green], eax
        mov     [blue], eax
        mov     [n_colors], eax
        jmp     .scan
.palette:
        mov     ecx, [n_colors]
        cmp     ecx, 256
        jae     .scan
        mov     eax, [red]
        shl     eax, 8
        or      eax, [green]
        shl     eax, 8
        or      eax, [blue]
        test    ecx, ecx
        jnz     .rgb
        mov     eax, 0x303030
.rgb:
        lea     rdx, [colors]
        mov     [rdx+rcx*4], eax
        inc     dword [n_colors]
        xor     eax, eax
        mov     [red], eax
        mov     [green], eax
        mov     [blue], eax
        jmp     .scan
.red:
        movzx   eax, r14b
        mov     [red], eax
        jmp     .scan
.green:
        movzx   eax, r14b
        mov     [green], eax
        jmp     .scan
.blue:
        movzx   eax, r14b
        mov     [blue], eax
        jmp     .scan
.plain:
        mov     word [s_flags], 0
        mov     byte [s_size], 24
        jmp     .scan
.pard:
        mov     byte [s_align], 0
        mov     word [s_left], 0
        mov     word [s_right], 0
        mov     word [s_indent], 0
        jmp     .scan
.b:
        mov     al, 1
        jmp     .flag
.i:
        mov     al, 2
        jmp     .flag
.ul:
        mov     al, 4
.flag:
        test    ebx, ebx
        jz      .enable
        test    r14d, r14d
        jnz     .enable
        not     al
        and     [s_flags], al
        jmp     .scan
.enable:
        or      [s_flags], al
        jmp     .scan
.ulnone:
        and     byte [s_flags], not 4
        jmp     .scan
.fs:
        cmp     r14d, 4
        jl      .scan
        cmp     r14d, 128
        ja      .scan
        mov     [s_size], r14b
        jmp     .scan
.cf:
        mov     [s_color], r14b
        jmp     .scan
.qc:
        mov     byte [s_align], 1
        jmp     .scan
.qr:
        mov     byte [s_align], 2
        jmp     .scan
.ql:
        mov     byte [s_align], 0
        jmp     .scan
.li:
        lea     rdi, [s_left]
        jmp     .indent
.ri:
        lea     rdi, [s_right]
        jmp     .indent
.fi:
        lea     rdi, [s_indent]
.indent:
        mov     eax, r14d
        cdq
        mov     ecx, 15
        idiv    ecx
        mov     edx, -120
        lea     rcx, [s_indent]
        cmp     rdi, rcx
        je      .clamp
        xor     edx, edx
.clamp:
        cmp     eax, edx
        cmovl   eax, edx
        mov     edx, 120
        cmp     eax, edx
        cmovg   eax, edx
        mov     [rdi], ax
        jmp     .scan
.cp:
        mov     [s_page], r14d
        jmp     .scan
.uc:
        cmp     r14d, 32
        ja      .scan
        mov     [s_uc], r14b
        jmp     .scan
.unicode:
        movzx   ecx, byte [s_uc]
        mov     [fallback], ecx
        movzx   eax, r14w
        cmp     eax, 128
        jb      .symbol
        sub     eax, 0x400
        cmp     eax, 0x60
        jae     .replacement
        lea     rdx, [cyrillic]
        mov     al, [rdx+rax]
        jmp     .symbol
.replacement:
        mov     al, '?'
        jmp     .symbol
.space:
        mov     al, ' '
        jmp     .literal
.hyphen:
        mov     al, '-'
        jmp     .literal
.par:
        mov     al, 10
        jmp     .symbol
.tab:
        mov     al, 9
        jmp     .symbol
.dash:
        mov     al, '-'
        jmp     .symbol
.quote:
        mov     al, '"'
        jmp     .symbol
.bullet:
        mov     al, 0xf9
.symbol:
        cmp     byte [s_mode], 0
        je      .emit
        jmp     .scan

hex_digit:
        sub     al, '0'
        cmp     al, 9
        jbe     .ok
        or      al, 32
        sub     al, 'a'-'0'
        cmp     al, 5
        ja      .bad
        add     al, 10
.ok:
        clc
        ret
.bad:
        stc
        ret

controls:
        db 7,'fonttbl',0
        db 10,'stylesheet',0
        db 4,'info',0
        db 4,'pict',0
        db 6,'object',0
        db 6,'header',0
        db 6,'footer',0
        db 8,'footnote',0
        db 10,'annotation',0
        db 9,'listtable',0
        db 17,'listoverridetable',0
        db 9,'generator',0
        db 7,'filetbl',0
        db 9,'datastore',0
        db 8,'xmlnstbl',0
        db 9,'themedata',0
        db 18,'colorschememapping',0
        db 7,'fldinst',0
        db 3,'bin',1
        db 8,'colortbl',2
        db 3,'red',3
        db 5,'green',4
        db 4,'blue',5
        db 5,'plain',6
        db 4,'pard',7
        db 1,'b',8
        db 1,'i',9
        db 2,'ul',10
        db 6,'ulnone',11
        db 2,'fs',12
        db 2,'cf',13
        db 2,'qc',14
        db 2,'qr',15
        db 2,'ql',16
        db 2,'qj',16
        db 2,'li',17
        db 2,'ri',18
        db 2,'fi',19
        db 7,'ansicpg',20
        db 2,'uc',21
        db 1,'u',22
        db 3,'par',23
        db 4,'line',23
        db 4,'page',23
        db 3,'tab',24
        db 6,'emdash',25
        db 6,'endash',25
        db 9,'ldblquote',26
        db 9,'rdblquote',26
        db 6,'bullet',27
        db 0
align 8
control_handlers:
        dq parse_rtf.skip
        dq parse_rtf.binary
        dq parse_rtf.colortbl
        dq parse_rtf.red
        dq parse_rtf.green
        dq parse_rtf.blue
        dq parse_rtf.plain
        dq parse_rtf.pard
        dq parse_rtf.b
        dq parse_rtf.i
        dq parse_rtf.ul
        dq parse_rtf.ulnone
        dq parse_rtf.fs
        dq parse_rtf.cf
        dq parse_rtf.qc
        dq parse_rtf.qr
        dq parse_rtf.ql
        dq parse_rtf.li
        dq parse_rtf.ri
        dq parse_rtf.fi
        dq parse_rtf.cp
        dq parse_rtf.uc
        dq parse_rtf.unicode
        dq parse_rtf.par
        dq parse_rtf.tab
        dq parse_rtf.dash
        dq parse_rtf.quote
        dq parse_rtf.bullet
