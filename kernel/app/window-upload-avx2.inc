; app_upload_range, only complete 16-pixel groups inside one validated
; source leaf. RAX always points past the compared group on a mismatch.
.wide_group:
        lea     eax,[r9+64]
        cmp     eax,r10d
        ja      .fragment
        vmovdqu ymm0,[rdx+r9]
        vmovdqu ymm1,[rdx+r9+32]
        vpxor   ymm2,ymm0,[rdi+r9]
        vpxor   ymm3,ymm1,[rdi+r9+32]
        vpor    ymm2,ymm2,ymm3
        vptest  ymm2,ymm2
        jnz     .wide_dirty
        mov     r9d,eax
        cmp     eax,r10d
        jb      .wide_group
        jmp     .page_done
.wide_dirty:
        vmovdqu [rdi+r9],ymm0
        vmovdqu [rdi+r9+32],ymm1
        jmp     .dirty

; Match the SSE2 promotion rule exactly, including high-byte changes.
.wide_probe:
        vmovdqu xmm0,[rdx+r9+336]
        vpcmpeqd xmm0,xmm0,[rdi+r9+336]
        vmovdqu xmm1,[rdx+r9+672]
        vpcmpeqd xmm1,xmm1,[rdi+r9+672]
        vmovdqu xmm2,[rdx+r9+1008]
        vpcmpeqd xmm2,xmm2,[rdi+r9+1008]
        vpor    xmm0,xmm0,xmm1
        vpor    xmm0,xmm0,xmm2
        vptest  xmm0,xmm0
        jnz     .changed
        jmp     .promote
