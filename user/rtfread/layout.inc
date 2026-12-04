; The BGI font begins at offset 0x80 in LITT.CHR. Its validated, embedded
; directory has offsets followed by widths and relative stroke commands.
BGI_COUNT = 210
BGI_FIRST = 32
bgi_offsets = bgi+0x90
bgi_widths = bgi_offsets+BGI_COUNT*2
bgi_strokes = bgi_widths+BGI_COUNT

; R13 current token. Return EAX advance, EDX line height. Token font scale
; in 8.8 units is also kept at glyph_scale for stroke rendering.
metrics:
        movzx   eax, byte [r13+4]
        imul    eax, [zoom]
        add     eax, 12
        xor     edx, edx
        mov     ecx, 25
        div     ecx
        mov     [glyph_scale], eax
        movzx   ecx, byte [r13]
        cmp     ecx, 9
        je      .tab
        sub     ecx, BGI_FIRST
        cmp     ecx, BGI_COUNT
        mov     edx, '?'-BGI_FIRST
        cmovae  ecx, edx
        lea     rdx, [bgi_widths]
        movzx   ecx, byte [rdx+rcx]
        jmp     .scaled
.tab:
        mov     ecx, 18
.scaled:
        imul    ecx, eax
        add     ecx, 128
        shr     ecx, 8
        mov     edx, 1
        test    ecx, ecx
        cmovz   ecx, edx
        imul    edx, eax, 9
        add     edx, 255
        shr     edx, 8
        add     edx, [pitch]
        mov     eax, ecx
        ret

layout_text:
        xor     r12d, r12d
        mov     r13, [tokens]
        mov     dword [pen_y], 0
        mov     ebp, 1                  ; first line of paragraph
.line:
        cmp     r12d, [n_tokens]
        jae     .done
        mov     [line_start], r12d
        movzx   eax, byte [r13+7]
        add     eax, 15
        mov     [line_left], eax
        test    ebp, ebp
        jz      .margin
        movsx   ecx, word [r13+5]
        add     eax, ecx
        mov     ecx, 5
        cmp     eax, ecx
        cmovl   eax, ecx
        mov     [line_left], eax
.margin:
        mov     [pen_x], eax
        movzx   edx, byte [r13+8]
        mov     ecx, DOC_RIGHT
        sub     ecx, edx
        mov     [line_right], ecx
        movzx   eax, byte [r13+3]
        mov     [line_align], eax
        mov     dword [line_height], 0
        xor     ebp, ebp
.char:
        call    metrics
        mov     ecx, [pen_x]
        cmp     byte [r13], 10
        je      .newline
        lea     esi, [rcx+rax]
        cmp     esi, [line_right]
        jbe     .place
        cmp     r12d, [line_start]
        jne     .flush
.place:
        mov     [pen_x], esi
        jmp     .record
.newline:
        mov     ebp, 1
.record:
        mov     [r13+10], cx
        cmp     edx, [line_height]
        jbe     .next
        mov     [line_height], edx
.next:
        inc     r12d
        add     r13, TOKEN_SIZE
        test    ebp, ebp
        jnz     .flush
        cmp     r12d, [n_tokens]
        jb      .char
.flush:
        mov     eax, [line_right]
        sub     eax, [pen_x]
        xor     ecx, ecx
        cmp     byte [alignless], 0
        jne     .align
        cmp     dword [line_align], 0
        je      .align
        mov     ecx, eax
        cmp     dword [line_align], 2
        je      .align
        sar     ecx, 1
.align:
        mov     eax, [line_height]
        mov     edx, eax
        shr     edx, 2
        sub     eax, edx
        add     eax, [pen_y]
        mov     edx, [line_start]
        shl     edx, 4
        add     rdx, [tokens]
.baselines:
        cmp     rdx, r13
        jae     .advance
        add     [rdx+10], cx
        mov     [rdx+12], eax
        add     rdx, TOKEN_SIZE
        jmp     .baselines
.advance:
        mov     eax, [line_height]
        add     [pen_y], eax
        jmp     .line
.done:
        mov     eax, [pen_y]
        mov     [doc_height], eax
        xor     ecx, ecx
        sub     eax, CLIENT_H-DOC_TOP-5
        cmovs   eax, ecx
        cmp     [scroll], eax
        jbe     .return
        mov     [scroll], eax
.return:
        ret
