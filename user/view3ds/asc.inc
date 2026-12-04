; 3D Studio ASCII export. Each named mesh numbers vertices from zero.
; RSI..RDI bounds the file. Parse drawing records within their own lines.
read_asc:
        mov     r15, rdi
        xor     r14d, r14d           ; local vertex base
        xor     r13d, r13d           ; local face base
.line:
        cmp     rsi, r15
        jae     .done
        mov     rdi, rsi
.end:
        cmp     rdi, r15
        jae     .dispatch
        cmp     byte [rdi], 10
        je      .dispatch
        inc     rdi
        jmp     .end
.dispatch:
        mov     r12, rdi
        call    asc_spaces
        lea     rax, [rsi+5]
        cmp     rax, rdi
        ja      .next
        cmp     dword [rsi], 'Tri-'
        je      .object
        cmp     dword [rsi], 'Face'
        je      .face
        cmp     dword [rsi], 'Vert'
        jne     .next
        lea     rax, [rsi+7]
        cmp     rax, rdi
        ja      .next
        cmp     word [rsi+4], 'ex'
        jne     .next
        add     rsi, 6
        call    asc_spaces
        cmp     rsi, rdi
        jae     .next
        cmp     byte [rsi], 'l'       ; Vertex list:
        je      .next
        call    asc_index
        jc      .fail
        add     eax, r14d
        cmp     eax, [vertex_count]
        jne     .fail
        cmp     eax, MAX_VERTICES
        jae     .fail
        shl     eax, 4
        lea     r8, [vertices]
        add     r8, rax
        mov     r9b, 'X'
.coord:
        call    asc_field
        jc      .fail
        call    asc_float
        jc      .fail
        movss   [r8], xmm0
        add     r8, 4
        inc     r9b
        cmp     r9b, 'Z'
        jbe     .coord
        inc     dword [vertex_count]
        jmp     .next
.face:
        add     rsi, 4
        call    asc_spaces
        cmp     rsi, rdi
        jae     .next
        cmp     byte [rsi], 'l'
        je      .next
        call    asc_index
        jc      .fail
        add     eax, r13d
        cmp     eax, [face_count]
        jne     .fail
        cmp     eax, MAX_FACES
        jae     .fail
        imul    eax, 12
        lea     r8, [faces]
        add     r8, rax
        mov     r9b, 'A'
.corner:
        call    asc_field
        jc      .fail
        call    asc_uint
        jc      .fail
        add     eax, r14d
        cmp     eax, [vertex_count]
        jae     .fail
        mov     [r8], eax
        add     r8, 4
        inc     r9b
        cmp     r9b, 'C'
        jbe     .corner
        inc     dword [face_count]
        jmp     .next
.object:
        mov     r14d, [vertex_count]
        mov     r13d, [face_count]
.next:
        lea     rsi, [r12+1]
        jmp     .line
.done:
        mov     eax, 1
        ret
.fail:
        xor     eax, eax
        ret

asc_spaces:
        cmp     rsi, rdi
        jae     .end
        cmp     byte [rsi], 32
        ja      .end
        inc     rsi
        jmp     asc_spaces
.end:
        ret

asc_index:
        call    asc_uint
        jc      .end
        cmp     rsi, rdi
        jae     asc_invalid
        cmp     byte [rsi], ':'
        jne     asc_invalid
        inc     rsi
        clc
.end:
        ret

asc_field:
        call    asc_spaces
        lea     rax, [rsi+2]
        cmp     rax, rdi
        ja      asc_invalid
        cmp     byte [rsi], r9b
        jne     asc_invalid
        cmp     byte [rsi+1], ':'
        jne     asc_invalid
        add     rsi, 2
        call    asc_spaces
        clc
        ret

asc_uint:
        xor     eax, eax
        mov     r11, rsi
.next:
        cmp     rsi, rdi
        jae     .done
        movzx   edx, byte [rsi]
        sub     edx, '0'
        cmp     edx, 9
        ja      .done
        cmp     eax, MAX_VERTICES+MAX_FACES
        ja      asc_invalid
        imul    eax, 10
        add     eax, edx
        inc     rsi
        jmp     .next
.done:
        cmp     r11, rsi
        je      asc_invalid
        clc
        ret
asc_invalid:
        stc
        ret

asc_float:
        cmp     rsi, rdi
        jae     asc_invalid
        xor     ebx, ebx
        cmp     byte [rsi], '-'
        sete    bl
        je      .sign
        cmp     byte [rsi], '+'
        jne     .start
.sign:
        inc     rsi
.start:
        xorps   xmm0, xmm0
        movss   xmm1, [one]
        xor     ecx, ecx              ; bit 0 = saw digit, bit 1 = fractional
.next:
        cmp     rsi, rdi
        jae     .done
        movzx   edx, byte [rsi]
        cmp     dl, '.'
        je      .dot
        sub     edx, '0'
        cmp     edx, 9
        ja      .done
        or      ecx, 1
        cvtsi2ss xmm2, edx
        test    cl, 2
        jnz     .fraction
        mulss   xmm0, [ten]
        jmp     .add
.fraction:
        mulss   xmm1, [tenth]
        mulss   xmm2, xmm1
.add:
        addss   xmm0, xmm2
        inc     rsi
        jmp     .next
.dot:
        test    cl, 2
        jnz     asc_invalid
        or      ecx, 2
        inc     rsi
        jmp     .next
.done:
        test    cl, 1
        jz      asc_invalid
        cmp     rsi, rdi
        jae     .signed
        mov     dl, [rsi]
        or      dl, 0x20
        cmp     dl, 'e'
        jne     .signed
        inc     rsi
        cmp     rsi, rdi
        jae     asc_invalid
        mov     r10b, [rsi]
        cmp     r10b, '-'
        je      .exp_sign
        cmp     r10b, '+'
        jne     .exp_value
.exp_sign:
        inc     rsi
.exp_value:
        call    asc_uint
        jc      asc_invalid
        cmp     eax, 45
        ja      asc_invalid
        test    eax, eax
        jz      .signed
        movss   xmm1, [ten]
        cmp     r10b, '-'
        jne     .power
        movss   xmm1, [tenth]
.power:
        mulss   xmm0, xmm1
        dec     eax
        jnz     .power
.signed:
        test    ebx, ebx
        jz      .ok
        xorps   xmm2, xmm2
        subss   xmm2, xmm0
        movaps  xmm0, xmm2
.ok:
        clc
        ret

; Text STL. A facet contributes exactly three vertices before its endfacet.
ascii_stl:
        mov     r15, rdi
        mov     r13d, -1
.line:
        cmp     rsi, r15
        jae     .done
        mov     rdi, rsi
.end:
        cmp     rdi, r15
        jae     .inspect
        cmp     byte [rdi], 10
        je      .inspect
        inc     rdi
        jmp     .end
.inspect:
        mov     r12, rdi
        call    asc_spaces
        mov     rax, rdi
        sub     rax, rsi
        cmp     eax, 5
        jb      .next
        cmp     dword [rsi], 'face'
        je      .facet
        cmp     eax, 7
        jb      .next
        cmp     dword [rsi], 'vert'
        je      .vertex
        cmp     eax, 8
        jb      .next
        cmp     dword [rsi], 'endf'
        jne     .next
        cmp     dword [rsi+4], 'acet'
        jne     .next
        cmp     r13d, 3
        jne     .fail
        inc     dword [face_count]
        mov     r13d, -1
        jmp     .next
.facet:
        cmp     byte [rsi+4], 't'
        jne     .next
        cmp     r13d, -1
        jne     .fail
        xor     r13d, r13d
        jmp     .next
.vertex:
        cmp     word [rsi+4], 'ex'
        jne     .next
        cmp     byte [rsi+6], 32
        ja      .fail
        cmp     r13d, 3
        jae     .fail
        mov     eax, [vertex_count]
        cmp     eax, MAX_VERTICES
        jae     .fail
        lea     r8, [faces]
        mov     [r8+rax*4], eax
        shl     eax, 4
        lea     r8, [vertices]
        add     r8, rax
        add     rsi, 6
        mov     r9d, 3
.coord:
        call    asc_spaces
        call    asc_float
        jc      .fail
        movss   [r8], xmm0
        add     r8, 4
        dec     r9d
        jnz     .coord
        call    asc_spaces
        cmp     rsi, rdi
        jne     .fail
        inc     r13d
        inc     dword [vertex_count]
.next:
        lea     rsi, [r12+1]
        jmp     .line
.done:
        xor     eax, eax
        cmp     r13d, -1
        sete    al
        ret
.fail:
        xor     eax, eax
        ret
