; One complete 16-pixel row. Keep the two halves independent until the
; zero test. The ordinary compare stops at the first row that will move.
.wide_row:
        vmovdqu ymm0,[r8]
        vmovdqu ymm1,[r8+32]
        vpxor   ymm0,ymm0,[r9]
        vpxor   ymm1,ymm1,[r9+32]
        vpor    ymm0,ymm0,ymm1
        vptest  ymm0,ymm0
        jnz     .changed
        add     r8,rbp
        mov     ecx,[video_canvas_stride]
        add     r9,rcx
        dec     edx
        jnz     .wide_row
        jmp     .equal

; Cold motion also needs an exact source description. Once the old
; canvas is known to differ, read only the remaining source rows and
; stop on the first nonuniform pixel. EDX stays nonzero on a mismatch.
.wide_classify:
        vpbroadcastd ymm3,[r8]
        vpxor   ymm4,ymm4,ymm4
.wide_scan:
        vmovdqu ymm0,[r8]
        vmovdqu ymm1,[r8+32]
        vpxor   ymm2,ymm0,[r9]
        vpxor   ymm0,ymm0,ymm3
        vpor    ymm4,ymm4,ymm0
        vpxor   ymm0,ymm1,[r9+32]
        vpxor   ymm1,ymm1,ymm3
        vpor    ymm4,ymm4,ymm1
        vpor    ymm2,ymm2,ymm0
        vptest  ymm2,ymm2
        jnz     .wide_mismatch
        add     r8,rbp
        mov     ecx,[video_canvas_stride]
        add     r9,rcx
        dec     edx
        jnz     .wide_scan
        jmp     .wide_describe
.wide_mismatch:
        vptest  ymm4,ymm4
        jnz     .wide_describe
        cmp     edx,1
        je      .wide_describe
        dec     edx
        add     r8,rbp
        vpxor   ymm0,ymm3,[r8]
        vpxor   ymm1,ymm3,[r8+32]
        vpor    ymm4,ymm0,ymm1
        jmp     .wide_mismatch
.wide_describe:
        vmovd   eax,xmm3
        vptest  ymm4,ymm4
        jz      .store
        bts     rax,32
        jmp     .store
