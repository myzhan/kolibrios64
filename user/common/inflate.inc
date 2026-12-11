; Streaming DEFLATE. The caller supplies inflate_source_byte.
; INFLATE_ZLIB selects the RFC 1950 wrapper.
; Return EAX = 0..255, -1 for malformed input, or -2 at validated stream end.
; INFLATE_BLOCK_EVENTS additionally returns -3 after a Huffman block and
; -4 after a non-final empty stored block. Both preserve the stream state.
INF_TREE_BYTES = 32 + 288 * 2
INF_WSIZE = 32768

macro inflate_storage
inf_window    rb INF_WSIZE
inf_lit       rb INF_TREE_BYTES
inf_dist      rb INF_TREE_BYTES
inf_codes     rb INF_TREE_BYTES
inf_lengths   rb 320
inf_code_lens rb 19
inf_bits      rd 1
inf_nbits     rd 1
inf_count     rq 1
inf_adler_a   rd 1
inf_adler_b   rd 1
inf_remain    rd 1
inf_back      rd 1
inf_state     db 1
inf_final     db 1
end macro

inflate_start:
        mov     dword [inf_bits], 0
        mov     dword [inf_nbits], 0
        mov     qword [inf_count], 0
        mov     dword [inf_adler_a], 1
        mov     dword [inf_adler_b], 0
        mov     dword [inf_remain], 0
        mov     byte [inf_state], 0
        mov     byte [inf_final], 0
if INFLATE_ZLIB
        call    inflate_source_byte
        test    eax, eax
        js      inflate_bad
        mov     edx, eax
        and     edx, 15
        cmp     edx, 8
        jne     inflate_bad
        cmp     eax, 0x78
        ja      inflate_bad
        push    rax
        call    inflate_source_byte
        pop     rdx
        test    eax, eax
        js      inflate_bad
        test    al, 32
        jnz     inflate_bad
        shl     edx, 8
        or      eax, edx
        xor     edx, edx
        mov     ecx, 31
        div     ecx
        test    edx, edx
        jnz     inflate_bad
end if
        xor     eax, eax
        ret

inflate_next:
        cmp     byte [inf_state], 3
        je      .finished
        cmp     dword [inf_remain], 0
        jne     .run
        cmp     byte [inf_state], 2
        je      .huffman
        cmp     byte [inf_final], 0
        jne     .trailer
        mov     ecx, 3
        call    inflate_bits
        test    eax, eax
        js      inflate_bad
        mov     edx, eax
        and     edx, 1
        mov     [inf_final], dl
        shr     eax, 1
        cmp     eax, 1
        jb      .stored
        je      .fixed
        cmp     eax, 2
        jne     inflate_bad
        call    inflate_dynamic
        jmp     .tree_ready
.fixed:
        call    inflate_fixed
.tree_ready:
        test    eax, eax
        js      inflate_bad
        mov     byte [inf_state], 2
.huffman:
        lea     rdi, [inf_lit]
        call    inflate_symbol
        cmp     eax, 256
        jb      .emit
        je      .end_block
        sub     eax, 257
        cmp     eax, 28
        ja      inflate_bad
        lea     rdx, [length_base]
        movzx   edx, word [rdx + rax*2]
        lea     rcx, [length_extra]
        movzx   ecx, byte [rcx + rax]
        push    rdx
        call    inflate_bits
        pop     rdx
        test    eax, eax
        js      inflate_bad
        add     eax, edx
        mov     [inf_remain], eax
        lea     rdi, [inf_dist]
        call    inflate_symbol
        cmp     eax, 29
        ja      inflate_bad
        lea     rdx, [distance_base]
        movzx   edx, word [rdx + rax*2]
        lea     rcx, [distance_extra]
        movzx   ecx, byte [rcx + rax]
        push    rdx
        call    inflate_bits
        pop     rdx
        test    eax, eax
        js      inflate_bad
        add     eax, edx
        cmp     rax, [inf_count]
        ja      inflate_bad
        mov     [inf_back], eax
.run:
        dec     dword [inf_remain]
        cmp     byte [inf_state], 1
        je      .plain
        mov     eax, dword [inf_count]
        sub     eax, [inf_back]
        and     eax, INF_WSIZE - 1
        lea     rdx, [inf_window]
        movzx   eax, byte [rdx + rax]
        jmp     .emit
.plain:
        call    inflate_source_byte
        test    eax, eax
        js      inflate_bad
.emit:
        lea     rcx, [inf_window]
        mov     edx, dword [inf_count]
        and     edx, INF_WSIZE - 1
        mov     [rcx + rdx], al
        inc     qword [inf_count]
if INFLATE_ZLIB
        mov     ecx, [inf_adler_a]
        add     ecx, eax
        mov     edx, ecx
        sub     edx, 65521
        cmovnc  ecx, edx
        mov     [inf_adler_a], ecx
        add     ecx, [inf_adler_b]
        mov     edx, ecx
        sub     edx, 65521
        cmovnc  ecx, edx
        mov     [inf_adler_b], ecx
end if
        ret
.end_block:
        mov     byte [inf_state], 0
if defined INFLATE_BLOCK_EVENTS
        mov     eax, -3
        ret
else
        jmp     inflate_next
end if
.stored:
        mov     dword [inf_nbits], 0
        mov     dword [inf_bits], 0
        mov     ecx, 16
        call    inflate_bits
        test    eax, eax
        js      inflate_bad
        push    rax
        mov     ecx, 16
        call    inflate_bits
        pop     rdx
        test    eax, eax
        js      inflate_bad
        xor     eax, edx
        cmp     eax, 65535
        jne     inflate_bad
        mov     [inf_remain], edx
        mov     byte [inf_state], 1
if defined INFLATE_BLOCK_EVENTS
        test    edx, edx
        jnz     inflate_next
        cmp     byte [inf_final], 0
        jne     .trailer
        mov     eax, -4
        ret
else
        jmp     inflate_next
end if
.trailer:
if INFLATE_ZLIB
        mov     dword [inf_bits], 0
        mov     dword [inf_nbits], 0
        xor     edx, edx
        mov     ecx, 4
.adler:
        push    rcx
        push    rdx
        call    inflate_source_byte
        pop     rdx
        pop     rcx
        test    eax, eax
        js      inflate_bad
        shl     edx, 8
        or      edx, eax
        loop    .adler
        mov     eax, [inf_adler_b]
        shl     eax, 16
        or      eax, [inf_adler_a]
        cmp     eax, edx
        jne     inflate_bad
end if
        mov     byte [inf_state], 3
.finished:
        mov     eax, -2
        ret

inflate_bad:
        mov     eax, -1
        ret

; ECX requested count, LSB-first within each input byte.
inflate_bits:
        cmp     ecx, [inf_nbits]
        jbe     .ready
.more:
        push    rcx
        call    inflate_source_byte
        pop     rcx
        test    eax, eax
        js      inflate_bad
        push    rcx
        mov     ecx, [inf_nbits]
        shl     eax, cl
        or      [inf_bits], eax
        add     dword [inf_nbits], 8
        pop     rcx
        cmp     ecx, [inf_nbits]
        ja      .more
.ready:
        mov     eax, [inf_bits]
        mov     edx, 1
        shl     edx, cl
        dec     edx
        and     eax, edx
        shr     dword [inf_bits], cl
        sub     [inf_nbits], ecx
        ret

; RSI symbol lengths, ECX symbol count, RDI destination.
inflate_tree:
        push    rbx
        sub     rsp, 32
        mov     r8d, ecx
        mov     rdx, rdi
        xor     eax, eax
        mov     ecx, 8
        rep stosd
        xor     ebx, ebx
.count:
        movzx   eax, byte [rsi + rbx]
        inc     word [rdx + rax*2]
        inc     ebx
        cmp     ebx, r8d
        jb      .count
        mov     word [rdx], 0
        xor     ebx, ebx
        mov     r9d, 1
        mov     ecx, 1
.offset:
        mov     [rsp + rcx*2], bx
        movzx   eax, word [rdx + rcx*2]
        add     ebx, eax
        add     r9d, r9d
        sub     r9d, eax
        js      .bad
        inc     ecx
        cmp     ecx, 16
        jb      .offset
        xor     ebx, ebx
.sort:
        movzx   eax, byte [rsi + rbx]
        test    eax, eax
        jz      .next
        movzx   ecx, word [rsp + rax*2]
        inc     word [rsp + rax*2]
        mov     [rdx + rcx*2 + 32], bx
.next:
        inc     ebx
        cmp     ebx, r8d
        jb      .sort
        xor     eax, eax
        jmp     .out
.bad:
        mov     eax, -1
.out:
        add     rsp, 32
        pop     rbx
        ret

; Decode one symbol from the tree at RDI.
inflate_symbol:
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        mov     r12, rdi
        xor     r13d, r13d              ; transmitted code
        xor     r14d, r14d              ; first code of this length
        xor     r15d, r15d              ; first symbol of this length
        mov     ebx, 1
.bit:
        mov     ecx, 1
        call    inflate_bits
        test    eax, eax
        js      .out
        or      r13d, eax
        movzx   edx, word [r12 + rbx*2]
        mov     eax, r13d
        sub     eax, r14d
        cmp     eax, edx
        jb      .found
        add     r15d, edx
        add     r14d, edx
        shl     r14d, 1
        shl     r13d, 1
        inc     ebx
        cmp     ebx, 16
        jb      .bit
        mov     eax, -1
        jmp     .out
.found:
        add     eax, r15d
        movzx   eax, word [r12 + rax*2 + 32]
.out:
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        ret

inflate_fixed:
        lea     rdi, [inf_lengths]
        mov     eax, 8
        mov     ecx, 144
        rep stosb
        mov     eax, 9
        mov     ecx, 112
        rep stosb
        mov     eax, 7
        mov     ecx, 24
        rep stosb
        mov     eax, 8
        mov     ecx, 8
        rep stosb
        mov     eax, 5
        mov     ecx, 32
        rep stosb
        lea     rsi, [inf_lengths]
        mov     ecx, 288
        lea     rdi, [inf_lit]
        call    inflate_tree
        lea     rsi, [inf_lengths + 288]
        mov     ecx, 32
        lea     rdi, [inf_dist]
        jmp     inflate_tree

inflate_dynamic:
        push    rbx
        push    r12
        push    r13
        push    r14
        push    r15
        mov     ecx, 5
        call    inflate_bits
        cmp     eax, 29
        ja      .bad
        lea     r12d, [rax + 257]
        mov     ecx, 5
        call    inflate_bits
        test    eax, eax
        js      .bad
        lea     r13d, [rax + 1]
        mov     ecx, 4
        call    inflate_bits
        test    eax, eax
        js      .bad
        lea     r14d, [rax + 4]
        lea     rdi, [inf_code_lens]
        mov     ecx, 19
        xor     eax, eax
        rep stosb
        xor     ebx, ebx
.code:
        mov     ecx, 3
        call    inflate_bits
        test    eax, eax
        js      .bad
        lea     rdx, [code_order]
        movzx   edx, byte [rdx + rbx]
        lea     rcx, [inf_code_lens]
        mov     [rcx + rdx], al
        inc     ebx
        cmp     ebx, r14d
        jb      .code
        lea     rsi, [inf_code_lens]
        lea     rdi, [inf_codes]
        mov     ecx, 19
        call    inflate_tree
        test    eax, eax
        js      .bad
        lea     r15d, [r12 + r13]
        xor     ebx, ebx
.length:
        lea     rdi, [inf_codes]
        call    inflate_symbol
        cmp     eax, 15
        jbe     .literal
        cmp     eax, 18
        ja      .bad
        xor     r14d, r14d
        mov     ecx, 3
        cmp     eax, 17
        je      .repeat_short
        ja      .repeat_long
        test    ebx, ebx
        jz      .bad
        lea     rdx, [inf_lengths]
        movzx   r14d, byte [rdx + rbx - 1]
        mov     ecx, 2
.repeat_short:
        call    inflate_bits
        test    eax, eax
        js      .bad
        add     eax, 3
        jmp     .store
.repeat_long:
        mov     ecx, 7
        call    inflate_bits
        test    eax, eax
        js      .bad
        add     eax, 11
        jmp     .store
.literal:
        mov     r14d, eax
        mov     eax, 1
.store:
        lea     edx, [rbx + rax]
        cmp     edx, r15d
        ja      .bad
        lea     rdi, [inf_lengths]
        add     rdi, rbx
        mov     ecx, eax
        mov     eax, r14d
        rep stosb
        mov     ebx, edx
        cmp     ebx, r15d
        jb      .length
        cmp     byte [inf_lengths + 256], 0
        je      .bad
        lea     rsi, [inf_lengths]
        mov     ecx, r12d
        lea     rdi, [inf_lit]
        call    inflate_tree
        test    eax, eax
        js      .bad
        lea     rsi, [inf_lengths]
        add     rsi, r12
        mov     ecx, r13d
        lea     rdi, [inf_dist]
        call    inflate_tree
        jmp     .out
.bad:
        mov     eax, -1
.out:
        pop     r15
        pop     r14
        pop     r13
        pop     r12
        pop     rbx
        ret

code_order db 16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15
length_base dw 3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258
length_extra db 0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0
distance_base dw 1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577
distance_extra db 0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13
