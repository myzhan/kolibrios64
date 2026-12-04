; Candidate masks cover nine rows, nine columns and nine 3x3 boxes.
; Each byte in work_board is 0..9. Return 1 for consistent givens.
init_masks:
        lea     rdi, [masks]
        mov     ecx, 27
        xor     eax, eax
        rep stosd
        lea     rsi, [work_board]
        xor     edi, edi
.cell:
        movzx   ecx, byte [rsi+rdi]
        test    ecx, ecx
        jz      .next
        cmp     ecx, 9
        ja      .bad
        call    mask_indices
        mov     eax, 1
        shl     eax, cl
        test    [r8], eax
        jnz     .bad
        test    [r9], eax
        jnz     .bad
        test    [r10], eax
        jnz     .bad
        or      [r8], eax
        or      [r9], eax
        or      [r10], eax
.next:
        inc     edi
        cmp     edi, 81
        jb      .cell
        mov     eax, 1
        ret
.bad:
        xor     eax, eax
        ret

; EDI = cell, R8/R9/R10 = pointers to the three masks.
mask_indices:
        lea     rax, [unit_indices]
        movzx   r8d, byte [rax+rdi*4]
        movzx   r9d, byte [rax+rdi*4+1]
        movzx   r10d, byte [rax+rdi*4+2]
        lea     rax, [masks]
        lea     r8, [rax+r8*4]
        lea     r9, [rax+r9*4]
        lea     r10, [rax+r10*4]
        ret

solve:
        call    init_masks
        test    eax, eax
        jz      search_done
        ; Pick the unfilled cell with the fewest candidates. At most 81
        ; levels, each with a bounded register frame; no heap allocation.
search:
        push    r12
        push    r13
        push    r14
        mov     r14d, 10
        xor     edi, edi
.scan:
        cmp     byte [rsi+rdi], 0
        jne     .next
        call    mask_indices
        mov     eax, [r8]
        or      eax, [r9]
        or      eax, [r10]
        not     eax
        and     eax, 0x3fe
        jz      .fail
        popcnt  ecx, eax
        cmp     ecx, r14d
        jae     .next
        mov     r12d, edi
        mov     r13d, eax
        mov     r14d, ecx
        cmp     ecx, 1
        je      .candidate
.next:
        inc     edi
        cmp     edi, 81
        jb      .scan
        cmp     r14d, 10
        je      .success
.candidate:
        mov     edi, r12d
        call    mask_indices
        bsf     ecx, r13d
        btr     r13d, ecx
        mov     byte [rsi+rdi], cl
        mov     r14d, 1
        shl     r14d, cl
        or      [r8], r14d
        or      [r9], r14d
        or      [r10], r14d
        call    search
        test    eax, eax
        jnz     .success
        mov     edi, r12d
        call    mask_indices
        xor     [r8], r14d
        xor     [r9], r14d
        xor     [r10], r14d
        mov     byte [rsi+rdi], 0
        test    r13d, r13d
        jnz     .candidate
.fail:
        xor     eax, eax
        jmp     .out
.success:
        mov     eax, 1
.out:
        pop     r14
        pop     r13
        pop     r12
search_done:
        ret

generate:
.again:
        lea     rdi, [work_board]
        xor     eax, eax
        mov     ecx, 81
        rep stosb
        mov     ebp, 21
.seed:
        mov     ecx, 81
        call    ascl_random
        mov     r12d, eax
        lea     rdi, [work_board]
        cmp     byte [rdi+r12], 0
        jne     .another
        mov     ecx, 9
        call    ascl_random
        inc     eax
        lea     rdi, [work_board]
        mov     [rdi+r12], al
        call    init_masks
        test    eax, eax
        jnz     .another
        lea     rdi, [work_board]
        mov     byte [rdi+r12], 0
.another:
        dec     ebp
        jnz     .seed
        call    solve
        test    eax, eax
        jz      .again
        lea     rsi, [work_board]
        lea     rdi, [solution]
        mov     ecx, 81
        rep movsb
        lea     rdi, [board]
        xor     eax, eax
        mov     ecx, 81
        rep stosb
        mov     eax, [level]
        lea     rsi, [levels]
        movzx   ebp, byte [rsi+rax]
.clue:
        mov     ecx, 81
        call    ascl_random
        lea     rdi, [board]
        lea     rsi, [solution]
        mov     dl, [rsi+rax]
        add     dl, 10
        mov     [rdi+rax], dl          ; repeated draws match the original clue-attempt counts
        dec     ebp
        jnz     .clue
        ret

copy_board:
        lea     rsi, [board]
        lea     rdi, [work_board]
        mov     ecx, 81
.copy:
        lodsb
        cmp     al, 9
        jbe     .write
        sub     al, 10
.write:
        stosb
        loop    .copy
        ret

unit_indices:
        repeat 81, i:0
                db i/9, 9+i mod 9, 18+(i/27)*3+((i mod 9)/3), 0
        end repeat
levels db 80,75,68,59,50,45,40,36,32,25
