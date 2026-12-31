; Prepare an SSSE3 sampling plan from the actual nearest-neighbour map.
; Each entry describes four adjacent destination columns. One source
; window is enough for enlargement and most near-native shrink groups.
; A second window covers groups that straddle more than four source pixels.
; The first render, unaligned ends of damage and older CPUs stay scalar.
video_prepare_shuffle:
        mov     byte [video_shuffle_ready],0
        mov     ecx,[video_logical_width]
        cmp     ecx,8
        jb      .skip
        cmp     ecx,[video_gop_fit_width]
        jne     .ratio
        cmp     dword [video_gop_format],VIDEO_FMT_RGBX
        jne     .skip                    ; existing direct BGRX copy
.ratio:
        mov     eax,[video_gop_fit_width]
        add     eax,eax
        cmp     ecx,eax
        ja      .skip                    ; reduction beyond 2:1
        video_enter
        mov     eax,1
        cpuid
        bt      ecx,9
        jnc     .out
        mov     edi,0x03020100
        cmp     dword [video_gop_format],VIDEO_FMT_RGBX
        jne     .format
        mov     edi,0x03000102           ; exchange R/B and keep G and X
.format:
        mov     r9d,[video_gop_fit_width]
        and     r9d,not 3
        jz      .out
        xor     r8d,r8d
.group:
        mov     r10d,[video_gop_columns+r8*4]
        mov     edx,[video_gop_columns+r8*4+12]
        sub     edx,r10d
        cmp     edx,7
        ja      .out
        ; Clamp the final vector load inside the visible source row.
        ; The packed byte offset has bit 0 set for two-vector groups.
        xor     esi,esi
        cmp     edx,4
        setae   sil
        mov     eax,[video_logical_width]
        lea     edx,[rsi*4+4]
        sub     eax,edx
        cmp     r10d,eax
        cmova   r10d,eax
        lea     eax,[rsi+r10*8]
        mov     [video_shuffle_offset+r8],eax
        ; For a reduction of at most 2:1 each quartet spans at most
        ; seven pixels. Clamp the full VPERMD read even at the right edge.
        ; Keep the SSSE3 table intact for workers without AVX2.
        mov     eax,[video_logical_width]
        cmp     eax,[video_gop_fit_width]
        jbe     .masks
        sub     eax,8
        mov     edx,[video_gop_columns+r8*4]
        cmp     eax,edx
        cmova   eax,edx
        lea     edx,[rax*4]
        mov     [video_reduce_base+r8],edx
        mov     ecx,r8d
.index:
        mov     edx,[video_gop_columns+rcx*4]
        sub     edx,eax
        cmp     edx,7
        ja      .out
        mov     [video_reduce_lane+rcx],dl
        inc     ecx
        test    cl,3
        jnz     .index
.masks:
        mov     ecx,r8d
.lane:
        mov     eax,[video_gop_columns+rcx*4]
        sub     eax,r10d
        mov     edx,eax
        and     eax,3
        imul    eax,eax,0x04040404
        xor     eax,edi
        mov     r11d,0x80808080          ; PSHUFB zeroes unselected bytes
        cmp     edx,4
        jb      .low
        xchg    eax,r11d
.low:
        mov     [video_shuffle_low+rcx*4],eax
        mov     [video_shuffle_high+rcx*4],r11d
        inc     ecx
        test    cl,3
        jnz     .lane
        mov     r8d,ecx
        cmp     r8d,r9d
        jb      .group
        mov     byte [video_shuffle_ready],1
.out:
        video_leave
.skip:
        ret

; EAX selects SSSE3 (0), AVX2 single-window shuffles (1), or AVX2
; reduction (2). Plans clamp every load to the visible source row.
; Return R8D = 1 if a full eight-pixel AVX2 group ran, zero otherwise.
; R8D = first physical column, R9D = number of columns. R12 points at
; the logical row. RDI advances through the output row. Only
; the requested pixels are written, including when both edges are odd.
video_shuffle_row:
        add     r9d,r8d
        mov     ecx,r8d
        lea     esi,[r8+3]
        lea     r8d,[rax+rax]           ; 2/4 = mode, 1 = wide group completed
        and     esi,not 3
        cmp     ecx,esi
        jne     .edge
.blocks:
        mov     esi,r9d
        and     esi,not 3
        cmp     ecx,esi
        jae     .tail
        test    r8d,r8d
        jz      .vector
        ; Each half uses the existing four-pixel PSHUFB plan. Loading
        ; independent windows avoids gathers and a second mask table.
        sub     esi,4
        cmp     ecx,esi
        jae     .quad
        cmp     r8d,4
        je      .reduce
        mov     r8d,1
.pairs:
        mov     edx,[video_shuffle_offset+rcx]
        mov     eax,[video_shuffle_offset+rcx+4]
        shr     edx,1
        shr     eax,1
        vmovdqu xmm9,[r12+rdx]
        vinserti128 ymm9,ymm9,[r12+rax],1
        vpshufb ymm9,ymm9,qqword [video_shuffle_low+rcx*4]
        vmovdqu [rdi],ymm9
        add     rdi,32
        add     ecx,8
        cmp     ecx,esi
        jb      .pairs
        ja      .tail
        jmp     .quad
.reduce:
        ; One packed selector per column, two bounded windows. Each
        ; permutation contributes one half and discards the other.
        mov     r8d,1
.reduce_pairs:
        mov     edx,[video_reduce_base+rcx]
        mov     eax,[video_reduce_base+rcx+4]
        vpmovzxbd ymm10,qword [video_reduce_lane+rcx]
        vpermd  ymm9,ymm10,[r12+rdx]
        vpermd  ymm10,ymm10,[r12+rax]
        vpblendd ymm9,ymm9,ymm10,0xf0
        cmp     dword [video_gop_format],VIDEO_FMT_RGBX
        jne     .reduced
        vpshufb ymm9,ymm9,[video_avx2_shuffle]
.reduced:
        vmovdqu [rdi],ymm9
        add     rdi,32
        add     ecx,8
        cmp     ecx,esi
        jb      .reduce_pairs
        ja      .tail
.quad:
        mov     edx,[video_shuffle_offset+rcx]
        shr     edx,1
        vmovdqu xmm9,[r12+rdx]
        vpshufb xmm9,xmm9,dqword [video_shuffle_low+rcx*4]
        jnc     .store_quad
        vmovdqu xmm10,[r12+rdx+16]
        vpshufb xmm10,xmm10,dqword [video_shuffle_high+rcx*4]
        vpor    xmm9,xmm9,xmm10
.store_quad:
        vmovdqu [rdi],xmm9
        add     rdi,16
        add     ecx,4
        jmp     .tail
.vector:
        mov     edx,[video_shuffle_offset+rcx]
        shr     edx,1
        movdqu  xmm0,[r12+rdx]
        pshufb  xmm0,dqword [video_shuffle_low+rcx*4]
        jnc     .store
        movdqu  xmm1,[r12+rdx+16]
        pshufb  xmm1,dqword [video_shuffle_high+rcx*4]
        por     xmm0,xmm1
.store:
        movdqu  [rdi],xmm0
        add     rdi,16
        add     ecx,4
        cmp     ecx,esi
        jb      .vector
.tail:
        mov     esi,r9d
        cmp     ecx,esi
        jae     .done
.edge:
        mov     eax,[video_gop_columns+rcx*4]
        mov     eax,[r12+rax*4]
        cmp     dword [video_gop_format],VIDEO_FMT_RGBX
        jne     .pixel
        bswap   eax
        ror     eax,8
.pixel:
        stosd
        inc     ecx
        cmp     ecx,r9d
        je      .done
        cmp     ecx,esi
        jb      .edge
        jmp     .blocks
.done:
        and     r8d,1
        ret
