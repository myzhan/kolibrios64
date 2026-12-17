; /* quirc - QR-code recognition library
;  * Copyright (C) 2010-2012 Daniel Beer <dlbeer@gmail.com>
;  *
;  * Permission to use, copy, modify, and/or distribute this software for any
;  * purpose with or without fee is hereby granted, provided that the above
;  * copyright notice and this permission notice appear in all copies.
;  *
;  * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
;  * WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
;  * MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
;  * ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
;  * WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
;  * ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
;  * OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
;  */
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
; Generated native x86-64 assembly.
quirc_begin:
        push rbp
        mov rbp, rsp
        mov dword[rdi + 24], 2
        and dword[rdi + 4092], 0
        and dword[rdi + 7936], 0
        test rsi, rsi
        je qr_LBB0_2
        mov eax, dword[rdi + 16]
        mov dword[rsi], eax
qr_LBB0_2:
        test rdx, rdx
        je qr_LBB0_4
        mov eax, dword[rdi + 20]
        mov dword[rdx], eax
qr_LBB0_4:
        mov rax, qword[rdi]
        pop rbp
        ret
        align 8
qr_LCPI1_0:
        dq 0xc00c000000000000
qr_LCPI1_2:
        dq 0x3fc999999999999a
qr_LCPI1_3:
        dq 0x3ff0000000000000
qr_LCPI1_4:
        dq 0x4004000000000000
qr_LCPI1_5:
        dq 0x401c000000000000
qr_LCPI1_6:
        dq 0x3f947ae147ae147b
qr_LCPI1_8:
        dq 0x3fe0000000000000
qr_LCPI1_9:
        dq 0x400c000000000000
        align 16
qr_LCPI1_1:
        dq 0x7fffffffffffffff
        dq 0x7fffffffffffffff
qr_LCPI1_7:
        dq 0x8000000000000000
        dq 0x8000000000000000
quirc_end:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1816
        mov r14, rdi
        mov edx, dword[rdi + 20]
        imul edx, dword[rdi + 16]
        xor esi, esi
        lea rdi, [rbp - 1856]
        mov ecx, 256
        xor eax, eax
        rep stosd
        mov rax, qword[r14]
qr_LBB1_1:
        cmp edx, esi
        je qr_LBB1_2
        movzx ecx, byte[rax + rsi]
        inc dword[rbp + 4*rcx - 1856]
        inc rsi
        jmp qr_LBB1_1
qr_LBB1_2:
        xor ecx, ecx
        xor esi, esi
qr_LBB1_3:
        cmp rcx, 256
        je qr_LBB1_4
        mov edi, dword[rbp + 4*rcx - 1856]
        imul edi, ecx
        add esi, edi
        inc rcx
        jmp qr_LBB1_3
qr_LBB1_4:
        mov ecx, esi
        cvtsi2sd xmm0, rcx
        xorpd xmm1, xmm1
        xor esi, esi
        xor edi, edi
        xor ecx, ecx
        xor r8d, r8d
qr_LBB1_5:
        cmp rsi, 256
        je qr_LBB1_10
        mov r9d, dword[rbp + 4*rsi - 1856]
        add edi, r9d
        je qr_LBB1_9
        cmp edx, edi
        je qr_LBB1_10
        mov r10d, edx
        sub r10d, edi
        imul r9d, esi
        add r8d, r9d
        cvtsi2sd xmm2, r8d
        movapd xmm3, xmm0
        subsd xmm3, xmm2
        movd xmm4, r10d
        movd xmm5, edi
        punpckldq xmm5, xmm4
        cvtdq2pd xmm4, xmm5
        unpcklpd xmm2, xmm3
        divpd xmm2, xmm4
        movapd xmm3, xmm2
        unpckhpd xmm3, xmm2
        subsd xmm2, xmm3
        mulsd xmm2, xmm2
        mulsd xmm2, xmm4
        unpckhpd xmm4, xmm4
        mulsd xmm4, xmm2
        ucomisd xmm4, xmm1
        movapd xmm2, xmm1
        cmpnlesd xmm2, xmm4
        movapd xmm3, xmm2
        andnpd xmm3, xmm4
        andpd xmm2, xmm1
        orpd xmm2, xmm3
        movzx ecx, cl
        cmovae ecx, esi
        movapd xmm1, xmm2
qr_LBB1_9:
        inc rsi
        jmp qr_LBB1_5
qr_LBB1_10:
        mov qword[r14 + 8], rax
        xor esi, esi
qr_LBB1_11:
        cmp edx, esi
        je qr_LBB1_12
        cmp byte[rax + rsi], cl
        setb byte[rax + rsi]
        inc rsi
        jmp qr_LBB1_11
qr_LBB1_12:
        lea r12, [rbp - 828]
        lea rax, [r14 + 28]
        mov qword[rbp - 128], rax
        lea rax, [r14 + 4096]
        mov qword[rbp - 120], rax
        xor r15d, r15d
        lea r11, [finder_scan.check]
        xor edx, edx
        mov qword[rbp - 64], r14
qr_LBB1_13:
        cmp edx, dword[r14 + 20]
        jge qr_LBB1_14
        mov eax, dword[r14 + 16]
        mov ecx, eax
        mov dword[rbp - 72], edx
        imul ecx, edx
        movsxd rbx, ecx
        add rbx, qword[r14 + 8]
        xorpd xmm0, xmm0
        movapd dqword[rbp - 832], xmm0
        and dword[rbp - 816], 0
        xor r13d, r13d
        xor edx, edx
        xor edi, edi
        xor r8d, r8d
        mov qword[rbp - 96], rbx
qr_LBB1_28:
        cdqe
        cmp r13, rax
        jge qr_LBB1_56
        mov ecx, r8d
        mov al, byte[rbx + r13]
        xor r8d, r8d
        test al, al
        setne r8b
        test r13, r13
        je qr_LBB1_30
        cmp ecx, r8d
        je qr_LBB1_30
        test al, al
        setne al
        movupd xmm0, dqword[r12]
        movapd dqword[rbp - 832], xmm0
        mov dword[rbp - 816], edi
        inc edx
        cmp edx, 5
        setl cl
        xor r9d, r9d
        or cl, al
        jne qr_LBB1_55
        mov dword[rbp - 88], r8d
        mov dword[rbp - 56], edx
        mov ebx, dword[rbp - 828]
        add ebx, dword[rbp - 832]
        mov r14d, dword[rbp - 820]
        add r14d, edi
        lea eax, [r14 + rbx]
        cdq
        push 4
        pop rsi
        idiv esi
        mov ecx, eax
        lea eax, [rcx + 2*rcx]
        cdq
        idiv esi
        xor esi, esi
        push 1
        pop rdx
qr_LBB1_34:
        cmp rsi, 20
        je qr_LBB1_36
        mov r8d, dword[rbp + rsi - 832]
        mov r9d, dword[rsi + r11]
        imul r9d, ecx
        mov r10d, r9d
        sub r10d, eax
        add r9d, eax
        cmp r8d, r9d
        cmovg edx, r15d
        cmp r8d, r10d
        cmovl edx, r15d
        add rsi, 4
        jmp qr_LBB1_34
qr_LBB1_30:
        mov r9d, edi
qr_LBB1_55:
        inc r9d
        inc r13
        mov eax, dword[r14 + 16]
        mov edi, r9d
        jmp qr_LBB1_28
qr_LBB1_36:
        test edx, edx
        je qr_LBB1_37
        mov esi, r13d
        sub esi, edi
        mov r12, qword[rbp - 64]
        mov rdi, r12
        mov edx, dword[rbp - 72]
        call region_code
        mov dword[rbp - 80], eax
        add r14d, dword[rbp - 824]
        mov esi, r13d
        sub esi, r14d
        mov rdi, r12
        mov edx, dword[rbp - 72]
        call region_code
        mov dword[rbp - 48], eax
        add ebx, r14d
        mov r14, r12
        mov esi, r13d
        sub esi, ebx
        mov rdi, r12
        mov edx, dword[rbp - 72]
        call region_code
        test eax, eax
        js qr_LBB1_40
        mov ecx, dword[rbp - 80]
        test ecx, ecx
        lea r12, [rbp - 828]
        lea r11, [finder_scan.check]
        mov rbx, qword[rbp - 96]
        mov edx, dword[rbp - 56]
        mov r8d, dword[rbp - 88]
        mov r9d, 0
        js qr_LBB1_55
        mov esi, dword[rbp - 48]
        test esi, esi
        js qr_LBB1_55
        cmp eax, ecx
        jne qr_LBB1_55
        cmp eax, esi
        je qr_LBB1_55
        mov r10d, esi
        shl r10, 4
        mov rax, qword[rbp - 128]
        cmp dword[rax + r10 + 12], 0
        jns qr_LBB1_55
        mov esi, ecx
        shl rsi, 4
        lea rdi, [rax + rsi]
        cmp dword[rdi + 12], 0
        jns qr_LBB1_55
        add r10, rax
        imul eax, dword[r10 + 8], 100
        cdq
        idiv dword[rdi + 8]
        add eax, -71
        cmp eax, -61
        jb qr_LBB1_48
        movsxd rax, dword[r14 + 4092]
        cmp rax, 31
        jle qr_LBB1_50
qr_LBB1_48:
        mov edx, dword[rbp - 56]
        jmp qr_LBB1_55
qr_LBB1_37:
        mov r14, qword[rbp - 64]
qr_LBB1_38:
        mov rbx, qword[rbp - 96]
qr_LBB1_54:
        mov edx, dword[rbp - 56]
        mov r8d, dword[rbp - 88]
        xor r9d, r9d
        jmp qr_LBB1_55
qr_LBB1_40:
        lea r12, [rbp - 828]
        lea r11, [finder_scan.check]
        jmp qr_LBB1_38
qr_LBB1_50:
        lea edx, [rax + 1]
        mov dword[r14 + 4092], edx
        imul rdx, rax, 120
        mov qword[rbp - 112], rdi
        mov rdi, qword[rbp - 120]
        lea r8, [rdi + rdx]
        add r8, 8
        xorpd xmm0, xmm0
        movupd dqword[r8 + 96], xmm0
        movupd dqword[r8 + 80], xmm0
        movupd dqword[r8 + 64], xmm0
        movupd dqword[r8 + 48], xmm0
        movupd dqword[r8 + 32], xmm0
        movupd dqword[r8 + 16], xmm0
        movupd dqword[r8], xmm0
        or dword[r8 + 104], -1
        mov dword[r8 - 8], ecx
        mov r9d, dword[rbp - 48]
        mov dword[r8 - 4], r9d
        mov dword[r10 + 12], eax
        mov dword[r14 + rsi + 40], eax
        lea rax, [rbp - 1848]
        movupd dqword[rax], xmm0
        mov qword[rbp - 136], r8
        mov qword[rbp - 1832], r8
        mov rax, qword[r10]
        mov qword[rbp - 1856], rax
        or dword[rbp - 1848], -1
        lea rax, [rdi + rdx]
        mov qword[rbp - 48], rax
        mov rax, qword[rbp - 112]
        mov esi, dword[rax]
        mov rax, qword[rbp - 112]
        mov edx, dword[rax + 4]
        mov rdi, r14
        push 1
        pop r8
        lea r9, [find_one_corner]
        push 0
        lea rax, [rbp - 1856]
        push rax
        call flood_fill_seed
        mov rdi, qword[rbp - 112]
        add rsp, 16
        mov rax, qword[rbp - 1832]
        movq xmm0, qword[rax]
        movq xmm1, qword[rbp - 1856]
        psubd xmm0, xmm1
        movq qword[rbp - 1856], xmm0
        xor eax, eax
qr_LBB1_51:
        cmp rax, 4
        je qr_LBB1_53
        mov rcx, qword[rbp - 1832]
        mov rdx, qword[rdi]
        mov qword[rcx + 8*rax], rdx
        inc rax
        jmp qr_LBB1_51
qr_LBB1_53:
        mov esi, dword[rdi]
        mov edx, dword[rdi + 4]
        mov eax, dword[rbp - 1856]
        mov ecx, dword[rbp - 1852]
        mov edi, edx
        imul edi, eax
        imul eax, esi
        mov r8d, ecx
        imul r8d, edx
        add r8d, eax
        mov dword[rbp - 1848], r8d
        neg r8d
        mov dword[rbp - 1840], r8d
        imul ecx, esi
        sub edi, ecx
        mov dword[rbp - 1844], edi
        neg edi
        mov dword[rbp - 1836], edi
        mov rdi, r14
        push 1
        pop rcx
        mov r8d, dword[rbp - 80]
        lea r9, [find_other_corners]
        push 0
        lea rax, [rbp - 1856]
        push rax
        call flood_fill_seed
        pop rax
        pop rcx
        mov rax, qword[rbp - 48]
        lea rdi, [rax + 48]
        mov qword[rbp - 80], rdi
        mov rsi, qword[rbp - 136]
        movsd xmm0, qword[qr_LCPI1_5]
        movaps xmm1, xmm0
        call perspective_setup
        mov rsi, qword[rbp - 48]
        add rsi, 40
        mov rdi, qword[rbp - 80]
        movsd xmm0, qword[qr_LCPI1_9]
        movapd xmm1, xmm0
        call perspective_map
        lea r11, [finder_scan.check]
        jmp qr_LBB1_54
qr_LBB1_56:
        mov edx, dword[rbp - 72]
        inc edx
        jmp qr_LBB1_13
qr_LBB1_14:
        lea rax, [r14 + 7944]
        mov qword[rbp - 304], rax
        lea rax, [r14 + 4144]
        mov qword[rbp - 112], rax
        lea rax, [r14 + 8008]
        mov qword[rbp - 296], rax
        lea rax, [r14 + 4136]
        mov qword[rbp - 312], rax
        lea rax, [r14 + 4108]
        mov qword[rbp - 136], rax
        movsd xmm3, qword[qr_LCPI1_3]
        movapd xmm4, dqword[qr_LCPI1_1]
        movsd xmm5, qword[qr_LCPI1_4]
        xor eax, eax
qr_LBB1_15:
        movsxd rbx, dword[r14 + 4092]
        cmp rax, rbx
        jge qr_LBB1_123
        mov qword[rbp - 88], rax
        imul rcx, rax, 120
        mov rax, qword[rbp - 120]
        cmp dword[rax + rcx + 112], 0
        jns qr_LBB1_122
        mov rax, qword[rbp - 120]
        mov qword[rbp - 56], rcx
        add rax, rcx
        add rax, 48
        mov qword[rbp - 72], rax
        xor r14d, r14d
        mov r15, qword[rbp - 312]
        xor r12d, r12d
        xor r13d, r13d
        mov rax, qword[rbp - 88]
qr_LBB1_18:
        cmp rbx, r14
        je qr_LBB1_57
        cmp rax, r14
        je qr_LBB1_26
        cmp dword[r15 + 72], 0
        jns qr_LBB1_26
        mov rdi, qword[rbp - 72]
        mov rsi, r15
        lea rdx, [rbp - 288]
        lea rcx, [rbp - 224]
        call perspective_unmap
        movsd xmm0, qword[rbp - 288]
        movsd xmm2, qword[qr_LCPI1_0]
        addsd xmm0, xmm2
        movapd xmm3, dqword[qr_LCPI1_1]
        andpd xmm0, xmm3
        movsd xmm1, qword[rbp - 224]
        addsd xmm1, xmm2
        andpd xmm1, xmm3
        movapd xmm2, xmm1
        mulsd xmm2, qword[qr_LCPI1_2]
        ucomisd xmm2, xmm0
        jbe qr_LBB1_23
        movsxd rax, r13d
        inc r13d
        shl rax, 4
        mov dword[rbp + rax - 1856], r14d
        movsd qword[rbp + rax - 1848], xmm1
qr_LBB1_23:
        movapd xmm2, xmm0
        mulsd xmm2, qword[qr_LCPI1_2]
        ucomisd xmm2, xmm1
        movsd xmm3, qword[qr_LCPI1_3]
        movapd xmm4, dqword[qr_LCPI1_1]
        movsd xmm5, qword[qr_LCPI1_4]
        jbe qr_LBB1_25
        movsxd rax, r12d
        inc r12d
        shl rax, 4
        mov dword[rbp + rax - 832], r14d
        movsd qword[rbp + rax - 824], xmm0
qr_LBB1_25:
        mov rax, qword[rbp - 88]
qr_LBB1_26:
        inc r14
        add r15, 120
        jmp qr_LBB1_18
qr_LBB1_57:
        mov dword[rbp - 1344], r13d
        mov dword[rbp - 320], r12d
        test r13d, r13d
        setne al
        test r12d, r12d
        setne cl
        and cl, al
        cmp cl, 1
        mov r14, qword[rbp - 64]
        mov rdi, qword[rbp - 56]
        jne qr_LBB1_122
        test r13d, r13d
        mov eax, 0
        cmovle r13d, eax
        test r12d, r12d
        cmovle r12d, eax
        shl r12, 4
        xorpd xmm0, xmm0
        xor ecx, ecx
        push -1
        pop rbx
        mov eax, ebx
qr_LBB1_59:
        cmp rcx, r13
        je qr_LBB1_68
        mov rdx, rcx
        shl rdx, 4
        add rdx, rbp
        add rdx, -1856
        xor esi, esi
qr_LBB1_61:
        cmp r12, rsi
        je qr_LBB1_67
        movsd xmm2, qword[rdx + 8]
        divsd xmm2, qword[rbp + rsi - 824]
        movapd xmm1, xmm3
        subsd xmm1, xmm2
        andpd xmm1, xmm4
        ucomisd xmm1, xmm5
        ja qr_LBB1_66
        test eax, eax
        js qr_LBB1_65
        ucomisd xmm0, xmm1
        jbe qr_LBB1_66
qr_LBB1_65:
        mov eax, dword[rdx]
        mov ebx, dword[rbp + rsi - 832]
        movapd xmm0, xmm1
qr_LBB1_66:
        add rsi, 16
        jmp qr_LBB1_61
qr_LBB1_67:
        inc rcx
        jmp qr_LBB1_59
qr_LBB1_68:
        test eax, eax
        js qr_LBB1_122
        test ebx, ebx
        js qr_LBB1_122
        movsxd rcx, dword[r14 + 7936]
        cmp rcx, 7
        jg qr_LBB1_122
        mov qword[rbp - 96], rcx
        mov ecx, eax
        imul rcx, rcx, 120
        mov r15, qword[r14 + rcx + 4136]
        mov r13, r15
        shr r13, 32
        mov ecx, ebx
        imul rcx, rcx, 120
        mov esi, dword[r14 + rcx + 4136]
        mov r8d, dword[r14 + rcx + 4140]
        sub esi, r15d
        sub r8d, r13d
        mov ecx, r15d
        sub ecx, dword[r14 + rdi + 4136]
        mov qword[rbp - 72], r8
        imul ecx, r8d
        mov edx, dword[r14 + rdi + 4140]
        sub edx, r13d
        mov r12d, esi
        imul edx, esi
        add edx, ecx
        test edx, edx
        jle qr_LBB1_72
        neg r12d
        mov rcx, qword[rbp - 72]
        neg ecx
        mov qword[rbp - 72], rcx
        mov esi, eax
        jmp qr_LBB1_74
qr_LBB1_72:
        mov esi, ebx
        mov ebx, eax
qr_LBB1_74:
        mov rdx, qword[rbp - 96]
        lea eax, [rdx + 1]
        mov rcx, qword[rbp - 64]
        mov dword[rcx + 7936], eax
        shl rdx, 7
        mov rax, qword[rbp - 304]
        lea rcx, [rax + rdx]
        mov qword[rbp - 48], rcx
        mov qword[rbp - 56], rdx
        lea rcx, [rax + rdx + 16]
        xorpd xmm0, xmm0
        movupd dqword[rcx + 96], xmm0
        movupd dqword[rcx + 80], xmm0
        movupd dqword[rcx + 64], xmm0
        movupd dqword[rcx + 48], xmm0
        movupd dqword[rcx + 32], xmm0
        movupd dqword[rcx + 16], xmm0
        movupd dqword[rcx], xmm0
        mov dword[rcx - 16], ebx
        mov rax, qword[rbp - 88]
        mov dword[rcx - 12], eax
        mov dword[rbp - 100], esi
        mov dword[rcx - 8], esi
        mov qword[rbp - 176], rcx
        or dword[rcx - 4], -1
        xor ecx, ecx
qr_LBB1_75:
        cmp rcx, 3
        je qr_LBB1_82
        mov rax, qword[rbp - 48]
        mov qword[rbp - 80], rcx
        movsxd rax, dword[rax + 4*rcx]
        imul rax, rax, 120
        mov rcx, qword[rbp - 120]
        lea r14, [rcx + rax]
        lea rsi, [rcx + rax]
        add rsi, 8
        add rax, qword[rbp - 136]
        xor ecx, ecx
        mov edx, 2147483647
        xor edi, edi
qr_LBB1_77:
        cmp rcx, 4
        je qr_LBB1_78
        mov r8d, r15d
        sub r8d, dword[rax + 8*rcx - 4]
        imul r8d, dword[rbp - 72]
        mov r9d, dword[rax + 8*rcx]
        sub r9d, r13d
        imul r9d, r12d
        add r9d, r8d
        test rcx, rcx
        sete r8b
        cmp r9d, edx
        setl r10b
        or r10b, r8b
        cmovne edx, r9d
        cmovne edi, ecx
        inc rcx
        jmp qr_LBB1_77
qr_LBB1_78:
        mov eax, edi
        xor ecx, ecx
qr_LBB1_79:
        cmp rcx, 4
        je qr_LBB1_81
        lea edx, [rax + rcx]
        and edx, 3
        mov rdx, qword[rsi + 8*rdx]
        mov qword[rbp + 8*rcx - 288], rdx
        inc rcx
        jmp qr_LBB1_79
qr_LBB1_81:
        movaps xmm0, dqword[rbp - 288]
        movaps xmm1, dqword[rbp - 272]
        movups dqword[rsi + 16], xmm1
        movups dqword[rsi], xmm0
        lea rdi, [r14 + 48]
        movsd xmm0, qword[qr_LCPI1_5]
        movapd xmm1, xmm0
        call perspective_setup
        mov rax, qword[rbp - 96]
        mov dword[r14 + 112], eax
        mov rcx, qword[rbp - 80]
        inc rcx
        jmp qr_LBB1_75
qr_LBB1_82:
        mov rax, qword[rbp - 48]
        lea r14, [rax + 24]
        xor r15d, r15d
        mov qword[rbp - 80], r14
qr_LBB1_83:
        cmp r15, 24
        je qr_LBB1_85
        mov r13, rax
        movsxd rax, dword[rax]
        imul rdi, rax, 120
        add rdi, qword[rbp - 112]
        lea rax, [measure_timing_pattern.us]
        movsd xmm0, qword[r15 + rax]
        lea rax, [measure_timing_pattern.vs]
        movsd xmm1, qword[r15 + rax]
        mov rsi, r14
        call perspective_map
        mov rax, r13
        add r14, 8
        add r15, 8
        add rax, 4
        jmp qr_LBB1_83
qr_LBB1_85:
        mov r15, qword[rbp - 48]
        lea r14, [r15 + 32]
        lea rdx, [r15 + 40]
        mov rdi, qword[rbp - 64]
        mov rsi, r14
        call timing_scan
        mov r13d, eax
        mov dword[r15 + 48], eax
        mov rdi, qword[rbp - 64]
        mov rsi, r14
        mov rdx, qword[rbp - 80]
        call timing_scan
        mov dword[r15 + 52], eax
        cmp eax, r13d
        cmovg r13d, eax
        test r13d, r13d
        js qr_LBB1_86
        lea ecx, [2*r13 - 2]
        cmp ecx, 163
        jg qr_LBB1_86
        mov eax, ecx
        cdq
        push 4
        pop rsi
        idiv esi
        lea eax, [4*rax + 17]
        mov rdx, qword[rbp - 48]
        mov dword[rdx + 56], eax
        mov eax, ebx
        imul rax, rax, 120
        mov edx, dword[rbp - 100]
        imul r9, rdx, 120
        mov r15, qword[rbp - 120]
        mov edi, dword[r15 + rax + 20]
        mov r8d, dword[r15 + rax + 12]
        mov r11d, dword[r15 + rax + 16]
        sub r8d, edi
        mov edx, r11d
        sub edx, dword[r15 + rax + 8]
        mov ebx, dword[r15 + r9 + 32]
        mov esi, dword[r15 + r9 + 36]
        mov r10d, esi
        sub r10d, dword[r15 + r9 + 12]
        mov eax, ebx
        sub eax, dword[r15 + r9 + 8]
        mov r15d, eax
        imul r15d, r8d
        mov r9d, r10d
        imul r9d, edx
        add r9d, r15d
        je qr_LBB1_86
        imul ebx, r10d
        imul esi, eax
        sub esi, ebx
        imul r11d, r8d
        imul edi, edx
        add edi, r11d
        imul eax, edi
        imul edx, esi
        sub eax, edx
        cdq
        idiv r9d
        mov rbx, qword[rbp - 48]
        mov dword[rbx + 16], eax
        imul edi, r10d
        imul esi, r8d
        add esi, edi
        mov eax, esi
        cdq
        idiv r9d
        mov dword[rbx + 20], eax
        cmp ecx, 8
        mov r15, qword[rbp - 128]
        jl qr_LBB1_105
        movsxd rax, dword[rbx]
        movsxd r14, dword[rbx + 8]
        mov rcx, qword[rbx + 16]
        mov qword[rbp - 80], rcx
        mov qword[rbp - 224], rcx
        imul r13, rax, 120
        mov rbx, qword[rbp - 112]
        add r13, rbx
        mov rdi, r13
        lea rsi, [rbp - 224]
        lea rdx, [rbp - 152]
        lea rcx, [rbp - 144]
        call perspective_unmap
        movsd xmm0, qword[rbp - 152]
        movsd xmm1, qword[rbp - 144]
        movsd xmm2, qword[qr_LCPI1_3]
        addsd xmm1, xmm2
        mov rdi, r13
        lea rsi, [rbp - 288]
        call perspective_map
        imul r13, r14, 120
        add r13, rbx
        mov rdi, r13
        lea rsi, [rbp - 224]
        lea rdx, [rbp - 152]
        lea rcx, [rbp - 144]
        call perspective_unmap
        movsd xmm0, qword[rbp - 152]
        addsd xmm0, qword[qr_LCPI1_3]
        movsd xmm1, qword[rbp - 144]
        mov rdi, r13
        lea rsi, [rbp - 184]
        call perspective_map
        mov rsi, qword[rbp - 80]
        mov eax, dword[rbp - 288]
        mov ecx, dword[rbp - 284]
        sub eax, esi
        mov r8, rsi
        shr r8, 32
        mov edx, r8d
        sub edx, dword[rbp - 180]
        imul edx, eax
        sub ecx, r8d
        mov eax, dword[rbp - 184]
        sub eax, esi
        imul eax, ecx
        add eax, edx
        mov edi, eax
        neg edi
        cmovs edi, eax
        imul r9d, edi, 100
        mov eax, edi
        cdq
        push 2
        pop rcx
        idiv ecx
        mov dword[rbp - 100], eax
        add edi, edi
        mov dword[rbp - 168], edi
        xor edx, edx
        push 1
        pop rcx
        mov dword[rbp - 156], r9d
qr_LBB1_93:
        mov eax, ecx
        imul eax, ecx
        cmp eax, r9d
        jge qr_LBB1_102
        mov dword[rbp - 164], edx
        movsxd rax, edx
        mov qword[rbp - 80], rax
        test ecx, ecx
        mov ebx, 0
        mov dword[rbp - 160], ecx
        cmovg ebx, ecx
qr_LBB1_95:
        sub ebx, 1
        jb qr_LBB1_101
        mov rdi, qword[rbp - 64]
        mov r13, rsi
        mov r15, r8
        mov edx, r8d
        call region_code
        test eax, eax
        js qr_LBB1_100
        mov esi, eax
        mov rcx, rsi
        shl rcx, 4
        mov rdx, qword[rbp - 64]
        mov ecx, dword[rdx + rcx + 36]
        cmp ecx, dword[rbp - 100]
        jl qr_LBB1_100
        cmp ecx, dword[rbp - 168]
        jle qr_LBB1_99
qr_LBB1_100:
        lea rax, [find_alignment_pattern.dx_map]
        mov rsi, r13
        mov rcx, qword[rbp - 80]
        add esi, dword[rax + 4*rcx]
        lea rax, [find_alignment_pattern.dy_map]
        mov r8, r15
        add r8d, dword[rax + 4*rcx]
        jmp qr_LBB1_95
qr_LBB1_101:
        mov eax, dword[rbp - 164]
        inc eax
        cdq
        push 4
        pop rcx
        idiv ecx
        mov eax, edx
        not eax
        and eax, 1
        mov ecx, dword[rbp - 160]
        add ecx, eax
        mov r15, qword[rbp - 128]
        mov r9d, dword[rbp - 156]
        jmp qr_LBB1_93
qr_LBB1_86:
        xor eax, eax
        mov r14, qword[rbp - 64]
        movsd xmm3, qword[qr_LCPI1_3]
        movapd xmm4, dqword[qr_LCPI1_1]
        movsd xmm5, qword[qr_LCPI1_4]
        mov rdx, qword[rbp - 48]
qr_LBB1_87:
        cmp rax, 3
        je qr_LBB1_121
        movsxd rcx, dword[rdx + 4*rax]
        imul rcx, rcx, 120
        or dword[r14 + rcx + 4208], -1
        inc rax
        jmp qr_LBB1_87
qr_LBB1_121:
        dec dword[r14 + 7936]
qr_LBB1_122:
        mov rax, qword[rbp - 88]
        inc rax
        jmp qr_LBB1_15
qr_LBB1_99:
        mov rbx, qword[rbp - 48]
        mov dword[rbx + 12], eax
        mov r15, qword[rbp - 128]
qr_LBB1_104:
        mov rdi, qword[rbp - 176]
        shl rsi, 4
        mov rdx, qword[r15 + rsi]
        mov qword[rbx + 16], rdx
        mov r8, qword[rbp - 72]
        mov rcx, r8
        shl rcx, 32
        mov r13, rsi
        mov esi, r12d
        or rsi, rcx
        mov qword[rbp - 288], rsi
        mov qword[rbp - 264], rdi
        mov ecx, edx
        imul ecx, r8d
        shr rdx, 32
        imul r12d, edx
        sub r12d, ecx
        mov dword[rbp - 280], r12d
        mov esi, dword[r15 + r13]
        mov rbx, qword[rbp - 64]
        mov rdi, rbx
        mov ecx, eax
        push 1
        pop r14
        mov r8d, r14d
        xor r9d, r9d
        push 0
        push 0
        call flood_fill_seed
        pop rax
        pop rcx
        mov esi, dword[r15 + r13]
        mov edx, dword[r15 + r13 + 4]
        mov rax, qword[rbp - 48]
        mov r8d, dword[rax + 12]
        mov rdi, rbx
        mov rbx, qword[rbp - 48]
        mov ecx, r14d
        lea r9, [find_leftmost_to_line]
        push 0
        lea rax, [rbp - 288]
        push rax
        call flood_fill_seed
        pop rax
        pop rcx
qr_LBB1_105:
        movsxd rax, dword[rbx + 4]
        imul rax, rax, 120
        mov rdi, rbx
        mov rbx, qword[rbp - 64]
        mov rax, qword[rbx + rax + 4104]
        mov qword[rbp - 224], rax
        movsxd rax, dword[rdi + 8]
        imul rax, rax, 120
        mov rax, qword[rbx + rax + 4104]
        mov qword[rbp - 216], rax
        mov rax, qword[rdi + 16]
        mov qword[rbp - 208], rax
        movsxd rax, dword[rdi]
        imul rax, rax, 120
        mov rax, qword[rbx + rax + 4104]
        mov qword[rbp - 200], rax
        mov eax, dword[rdi + 56]
        add rdi, 64
        add eax, -7
        cvtsi2sd xmm0, eax
        lea rsi, [rbp - 224]
        movapd xmm1, xmm0
        call perspective_setup
        mov rdi, rbx
        mov r13, qword[rbp - 96]
        mov esi, r13d
        call fitness_all
        mov r14d, eax
        mov rax, qword[rbp - 56]
        add rax, qword[rbp - 296]
        mov qword[rbp - 56], rax
        xor eax, eax
        movsd xmm3, qword[qr_LCPI1_3]
        movapd xmm4, dqword[qr_LCPI1_1]
        movsd xmm5, qword[qr_LCPI1_4]
qr_LBB1_106:
        cmp rax, 8
        je qr_LBB1_107
        mov rcx, qword[rbp - 56]
        movsd xmm0, qword[rcx + 8*rax]
        mulsd xmm0, qword[qr_LCPI1_6]
        movsd qword[rbp + 8*rax - 288], xmm0
        inc rax
        jmp qr_LBB1_106
qr_LBB1_107:
        xor ebx, ebx
qr_LBB1_108:
        cmp ebx, 5
        je qr_LBB1_120
        xor r15d, r15d
qr_LBB1_110:
        cmp r15d, 16
        je qr_LBB1_111
        mov r12d, r15d
        shr r12d, 1
        movsd xmm0, qword[rbp + 8*r12 - 288]
        test r15b, 1
        jne qr_LBB1_116
        xorpd xmm0, dqword[qr_LCPI1_7]
qr_LBB1_116:
        mov rax, qword[rbp - 56]
        movsd xmm1, qword[rax + 8*r12]
        movsd qword[rbp - 72], xmm1
        addsd xmm0, xmm1
        movsd qword[rax + 8*r12], xmm0
        mov rdi, qword[rbp - 64]
        mov esi, r13d
        call fitness_all
        cmp eax, r14d
        jg qr_LBB1_118
        mov rax, qword[rbp - 56]
        movsd xmm0, qword[rbp - 72]
        movsd qword[rax + 8*r12], xmm0
        mov eax, r14d
qr_LBB1_118:
        inc r15d
        mov r14d, eax
        movsd xmm3, qword[qr_LCPI1_3]
        movapd xmm4, dqword[qr_LCPI1_1]
        movq xmm5, qword[qr_LCPI1_4]
        jmp qr_LBB1_110
qr_LBB1_111:
        xor eax, eax
qr_LBB1_112:
        cmp rax, 8
        je qr_LBB1_119
        movsd xmm0, qword[rbp + 8*rax - 288]
        mulsd xmm0, qword[qr_LCPI1_8]
        movsd qword[rbp + 8*rax - 288], xmm0
        inc rax
        jmp qr_LBB1_112
qr_LBB1_119:
        inc ebx
        jmp qr_LBB1_108
qr_LBB1_120:
        mov r14, qword[rbp - 64]
        jmp qr_LBB1_122
qr_LBB1_102:
        mov rbx, qword[rbp - 48]
        movsxd rsi, dword[rbx + 12]
        test rsi, rsi
        js qr_LBB1_105
        mov eax, esi
        jmp qr_LBB1_104
qr_LBB1_123:
        add rsp, 1816
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 8
qr_LCPI2_0:
        dq 0x3fe0000000000000
quirc_extract:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov qword[rbp - 64], rdx
        mov qword[rbp - 48], rdi
        test esi, esi
        js qr_LBB2_13
        mov r15d, esi
        mov rax, qword[rbp - 48]
        cmp esi, dword[rax + 7936]
        jle qr_LBB2_2
qr_LBB2_13:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
qr_LBB2_2:
        movsxd rax, r15d
        shl rax, 7
        mov rcx, qword[rbp - 48]
        lea r13, [rcx + rax]
        add r13, 7944
        mov ecx, 3956
        xor eax, eax
        mov rbx, qword[rbp - 64]
        mov rdi, rbx
        rep stosb
        lea r12, [r13 + 64]
        xorps xmm0, xmm0
        xorps xmm1, xmm1
        mov rdi, r12
        mov rsi, rbx
        call perspective_map
        cvtsi2sd xmm0, dword[r13 + 56]
        lea rsi, [rbx + 8]
        xorps xmm1, xmm1
        mov rdi, r12
        call perspective_map
        cvtsi2sd xmm0, dword[r13 + 56]
        lea rsi, [rbx + 16]
        mov rdi, r12
        movapd xmm1, xmm0
        call perspective_map
        cvtsi2sd xmm1, dword[r13 + 56]
        lea rsi, [rbx + 24]
        xorpd xmm0, xmm0
        mov rdi, r12
        xor r12d, r12d
        call perspective_map
        mov r14, r13
        mov eax, dword[r13 + 56]
        mov dword[rbx + 32], eax
        mov ecx, r15d
        shl rcx, 7
        mov rdx, qword[rbp - 48]
        lea r15, [rdx + rcx]
        add r15, 8008
        xor ebx, ebx
qr_LBB2_3:
        cmp r12d, eax
        jge qr_LBB2_13
        mov dword[rbp - 52], r12d
        cvtsi2sd xmm0, r12d
        addsd xmm0, qword[qr_LCPI2_0]
        movsd qword[rbp - 80], xmm0
        xor r12d, r12d
qr_LBB2_5:
        lea r13d, [rbx + r12]
        cmp r12d, eax
        jge qr_LBB2_12
        cvtsi2sd xmm0, r12d
        addsd xmm0, qword[qr_LCPI2_0]
        mov rdi, r15
        movsd xmm1, qword[rbp - 80]
        lea rsi, [rbp - 72]
        call perspective_map
        mov eax, dword[rbp - 68]
        test eax, eax
        js qr_LBB2_11
        mov rcx, qword[rbp - 48]
        cmp eax, dword[rcx + 20]
        setge dl
        mov ecx, dword[rbp - 72]
        test ecx, ecx
        sets sil
        or sil, dl
        jne qr_LBB2_11
        mov rdx, qword[rbp - 48]
        mov edx, dword[rdx + 16]
        cmp ecx, edx
        jge qr_LBB2_11
        mov rsi, qword[rbp - 48]
        mov rsi, qword[rsi + 8]
        imul edx, eax
        add edx, ecx
        movsxd rax, edx
        cmp byte[rsi + rax], 0
        je qr_LBB2_11
        mov ecx, r13d
        and cl, 7
        push 1
        pop rax
        shl eax, cl
        sar r13d, 3
        movsxd rcx, r13d
        mov rdx, qword[rbp - 64]
        or byte[rdx + rcx + 36], al
qr_LBB2_11:
        inc r12d
        mov eax, dword[r14 + 56]
        jmp qr_LBB2_5
qr_LBB2_12:
        mov r12d, dword[rbp - 52]
        inc r12d
        mov ebx, r13d
        jmp qr_LBB2_3
        align 8
qr_LCPI3_0:
        dq 0x3ff0000000000000
perspective_map:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        movapd xmm4, xmm0
        movsd xmm0, qword[rdi + 48]
        mulsd xmm0, xmm4
        movsd xmm2, qword[rdi + 56]
        mulsd xmm2, xmm1
        addsd xmm2, xmm0
        addsd xmm2, qword[qr_LCPI3_0]
        movsd xmm3, qword[rdi]
        mulsd xmm3, xmm4
        movsd xmm0, qword[rdi + 8]
        mulsd xmm0, xmm1
        addsd xmm0, xmm3
        addsd xmm0, qword[rdi + 16]
        divsd xmm0, xmm2
        mulsd xmm4, qword[rdi + 24]
        mulsd xmm1, qword[rdi + 32]
        addsd xmm4, xmm1
        addsd xmm4, qword[rdi + 40]
        divsd xmm4, xmm2
        movsd qword[rbp - 16], xmm4
        call qr_rint
        cvttsd2si eax, xmm0
        mov dword[rbx], eax
        movsd xmm0, qword[rbp - 16]
        call qr_rint
        cvttsd2si eax, xmm0
        mov dword[rbx + 4], eax
        add rsp, 8
        pop rbx
        pop rbp
        ret
quirc_decode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 18152
        mov eax, dword[rdi + 32]
        and eax, 3
        cmp eax, 1
        jne qr_LBB4_3
        mov r15, rdi
        mov ecx, 8920
        xor eax, eax
        mov rdi, rsi
        rep stosb
        lea rdi, [rbp - 18184]
        mov ecx, 17800
        xor eax, eax
        rep stosb
        mov ecx, dword[r15 + 32]
        lea eax, [rcx - 17]
        push 4
        pop rdi
        cdq
        idiv edi
        mov dword[rsi], eax
        add ecx, -181
        cmp ecx, -160
        jae qr_LBB4_6
        push 2
        jmp qr_LBB4_4
qr_LBB4_3:
        push 1
qr_LBB4_4:
        pop r14
qr_LBB4_5:
        mov eax, r14d
        add rsp, 18152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
qr_LBB4_6:
        mov rdi, r15
        mov rbx, rsi
        xor edx, edx
        call read_format
        test eax, eax
        je qr_LBB4_8
        push 1
        pop rdx
        mov rdi, r15
        mov rsi, rbx
        call read_format
        mov r14d, eax
        test eax, eax
        jne qr_LBB4_5
qr_LBB4_8:
        mov qword[rbp - 48], rbx
        mov qword[rbp - 56], r15
        mov eax, dword[r15 + 32]
        mov qword[rbp - 64], rax
        dec eax
        push -1
        pop rcx
        mov r12d, eax
qr_LBB4_9:
        mov r15d, eax
        mov edx, r12d
        mov ebx, ecx
qr_LBB4_10:
        test edx, edx
        mov rsi, qword[rbp - 48]
        jle qr_LBB4_16
        cmp edx, 6
        mov r12d, edx
        push 5
        pop rax
        cmove r12d, eax
        mov r13d, dword[rsi]
        mov edi, r13d
        mov esi, r15d
        mov edx, r12d
        call reserved_cell
        test eax, eax
        jne qr_LBB4_13
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 48]
        lea rdx, [rbp - 18184]
        mov ecx, r15d
        mov r8d, r12d
        call read_bit
qr_LBB4_13:
        lea r14d, [r12 - 1]
        mov edi, r13d
        mov esi, r15d
        mov edx, r14d
        call reserved_cell
        test eax, eax
        jne qr_LBB4_15
        mov rdi, qword[rbp - 56]
        mov rsi, qword[rbp - 48]
        lea rdx, [rbp - 18184]
        mov ecx, r15d
        mov r8d, r14d
        call read_bit
qr_LBB4_15:
        mov eax, ebx
        add eax, r15d
        setns sil
        cmp eax, dword[rbp - 64]
        setl dil
        mov ecx, ebx
        neg ebx
        lea edx, [r12 - 2]
        test sil, dil
        jne qr_LBB4_9
        jmp qr_LBB4_10
qr_LBB4_16:
        movsxd rax, dword[rsi]
        imul rax, rax, 80
        lea rcx, [quirc_version_db]
        lea rdx, [rcx + rax]
        movsxd rsi, dword[rsi + 4]
        imul rsi, rsi, 12
        mov eax, dword[rax + rcx]
        mov edi, dword[rsi + rdx + 32]
        mov r8d, dword[rsi + rdx + 36]
        mov r15d, dword[rsi + rdx + 40]
        mov ecx, r15d
        imul ecx, edi
        sub eax, ecx
        mov qword[rbp - 128], rdi
        lea ecx, [rdi + 1]
        cdq
        mov dword[rbp - 72], ecx
        idiv ecx
        lea edi, [rax + r15]
        test edi, edi
        mov ecx, 0
        cmovg ecx, edi
        mov dword[rbp - 80], ecx
        mov dword[rbp - 76], r8d
        imul r8d, edi
        add r8d, eax
        lea r13, [gf256_exp]
        xor r9d, r9d
        xor eax, eax
        mov qword[rbp - 120], r15
        mov dword[rbp - 68], edi
qr_LBB4_17:
        cmp r9d, dword[rbp - 80]
        je qr_LBB4_45
        mov dword[rbp - 96], eax
        movsxd r14, eax
        lea rax, [rbp - 9280]
        add r14, rax
        xor r10d, r10d
        cmp r9d, r15d
        setge r10b
        add r10d, dword[rbp - 76]
        test r10d, r10d
        mov eax, 0
        cmovg eax, r10d
        mov ecx, r9d
        xor edx, edx
qr_LBB4_19:
        cmp rax, rdx
        je qr_LBB4_21
        movsxd rcx, ecx
        mov sil, byte[rbp + rcx - 18184]
        mov byte[r14 + rdx], sil
        inc rdx
        add ecx, edi
        jmp qr_LBB4_19
qr_LBB4_21:
        cmp r9d, r15d
        mov rax, qword[rbp - 128]
        mov esi, eax
        cmovge esi, dword[rbp - 72]
        mov edx, esi
        sub edx, r10d
        test edx, edx
        mov eax, 0
        cmovg eax, edx
        mov ecx, r8d
        mov ebx, r10d
qr_LBB4_22:
        sub rax, 1
        jb qr_LBB4_24
        movsxd rcx, ecx
        mov r11b, byte[rbp + rcx - 18184]
        movsxd rbx, ebx
        mov byte[r14 + rbx], r11b
        inc ebx
        add ecx, edi
        jmp qr_LBB4_22
qr_LBB4_24:
        mov dword[rbp - 84], r10d
        mov dword[rbp - 88], r9d
        mov dword[rbp - 92], r8d
        mov rdi, r14
        mov qword[rbp - 112], rsi
        mov rbx, rdx
        lea r12, [rbp - 384]
        mov rcx, r12
        call block_syndromes
        test eax, eax
        je qr_LBB4_44
        mov rdi, r12
        mov qword[rbp - 104], rbx
        mov esi, ebx
        lea r12, [gf256]
        mov rdx, r12
        lea rcx, [rbp - 320]
        call berlekamp_massey
        xorps xmm0, xmm0
        movaps dqword[rbp - 208], xmm0
        movaps dqword[rbp - 224], xmm0
        movaps dqword[rbp - 240], xmm0
        movaps dqword[rbp - 256], xmm0
        xor eax, eax
qr_LBB4_26:
        cmp rax, 63
        ja qr_LBB4_28
        mov cl, byte[rbp + rax - 319]
        mov byte[rbp + rax - 256], cl
        add rax, 2
        jmp qr_LBB4_26
qr_LBB4_28:
        mov rax, qword[rbp - 104]
        lea ecx, [rax - 1]
        xorps xmm0, xmm0
        movaps dqword[rbp - 144], xmm0
        movaps dqword[rbp - 160], xmm0
        movaps dqword[rbp - 176], xmm0
        movaps dqword[rbp - 192], xmm0
        test ecx, ecx
        mov esi, 0
        cmovg esi, ecx
        lea rdi, [rbp - 192]
        xor r8d, r8d
        lea r11, [gf256_log]
qr_LBB4_29:
        cmp r8, rsi
        je qr_LBB4_38
        mov ecx, ecx
        movzx eax, byte[rbp + r8 - 320]
        test rax, rax
        je qr_LBB4_37
        movzx eax, byte[rax + r11]
        movzx r9d, ax
        xor r10d, r10d
qr_LBB4_32:
        cmp r10, 63
        je qr_LBB4_37
        cmp rcx, r10
        je qr_LBB4_37
        movzx eax, byte[rbp + r10 - 383]
        test rax, rax
        je qr_LBB4_36
        movzx eax, byte[rax + r11]
        add eax, r9d
        xor edx, edx
        mov bx, 255
        div bx
        movzx eax, dx
        mov al, byte[rax + r13]
        xor byte[rdi + r10], al
qr_LBB4_36:
        inc r10
        jmp qr_LBB4_32
qr_LBB4_37:
        inc r8
        dec ecx
        inc rdi
        jmp qr_LBB4_29
qr_LBB4_38:
        mov rax, qword[rbp - 112]
        test eax, eax
        mov ecx, 0
        cmovg ecx, eax
        neg rcx
        mov qword[rbp - 64], rcx
        dec eax
        mov qword[rbp - 56], rax
        xor ebx, ebx
qr_LBB4_39:
        cmp qword[rbp - 64], rbx
        je qr_LBB4_43
        mov r15, r13
        movzx r13d, byte[rbx + r13 + 255]
        lea rdi, [rbp - 320]
        mov esi, r13d
        mov rdx, r12
        call poly_eval
        test al, al
        jne qr_LBB4_42
        lea rdi, [rbp - 256]
        mov esi, r13d
        mov rdx, r12
        call poly_eval
        mov r12d, eax
        lea rdi, [rbp - 192]
        mov esi, r13d
        lea rdx, [gf256]
        call poly_eval
        movzx ecx, r12b
        lea r12, [gf256]
        lea rdx, [gf256_log]
        movzx ecx, byte[rcx + rdx]
        xor ecx, 255
        movzx eax, al
        movzx eax, byte[rax + rdx]
        add eax, ecx
        xor edx, edx
        mov cx, 255
        div cx
        movzx eax, dx
        mov al, byte[rax + r15]
        mov rcx, qword[rbp - 56]
        add ecx, ebx
        movsxd rcx, ecx
        xor byte[r14 + rcx], al
qr_LBB4_42:
        dec rbx
        mov r13, r15
        jmp qr_LBB4_39
qr_LBB4_43:
        mov rdi, r14
        mov rsi, qword[rbp - 112]
        mov rdx, qword[rbp - 104]
        lea rcx, [rbp - 384]
        call block_syndromes
        test eax, eax
        mov r15, qword[rbp - 120]
        jne qr_LBB4_89
qr_LBB4_44:
        mov eax, dword[rbp - 96]
        add eax, dword[rbp - 84]
        mov r9d, dword[rbp - 88]
        inc r9d
        mov r8d, dword[rbp - 92]
        inc r8d
        mov edi, dword[rbp - 68]
        jmp qr_LBB4_17
qr_LBB4_45:
        shl eax, 3
        lea r12, [rbp - 18184]
        mov dword[r12 + 8896], eax
        push 4
        pop r15
        push 8
        pop rbx
        push 7
        pop r14
        mov rcx, qword[rbp - 48]
qr_LBB4_46:
        sub eax, dword[rbp - 9284]
        cmp eax, 4
        jl qr_LBB4_90
        mov rdi, r12
        mov esi, r15d
        call take_bits
        mov r13d, eax
        cmp eax, 8
        je qr_LBB4_68
        cmp r13d, 2
        mov rcx, qword[rbp - 48]
        je qr_LBB4_56
        cmp r13d, 4
        je qr_LBB4_63
        cmp r13d, 7
        je qr_LBB4_60
        cmp r13d, 1
        jne qr_LBB4_90
        mov eax, dword[rcx]
        xor ecx, ecx
        cmp eax, 27
        setge cl
        cmp eax, 10
        lea esi, [rcx + rcx + 12]
        push 10
        pop rax
        cmovl esi, eax
        mov rdi, r12
        call take_bits
        mov rdi, qword[rbp - 48]
        mov ebx, eax
        mov eax, dword[rdi + 8912]
        add eax, ebx
        inc eax
        cmp eax, 8896
        jg qr_LBB4_93
qr_LBB4_53:
        cmp ebx, 3
        jl qr_LBB4_75
        mov rsi, r12
        push 10
        pop rdx
        push 3
        pop rcx
        call numeric_tuple
        test eax, eax
        js qr_LBB4_5
        add ebx, -3
        mov rdi, qword[rbp - 48]
        jmp qr_LBB4_53
qr_LBB4_56:
        mov eax, dword[rcx]
        xor ecx, ecx
        cmp eax, 27
        setge cl
        lea esi, [2*rcx + 11]
        cmp eax, 10
        push 9
        pop rax
        cmovl esi, eax
        mov rdi, r12
        call take_bits
        mov rdi, qword[rbp - 48]
        mov ebx, eax
        mov eax, dword[rdi + 8912]
        add eax, ebx
        inc eax
        cmp eax, 8896
        jg qr_LBB4_93
qr_LBB4_57:
        cmp ebx, 2
        jl qr_LBB4_73
        mov rsi, r12
        push 11
        pop rdx
        push 2
        pop rcx
        call alpha_tuple
        test eax, eax
        js qr_LBB4_5
        add ebx, -2
        mov rdi, qword[rbp - 48]
        jmp qr_LBB4_57
qr_LBB4_60:
        mov eax, dword[rbp - 9288]
        sub eax, dword[rbp - 9284]
        cmp eax, 8
        jl qr_LBB4_5
        mov rdi, r12
        mov r15, rcx
        mov esi, ebx
        call take_bits
        mov ecx, ebx
        mov ebx, eax
        mov dword[r15 + 8916], eax
        and eax, 192
        cmp eax, 128
        jne qr_LBB4_78
        mov eax, dword[rbp - 9288]
        sub eax, dword[rbp - 9284]
        cmp eax, 8
        push 4
        pop r15
        jl qr_LBB4_5
        jmp qr_LBB4_80
qr_LBB4_63:
        xor eax, eax
        cmp dword[rcx], 10
        setge al
        lea esi, [8*rax + 8]
        mov rdi, r12
        call take_bits
        mov ebx, eax
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + 8912]
        add eax, ebx
        inc eax
        cmp eax, 8896
        jg qr_LBB4_93
        mov eax, dword[rbp - 9288]
        sub eax, dword[rbp - 9284]
        lea ecx, [8*rbx]
        cmp eax, ecx
        jl qr_LBB4_5
        test ebx, ebx
        mov eax, 0
        cmovle ebx, eax
qr_LBB4_66:
        sub ebx, 1
        jb qr_LBB4_85
        mov rdi, r12
        push 8
        pop rsi
        call take_bits
        mov rsi, qword[rbp - 48]
        movsxd rcx, dword[rsi + 8912]
        lea edx, [rcx + 1]
        mov dword[rsi + 8912], edx
        mov byte[rsi + rcx + 16], al
        jmp qr_LBB4_66
qr_LBB4_68:
        mov edx, ebx
        mov rbx, qword[rbp - 48]
        mov eax, dword[rbx]
        xor ecx, ecx
        cmp eax, 27
        setge cl
        cmp eax, 10
        lea esi, [rcx + rcx + 10]
        cmovl esi, edx
        mov rdi, r12
        call take_bits
        mov rcx, rbx
        mov ebx, eax
        mov eax, dword[rcx + 8912]
        lea eax, [rax + 2*rbx]
        inc eax
        cmp eax, 8896
        jg qr_LBB4_93
        mov eax, dword[rbp - 9288]
        sub eax, dword[rbp - 9284]
        imul ecx, ebx, 13
        cmp eax, ecx
        jl qr_LBB4_5
        test ebx, ebx
        mov eax, 0
        cmovle ebx, eax
qr_LBB4_71:
        sub ebx, 1
        jb qr_LBB4_85
        mov rdi, r12
        push 13
        pop rsi
        call take_bits
        cdq
        mov ecx, 192
        idiv ecx
        shl eax, 8
        or eax, edx
        lea ecx, [rax + 33088]
        add eax, 49472
        cmp ecx, 40957
        cmovl eax, ecx
        mov rsi, qword[rbp - 48]
        movsxd rcx, dword[rsi + 8912]
        lea edx, [rcx + 1]
        mov dword[rsi + 8912], edx
        mov byte[rsi + rcx + 16], ah
        movsxd rcx, dword[rsi + 8912]
        lea edx, [rcx + 1]
        mov dword[rsi + 8912], edx
        mov byte[rsi + rcx + 16], al
        jmp qr_LBB4_71
qr_LBB4_73:
        test ebx, ebx
        je qr_LBB4_85
        mov rdi, qword[rbp - 48]
        mov rsi, r12
        push 6
        pop rdx
        push 1
        pop rcx
        call alpha_tuple
        jmp qr_LBB4_84
qr_LBB4_75:
        test ebx, ebx
        je qr_LBB4_85
        cmp ebx, 2
        jne qr_LBB4_81
        mov rdi, qword[rbp - 48]
        mov rsi, r12
        mov edx, r14d
        push 2
        jmp qr_LBB4_82
qr_LBB4_78:
        mov eax, ebx
        and eax, 224
        cmp eax, 192
        push 4
        pop r15
        jne qr_LBB4_85
        mov eax, dword[rbp - 9288]
        sub eax, dword[rbp - 9284]
        push 16
        pop rcx
        cmp eax, 16
        jl qr_LBB4_5
qr_LBB4_80:
        shl ebx, cl
        mov rdi, r12
        mov esi, ecx
        call take_bits
        or eax, ebx
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 8916], eax
        jmp qr_LBB4_85
qr_LBB4_81:
        mov rdi, qword[rbp - 48]
        mov rsi, r12
        mov edx, r15d
        push 1
qr_LBB4_82:
        pop rcx
        call numeric_tuple
qr_LBB4_84:
        test eax, eax
        js qr_LBB4_5
qr_LBB4_85:
        lea eax, [r13 - 1]
        test r13d, eax
        mov rcx, qword[rbp - 48]
        jne qr_LBB4_88
        cmp r13d, dword[rcx + 12]
        jle qr_LBB4_88
        mov dword[rcx + 12], r13d
qr_LBB4_88:
        mov eax, dword[rbp - 9288]
        push 8
        pop rbx
        jmp qr_LBB4_46
qr_LBB4_89:
        push 4
        jmp qr_LBB4_4
qr_LBB4_90:
        mov eax, dword[rcx + 8912]
        cmp eax, 8896
        jl qr_LBB4_92
        dec eax
        mov dword[rcx + 8912], eax
qr_LBB4_92:
        cdqe
        mov byte[rcx + rax + 16], 0
        xor r14d, r14d
        jmp qr_LBB4_5
qr_LBB4_93:
        push 6
        jmp qr_LBB4_4
read_format:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov rbx, rsi
        mov eax, dword[rdi + 32]
        test edx, edx
        je qr_LBB5_6
        lea ecx, [rax - 1]
        imul ecx, eax
        push 7
        pop rdx
        xor r13d, r13d
qr_LBB5_2:
        sub edx, 1
        jb qr_LBB5_3
        lea esi, [rcx + 8]
        sar esi, 3
        movsxd rsi, esi
        movzx esi, byte[rdi + rsi + 36]
        mov r8d, ecx
        and r8d, 7
        xor r9d, r9d
        bt esi, r8d
        setb r9b
        lea r13d, [r9 + 2*r13]
        sub ecx, eax
        jmp qr_LBB5_2
qr_LBB5_3:
        lea ecx, [rax + 8*rax]
        add ecx, -8
        xor edx, edx
qr_LBB5_4:
        cmp edx, 8
        je qr_LBB5_9
        lea esi, [rax + rdx]
        lea r8d, [rcx + rdx]
        sar r8d, 3
        movsxd r8, r8d
        movzx r8d, byte[rdi + r8 + 36]
        and esi, 7
        xor r9d, r9d
        bt r8d, esi
        setb r9b
        lea r13d, [r9 + 2*r13]
        inc edx
        jmp qr_LBB5_4
qr_LBB5_6:
        push 14
        pop rcx
        xor r13d, r13d
        lea rdx, [read_format.xs]
        lea rsi, [read_format.ys]
qr_LBB5_7:
        test ecx, ecx
        js qr_LBB5_9
        mov r8d, ecx
        mov r9d, dword[rsi + 4*r8]
        imul r9d, eax
        add r9d, dword[rdx + 4*r8]
        mov r8d, r9d
        sar r8d, 3
        movsxd r8, r8d
        movzx r8d, byte[rdi + r8 + 36]
        and r9d, 7
        xor r10d, r10d
        bt r8d, r9d
        setb r10b
        lea r13d, [r10 + 2*r13]
        dec ecx
        jmp qr_LBB5_7
qr_LBB5_9:
        xor r13d, 21522
        movzx edi, r13w
        lea rsi, [rbp - 112]
        call format_syndromes
        test eax, eax
        je qr_LBB5_17
        mov qword[rbp - 48], rbx
        lea rdx, [gf16]
        lea rdi, [rbp - 112]
        push 6
        pop rsi
        lea rcx, [rbp - 176]
        mov r15, rcx
        call berlekamp_massey
        lea rbx, [gf16_exp+15]
        xor r12d, r12d
        push 1
        pop r14
qr_LBB5_11:
        cmp r12, 15
        je qr_LBB5_15
        movzx esi, byte[rbx]
        mov rdi, r15
        lea rdx, [gf16]
        call poly_eval
        mov edx, r14d
        mov ecx, r12d
        shl edx, cl
        test al, al
        je qr_LBB5_14
        xor edx, edx
qr_LBB5_14:
        xor r13d, edx
        inc r12
        dec rbx
        jmp qr_LBB5_11
qr_LBB5_15:
        movzx edi, r13w
        lea rsi, [rbp - 112]
        call format_syndromes
        test eax, eax
        mov rbx, qword[rbp - 48]
        je qr_LBB5_17
        push 3
        pop rax
        jmp qr_LBB5_18
qr_LBB5_17:
        movzx eax, r13w
        mov ecx, eax
        shr ecx, 10
        shr eax, 13
        mov dword[rbx + 4], eax
        and ecx, 7
        mov dword[rbx + 8], ecx
        xor eax, eax
qr_LBB5_18:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
quirc_flip:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 3956
        mov rdx, rdi
        xor r8d, r8d
        lea rdi, [rbp - 3980]
        mov ecx, 3956
        xor eax, eax
        rep stosb
        mov eax, dword[rdx + 32]
        add rdx, 36
        lea rsi, [rbp - 3944]
        test eax, eax
        mov edi, 0
        cmovg edi, eax
        push 1
        pop r9
        xor r10d, r10d
qr_LBB6_1:
        cmp r10d, edi
        je qr_LBB6_8
        xor r11d, r11d
        mov ebx, r10d
qr_LBB6_3:
        lea r14d, [r8 + r11]
        cmp eax, r11d
        je qr_LBB6_4
        mov ecx, ebx
        sar ecx, 3
        movsxd rcx, ecx
        movzx ecx, byte[rdx + rcx]
        mov r15d, ebx
        and r15d, 7
        bt ecx, r15d
        jae qr_LBB6_7
        mov ecx, r14d
        and cl, 7
        mov r15d, r9d
        shl r15d, cl
        shr r14d, 3
        or byte[rbp + r14 - 3944], r15b
qr_LBB6_7:
        inc r11d
        add ebx, eax
        jmp qr_LBB6_3
qr_LBB6_4:
        inc r10d
        mov r8d, r14d
        jmp qr_LBB6_1
qr_LBB6_8:
        mov ecx, 3917
        mov rdi, rdx
        rep movsb
        add rsp, 3956
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
quirc_count:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 7936]
        pop rbp
        ret
quirc_strerror:
        push rbp
        mov rbp, rsp
        cmp edi, 7
        ja qr_LBB8_1
        mov eax, edi
        lea rcx, [error_table]
        mov rax, qword[rcx + 8*rax]
        jmp qr_LBB8_3
qr_LBB8_1:
        lea rax, [qr_L_str]
qr_LBB8_3:
        pop rbp
        ret
qr_decode_body:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 21848
        mov r12, rcx
        mov r10, rdi
        lea r9, [rbp - 9000]
        xor ebx, ebx
        mov ecx, 2240
        xor eax, eax
        mov rdi, r9
        rep stosd
        mov r11, r8
        mov qword[r9 - 8], r8
        mov dword[r9 + 8], esi
        mov dword[r9 + 12], edx
        mov dword[r9 + 16], 2
        and dword[r9 + 7928], 0
        imul edx, esi
        test edx, edx
        cmovle edx, ebx
        mov eax, 255
qr_LBB9_1:
        cmp rdx, rbx
        je qr_LBB9_2
        mov ecx, dword[r10 + 4*rbx]
        mov esi, ecx
        shr esi, 16
        and esi, eax
        imul esi, esi, 77
        mov edi, ecx
        shr edi, 8
        and edi, eax
        imul edi, edi, 150
        and ecx, eax
        imul ecx, ecx, 29
        add ecx, edi
        add ecx, esi
        add ecx, 128
        mov rsi, r11
        mov byte[rsi + rbx], ch
        inc rbx
        jmp qr_LBB9_1
qr_LBB9_2:
        lea r14, [rbp - 9008]
        mov rdi, r14
        call quirc_end
        mov eax, dword[r14 + 7936]
        test eax, eax
        je qr_LBB9_11
        xor r13d, r13d
        lea rbx, [rbp - 21884]
        xor r15d, r15d
qr_LBB9_4:
        cmp r15d, eax
        jge qr_LBB9_12
        cmp r13d, 2046
        jg qr_LBB9_12
        lea rdi, [rbp - 9008]
        mov esi, r15d
        mov rdx, rbx
        call quirc_extract
        mov rdi, rbx
        lea rsi, [rbp - 17928]
        call quirc_decode
        test eax, eax
        je qr_LBB9_9
        mov r14d, eax
        mov rdi, r12
        mov esi, r13d
        lea rdx, [qr_L_str_2]
        push -1
        pop r13
        mov ecx, r13d
        call append
        mov ecx, r14d
        lea rdx, [error_table]
        mov rdx, qword[rdx + 8*rcx]
        mov rdi, r12
        mov esi, eax
        mov ecx, r13d
        jmp qr_LBB9_10
qr_LBB9_9:
        mov rdi, r12
        mov esi, r13d
        lea rdx, [qr_L_str_3]
        push -1
        pop rcx
        call append
        mov ecx, dword[rbp - 9016]
        mov rdi, r12
        mov esi, eax
        lea rdx, [rbp - 17912]
qr_LBB9_10:
        call append
        mov rdi, r12
        mov esi, eax
        lea rdx, [qr_L_str_4]
        push 1
        pop rcx
        call append
        mov r13d, eax
        inc r15d
        mov eax, dword[rbp - 1072]
        jmp qr_LBB9_4
qr_LBB9_11:
        lea rdx, [qr_L_str_1]
        push -1
        pop rcx
        mov rdi, r12
        xor esi, esi
        call append
        mov r13d, eax
qr_LBB9_12:
        movsxd rax, r13d
        add rsp, 21848
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
append:
        push rbp
        mov rbp, rsp
        push rbx
        movsxd r8, esi
        cmp r8d, 2048
        mov eax, 2047
        cmovge eax, r8d
        lea r10, [rdi + r8]
        xor r9d, r9d
        push 63
        pop r11
qr_LBB10_1:
        lea rbx, [r8 + r9]
        cmp rbx, 2046
        jg qr_LBB10_5
        test ecx, ecx
        js qr_LBB10_3
        cmp r9d, ecx
        jge qr_LBB10_4
        movsxd rbx, r9d
        mov bl, byte[rdx + rbx]
        jmp qr_LBB10_8
qr_LBB10_3:
        movsxd rbx, r9d
        mov bl, byte[rdx + rbx]
        test bl, bl
        je qr_LBB10_4
qr_LBB10_8:
        test bl, bl
        movzx ebx, bl
        cmove ebx, r11d
        mov byte[r10 + r9], bl
        inc r9
        jmp qr_LBB10_1
qr_LBB10_4:
        add esi, r9d
        mov eax, esi
qr_LBB10_5:
        cdqe
        mov byte[rdi + rax], 0
        pop rbx
        pop rbp
        ret
region_code:
        push -1
        pop rax
        mov ecx, edx
        or ecx, esi
        js qr_LBB11_9
        mov ecx, dword[rdi + 16]
        cmp esi, ecx
        jge qr_LBB11_9
        cmp edx, dword[rdi + 20]
        jge qr_LBB11_9
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov r8, qword[rdi + 8]
        imul ecx, edx
        add ecx, esi
        movsxd rcx, ecx
        movzx ecx, byte[r8 + rcx]
        cmp ecx, 2
        jb qr_LBB11_5
        mov eax, ecx
        jmp qr_LBB11_8
qr_LBB11_5:
        test ecx, ecx
        je qr_LBB11_8
        movsxd rbx, dword[rdi + 24]
        cmp rbx, 253
        jg qr_LBB11_8
        lea eax, [rbx + 1]
        mov dword[rdi + 24], eax
        mov rax, rbx
        shl rax, 4
        add rax, rdi
        add rax, 28
        mov rcx, -4294967296
        mov qword[rax + 8], rcx
        mov dword[rax], esi
        mov dword[rax + 4], edx
        lea r9, [area_count]
        push 1
        pop rcx
        mov r8d, ebx
        push 0
        push rax
        call flood_fill_seed
        pop rax
        pop rcx
        mov eax, ebx
qr_LBB11_8:
        add rsp, 8
        pop rbx
        pop rbp
qr_LBB11_9:
        ret
flood_fill_seed:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov qword[rbp - 64], rdx
        mov qword[rbp - 56], rdi
        mov eax, dword[rbp + 24]
        mov qword[rbp - 72], rax
        cmp eax, 4095
        jg qr_LBB12_26
        mov rbx, r9
        mov r15d, ecx
        mov r12d, esi
        mov rax, qword[rbp - 56]
        mov rcx, qword[rax + 8]
        mov esi, dword[rax + 16]
        mov eax, esi
        mov r14, qword[rbp - 64]
        imul eax, r14d
        movsxd rdx, eax
        lea rax, [rcx + rdx]
        mov r13d, r12d
        sar r13d, 31
        and r13d, r12d
        mov edi, r12d
qr_LBB12_2:
        test edi, edi
        jle qr_LBB12_5
        mov r9d, edi
        movzx r9d, byte[rax + r9 - 1]
        cmp r15d, r9d
        jne qr_LBB12_4
        dec edi
        jmp qr_LBB12_2
qr_LBB12_4:
        mov r13d, edi
qr_LBB12_5:
        dec esi
        movsxd rdi, r12d
        movsxd rsi, esi
        cmp r12d, esi
        mov r9d, esi
        cmovg r9d, r12d
        dec r12d
        add rcx, rdx
        inc rcx
qr_LBB12_6:
        cmp rdi, rsi
        jge qr_LBB12_7
        movzx edx, byte[rcx + rdi]
        inc rdi
        inc r12d
        cmp r15d, edx
        je qr_LBB12_6
        jmp qr_LBB12_9
qr_LBB12_7:
        mov r12d, r9d
qr_LBB12_9:
        mov ecx, r13d
qr_LBB12_10:
        cmp ecx, r12d
        jg qr_LBB12_12
        movsxd rdx, ecx
        mov byte[rax + rdx], r8b
        inc ecx
        jmp qr_LBB12_10
qr_LBB12_12:
        test rbx, rbx
        mov dword[rbp - 44], r8d
        je qr_LBB12_14
        mov rdi, qword[rbp + 16]
        mov esi, r14d
        mov edx, r13d
        mov ecx, r12d
        call rbx
        mov r8d, dword[rbp - 44]
qr_LBB12_14:
        mov qword[rbp - 88], rbx
        test r14d, r14d
        jle qr_LBB12_20
        mov rax, qword[rbp - 64]
        lea edx, [rax - 1]
        mov rcx, qword[rbp - 56]
        mov eax, dword[rcx + 16]
        mov dword[rbp - 76], edx
        imul eax, edx
        movsxd r14, eax
        add r14, qword[rcx + 8]
        mov eax, dword[rbp + 24]
        inc eax
        mov qword[rbp - 96], rax
        mov ebx, r13d
qr_LBB12_16:
        cmp ebx, r12d
        jg qr_LBB12_20
        movsxd rax, ebx
        movzx eax, byte[r14 + rax]
        cmp r15d, eax
        jne qr_LBB12_19
        mov rdi, qword[rbp - 56]
        mov esi, ebx
        mov edx, dword[rbp - 76]
        mov ecx, r15d
        mov r9, qword[rbp - 88]
        push qword[rbp - 96]
        push qword[rbp + 16]
        call flood_fill_seed
        mov r8d, dword[rbp - 44]
        add rsp, 16
qr_LBB12_19:
        inc ebx
        jmp qr_LBB12_16
qr_LBB12_20:
        mov rax, qword[rbp - 56]
        mov eax, dword[rax + 20]
        dec eax
        cmp dword[rbp - 64], eax
        jge qr_LBB12_26
        mov rcx, qword[rbp - 64]
        inc ecx
        mov rdx, qword[rbp - 56]
        mov eax, dword[rdx + 16]
        mov r14, rcx
        imul eax, ecx
        movsxd rbx, eax
        add rbx, qword[rdx + 8]
        mov rax, qword[rbp - 72]
        inc eax
        mov qword[rbp - 72], rax
qr_LBB12_22:
        cmp r13d, r12d
        jg qr_LBB12_26
        movsxd rax, r13d
        movzx eax, byte[rbx + rax]
        cmp r15d, eax
        jne qr_LBB12_25
        mov rdi, qword[rbp - 56]
        mov esi, r13d
        mov edx, r14d
        mov ecx, r15d
        mov r9, qword[rbp - 88]
        push qword[rbp - 72]
        push qword[rbp + 16]
        call flood_fill_seed
        mov r8d, dword[rbp - 44]
        add rsp, 16
qr_LBB12_25:
        inc r13d
        jmp qr_LBB12_22
qr_LBB12_26:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
area_count:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 8]
        sub ecx, edx
        add eax, ecx
        inc eax
        mov dword[rdi + 8], eax
        pop rbp
        ret
        align 16
qr_LCPI14_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
perspective_setup:
        push rbp
        mov rbp, rsp
        sub rsp, 128
        cvtsi2sd xmm3, dword[rsi + 8]
        cvtsi2sd xmm5, dword[rsi + 12]
        cvtsi2sd xmm7, dword[rsi + 16]
        cvtsi2sd xmm12, dword[rsi + 20]
        cvtsi2sd xmm6, dword[rsi + 24]
        movsd qword[rbp - 16], xmm6
        cvtsi2sd xmm10, dword[rsi + 28]
        movapd xmm14, xmm7
        mulsd xmm14, xmm10
        movapd xmm4, xmm12
        movapd xmm13, xmm12
        mulsd xmm13, xmm6
        movapd xmm9, xmm14
        subsd xmm9, xmm13
        movapd dqword[rbp - 112], xmm9
        subsd xmm6, xmm7
        movsd qword[rbp - 24], xmm6
        movapd xmm2, xmm6
        mulsd xmm2, xmm5
        movapd xmm6, xmm2
        addsd xmm6, xmm9
        subsd xmm4, xmm10
        movapd xmm8, xmm4
        mulsd xmm8, xmm3
        addsd xmm6, xmm8
        mulsd xmm6, xmm0
        movsd qword[rbp - 88], xmm6
        addsd xmm8, xmm14
        movsd qword[rbp - 8], xmm8
        movapd xmm0, xmm8
        subsd xmm0, xmm13
        addsd xmm0, xmm2
        movapd xmm2, xmm0
        movapd xmm11, xmm10
        subsd xmm11, xmm12
        mulsd xmm2, xmm1
        movsd qword[rbp - 80], xmm2
        cvtsi2sd xmm1, dword[rsi]
        mulsd xmm11, xmm3
        movapd xmm15, xmm1
        movsd qword[rbp - 48], xmm1
        mulsd xmm15, xmm5
        mulsd xmm15, xmm4
        mulsd xmm4, xmm1
        addsd xmm4, xmm11
        movsd qword[rbp - 72], xmm4
        subsd xmm11, xmm14
        movapd xmm0, xmm3
        movsd xmm9, qword[rbp - 16]
        mulsd xmm0, xmm9
        movapd xmm2, xmm0
        mulsd xmm2, xmm12
        movsd qword[rbp - 64], xmm2
        movapd xmm6, xmm3
        movapd xmm2, xmm3
        mulsd xmm6, xmm12
        movapd xmm8, xmm5
        movapd xmm14, xmm5
        subsd xmm14, xmm12
        movapd xmm5, xmm7
        movapd xmm4, xmm7
        xorpd xmm4, dqword[qr_LCPI14_0]
        movapd xmm1, xmm10
        mulsd xmm4, xmm10
        movapd xmm10, xmm8
        mulsd xmm10, xmm7
        movsd xmm3, qword[rbp - 8]
        subsd xmm3, xmm10
        movsd qword[rbp - 8], xmm3
        addsd xmm11, xmm13
        movapd xmm3, xmm8
        mulsd xmm3, xmm1
        mulsd xmm12, xmm1
        movsd qword[rbp - 32], xmm12
        movapd xmm12, xmm13
        subsd xmm12, xmm6
        mulsd xmm6, xmm1
        mulsd xmm10, xmm1
        movapd xmm7, xmm2
        movsd qword[rbp - 40], xmm2
        mulsd xmm1, xmm2
        addsd xmm1, xmm4
        addsd xmm1, xmm13
        movsd qword[rbp - 56], xmm1
        addsd xmm13, xmm4
        movapd xmm2, dqword[rbp - 112]
        mulsd xmm2, xmm7
        movapd dqword[rbp - 128], xmm5
        movapd xmm4, xmm5
        subsd xmm4, xmm9
        mulsd xmm4, xmm8
        addsd xmm13, xmm4
        movsd xmm1, qword[rbp - 48]
        mulsd xmm13, xmm1
        addsd xmm13, xmm2
        cvtsi2sd xmm2, dword[rsi + 4]
        movsd xmm9, qword[rbp - 24]
        mulsd xmm9, xmm7
        mulsd xmm9, xmm2
        addsd xmm9, xmm13
        movsd xmm7, qword[rbp - 88]
        divsd xmm9, xmm7
        movsd qword[rdi], xmm9
        movsd xmm9, qword[rbp - 8]
        mulsd xmm9, xmm1
        movapd xmm13, xmm1
        subsd xmm9, qword[rbp - 64]
        mulsd xmm5, qword[rbp - 16]
        subsd xmm0, xmm5
        mulsd xmm5, xmm8
        addsd xmm5, xmm9
        mulsd xmm0, xmm2
        addsd xmm0, xmm5
        xorpd xmm0, dqword[qr_LCPI14_0]
        movsd xmm9, qword[rbp - 80]
        divsd xmm0, xmm9
        movsd qword[rdi + 8], xmm0
        mulsd xmm11, xmm2
        movapd xmm0, dqword[rbp - 112]
        mulsd xmm0, xmm8
        addsd xmm0, xmm11
        addsd xmm15, xmm0
        movsd qword[rdi + 16], xmm1
        divsd xmm15, xmm7
        movsd qword[rdi + 24], xmm15
        subsd xmm3, qword[rbp - 32]
        mulsd xmm3, xmm1
        addsd xmm6, xmm3
        subsd xmm6, xmm10
        addsd xmm12, xmm4
        mulsd xmm12, xmm2
        addsd xmm12, xmm6
        divsd xmm12, xmm9
        movsd qword[rdi + 32], xmm12
        movsd xmm0, qword[rbp - 72]
        addsd xmm0, xmm4
        movsd xmm1, qword[rbp - 24]
        mulsd xmm1, xmm2
        addsd xmm1, xmm0
        divsd xmm1, xmm7
        movsd qword[rdi + 40], xmm2
        movsd qword[rdi + 48], xmm1
        mulsd xmm14, xmm13
        addsd xmm14, qword[rbp - 56]
        mulsd xmm8, qword[rbp - 16]
        subsd xmm14, xmm8
        movapd xmm0, dqword[rbp - 128]
        subsd xmm0, qword[rbp - 40]
        mulsd xmm0, xmm2
        addsd xmm0, xmm14
        divsd xmm0, xmm9
        movsd qword[rdi + 56], xmm0
        add rsp, 128
        pop rbp
        ret
find_one_corner:
        push rbp
        mov rbp, rsp
        push rax
        mov dword[rbp - 8], edx
        mov dword[rbp - 4], ecx
        mov eax, esi
        sub eax, dword[rdi + 4]
        imul eax, eax
        xor ecx, ecx
qr_LBB15_1:
        cmp rcx, 2
        je qr_LBB15_5
        mov edx, dword[rbp + 4*rcx - 8]
        mov r8d, edx
        sub r8d, dword[rdi]
        imul r8d, r8d
        add r8d, eax
        cmp r8d, dword[rdi + 8]
        jle qr_LBB15_4
        mov dword[rdi + 8], r8d
        mov r8, qword[rdi + 24]
        mov dword[r8], edx
        mov dword[r8 + 4], esi
qr_LBB15_4:
        inc rcx
        jmp qr_LBB15_1
qr_LBB15_5:
        add rsp, 8
        pop rbp
        ret
find_other_corners:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        mov dword[rbp - 8], edx
        mov dword[rbp - 4], ecx
        xor eax, eax
qr_LBB16_1:
        cmp rax, 2
        je qr_LBB16_8
        mov ecx, dword[rbp + 4*rax - 8]
        mov edx, dword[rdi]
        mov r8d, dword[rdi + 4]
        mov r9d, edx
        imul r9d, ecx
        mov r10d, r8d
        imul r10d, esi
        add r10d, r9d
        imul r8d, ecx
        imul edx, esi
        sub edx, r8d
        mov dword[rbp - 32], r10d
        mov dword[rbp - 28], edx
        neg r10d
        mov dword[rbp - 24], r10d
        neg edx
        mov dword[rbp - 20], edx
        xor edx, edx
qr_LBB16_3:
        cmp rdx, 4
        je qr_LBB16_7
        mov r8d, dword[rbp + 4*rdx - 32]
        cmp r8d, dword[rdi + 4*rdx + 8]
        jle qr_LBB16_6
        mov dword[rdi + 4*rdx + 8], r8d
        mov r8, qword[rdi + 24]
        mov dword[r8 + 8*rdx], ecx
        mov dword[r8 + 8*rdx + 4], esi
qr_LBB16_6:
        inc rdx
        jmp qr_LBB16_3
qr_LBB16_7:
        inc rax
        jmp qr_LBB16_1
qr_LBB16_8:
        add rsp, 32
        pop rbp
        ret
        align 16
qr_LCPI17_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
perspective_unmap:
        push rbp
        mov rbp, rsp
        movupd xmm0, dqword[rdi + 48]
        movapd xmm7, xmm0
        shufpd xmm7, xmm0, 1
        movupd xmm1, dqword[rdi + 24]
        mulpd xmm7, xmm1
        movapd xmm6, xmm1
        shufpd xmm6, xmm1, 1
        movupd xmm3, dqword[rdi]
        movapd xmm2, dqword[qr_LCPI17_0]
        movapd xmm8, xmm3
        movapd xmm10, xmm3
        mulpd xmm6, xmm3
        xorpd xmm3, xmm2
        unpckhpd xmm8, xmm8
        shufpd xmm10, xmm3, 1
        mulpd xmm10, xmm0
        movsd xmm11, qword[rdi + 40]
        movsd xmm3, qword[rdi + 16]
        unpckhpd xmm0, xmm0
        movapd xmm9, xmm0
        mulsd xmm9, xmm3
        mulsd xmm0, xmm11
        unpckhpd xmm1, xmm1
        cvtdq2pd xmm4, qword[rsi]
        subsd xmm0, xmm1
        mulsd xmm1, xmm3
        movapd xmm3, xmm4
        unpckhpd xmm3, xmm4
        mulpd xmm10, xmm3
        movapd xmm5, xmm7
        unpckhpd xmm5, xmm7
        subsd xmm7, xmm5
        mulsd xmm7, xmm4
        movapd xmm5, xmm10
        unpckhpd xmm5, xmm10
        addsd xmm5, xmm10
        addsd xmm5, xmm7
        addsd xmm5, xmm6
        unpckhpd xmm6, xmm6
        subsd xmm5, xmm6
        movapd xmm6, xmm3
        subsd xmm6, xmm11
        mulsd xmm6, xmm8
        mulsd xmm9, xmm3
        subsd xmm6, xmm9
        mulsd xmm0, xmm4
        addsd xmm0, xmm6
        addsd xmm0, xmm1
        xorpd xmm0, xmm2
        divsd xmm0, xmm5
        movsd qword[rdx], xmm0
        movsd xmm0, qword[rdi + 40]
        subsd xmm3, xmm0
        mulsd xmm3, qword[rdi]
        movsd xmm1, qword[rdi + 48]
        movsd xmm2, qword[rdi + 16]
        movsd xmm6, qword[rdi + 24]
        movapd xmm7, xmm2
        mulsd xmm7, xmm1
        mulsd xmm0, xmm1
        subsd xmm0, xmm6
        unpcklpd xmm0, xmm7
        mulpd xmm0, xmm4
        movapd xmm1, xmm0
        unpckhpd xmm1, xmm0
        subsd xmm3, xmm1
        addsd xmm3, xmm0
        mulsd xmm2, xmm6
        addsd xmm2, xmm3
        divsd xmm2, xmm5
        movsd qword[rcx], xmm2
        pop rbp
        ret
find_leftmost_to_line:
        push rbp
        mov rbp, rsp
        push rax
        mov dword[rbp - 8], edx
        mov dword[rbp - 4], ecx
        xor eax, eax
qr_LBB18_1:
        cmp rax, 2
        je qr_LBB18_5
        mov ecx, dword[rbp + 4*rax - 8]
        mov r8d, dword[rdi + 4]
        imul r8d, ecx
        mov edx, dword[rdi]
        imul edx, esi
        sub edx, r8d
        cmp edx, dword[rdi + 8]
        jge qr_LBB18_4
        mov dword[rdi + 8], edx
        mov rdx, qword[rdi + 24]
        mov dword[rdx], ecx
        mov dword[rdx + 4], esi
qr_LBB18_4:
        inc rax
        jmp qr_LBB18_1
qr_LBB18_5:
        add rsp, 8
        pop rbp
        ret
timing_scan:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r8d, dword[rsi]
        mov r14d, dword[rsi + 4]
        push -1
        pop rax
        mov ecx, r8d
        or ecx, r14d
        js qr_LBB19_17
        mov ecx, dword[rdi + 16]
        cmp r8d, ecx
        jge qr_LBB19_17
        mov esi, dword[rdx]
        mov r11d, dword[rdi + 20]
        cmp r14d, r11d
        setge r9b
        test esi, esi
        sets r10b
        or r10b, r9b
        jne qr_LBB19_17
        mov r9d, dword[rdx + 4]
        test r9d, r9d
        sets dl
        cmp esi, ecx
        setae r10b
        or r10b, dl
        cmp r9d, r11d
        setge dl
        or dl, r10b
        jne qr_LBB19_17
        mov qword[rbp - 64], rdi
        sub esi, r8d
        sub r9d, r14d
        mov edi, esi
        neg edi
        cmovs edi, esi
        mov r10d, r9d
        neg r10d
        cmovs r10d, r9d
        cmp edi, r10d
        mov eax, r9d
        cmovg eax, esi
        cmovle r9d, esi
        mov edx, r9d
        sar edx, 31
        or edx, 1
        mov dword[rbp - 44], edx
        mov edx, r9d
        neg edx
        cmovs edx, r9d
        mov dword[rbp - 48], edx
        mov r15d, eax
        neg r15d
        cmovs r15d, eax
        sar eax, 31
        or eax, 1
        mov dword[rbp - 52], eax
        xor r13d, r13d
        xor r12d, r12d
        xor ebx, ebx
        xor eax, eax
qr_LBB19_5:
        cmp r12d, r15d
        jg qr_LBB19_17
        test r14d, r14d
        js qr_LBB19_17
        cmp r14d, r11d
        jae qr_LBB19_17
        test r8d, r8d
        js qr_LBB19_17
        cmp r8d, ecx
        jae qr_LBB19_17
        mov edx, r11d
        mov rsi, qword[rbp - 64]
        mov r9, qword[rsi + 8]
        mov esi, r14d
        imul esi, ecx
        add esi, r8d
        movsxd r11, esi
        cmp ebx, 2
        setge sil
        inc ebx
        cmp byte[r9 + r11], 0
        mov r9d, 0
        cmovne ebx, r9d
        setne r11b
        add r13d, dword[rbp - 48]
        cmp edi, r10d
        mov r9d, r14d
        cmovg r9d, r8d
        add r9d, dword[rbp - 52]
        cmp edi, r10d
        jle qr_LBB19_13
        cmp r13d, r15d
        jge qr_LBB19_18
        mov r8d, r9d
        mov r9d, r14d
        jmp qr_LBB19_16
qr_LBB19_13:
        cmp r13d, r15d
        jl qr_LBB19_16
        add r8d, dword[rbp - 44]
        jmp qr_LBB19_15
qr_LBB19_18:
        add r14d, dword[rbp - 44]
        mov r8d, r9d
        mov r9d, r14d
qr_LBB19_15:
        sub r13d, r15d
qr_LBB19_16:
        and r11b, sil
        movzx esi, r11b
        add eax, esi
        inc r12d
        mov r14d, r9d
        mov r11d, edx
        jmp qr_LBB19_5
qr_LBB19_17:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fitness_all:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[rbp - 44], esi
        movsxd rax, esi
        shl rax, 7
        mov qword[rbp - 80], rdi
        mov qword[rbp - 64], rax
        mov eax, dword[rdi + rax + 8000]
        xor r12d, r12d
        mov qword[rbp - 56], rax
        xor r15d, r15d
        mov r14, qword[rbp - 80]
        mov ebx, dword[rbp - 44]
qr_LBB20_1:
        add eax, -14
        cmp r15d, eax
        jge qr_LBB20_3
        lea r13d, [r15 + 7]
        mov rdi, r14
        mov esi, ebx
        mov edx, r13d
        push 6
        pop rcx
        call fitness_cell
        mov dword[rbp - 72], r12d
        mov r12d, eax
        mov rdi, r14
        mov esi, ebx
        push 6
        pop rdx
        mov ecx, r13d
        call fitness_cell
        add eax, r12d
        mov r12d, dword[rbp - 72]
        mov ecx, eax
        neg ecx
        test r15b, 1
        cmovne ecx, eax
        add r12d, ecx
        mov rax, qword[rbp - 64]
        mov eax, dword[r14 + rax + 8000]
        inc r15d
        jmp qr_LBB20_1
qr_LBB20_3:
        mov r14, qword[rbp - 80]
        mov rdi, r14
        mov ebx, dword[rbp - 44]
        mov esi, ebx
        xor edx, edx
        xor ecx, ecx
        call fitness_capstone
        mov r13d, eax
        add r13d, r12d
        mov r15, qword[rbp - 64]
        mov edx, dword[r14 + r15 + 8000]
        add edx, -7
        mov rdi, r14
        mov esi, ebx
        xor ecx, ecx
        call fitness_capstone
        mov r12d, eax
        add r12d, r13d
        mov ecx, dword[r14 + r15 + 8000]
        add ecx, -7
        mov rdi, r14
        mov esi, ebx
        xor edx, edx
        call fitness_capstone
        mov r15d, eax
        add r15d, r12d
        mov rax, qword[rbp - 56]
        lea ecx, [rax - 181]
        cmp ecx, -167
        jae qr_LBB20_4
qr_LBB20_17:
        mov eax, r15d
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
qr_LBB20_4:
        add eax, -17
        mov cx, 4
        cwd
        idiv cx
        movsx rax, ax
        mov eax, eax
        imul rcx, rax, 80
        lea rax, [quirc_version_db]
        mov qword[rbp - 56], rcx
        add rcx, rax
        add rcx, 4
        xor eax, eax
        push 7
        pop rdx
qr_LBB20_5:
        cmp rax, 7
        je qr_LBB20_9
        cmp dword[rcx + 4*rax], 0
        je qr_LBB20_8
        inc rax
        jmp qr_LBB20_5
qr_LBB20_8:
        mov edx, eax
qr_LBB20_9:
        mov dword[rbp - 84], edx
        movsxd rax, edx
        mov qword[rbp - 72], rax
        push 2
        pop rcx
        mov r14, qword[rbp - 80]
        mov ebx, dword[rbp - 44]
qr_LBB20_10:
        cmp rcx, qword[rbp - 72]
        jae qr_LBB20_11
        mov rax, qword[rbp - 56]
        lea rax, [rax + 4*rcx]
        mov qword[rbp - 64], rcx
        lea rcx, [quirc_version_db]
        mov r13d, dword[rcx + rax]
        mov rdi, r14
        mov esi, ebx
        push 6
        pop rdx
        mov ecx, r13d
        call fitness_apat
        mov r12d, eax
        add r12d, r15d
        mov rdi, r14
        mov esi, ebx
        mov edx, r13d
        push 6
        pop rcx
        call fitness_apat
        mov rcx, qword[rbp - 64]
        mov r15d, eax
        add r15d, r12d
        inc rcx
        jmp qr_LBB20_10
qr_LBB20_11:
        mov r12d, dword[rbp - 84]
        lea rax, [quirc_version_db]
        mov rcx, qword[rbp - 56]
        lea r13, [rcx + rax]
        add r13, 8
        dec r12
        push 1
        pop rdx
        add rax, rcx
        mov qword[rbp - 56], rax
qr_LBB20_12:
        cmp rdx, qword[rbp - 72]
        jae qr_LBB20_17
        mov rax, qword[rbp - 56]
        mov qword[rbp - 64], rdx
        lea rbx, [rax + 4*rdx]
        add rbx, 4
        xor r14d, r14d
qr_LBB20_14:
        cmp r12, r14
        je qr_LBB20_16
        mov edx, dword[rbx]
        mov ecx, dword[r13 + 4*r14]
        mov rdi, qword[rbp - 80]
        mov esi, dword[rbp - 44]
        call fitness_apat
        add r15d, eax
        inc r14
        jmp qr_LBB20_14
qr_LBB20_16:
        mov rdx, qword[rbp - 64]
        inc rdx
        jmp qr_LBB20_12
fitness_cell:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rbx, rdi
        movsxd rax, esi
        shl rax, 7
        lea r14, [rdi + rax]
        add r14, 8008
        cvtsi2sd xmm0, edx
        movsd qword[rbp - 80], xmm0
        cvtsi2sd xmm0, ecx
        movsd qword[rbp - 64], xmm0
        xor eax, eax
        lea r13, [fitness_cell.offsets]
        lea r15, [rbp - 56]
        mov qword[rbp - 48], 0
qr_LBB21_1:
        cmp rax, 3
        je qr_LBB21_10
        mov qword[rbp - 72], rax
        movsd xmm0, qword[r13 + 8*rax]
        addsd xmm0, qword[rbp - 64]
        movsd qword[rbp - 88], xmm0
        xor r12d, r12d
qr_LBB21_3:
        cmp r12, 24
        je qr_LBB21_9
        movsd xmm0, qword[r12 + r13]
        addsd xmm0, qword[rbp - 80]
        mov rdi, r14
        movsd xmm1, qword[rbp - 88]
        mov rsi, r15
        call perspective_map
        mov eax, dword[rbp - 52]
        test eax, eax
        js qr_LBB21_8
        cmp eax, dword[rbx + 20]
        setge dl
        mov ecx, dword[rbp - 56]
        test ecx, ecx
        sets sil
        or sil, dl
        jne qr_LBB21_8
        mov edx, dword[rbx + 16]
        cmp ecx, edx
        jge qr_LBB21_8
        mov rsi, qword[rbx + 8]
        imul edx, eax
        add edx, ecx
        movsxd rax, edx
        xor ecx, ecx
        cmp byte[rsi + rax], 1
        setae cl
        mov rax, qword[rbp - 48]
        lea eax, [rax + 2*rcx]
        dec eax
        mov qword[rbp - 48], rax
qr_LBB21_8:
        add r12, 8
        jmp qr_LBB21_3
qr_LBB21_9:
        mov rax, qword[rbp - 72]
        inc rax
        jmp qr_LBB21_1
qr_LBB21_10:
        mov rax, qword[rbp - 48]
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fitness_capstone:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, ecx
        mov r14d, edx
        mov r15d, esi
        mov r12, rdi
        add r14d, 3
        add ebx, 3
        mov edx, r14d
        mov ecx, ebx
        call fitness_cell
        mov dword[rbp - 44], eax
        push 1
        pop r8
        mov rdi, r12
        mov esi, r15d
        mov edx, r14d
        mov ecx, ebx
        call fitness_ring
        mov r13d, eax
        add r13d, dword[rbp - 44]
        push 2
        pop r8
        mov rdi, r12
        mov esi, r15d
        mov edx, r14d
        mov ecx, ebx
        call fitness_ring
        sub r13d, eax
        push 3
        pop r8
        mov rdi, r12
        mov esi, r15d
        mov edx, r14d
        mov ecx, ebx
        call fitness_ring
        add eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fitness_apat:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, ecx
        mov r14d, edx
        mov r15d, esi
        mov r12, rdi
        call fitness_cell
        mov r13d, eax
        push 1
        pop r8
        mov rdi, r12
        mov esi, r15d
        mov edx, r14d
        mov ecx, ebx
        call fitness_ring
        sub r13d, eax
        push 2
        pop r8
        mov rdi, r12
        mov esi, r15d
        mov edx, r14d
        mov ecx, ebx
        call fitness_ring
        add eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fitness_ring:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov dword[rbp - 60], esi
        mov qword[rbp - 80], rdi
        lea r9d, [r8 + r8]
        mov esi, edx
        sub esi, r8d
        lea r13d, [r8 + rcx]
        sub ecx, r8d
        add r8d, edx
        xor eax, eax
        mov qword[rbp - 96], r8
        mov ebx, r8d
        mov qword[rbp - 88], rcx
        mov dword[rbp - 44], ecx
        mov dword[rbp - 52], r13d
        mov dword[rbp - 56], esi
        mov ecx, esi
        mov r15, qword[rbp - 80]
        mov r12d, dword[rbp - 60]
qr_LBB24_1:
        sub r9d, 1
        jb qr_LBB24_3
        mov rdi, r15
        mov esi, r12d
        mov dword[rbp - 48], ecx
        mov r14d, eax
        mov edx, dword[rbp - 48]
        mov rcx, qword[rbp - 88]
        mov dword[rbp - 72], r9d
        call fitness_cell
        mov dword[rbp - 68], ebx
        mov ebx, eax
        add ebx, r14d
        mov rdi, r15
        mov esi, r12d
        mov edx, dword[rbp - 56]
        mov ecx, r13d
        call fitness_cell
        mov dword[rbp - 64], eax
        mov rdi, r15
        mov esi, r12d
        mov rdx, qword[rbp - 96]
        mov ecx, dword[rbp - 44]
        call fitness_cell
        mov r14d, eax
        add r14d, dword[rbp - 64]
        add r14d, ebx
        mov ebx, dword[rbp - 68]
        mov rdi, r15
        mov esi, r12d
        mov edx, ebx
        mov ecx, dword[rbp - 52]
        call fitness_cell
        mov ecx, dword[rbp - 48]
        mov r9d, dword[rbp - 72]
        add eax, r14d
        inc ecx
        dec r13d
        inc dword[rbp - 44]
        dec ebx
        jmp qr_LBB24_1
qr_LBB24_3:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
format_syndromes:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        xorps xmm0, xmm0
        movups dqword[rsi + 48], xmm0
        movups dqword[rsi + 32], xmm0
        movups dqword[rsi + 16], xmm0
        movups dqword[rsi], xmm0
        xor r14d, r14d
        push 1
        pop r9
        push 15
        pop r11
        push 1
        pop rbx
        xor ecx, ecx
qr_LBB25_1:
        cmp r14, 6
        je qr_LBB25_8
        mov byte[rsi + r14], 0
        lea r15, [r14 + 1]
        xor r8d, r8d
        lea r13, [gf16_exp]
        xor r12d, r12d
        xor r10d, r10d
qr_LBB25_3:
        mov rax, r8
        xor edx, edx
        div r11
        cmp r10d, 15
        je qr_LBB25_7
        bt edi, r10d
        jae qr_LBB25_6
        imul rax, rax, -15
        xor r12b, byte[r13 + rax]
        mov byte[rsi + r14], r12b
qr_LBB25_6:
        inc r10d
        add r13, r9
        add r8, r9
        jmp qr_LBB25_3
qr_LBB25_7:
        test r12b, r12b
        cmovne ecx, ebx
        inc r9
        mov r14, r15
        jmp qr_LBB25_1
qr_LBB25_8:
        mov eax, ecx
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
berlekamp_massey:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 232
        mov qword[rbp - 56], rcx
        mov r14, rdx
        xorps xmm0, xmm0
        lea rax, [rbp - 272]
        movaps dqword[rax], xmm0
        movaps dqword[rax + 48], xmm0
        movaps dqword[rax + 32], xmm0
        movaps dqword[rax + 16], xmm0
        lea rcx, [rbp - 144]
        movaps dqword[rcx], xmm0
        movaps dqword[rcx + 16], xmm0
        movaps dqword[rcx + 32], xmm0
        movaps dqword[rcx + 48], xmm0
        mov dl, 1
        mov byte[rax], dl
        mov byte[rbp - 41], 1
        mov byte[rcx], dl
        xor ebx, ebx
        test esi, esi
        cmovle esi, ebx
        mov qword[rbp - 72], rsi
        mov qword[rbp - 64], rdi
        lea r12, [rdi - 1]
        push 1
        pop r13
        xor r11d, r11d
qr_LBB26_1:
        cmp rbx, qword[rbp - 72]
        je qr_LBB26_14
        mov rax, qword[rbp - 64]
        mov r15b, byte[rax + rbx]
        movsxd rcx, r11d
        mov rsi, r12
        push 1
        pop rdi
qr_LBB26_3:
        cmp rdi, rcx
        jg qr_LBB26_8
        movzx eax, byte[rbp + rdi - 144]
        test rax, rax
        je qr_LBB26_7
        movzx edx, byte[rsi]
        test rdx, rdx
        je qr_LBB26_7
        mov r8, qword[r14 + 8]
        mov r9, qword[r14 + 16]
        movzx r10d, byte[r8 + rax]
        movzx eax, byte[r8 + rdx]
        add eax, r10d
        xor edx, edx
        idiv dword[r14]
        xor r15b, byte[r9 + rdx]
qr_LBB26_7:
        inc rdi
        dec rsi
        jmp qr_LBB26_3
qr_LBB26_8:
        mov ecx, dword[r14]
        mov rax, qword[r14 + 8]
        movzx edx, byte[rbp - 41]
        movzx edx, byte[rax + rdx]
        mov esi, ecx
        sub esi, edx
        movzx edx, r15b
        movzx eax, byte[rax + rdx]
        add eax, esi
        cdq
        idiv ecx
        test r15b, r15b
        je qr_LBB26_9
        mov ecx, r13d
        mov rax, qword[r14 + 16]
        movsxd rdi, edx
        lea edx, [r11 + r11]
        movsxd rsi, edx
        movzx edx, byte[rax + rdi]
        cmp rbx, rsi
        mov r13, r11
        jge qr_LBB26_11
        lea rdi, [rbp - 144]
        lea rsi, [rbp - 272]
        mov r15d, ecx
        mov r8, r14
        call poly_add
        inc r15d
        mov r11, r13
        mov r13d, r15d
        jmp qr_LBB26_13
qr_LBB26_9:
        inc r13d
        jmp qr_LBB26_13
qr_LBB26_11:
        movaps xmm0, dqword[rbp - 144]
        movaps xmm1, dqword[rbp - 128]
        movaps xmm2, dqword[rbp - 112]
        movaps xmm3, dqword[rbp - 96]
        movaps dqword[rbp - 160], xmm3
        movaps dqword[rbp - 176], xmm2
        movaps dqword[rbp - 192], xmm1
        movaps dqword[rbp - 208], xmm0
        lea rdi, [rbp - 144]
        lea rsi, [rbp - 272]
        mov r8, r14
        call poly_add
        movaps xmm0, dqword[rbp - 208]
        movaps xmm1, dqword[rbp - 192]
        movaps xmm2, dqword[rbp - 176]
        movaps xmm3, dqword[rbp - 160]
        movaps dqword[rbp - 224], xmm3
        movaps dqword[rbp - 240], xmm2
        movaps dqword[rbp - 256], xmm1
        movaps dqword[rbp - 272], xmm0
        mov eax, ebx
        sub eax, r13d
        inc eax
        push 1
        pop r13
        mov byte[rbp - 41], r15b
        mov r11d, eax
qr_LBB26_13:
        inc rbx
        inc r12
        jmp qr_LBB26_1
qr_LBB26_14:
        movaps xmm0, dqword[rbp - 144]
        movaps xmm1, dqword[rbp - 128]
        movaps xmm2, dqword[rbp - 112]
        movaps xmm3, dqword[rbp - 96]
        mov rax, qword[rbp - 56]
        movups dqword[rax + 48], xmm3
        movups dqword[rax + 32], xmm2
        movups dqword[rax + 16], xmm1
        movups dqword[rax], xmm0
        add rsp, 232
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
poly_eval:
        test esi, esi
        je qr_LBB27_7
        push rbp
        mov rbp, rsp
        push rbx
        mov rcx, rdx
        mov r8, qword[rdx + 8]
        movzx eax, sil
        movzx r9d, byte[r8 + rax]
        xor r10d, r10d
        xor r11d, r11d
        xor esi, esi
qr_LBB27_2:
        cmp r11, 64
        je qr_LBB27_3
        movzx eax, byte[rdi + r11]
        test rax, rax
        je qr_LBB27_6
        mov rbx, qword[rcx + 16]
        movzx eax, byte[r8 + rax]
        add eax, r10d
        cdq
        idiv dword[rcx]
        xor sil, byte[rbx + rdx]
qr_LBB27_6:
        inc r11
        add r10d, r9d
        jmp qr_LBB27_2
qr_LBB27_3:
        pop rbx
        pop rbp
        jmp qr_LBB27_8
qr_LBB27_7:
        mov sil, byte[rdi]
qr_LBB27_8:
        mov eax, esi
        ret
poly_add:
        test edx, edx
        je qr_LBB28_7
        push rbp
        mov rbp, rsp
        push rbx
        mov rax, qword[r8 + 8]
        mov edx, edx
        movzx r9d, byte[rax + rdx]
        mov ecx, ecx
        xor r10d, r10d
qr_LBB28_2:
        cmp r10, 64
        je qr_LBB28_6
        lea r11, [rcx + r10]
        mov al, byte[rsi + r10]
        cmp r11d, 64
        setae dl
        test al, al
        sete bl
        or bl, dl
        jne qr_LBB28_5
        movzx eax, al
        mov rdx, qword[r8 + 8]
        mov rbx, qword[r8 + 16]
        movzx eax, byte[rdx + rax]
        add eax, r9d
        xor edx, edx
        idiv dword[r8]
        mov al, byte[rbx + rdx]
        mov edx, r11d
        xor byte[rdi + rdx], al
qr_LBB28_5:
        inc r10
        jmp qr_LBB28_2
qr_LBB28_6:
        pop rbx
        pop rbp
qr_LBB28_7:
        ret
reserved_cell:
        cmp esi, 9
        setl cl
        cmp edx, 9
        setb r8b
        push 1
        pop rax
        test cl, r8b
        jne qr_LBB29_22
        lea ecx, [4*rdi + 17]
        cmp edx, 9
        setb r8b
        lea r9d, [rsi + 8]
        cmp r9d, ecx
        setge r9b
        test r9b, r8b
        jne qr_LBB29_22
        cmp esi, 9
        setl r8b
        lea r9d, [rdx + 8]
        cmp r9d, ecx
        setge r9b
        test r8b, r9b
        jne qr_LBB29_22
        cmp esi, 6
        sete r8b
        cmp edx, 6
        sete r9b
        or r9b, r8b
        jne qr_LBB29_22
        cmp edi, 7
        jl qr_LBB29_7
        cmp esi, 6
        setge r8b
        lea r9d, [rdx + 11]
        cmp r9d, ecx
        setl r9b
        or r9b, r8b
        cmp r9b, 1
        jne qr_LBB29_22
        lea r8d, [rsi + 11]
        cmp r8d, ecx
        setge cl
        cmp edx, 6
        setb r8b
        test cl, r8b
        jne qr_LBB29_22
qr_LBB29_7:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        movsxd rcx, edi
        imul rcx, rcx, 80
        lea rdi, [quirc_version_db]
        lea r10, [rcx + rdi]
        add r10, 4
        push -1
        pop rcx
        xor r9d, r9d
        push 7
        pop rdi
        mov r8d, ecx
qr_LBB29_8:
        cmp r9, 7
        je qr_LBB29_12
        mov r11d, dword[r10 + 4*r9]
        test r11d, r11d
        je qr_LBB29_11
        mov ebx, r11d
        sub ebx, esi
        mov r14d, ebx
        neg r14d
        cmovs r14d, ebx
        cmp r14d, 3
        cmovl ecx, r9d
        sub r11d, edx
        mov ebx, r11d
        neg ebx
        cmovs ebx, r11d
        cmp ebx, 3
        cmovl r8d, r9d
        inc r9
        jmp qr_LBB29_8
qr_LBB29_11:
        mov edi, r9d
qr_LBB29_12:
        test ecx, ecx
        js qr_LBB29_20
        test r8d, r8d
        js qr_LBB29_20
        dec edi
        test ecx, ecx
        je qr_LBB29_16
        cmp ecx, edi
        jl qr_LBB29_21
qr_LBB29_16:
        test r8d, r8d
        je qr_LBB29_18
        cmp r8d, edi
        jl qr_LBB29_21
qr_LBB29_18:
        cmp r8d, edi
        jne qr_LBB29_20
        cmp ecx, edi
        je qr_LBB29_21
qr_LBB29_20:
        xor eax, eax
qr_LBB29_21:
        pop rbx
        pop r14
        pop rbp
qr_LBB29_22:
        ret
read_bit:
        push rbp
        mov rbp, rsp
        mov r9, rdx
        mov r10d, dword[rdx + 8896]
        mov eax, dword[rdi + 32]
        imul eax, ecx
        add eax, r8d
        mov edx, eax
        sar edx, 3
        movsxd rdx, edx
        movzx edx, byte[rdi + rdx + 36]
        and eax, 7
        xor edi, edi
        bt edx, eax
        setb dil
        mov eax, dword[rsi + 8]
        cmp eax, 7
        je qr_LBB30_17
        cmp eax, 1
        je qr_LBB30_12
        cmp eax, 2
        je qr_LBB30_14
        cmp eax, 3
        je qr_LBB30_13
        cmp eax, 4
        je qr_LBB30_8
        cmp eax, 5
        je qr_LBB30_11
        cmp eax, 6
        je qr_LBB30_10
        test eax, eax
        je qr_LBB30_9
        jmp qr_LBB30_21
qr_LBB30_8:
        push 2
        pop rsi
        mov eax, ecx
        cdq
        idiv esi
        mov ecx, eax
        push 3
        pop rsi
        mov eax, r8d
        xor edx, edx
        div esi
        mov r8d, eax
qr_LBB30_9:
        add r8d, ecx
        jmp qr_LBB30_18
qr_LBB30_10:
        imul r8d, ecx
        push 3
        pop rcx
        mov eax, r8d
        cdq
        idiv ecx
        add edx, r8d
        not edx
        and edx, 1
        mov r8d, edx
        jmp qr_LBB30_19
qr_LBB30_11:
        imul r8d, ecx
        push 2
        pop rcx
        mov eax, r8d
        cdq
        idiv ecx
        mov ecx, edx
        push 3
        pop rsi
        mov eax, r8d
        cdq
        idiv esi
        xor r8d, r8d
        add edx, ecx
        jmp qr_LBB30_16
qr_LBB30_12:
        not ecx
        and ecx, 1
        mov r8d, ecx
        jmp qr_LBB30_19
qr_LBB30_13:
        add r8d, ecx
        push 3
        pop rcx
        mov eax, r8d
        cdq
        idiv ecx
        jmp qr_LBB30_15
qr_LBB30_14:
        push 3
        pop rcx
        mov eax, r8d
        xor edx, edx
        div ecx
qr_LBB30_15:
        xor r8d, r8d
        test edx, edx
qr_LBB30_16:
        sete r8b
        jmp qr_LBB30_19
qr_LBB30_17:
        mov eax, r8d
        imul eax, ecx
        push 3
        pop rsi
        cdq
        idiv esi
        add r8d, ecx
        add r8d, edx
qr_LBB30_18:
        not r8d
        and r8d, 1
qr_LBB30_19:
        test r8d, r8d
        je qr_LBB30_21
        xor edi, 1
qr_LBB30_21:
        test edi, edi
        je qr_LBB30_23
        mov ecx, r10d
        and ecx, 7
        sar r10d, 3
        mov eax, 128
        shr eax, cl
        movsxd rcx, r10d
        or byte[r9 + rcx], al
        mov r10d, dword[r9 + 8896]
qr_LBB30_23:
        inc r10d
        mov dword[r9 + 8896], r10d
        pop rbp
        ret
block_syndromes:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r8d, edx
        mov ebx, esi
        xorps xmm0, xmm0
        movups dqword[rcx + 48], xmm0
        movups dqword[rcx + 32], xmm0
        movups dqword[rcx + 16], xmm0
        movups dqword[rcx], xmm0
        xor r10d, r10d
        test esi, esi
        mov eax, 0
        cmovg eax, esi
        mov qword[rbp - 48], rax
        test edx, edx
        cmovle r8d, r10d
        dec ebx
        lea r14, [gf256_log]
        mov r15d, 255
        lea r12, [gf256_exp]
        xor r9d, r9d
qr_LBB31_1:
        cmp r10, r8
        je qr_LBB31_8
        xor r13d, r13d
        mov r11, qword[rbp - 48]
        mov esi, ebx
qr_LBB31_3:
        sub r11, 1
        jb qr_LBB31_7
        movsxd rax, esi
        movzx eax, byte[rdi + rax]
        test rax, rax
        je qr_LBB31_6
        movzx eax, byte[rax + r14]
        add eax, r13d
        cdq
        idiv r15d
        movsxd rax, edx
        mov al, byte[rax + r12]
        xor byte[rcx + r10], al
qr_LBB31_6:
        add r13d, r10d
        dec esi
        jmp qr_LBB31_3
qr_LBB31_7:
        cmp byte[rcx + r10], 0
        push 1
        pop rax
        cmovne r9d, eax
        inc r10
        jmp qr_LBB31_1
qr_LBB31_8:
        mov eax, r9d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
take_bits:
        push rbp
        mov rbp, rsp
        xor eax, eax
qr_LBB32_1:
        sub esi, 1
        jb qr_LBB32_4
        mov edx, dword[rdi + 8900]
        cmp edx, dword[rdi + 8896]
        jge qr_LBB32_4
        mov ecx, edx
        sar ecx, 3
        movsxd rcx, ecx
        movzx r8d, byte[rdi + rcx + 8904]
        mov ecx, edx
        and cl, 7
        shl r8d, cl
        shr r8b, 7
        movzx ecx, r8b
        lea eax, [rcx + 2*rax]
        inc edx
        mov dword[rdi + 8900], edx
        jmp qr_LBB32_1
qr_LBB32_4:
        pop rbp
        ret
numeric_tuple:
        mov eax, dword[rsi + 8896]
        sub eax, dword[rsi + 8900]
        cmp eax, edx
        jge qr_LBB33_2
        push -1
        pop rax
        ret
qr_LBB33_2:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, ecx
        mov r14, rdi
        mov rdi, rsi
        mov esi, edx
        call take_bits
        push 10
        pop rcx
        mov esi, ebx
qr_LBB33_3:
        test esi, esi
        jle qr_LBB33_5
        cdq
        idiv ecx
        dec esi
        add dl, 48
        mov edi, dword[r14 + 8912]
        add edi, esi
        movsxd rdi, edi
        mov byte[r14 + rdi + 16], dl
        jmp qr_LBB33_3
qr_LBB33_5:
        add dword[r14 + 8912], ebx
        xor eax, eax
        pop rbx
        pop r14
        pop rbp
        ret
alpha_tuple:
        mov eax, dword[rsi + 8896]
        sub eax, dword[rsi + 8900]
        cmp eax, edx
        jge qr_LBB34_2
        push -1
        pop rax
        ret
qr_LBB34_2:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, ecx
        mov r14, rdi
        mov rdi, rsi
        mov esi, edx
        call take_bits
        lea ecx, [rbx - 1]
        push 45
        pop rsi
        lea rdi, [qr_L_str_7]
qr_LBB34_3:
        cmp ecx, -1
        je qr_LBB34_5
        cdq
        idiv esi
        movsxd rdx, edx
        mov dl, byte[rdx + rdi]
        mov r8d, dword[r14 + 8912]
        add r8d, ecx
        movsxd r8, r8d
        mov byte[r14 + r8 + 16], dl
        dec ecx
        jmp qr_LBB34_3
qr_LBB34_5:
        add dword[r14 + 8912], ebx
        xor eax, eax
        pop rbx
        pop r14
        pop rbp
        ret
        align 16
quirc_version_db:
        db 80 dup 0
        dd 26
        db 28 dup 0
        dd 26
        dd 16
        dd 1
        dd 26
        dd 19
        dd 1
        dd 26
        dd 9
        dd 1
        dd 26
        dd 13
        dd 1
        dd 44
        dd 6
        dd 18
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 44
        dd 28
        dd 1
        dd 44
        dd 34
        dd 1
        dd 44
        dd 16
        dd 1
        dd 44
        dd 22
        dd 1
        dd 70
        dd 6
        dd 22
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 70
        dd 44
        dd 1
        dd 70
        dd 55
        dd 1
        dd 35
        dd 13
        dd 2
        dd 35
        dd 17
        dd 2
        dd 100
        dd 6
        dd 26
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 50
        dd 32
        dd 2
        dd 100
        dd 80
        dd 1
        dd 25
        dd 9
        dd 4
        dd 50
        dd 24
        dd 2
        dd 134
        dd 6
        dd 30
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 67
        dd 43
        dd 2
        dd 134
        dd 108
        dd 1
        dd 33
        dd 11
        dd 2
        dd 33
        dd 15
        dd 2
        dd 172
        dd 6
        dd 34
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 43
        dd 27
        dd 4
        dd 86
        dd 68
        dd 2
        dd 43
        dd 15
        dd 4
        dd 43
        dd 19
        dd 4
        dd 196
        dd 6
        dd 22
        dd 38
        dd 0
        dd 0
        dd 0
        dd 0
        dd 49
        dd 31
        dd 4
        dd 98
        dd 78
        dd 2
        dd 39
        dd 13
        dd 4
        dd 32
        dd 14
        dd 2
        dd 242
        dd 6
        dd 24
        dd 42
        dd 0
        dd 0
        dd 0
        dd 0
        dd 60
        dd 38
        dd 2
        dd 121
        dd 97
        dd 2
        dd 40
        dd 14
        dd 4
        dd 40
        dd 18
        dd 4
        dd 292
        dd 6
        dd 26
        dd 46
        dd 0
        dd 0
        dd 0
        dd 0
        dd 58
        dd 36
        dd 3
        dd 146
        dd 116
        dd 2
        dd 36
        dd 12
        dd 4
        dd 36
        dd 16
        dd 4
        dd 346
        dd 6
        dd 28
        dd 50
        dd 0
        dd 0
        dd 0
        dd 0
        dd 69
        dd 43
        dd 4
        dd 86
        dd 68
        dd 2
        dd 43
        dd 15
        dd 6
        dd 43
        dd 19
        dd 6
        dd 404
        dd 6
        dd 30
        dd 54
        dd 0
        dd 0
        dd 0
        dd 0
        dd 80
        dd 50
        dd 1
        dd 101
        dd 81
        dd 4
        dd 36
        dd 12
        dd 3
        dd 50
        dd 22
        dd 4
        dd 466
        dd 6
        dd 32
        dd 58
        dd 0
        dd 0
        dd 0
        dd 0
        dd 58
        dd 36
        dd 6
        dd 116
        dd 92
        dd 2
        dd 42
        dd 14
        dd 7
        dd 46
        dd 20
        dd 4
        dd 532
        dd 6
        dd 34
        dd 62
        dd 0
        dd 0
        dd 0
        dd 0
        dd 59
        dd 37
        dd 8
        dd 133
        dd 107
        dd 4
        dd 33
        dd 11
        dd 12
        dd 44
        dd 20
        dd 8
        dd 581
        dd 6
        dd 26
        dd 46
        dd 66
        dd 0
        dd 0
        dd 0
        dd 64
        dd 40
        dd 4
        dd 145
        dd 115
        dd 3
        dd 36
        dd 12
        dd 11
        dd 36
        dd 16
        dd 11
        dd 655
        dd 6
        dd 26
        dd 48
        dd 70
        dd 0
        dd 0
        dd 0
        dd 65
        dd 41
        dd 5
        dd 109
        dd 87
        dd 5
        dd 36
        dd 12
        dd 11
        dd 54
        dd 24
        dd 5
        dd 733
        dd 6
        dd 26
        dd 50
        dd 74
        dd 0
        dd 0
        dd 0
        dd 73
        dd 45
        dd 7
        dd 122
        dd 98
        dd 5
        dd 45
        dd 15
        dd 3
        dd 43
        dd 19
        dd 15
        dd 815
        dd 6
        dd 30
        dd 54
        dd 78
        dd 0
        dd 0
        dd 0
        dd 74
        dd 46
        dd 10
        dd 135
        dd 107
        dd 1
        dd 42
        dd 14
        dd 2
        dd 50
        dd 22
        dd 1
        dd 901
        dd 6
        dd 30
        dd 56
        dd 82
        dd 0
        dd 0
        dd 0
        dd 69
        dd 43
        dd 9
        dd 150
        dd 120
        dd 5
        dd 42
        dd 14
        dd 2
        dd 50
        dd 22
        dd 17
        dd 991
        dd 6
        dd 30
        dd 58
        dd 86
        dd 0
        dd 0
        dd 0
        dd 70
        dd 44
        dd 3
        dd 141
        dd 113
        dd 3
        dd 39
        dd 13
        dd 9
        dd 47
        dd 21
        dd 17
        dd 1085
        dd 6
        dd 34
        dd 62
        dd 90
        dd 0
        dd 0
        dd 0
        dd 67
        dd 41
        dd 3
        dd 135
        dd 107
        dd 3
        dd 43
        dd 15
        dd 15
        dd 54
        dd 24
        dd 15
        dd 1156
        dd 6
        dd 28
        dd 50
        dd 72
        dd 92
        dd 0
        dd 0
        dd 68
        dd 42
        dd 17
        dd 144
        dd 116
        dd 4
        dd 46
        dd 16
        dd 19
        dd 50
        dd 22
        dd 17
        dd 1258
        dd 6
        dd 26
        dd 50
        dd 74
        dd 98
        dd 0
        dd 0
        dd 74
        dd 46
        dd 17
        dd 139
        dd 111
        dd 2
        dd 37
        dd 13
        dd 34
        dd 54
        dd 24
        dd 7
        dd 1364
        dd 6
        dd 30
        dd 54
        dd 78
        dd 102
        dd 0
        dd 0
        dd 75
        dd 47
        dd 4
        dd 151
        dd 121
        dd 4
        dd 45
        dd 15
        dd 16
        dd 54
        dd 24
        dd 11
        dd 1474
        dd 6
        dd 28
        dd 54
        dd 80
        dd 106
        dd 0
        dd 0
        dd 73
        dd 45
        dd 6
        dd 147
        dd 117
        dd 6
        dd 46
        dd 16
        dd 30
        dd 54
        dd 24
        dd 11
        dd 1588
        dd 6
        dd 32
        dd 58
        dd 84
        dd 110
        dd 0
        dd 0
        dd 75
        dd 47
        dd 8
        dd 132
        dd 106
        dd 8
        dd 45
        dd 15
        dd 22
        dd 54
        dd 24
        dd 7
        dd 1706
        dd 6
        dd 30
        dd 58
        dd 86
        dd 114
        dd 0
        dd 0
        dd 74
        dd 46
        dd 19
        dd 142
        dd 114
        dd 10
        dd 46
        dd 16
        dd 33
        dd 50
        dd 22
        dd 28
        dd 1828
        dd 6
        dd 34
        dd 62
        dd 90
        dd 118
        dd 0
        dd 0
        dd 73
        dd 45
        dd 22
        dd 152
        dd 122
        dd 8
        dd 45
        dd 15
        dd 12
        dd 53
        dd 23
        dd 8
        dd 1921
        dd 6
        dd 26
        dd 50
        dd 74
        dd 98
        dd 122
        dd 0
        dd 73
        dd 45
        dd 3
        dd 147
        dd 117
        dd 3
        dd 45
        dd 15
        dd 11
        dd 54
        dd 24
        dd 4
        dd 2051
        dd 6
        dd 30
        dd 54
        dd 78
        dd 102
        dd 126
        dd 0
        dd 73
        dd 45
        dd 21
        dd 146
        dd 116
        dd 7
        dd 45
        dd 15
        dd 19
        dd 53
        dd 23
        dd 1
        dd 2185
        dd 6
        dd 26
        dd 52
        dd 78
        dd 104
        dd 130
        dd 0
        dd 75
        dd 47
        dd 19
        dd 145
        dd 115
        dd 5
        dd 45
        dd 15
        dd 23
        dd 54
        dd 24
        dd 15
        dd 2323
        dd 6
        dd 30
        dd 56
        dd 82
        dd 108
        dd 134
        dd 0
        dd 74
        dd 46
        dd 2
        dd 145
        dd 115
        dd 13
        dd 45
        dd 15
        dd 23
        dd 54
        dd 24
        dd 42
        dd 2465
        dd 6
        dd 34
        dd 60
        dd 86
        dd 112
        dd 138
        dd 0
        dd 74
        dd 46
        dd 10
        dd 145
        dd 115
        dd 17
        dd 45
        dd 15
        dd 19
        dd 54
        dd 24
        dd 10
        dd 2611
        dd 6
        dd 30
        dd 58
        dd 86
        dd 114
        dd 142
        dd 0
        dd 74
        dd 46
        dd 14
        dd 145
        dd 115
        dd 17
        dd 45
        dd 15
        dd 11
        dd 54
        dd 24
        dd 29
        dd 2761
        dd 6
        dd 34
        dd 62
        dd 90
        dd 118
        dd 146
        dd 0
        dd 74
        dd 46
        dd 14
        dd 145
        dd 115
        dd 13
        dd 46
        dd 16
        dd 59
        dd 54
        dd 24
        dd 44
        dd 2876
        dd 6
        dd 30
        dd 54
        dd 78
        dd 102
        dd 126
        dd 150
        dd 75
        dd 47
        dd 12
        dd 151
        dd 121
        dd 12
        dd 45
        dd 15
        dd 22
        dd 54
        dd 24
        dd 39
        dd 3034
        dd 6
        dd 24
        dd 50
        dd 76
        dd 102
        dd 128
        dd 154
        dd 75
        dd 47
        dd 6
        dd 151
        dd 121
        dd 6
        dd 45
        dd 15
        dd 2
        dd 54
        dd 24
        dd 46
        dd 3196
        dd 6
        dd 28
        dd 54
        dd 80
        dd 106
        dd 132
        dd 158
        dd 74
        dd 46
        dd 29
        dd 152
        dd 122
        dd 17
        dd 45
        dd 15
        dd 24
        dd 54
        dd 24
        dd 49
        dd 3362
        dd 6
        dd 32
        dd 58
        dd 84
        dd 110
        dd 136
        dd 162
        dd 74
        dd 46
        dd 13
        dd 152
        dd 122
        dd 4
        dd 45
        dd 15
        dd 42
        dd 54
        dd 24
        dd 48
        dd 3532
        dd 6
        dd 26
        dd 54
        dd 82
        dd 110
        dd 138
        dd 166
        dd 75
        dd 47
        dd 40
        dd 147
        dd 117
        dd 20
        dd 45
        dd 15
        dd 10
        dd 54
        dd 24
        dd 43
        dd 3706
        dd 6
        dd 30
        dd 58
        dd 86
        dd 114
        dd 142
        dd 170
        dd 75
        dd 47
        dd 18
        dd 148
        dd 118
        dd 19
        dd 45
        dd 15
        dd 20
        dd 54
        dd 24
        dd 34
        align 16
error_table:
        dq qr_L_str_8
        dq qr_L_str_9
        dq qr_L_str_10
        dq qr_L_str_11
        dq qr_L_str_12
        dq qr_L_str_13
        dq qr_L_str_14
        dq qr_L_str_15
qr_L_str:
        db 85,110,107,110,111,119,110,32,101,114,114,111,114,0
qr_L_str_1:
        db 68,69,67,79,68,69,32,70,65,73,76,69,68,58,32,78,79,32,67,79,68,69,83,32,70,79,85,78,68,10,0
qr_L_str_2:
        db 68,69,67,79,68,69,32,70,65,73,76,69,68,58,32,0
qr_L_str_3:
        db 82,69,67,79,71,78,73,90,69,68,58,32,0
qr_L_str_4:
        db 10,0
        align 16
finder_scan.check:
        dd 1
        dd 1
        dd 3
        dd 1
        dd 1
        align 16
measure_timing_pattern.us:
        dq 0x401a000000000000
        dq 0x401a000000000000
        dq 0x3fe0000000000000
        align 16
measure_timing_pattern.vs:
        dq 0x3fe0000000000000
        dq 0x401a000000000000
        dq 0x401a000000000000
        align 16
find_alignment_pattern.dx_map:
        dd 1
        dd 0
        dd 4294967295
        dd 0
        align 16
find_alignment_pattern.dy_map:
        dd 0
        dd 4294967295
        dd 0
        dd 1
        align 16
fitness_cell.offsets:
        dq 0x3fd3333333333333
        dq 0x3fe0000000000000
        dq 0x3fe6666666666666
        align 16
read_format.xs:
        dd 8
        dd 8
        dd 8
        dd 8
        dd 8
        dd 8
        dd 8
        dd 8
        dd 7
        dd 5
        dd 4
        dd 3
        dd 2
        dd 1
        dd 0
        align 16
read_format.ys:
        dd 0
        dd 1
        dd 2
        dd 3
        dd 4
        dd 5
        dd 7
        dd 8
        dd 8
        dd 8
        dd 8
        dd 8
        dd 8
        dd 8
        dd 8
        align 16
gf16_exp:
        db 1,2,4,8,3,6,12,11,5,10,7,14,15,13,9,1
        align 16
gf16_log:
        db 0,15,1,4,2,8,5,10,3,14,9,7,6,13,11,12
        align 8
gf16:
        dd 15
        db 4 dup 0
        dq gf16_log
        dq gf16_exp
        align 16
gf256_exp:
        db 1,2,4,8,16,32,64,128,29,58,116,232,205,135,19,38,76,152,45,90,180,117,234,201,143,3,6,12,24,48,96,192,157,39,78,156,37,74,148,53,106,212,181,119,238,193,159,35,70,140,5,10,20,40,80,160,93,186,105,210,185,111,222,161,95,190,97,194,153,47,94,188,101,202,137,15,30,60,120,240,253,231,211,187,107,214,177,127,254,225,223,163,91,182,113,226,217,175,67,134,17,34,68,136,13,26,52,104,208,189,103,206,129,31,62,124,248,237,199,147,59,118,236,197,151,51,102,204,133,23,46,92,184,109,218,169,79,158,33,66,132,21,42,84,168,77,154,41,82,164,85,170,73,146,57,114,228,213,183,115,230,209,191,99,198,145,63,126,252,229,215,179,123,246,241,255,227,219,171,75,150,49,98,196,149,55,110,220,165,87,174,65,130,25,50,100,200,141,7,14,28,56,112,224,221,167,83,166,81,162,89,178,121,242,249,239,195,155,43,86,172,69,138,9,18,36,72,144,61,122,244,245,247,243,251,235,203,139,11,22,44,88,176,125,250,233,207,131,27,54,108,216,173,71,142,1
        align 16
gf256_log:
        db 0,255,1,25,2,50,26,198,3,223,51,238,27,104,199,75,4,100,224,14,52,141,239,129,28,193,105,248,200,8,76,113,5,138,101,47,225,36,15,33,53,147,142,218,240,18,130,69,29,181,194,125,106,39,249,185,201,154,9,120,77,228,114,166,6,191,139,98,102,221,48,253,226,152,37,179,16,145,34,136,54,208,148,206,143,150,219,189,241,210,19,92,131,56,70,64,30,66,182,163,195,72,126,110,107,58,40,84,250,133,186,61,202,94,155,159,10,21,121,43,78,212,229,172,115,243,167,87,7,112,192,247,140,128,99,13,103,74,222,237,49,197,254,24,227,165,153,119,38,184,180,124,17,68,146,217,35,32,137,46,55,63,209,91,149,188,207,205,144,135,151,178,220,252,190,97,242,86,211,171,20,42,93,158,132,60,57,83,71,109,65,162,31,45,67,216,183,123,164,118,196,23,73,236,127,12,111,246,108,161,59,82,41,157,85,170,251,96,134,177,187,204,62,90,203,89,95,176,156,169,160,81,11,245,22,235,122,117,44,215,79,174,213,233,230,231,173,232,116,214,244,234,168,80,88,175
        align 8
gf256:
        dd 255
        db 4 dup 0
        dq gf256_log
        dq gf256_exp
qr_L_str_7:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,32,36,37,42,43,45,46,47,58,0
qr_L_str_8:
        db 83,117,99,99,101,115,115,0
qr_L_str_9:
        db 73,110,118,97,108,105,100,32,103,114,105,100,32,115,105,122,101,0
qr_L_str_10:
        db 73,110,118,97,108,105,100,32,118,101,114,115,105,111,110,0
qr_L_str_11:
        db 70,111,114,109,97,116,32,100,97,116,97,32,69,67,67,32,102,97,105,108,117,114,101,0
qr_L_str_12:
        db 69,67,67,32,102,97,105,108,117,114,101,0
qr_L_str_13:
        db 85,110,107,110,111,119,110,32,100,97,116,97,32,116,121,112,101,0
qr_L_str_14:
        db 68,97,116,97,32,111,118,101,114,102,108,111,119,0
qr_L_str_15:
        db 68,97,116,97,32,117,110,100,101,114,102,108,111,119,0
