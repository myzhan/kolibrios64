; RCX name, EDX length, R8D HTree hash version. Return the major hash in
; EDX. Formats 0..2 use the superblock's signedness flags.
fs_ext_dirhash:
        fs_enter
        sub     rsp,48
        mov     r12,rcx
        mov     r13d,edx
        mov     r14d,r8d
        xor     ebp,ebp                ; unsigned bytes flag
        cmp     r14d,3
        jb      .super_flags
        cmp     r14d,5
        ja      .unsupported
        sub     r14d,3
        jmp     .unsigned
.super_flags:
        test    dword [fs_ext_super_buf+0x160],2
        jz      .algorithm
.unsigned:
        mov     ebp,1
.algorithm:
        test    r14d,r14d
        jz      .legacy
        mov     ebx,32
        cmp     r14d,2
        jne     .seed
        mov     ebx,16
.seed:
        lea     r15,[rsp+32]
        mov     rax,[fs_ext_super_buf+0xec]
        mov     rdx,[fs_ext_super_buf+0xf4]
        mov     rcx,rax
        or      rcx,rdx
        jnz     .save_seed
        mov     rax,0xefcdab8967452301
        mov     rdx,0x1032547698badcfe
.save_seed:
        mov     [r15],rax
        mov     [r15+8],rdx
.chunk:
        mov     eax,r13d
        imul    eax,0x01010101
        mov     edx,r13d
        cmp     edx,ebx
        cmova   edx,ebx
        lea     rdi,[rsp+48]
        mov     rsi,r12
        mov     r9d,ebx
.words:
        mov     r10d,eax
        mov     ecx,4
.bytes:
        test    edx,edx
        jz      .word_ready
        movsx   r8d,byte [rsi]
        test    ebp,ebp
        jz      .append_byte
        movzx   r8d,byte [rsi]
.append_byte:
        shl     r10d,8
        add     r10d,r8d
        inc     rsi
        dec     edx
        dec     ecx
        jnz     .bytes
.word_ready:
        mov     [rdi],r10d
        add     rdi,4
        sub     r9d,4
        jnz     .words
        mov     rcx,r15
        lea     rdx,[rsp+48]
        cmp     r14d,2
        je      .tea
        call    fs_ext_hash_md4
        jmp     .advance
.tea:
        call    fs_ext_hash_tea
.advance:
        add     r12,rbx
        sub     r13d,ebx
        jg      .chunk
        mov     edx,[r15]
        cmp     r14d,2
        je      .normalize
        mov     edx,[r15+4]
        jmp     .normalize
.legacy:
        mov     eax,0x12a3fe2d
        mov     ecx,0x37abe8f9
.legacy_byte:
        movsx   edx,byte [r12]
        test    ebp,ebp
        jz      .legacy_mix
        movzx   edx,byte [r12]
.legacy_mix:
        imul    edx,7152373
        xor     edx,eax
        add     edx,ecx
        jns     .legacy_next
        sub     edx,0x7fffffff
.legacy_next:
        mov     ecx,eax
        mov     eax,edx
        inc     r12
        dec     r13d
        jnz     .legacy_byte
        lea     edx,[rax+rax]
.normalize:
        and     edx,0xfffffffe
        cmp     edx,0xfffffffe
        jne     .valid
        mov     edx,0xfffffffc
.valid:
        xor     eax,eax
        jmp     .out
.unsupported:
        mov     eax,FS_ENOTSUP
.out:
        add     rsp,48
        fs_leave
        ret

; Rotate one half-MD4 step using the four 32-bit state words.
macro ext_md4_round kind, a, b, c, d, word_index, rotation
        if kind = 1
                mov     r12d,c
                xor     r12d,d
                and     r12d,b
                xor     r12d,d
        else if kind = 2
                mov     r12d,b
                or      r12d,c
                and     r12d,d
                mov     r13d,b
                and     r13d,c
                or      r12d,r13d
                add     r12d,0x5a827999
        else
                mov     r12d,b
                xor     r12d,c
                xor     r12d,d
                add     r12d,0x6ed9eba1
        end if
        add     a,r12d
        add     a,[rdx+4*word_index]
        rol     a,rotation
end macro

; RCX 4-word state, RDX 8-word message.
fs_ext_hash_md4:
        fs_enter
        mov     eax,[rcx]
        mov     ebx,[rcx+4]
        mov     esi,[rcx+8]
        mov     edi,[rcx+12]
        ext_md4_round 1,eax,ebx,esi,edi,0,3
        ext_md4_round 1,edi,eax,ebx,esi,1,7
        ext_md4_round 1,esi,edi,eax,ebx,2,11
        ext_md4_round 1,ebx,esi,edi,eax,3,19
        ext_md4_round 1,eax,ebx,esi,edi,4,3
        ext_md4_round 1,edi,eax,ebx,esi,5,7
        ext_md4_round 1,esi,edi,eax,ebx,6,11
        ext_md4_round 1,ebx,esi,edi,eax,7,19
        ext_md4_round 2,eax,ebx,esi,edi,1,3
        ext_md4_round 2,edi,eax,ebx,esi,3,5
        ext_md4_round 2,esi,edi,eax,ebx,5,9
        ext_md4_round 2,ebx,esi,edi,eax,7,13
        ext_md4_round 2,eax,ebx,esi,edi,0,3
        ext_md4_round 2,edi,eax,ebx,esi,2,5
        ext_md4_round 2,esi,edi,eax,ebx,4,9
        ext_md4_round 2,ebx,esi,edi,eax,6,13
        ext_md4_round 3,eax,ebx,esi,edi,3,3
        ext_md4_round 3,edi,eax,ebx,esi,7,9
        ext_md4_round 3,esi,edi,eax,ebx,2,11
        ext_md4_round 3,ebx,esi,edi,eax,6,15
        ext_md4_round 3,eax,ebx,esi,edi,1,3
        ext_md4_round 3,edi,eax,ebx,esi,5,9
        ext_md4_round 3,esi,edi,eax,ebx,0,11
        ext_md4_round 3,ebx,esi,edi,eax,4,15
        add     [rcx],eax
        add     [rcx+4],ebx
        add     [rcx+8],esi
        add     [rcx+12],edi
        fs_leave
        ret

; RCX state, RDX four-word message key. TEA performs 16 update rounds.
fs_ext_hash_tea:
        mov     eax,[rcx]
        mov     r8d,[rcx+4]
        xor     r9d,r9d
        mov     r10d,16
.round:
        add     r9d,0x9e3779b9
        push    rax
        mov     r11d,r8d
        shl     r11d,4
        add     r11d,[rdx]
        lea     eax,[r8+r9]
        xor     r11d,eax
        mov     eax,r8d
        shr     eax,5
        add     eax,[rdx+4]
        xor     r11d,eax
        pop     rax
        add     eax,r11d
        push    r8
        mov     r11d,eax
        shl     r11d,4
        add     r11d,[rdx+8]
        lea     r8d,[rax+r9]
        xor     r11d,r8d
        mov     r8d,eax
        shr     r8d,5
        add     r8d,[rdx+12]
        xor     r11d,r8d
        pop     r8
        add     r8d,r11d
        dec     r10d
        jnz     .round
        add     [rcx],eax
        add     [rcx+4],r8d
        ret
