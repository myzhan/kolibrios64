; VPMOVZXDQ spreads four pixels to the low dword of each qword.
; VPSHUFB duplicates each one in place and optionally converts BGRX.
video_double_bgrx:
        repeat 2
                db 0,1,2,3,0,1,2,3,8,9,10,11,8,9,10,11
        end repeat
video_double_rgbx:
        repeat 2
                db 2,1,0,3,2,1,0,3,10,9,8,11,10,9,8,11
        end repeat

; Native 1:1 spans are multiples of eight pixels. Keep the shadow in
; BGRX and map each changed qword to exactly one output pair. No masked
; memory operations or read/modify/write cycles on framebuffer memory.
video_avx2_shuffle:
        repeat 2
                db 2,1,0,3, 6,5,4,7, 10,9,8,11, 14,13,12,15
        end repeat

macro video_wide_lane rgb*,src*,off*,bit*
        local low_clean, one_low, next_lane
        test    dl,bit
        jnz     low_clean
        test    dl,bit*2
        jnz     one_low
        vmovdqu [rdi+rcx+off],src
        if rgb
                vpshufb src,src,xmm11
        end if
        vmovdqu [r8+rcx+off],src
        jmp     next_lane
one_low:
        vmovq   [rdi+rcx+off],src
        if rgb
                vpshufb src,src,xmm11
        end if
        vmovq   [r8+rcx+off],src
        jmp     next_lane
low_clean:
        test    dl,bit*2
        jnz     next_lane
        vmovhps [rdi+rcx+off+8],src
        if rgb
                vpshufb src,src,xmm11
        end if
        vmovhps [r8+rcx+off+8],src
next_lane:
end macro

macro video_flip_vector rgb*,off*
        vmovdqu ymm9,[rsi+rcx+off]
        if rgb
                vpshufb ymm9,ymm9,ymm11
        end if
        vmovntdq [r8+rcx+off],ymm9
end macro

macro video_flip_edge rgb*
        vmovdqu xmm9,[rsi+rcx]
        if rgb
                vpshufb xmm9,xmm9,xmm11
        end if
        vmovntdq [r8+rcx],xmm9
end macro

macro video_wide_span rgb*
        local stream, bulk, tail, finish, edge, compare, mixed, advance, flip
        cmp     byte [cfl_flip_copy],0
        jne     flip
        mov     byte [rsp+209],1
        jmp     compare
flip:
        ; Native spans cover whole 32-byte groups, but the destination
        ; can start 16 bytes into a group. Peel exactly one XMM at each
        ; end in that case. Never touch pitch padding or a clean gap.
        mov     r12d,eax
        lea     rdx,[r8+rcx]
        test    dl,31
        jz      stream
        video_flip_edge rgb
        add     ecx,16
        sub     eax,16
        cmp     ecx,eax
        je      edge
stream:
        mov     byte [rsp+209],1
        ; Keep the WC stream sequential and branch once per 128 bytes.
        ; Only enter the unrolled loop for complete groups.
        lea     edx,[rcx+128]
        cmp     edx,eax
        ja      tail
bulk:
        repeat 4
                video_flip_vector rgb,(%-1)*32
        end repeat
        mov     ecx,edx
        add     edx,128
        cmp     edx,eax
        jbe     bulk
        cmp     ecx,eax
        je      finish
tail:
        video_flip_vector rgb,0
        add     ecx,32
        cmp     ecx,eax
        jb      tail
finish:
        cmp     eax,r12d
        je      .span_done
edge:
        video_flip_edge rgb
        jmp     .span_done
compare:
        vmovdqu ymm9,[rsi+rcx]
        vpcmpeqq ymm10,ymm9,[rdi+rcx]
        vmovmskpd edx,ymm10
        cmp     edx,15
        je      advance
        test    edx,edx
        jnz     mixed
        vmovdqu [rdi+rcx],ymm9
        if rgb
                vpshufb ymm9,ymm9,ymm11
        end if
        vmovdqu [r8+rcx],ymm9
advance:
        add     ecx,  32
        cmp     ecx,eax
        jb      compare
        jmp     .span_done
mixed:
        ; Two adjacent dirty pairs share a store. Extract the upper lane
        ; before using a VEX.128 shuffle on the low one.
        vextracti128 xmm10,ymm9,1
        video_wide_lane rgb,xmm9,0,1
        video_wide_lane rgb,xmm10,16,4
        jmp     advance
end macro
