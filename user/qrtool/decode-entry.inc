; SysV: BGRX, width, height, text[2048], scratch[1 MiB + width*height].
qr_decode:
        test    rdi,rdi
        jz      .bad
        test    rcx,rcx
        jz      .bad
        test    r8,r8
        jz      .bad
        test    esi,esi
        jle     .bad
        test    edx,edx
        jle     .bad
        mov     eax,esi
        mov     edx,edx
        imul    rax,rdx
        cmp     rax,4194304
        ja      .bad
        ; quirc has a bounded 4096-level span fill and a large ECC stream.
        push    rbx
        mov     rbx,rsp
        add     r8,1048576
        mov     rsp,r8
        and     rsp,-16
        call    qr_decode_body
        mov     rsp,rbx
        pop     rbx
        ret
.bad:
        mov     rax,-1
        ret

qr_rint:
        cvtsd2si eax,xmm0
        cvtsi2sd xmm0,eax
        ret
qr_memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret
qr_memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep stosb
        mov     rax,r8
        ret
