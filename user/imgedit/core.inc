; Generated native x86-64 assembly.
        align 2, 0x90
_ZN12libimg_image8set_varsEv:
        push rbp
        mov rbp, rsp
        mov rsi, qword[rdi + 72]
        test rsi, rsi
        je cmm_LBB0_2
        push 80
        pop rcx
        rep movsb
cmm_LBB0_2:
        pop rbp
        ret
        align 2, 0x90
_ZN12libimg_image12convert_intoEj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, esi
        mov rbx, rdi
        mov r15, qword[rdi + 72]
        mov rdi, r15
        call _ZL9img_firstm
        test rax, rax
        je cmm_LBB1_1
        mov r13, rax
        mov qword[rbp - 48], rbx
        xor ebx, ebx
        xor r12d, r12d
cmm_LBB1_3:
        test r13, r13
        je cmm_LBB1_9
        mov rdi, r13
        xor esi, esi
        mov edx, r14d
        xor ecx, ecx
        xor r8d, r8d
        call _ZL17img_convert_layermmjmj
        test rax, rax
        je cmm_LBB1_5
        test rbx, rbx
        je cmm_LBB1_8
        mov qword[rbx + 16], rax
        mov qword[rax + 24], rbx
cmm_LBB1_8:
        mov ecx, dword[r13 + 64]
        mov dword[rax + 64], ecx
        mov ecx, dword[r13 + 68]
        mov dword[rax + 68], ecx
        cmp r15, r13
        cmove r12, rax
        mov r13, qword[r13 + 16]
        mov rbx, rax
        jmp cmm_LBB1_3
cmm_LBB1_9:
        test r12, r12
        je cmm_LBB1_1
        mov rbx, qword[rbp - 48]
        mov rdi, qword[rbx + 72]
        call _ZL11img_destroym
        mov qword[rbx + 72], r12
        push 80
        pop rcx
        mov rdi, rbx
        mov rsi, r12
        rep movsb
        mov al, 1
        jmp cmm_LBB1_11
cmm_LBB1_5:
        mov rdi, rbx
        call _ZL11img_destroym
cmm_LBB1_1:
        xor eax, eax
cmm_LBB1_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL11img_destroym:
        push rbp
        mov rbp, rsp
        call _ZL9img_firstm
        lea rcx, [_ZL8cmm_bins]
cmm_LBB2_1:
        test rax, rax
        je cmm_LBB2_3
        mov rdx, qword[rax + 16]
        mov esi, dword[rax - 16]
        mov rdi, qword[rcx + 8*rsi]
        mov qword[rax], rdi
        mov qword[rcx + 8*rsi], rax
        mov rax, rdx
        jmp cmm_LBB2_1
cmm_LBB2_3:
        pop rbp
        ret
        align 2, 0x90
_ZN12libimg_image15replace_2colorsEjjjj:
        cmp dword[rdi + 32], 3
        jne cmm_LBB3_9
        mov rax, qword[rdi + 40]
        test rax, rax
        je cmm_LBB3_9
        push rbp
        mov rbp, rsp
        xor r9d, r9d
cmm_LBB3_3:
        mov r10d, dword[rdi + 8]
        imul r10d, dword[rdi + 4]
        cmp r9, r10
        jae cmm_LBB3_8
        mov r11d, dword[rax + 4*r9]
        mov r10d, edx
        cmp r11d, esi
        je cmm_LBB3_6
        mov r10d, r8d
        cmp r11d, ecx
        jne cmm_LBB3_7
cmm_LBB3_6:
        mov dword[rax + 4*r9], r10d
cmm_LBB3_7:
        inc r9
        jmp cmm_LBB3_3
cmm_LBB3_8:
        pop rbp
cmm_LBB3_9:
        ret
        align 2, 0x90
_ZN12libimg_image13replace_colorEjj:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        mov r8d, edx
        pop rbp
        jmp _ZN12libimg_image15replace_2colorsEjjjj
        align 2, 0x90
_ZN12libimg_image4drawEiiiiii:
        push rbp
        mov rbp, rsp
        mov rdi, qword[rdi + 72]
        pop rbp
        jmp _ZL8img_drawmiiiiii
_ZL8img_drawmiiiiii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov dword[rbp - 64], esi
        mov dword[rbp - 60], edx
        mov dword[rbp - 56], ecx
        mov dword[rbp - 52], r8d
        mov dword[rbp - 48], r9d
        test rdi, rdi
        je cmm_LBB6_10
        mov ecx, dword[frame_w]
        mov r8d, dword[rdi + 4]
        mov qword[rbp - 88], rdi
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 48]
        lea rdx, [rbp - 56]
        call _ZL8img_clipRiS_S_jj
        mov rdx, qword[rbp - 88]
        test al, al
        je cmm_LBB6_10
        mov ecx, dword[frame_h]
        mov r8d, dword[rdx + 8]
        lea rdi, [rbp - 60]
        lea rsi, [rbp + 16]
        lea rdx, [rbp - 52]
        call _ZL8img_clipRiS_S_jj
        test al, al
        je cmm_LBB6_10
        mov eax, dword[rbp - 52]
        mov ecx, dword[rbp - 56]
        mov edx, dword[rbp - 48]
        mov dword[rbp - 72], edx
        mov edx, dword[rbp + 16]
        mov qword[rbp - 96], rdx
        mov edx, dword[rbp - 60]
        mov dword[rbp - 44], edx
        xor edx, edx
        test ecx, ecx
        cmovle ecx, edx
        mov dword[rbp - 76], ecx
        mov ecx, dword[rbp - 64]
        mov dword[rbp - 68], ecx
        test eax, eax
        cmovle eax, edx
        mov dword[rbp - 80], eax
cmm_LBB6_4:
        cmp edx, dword[rbp - 80]
        je cmm_LBB6_9
        mov rax, qword[rbp - 96]
        mov qword[rbp - 104], rdx
        lea r14d, [rax + rdx]
        mov r12, qword[frame]
        mov r15d, dword[rbp - 72]
        mov ebx, dword[rbp - 68]
        mov r13d, dword[rbp - 76]
cmm_LBB6_6:
        sub r13d, 1
        jb cmm_LBB6_7
        mov rdi, qword[rbp - 88]
        mov esi, r15d
        mov edx, r14d
        call _ZL9img_pixelPK12libimg_imagejj
        and eax, 16777215
        mov ecx, dword[frame_w]
        imul ecx, dword[rbp - 44]
        add ecx, ebx
        mov dword[r12 + 4*rcx], eax
        inc ebx
        inc r15d
        jmp cmm_LBB6_6
cmm_LBB6_7:
        mov rdx, qword[rbp - 104]
        inc edx
        inc dword[rbp - 44]
        jmp cmm_LBB6_4
cmm_LBB6_9:
        mov byte[_ZL9cmm_dirty], 1
cmm_LBB6_10:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN4_rgb10DwordToRgbEj:
        push rbp
        mov rbp, rsp
        mov eax, esi
        mov byte[rdi], al
        mov byte[rdi + 1], ah
        shr eax, 16
        mov byte[rdi + 2], al
        pop rbp
        ret
        align 2, 0x90
_ZN4_rgb6SetRgbEjjj:
        push rbp
        mov rbp, rsp
        mov byte[rdi + 2], sil
        mov byte[rdi + 1], dl
        mov byte[rdi], cl
        pop rbp
        ret
        align 2, 0x90
_ZN4_rgb10RgbToDwordEv:
        push rbp
        mov rbp, rsp
        movzx ecx, word[rdi + 1]
        shl ecx, 8
        movzx eax, byte[rdi]
        or eax, ecx
        pop rbp
        ret
_Z9MixColorsjjj:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r8d, edx
        mov eax, edi
        mov r10d, edi
        shr r10d, 8
        shr edi, 16
        mov r9d, esi
        shr r9d, 8
        mov ecx, esi
        shr ecx, 16
        mov ebx, 255
        mov r14d, 255
        sub r14d, edx
        and eax, ebx
        imul eax, edx
        xor edx, edx
        div ebx
        mov r11d, eax
        and esi, ebx
        imul esi, r14d
        mov eax, esi
        xor edx, edx
        div ebx
        mov esi, eax
        add esi, r11d
        and r10d, ebx
        imul r10d, r8d
        mov eax, r10d
        xor edx, edx
        div ebx
        mov r10d, eax
        and r9d, ebx
        imul r9d, r14d
        mov eax, r9d
        xor edx, edx
        div ebx
        mov r9d, eax
        add r9d, r10d
        and r9d, ebx
        and edi, ebx
        imul edi, r8d
        mov eax, edi
        xor edx, edx
        div ebx
        mov edi, eax
        and ecx, ebx
        imul ecx, r14d
        mov eax, ecx
        xor edx, edx
        div ebx
        add eax, edi
        shl eax, 8
        movzx eax, ax
        or eax, r9d
        shl eax, 8
        and esi, ebx
        or esi, eax
        mov eax, esi
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN8checkbox5clickEj:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp esi, dword[rdi + 20]
        setne bl
        or bl, byte[rdi + 9]
        jne cmm_LBB11_2
        xor byte[rdi + 8], 1
        call _ZN8checkbox6redrawEv
cmm_LBB11_2:
        xor bl, 1
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZN8checkbox6redrawEv:
        push rbp
        mov rbp, rsp
        mov esi, dword[rdi + 12]
        mov edx, dword[rdi + 16]
        pop rbp
        jmp _ZN8checkbox4drawEjj
        align 2, 0x90
_ZN8checkbox4drawEjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r12d, edx
        mov r13d, esi
        mov rbx, rdi
        xor r15d, r15d
        cmp byte[_ZL2sc.3], 0
        mov r9d, 12500670
        cmove r9d, r15d
        mov r14d, dword[rdi + 20]
        test r14d, r14d
        jne cmm_LBB13_7
        mov eax, dword[_ZL9cmm_count]
        imul rax, rax, 20
        add rax, 20
        push 2
        pop r14
        lea rcx, [_ZL11cmm_buttons]
        mov edx, 16777215
cmm_LBB13_2:
        xor esi, esi
cmm_LBB13_3:
        lea rdi, [rsi + 20]
        cmp rax, rdi
        je cmm_LBB13_6
        mov r8d, dword[rsi + rcx + 16]
        and r8d, edx
        mov rsi, rdi
        cmp r8d, r14d
        jne cmm_LBB13_3
        inc r14d
        jmp cmm_LBB13_2
cmm_LBB13_6:
        mov dword[rbx + 20], r14d
cmm_LBB13_7:
        mov dword[rbp - 44], r9d
        mov dword[rbx + 12], r13d
        mov dword[rbx + 16], r12d
        dec r13d
        dec r12d
        mov rdi, qword[rbx]
        call _ZL10cmm_lengthPKc
        lea edx, [8*rax + 31]
        add r14d, 536870912
        push 16
        pop rcx
        mov edi, r13d
        mov esi, r12d
        mov r8d, r14d
        call _ZL18DefineHiddenButtoniiiij
        mov edi, dword[rbx + 12]
        mov esi, dword[rbx + 16]
        mov r8d, dword[rbx + 20]
        push 14
        pop r14
        mov edx, r14d
        mov ecx, r14d
        call _ZL12DefineButtoniiiijj
        mov edi, dword[rbx + 12]
        cmp byte[_ZL2sc.4], 0
        mov esi, dword[rbx + 16]
        mov eax, 65793
        cmovne r15d, eax
        mov edx, r14d
        mov ecx, r14d
        mov r8d, r15d
        call _ZL13DrawRectangleiiiij
        cmp byte[rbx + 9], 1
        jne cmm_LBB13_9
        mov edi, dword[rbx + 12]
        mov esi, dword[rbx + 16]
        inc edi
        inc esi
        push 12
        pop rcx
        mov edx, ecx
        mov r8d, 16777215
        call _ZL13DrawRectangleiiiij
        mov edi, dword[rbx + 12]
        mov esi, dword[rbx + 16]
        add edi, 2
        add esi, 2
        push 11
        pop rcx
        mov edx, ecx
        mov r8d, 13421772
        call _ZL7DrawBariiiij
        xor eax, eax
        cmp byte[_ZL2sc.2], 0
        mov edi, 2368548
        cmove edi, eax
        cmp byte[_ZL2sc.3], 0
        mov esi, 12500670
        cmove esi, eax
        mov edx, 128
        call _Z9MixColorsjjj
        mov ecx, eax
        jmp cmm_LBB13_25
cmm_LBB13_9:
        cmp byte[rbx + 8], 0
        je cmm_LBB13_10
        mov rax, qword[_ZZN8checkbox4drawEjjE13checkbox_flag]
        test rax, rax
        jne cmm_LBB13_13
        call cmm_checkbox_image
        mov qword[_ZZN8checkbox4drawEjjE13checkbox_flag], rax
        test rax, rax
        je cmm_LBB13_22
cmm_LBB13_13:
        mov edi, dword[rbx + 12]
        mov r8d, dword[rbx + 16]
        lea r10d, [rdi + 1]
        lea ecx, [r8 + 1]
        cmp r10d, -12
        setl dl
        cmp ecx, -12
        setl sil
        or sil, dl
        jne cmm_LBB13_24
        mov edx, dword[frame_w]
        sub edx, r10d
        setg sil
        mov r9d, dword[frame_h]
        sub r9d, ecx
        setg r11b
        and r11b, sil
        cmp r11b, 1
        jne cmm_LBB13_24
        push 13
        pop rsi
        cmp edx, esi
        cmovge edx, esi
        cmp r9d, esi
        cmovl esi, r9d
        not r8d
        mov r9d, ecx
        sar r9d, 31
        and r9d, r8d
        not edi
        mov r8d, r10d
        sar r8d, 31
        and r8d, edi
        movsxd rdi, r8d
        movsxd r8, r9d
        xor r9d, r9d
        test ecx, ecx
        cmovle ecx, r9d
        test r10d, r10d
        cmovg r9d, r10d
        lea r10, [rdi + 2*rdi]
        add r10, 2
        add rax, r10
cmm_LBB13_16:
        cmp r8, rsi
        jge cmm_LBB13_17
        imul r10, r8, 39
        add r10, rax
        mov r11, qword[frame]
        mov r14d, r9d
        mov r15, rdi
cmm_LBB13_19:
        cmp r15, rdx
        jge cmm_LBB13_20
        movzx r12d, word[r10 - 2]
        movzx r13d, byte[r10]
        shl r13d, 16
        or r13d, r12d
        mov r12d, dword[frame_w]
        imul r12d, ecx
        add r12d, r14d
        mov dword[r11 + 4*r12], r13d
        inc r15
        inc r14d
        add r10, 3
        jmp cmm_LBB13_19
cmm_LBB13_20:
        inc r8
        inc ecx
        jmp cmm_LBB13_16
cmm_LBB13_10:
        mov edi, dword[rbx + 12]
        mov esi, dword[rbx + 16]
        inc edi
        inc esi
        push 12
        pop rcx
        mov edx, ecx
        mov r8d, 14540253
        mov r9d, 16777215
        call _ZL15DrawRectangle3Diiiijj
        mov edi, dword[rbx + 12]
        mov esi, dword[rbx + 16]
        add edi, 2
        add esi, 2
        push 11
        pop rcx
        mov edx, ecx
        mov r8d, 16777215
cmm_LBB13_23:
        call _ZL7DrawBariiiij
        jmp cmm_LBB13_24
cmm_LBB13_17:
        mov byte[_ZL9cmm_dirty], 1
cmm_LBB13_24:
        mov ecx, dword[rbp - 44]
cmm_LBB13_25:
        mov r8, qword[rbx]
        mov edi, dword[rbx + 12]
        mov esi, dword[rbx + 16]
        test r8, r8
        je cmm_LBB13_27
        add edi, 22
        xor eax, eax
        cmp byte[_ZL2sc.2], 0
        mov edx, 2368548
        cmove edx, eax
        mov dword[rsp], edx
        push 1
        pop r9
        mov edx, 208
        call _ZL9cmm_writeiiijPKcij
        mov edi, dword[rbx + 12]
        mov esi, dword[rbx + 16]
cmm_LBB13_27:
        dec edi
        dec esi
        xor eax, eax
        cmp byte[_ZL2sc.0], 0
        mov r8d, 1907997
        cmove r8d, eax
        cmp byte[_ZL2sc.1], 0
        mov r9d, 4342338
        cmove r9d, eax
        push 16
        pop rcx
        mov edx, ecx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL15DrawRectangle3Diiiijj
cmm_LBB13_22:
        mov edi, dword[rbx + 12]
        mov esi, dword[rbx + 16]
        add edi, 2
        add esi, 2
        push 11
        pop rcx
        mov edx, ecx
        mov r8d, 5817148
        jmp cmm_LBB13_23
_ZL18DefineHiddenButtoniiiij:
        push rbp
        mov rbp, rsp
        or r8d, 1073741824
        pop rbp
        jmp _ZL12DefineButtoniiiijj
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB15_1
        push -1
        pop rax
cmm_LBB15_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB15_3
        jmp cmm_LBB15_4
cmm_LBB15_1:
        xor eax, eax
cmm_LBB15_4:
        pop rbp
        ret
_ZL12DefineButtoniiiijj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        test r8d, r8d
        js cmm_LBB16_1
        mov r15d, edx
        test edx, edx
        jle cmm_LBB16_19
        mov r14d, ecx
        mov r12d, esi
        mov r13d, edi
        mov eax, dword[_ZL9cmm_count]
        lea rdx, [_ZL11cmm_buttons+16]
        xor ecx, ecx
cmm_LBB16_8:
        cmp rax, rcx
        je cmm_LBB16_11
        cmp dword[rdx], ebx
        je cmm_LBB16_12
        inc rcx
        add rdx, 20
        jmp cmm_LBB16_8
cmm_LBB16_1:
        mov eax, dword[_ZL9cmm_count]
        imul rax, rax, 20
        xor ecx, ecx
        lea rdx, [_ZL11cmm_buttons]
        xor esi, esi
cmm_LBB16_2:
        cmp rax, rcx
        je cmm_LBB16_18
        mov edi, dword[rcx + rdx + 16]
        xor edi, ebx
        test edi, 16777215
        je cmm_LBB16_5
        lea rdi, [rdx + rcx]
        mov r8d, esi
        inc esi
        imul r8, r8, 20
        mov r9d, dword[rdi + 16]
        mov dword[r8 + rdx + 16], r9d
        mov r9, qword[rdi]
        mov rdi, qword[rdi + 8]
        mov qword[r8 + rdx + 8], rdi
        mov qword[r8 + rdx], r9
cmm_LBB16_5:
        add rcx, 20
        jmp cmm_LBB16_2
cmm_LBB16_18:
        mov dword[_ZL9cmm_count], esi
        jmp cmm_LBB16_19
cmm_LBB16_11:
        mov ecx, eax
cmm_LBB16_12:
        cmp ecx, 512
        je cmm_LBB16_19
        cmp ecx, eax
        jne cmm_LBB16_15
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB16_15:
        mov eax, ecx
        imul rax, rax, 20
        lea rcx, [_ZL11cmm_buttons]
        mov dword[rax + rcx], r13d
        mov dword[rax + rcx + 4], r12d
        mov dword[rax + rcx + 8], r15d
        mov dword[rax + rcx + 12], r14d
        mov dword[rax + rcx + 16], ebx
        cmp ebx, 1073741823
        ja cmm_LBB16_19
        mov edi, r13d
        mov esi, r12d
        mov edx, r15d
        mov ecx, r14d
        xor r8d, r8d
        call _ZL7DrawBariiiij
        cmp ebx, 536870911
        ja cmm_LBB16_19
        dec r15d
        dec r14d
        mov edi, r13d
        mov esi, r12d
        mov edx, r15d
        mov ecx, r14d
        mov r8d, 16777215
        mov r9d, 8421504
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL15DrawRectangle3Diiiijj
cmm_LBB16_19:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL13DrawRectangleiiiij:
        push rbp
        mov rbp, rsp
        mov r9d, r8d
        pop rbp
        jmp _ZL15DrawRectangle3Diiiijj
_ZL7DrawBariiiij:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB18_10
        push rbp
        mov rbp, rsp
        movsxd rax, edi
        mov edx, edx
        add rdx, rax
        movsxd rdi, esi
        mov ecx, ecx
        add rcx, rdi
        xor esi, esi
        test eax, eax
        cmovle eax, esi
        test edi, edi
        cmovg esi, edi
cmm_LBB18_2:
        cmp rcx, rsi
        jle cmm_LBB18_9
        movsxd rdi, dword[frame_h]
        cmp rsi, rdi
        jge cmm_LBB18_9
        mov rdi, qword[frame]
        mov r9, rax
cmm_LBB18_5:
        cmp rdx, r9
        jle cmm_LBB18_7
        mov r10d, dword[frame_w]
        movsxd r11, r10d
        cmp r9, r11
        jge cmm_LBB18_7
        imul r10d, esi
        add r10d, r9d
        mov dword[rdi + 4*r10], r8d
        inc r9
        jmp cmm_LBB18_5
cmm_LBB18_7:
        inc rsi
        jmp cmm_LBB18_2
cmm_LBB18_9:
        mov byte[_ZL9cmm_dirty], 1
        pop rbp
cmm_LBB18_10:
        ret
_ZL15DrawRectangle3Diiiijj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 48], r9d
        mov dword[rbp - 44], r8d
        mov r14d, ecx
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        lea edx, [r15 + 1]
        push 1
        pop rcx
        call _ZL7DrawBariiiij
        lea ebx, [r12 + 1]
        lea ecx, [r14 - 1]
        mov edi, r13d
        mov esi, ebx
        push 1
        pop rdx
        mov r8d, dword[rbp - 44]
        call _ZL7DrawBariiiij
        lea edi, [r15 + r13]
        mov esi, ebx
        push 1
        pop rdx
        mov ecx, r14d
        mov ebx, dword[rbp - 48]
        mov r8d, ebx
        call _ZL7DrawBariiiij
        add r14d, r12d
        mov edi, r13d
        mov esi, r14d
        mov edx, r15d
        push 1
        pop rcx
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7DrawBariiiij
_Z11draw_windowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 48
        call _ZL14GetScreenWidthv
        sub eax, dword[win_w]
        inc eax
        push 2
        pop r15
        cdq
        idiv r15d
        mov ebx, eax
        call _ZL15GetScreenHeightv
        mov r14d, eax
        mov r12d, dword[win_h]
        call cmm_workarea
        shr rax, 32
        add eax, r12d
        neg eax
        add eax, r14d
        inc eax
        cdq
        idiv r15d
        mov r14d, dword[frame_w]
        test r14d, r14d
        je cmm_LBB20_2
        mov r15d, dword[frame_h]
        jmp cmm_LBB20_11
cmm_LBB20_2:
        mov r12d, eax
        xor ecx, ecx
        cmp byte[_ZL12cmm_min_size], 0
        mov eax, 20972160
        cmove eax, ecx
        je cmm_LBB20_22
        mov r14d, dword[win_w]
        movzx ecx, ax
        cmp r14d, ecx
        jl cmm_LBB20_22
        mov r15d, dword[win_h]
        cmp r15d, 65535
        jg cmm_LBB20_22
        cmp r14d, 65535
        ja cmm_LBB20_22
        shr eax, 16
        cmp r15d, eax
        jl cmm_LBB20_22
        mov rdi, r15
        imul rdi, r14
        call _ZL18cmm_reserve_canvasl
        test eax, eax
        je cmm_LBB20_22
        mov rdx, r15
        shl rdx, 16
        or rdx, r14
        movzx eax, bx
        mov ecx, r12d
        shl ecx, 16
        or ecx, eax
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB20_22
        xor eax, eax
        cmp byte[_ZL12cmm_min_size], 0
        mov r8d, 20972160
        cmove r8, rax
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        xor ecx, ecx
        call cmm_call
        test rax, rax
        js cmm_LBB20_22
        mov dword[_ZL8cmm_left], ebx
        mov dword[_ZL7cmm_top], r12d
        mov dword[frame_w], r14d
        mov dword[frame_h], r15d
cmm_LBB20_11:
        lea rdx, [cmm_L_str_24]
        push 13
        pop rbx
        push 35
        pop rsi
        push 15
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, r14d
        mov ecx, r15d
        mov r8d, 2368548
        call _ZL7DrawBariiiij
        push 10
        pop rdi
        push 1
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[Form], eax
        push 40
        pop rsi
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB20_12
        mov rbx, rax
        movsx eax, bx
        mov dword[_ZL8cmm_left], eax
        sar ebx, 16
        call cmm_workarea
        shr rax, 32
        sub ebx, eax
        mov dword[_ZL7cmm_top], ebx
        jmp cmm_LBB20_14
cmm_LBB20_12:
        mov ebx, dword[_ZL7cmm_top]
cmm_LBB20_14:
        mov eax, dword[_ZL8cmm_left]
        mov dword[Form+4], eax
        mov dword[Form+8], ebx
        mov ecx, dword[frame_w]
        mov dword[Form+12], ecx
        mov eax, dword[frame_h]
        mov dword[Form+16], eax
        cmp dword[win_w], ecx
        jne cmm_LBB20_16
        cmp dword[win_h], eax
        je cmm_LBB20_17
cmm_LBB20_16:
        mov dword[win_w], ecx
        and word[scroll_h+46], 0
        mov dword[win_h], eax
        and word[scroll_v+46], 0
cmm_LBB20_17:
        push 2
        pop rdi
        push 39
        pop rcx
        mov esi, edi
        mov edx, 160
        mov r8d, 1907997
        call _ZL7DrawBariiiij
        lea r8, [cmm_L_str_24]
        push 18
        pop rdi
        push 13
        pop rbx
        mov esi, ebx
        mov edx, 144
        mov ecx, 12500670
        call _ZL9WriteTextiiijPKc
        mov ecx, dword[win_h]
        push 1
        pop r14
        mov edi, 162
        xor esi, esi
        mov edx, r14d
        mov r8d, 65793
        call _ZL7DrawBariiiij
        mov edx, -163
        add edx, dword[win_w]
        push 41
        pop rsi
        mov edi, 163
        mov ecx, r14d
        mov r8d, 65793
        call _ZL7DrawBariiiij
        lea r8, [cmm_L_str_25]
        push 10
        pop rdi
        push 53
        pop rdx
        mov esi, ebx
        xor ecx, ecx
        xor r9d, r9d
        call _Z13draw_tool_btniiiiPKcb
        cmp qword[main_image+72], 0
        je cmm_LBB20_19
        xor r9d, r9d
        cmp dword[active_tool], 11
        sete r9b
        lea r8, [cmm_L_str_26]
        push 11
        pop rdi
        push 87
        pop rdx
        push 5
        pop rcx
        mov esi, ebx
        call _Z13draw_tool_btniiiiPKcb
        xor r9d, r9d
        cmp dword[active_tool], 12
        sete r9b
        lea r8, [cmm_L_str_27]
        push 12
        pop rdi
        push 52
        pop rcx
        mov esi, ebx
        mov edx, 136
        call _Z13draw_tool_btniiiiPKcb
        xor r9d, r9d
        cmp dword[active_tool], 13
        sete r9b
        lea r8, [cmm_L_str_28]
        push 36
        pop rcx
        mov edi, ebx
        mov esi, ebx
        mov edx, 170
        call _Z13draw_tool_btniiiiPKcb
        xor r9d, r9d
        cmp dword[active_tool], 14
        sete r9b
        lea r8, [cmm_L_str_29]
        push 14
        pop rdi
        push 6
        pop rcx
        mov esi, ebx
        mov edx, 204
        call _Z13draw_tool_btniiiiPKcb
        xor r9d, r9d
        cmp dword[active_tool], 15
        sete r9b
        lea r8, [cmm_L_str_30]
        push 15
        pop rdi
        push 46
        pop rcx
        mov esi, ebx
        mov edx, 238
        call _Z13draw_tool_btniiiiPKcb
cmm_LBB20_19:
        cmp dword[frame_count], 2
        jl cmm_LBB20_21
        mov edi, dword[frame_index]
        call _ZL4itoai
        lea rbx, [rbp - 80]
        push 40
        pop r14
        mov rdi, rbx
        mov rsi, r14
        mov rdx, rax
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdx, [cmm_L_str_31]
        push 1
        pop r15
        mov rdi, rbx
        mov rsi, r14
        mov ecx, r15d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov edi, dword[frame_count]
        call _ZL4itoai
        mov rdi, rbx
        mov rsi, r14
        mov rdx, rax
        mov ecx, r15d
        call _ZL16cmm_string_write9CmmOutputmbm
        push 18
        pop rdi
        mov esi, 268
        mov edx, 144
        mov ecx, 12500670
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_32]
        push 26
        pop rdi
        push 13
        pop rsi
        push -1
        pop rbx
        mov edx, 287
        mov ecx, ebx
        xor r9d, r9d
        call _Z13draw_tool_btniiiiPKcb
        movzx r9d, byte[playing]
        lea rax, [cmm_L_str_33]
        lea r8, [cmm_L_str_34]
        test r9d, r9d
        cmovne r8, rax
        push 27
        pop rdi
        push 44
        pop rsi
        mov edx, 287
        mov ecx, ebx
        call _Z13draw_tool_btniiiiPKcb
        lea r8, [cmm_L_str_35]
        push 28
        pop rdi
        push 108
        pop rsi
        mov edx, 287
        mov ecx, ebx
        xor r9d, r9d
        call _Z13draw_tool_btniiiiPKcb
cmm_LBB20_21:
        call _Z17draw_active_panelv
        call _Z11draw_canvasv
        call _Z15draw_status_barv
        add rsp, 48
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB20_22:
        call _ZL11ExitProcessv
_Z14schedule_framev:
        push rbp
        mov rbp, rsp
        call cmm_ticks
        mov ecx, dword[main_image+68]
        test ecx, ecx
        push 10
        pop rdx
        cmovne edx, ecx
        add rdx, rax
        mov qword[frame_deadline], rdx
        pop rbp
        ret
_Z15index_animationv:
        push rbp
        mov rbp, rsp
        mov rax, qword[main_image+72]
        mov qword[last_frame], rax
        mov qword[first_frame], rax
        push 1
        pop rcx
        mov rdx, rax
cmm_LBB22_1:
        mov rdx, qword[rdx + 24]
        test rdx, rdx
        je cmm_LBB22_2
        mov qword[first_frame], rdx
        inc ecx
        jmp cmm_LBB22_1
cmm_LBB22_2:
        mov dword[frame_index], ecx
cmm_LBB22_3:
        mov rax, qword[rax + 16]
        test rax, rax
        je cmm_LBB22_5
        mov qword[last_frame], rax
        inc ecx
        jmp cmm_LBB22_3
cmm_LBB22_5:
        mov dword[frame_count], ecx
        pop rbp
        ret
_Z13advance_frameb:
        mov eax, dword[frame_index]
        test edi, edi
        je cmm_LBB23_2
        mov rsi, qword[main_image+16]
        inc eax
        test rsi, rsi
        cmove rsi, qword[first_frame]
        push 1
        pop rcx
        cmovne ecx, eax
        jmp cmm_LBB23_5
cmm_LBB23_2:
        mov rsi, qword[main_image+24]
        test rsi, rsi
        jne cmm_LBB23_3
        mov rsi, qword[last_frame]
        mov ecx, dword[frame_count]
        jmp cmm_LBB23_5
cmm_LBB23_3:
        dec eax
        mov ecx, eax
cmm_LBB23_5:
        mov qword[main_image+72], rsi
        mov dword[frame_index], ecx
        test rsi, rsi
        je _Z14schedule_framev
        push rbp
        mov rbp, rsp
        lea rdi, [main_image]
        push 80
        pop rcx
        rep movsb
        pop rbp
        jmp _Z14schedule_framev
_Z5boundii:
        push rbp
        mov rbp, rsp
        cmp edi, esi
        mov ecx, esi
        cmovl ecx, edi
        xor eax, eax
        or esi, edi
        cmovns eax, ecx
        pop rbp
        ret
_Z13draw_tool_btniiiiPKcb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov ebx, r9d
        mov r14d, edx
        mov r15d, esi
        mov dword[rbp - 52], edi
        test r8, r8
        mov qword[rbp - 64], r8
        mov dword[rbp - 48], ecx
        je cmm_LBB25_1
        mov r12d, ecx
        mov rdi, r8
        call _ZL10cmm_lengthPKc
        test r12d, r12d
        lea ecx, [8*rax + 15]
        lea r12d, [8*rax + 41]
        cmovs r12d, ecx
        jmp cmm_LBB25_3
cmm_LBB25_1:
        push 32
        pop r12
cmm_LBB25_3:
        test bl, bl
        mov eax, 1579032
        mov r8d, 4342338
        cmovne r8d, eax
        push 27
        pop rcx
        mov edi, r15d
        mov esi, r14d
        mov edx, r12d
        call _ZL7DrawBariiiij
        mov edi, r15d
        mov esi, r14d
        call _ZL8PutPixeliij
        mov dword[rbp - 44], ebx
        lea ebx, [r14 + 26]
        mov edi, r15d
        mov esi, ebx
        call _ZL8PutPixeliij
        lea r13d, [r15 + r12]
        dec r13d
        mov edi, r13d
        mov esi, r14d
        call _ZL8PutPixeliij
        mov edi, r13d
        mov esi, ebx
        call _ZL8PutPixeliij
        push 26
        pop rcx
        mov edi, r15d
        mov esi, r14d
        mov edx, r12d
        mov r8d, dword[rbp - 52]
        call _ZL18DefineHiddenButtoniiiij
        mov r8d, dword[rbp - 48]
        test r8d, r8d
        js cmm_LBB25_4
        lea rax, [icons18a]
        lea rcx, [icons18]
        mov ebx, dword[rbp - 44]
        test bl, bl
        cmovne rcx, rax
        mov rdi, qword[rcx + 72]
        lea esi, [r15 + 7]
        lea edx, [r14 + 4]
        imul eax, r8d, 18
        mov dword[rsp], eax
        push 18
        pop rcx
        mov r8d, ecx
        xor r9d, r9d
        call _ZL8img_drawmiiiiii
        push 33
        pop rax
        mov ecx, ebx
        jmp cmm_LBB25_6
cmm_LBB25_4:
        push 7
        pop rax
        mov ecx, dword[rbp - 44]
cmm_LBB25_6:
        mov r8, qword[rbp - 64]
        test r8, r8
        je cmm_LBB25_7
        add r15d, eax
        add r14d, 6
        test cl, cl
        mov eax, 1614540
        mov ecx, 12500670
        cmovne ecx, eax
        mov edi, r15d
        mov esi, r14d
        mov edx, 144
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijPKc
cmm_LBB25_7:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL8PutPixeliij:
        mov eax, dword[frame_w]
        cmp edi, eax
        jae cmm_LBB26_3
        cmp esi, dword[frame_h]
        jae cmm_LBB26_3
        push rbp
        mov rbp, rsp
        imul eax, esi
        shl rax, 2
        add rax, qword[frame]
        movsxd rcx, edi
        mov dword[rax + 4*rcx], 2368548
        mov byte[_ZL9cmm_dirty], 1
        pop rbp
cmm_LBB26_3:
        ret
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        and dword[rsp], 0
        xor r9d, r9d
        call _ZL9cmm_writeiiijPKcij
        add rsp, 16
        pop rbp
        ret
_Z10panel_textiPKc:
        push rbp
        mov rbp, rsp
        mov r8, rsi
        push 13
        pop rsi
        mov edx, 144
        mov ecx, 12500670
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_Z17draw_active_panelv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, dword[active_tool]
        cmp eax, 15
        je cmm_LBB29_9
        cmp eax, 12
        je cmm_LBB29_13
        cmp eax, 13
        je cmm_LBB29_14
        cmp eax, 14
        je cmm_LBB29_15
        cmp eax, 11
        jne cmm_LBB29_16
        lea rsi, [cmm_L_str_1]
        mov edi, 175
        call _Z10panel_textiPKc
        xor r9d, r9d
        cmp dword[saving_type], 22
        sete r9b
        lea r8, [cmm_L_str_2]
        push 22
        pop rdi
        push 7
        pop rbx
        push -1
        pop r14
        mov esi, 236
        mov edx, ebx
        mov ecx, r14d
        call _Z13draw_tool_btniiiiPKcb
        xor r9d, r9d
        cmp dword[saving_type], 23
        sete r9b
        lea r8, [cmm_L_str_3]
        push 23
        pop rdi
        mov esi, 288
        mov edx, ebx
        mov ecx, r14d
        call _Z13draw_tool_btniiiiPKcb
        xor r9d, r9d
        cmp dword[saving_type], 24
        sete r9b
        lea r8, [cmm_L_str_4]
        push 24
        pop rdi
        mov esi, 340
        mov edx, ebx
        mov ecx, r14d
        call _Z13draw_tool_btniiiiPKcb
        cmp dword[saving_type], 0
        je cmm_LBB29_17
        lea r8, [cmm_L_str_5]
        push 25
        pop rdi
        push 7
        pop rdx
        push 53
        pop rcx
        mov esi, 405
        jmp cmm_LBB29_7
cmm_LBB29_13:
        lea rsi, [cmm_L_str_13]
        mov edi, 175
        call _Z10panel_textiPKc
        xor r9d, r9d
        cmp dword[main_image+32], 2
        sete r9b
        lea r8, [cmm_L_str_14]
        push 42
        pop rdi
        push 7
        pop rbx
        push -1
        pop r14
        mov esi, 276
        mov edx, ebx
        mov ecx, r14d
        call _Z13draw_tool_btniiiiPKcb
        xor r9d, r9d
        cmp dword[main_image+32], 3
        sete r9b
        lea r8, [cmm_L_str_15]
        push 43
        pop rdi
        mov esi, 313
        mov edx, ebx
        mov ecx, r14d
        call _Z13draw_tool_btniiiiPKcb
        xor r9d, r9d
        cmp dword[main_image+32], 6
        sete r9b
        lea r8, [cmm_L_str_16]
        push 46
        pop rdi
        mov esi, 350
        mov edx, ebx
        mov ecx, r14d
        call _Z13draw_tool_btniiiiPKcb
        xor r9d, r9d
        cmp dword[main_image+32], 7
        sete r9b
        lea r8, [cmm_L_str_17]
        push 47
        pop rdi
        mov esi, 403
        mov edx, ebx
        mov ecx, r14d
        jmp cmm_LBB29_8
cmm_LBB29_15:
        lea rsi, [cmm_L_str_20]
        mov edi, 175
        call _Z10panel_textiPKc
        lea rsi, [cmm_L_str_9]
        mov edi, 318
        call _Z10panel_textiPKc
        lea rdi, [edit_w]
        call _ZL13edit_box_drawm
        lea rdi, [edit_h]
        call _ZL13edit_box_drawm
        lea rdi, [keep_ratio]
        push 13
        pop rdx
        mov esi, 408
        call _ZN8checkbox4drawEjj
        lea r8, [cmm_L_str_10]
        push 21
        pop rdi
        push 7
        pop rdx
        push -1
        pop rcx
        mov esi, 545
        jmp cmm_LBB29_7
cmm_LBB29_14:
        lea rsi, [cmm_L_str_18]
        mov edi, 175
        call _Z10panel_textiPKc
        push 17
        pop rdi
        push 7
        pop rbx
        push 34
        pop rcx
        mov esi, 215
        mov edx, ebx
        xor r8d, r8d
        xor r9d, r9d
        call _Z13draw_tool_btniiiiPKcb
        push 18
        pop rdi
        push 35
        pop rcx
        mov esi, 255
        mov edx, ebx
        xor r8d, r8d
        xor r9d, r9d
        call _Z13draw_tool_btniiiiPKcb
        lea rsi, [cmm_L_str_19]
        mov edi, 317
        call _Z10panel_textiPKc
        push 19
        pop rdi
        push 37
        pop rcx
        mov esi, 375
        mov edx, ebx
        xor r8d, r8d
        xor r9d, r9d
        call _Z13draw_tool_btniiiiPKcb
        push 20
        pop rdi
        push 36
        pop rcx
        mov esi, 415
        mov edx, ebx
        xor r8d, r8d
        jmp cmm_LBB29_7
cmm_LBB29_16:
        cmp qword[main_image+72], 0
        je cmm_LBB29_18
cmm_LBB29_17:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB29_9:
        lea rsi, [cmm_L_str_6]
        mov edi, 175
        call _Z10panel_textiPKc
        cmp dword[crop_w], 0
        je cmm_LBB29_11
        mov edi, dword[crop_x]
        call _ZL4itoai
        lea rbx, [info]
        mov esi, 128
        mov rdi, rbx
        mov rdx, rax
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdx, [cmm_L_str_7]
        push 1
        pop r14
        mov esi, 128
        mov rdi, rbx
        mov ecx, r14d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov edi, dword[crop_y]
        call _ZL4itoai
        mov esi, 128
        mov rdi, rbx
        mov rdx, rax
        mov ecx, r14d
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdx, [cmm_L_str_8]
        mov esi, 128
        mov rdi, rbx
        mov ecx, r14d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov edi, dword[crop_w]
        call _ZL4itoai
        mov esi, 128
        mov rdi, rbx
        mov rdx, rax
        mov ecx, r14d
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdx, [cmm_L_str_9]
        mov esi, 128
        mov rdi, rbx
        mov ecx, r14d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov edi, dword[crop_h]
        call _ZL4itoai
        mov esi, 128
        mov rdi, rbx
        mov rdx, rax
        mov ecx, r14d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov edi, 226
        mov rsi, rbx
        call _Z10panel_textiPKc
        lea r8, [cmm_L_str_10]
        push 21
        pop rdi
        push 7
        pop rdx
        push -1
        pop rcx
        mov esi, 545
        xor r9d, r9d
        call _Z13draw_tool_btniiiiPKcb
        jmp cmm_LBB29_12
cmm_LBB29_18:
        lea rsi, [cmm_L_str_21]
        mov edi, 175
        pop rbx
        pop r14
        pop rbp
        jmp _Z10panel_textiPKc
cmm_LBB29_11:
        lea rsi, [cmm_L_str_11]
        mov edi, 226
        call _Z10panel_textiPKc
cmm_LBB29_12:
        lea r8, [cmm_L_str_12]
        push 16
        pop rdi
        push 7
        pop rdx
        push -1
        pop rcx
        mov esi, 451
cmm_LBB29_7:
        xor r9d, r9d
cmm_LBB29_8:
        pop rbx
        pop r14
        pop rbp
        jmp _Z13draw_tool_btniiiiPKcb
_ZL16cmm_string_write9CmmOutputmbm:
        test rdx, rdx
        setne al
        test rsi, rsi
        setne r8b
        and r8b, al
        cmp r8b, 1
        jne cmm_LBB30_11
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        test cl, cl
        je cmm_LBB30_2
cmm_LBB30_6:
        cmp rsi, rbx
        je cmm_LBB30_10
        cmp byte[rdi + rbx], 0
        je cmm_LBB30_2
        inc rbx
        jmp cmm_LBB30_6
cmm_LBB30_2:
        sub rsi, rbx
        xor r14d, r14d
cmm_LBB30_3:
        cmp rsi, r14
        je cmm_LBB30_10
        cmp byte[rdx + r14], 0
        je cmm_LBB30_9
        inc r14
        jmp cmm_LBB30_3
cmm_LBB30_9:
        add rbx, rdi
        mov rdi, rbx
        mov rsi, rdx
        mov edx, r14d
        call _ZL6memmovmmj
        mov byte[r14 + rbx], 0
cmm_LBB30_10:
        pop rbx
        pop r14
        pop rbp
cmm_LBB30_11:
        ret
_ZL4itoai:
        push rbp
        mov rbp, rsp
        mov esi, edi
        neg esi
        cmovs esi, edi
        lea rcx, [_ZZL4itoaiE3buf+10]
        push 10
        pop r8
cmm_LBB31_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB31_1
        test edi, edi
        js cmm_LBB31_4
        inc rcx
        jmp cmm_LBB31_5
cmm_LBB31_4:
        mov byte[rcx], 45
cmm_LBB31_5:
        mov rax, rcx
        pop rbp
        ret
_ZL13edit_box_drawm:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZL11edit_canvasm
        mov rcx, qword[_ZL7cmm_box+8]
        mov rdi, rbx
        mov rsi, rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp rcx
_Z15draw_status_barv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 4160
        cmp dword[active_tool], 15
        setne al
        mov r8, qword[message]
        test r8, r8
        setne cl
        or cl, al
        je cmm_LBB33_1
        test r8, r8
        je cmm_LBB33_5
        mov esi, dword[win_h]
        add esi, -18
        mov edi, 166
        mov edx, 144
        mov ecx, 1614540
        jmp cmm_LBB33_4
cmm_LBB33_1:
        mov esi, dword[win_h]
        add esi, -18
        lea r8, [cmm_L_str_22]
        mov edi, 166
        mov edx, 144
        mov ecx, 12500670
cmm_LBB33_4:
        add rsp, 4160
        pop rbx
        pop r14
        pop rbp
        jmp _ZL9WriteTextiiijPKc
cmm_LBB33_5:
        cmp qword[main_image+72], 0
        je cmm_LBB33_14
        mov edi, dword[main_image+4]
        call _ZL4itoai
        lea rbx, [info]
        mov esi, 128
        mov rdi, rbx
        mov rdx, rax
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdx, [cmm_L_str_9]
        push 1
        pop r14
        mov esi, 128
        mov rdi, rbx
        mov ecx, r14d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov edi, dword[main_image+8]
        call _ZL4itoai
        mov esi, 128
        mov rdi, rbx
        mov rdx, rax
        mov ecx, r14d
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdx, [cmm_L_str_23]
        mov esi, 128
        mov rdi, rbx
        mov ecx, r14d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov eax, dword[main_image+32]
        cmp eax, 2
        lea rcx, [cmm_L_str_14]
        lea rdx, [cmm_L_str_15]
        cmove rdx, rcx
        cmp eax, 7
        lea rcx, [cmm_L_str_17]
        cmovne rcx, rdx
        cmp eax, 6
        lea rdx, [cmm_L_str_16]
        cmovne rdx, rcx
        mov esi, 128
        mov rdi, rbx
        mov ecx, r14d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov esi, dword[win_h]
        add esi, -18
        mov edi, 166
        mov edx, 144
        mov ecx, 12500670
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
        mov eax, dword[win_w]
        cmp eax, 335
        jl cmm_LBB33_14
        mov ecx, dword[win_h]
        mov dword[rbp - 72], 1
        add ecx, -18
        mov word[rbp - 68], cx
        mov dword[rbp - 66], 524614
        add eax, -334
        mov word[rbp - 62], ax
        mov qword[rbp - 60], 1
        mov qword[rbp - 52], 1614540
        lea rax, [current_path]
        mov qword[rbp - 40], rax
        lea rax, [rbp - 4176]
        mov qword[rbp - 32], rax
        mov rax, 17592186044416
        mov qword[rbp - 24], rax
        call _ZL12cmm_load_boxi
        mov rax, qword[_ZZL16PathShow_preparemE7prepare]
        test rax, rax
        jne cmm_LBB33_10
        mov rdx, qword[_ZL7cmm_box]
        lea rcx, [cmm_L_str_50]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB33_15
        mov qword[_ZZL16PathShow_preparemE7prepare], rax
cmm_LBB33_10:
        lea rdi, [rbp - 72]
        call rax
        call _ZL10cmm_canvasv
        mov rax, qword[_ZZL13PathShow_drawmE4draw]
        test rax, rax
        jne cmm_LBB33_13
        mov rdx, qword[_ZL7cmm_box]
        lea rcx, [cmm_L_str_51]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB33_15
        mov qword[_ZZL13PathShow_drawmE4draw], rax
cmm_LBB33_13:
        lea rdi, [rbp - 72]
        cmp dword[rdi], 1
        lea rcx, [_ZZL13PathShow_drawmE7unicode]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        cmove rsi, rcx
        call rax
cmm_LBB33_14:
        add rsp, 4160
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB33_15:
        call _ZL11ExitProcessv
_Z9draw_cropv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        cmp dword[active_tool], 15
        sete al
        mov edx, dword[crop_w]
        test edx, edx
        setne cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB34_10
        mov edi, dword[crop_x]
        sub edi, dword[scroll_x]
        mov eax, dword[canvas_w]
        cmp edi, eax
        jge cmm_LBB34_10
        mov r14d, dword[crop_y]
        sub r14d, dword[scroll_y]
        lea r13d, [rdi + rdx]
        mov esi, dword[crop_h]
        lea r11d, [r14 + rsi]
        mov ecx, dword[canvas_h]
        cmp r14d, ecx
        setge r8b
        test r13d, r13d
        setle r9b
        test r11d, r11d
        setle r10b
        or r10b, r9b
        or r10b, r8b
        jne cmm_LBB34_10
        mov dword[rbp - 52], r11d
        add edx, edi
        dec edx
        lea r8d, [rax - 1]
        xor r9d, r9d
        mov r10d, r8d
        or r10d, edi
        mov r10d, edi
        cmovs r10d, r9d
        mov qword[rbp - 48], r10
        dec ecx
        mov r10d, ecx
        or r10d, r14d
        mov ebx, r14d
        cmovs ebx, r9d
        cmp edx, r8d
        mov r12d, r8d
        cmovl r12d, edx
        add esi, r14d
        dec esi
        or r8d, edx
        cmovs r12d, r9d
        cmp esi, ecx
        mov r15d, ecx
        cmovl r15d, esi
        or ecx, esi
        cmovs r15d, r9d
        sub r15d, ebx
        inc r15d
        test edi, edi
        js cmm_LBB34_5
        add edi, 163
        lea esi, [rbx + 42]
        push 1
        pop rdx
        mov ecx, r15d
        mov r8d, 1614540
        call _ZL7DrawBariiiij
        mov eax, dword[canvas_w]
cmm_LBB34_5:
        sub r12d, dword[rbp - 48]
        cmp r13d, eax
        jg cmm_LBB34_7
        add r13d, 162
        add ebx, 42
        push 1
        pop rdx
        mov edi, r13d
        mov esi, ebx
        mov ecx, r15d
        mov r8d, 1614540
        call _ZL7DrawBariiiij
cmm_LBB34_7:
        inc r12d
        test r14d, r14d
        js cmm_LBB34_9
        mov rax, qword[rbp - 48]
        lea edi, [rax + 163]
        add r14d, 42
        push 1
        pop rcx
        mov esi, r14d
        mov edx, r12d
        mov r8d, 1614540
        call _ZL7DrawBariiiij
cmm_LBB34_9:
        mov esi, dword[rbp - 52]
        cmp esi, dword[canvas_h]
        jle cmm_LBB34_11
cmm_LBB34_10:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB34_11:
        mov rdi, qword[rbp - 48]
        add edi, 163
        add esi, 41
        push 1
        pop rcx
        mov edx, r12d
        mov r8d, 1614540
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7DrawBariiiij
_Z11draw_canvasv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ecx, dword[win_w]
        lea edx, [rcx - 164]
        mov dword[canvas_w], edx
        mov r8d, dword[win_h]
        lea edi, [r8 - 63]
        mov dword[canvas_h], edi
        mov eax, dword[main_image+8]
        cmp eax, edi
        jle cmm_LBB35_2
        add ecx, -180
        mov dword[canvas_w], ecx
        mov edx, ecx
cmm_LBB35_2:
        mov esi, dword[main_image+4]
        mov ecx, edi
        cmp esi, edx
        jle cmm_LBB35_4
        add r8d, -79
        mov dword[canvas_h], r8d
        mov ecx, r8d
cmm_LBB35_4:
        cmp eax, edi
        setle dil
        sub eax, ecx
        setg r8b
        and r8b, dil
        cmp r8b, 1
        jne cmm_LBB35_6
        add edx, -16
        mov dword[canvas_w], edx
cmm_LBB35_6:
        mov edi, dword[scroll_x]
        sub esi, edx
        cmp edi, esi
        mov r8d, esi
        cmovl r8d, edi
        xor r9d, r9d
        or esi, edi
        cmovs r8d, r9d
        mov dword[scroll_x], r8d
        mov esi, dword[scroll_y]
        cmp esi, eax
        mov edi, eax
        cmovl edi, esi
        or eax, esi
        cmovs edi, r9d
        mov dword[scroll_y], edi
        push 42
        pop rsi
        mov edi, 163
        mov r8d, 1907997
        call _ZL7DrawBariiiij
        mov rdi, qword[main_image+72]
        test rdi, rdi
        je cmm_LBB35_12
        mov ecx, dword[canvas_w]
        mov r8d, dword[canvas_h]
        mov r9d, dword[scroll_x]
        mov eax, dword[scroll_y]
        mov dword[rsp], eax
        push 42
        pop rdx
        mov esi, 163
        call _ZL8img_drawmiiiiii
        call _Z9draw_cropv
        mov ecx, dword[main_image+4]
        mov eax, dword[canvas_w]
        cmp ecx, eax
        jle cmm_LBB35_9
        mov dword[scroll_h+16], ecx
        lea rbx, [scroll_h]
        mov word[scroll_h], ax
        movzx eax, ax
        mov dword[scroll_h+20], eax
        mov eax, dword[canvas_h]
        add eax, 42
        mov word[scroll_h+6], ax
        mov eax, dword[scroll_x]
        mov dword[scroll_h+24], eax
        call _ZL13scroll_canvasv
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdi, rbx
        call qword[_ZL10cmm_scroll+8]
        jmp cmm_LBB35_10
cmm_LBB35_9:
        and word[scroll_h+46], 0
cmm_LBB35_10:
        mov ecx, dword[main_image+8]
        mov eax, dword[canvas_h]
        cmp ecx, eax
        jle cmm_LBB35_11
        mov dword[scroll_v+16], ecx
        mov word[scroll_v+4], ax
        movzx eax, ax
        mov dword[scroll_v+20], eax
        mov eax, 163
        add eax, dword[canvas_w]
        lea rbx, [scroll_v]
        mov word[scroll_v+2], ax
        mov eax, dword[scroll_y]
        mov dword[scroll_v+24], eax
        call _ZL13scroll_canvasv
        mov rax, qword[_ZL10cmm_scroll]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp rax
cmm_LBB35_11:
        and word[scroll_v+46], 0
cmm_LBB35_12:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL14GetScreenWidthv:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        movzx eax, ax
        dec eax
        pop rbp
        ret
_ZL15GetScreenHeightv:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        shr eax, 16
        dec eax
        pop rbp
        ret
_Z10open_imagePKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdi
        lea rdi, [main_image]
        mov rsi, r14
        call _ZN12libimg_image4loadIPKcEEbT_
        test al, al
        je cmm_LBB38_1
        call _Z15index_animationv
        mov byte[playing], 0
        lea rbx, [current_path]
        xor r15d, r15d
        mov esi, 4096
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdi, [openfile_path]
        mov esi, 4096
        mov rdx, r14
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        call _ZL15OpenDialog_initm
        push -1
        pop rax
cmm_LBB38_3:
        movzx ecx, byte[r15 + rbx]
        cmp ecx, 47
        je cmm_LBB38_9
        test ecx, ecx
        je cmm_LBB38_5
        jmp cmm_LBB38_10
cmm_LBB38_9:
        mov eax, r15d
cmm_LBB38_10:
        inc r15
        jmp cmm_LBB38_3
cmm_LBB38_5:
        cmp eax, 3071
        jae cmm_LBB38_7
        mov r14d, eax
        lea rdx, [r14 + 1]
        lea rbx, [opendir_path]
        lea rsi, [current_path]
        mov rdi, rbx
        call _ZL6memmovmmj
        mov byte[r14 + rbx + 1], 0
cmm_LBB38_7:
        and word[scroll_h+46], 0
        and word[scroll_v+46], 0
        and dword[scroll_y], 0
        and dword[scroll_x], 0
        and dword[active_tool], 0
        xor eax, eax
        jmp cmm_LBB38_8
cmm_LBB38_1:
        lea rax, [cmm_L_str_36]
cmm_LBB38_8:
        mov qword[message], rax
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
        align 2, 0x90
_ZN12libimg_image4loadIPKcEEbT_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        mov r15, rsi
        mov rbx, rdi
        push 34
        pop rdi
        lea rdx, [rbp - 64]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB39_1
        test byte[rbp - 64], 24
        setne al
        mov rdi, qword[rbp - 32]
        mov ecx, 4294967294
        cmp rdi, rcx
        seta cl
        or cl, al
        jne cmm_LBB39_1
        inc rdi
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB39_1
        mov r14, rax
        mov rcx, qword[rbp - 32]
        test rcx, rcx
        je cmm_LBB39_5
        push 31
        pop rdi
        mov rsi, r15
        mov rdx, r14
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB39_7
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
cmm_LBB39_1:
        xor r14d, r14d
        xor esi, esi
cmm_LBB39_9:
        mov rdi, r14
        call _ZL10img_decodemjj
        mov r15, rax
        test r14, r14
        je cmm_LBB39_11
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
cmm_LBB39_11:
        test r15, r15
        je cmm_LBB39_13
        mov rdi, qword[rbx + 72]
        call _ZL11img_destroym
        mov qword[rbx + 72], r15
        push 80
        pop rcx
        mov rdi, rbx
        mov rsi, r15
        rep movsb
cmm_LBB39_13:
        test r15, r15
        setne al
        add rsp, 40
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB39_5:
        xor eax, eax
        jmp cmm_LBB39_8
cmm_LBB39_7:
        mov rax, qword[rbp - 32]
cmm_LBB39_8:
        mov byte[r14 + rax], 0
        mov esi, dword[rbp - 32]
        jmp cmm_LBB39_9
_ZL15OpenDialog_initm:
        push rbp
        mov rbp, rsp
        xor edi, edi
        pop rbp
        jmp _ZL10cmm_dialogP10opendialogb
_ZL6memmovmmj:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, edx
        cmp rdi, rsi
        jbe cmm_LBB41_1
        mov rdx, rcx
cmm_LBB41_5:
        sub rdx, 1
        jb cmm_LBB41_7
        mov dil, byte[rsi + rcx - 1]
        mov byte[rax + rcx - 1], dil
        mov rcx, rdx
        jmp cmm_LBB41_5
cmm_LBB41_1:
        xor edx, edx
cmm_LBB41_2:
        cmp rcx, rdx
        je cmm_LBB41_7
        mov dil, byte[rsi + rdx]
        mov byte[rax + rdx], dil
        inc rdx
        jmp cmm_LBB41_2
cmm_LBB41_7:
        pop rbp
        ret
_Z10event_openv:
        push rbp
        mov rbp, rsp
        and dword[o_dialog], 0
        call _ZL16OpenDialog_startm
        cmp dword[o_dialog+72], 0
        je cmm_LBB42_1
        lea rdi, [openfile_path]
        pop rbp
        jmp _Z10open_imagePKc
cmm_LBB42_1:
        pop rbp
        ret
_ZL16OpenDialog_startm:
        push rbp
        mov rbp, rsp
        push 1
        pop rdi
        pop rbp
        jmp _ZL10cmm_dialogP10opendialogb
_Z12write_outputmj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        lea rdx, [openfile_path]
        xor r15d, r15d
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB44_7
        push 11
        pop r15
        push 7
        pop r12
cmm_LBB44_2:
        test ebx, ebx
        je cmm_LBB44_5
        mov eax, 16384
        cmp ebx, eax
        mov r13d, 16384
        cmovb r13d, ebx
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        mov rcx, r13
        xor r8d, r8d
        call cmm_call
        add r14, r13
        sub ebx, r13d
        test rax, rax
        je cmm_LBB44_2
        jmp cmm_LBB44_4
cmm_LBB44_5:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB44_6
cmm_LBB44_4:
        xor r15d, r15d
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB44_7:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB44_6:
        mov r15b, 1
        jmp cmm_LBB44_7
_Z10event_savev:
        cmp dword[saving_type], 0
        je cmm_LBB45_23
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        xor ecx, ecx
        lea r14, [current_path]
        xor eax, eax
        xor r15d, r15d
cmm_LBB45_2:
        movzx edx, byte[rcx + r14]
        cmp edx, 47
        je cmm_LBB45_10
        test edx, edx
        je cmm_LBB45_4
        jmp cmm_LBB45_11
cmm_LBB45_10:
        lea r15d, [rcx + 1]
cmm_LBB45_11:
        cmp dl, 46
        cmove eax, ecx
        inc rcx
        jmp cmm_LBB45_2
cmm_LBB45_4:
        cmp eax, r15d
        jg cmm_LBB45_6
        lea rdi, [current_path]
        call _ZL10cmm_lengthPKc
cmm_LBB45_6:
        mov ecx, eax
        sub ecx, r15d
        lea ebx, [r15 + 240]
        cmp ecx, 241
        cmovl ebx, eax
        movsxd rsi, r15d
        add rsi, r14
        sub ebx, r15d
        lea r14, [filename_area]
        mov rdi, r14
        mov edx, ebx
        call _ZL6memmovmmj
        movsxd rax, ebx
        mov byte[rax + r14], 0
        mov eax, dword[saving_type]
        cmp eax, 22
        jne cmm_LBB45_8
        lea rdi, [filename_area]
        lea rdx, [cmm_L_str_37]
        push 1
        pop rcx
        mov esi, 1024
        call _ZL16cmm_string_write9CmmOutputmbm
        mov eax, dword[saving_type]
cmm_LBB45_8:
        cmp eax, 24
        jne cmm_LBB45_9
        push 1
        pop rbx
        lea rdi, [filename_area]
        lea rdx, [cmm_L_str_38]
        mov esi, 1024
        mov ecx, ebx
        call _ZL16cmm_string_write9CmmOutputmbm
        mov eax, dword[saving_type]
        jmp cmm_LBB45_13
cmm_LBB45_9:
        push 5
        pop rbx
cmm_LBB45_13:
        cmp eax, 23
        jne cmm_LBB45_15
        lea rdi, [filename_area]
        lea rdx, [cmm_L_str_39]
        push 1
        pop rcx
        mov esi, 1024
        call _ZL16cmm_string_write9CmmOutputmbm
        push 11
        pop rbx
cmm_LBB45_15:
        mov dword[o_dialog], 1
        call _ZL16OpenDialog_startm
        cmp dword[o_dialog+72], 0
        je cmm_LBB45_22
        mov rdi, qword[main_image+72]
        lea rdx, [rbp - 28]
        mov esi, ebx
        call _ZL10img_encodemjjRj
        test rax, rax
        je cmm_LBB45_17
        mov rbx, rax
        mov esi, dword[rbp - 28]
        mov rdi, rax
        call _Z12write_outputmj
        mov ecx, dword[rbx - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rbx], rsi
        mov qword[rdx + 8*rcx], rbx
        test al, al
        je cmm_LBB45_20
        lea rdi, [current_path]
        lea rdx, [openfile_path]
        mov esi, 4096
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        jmp cmm_LBB45_22
cmm_LBB45_17:
        lea rax, [cmm_L_str_40]
        jmp cmm_LBB45_21
cmm_LBB45_20:
        lea rax, [cmm_L_str_41]
cmm_LBB45_21:
        mov qword[message], rax
cmm_LBB45_22:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
cmm_LBB45_23:
        ret
_ZL10img_encodemjjRj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        and dword[rdx], 0
        test rdi, rdi
        je cmm_LBB46_1
        cmp qword[rdi + 40], 0
        je cmm_LBB46_1
        mov r15d, dword[rdi + 4]
        test r15, r15
        je cmm_LBB46_1
        mov r13d, esi
        mov esi, dword[rdi + 8]
        cmp r15d, 65536
        setae al
        lea ecx, [rsi - 65536]
        cmp ecx, -65535
        setb cl
        or cl, al
        jne cmm_LBB46_1
        mov ebx, dword[rdi + 32]
        mov eax, ebx
        and eax, -2
        cmp eax, 2
        je cmm_LBB46_9
        cmp eax, 6
        jne cmm_LBB46_1
        mov r15, rdx
        xor r14d, r14d
        push 2
        pop rdx
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call _ZL17img_convert_layermmjmj
        test rax, rax
        je cmm_LBB46_43
        mov rbx, rax
        mov rdi, rax
        mov esi, r13d
        mov rdx, r15
        call _ZL10img_encodemjjRj
        mov r14, rax
        mov rdi, rbx
        call _ZL11img_destroym
        jmp cmm_LBB46_43
cmm_LBB46_9:
        cmp r13d, 1
        mov qword[rbp - 48], rdi
        je cmm_LBB46_24
        cmp r13d, 11
        je cmm_LBB46_35
        cmp r13d, 5
        jne cmm_LBB46_1
        mov qword[rbp - 80], rdx
        xor eax, eax
        cmp ebx, 3
        sete al
        add eax, 3
        mov qword[rbp - 64], rax
        imul r15d, eax
        lea r13d, [r15 + 1]
        imul r13, rsi
        lea rax, [r13 + 65534]
        xor r14d, r14d
        mov ecx, 65535
        xor edx, edx
        div rcx
        lea r12, [rax + 4*rax]
        lea rdi, [r12 + r13]
        add rdi, 63
        mov qword[rbp - 72], rdi
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB46_43
        lea rcx, [r12 + r13]
        add rcx, 6
        mov qword[rbp - 96], rcx
        cmp ebx, 3
        sete cl
        mov rdx, 727905341920923785
        mov qword[rax], rdx
        mov r12, qword[rbp - 48]
        mov edx, dword[r12 + 4]
        bswap edx
        mov dword[rax + 16], edx
        mov ebx, dword[r12 + 8]
        mov edx, ebx
        shr edx, 24
        mov byte[rax + 20], dl
        mov edx, ebx
        shr edx, 16
        mov byte[rax + 21], dl
        mov byte[rax + 22], bh
        mov byte[rax + 23], bl
        mov byte[rax + 24], 8
        shl cl, 2
        or cl, 2
        mov byte[rax + 25], cl
        mov byte[rax + 28], 0
        and word[rax + 26], 0
        mov qword[rbp - 104], rax
        lea rdi, [rax + 8]
        push 13
        pop rdx
        mov esi, 1229472850
        call _ZL9img_chunkPhjj
        mov rdi, rax
        mov word[rax + 8], 376
        mov qword[rbp - 88], rax
        add rdi, 10
        mov rsi, qword[r12 + 40]
        mov r8, qword[rbp - 64]
        lea eax, [r8 - 1]
        mov dword[rbp - 56], eax
        push 1
        pop rbx
        mov r10d, -65521
        mov r11d, 65521
        xor ecx, ecx
        xor edx, edx
cmm_LBB46_14:
        mov rax, qword[rbp - 48]
        cmp edx, dword[rax + 8]
        jae cmm_LBB46_42
        mov dword[rbp - 64], edx
        push -1
        pop rax
cmm_LBB46_16:
        cmp r15d, eax
        je cmm_LBB46_17
        test ecx, ecx
        jne cmm_LBB46_20
        mov ecx, 65535
        cmp r13, rcx
        cmovb rcx, r13
        cmp r13, 65536
        setb byte[rdi]
        mov byte[rdi + 1], cl
        mov byte[rdi + 2], ch
        mov edx, ecx
        not edx
        mov byte[rdi + 3], dl
        mov byte[rdi + 4], dh
        add rdi, 5
        sub r13, rcx
cmm_LBB46_20:
        mov r12, r8
        mov r9d, eax
        inc r9d
        jne cmm_LBB46_22
        xor eax, eax
        jmp cmm_LBB46_23
cmm_LBB46_22:
        xor edx, edx
        div r12d
        push 2
        pop rax
        sub eax, edx
        cmp edx, 3
        cmove eax, edx
        mov al, byte[rsi + rax]
        cmp edx, dword[rbp - 56]
        mov edx, 0
        cmove edx, r12d
        add rsi, rdx
cmm_LBB46_23:
        mov byte[rdi], al
        inc rdi
        dec ecx
        movzx eax, al
        add ebx, eax
        lea edx, [rbx + r10]
        cmp ebx, r11d
        cmovb edx, ebx
        add r14d, edx
        lea r12d, [r14 + r10]
        cmp r14d, r11d
        cmovb r12d, r14d
        mov eax, r9d
        mov ebx, edx
        mov r14d, r12d
        jmp cmm_LBB46_16
cmm_LBB46_17:
        mov edx, dword[rbp - 64]
        inc edx
        jmp cmm_LBB46_14
cmm_LBB46_35:
        mov r12, rdx
        imul r15, rsi
        lea rdi, [r15 + 2*r15]
        add rdi, 19
        call _ZL16cmm_try_allocatem
        xor r14d, r14d
        test rax, rax
        je cmm_LBB46_43
        mov word[rax], 13904
        lea rdi, [rax + 3]
        mov r15b, 10
        mov qword[rbp - 56], rax
        mov byte[rax + 2], r15b
        mov rbx, qword[rbp - 48]
        mov esi, dword[rbx + 4]
        call _ZL11img_decimalPhj
        mov byte[rax], 32
        lea rdi, [rax + 1]
        mov esi, dword[rbx + 8]
        call _ZL11img_decimalPhj
        mov rdx, rbx
        mov rbx, rax
        mov dword[rax], 892678666
        mov byte[rax + 4], r15b
        add rbx, 5
cmm_LBB46_37:
        cmp r14d, dword[rdx + 8]
        jae cmm_LBB46_46
        xor r13d, r13d
cmm_LBB46_39:
        cmp r13d, dword[rdx + 4]
        jae cmm_LBB46_40
        mov rdi, qword[rbp - 48]
        mov esi, r13d
        mov edx, r14d
        call _ZL9img_pixelPK12libimg_imagejj
        mov rdx, qword[rbp - 48]
        mov ecx, eax
        shr ecx, 16
        mov byte[rbx], cl
        mov byte[rbx + 1], ah
        mov byte[rbx + 2], al
        add rbx, 3
        inc r13d
        jmp cmm_LBB46_39
cmm_LBB46_40:
        inc r14d
        jmp cmm_LBB46_37
cmm_LBB46_24:
        mov rbx, rdx
        lea r12, [r15 + 2*r15]
        add r12, 3
        and r12d, 524284
        imul rsi, r12
        add rsi, 54
        mov rdi, rsi
        mov r15, rsi
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB46_1
        mov r14, rax
        mov dword[rbx], r15d
        xor eax, eax
        mov rdx, qword[rbp - 48]
cmm_LBB46_26:
        cmp rax, 54
        je cmm_LBB46_27
        mov byte[r14 + rax], 0
        inc rax
        jmp cmm_LBB46_26
cmm_LBB46_1:
        xor r14d, r14d
cmm_LBB46_43:
        mov rax, r14
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB46_46:
        mov r14, qword[rbp - 56]
        sub ebx, r14d
        mov dword[r12], ebx
        jmp cmm_LBB46_43
cmm_LBB46_27:
        mov word[r14], 19778
        mov eax, dword[rbx]
        mov dword[r14 + 2], eax
        mov byte[r14 + 10], 54
        mov byte[r14 + 14], 40
        mov eax, dword[rdx + 4]
        mov dword[r14 + 18], eax
        mov eax, dword[rdx + 8]
        mov dword[r14 + 22], eax
        mov byte[r14 + 26], 1
        mov byte[r14 + 28], 24
        mov eax, dword[rbx]
        add eax, -54
        mov dword[r14 + 34], eax
        lea rcx, [r14 + 54]
        xor eax, eax
        push -1
        pop rsi
        mov qword[rbp - 80], r12
        mov qword[rbp - 72], rcx
cmm_LBB46_28:
        mov r13d, dword[rdx + 8]
        cmp eax, r13d
        jae cmm_LBB46_43
        mov dword[rbp - 64], esi
        mov qword[rbp - 56], rax
        mov r15d, eax
        not r15d
        add r15d, r13d
        imul r15d, r12d
        add r15, rcx
        push 2
        pop rax
        mov r12d, eax
        xor ebx, ebx
cmm_LBB46_30:
        mov eax, dword[rdx + 4]
        cmp rbx, rax
        jae cmm_LBB46_31
        mov rdi, qword[rbp - 48]
        mov esi, ebx
        mov rdx, qword[rbp - 56]
        call _ZL9img_pixelPK12libimg_imagejj
        mov rdx, qword[rbp - 48]
        lea ecx, [r12 - 2]
        mov rsi, r15
        mov byte[r15 + rcx], al
        lea ecx, [r12 - 1]
        mov byte[rsi + rcx], ah
        shr eax, 16
        mov ecx, r12d
        mov byte[r15 + rcx], al
        inc rbx
        add r12d, 3
        jmp cmm_LBB46_30
cmm_LBB46_31:
        lea eax, [rax + 2*rax]
        mov esi, dword[rbp - 64]
        add r13d, esi
        mov r12, qword[rbp - 80]
        imul r13d, r12d
        mov rcx, qword[rbp - 72]
        add r13, rcx
cmm_LBB46_32:
        cmp rax, r12
        jae cmm_LBB46_33
        mov byte[r13 + rax], 0
        inc rax
        jmp cmm_LBB46_32
cmm_LBB46_33:
        mov rax, qword[rbp - 56]
        inc eax
        dec esi
        jmp cmm_LBB46_28
cmm_LBB46_42:
        shl r14d, 16
        or r14d, ebx
        mov eax, r14d
        shr eax, 24
        mov byte[rdi], al
        shr r14d, 16
        mov byte[rdi + 1], r14b
        mov byte[rdi + 2], bh
        mov byte[rdi + 3], bl
        mov rdi, qword[rbp - 88]
        mov esi, 1229209940
        mov rdx, qword[rbp - 96]
        call _ZL9img_chunkPhjj
        mov rdi, rax
        mov esi, 1229278788
        xor edx, edx
        call _ZL9img_chunkPhjj
        mov rax, qword[rbp - 80]
        mov rcx, qword[rbp - 72]
        mov dword[rax], ecx
        mov r14, qword[rbp - 104]
        jmp cmm_LBB46_43
_Z9dimensionPKc:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
cmm_LBB47_1:
        movzx edx, byte[rdi]
        test edx, edx
        je cmm_LBB47_2
        lea esi, [rdx - 58]
        xor eax, eax
        cmp sil, -10
        jb cmm_LBB47_5
        imul ecx, ecx, 10
        inc rdi
        lea esi, [rcx + rdx]
        add ecx, edx
        add ecx, -48
        cmp esi, 65584
        jl cmm_LBB47_1
        jmp cmm_LBB47_5
cmm_LBB47_2:
        mov eax, ecx
cmm_LBB47_5:
        pop rbp
        ret
_Z20set_text_scale_editsv:
        push rbp
        mov rbp, rsp
        mov edi, dword[main_image+4]
        call _ZL4itoai
        lea rdi, [edit_w]
        mov rsi, rax
        call _ZL17edit_box_set_textIPKcEvmT_
        mov edi, dword[main_image+8]
        call _ZL4itoai
        lea rdi, [edit_h]
        mov rsi, rax
        pop rbp
        jmp _ZL17edit_box_set_textIPKcEvmT_
_ZL17edit_box_set_textIPKcEvmT_:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        call _ZL11edit_canvasm
        mov rcx, qword[_ZL7cmm_box+16]
        mov rdi, r14
        mov rsi, rax
        mov rdx, rbx
        pop rbx
        pop r14
        pop rbp
        jmp rcx
_Z12adjust_ratiov:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp byte[keep_ratio+8], 1
        jne cmm_LBB50_6
        mov ebx, dword[edit_w+56]
        test bl, 2
        lea rax, [text_h]
        lea rdi, [text_w]
        cmove rdi, rax
        call _Z9dimensionPKc
        test eax, eax
        je cmm_LBB50_6
        test bl, 2
        mov ecx, dword[main_image+4]
        mov edx, dword[main_image+8]
        mov esi, ecx
        cmove esi, edx
        cmove edx, ecx
        lea rcx, [edit_w]
        lea rbx, [edit_h]
        cmove rbx, rcx
        imul edx, eax
        mov ecx, esi
        shr ecx, 1
        add ecx, edx
        mov eax, ecx
        xor edx, edx
        div esi
        cmp eax, 65535
        jbe cmm_LBB50_4
        lea rsi, [cmm_L_str_42]
        jmp cmm_LBB50_5
cmm_LBB50_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB50_4:
        cmp esi, ecx
        push 1
        pop rcx
        cmova eax, ecx
        mov edi, eax
        call _ZL4itoai
        mov rsi, rax
cmm_LBB50_5:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZL17edit_box_set_textIPKcEvmT_
_Z11event_scalev:
        mov edx, dword[active_tool]
        mov eax, edx
        xor eax, 15
        mov esi, dword[crop_w]
        or eax, esi
        je cmm_LBB51_41
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 248
        cmp edx, 15
        je cmm_LBB51_2
        lea rdi, [text_w]
        mov ebx, edx
        mov r14d, esi
        call _Z9dimensionPKc
        mov r15d, eax
        lea rdi, [text_h]
        call _Z9dimensionPKc
        mov esi, r14d
        mov edx, ebx
        jmp cmm_LBB51_4
cmm_LBB51_2:
        mov eax, dword[crop_h]
        mov r15d, esi
cmm_LBB51_4:
        test r15d, r15d
        setne dil
        test eax, eax
        setne cl
        test dil, cl
        je cmm_LBB51_5
        mov qword[rbp - 136], rax
        xor r14d, r14d
        mov ebx, edx
        cmp edx, 15
        mov ecx, dword[crop_x]
        mov qword[rbp - 232], rcx
        cmovne ecx, r14d
        mov qword[rbp - 120], rcx
        mov rdi, qword[main_image+72]
        mov ecx, dword[crop_y]
        mov qword[rbp - 224], rcx
        cmove r14d, ecx
        mov r13d, dword[main_image+4]
        mov dword[rbp - 68], esi
        cmove r13d, esi
        lea rax, [crop_h]
        lea rcx, [main_image+8]
        cmove rcx, rax
        mov r12d, dword[rcx]
        mov qword[rbp - 176], rdi
        call _ZL9img_firstm
        test rax, rax
        je cmm_LBB51_35
        mov rcx, rax
        mov edx, r13d
        add edx, -1
        setb al
        mov esi, r12d
        add esi, -1
        setb dil
        and dil, al
        mov byte[rbp - 41], dil
        shl rdx, 8
        mov qword[rbp - 248], rdx
        mov rdi, r15
        lea eax, [r15 - 1]
        mov qword[rbp - 208], rax
        shl rsi, 8
        mov qword[rbp - 184], rsi
        mov r8, qword[rbp - 136]
        lea eax, [r8 - 1]
        mov qword[rbp - 200], rax
        mov qword[rbp - 168], r13
        mov rdx, qword[rbp - 120]
        lea eax, [r13 + rdx]
        mov dword[rbp - 96], eax
        mov qword[rbp - 128], r12
        lea eax, [r12 + r14]
        mov dword[rbp - 92], eax
        mov eax, r8d
        mov qword[rbp - 192], rax
        mov eax, edi
        mov qword[rbp - 264], rax
        mov qword[rbp - 56], 0
        mov qword[rbp - 80], 0
        mov rax, rdx
        mov r15d, dword[rbp - 68]
        mov dword[rbp - 100], ebx
        mov qword[rbp - 256], rdi
        mov qword[rbp - 160], r14
cmm_LBB51_8:
        mov qword[rbp - 64], rcx
        test rcx, rcx
        je cmm_LBB51_34
        cmp byte[rbp - 41], 0
        je cmm_LBB51_10
        mov rcx, rax
        mov rdx, qword[rbp - 64]
        mov eax, dword[rdx + 4]
        sub eax, ecx
        jbe cmm_LBB51_13
        cmp dword[rbp - 168], eax
        ja cmm_LBB51_13
        mov eax, dword[rdx + 8]
        mov rcx, qword[rbp - 160]
        cmp eax, ecx
        jbe cmm_LBB51_13
        sub eax, ecx
        cmp dword[rbp - 128], eax
        ja cmm_LBB51_13
        mov rax, qword[rbp - 64]
        mov edx, dword[rax + 32]
        mov r12, rdi
        mov r13, r8
        mov esi, r8d
        call _ZL10img_createjjj
        mov qword[rbp - 144], rax
        test rax, rax
        je cmm_LBB51_13
        xor eax, eax
        mov r14d, ebx
        mov rdi, r12
        mov r8, r13
cmm_LBB51_19:
        cmp rax, qword[rbp - 192]
        je cmm_LBB51_31
        mov rcx, qword[rbp - 184]
        imul rcx, rax
        mov qword[rbp - 216], rcx
        mov rcx, qword[rbp - 128]
        mov qword[rbp - 152], rax
        imul ecx, eax
        mov dword[rbp - 104], ecx
        xor ecx, ecx
        xor r13d, r13d
        xor ebx, ebx
cmm_LBB51_21:
        cmp qword[rbp - 264], rbx
        je cmm_LBB51_22
        mov qword[rbp - 272], rbx
        cmp r14d, 15
        mov qword[rbp - 280], rcx
        je cmm_LBB51_24
        mov dword[rbp - 112], r13d
        xor r9d, r9d
        mov r10d, 0
        cmp edi, 1
        je cmm_LBB51_27
        mov rax, rcx
        xor edx, edx
        div qword[rbp - 208]
        mov r10, rax
cmm_LBB51_27:
        cmp r8d, 1
        je cmm_LBB51_29
        mov rax, qword[rbp - 216]
        xor edx, edx
        div qword[rbp - 200]
        mov r9, rax
cmm_LBB51_29:
        mov qword[rbp - 88], r10
        mov r12d, r10d
        shr r12d, 8
        mov qword[rbp - 240], r9
        mov r15d, r9d
        shr r15d, 8
        lea eax, [r12 + 1]
        cmp eax, dword[rbp - 96]
        mov r14d, r12d
        adc r14d, 0
        lea eax, [r15 + 1]
        cmp eax, dword[rbp - 92]
        mov r13d, r15d
        adc r13d, 0
        mov rbx, qword[rbp - 64]
        mov rdi, rbx
        mov esi, r12d
        mov edx, r15d
        call _ZL9img_pixelPK12libimg_imagejj
        mov dword[rbp - 108], eax
        mov rdi, rbx
        mov esi, r14d
        mov edx, r15d
        call _ZL9img_pixelPK12libimg_imagejj
        mov ecx, 255
        mov r15, qword[rbp - 88]
        and r15d, ecx
        mov edi, dword[rbp - 108]
        mov esi, eax
        mov edx, r15d
        call _ZL8img_lerpjjj
        mov dword[rbp - 88], eax
        mov rdi, rbx
        mov esi, r12d
        mov edx, r13d
        call _ZL9img_pixelPK12libimg_imagejj
        mov r12d, eax
        mov rdi, rbx
        mov esi, r14d
        mov edx, r13d
        call _ZL9img_pixelPK12libimg_imagejj
        mov edi, r12d
        mov esi, eax
        mov edx, r15d
        call _ZL8img_lerpjjj
        mov rdx, qword[rbp - 240]
        mov ecx, 255
        and edx, ecx
        mov edi, dword[rbp - 88]
        mov esi, eax
        call _ZL8img_lerpjjj
        mov r14d, dword[rbp - 100]
        mov r15d, dword[rbp - 68]
        mov r12, qword[rbp - 136]
        mov r13d, dword[rbp - 112]
        jmp cmm_LBB51_30
cmm_LBB51_24:
        mov eax, r13d
        xor edx, edx
        div edi
        mov rcx, qword[rbp - 232]
        lea esi, [rax + rcx]
        mov eax, dword[rbp - 104]
        xor edx, edx
        mov r12, r8
        div r8d
        mov rcx, qword[rbp - 224]
        lea edx, [rax + rcx]
        mov rdi, qword[rbp - 64]
        call _ZL9img_pixelPK12libimg_imagejj
cmm_LBB51_30:
        mov rdi, qword[rbp - 144]
        mov rbx, qword[rbp - 272]
        mov esi, ebx
        mov rdx, qword[rbp - 152]
        mov ecx, eax
        call _ZL9img_storeP12libimg_imagejjj
        inc rbx
        add r13d, r15d
        mov rcx, qword[rbp - 280]
        add rcx, qword[rbp - 248]
        mov rdi, qword[rbp - 256]
        mov r8, r12
        jmp cmm_LBB51_21
cmm_LBB51_22:
        mov rax, qword[rbp - 152]
        inc rax
        jmp cmm_LBB51_19
cmm_LBB51_31:
        mov ebx, r14d
        mov rax, qword[rbp - 56]
        test rax, rax
        mov rdx, qword[rbp - 144]
        je cmm_LBB51_33
        mov qword[rax + 16], rdx
        mov qword[rdx + 24], rax
cmm_LBB51_33:
        mov rcx, qword[rbp - 64]
        mov eax, dword[rcx + 64]
        mov dword[rdx + 64], eax
        mov eax, dword[rcx + 68]
        mov dword[rdx + 68], eax
        cmp qword[rbp - 176], rcx
        mov rax, qword[rbp - 80]
        cmove rax, rdx
        mov qword[rbp - 80], rax
        mov rcx, qword[rcx + 16]
        mov qword[rbp - 56], rdx
        mov rax, qword[rbp - 120]
        jmp cmm_LBB51_8
cmm_LBB51_5:
        lea rax, [cmm_L_str_43]
        mov qword[message], rax
        jmp cmm_LBB51_40
cmm_LBB51_13:
        mov rdi, qword[rbp - 56]
        jmp cmm_LBB51_11
cmm_LBB51_34:
        mov r14, qword[rbp - 80]
        test r14, r14
        je cmm_LBB51_35
        mov rdi, qword[main_image+72]
        call _ZL11img_destroym
        mov qword[main_image+72], r14
        call _Z15index_animationv
        mov rsi, qword[main_image+72]
        test rsi, rsi
        je cmm_LBB51_38
        lea rdi, [main_image]
        push 80
        pop rcx
        rep movsb
cmm_LBB51_38:
        and dword[scroll_y], 0
        and dword[scroll_x], 0
        cmp ebx, 15
        jne cmm_LBB51_40
        and dword[active_tool], 0
        jmp cmm_LBB51_40
cmm_LBB51_10:
        xor edi, edi
cmm_LBB51_11:
        call _ZL11img_destroym
cmm_LBB51_35:
        cmp ebx, 15
        lea rax, [cmm_L_str_45]
        lea rcx, [cmm_L_str_44]
        cmovne rcx, rax
        mov qword[message], rcx
cmm_LBB51_40:
        add rsp, 248
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB51_41:
        ret
_Z7commandi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        and qword[message], 0
        mov byte[crop_drag], 0
        cmp edi, 1
        je cmm_LBB52_74
        mov r12d, edi
        mov eax, dword[frame_count]
        cmp eax, 2
        setl cl
        cmp edi, 27
        setne dl
        or dl, cl
        jne cmm_LBB52_3
        xor byte[playing], 1
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z14schedule_framev
cmm_LBB52_3:
        mov byte[playing], 0
        cmp eax, 2
        jl cmm_LBB52_8
        cmp r12d, 10
        je cmm_LBB52_9
        cmp r12d, 28
        je cmm_LBB52_7
        cmp r12d, 26
        jne cmm_LBB52_10
cmm_LBB52_7:
        xor edi, edi
        cmp r12d, 28
        sete dil
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z13advance_frameb
cmm_LBB52_8:
        cmp r12d, 10
        jne cmm_LBB52_10
cmm_LBB52_9:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z10event_openv
cmm_LBB52_10:
        mov rdi, qword[main_image+72]
        test rdi, rdi
        je cmm_LBB52_13
        cmp r12d, 16
        jne cmm_LBB52_14
        and dword[active_tool], 0
cmm_LBB52_13:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB52_14:
        lea eax, [r12 - 11]
        cmp eax, 4
        ja cmm_LBB52_17
        and dword[crop_h], 0
        and dword[crop_w], 0
        mov dword[active_tool], r12d
        cmp r12d, 14
        jne cmm_LBB52_13
cmm_LBB52_16:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z20set_text_scale_editsv
cmm_LBB52_17:
        lea eax, [r12 - 17]
        cmp eax, 1
        ja cmm_LBB52_19
        xor esi, esi
        cmp r12d, 17
        sete sil
        inc esi
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL8img_flipmj
cmm_LBB52_19:
        lea eax, [r12 - 19]
        cmp eax, 1
        ja cmm_LBB52_26
        call _ZL9img_firstm
        test rax, rax
        je cmm_LBB52_66
        mov ecx, dword[rax + 32]
        cmp ecx, 7
        je cmm_LBB52_36
        cmp ecx, 3
        je cmm_LBB52_34
        cmp ecx, 6
        je cmm_LBB52_35
        cmp ecx, 2
        jne cmm_LBB52_66
        push 3
        jmp cmm_LBB52_37
cmm_LBB52_26:
        cmp r12d, 41
        jl cmm_LBB52_29
        add r12d, -40
        lea rdi, [main_image]
        mov esi, r12d
        call _ZN12libimg_image12convert_intoEj
        test al, al
        je cmm_LBB52_31
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z15index_animationv
cmm_LBB52_29:
        cmp r12d, 21
        jne cmm_LBB52_32
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z11event_scalev
cmm_LBB52_31:
        lea rax, [cmm_L_str_47]
        jmp cmm_LBB52_67
cmm_LBB52_32:
        lea eax, [r12 - 22]
        cmp eax, 2
        ja cmm_LBB52_46
        mov dword[saving_type], r12d
        jmp cmm_LBB52_13
cmm_LBB52_34:
        push 4
        jmp cmm_LBB52_37
cmm_LBB52_35:
        xor edi, edi
        mov dl, 1
        mov dword[rbp - 44], edx
        jmp cmm_LBB52_38
cmm_LBB52_36:
        push 1
cmm_LBB52_37:
        pop rdi
        mov dword[rbp - 44], 0
cmm_LBB52_38:
        mov rdx, rax
cmm_LBB52_39:
        test rdx, rdx
        je cmm_LBB52_44
        cmp dword[rdx + 32], ecx
        jne cmm_LBB52_66
        mov esi, dword[rdx + 4]
        cmp esi, dword[rax + 4]
        jne cmm_LBB52_66
        mov esi, dword[rdx + 8]
        cmp esi, dword[rax + 8]
        jne cmm_LBB52_66
        mov rdx, qword[rdx + 16]
        jmp cmm_LBB52_39
cmm_LBB52_44:
        cmp byte[rbp - 44], 0
        je cmm_LBB52_48
        mov edi, dword[rax + 8]
        add edi, 7
        shr edi, 3
        mov rbx, rax
        imul edi, dword[rax + 4]
        jmp cmm_LBB52_49
cmm_LBB52_46:
        cmp r12d, 25
        jne cmm_LBB52_71
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z10event_savev
cmm_LBB52_48:
        imul edi, dword[rax + 4]
        mov rbx, rax
        imul edi, dword[rax + 8]
cmm_LBB52_49:
        mov r15d, edi
        mov rdi, r15
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB52_66
        mov r14, rax
        mov rdx, rbx
        mov qword[rbp - 80], rax
        mov qword[rbp - 72], r15
cmm_LBB52_51:
        test rdx, rdx
        je cmm_LBB52_68
        cmp byte[rbp - 44], 0
        je cmm_LBB52_56
        xor eax, eax
cmm_LBB52_54:
        cmp r15, rax
        je cmm_LBB52_56
        mov byte[r14 + rax], 0
        inc rax
        jmp cmm_LBB52_54
cmm_LBB52_56:
        push 80
        pop rcx
        lea rdi, [rbp - 160]
        mov rsi, rdx
        rep movsb
        mov eax, dword[rdx + 8]
        mov dword[rbp - 156], eax
        mov ebx, dword[rdx + 4]
        mov dword[rbp - 152], ebx
        mov qword[rbp - 120], r14
        xor r13d, r13d
        mov dword[rbp - 48], ebx
        mov dword[rbp - 52], eax
        mov qword[rbp - 64], rdx
cmm_LBB52_57:
        cmp r13d, eax
        jae cmm_LBB52_65
        mov eax, r13d
        not eax
        mov dword[rbp - 56], eax
        xor r15d, r15d
cmm_LBB52_59:
        cmp r15d, ebx
        jae cmm_LBB52_64
        mov r14, r12
        cmp r12d, 19
        jne cmm_LBB52_62
        mov eax, r15d
        not eax
        add ebx, eax
        mov r12d, r13d
        jmp cmm_LBB52_63
cmm_LBB52_62:
        mov r12d, dword[rdx + 8]
        add r12d, dword[rbp - 56]
        mov ebx, r15d
cmm_LBB52_63:
        mov rdi, rdx
        mov esi, r15d
        mov edx, r13d
        call _ZL9img_pixelPK12libimg_imagejj
        lea rdi, [rbp - 160]
        mov esi, r12d
        mov edx, ebx
        mov ecx, eax
        call _ZL9img_storeP12libimg_imagejjj
        mov rdx, qword[rbp - 64]
        inc r15d
        mov ebx, dword[rdx + 4]
        mov r12, r14
        jmp cmm_LBB52_59
cmm_LBB52_64:
        inc r13d
        mov eax, dword[rdx + 8]
        jmp cmm_LBB52_57
cmm_LBB52_65:
        mov rdi, qword[rdx + 40]
        mov r14, qword[rbp - 80]
        mov rsi, r14
        mov r15, qword[rbp - 72]
        mov edx, r15d
        call _ZL6memmovmmj
        mov rdx, qword[rbp - 64]
        mov eax, dword[rbp - 52]
        mov dword[rdx + 4], eax
        mov eax, dword[rbp - 48]
        mov dword[rdx + 8], eax
        mov rdx, qword[rdx + 16]
        jmp cmm_LBB52_51
cmm_LBB52_66:
        lea rax, [cmm_L_str_46]
cmm_LBB52_67:
        mov qword[message], rax
        jmp cmm_LBB52_13
cmm_LBB52_68:
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
        mov rsi, qword[main_image+72]
        test rsi, rsi
        je cmm_LBB52_70
        lea rdi, [main_image]
        push 80
        pop rcx
        rep movsb
cmm_LBB52_70:
        and dword[scroll_y], 0
        and dword[scroll_x], 0
        cmp dword[active_tool], 14
        jne cmm_LBB52_13
        jmp cmm_LBB52_16
cmm_LBB52_71:
        cmp dword[active_tool], 14
        jne cmm_LBB52_13
        lea rdi, [keep_ratio]
        mov esi, r12d
        call _ZN8checkbox5clickEj
        test al, al
        je cmm_LBB52_13
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z12adjust_ratiov
cmm_LBB52_74:
        call _ZL11ExitProcessv
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
_ZL8img_flipmj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, esi
        call _ZL9img_firstm
        test rax, rax
        je cmm_LBB54_20
        mov esi, ebx
        mov rbx, rax
        mov edi, 204
        mov rcx, rax
cmm_LBB54_2:
        test rcx, rcx
        je cmm_LBB54_3
        mov edx, dword[rcx + 32]
        cmp edx, 7
        ja cmm_LBB54_20
        bt edi, edx
        jae cmm_LBB54_20
        mov rcx, qword[rcx + 16]
        jmp cmm_LBB54_2
cmm_LBB54_3:
        mov dword[rbp - 44], esi
cmm_LBB54_4:
        test rbx, rbx
        je cmm_LBB54_20
        xor ecx, ecx
cmm_LBB54_6:
        cmp ecx, dword[rbx + 8]
        jae cmm_LBB54_19
        mov edx, ecx
        not edx
        mov dword[rbp - 48], edx
        xor r12d, r12d
        push -1
        pop rdx
cmm_LBB54_8:
        mov r13d, dword[rbx + 4]
        cmp r12d, r13d
        jae cmm_LBB54_9
        add r13d, edx
        cmp esi, 2
        cmovb r13d, r12d
        mov r15d, ecx
        test sil, 1
        je cmm_LBB54_15
        mov r15d, dword[rbx + 8]
        add r15d, dword[rbp - 48]
        cmp r15d, ecx
        jb cmm_LBB54_18
cmm_LBB54_15:
        cmp r15d, ecx
        jne cmm_LBB54_17
        cmp r13d, r12d
        jbe cmm_LBB54_18
cmm_LBB54_17:
        mov rdi, rbx
        mov esi, r12d
        mov r14d, ecx
        mov dword[rbp - 56], edx
        mov edx, ecx
        call _ZL9img_pixelPK12libimg_imagejj
        mov dword[rbp - 52], eax
        mov rdi, rbx
        mov esi, r13d
        mov edx, r15d
        call _ZL9img_pixelPK12libimg_imagejj
        mov rdi, rbx
        mov esi, r12d
        mov edx, r14d
        mov ecx, eax
        call _ZL9img_storeP12libimg_imagejjj
        mov rdi, rbx
        mov esi, r13d
        mov edx, r15d
        mov ecx, dword[rbp - 52]
        call _ZL9img_storeP12libimg_imagejjj
        mov edx, dword[rbp - 56]
        mov ecx, r14d
        mov esi, dword[rbp - 44]
cmm_LBB54_18:
        inc r12d
        dec edx
        jmp cmm_LBB54_8
cmm_LBB54_9:
        inc ecx
        jmp cmm_LBB54_6
cmm_LBB54_19:
        mov rbx, qword[rbx + 16]
        jmp cmm_LBB54_4
cmm_LBB54_20:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z8keyboardv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        call cmm_box_event
        mov rbx, rax
        mov qword[_ZL7cmm_key], rax
        mov r12, rax
        shr r12, 32
        mov edi, 255
        mov r15d, r12d
        and r15d, edi
        and edi, ebx
        mov esi, r15d
        call _ZL17cmm_key_characterhh
        mov rcx, rbx
        shr rcx, 56
        movzx eax, al
        shl eax, 8
        cmp r15d, 28
        mov edx, 3328
        cmovne edx, eax
        test cl, 1
        cmove edx, eax
        cmp r15d, 53
        mov eax, 12032
        cmovne eax, edx
        test cl, 1
        cmove eax, edx
        shr rbx, 40
        mov ecx, ebx
        shr ecx, 8
        and ebx, 3076
        mov edx, ecx
        or edx, 4
        cmp ebx, 4
        cmovne edx, ecx
        mov r14d, r15d
        shl r14d, 16
        or r14d, eax
        mov dword[_ZL11key_editbox], r14d
        mov ecx, r15d
        xor ecx, 1
        mov eax, dword[active_tool]
        mov esi, eax
        xor esi, 15
        or ecx, esi
        jne cmm_LBB55_2
        push 16
        jmp cmm_LBB55_5
cmm_LBB55_2:
        cmp r15d, 1
        je cmm_LBB55_97
        mov ecx, r15d
        xor ecx, 28
        or esi, ecx
        jne cmm_LBB55_7
cmm_LBB55_4:
        push 21
cmm_LBB55_5:
        pop rdi
cmm_LBB55_6:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z7commandi
cmm_LBB55_7:
        cmp dword[frame_count], 2
        movzx esi, r12b
        jl cmm_LBB55_13
        cmp r15d, 57
        jne cmm_LBB55_10
        push 27
        jmp cmm_LBB55_5
cmm_LBB55_10:
        cmp r12b, 81
        je cmm_LBB55_12
        cmp esi, 73
        jne cmm_LBB55_13
cmm_LBB55_12:
        xor eax, eax
        cmp r15d, 73
        setne al
        lea edi, [2*rax + 26]
        jmp cmm_LBB55_6
cmm_LBB55_13:
        test dl, 12
        je cmm_LBB55_18
        cmp r12b, 37
        je cmm_LBB55_20
        cmp esi, 31
        je cmm_LBB55_19
        cmp esi, 24
        jne cmm_LBB55_21
        push 10
        jmp cmm_LBB55_5
cmm_LBB55_18:
        cmp eax, 14
        je cmm_LBB55_28
        jmp cmm_LBB55_31
cmm_LBB55_19:
        push 11
        jmp cmm_LBB55_5
cmm_LBB55_20:
        push 15
        jmp cmm_LBB55_5
cmm_LBB55_21:
        cmp eax, 14
        je cmm_LBB55_28
        cmp eax, 13
        jne cmm_LBB55_31
        cmp r12b, 19
        je cmm_LBB55_58
        cmp esi, 47
        je cmm_LBB55_56
        cmp esi, 38
        je cmm_LBB55_57
        cmp esi, 35
        jne cmm_LBB55_72
        push 17
        jmp cmm_LBB55_5
cmm_LBB55_28:
        mov eax, dword[edit_w+56]
        mov ecx, dword[edit_h+56]
        mov edx, ecx
        or edx, eax
        test dl, 2
        je cmm_LBB55_33
        cmp r15d, 15
        jne cmm_LBB55_38
        xor eax, 2
        mov dword[edit_w+56], eax
        xor ecx, 2
        mov dword[edit_h+56], ecx
        jmp cmm_LBB55_72
cmm_LBB55_31:
        xor eax, 11
        or ecx, eax
        jne cmm_LBB55_33
        push 25
        jmp cmm_LBB55_5
cmm_LBB55_33:
        cmp r12b, 80
        je cmm_LBB55_43
        cmp esi, 75
        je cmm_LBB55_41
        cmp esi, 77
        je cmm_LBB55_42
        cmp esi, 72
        jne cmm_LBB55_72
        add dword[scroll_y], -25
        jmp cmm_LBB55_72
cmm_LBB55_38:
        cmp r15d, 28
        je cmm_LBB55_4
        test al, 2
        lea rax, [edit_h]
        lea rbx, [edit_w]
        cmove rbx, rax
        mov r12d, r14d
        shr r12d, 8
        mov r13d, r12d
        and r13d, 255
        je cmm_LBB55_44
        xor edi, edi
        call _ZL17cmm_key_characterhh
        cmp al, r12b
        mov eax, 0
        cmove r13d, eax
        jmp cmm_LBB55_45
cmm_LBB55_41:
        add dword[scroll_x], -25
        jmp cmm_LBB55_72
cmm_LBB55_42:
        add dword[scroll_x], 25
        jmp cmm_LBB55_72
cmm_LBB55_43:
        add dword[scroll_y], 25
        jmp cmm_LBB55_72
cmm_LBB55_44:
        xor r13d, r13d
cmm_LBB55_45:
        mov rdi, rbx
        call _ZL11edit_canvasm
        mov rcx, qword[_ZL7cmm_key]
        mov rsi, rcx
        shr rsi, 40
        mov edi, dword[rbx + 56]
        mov r12d, edi
        and r12d, 65536
        shr ecx, 8
        and ecx, 2097151
        cmove ecx, r13d
        cmp r14d, dword[_ZL11key_editbox]
        cmovne ecx, r13d
        test r12d, r12d
        cmove ecx, r13d
        mov r14, rax
        mov eax, esi
        and eax, 12
        cmp eax, 4
        jne cmm_LBB55_70
        mov rdx, qword[rbx + 40]
        test rdx, rdx
        setne al
        mov r8d, edi
        and r8d, 2050
        cmp r8d, 2
        sete r8b
        and r8b, al
        cmp r8b, 1
        jne cmm_LBB55_70
        lea eax, [r15 - 45]
        cmp eax, 1
        ja cmm_LBB55_59
        test dil, 4
        je cmm_LBB55_71
        mov eax, dword[rbx + 64]
        movzx ecx, word[rbx + 76]
        cmp eax, ecx
        je cmm_LBB55_71
        mov esi, dword[rbx + 60]
        cmp esi, ecx
        jb cmm_LBB55_71
        cmp eax, esi
        ja cmm_LBB55_71
        cmp esi, dword[rbx + 32]
        ja cmm_LBB55_71
        mov esi, eax
        sub esi, ecx
        mov edi, ecx
        cmovb edi, eax
        add rdx, rdi
        sub ecx, eax
        cmovb ecx, esi
        shr r12d, 16
        xor r12, 1
        push 13
        pop rdi
        mov esi, 131
        mov r8, r12
        call cmm_call
        cmp r15d, 45
        jne cmm_LBB55_71
        test rax, rax
        jne cmm_LBB55_71
        mov rdi, rbx
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        call qword[_ZL7cmm_box+24]
        jmp cmm_LBB55_71
cmm_LBB55_56:
        push 18
        jmp cmm_LBB55_5
cmm_LBB55_57:
        push 19
        jmp cmm_LBB55_5
cmm_LBB55_58:
        push 20
        jmp cmm_LBB55_5
cmm_LBB55_59:
        cmp r15d, 47
        jne cmm_LBB55_70
        lea rdi, [rbp - 72]
        call cmm_clip_count
        test rax, rax
        jle cmm_LBB55_71
        mov r15, rax
        sub r15d, 1
        jb cmm_LBB55_71
        mov rcx, qword[rbp - 72]
        lea r8, [rbp - 64]
        mov edi, r15d
        xor esi, esi
        xor edx, edx
        call cmm_clip_read
        mov r13, rax
        add rax, -8388609
        cmp rax, -8388608
        jb cmm_LBB55_71
        cmp r13, 196605
        ja cmm_LBB55_71
        mov eax, dword[rbp - 64]
        and eax, -5
        jne cmm_LBB55_71
        lea rdi, [r13 + 13]
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 48], rax
        test rax, rax
        je cmm_LBB55_71
        mov rsi, qword[rbp - 48]
        add rsi, 12
        mov rcx, qword[rbp - 72]
        lea r8, [rbp - 64]
        mov edi, r15d
        mov qword[rbp - 56], rsi
        mov rdx, r13
        call cmm_clip_read
        cmp rax, r13
        jne cmm_LBB55_93
        lea eax, [r13 + 12]
        mov rcx, qword[rbp - 48]
        mov dword[rcx], eax
        mov ecx, dword[rbp - 64]
        test ecx, ecx
        je cmm_LBB55_73
        cmp ecx, 4
        jne cmm_LBB55_74
        push 1
        pop rax
        jmp cmm_LBB55_75
cmm_LBB55_70:
        movzx r8d, sil
        mov rdi, rbx
        mov rsi, r14
        mov edx, ecx
        mov ecx, r15d
        call qword[_ZL7cmm_box+32]
cmm_LBB55_71:
        call _Z12adjust_ratiov
cmm_LBB55_72:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB55_73:
        xor eax, eax
        jmp cmm_LBB55_75
cmm_LBB55_74:
        xor eax, eax
        cmp ecx, 1
        sete al
        xor eax, 3
cmm_LBB55_75:
        mov rcx, qword[rbp - 48]
        mov dword[rcx + 4], eax
        mov r15d, dword[rbp - 60]
        mov dword[rcx + 8], r15d
        mov byte[rcx + r13 + 12], 0
        mov eax, dword[rcx]
        mov r13d, eax
        add r13d, -12
        je cmm_LBB55_77
        add eax, -13
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + rax], 0
        cmove r13d, eax
        jmp cmm_LBB55_78
cmm_LBB55_77:
        xor r13d, r13d
cmm_LBB55_78:
        test r12d, r12d
        je cmm_LBB55_86
        test r15d, r15d
        je cmm_LBB55_90
        test r13d, r13d
        je cmm_LBB55_93
        cmp r13d, dword[rbx + 32]
        ja cmm_LBB55_93
        mov r12d, r13d
        imul rdi, r12, 6
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB55_93
        mov r15, rax
        xor eax, eax
cmm_LBB55_84:
        cmp r12, rax
        je cmm_LBB55_94
        mov rcx, qword[rbp - 56]
        mov cl, byte[rcx + rax]
        mov byte[r15 + rax], cl
        inc rax
        jmp cmm_LBB55_84
cmm_LBB55_86:
        mov ecx, r13d
        cmp r15d, 1
        je cmm_LBB55_91
        test r13d, r13d
        je cmm_LBB55_91
        mov rdi, rcx
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB55_93
        mov r12, rax
        mov rdi, qword[rbp - 56]
        mov rsi, rax
        mov edx, r13d
        mov ecx, r15d
        call cmm_clip_convert
        mov rcx, rax
        mov eax, dword[r12 - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rax]
        mov qword[r12], rsi
        mov qword[rdx + 8*rax], r12
        jmp cmm_LBB55_91
cmm_LBB55_90:
        mov ecx, r13d
cmm_LBB55_91:
        test rcx, rcx
        jle cmm_LBB55_93
        mov rdi, rbx
        mov rsi, r14
        mov rdx, qword[rbp - 56]
        call qword[_ZL7cmm_box+24]
cmm_LBB55_93:
        mov rsi, qword[rbp - 48]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
        jmp cmm_LBB55_71
cmm_LBB55_94:
        lea eax, [r13 + 2*r13]
        mov rsi, r15
        add rsi, rax
        mov rax, qword[rbp - 48]
        mov ecx, dword[rax + 8]
        mov rdi, r15
        mov edx, r13d
        call cmm_clip_expand
        test rax, rax
        jle cmm_LBB55_96
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        mov ecx, eax
        call qword[_ZL7cmm_box+24]
cmm_LBB55_96:
        mov eax, dword[r15 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r15], rdx
        mov qword[rcx + 8*rax], r15
        jmp cmm_LBB55_93
cmm_LBB55_97:
        call _ZL11ExitProcessv
_Z12crop_pointerv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov esi, dword[_ZL5mouse]
        lea edx, [rsi - 163]
        mov eax, dword[_ZL5mouse+4]
        lea ecx, [rax - 42]
        cmp dword[_ZL5mouse+28], 0
        je cmm_LBB56_11
        mov byte[crop_drag], 0
        cmp esi, 163
        jl cmm_LBB56_2
        mov edi, dword[canvas_w]
        cmp edx, edi
        setl r8b
        cmp eax, 42
        setge al
        mov esi, dword[canvas_h]
        cmp ecx, esi
        setl r9b
        and r9b, r8b
        and r9b, al
        cmp r9b, 1
        jne cmm_LBB56_2
        mov r11d, dword[scroll_x]
        lea eax, [r11 + rdx]
        mov r10d, dword[main_image+4]
        cmp eax, r10d
        jge cmm_LBB56_2
        mov r9d, dword[scroll_y]
        lea ebx, [r9 + rcx]
        mov r8d, dword[main_image+8]
        cmp ebx, r8d
        jge cmm_LBB56_2
        cmp dword[_ZL5mouse+16], 0
        je cmm_LBB56_8
        mov byte[crop_drag], 1
        mov dword[crop_start_x], eax
        mov dword[crop_start_y], ebx
        jmp cmm_LBB56_10
cmm_LBB56_11:
        cmp byte[crop_drag], 1
        jne cmm_LBB56_2
        test byte[_ZL5mouse+8], 1
        jne cmm_LBB56_13
        mov byte[crop_drag], 0
        jmp cmm_LBB56_15
cmm_LBB56_2:
        xor eax, eax
        jmp cmm_LBB56_16
cmm_LBB56_13:
        mov r11d, dword[scroll_x]
        mov edi, dword[canvas_w]
        mov r10d, dword[main_image+4]
        mov r9d, dword[scroll_y]
        mov esi, dword[canvas_h]
        mov r8d, dword[main_image+8]
        jmp cmm_LBB56_14
cmm_LBB56_8:
        xor eax, eax
        cmp dword[_ZL5mouse+20], 0
        je cmm_LBB56_16
        cmp dword[crop_w], 0
        je cmm_LBB56_16
cmm_LBB56_10:
        mov byte[playing], 0
        and qword[message], 0
cmm_LBB56_14:
        dec edi
        cmp edx, edi
        mov r14d, edi
        cmovl r14d, edx
        xor ebx, ebx
        or edi, edx
        cmovs r14d, ebx
        add r14d, r11d
        dec r10d
        cmp r14d, r10d
        mov eax, r10d
        cmovl eax, r14d
        or r10d, r14d
        cmovs eax, ebx
        dec esi
        cmp ecx, esi
        mov edx, esi
        cmovl edx, ecx
        or esi, ecx
        cmovs edx, ebx
        add edx, r9d
        dec r8d
        cmp edx, r8d
        mov ecx, r8d
        cmovl ecx, edx
        or r8d, edx
        cmovs ecx, ebx
        mov edx, dword[crop_start_x]
        cmp eax, edx
        mov esi, edx
        cmovl esi, eax
        mov edi, dword[crop_start_y]
        cmp ecx, edi
        mov r8d, edi
        cmovl r8d, ecx
        mov dword[crop_x], esi
        mov dword[crop_y], r8d
        add eax, edx
        add esi, esi
        sub eax, esi
        inc eax
        mov dword[crop_w], eax
        add ecx, edi
        add r8d, r8d
        sub ecx, r8d
        inc ecx
        mov dword[crop_h], ecx
        call _Z11draw_windowv
cmm_LBB56_15:
        mov al, 1
cmm_LBB56_16:
        pop rbx
        pop r14
        pop rbp
        ret
_Z7pointerv:
        push rbp
        mov rbp, rsp
        call _ZL13cmm_mouse_getv
        mov eax, dword[active_tool]
        cmp eax, 15
        jne cmm_LBB57_3
        call _Z12crop_pointerv
        test al, al
        jne cmm_LBB57_12
        mov eax, dword[active_tool]
cmm_LBB57_3:
        cmp eax, 14
        jne cmm_LBB57_5
        lea rdi, [edit_w]
        call _ZL14edit_box_mousem
        lea rdi, [edit_h]
        call _ZL14edit_box_mousem
cmm_LBB57_5:
        mov eax, dword[_ZL5mouse+80]
        mov ecx, dword[_ZL5mouse+52]
        mov edx, eax
        or edx, ecx
        je cmm_LBB57_7
        imul ecx, ecx, 25
        add dword[scroll_x], ecx
        imul eax, eax, 25
        add dword[scroll_y], eax
        call _Z11draw_canvasv
cmm_LBB57_7:
        mov eax, dword[main_image+4]
        cmp eax, dword[canvas_w]
        jle cmm_LBB57_9
        call _ZL13scroll_canvasv
        mov edx, dword[_ZL5mouse]
        mov ecx, dword[_ZL5mouse+4]
        mov r8d, dword[_ZL5mouse+8]
        lea rdi, [scroll_h]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        call qword[_ZL10cmm_scroll+24]
        mov eax, dword[scroll_h+24]
        mov dword[scroll_x], eax
cmm_LBB57_9:
        mov eax, dword[main_image+8]
        cmp eax, dword[canvas_h]
        jle cmm_LBB57_11
        call _ZL13scroll_canvasv
        mov edx, dword[_ZL5mouse]
        mov ecx, dword[_ZL5mouse+4]
        mov r8d, dword[_ZL5mouse+8]
        lea rdi, [scroll_v]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        call qword[_ZL10cmm_scroll+16]
        mov eax, dword[scroll_v+24]
        mov dword[scroll_y], eax
cmm_LBB57_11:
        mov eax, dword[scroll_v+40]
        or eax, dword[scroll_h+40]
        je cmm_LBB57_12
        and dword[scroll_v+40], 0
        and dword[scroll_h+40], 0
        pop rbp
        jmp _Z11draw_canvasv
cmm_LBB57_12:
        pop rbp
        ret
_ZL13cmm_mouse_getv:
        cmp byte[_ZL17cmm_pending_mouse], 1
        jne cmm_LBB58_2
        mov byte[_ZL17cmm_pending_mouse], 0
        ret
cmm_LBB58_2:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        and dword[_ZL5mouse+80], 0
        push 3
        pop rdi
        call cmm_read_input
        mov rbx, rax
        movsx r15d, bx
        mov r12d, ebx
        sar r12d, 16
        mov rcx, rax
        shr rcx, 40
        shr rbx, 32
        mov r13d, ebx
        or r13d, ecx
        and dword[_ZL5mouse+52], 0
        and r13d, 7
        mov eax, dword[_ZL5mouse]
        xor eax, r15d
        mov esi, dword[_ZL5mouse+4]
        xor esi, r12d
        xor edx, edx
        or esi, eax
        setne dl
        mov dword[_ZL5mouse+36], edx
        mov esi, dword[_ZL5mouse+56]
        test esi, esi
        setne dil
        test r13d, r13d
        sete al
        and al, dil
        mov edi, r13d
        cmovne edi, esi
        mov r8d, edi
        and r8d, 1
        mov r9d, edi
        shr r9d, 1
        and r9d, 1
        mov r10d, edi
        shr r10d, 2
        and r10d, 1
        xor r11d, r11d
        test cl, 7
        setne r11b
        mov dword[_ZL5mouse+28], r11d
        movzx ecx, al
        mov dword[_ZL5mouse+32], ecx
        mov dword[_ZL5mouse+12], edi
        mov dword[_ZL5mouse+16], r8d
        mov dword[_ZL5mouse+20], r9d
        mov dword[_ZL5mouse+24], r10d
        je cmm_LBB58_4
        and dword[_ZL5mouse+40], 0
        mov dl, 1
        jmp cmm_LBB58_7
cmm_LBB58_4:
        test esi, esi
        setne sil
        test sil, dl
        je cmm_LBB58_5
        mov dword[_ZL5mouse+40], 1
        xor edx, edx
        jmp cmm_LBB58_7
cmm_LBB58_5:
        cmp dword[_ZL5mouse+40], 0
        sete dl
cmm_LBB58_7:
        and al, dl
        movzx eax, al
        mov dword[_ZL5mouse+44], eax
        and dword[_ZL5mouse+48], 0
        cmp al, 1
        jne cmm_LBB58_14
        mov dword[rbp - 44], r15d
        call cmm_ticks
        mov r15, rax
        xor r14d, r14d
        push 13
        pop rdi
        push 49
        pop rsi
        push 2
        pop rdx
        push -1
        pop rcx
        xor r8d, r8d
        call cmm_call
        mov ecx, dword[_ZL5mouse+12]
        cmp dword[_ZL5mouse+60], ecx
        jne cmm_LBB58_13
        mov edx, dword[rbp - 44]
        cmp edx, dword[_ZL5mouse+64]
        jne cmm_LBB58_13
        cmp r12d, dword[_ZL5mouse+68]
        sete dl
        test rax, rax
        setg sil
        and sil, dl
        cmp sil, 1
        jne cmm_LBB58_13
        mov rdx, r15
        sub rdx, qword[_ZL5mouse+72]
        cmp rdx, rax
        ja cmm_LBB58_13
        mov rax, 4294967296
        mov qword[_ZL5mouse+44], rax
cmm_LBB58_13:
        mov qword[_ZL5mouse+72], r15
        mov r15d, dword[rbp - 44]
        mov dword[_ZL5mouse+64], r15d
        mov dword[_ZL5mouse+68], r12d
        cmp dword[_ZL5mouse+48], 0
        cmove r14d, ecx
        mov dword[_ZL5mouse+60], r14d
        mov ecx, dword[_ZL5mouse+32]
cmm_LBB58_14:
        test ecx, ecx
        je cmm_LBB58_16
        and dword[_ZL5mouse+40], 0
cmm_LBB58_16:
        mov dword[_ZL5mouse+56], r13d
        mov dword[_ZL5mouse], r15d
        mov dword[_ZL5mouse+4], r12d
        mov dword[_ZL5mouse+8], ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL14edit_box_mousem:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZL11edit_canvasm
        mov r9, qword[_ZL7cmm_box+40]
        mov edx, dword[_ZL5mouse]
        mov ecx, dword[_ZL5mouse+4]
        mov r8d, dword[_ZL5mouse+8]
        mov rdi, rbx
        mov rsi, rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp r9
cmm_entry:
        test rdi, rdi
        je cmm_LBB60_5
        xor eax, eax
        lea rcx, [_ZL5param]
cmm_LBB60_2:
        cmp eax, 4095
        je cmm_LBB60_3
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB60_4
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB60_2
cmm_LBB60_3:
        mov eax, 4095
cmm_LBB60_4:
        mov byte[rax + rcx], 0
cmm_LBB60_5:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        call _ZL12cmm_load_boxi
        call _ZL13cmm_load_proci
        call _ZL15OpenDialog_initm
        lea rbx, [icons18]
        lea r14, [cmm_L_str_48]
        mov rdi, rbx
        mov rsi, r14
        call _ZN12libimg_image4loadIPKcEEbT_
        push -1
        pop r15
        mov rdi, rbx
        mov esi, r15d
        mov edx, 4342338
        mov ecx, -3486762
        mov r8d, 3815994
        call _ZN12libimg_image15replace_2colorsEjjjj
        lea rbx, [icons18a]
        mov rdi, rbx
        mov rsi, r14
        call _ZN12libimg_image4loadIPKcEEbT_
        mov rdi, rbx
        mov esi, r15d
        mov edx, 1579032
        mov ecx, -3486762
        xor r8d, r8d
        call _ZN12libimg_image15replace_2colorsEjjjj
        call _ZL14GetScreenWidthv
        inc eax
        mov bx, 6
        xor edx, edx
        div bx
        movzx eax, ax
        lea eax, [rax + 4*rax]
        mov ecx, 800
        cmp eax, ecx
        cmovb ecx, eax
        mov dword[win_w], ecx
        call _ZL15GetScreenHeightv
        inc eax
        xor edx, edx
        div bx
        movzx eax, ax
        lea eax, [rax + 4*rax]
        mov ecx, 600
        cmp eax, ecx
        cmovb ecx, eax
        mov dword[win_h], ecx
        mov al, 1
        mov byte[_ZL2sc.2], al
        mov byte[_ZL2sc.3], al
        mov byte[_ZL2sc.1], al
        mov byte[_ZL2sc.0], al
        mov byte[_ZL2sc.4], al
        cmp byte[_ZL5param], 0
        je cmm_LBB60_7
        lea rdi, [_ZL5param]
        call _Z10open_imagePKc
cmm_LBB60_7:
        cmp dword[win_w], 639
        jg cmm_LBB60_9
        mov dword[win_w], 640
cmm_LBB60_9:
        cmp dword[win_h], 319
        jg cmm_LBB60_11
        mov dword[win_h], 320
cmm_LBB60_11:
        cmp dword[frame_w], 0
        jne cmm_LBB60_13
        mov byte[_ZL12cmm_min_size], 1
cmm_LBB60_13:
        cmp byte[playing], 1
        push -1
        pop r14
        jne cmm_LBB60_15
        call cmm_ticks
        mov r14, qword[frame_deadline]
        sub r14, rax
        mov eax, 0
        cmovb r14, rax
cmm_LBB60_15:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB60_16
        mov eax, dword[frame_w]
        cmp byte[_ZL9cmm_dirty], 1
        push -4
        pop r10
        jne cmm_LBB60_32
        test eax, eax
        je cmm_LBB60_31
        xor eax, eax
        push 9
        pop rcx
        push -2
        pop rdx
cmm_LBB60_26:
        cmp eax, 3
        je cmm_LBB60_31
        mov rsi, qword[frame]
        mov edi, r10d
cmm_LBB60_28:
        lea r8d, [rcx + rdi]
        cmp r8d, -4
        je cmm_LBB60_29
        mov r8d, dword[frame_h]
        add r8d, edx
        imul r8d, dword[frame_w]
        lea r9d, [rdi + r8]
        add r8d, edi
        inc r8d
        mov dword[rsi + 4*r8], 7898768
        mov dword[rsi + 4*r9], 12634319
        add edi, -3
        jmp cmm_LBB60_28
cmm_LBB60_29:
        inc eax
        add edx, -3
        add ecx, -3
        jmp cmm_LBB60_26
cmm_LBB60_16:
        mov byte[_ZZL16WaitEventTimeoutlE7started], 1
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB60_17:
        call _Z11draw_windowv
        jmp cmm_LBB60_18
cmm_LBB60_31:
        mov rdi, qword[frame]
        call cmm_present_buffer
        mov byte[_ZL9cmm_dirty], 0
        mov eax, dword[frame_w]
cmm_LBB60_32:
        mov ecx, 33557023
        mov qword[rbp - 48], rcx
        test eax, eax
        je cmm_LBB60_36
        call cmm_ticks
        mov rcx, qword[_ZL12cmm_retry_at]
        sub rcx, rax
        jbe cmm_LBB60_34
        cmp r14, rcx
        mov rax, rcx
        cmovl rax, r14
        test r14, r14
        cmovs rax, rcx
        mov r14, rax
        jmp cmm_LBB60_36
cmm_LBB60_34:
        mov eax, 33561119
        mov qword[rbp - 48], rax
cmm_LBB60_36:
        mov byte[_ZL17cmm_pending_mouse], 0
        mov r12d, dword[_ZL5mouse+56]
        mov rax, r14
cmm_LBB60_37:
        add rax, -1
        mov qword[rbp - 56], rax
        mov rcx, r14
        push 1
        pop rax
        cmovb rcx, rax
        test r12d, r12d
        cmove rcx, r14
        mov qword[rbp - 64], rcx
cmm_LBB60_38:
        push 15
        pop rdi
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rbp - 64]
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test r12d, r12d
        je cmm_LBB60_47
        test rax, rax
        jne cmm_LBB60_47
        mov rbx, r14
        mov r15d, dword[_ZL5mouse]
        mov r13d, dword[_ZL5mouse+4]
        mov r14d, dword[_ZL5mouse+56]
        mov byte[_ZL17cmm_pending_mouse], 0
        call _ZL13cmm_mouse_getv
        cmp r15d, dword[_ZL5mouse]
        jne cmm_LBB60_44
        cmp r13d, dword[_ZL5mouse+4]
        jne cmm_LBB60_44
        mov eax, dword[_ZL5mouse+8]
        mov ecx, eax
        and ecx, 7
        cmp r14d, ecx
        jne cmm_LBB60_44
        and eax, 1792
        jne cmm_LBB60_44
        mov r14, rbx
        test rbx, rbx
        js cmm_LBB60_38
        cmp r14, 2
        mov rax, qword[rbp - 56]
        mov r14, rax
        jb cmm_LBB60_18
        jmp cmm_LBB60_37
cmm_LBB60_44:
        mov byte[_ZL17cmm_pending_mouse], 1
        push 2
        pop rax
cmm_LBB60_51:
        mov r13, rax
        or r13, 2
        test eax, 67108868
        cmove r13, rax
        mov eax, r13d
        and eax, 514
        cmp eax, 512
        jne cmm_LBB60_53
        call _ZL13cmm_mouse_getv
        push 13
        pop rdi
        push 102
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[_ZL5mouse+52], eax
cmm_LBB60_74:
        mov byte[_ZL17cmm_pending_mouse], 1
        call _Z7pointerv
cmm_LBB60_18:
        cmp byte[playing], 1
        jne cmm_LBB60_13
        call cmm_ticks
        cmp rax, qword[frame_deadline]
        jb cmm_LBB60_13
        push 1
        pop rdi
        call _Z13advance_frameb
        call _Z11draw_windowv
        jmp cmm_LBB60_13
cmm_LBB60_53:
        bt r13d, 12
        jae cmm_LBB60_61
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        and qword[_ZL12cmm_retry_at], 0
        test rax, rax
        jle cmm_LBB60_61
        mov r12, rax
        mov ebx, r12d
        shr ebx, 16
        mov eax, dword[frame_w]
        movsxd rcx, dword[frame_h]
        imul rcx, rax
        movzx eax, r12w
        mov r15, rbx
        imul r15, rax
        mov qword[rbp - 48], rcx
        cmp r15, rcx
        jle cmm_LBB60_57
        mov rdi, r15
        call _ZL18cmm_reserve_canvasl
        push 25
        pop r14
        test eax, eax
        je cmm_LBB60_60
cmm_LBB60_57:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r12
        call cmm_call
        cmp rax, r12
        jne cmm_LBB60_58
        movzx eax, r12w
        mov dword[frame_w], eax
        mov dword[frame_h], ebx
        cmp r15, qword[rbp - 48]
        jge cmm_LBB60_71
        mov rdi, r15
        call _ZL18cmm_reserve_canvasl
cmm_LBB60_71:
        and dword[_ZL9cmm_count], 0
        jmp cmm_LBB60_17
cmm_LBB60_47:
        test rax, rax
        js cmm_LBB60_79
        push 1
        pop rdi
        test al, 16
        jne cmm_LBB60_76
        bt eax, 25
        jae cmm_LBB60_51
        and dword[_ZL5mouse+8], 0
        and dword[_ZL5mouse+40], 0
        and qword[_ZL5mouse+56], 0
        jmp cmm_LBB60_51
cmm_LBB60_58:
        push 5
        pop r14
        cmp r15, qword[rbp - 48]
        jle cmm_LBB60_60
        mov rdi, qword[rbp - 48]
        call _ZL18cmm_reserve_canvasl
cmm_LBB60_60:
        call cmm_ticks
        add rax, r14
        mov qword[_ZL12cmm_retry_at], rax
cmm_LBB60_61:
        bt r13d, 11
        jb cmm_LBB60_17
        test r13b, 2
        jne cmm_LBB60_63
        test r13b, 8
        jne cmm_LBB60_73
        test r13b, 1
        je cmm_LBB60_18
        call _Z8keyboardv
        jmp cmm_LBB60_17
cmm_LBB60_63:
        call _ZL13cmm_mouse_getv
        test byte[_ZL5mouse+9], 1
        lea rdi, [_ZL11cmm_buttons]
        je cmm_LBB60_74
        mov ecx, dword[_ZL9cmm_count]
        mov eax, dword[_ZL5mouse]
        mov edx, dword[_ZL5mouse+4]
        imul rcx, rcx, 20
cmm_LBB60_65:
        test rcx, rcx
        je cmm_LBB60_74
        mov esi, eax
        sub esi, dword[rcx + rdi - 20]
        cmp esi, dword[rcx + rdi - 12]
        jae cmm_LBB60_68
        mov esi, edx
        sub esi, dword[rcx + rdi - 16]
        cmp esi, dword[rcx + rdi - 8]
        jb cmm_LBB60_75
cmm_LBB60_68:
        add rcx, -20
        jmp cmm_LBB60_65
cmm_LBB60_73:
        call _ZL13cmm_mouse_getv
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[_ZL5mouse+80], eax
        jmp cmm_LBB60_74
cmm_LBB60_75:
        movzx edi, word[rcx + rdi - 4]
cmm_LBB60_76:
        call _Z7commandi
        jmp cmm_LBB60_17
cmm_LBB60_79:
        call _ZL11ExitProcessv
_ZL12cmm_load_boxi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_box], 0
        jne cmm_LBB61_10
        lea rdx, [cmm_L_str_56]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB61_12
        mov rbx, rax
        lea rcx, [cmm_L_str_57]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB61_11
        mov qword[_ZL7cmm_box+8], rax
        lea rcx, [cmm_L_str_58]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB61_11
        mov qword[_ZL7cmm_box+16], rax
        lea rcx, [cmm_L_str_59]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB61_11
        mov qword[_ZL7cmm_box+24], rax
        lea rcx, [cmm_L_str_60]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB61_11
        mov qword[_ZL7cmm_box+32], rax
        lea rcx, [cmm_L_str_61]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB61_11
        mov qword[_ZL7cmm_box+40], rax
        lea rsi, [cmm_L_str_62]
        lea rdx, [_ZL7cmm_box+48]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB61_11
        lea rsi, [cmm_L_str_63]
        lea rdx, [_ZL7cmm_box+56]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB61_11
        mov qword[_ZL7cmm_box], rbx
cmm_LBB61_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB61_11:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB61_12:
        call _ZL11ExitProcessv
_ZL13cmm_load_proci:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov bl, 1
        cmp qword[_ZL8cmm_proc], 0
        je cmm_LBB62_1
cmm_LBB62_7:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB62_1:
        lea rdx, [cmm_L_str_64]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB62_2
        mov r14, rax
        lea rcx, [cmm_L_str_65]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB62_5
        mov qword[_ZL8cmm_proc+8], rax
        lea rcx, [cmm_L_str_66]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB62_5
        mov qword[_ZL8cmm_proc+16], rax
        mov qword[_ZL8cmm_proc], r14
        jmp cmm_LBB62_7
cmm_LBB62_5:
        xor ebx, ebx
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB62_7
cmm_LBB62_2:
        xor ebx, ebx
        jmp cmm_LBB62_7
_ZL9img_firstm:
        push rbp
        mov rbp, rsp
cmm_LBB63_1:
        mov rax, rdi
        test rdi, rdi
        je cmm_LBB63_3
        mov rdi, qword[rax + 24]
        test rdi, rdi
        jne cmm_LBB63_1
cmm_LBB63_3:
        pop rbp
        ret
_ZL17img_convert_layermmjmj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        test rdi, rdi
        je cmm_LBB64_1
        mov eax, edx
        mov rbx, rdi
        cmp edx, 7
        ja cmm_LBB64_5
        mov edx, 140
        bt edx, eax
        jae cmm_LBB64_5
        xor edx, edx
        jmp cmm_LBB64_6
cmm_LBB64_1:
        xor r14d, r14d
        jmp cmm_LBB64_17
cmm_LBB64_5:
        mov dl, 1
cmm_LBB64_6:
        cmp eax, 6
        setne dil
        xor r14d, r14d
        test r8d, r8d
        jne cmm_LBB64_17
        test rcx, rcx
        jne cmm_LBB64_17
        and dil, dl
        jne cmm_LBB64_17
        mov ecx, dword[rbx + 4]
        mov edx, dword[rbx + 8]
        mov rdi, rsi
        mov esi, ecx
        mov ecx, eax
        call _ZL10img_outputmjjj
        xor r14d, r14d
        test rax, rax
        je cmm_LBB64_17
        mov r15, rax
cmm_LBB64_11:
        cmp r14d, dword[rbx + 8]
        jae cmm_LBB64_16
        xor r12d, r12d
cmm_LBB64_13:
        cmp r12d, dword[rbx + 4]
        jae cmm_LBB64_14
        mov rdi, rbx
        mov esi, r12d
        mov edx, r14d
        call _ZL9img_pixelPK12libimg_imagejj
        mov rdi, r15
        mov esi, r12d
        mov edx, r14d
        mov ecx, eax
        call _ZL9img_storeP12libimg_imagejjj
        inc r12d
        jmp cmm_LBB64_13
cmm_LBB64_14:
        inc r14d
        jmp cmm_LBB64_11
cmm_LBB64_16:
        mov r14, r15
cmm_LBB64_17:
        mov rax, r14
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL10img_outputmjjj:
        test rdi, rdi
        je cmm_LBB65_1
        mov rax, rdi
        cmp dword[rdi + 4], esi
        jne cmm_LBB65_3
        cmp dword[rax + 8], edx
        jne cmm_LBB65_3
        cmp dword[rax + 32], ecx
        jne cmm_LBB65_3
        mov rcx, qword[rax + 40]
        test rcx, rcx
        cmove rax, rcx
        ret
cmm_LBB65_3:
        xor eax, eax
        ret
cmm_LBB65_1:
        push rbp
        mov rbp, rsp
        mov edi, esi
        mov esi, edx
        mov edx, ecx
        call _ZL10img_createjjj
        pop rbp
        ret
_ZL9img_storeP12libimg_imagejjj:
        mov r9d, dword[rdi + 32]
        cmp r9d, 2
        je cmm_LBB66_4
        cmp r9d, 3
        jne cmm_LBB66_5
        push 4
        jmp cmm_LBB66_3
cmm_LBB66_4:
        push 3
cmm_LBB66_3:
        pop r10
        jmp cmm_LBB66_6
cmm_LBB66_5:
        xor r10d, r10d
        cmp r9d, 7
        sete r10b
cmm_LBB66_6:
        push rbp
        mov rbp, rsp
        push rbx
        mov r8d, dword[rdi + 4]
        mov ebx, r8d
        imul ebx, edx
        add ebx, esi
        imul ebx, r10d
        add rbx, qword[rdi + 40]
        cmp r9d, 6
        setne dil
        cmp r10d, 1
        setne r9b
        test dil, r9b
        jne cmm_LBB66_9
        mov edi, 255
        mov eax, ecx
        and eax, edi
        mov r9d, ecx
        shr r9d, 8
        and r9d, edi
        add r9d, eax
        mov eax, ecx
        shr eax, 16
        and eax, edi
        add eax, r9d
        cmp r10d, 1
        jne cmm_LBB66_11
        mov cx, 3
        xor edx, edx
        div cx
        mov byte[rbx], al
        jmp cmm_LBB66_12
cmm_LBB66_9:
        mov byte[rbx], cl
        mov byte[rbx + 1], ch
        mov eax, ecx
        shr eax, 16
        mov byte[rbx + 2], al
        cmp r10d, 4
        jne cmm_LBB66_12
        shr ecx, 24
        mov byte[rbx + 3], cl
        jmp cmm_LBB66_12
cmm_LBB66_11:
        add r8d, 7
        shr r8d, 3
        imul r8d, edx
        mov r9d, eax
        mov eax, esi
        shr eax, 3
        add eax, r8d
        and sil, 7
        mov edx, 128
        mov ecx, esi
        shr edx, cl
        mov edi, -129
        sar edi, cl
        movzx ecx, byte[rbx + rax]
        and edi, ecx
        xor ecx, ecx
        cmp r9d, 381
        cmovae ecx, edx
        or ecx, edi
        mov byte[rbx + rax], cl
cmm_LBB66_12:
        pop rbx
        pop rbp
        ret
_ZL9img_pixelPK12libimg_imagejj:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 32]
        cmp ecx, 2
        je cmm_LBB67_4
        cmp ecx, 3
        jne cmm_LBB67_5
        push 4
        jmp cmm_LBB67_3
cmm_LBB67_4:
        push 3
cmm_LBB67_3:
        pop r8
        jmp cmm_LBB67_6
cmm_LBB67_5:
        xor r8d, r8d
        cmp ecx, 7
        sete r8b
cmm_LBB67_6:
        mov r9d, dword[rdi + 4]
        mov eax, r9d
        imul eax, edx
        add eax, esi
        imul eax, r8d
        add rax, qword[rdi + 40]
        cmp ecx, 6
        jne cmm_LBB67_8
        add r9d, 7
        shr r9d, 3
        imul r9d, edx
        mov ecx, esi
        shr ecx, 3
        add ecx, r9d
        movzx eax, byte[rax + rcx]
        mov rcx, qword[rdi + 48]
        not sil
        movzx edx, sil
        and edx, 7
        xor esi, esi
        bt eax, edx
        setb sil
        mov eax, -16777216
        or eax, dword[rcx + 4*rsi]
        jmp cmm_LBB67_14
cmm_LBB67_8:
        cmp r8d, 4
        je cmm_LBB67_11
        cmp r8d, 1
        jne cmm_LBB67_12
        movzx eax, byte[rax]
        imul eax, eax, 65793
        jmp cmm_LBB67_13
cmm_LBB67_11:
        mov eax, dword[rax]
        jmp cmm_LBB67_14
cmm_LBB67_12:
        movzx ecx, word[rax + 1]
        shl ecx, 8
        movzx eax, byte[rax]
        or eax, ecx
cmm_LBB67_13:
        or eax, -16777216
cmm_LBB67_14:
        pop rbp
        ret
_ZL10img_createjjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r15d, edi
        mov eax, -65536
        lea ecx, [r15 + rax]
        mov edx, -65535
        cmp ecx, edx
        setb cl
        add eax, esi
        cmp eax, edx
        setb al
        or al, cl
        jne cmm_LBB68_14
        mov r14d, esi
        cmp ebx, 6
        je cmm_LBB68_8
        mov r13d, r14d
        imul r13d, r15d
        cmp ebx, 3
        je cmm_LBB68_5
        cmp ebx, 2
        jne cmm_LBB68_9
        push 3
        jmp cmm_LBB68_6
cmm_LBB68_5:
        push 4
cmm_LBB68_6:
        pop rax
        imul r13, rax
        xor edx, edx
        jmp cmm_LBB68_10
cmm_LBB68_8:
        lea eax, [r15 + 7]
        shr eax, 3
        imul eax, r14d
        lea r13d, [r14 + 7]
        shr r13d, 3
        imul r13d, r15d
        cmp eax, r13d
        cmova r13d, eax
        add r13d, 8
        mov dl, 1
        jmp cmm_LBB68_10
cmm_LBB68_9:
        cmp ebx, 7
        setne al
        test r13d, r13d
        sete cl
        xor edx, edx
        or cl, al
        jne cmm_LBB68_14
cmm_LBB68_10:
        mov qword[rbp - 48], rdx
        lea r12, [r13 + 80]
        mov rdi, r12
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB68_14
        xor ecx, ecx
        mov rdx, qword[rbp - 48]
cmm_LBB68_12:
        cmp r12, rcx
        je cmm_LBB68_15
        mov byte[rax + rcx], 0
        inc rcx
        jmp cmm_LBB68_12
cmm_LBB68_14:
        xor eax, eax
        jmp cmm_LBB68_18
cmm_LBB68_15:
        mov dword[rax + 4], r15d
        mov dword[rax + 8], r14d
        mov dword[rax + 32], ebx
        lea rcx, [rax + 80]
        mov qword[rax + 40], rcx
        test dl, dl
        je cmm_LBB68_17
        add rcx, r13
        add rcx, -8
        mov qword[rax + 48], rcx
        or dword[rax + r13 + 76], -1
cmm_LBB68_17:
        mov qword[rax + 72], rax
cmm_LBB68_18:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL16cmm_try_allocatem:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor eax, eax
        push 16
        pop rcx
        lea rdx, [_ZL8cmm_bins]
        xor ebx, ebx
cmm_LBB69_1:
        cmp rcx, rdi
        jae cmm_LBB69_4
        cmp ebx, 22
        je cmm_LBB69_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB69_1
cmm_LBB69_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB69_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB69_11
cmm_LBB69_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB69_7
        lea rdx, [r14 + 65535]
        and rdx, -65536
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rdx
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB69_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB69_10
cmm_LBB69_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB69_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB69_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB69_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB69_11
_ZL8img_clipRiS_S_jj:
        push rbp
        mov rbp, rsp
        push rbx
        movsxd rax, dword[rdi]
        movsxd r10, dword[rsi]
        cmp eax, r10d
        mov r9d, r10d
        cmovl r9d, eax
        movsxd r11, r9d
        neg r11
        xor r9d, r9d
        test r11, r11
        cmovg r9, r11
        movsxd r11, dword[rdx]
        mov ebx, ecx
        sub rbx, rax
        cmp rbx, r11
        cmovge rbx, r11
        mov ecx, r8d
        sub rcx, r10
        cmp rbx, rcx
        cmovl rcx, rbx
        cmp rcx, r9
        jle cmm_LBB70_2
        add eax, r9d
        mov dword[rdi], eax
        add dword[rsi], r9d
        mov eax, ecx
        sub eax, r9d
        mov dword[rdx], eax
cmm_LBB70_2:
        cmp rcx, r9
        setg al
        pop rbx
        pop rbp
        ret
_ZL9cmm_writeiiijPKcij:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov dword[rbp - 124], r9d
        mov dword[rbp - 96], ecx
        mov qword[rbp - 168], r8
        test r8, r8
        setne cl
        mov dword[rbp - 80], esi
        cmp esi, dword[frame_h]
        setl sil
        mov eax, dword[frame_w]
        mov dword[rbp - 44], edi
        cmp edi, eax
        setl dil
        and dil, sil
        and dil, cl
        cmp dil, 1
        jne cmm_LBB71_45
        mov ecx, edx
        and ecx, 15
        mov qword[rbp - 120], rcx
        lea esi, [rcx + 1]
        and edx, 16
        mov edi, edx
        shr edi, 3
        add edi, 6
        test edx, edx
        push 9
        pop rcx
        push 16
        pop rdx
        cmove edx, ecx
        lea rcx, [cmm_font6]
        lea r8, [cmm_font8]
        cmove r8, rcx
        mov qword[rbp - 176], r8
        mov dword[rbp - 128], edi
        imul edi, esi
        mov dword[rbp - 76], edi
        mov qword[rbp - 72], rdx
        mov ecx, edx
        mov dword[rbp - 48], esi
        imul ecx, esi
        mov dword[rbp - 104], ecx
cmm_LBB71_2:
        mov rcx, qword[rbp - 168]
        movzx ecx, byte[rcx]
        test ecx, ecx
        je cmm_LBB71_45
        cmp dword[rbp - 44], eax
        jge cmm_LBB71_45
        mov rbx, rcx
        cmp dword[rbp - 124], 0
        je cmm_LBB71_6
        mov edi, dword[rbp - 44]
        mov esi, dword[rbp - 80]
        mov edx, dword[rbp - 76]
        mov ecx, dword[rbp - 104]
        mov r8d, dword[rbp + 16]
        call _ZL7DrawBariiiij
cmm_LBB71_6:
        inc qword[rbp - 168]
        imul ebx, dword[rbp - 72]
        add rbx, qword[rbp - 176]
        mov qword[rbp - 112], rbx
        xor eax, eax
cmm_LBB71_7:
        cmp rax, qword[rbp - 72]
        je cmm_LBB71_46
        mov qword[rbp - 56], rax
        mov rax, qword[rbp - 112]
        mov rcx, qword[rbp - 56]
        movzx eax, byte[rax + rcx]
        mov dword[rbp - 84], eax
        mov eax, dword[rbp - 48]
        mov ecx, eax
        imul ecx, dword[rbp - 56]
        mov qword[rbp - 200], rcx
        mov ecx, eax
        mov rax, qword[rbp - 56]
        imul ecx, eax
        add ecx, dword[rbp - 80]
        mov dword[rbp - 100], ecx
        xor ebx, ebx
cmm_LBB71_9:
        cmp ebx, dword[rbp - 128]
        je cmm_LBB71_10
        push 1
        pop rdx
        mov ecx, ebx
        shl edx, cl
        mov eax, dword[rbp - 84]
        bt eax, ebx
        jae cmm_LBB71_14
        mov edi, ebx
        mov ecx, dword[rbp - 48]
        imul edi, ecx
        add edi, dword[rbp - 44]
        mov esi, dword[rbp - 100]
        mov edx, ecx
        mov r8d, dword[rbp - 96]
        call _ZL7DrawBariiiij
cmm_LBB71_13:
        inc ebx
        mov rax, qword[rbp - 56]
        jmp cmm_LBB71_9
cmm_LBB71_14:
        cmp dword[rbp - 120], 0
        je cmm_LBB71_13
        mov eax, ebx
        imul eax, dword[rbp - 48]
        add eax, dword[rbp - 44]
        mov dword[rbp - 136], eax
        push -1
        pop rax
        mov edi, eax
        mov qword[rbp - 184], rbx
        mov dword[rbp - 92], edx
cmm_LBB71_16:
        cmp edi, 1
        jg cmm_LBB71_13
        lea eax, [rdi + rbx]
        mov dword[rbp - 88], eax
        cmp eax, 7
        ja cmm_LBB71_44
        push 1
        pop rax
        mov ecx, dword[rbp - 88]
        shl eax, cl
        mov dword[rbp - 60], eax
        mov eax, dword[rbp - 84]
        bt eax, ecx
        jae cmm_LBB71_44
        mov ecx, ebx
        sub ecx, edi
        push 1
        pop rax
        mov dword[rbp - 64], ecx
        shl eax, cl
        mov dword[rbp - 132], eax
        push -1
        pop rax
        mov r12d, eax
        mov qword[rbp - 192], rdi
cmm_LBB71_20:
        cmp r12d, 1
        jg cmm_LBB71_44
        cmp ebx, 7
        ja cmm_LBB71_29
        mov rax, qword[rbp - 56]
        add eax, r12d
        cmp eax, dword[rbp - 72]
        jae cmm_LBB71_29
        mov eax, eax
        mov rcx, qword[rbp - 112]
        movzx eax, byte[rcx + rax]
        test dword[rbp - 92], eax
        je cmm_LBB71_29
        mov rcx, qword[rbp - 56]
        mov esi, ecx
        sub esi, r12d
        mov edx, eax
        mov ecx, dword[rbp - 88]
        shr edx, cl
        cmp esi, dword[rbp - 72]
        jae cmm_LBB71_47
        mov ecx, esi
        mov rsi, qword[rbp - 112]
        movzx ecx, byte[rsi + rcx]
        test dl, 1
        jne cmm_LBB71_26
        push 1
        pop r14
        test dword[rbp - 60], ecx
        je cmm_LBB71_36
        and ecx, dword[rbp - 92]
        jne cmm_LBB71_36
        mov rax, qword[rbp - 56]
        sub eax, r12d
        sub eax, r12d
        push 2
        pop r14
        cmp eax, dword[rbp - 72]
        jae cmm_LBB71_36
        mov esi, dword[rbp - 64]
        cmp esi, 8
        setb dl
        mov eax, eax
        mov rcx, qword[rbp - 112]
        movzx eax, byte[rcx + rax]
        xor r14d, r14d
        test dword[rbp - 60], eax
        sete cl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB71_34
        bt eax, esi
        push 2
        pop r14
        sbb r14d, 0
        jmp cmm_LBB71_36
cmm_LBB71_47:
        cmp dword[rbp - 64], 8
        setb cl
        push 1
        pop r14
        test dl, cl
        je cmm_LBB71_36
cmm_LBB71_28:
        test dword[rbp - 132], eax
        jne cmm_LBB71_29
        jmp cmm_LBB71_36
cmm_LBB71_26:
        test dword[rbp - 60], ecx
        je cmm_LBB71_27
cmm_LBB71_29:
        add r12d, 2
        mov rbx, qword[rbp - 184]
        jmp cmm_LBB71_20
cmm_LBB71_27:
        push 1
        pop r14
        cmp dword[rbp - 64], 7
        jbe cmm_LBB71_28
        jmp cmm_LBB71_36
cmm_LBB71_34:
        mov r14b, cl
        inc r14d
cmm_LBB71_36:
        xor ebx, ebx
        mov rax, qword[rbp - 120]
        mov r15d, eax
        xor ecx, ecx
        mov dword[rbp - 140], r14d
cmm_LBB71_37:
        mov rax, qword[rbp - 120]
        mov r13d, eax
        sub r13d, ecx
        je cmm_LBB71_29
        mov dword[rbp - 144], ecx
        mov ecx, dword[rbp - 48]
        sub ecx, r13d
        test edi, edi
        mov eax, 0
        cmovs ecx, eax
        add ecx, dword[rbp - 136]
        mov dword[rbp - 156], ecx
        mov dword[rbp - 148], r15d
        mov dword[rbp - 152], ebx
cmm_LBB71_39:
        sub r14d, 1
        jb cmm_LBB71_40
        test r12d, r12d
        mov esi, r15d
        cmovs esi, ebx
        mov rax, qword[rbp - 200]
        add eax, esi
        cmp eax, dword[rbp - 104]
        jae cmm_LBB71_43
        add esi, dword[rbp - 100]
        mov edi, dword[rbp - 156]
        mov edx, r13d
        push 1
        pop rcx
        mov r8d, dword[rbp - 96]
        call _ZL7DrawBariiiij
cmm_LBB71_43:
        inc ebx
        dec r15d
        jmp cmm_LBB71_39
cmm_LBB71_40:
        mov ecx, dword[rbp - 144]
        inc ecx
        mov r14d, dword[rbp - 140]
        mov ebx, dword[rbp - 152]
        add ebx, r14d
        mov r15d, dword[rbp - 148]
        sub r15d, r14d
        mov rdi, qword[rbp - 192]
        jmp cmm_LBB71_37
cmm_LBB71_44:
        add edi, 2
        jmp cmm_LBB71_16
cmm_LBB71_10:
        inc rax
        jmp cmm_LBB71_7
cmm_LBB71_46:
        mov eax, dword[rbp - 76]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB71_2
cmm_LBB71_45:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL11edit_canvasm:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZL10cmm_canvasv
        test byte[rbx + 58], 1
        lea rcx, [_ZZL10cmm_canvasvE6canvas]
        lea rax, [_ZZL11edit_canvasmE7unicode]
        cmove rax, rcx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10cmm_canvasv:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZL12cmm_load_boxi
_ZL13WriteTextUTF8iiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 68], ecx
        mov dword[rbp - 52], edx
        mov dword[rbp - 64], esi
        mov dword[rbp - 60], edi
        mov qword[rbp - 80], r8
        test r8, r8
        je cmm_LBB74_55
        mov r10d, dword[rbp - 52]
        mov eax, r10d
        and eax, 16
        and r10d, 15
        inc r10d
        mov ecx, eax
        shr ecx, 3
        add ecx, 6
        mov dword[rbp - 84], ecx
        xor ecx, ecx
        test eax, eax
        sete cl
        push 9
        pop rax
        push 16
        pop rdx
        cmove edx, eax
        mov dword[rbp - 92], edx
        inc ecx
        mov dword[rbp - 96], ecx
        mov dword[rbp - 48], r10d
cmm_LBB74_2:
        mov r14d, dword[rbp - 60]
        mov rax, qword[rbp - 80]
        movzx esi, byte[rax]
        test esi, esi
        je cmm_LBB74_55
        mov eax, dword[frame_w]
        cmp r14d, eax
        jge cmm_LBB74_55
        test sil, sil
        js cmm_LBB74_6
        mov edx, esi
        push 1
        pop rcx
cmm_LBB74_17:
        mov edi, ecx
        mov r12d, edx
        jmp cmm_LBB74_18
cmm_LBB74_6:
        lea ecx, [rsi + 11]
        push 63
        pop rdx
        mov r12d, edx
        push 1
        pop rdi
        cmp cl, -51
        jb cmm_LBB74_18
        cmp sil, -16
        push 4
        pop rcx
        sbb ecx, 0
        cmp sil, -32
        push 2
        pop rdx
        cmovb ecx, edx
        push 127
        pop rdx
        shr edx, cl
        and edx, esi
cmm_LBB74_8:
        cmp rdi, rcx
        jae cmm_LBB74_12
        mov r8, qword[rbp - 80]
        movzx r8d, byte[r8 + rdi]
        mov r9d, r8d
        and r9d, -64
        cmp r9d, 128
        jne cmm_LBB74_10
        shl edx, 6
        and r8d, 63
        or edx, r8d
        inc rdi
        jmp cmm_LBB74_8
cmm_LBB74_12:
        and sil, -16
        cmp sil, -32
        jne cmm_LBB74_14
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        cmp edx, 2048
        jb cmm_LBB74_18
cmm_LBB74_14:
        cmp ecx, 4
        jne cmm_LBB74_16
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        cmp edx, 65536
        jb cmm_LBB74_18
cmm_LBB74_16:
        mov esi, edx
        and esi, -2048
        cmp esi, 55296
        sete sil
        cmp edx, 1114112
        setae dil
        or dil, sil
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        je cmm_LBB74_17
        jmp cmm_LBB74_18
cmm_LBB74_10:
        push 63
        pop rcx
        mov r12d, ecx
        push 1
        pop rdi
cmm_LBB74_18:
        lea r8d, [r12 - 12288]
        cmp r8d, 28672
        setb cl
        mov r9d, dword[rbp - 84]
        shl r9d, cl
        mov ecx, r9d
        imul ecx, r10d
        add ecx, r14d
        mov dword[rbp - 60], ecx
        cmp ecx, eax
        jg cmm_LBB74_55
        add qword[rbp - 80], rdi
        cmp r8d, 28671
        mov dword[rbp - 56], r8d
        ja cmm_LBB74_31
        cmp byte[_ZZL14cmm_wide_glyphjE5tried], 1
        jne cmm_LBB74_24
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        jmp cmm_LBB74_22
cmm_LBB74_31:
        cmp r12d, 128
        jb cmm_LBB74_30
        mov edi, r12d
        mov ebx, r9d
        call compact_unicode_glyph
        mov r9d, ebx
        mov r8d, dword[rbp - 56]
        mov r10d, dword[rbp - 48]
        mov r11, rax
        jmp cmm_LBB74_33
cmm_LBB74_24:
        mov byte[_ZZL14cmm_wide_glyphjE5tried], 1
        mov edi, 917504
        mov ebx, r9d
        call _ZL16cmm_try_allocatem
        mov qword[_ZZL14cmm_wide_glyphjE5tiles], rax
        test rax, rax
        je cmm_LBB74_30
        mov edx, 917504
        lea rdi, [cmm_L_str_49]
        mov rsi, rax
        call load_bounded
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        cmp rax, 917504
        jne cmm_LBB74_27
        mov r10d, dword[rbp - 48]
        mov r8d, dword[rbp - 56]
        mov r9d, ebx
cmm_LBB74_22:
        test rcx, rcx
        je cmm_LBB74_30
        mov eax, r12d
        shl eax, 5
        lea r11, [rcx + rax]
        add r11, -393216
cmm_LBB74_33:
        test r11, r11
        je cmm_LBB74_30
        xor ebx, ebx
        mov dword[rbp - 88], r14d
        mov qword[rbp - 112], r11
cmm_LBB74_35:
        cmp ebx, dword[rbp - 92]
        je cmm_LBB74_2
        test byte[rbp - 52], 16
        jne cmm_LBB74_56
        cmp r8d, 28672
        jae cmm_LBB74_39
        mov esi, ebx
        shl esi, 4
        mov eax, esi
        xor edx, edx
        push 9
        pop rdi
        div edi
        mov ecx, eax
        add esi, 16
        mov eax, esi
        xor edx, edx
        div edi
        jmp cmm_LBB74_40
cmm_LBB74_56:
        lea eax, [rbx + 1]
        mov ecx, ebx
        jmp cmm_LBB74_40
cmm_LBB74_39:
        imul esi, ebx, 14
        mov eax, esi
        xor edx, edx
        push 9
        pop rdi
        div edi
        mov ecx, eax
        inc ecx
        add esi, 14
        mov eax, esi
        xor edx, edx
        div edi
        inc eax
cmm_LBB74_40:
        mov ecx, ecx
        cdqe
        xor r13d, r13d
cmm_LBB74_41:
        cmp rcx, rax
        jae cmm_LBB74_42
        cmp r8d, 28671
        ja cmm_LBB74_47
        movzx edx, word[r11 + 2*rcx]
        rol dx, 8
        movzx edx, dx
        jmp cmm_LBB74_48
cmm_LBB74_47:
        movzx edx, byte[r11 + rcx]
cmm_LBB74_48:
        or r13d, edx
        inc rcx
        jmp cmm_LBB74_41
cmm_LBB74_42:
        mov qword[rbp - 120], rbx
        mov eax, ebx
        imul eax, r10d
        add eax, dword[rbp - 64]
        mov dword[rbp - 100], eax
        xor ebx, ebx
        push 16
        pop rax
        mov r15d, eax
cmm_LBB74_43:
        cmp r9d, ebx
        je cmm_LBB74_44
        cmp r8d, 28671
        ja cmm_LBB74_51
        lea eax, [r15 - 16]
        xor edx, edx
        div r9d
        mov esi, 65535
        mov ecx, eax
        shr esi, cl
        mov eax, r15d
        xor edx, edx
        div r9d
        mov edx, 65535
        mov ecx, eax
        shr edx, cl
        xor edx, esi
        jmp cmm_LBB74_52
cmm_LBB74_51:
        mov edx, dword[rbp - 96]
        mov ecx, ebx
        shl edx, cl
cmm_LBB74_52:
        test edx, r13d
        je cmm_LBB74_54
        mov edi, r14d
        mov esi, dword[rbp - 100]
        mov edx, r10d
        mov ecx, r10d
        mov r8d, dword[rbp - 68]
        mov r12d, r9d
        call _ZL7DrawBariiiij
        mov r9d, r12d
        mov r8d, dword[rbp - 56]
        mov r10d, dword[rbp - 48]
cmm_LBB74_54:
        inc ebx
        add r15d, 16
        add r14d, r10d
        jmp cmm_LBB74_43
cmm_LBB74_44:
        mov rbx, qword[rbp - 120]
        inc ebx
        mov r14d, dword[rbp - 88]
        mov r11, qword[rbp - 112]
        jmp cmm_LBB74_35
cmm_LBB74_27:
        test rcx, rcx
        je cmm_LBB74_29
        mov eax, dword[rcx - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdx, qword[rsi + 8*rax]
        mov qword[rcx], rdx
        mov qword[rsi + 8*rax], rcx
cmm_LBB74_29:
        and qword[_ZZL14cmm_wide_glyphjE5tiles], 0
cmm_LBB74_30:
        cmp r12d, 128
        push 63
        pop rax
        cmovae r12d, eax
        mov byte[rbp - 42], r12b
        mov byte[rbp - 41], 0
        mov edi, r14d
        mov esi, dword[rbp - 64]
        mov edx, dword[rbp - 52]
        mov ecx, dword[rbp - 68]
        lea r8, [rbp - 42]
        call _ZL9WriteTextiiijPKc
        mov r10d, dword[rbp - 48]
        jmp cmm_LBB74_2
cmm_LBB74_55:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL13scroll_canvasv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call _ZL10cmm_canvasv
        cmp qword[_ZL10cmm_scroll], 0
        jne cmm_LBB75_5
        mov rbx, qword[_ZL7cmm_box]
        lea rsi, [cmm_L_str_52]
        lea rdx, [_ZL10cmm_scroll]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB75_6
        lea rsi, [cmm_L_str_53]
        lea rdx, [_ZL10cmm_scroll+8]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB75_6
        lea rsi, [cmm_L_str_54]
        lea rdx, [_ZL10cmm_scroll+16]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEiijEEblPKcRT_
        test al, al
        je cmm_LBB75_6
        lea rsi, [cmm_L_str_55]
        lea rdx, [_ZL10cmm_scroll+24]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEiijEEblPKcRT_
        test al, al
        je cmm_LBB75_6
cmm_LBB75_5:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB75_6:
        call _ZL11ExitProcessv
_ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEEEblPKcRT_:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdx
        mov rcx, rsi
        mov rdx, rdi
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB76_2
        mov qword[rbx], rax
cmm_LBB76_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10cmm_importIPFvPN9NativeBox10scroll_barEPKNS0_9BoxCanvasEiijEEblPKcRT_:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdx
        mov rcx, rsi
        mov rdx, rdi
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB77_2
        mov qword[rbx], rax
cmm_LBB77_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL18cmm_reserve_canvasl:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rdx, qword[frame]
        lea rcx, [4*rdi]
        xor ebx, ebx
        push 10
        pop rdi
        push 50
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB78_2
        mov qword[frame], rax
        push 1
        pop rbx
cmm_LBB78_2:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10cmm_dialogP10opendialogb:
        and dword[o_dialog+72], 0
        cmp qword[o_dialog+80], 0
        je cmm_LBB79_31
        cmp dword[o_dialog], 2
        ja cmm_LBB79_31
        cmp byte[_ZL8cmm_proc+9376], 0
        jne cmm_LBB79_31
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        call _ZL13cmm_load_proci
        test al, al
        je cmm_LBB79_30
        mov eax, dword[o_dialog]
        mov dword[_ZL8cmm_proc+32], eax
        mov rax, qword[o_dialog+48]
        mov qword[_ZL8cmm_proc+9256], rax
        and qword[_ZL8cmm_proc+9264], 0
        mov rsi, qword[o_dialog+80]
        mov rdx, qword[o_dialog+88]
        lea rdi, [_ZL8cmm_proc+40]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB79_30
        lea rdi, [_ZL8cmm_proc+32]
        call qword[_ZL8cmm_proc+8]
        cmp dword[_ZL8cmm_proc+36], 2
        je cmm_LBB79_30
        test bl, bl
        je cmm_LBB79_25
        mov rsi, qword[o_dialog+32]
        test rsi, rsi
        je cmm_LBB79_9
        mov rdx, qword[o_dialog+40]
        lea rdi, [_ZL8cmm_proc+4136]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB79_30
cmm_LBB79_9:
        mov rax, qword[o_dialog+96]
        test rax, rax
        je cmm_LBB79_14
        mov rdx, qword[o_dialog+104]
        mov byte[_ZL8cmm_proc+8232], 0
        mov ecx, 1024
        cmp rdx, rcx
        cmovb rcx, rdx
        mov rdx, rcx
        neg rdx
        push -1
        pop rsi
        lea rdi, [_ZL8cmm_proc]
cmm_LBB79_11:
        lea r8, [rdx + rsi]
        cmp r8, -1
        je cmm_LBB79_30
        mov r8b, byte[rax + rsi + 1]
        mov byte[rsi + rdi + 8233], r8b
        inc rsi
        test r8b, r8b
        jne cmm_LBB79_11
        cmp rsi, rcx
        jae cmm_LBB79_30
cmm_LBB79_14:
        mov rax, qword[o_dialog+112]
        cmp dword[_ZL8cmm_proc+32], 0
        sete cl
        test rax, rax
        setne dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB79_24
        mov ecx, dword[rax]
        test ecx, ecx
        je cmm_LBB79_24
        lea edx, [rcx - 95]
        cmp edx, -90
        jb cmm_LBB79_30
        lea edx, [rcx - 5]
        cmp byte[rax + rdx + 4], 0
        jne cmm_LBB79_30
        mov rsi, rax
        add rsi, 4
        add ecx, -4
        push 1
        pop rdx
cmm_LBB79_19:
        cmp rcx, 2
        jb cmm_LBB79_23
        cmp byte[rax + rcx + 2], 0
        jne cmm_LBB79_22
        dec rcx
        jmp cmm_LBB79_19
cmm_LBB79_22:
        mov edx, ecx
cmm_LBB79_23:
        mov dword[_ZL8cmm_proc+9280], edx
        lea r14, [_ZL8cmm_proc+9280]
        lea rdi, [_ZL8cmm_proc+9284]
        call _ZL6memmovmmj
        mov qword[_ZL8cmm_proc+9264], r14
cmm_LBB79_24:
        mov rax, qword[o_dialog+64]
        mov qword[_ZL8cmm_proc+24], rax
        test rax, rax
        lea rcx, [_ZL17cmm_dialog_redrawv]
        cmove rcx, rax
        mov qword[_ZL8cmm_proc+9272], rcx
        mov byte[_ZL8cmm_proc+9376], 1
        lea rdi, [_ZL8cmm_proc+32]
        call qword[_ZL8cmm_proc+16]
        mov byte[_ZL8cmm_proc+9376], 0
        cmp eax, 1
        jne cmm_LBB79_30
cmm_LBB79_25:
        mov rdi, qword[o_dialog+80]
        mov rsi, qword[o_dialog+88]
        lea rdx, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB79_30
        mov r14, qword[o_dialog+32]
        mov rsi, qword[o_dialog+40]
        lea rdx, [_ZL8cmm_proc+4136]
        mov rdi, r14
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB79_30
        mov rdi, qword[o_dialog+96]
        mov rsi, qword[o_dialog+104]
        lea rdx, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB79_30
        lea rsi, [_ZL8cmm_proc+4136]
        mov rdi, r14
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov rdi, qword[o_dialog+96]
        lea rsi, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov rdi, qword[o_dialog+80]
        lea rsi, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        test bl, bl
        je cmm_LBB79_30
        mov dword[o_dialog+72], 1
cmm_LBB79_30:
        pop rbx
        pop r14
        pop rbp
cmm_LBB79_31:
        ret
_ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer:
        mov byte[rdi], 0
        test rsi, rsi
        je cmm_LBB80_1
        push rbp
        mov rbp, rsp
        mov ecx, 4096
        cmp rdx, rcx
        cmovb rcx, rdx
        xor edx, edx
cmm_LBB80_4:
        cmp rcx, rdx
        setne al
        je cmm_LBB80_6
        mov r8b, byte[rsi + rdx]
        mov byte[rdi + rdx], r8b
        inc rdx
        test r8b, r8b
        jne cmm_LBB80_4
cmm_LBB80_6:
        pop rbp
        ret
cmm_LBB80_1:
        mov al, 1
        ret
_ZL17cmm_dialog_redrawv:
        push rbp
        mov rbp, rsp
        call qword[_ZL8cmm_proc+24]
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB81_2
        mov rdi, qword[frame]
        call cmm_present_buffer
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB81_2:
        pop rbp
        ret
_ZL15cmm_dialog_fits15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB82_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        mov rdi, rdx
        call _ZL10cmm_lengthPKc
        mov eax, eax
        cmp rbx, rax
        seta al
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB82_1:
        mov al, 1
        ret
_ZL15cmm_dialog_copy15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB83_1
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call _ZL10cmm_lengthPKc
        lea edx, [rax + 1]
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp _ZL6memmovmmj
cmm_LBB83_1:
        ret
_ZL9img_chunkPhjj:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, esi
        mov rbx, rdi
        mov ecx, edx
        shr ecx, 24
        mov byte[rdi], cl
        mov ecx, edx
        shr ecx, 16
        mov byte[rdi + 1], cl
        mov byte[rdi + 2], dh
        mov byte[rdi + 3], dl
        add rdi, 4
        mov byte[rbx + 4], 73
        mov ecx, esi
        shr ecx, 16
        mov byte[rbx + 5], cl
        mov byte[rbx + 6], ah
        mov byte[rbx + 7], al
        mov r14d, edx
        lea esi, [rdx + 4]
        call _ZL7img_crcPKhj
        bswap eax
        lea rcx, [rbx + r14]
        add rcx, 12
        mov dword[rcx - 4], eax
        mov rax, rcx
        pop rbx
        pop r14
        pop rbp
        ret
_ZL7img_crcPKhj:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
        push 8
        pop rcx
cmm_LBB85_2:
        sub esi, 1
        jb cmm_LBB85_6
        movzx edx, byte[rdi]
        xor eax, edx
        mov edx, ecx
cmm_LBB85_4:
        sub edx, 1
        jb cmm_LBB85_1
        mov r8d, eax
        shr r8d, 1
        and eax, 1
        neg eax
        and eax, -306674912
        xor eax, r8d
        jmp cmm_LBB85_4
cmm_LBB85_1:
        inc rdi
        jmp cmm_LBB85_2
cmm_LBB85_6:
        not eax
        pop rbp
        ret
_ZL11img_decimalPhj:
        push 10
        pop r8
        mov eax, esi
        xor edx, edx
        div r8d
        push 1
        pop rcx
cmm_LBB86_1:
        cmp ecx, eax
        ja cmm_LBB86_2
        imul ecx, ecx, 10
        jmp cmm_LBB86_1
cmm_LBB86_2:
        push rbp
        mov rbp, rsp
cmm_LBB86_3:
        test ecx, ecx
        je cmm_LBB86_5
        mov eax, esi
        xor edx, edx
        div ecx
        add al, 48
        mov byte[rdi], al
        inc rdi
        mov esi, edx
        mov eax, ecx
        xor edx, edx
        div r8d
        mov ecx, eax
        jmp cmm_LBB86_3
cmm_LBB86_5:
        mov rax, rdi
        pop rbp
        ret
_ZL8img_lerpjjj:
        push rbp
        mov rbp, rsp
        mov r8d, 256
        sub r8d, edx
        xor eax, eax
        mov r9d, 255
        xor ecx, ecx
cmm_LBB87_1:
        cmp ecx, 32
        jae cmm_LBB87_2
        mov r10d, edi
        shr r10d, cl
        and r10d, r9d
        imul r10d, r8d
        mov r11d, esi
        shr r11d, cl
        and r11d, r9d
        imul r11d, edx
        add r10d, r11d
        add r10d, 128
        shr r10d, 8
        shl r10d, cl
        or eax, r10d
        add ecx, 8
        jmp cmm_LBB87_1
cmm_LBB87_2:
        pop rbp
        ret
_ZL17cmm_key_characterhh:
        push rbp
        mov rbp, rsp
        mov eax, edi
        test edi, edi
        je cmm_LBB88_1
cmm_LBB88_22:
        pop rbp
        ret
cmm_LBB88_1:
        cmp sil, 71
        je cmm_LBB88_15
        movzx eax, sil
        cmp eax, 72
        je cmm_LBB88_13
        cmp eax, 73
        je cmm_LBB88_17
        cmp eax, 75
        je cmm_LBB88_5
        cmp eax, 83
        je cmm_LBB88_19
        cmp eax, 79
        je cmm_LBB88_16
        cmp eax, 80
        je cmm_LBB88_14
        cmp eax, 81
        je cmm_LBB88_18
        cmp eax, 82
        je cmm_LBB88_20
        cmp eax, 77
        jne cmm_LBB88_21
        mov al, -77
        jmp cmm_LBB88_22
cmm_LBB88_14:
        mov al, -79
        jmp cmm_LBB88_22
cmm_LBB88_13:
        mov al, -78
        jmp cmm_LBB88_22
cmm_LBB88_20:
        mov al, -71
        jmp cmm_LBB88_22
cmm_LBB88_18:
        mov al, -73
        jmp cmm_LBB88_22
cmm_LBB88_5:
        mov al, -80
        jmp cmm_LBB88_22
cmm_LBB88_21:
        xor eax, eax
        jmp cmm_LBB88_22
cmm_LBB88_16:
        mov al, -75
        jmp cmm_LBB88_22
cmm_LBB88_19:
        mov al, -74
        jmp cmm_LBB88_22
cmm_LBB88_15:
        mov al, -76
        jmp cmm_LBB88_22
cmm_LBB88_17:
        mov al, -72
        jmp cmm_LBB88_22
_ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdx
        mov rcx, rsi
        mov rdx, rdi
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB89_2
        mov qword[rbx], rax
cmm_LBB89_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10img_decodemjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 792
        test rdi, rdi
        sete al
        cmp esi, 2
        setb cl
        or cl, al
        je cmm_LBB90_3
cmm_LBB90_1:
        xor esi, esi
cmm_LBB90_2:
        mov rax, rsi
        add rsp, 792
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB90_3:
        mov r15d, esi
        mov r13, rdi
        movzx r14d, byte[rdi]
        mov ebx, esi
        cmp r14d, 77
        je cmm_LBB90_11
        cmp r14d, 73
        jne cmm_LBB90_12
        cmp byte[r13 + 1], 73
        jne cmm_LBB90_12
cmm_LBB90_6:
        lea rdx, [rbp - 712]
        xor esi, esi
        push 80
        pop rcx
        xor eax, eax
        mov rdi, rdx
        rep stosd
        mov qword[rdx - 16], r13
        mov qword[rdx - 8], rbx
        cmp r15d, 8
        jb cmm_LBB90_2
        movzx eax, byte[r13]
        cmp eax, 77
        je cmm_LBB90_98
        cmp eax, 73
        jne cmm_LBB90_1
        xor r12d, r12d
        cmp byte[r13 + 1], 73
        jne cmm_LBB90_1
        movzx eax, word[r13 + 2]
        xor r14d, r14d
        jmp cmm_LBB90_100
cmm_LBB90_11:
        cmp byte[r13 + 1], 77
        je cmm_LBB90_6
cmm_LBB90_12:
        mov qword[rbp - 88], rbx
        cmp r15d, 8
        jb cmm_LBB90_37
        mov rdi, r13
        call _ZL6img_bePKh
        cmp eax, 1734962544
        jne cmm_LBB90_37
        lea rbx, [r13 + 4]
        mov rdi, rbx
        call _ZL6img_bePKh
        cmp eax, 544760678
        jne cmm_LBB90_37
        and qword[rbp - 672], 0
        and qword[rbp - 680], 0
        and qword[rbp - 688], 0
        and qword[rbp - 696], 0
        and qword[rbp - 712], 0
        and qword[rbp - 720], 0
        mov qword[rbp - 728], r13
        mov rax, qword[rbp - 88]
        mov qword[rbp - 704], rax
        mov qword[rbp - 248], r13
        cmp r15d, 26
        jb cmm_LBB90_1
        mov rdi, r13
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, 1734962544
        jne cmm_LBB90_1
        mov rdi, rbx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, 544760678
        jne cmm_LBB90_1
        cmp byte[r13 + 8], 32
        jne cmm_LBB90_1
        cmp byte[r13 + 13], 0
        jne cmm_LBB90_1
        lea rbx, [r13 + 9]
        mov rdi, rbx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        xor r12d, r12d
        cmp eax, 1718185061
        jne cmm_LBB90_270
cmm_LBB90_21:
        mov dword[rbp - 688], r12d
        lea rdi, [r13 + 14]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov ebx, eax
        mov dword[rbp - 696], eax
        lea rdi, [r13 + 18]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov r14d, eax
        mov dword[rbp - 692], eax
        lea rdi, [r13 + 22]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov dword[rbp - 684], eax
        test ebx, ebx
        je cmm_LBB90_1
        mov ecx, eax
        cmp eax, 2
        ja cmm_LBB90_1
        cmp ebx, 65535
        ja cmm_LBB90_1
        lea eax, [r14 - 65536]
        cmp eax, -65535
        jb cmm_LBB90_1
        mov eax, r14d
        imul eax, ebx
        cmp eax, 16777215
        ja cmm_LBB90_1
        mov qword[rbp - 112], r14
        mov dword[rbp - 128], ebx
        mov qword[rbp - 64], r15
        lea rax, [r13 + 26]
        lea rbx, [rbp - 184]
        mov qword[rbx], rax
        mov qword[rbp - 104], r13
        mov rax, qword[rbp - 88]
        add rax, r13
        mov qword[rbp - 192], rax
        mov qword[rbx + 8], rax
        mov dword[rbp - 56], ecx
        cmp ecx, 2
        sete al
        test r12d, r12d
        setne cl
        and cl, al
        mov byte[rbp - 48], cl
        lea r14, [rbp - 328]
        lea r15, [rbp - 280]
        mov rax, r12
        lea r12, [rbp - 248]
        mov dword[rbp - 80], 0
        mov qword[rbp - 96], 0
        mov dword[rbp - 120], 0
        mov qword[rbp - 144], rax
        mov dword[rbp - 72], eax
cmm_LBB90_27:
        mov ecx, dword[rbp - 56]
cmm_LBB90_28:
        cmp ecx, 2
        sete al
        cmp dword[rbp - 72], 0
        setne cl
        and cl, al
        movzx r13d, cl
cmm_LBB90_29:
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        mov rcx, r12
        mov r8d, r13d
        call _ZN7kiv_xcfL12xcf_propertyEPNS_6CursorEPjS2_PPKhi
        test eax, eax
        je cmm_LBB90_1
        mov eax, dword[rbp - 328]
        test eax, eax
        je cmm_LBB90_275
        cmp eax, 1
        je cmm_LBB90_33
        cmp eax, 17
        jne cmm_LBB90_29
        jmp cmm_LBB90_35
cmm_LBB90_33:
        mov ecx, dword[rbp - 56]
        cmp ecx, 2
        mov eax, 0
        mov edx, dword[rbp - 72]
        cmove edx, eax
        mov dword[rbp - 72], edx
        cmp byte[rbp - 48], 0
        je cmm_LBB90_28
        mov r13, qword[rbp - 248]
        mov rdi, r13
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov ecx, dword[rbp - 56]
        mov dword[rbp - 120], eax
        add r13, 4
        mov qword[rbp - 96], r13
        mov rax, qword[rbp - 144]
        mov dword[rbp - 72], eax
        jmp cmm_LBB90_28
cmm_LBB90_35:
        cmp dword[rbp - 280], 1
        jne cmm_LBB90_1
        mov rax, qword[rbp - 248]
        movzx eax, byte[rax]
        mov dword[rbp - 80], eax
        cmp eax, 1
        ja cmm_LBB90_1
        jmp cmm_LBB90_27
cmm_LBB90_37:
        cmp r14d, 255
        je cmm_LBB90_42
        cmp r15d, 6
        setae bl
        cmp r14d, 71
        sete al
        test bl, al
        je cmm_LBB90_45
        mov bl, 1
        cmp byte[r13 + 1], 73
        jne cmm_LBB90_54
        cmp byte[r13 + 2], 70
        jne cmm_LBB90_54
        push 1
        pop rdx
        mov rdi, r13
        mov esi, r15d
        jmp cmm_LBB90_44
cmm_LBB90_42:
        cmp byte[r13 + 1], -40
        jne cmm_LBB90_51
        mov rdi, r13
        mov esi, r15d
        xor edx, edx
cmm_LBB90_44:
        add rsp, 792
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL10img_pluginPKhjb
cmm_LBB90_45:
        cmp r14d, 80
        je cmm_LBB90_82
        cmp r14d, 66
        jne cmm_LBB90_52
        cmp byte[r13 + 1], 77
        mov rsi, r15
        jne cmm_LBB90_53
        cmp esi, 54
        jb cmm_LBB90_1
        mov edx, dword[r13 + 10]
        cmp edx, 54
        jb cmm_LBB90_1
        add r13, 14
        add esi, -14
        add edx, -14
        mov rdi, r13
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 792
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7img_dibPKhjjjj
cmm_LBB90_51:
        cmp r15d, 6
        setae bl
cmm_LBB90_52:
        mov rsi, r15
cmm_LBB90_53:
        cmp esi, 4
        mov r15, rsi
        jb cmm_LBB90_56
cmm_LBB90_54:
        mov rdi, r13
        call _ZL6img_bePKh
        cmp eax, -1991225785
        jne cmm_LBB90_56
        mov rdi, r13
        mov esi, r15d
        add rsp, 792
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL12img_read_pngPKhj
cmm_LBB90_56:
        test bl, bl
        je cmm_LBB90_106
        cmp word[r13], 0
        jne cmm_LBB90_106
        movzx eax, word[r13 + 2]
        dec eax
        cmp ax, 1
        ja cmm_LBB90_106
        movzx edx, word[r13 + 4]
        lea eax, [r15 - 6]
        shr eax, 4
        cmp eax, edx
        jb cmm_LBB90_106
        shl edx, 4
        lea edi, [rdx + 6]
        xor ebx, ebx
        mov r8d, 256
        xor esi, esi
        xor r9d, r9d
        mov qword[rbp - 104], r13
        mov qword[rbp - 64], r15
        mov qword[rbp - 48], rdx
        mov dword[rbp - 80], edi
cmm_LBB90_61:
        cmp rdx, rbx
        je cmm_LBB90_105
        movzx r14d, byte[r13 + rbx + 6]
        test r14d, r14d
        cmove r14d, r8d
        movzx r15d, byte[r13 + rbx + 7]
        test r15d, r15d
        cmove r15d, r8d
        cmp byte[r13 + rbx + 9], 0
        jne cmm_LBB90_64
        mov r12d, dword[r13 + rbx + 18]
        cmp r12d, edi
        setb al
        cmp dword[rbp - 64], r12d
        setb cl
        or cl, al
        je cmm_LBB90_66
cmm_LBB90_64:
        mov r14, rsi
        mov r13d, r9d
        mov r15, qword[rbp - 64]
cmm_LBB90_65:
        add rbx, 16
        mov rsi, r14
        mov r9d, r13d
        mov r13, qword[rbp - 104]
        jmp cmm_LBB90_61
cmm_LBB90_66:
        mov ecx, dword[r13 + rbx + 14]
        cmp ecx, 24
        jb cmm_LBB90_64
        mov rax, qword[rbp - 64]
        sub eax, r12d
        cmp ecx, eax
        ja cmm_LBB90_64
        mov dword[rbp - 96], ecx
        mov dword[rbp - 56], r9d
        mov qword[rbp - 72], rsi
        add r12, r13
        mov rdi, r12
        call _ZL6img_bePKh
        cmp eax, -1991225785
        jne cmm_LBB90_73
        lea rdi, [r12 + 16]
        call _ZL6img_bePKh
        cmp eax, r14d
        jne cmm_LBB90_77
        lea rdi, [r12 + 20]
        call _ZL6img_bePKh
        cmp eax, r15d
        jne cmm_LBB90_77
        imul r15d, r14d
        shl r15d, 6
        mov r13d, r15d
        or r13d, 32
        mov eax, dword[rbp - 56]
        cmp r13d, eax
        jbe cmm_LBB90_78
        mov rdi, r12
        mov esi, dword[rbp - 96]
        call _ZL12img_read_pngPKhj
        jmp cmm_LBB90_75
cmm_LBB90_73:
        mov eax, r15d
        imul eax, r14d
        shl eax, 6
        movzx r13d, word[r12 + 14]
        add r13d, eax
        mov eax, dword[rbp - 56]
        cmp r13d, eax
        jbe cmm_LBB90_78
        mov rdi, r12
        mov esi, dword[rbp - 96]
        xor edx, edx
        mov ecx, r14d
        mov r8d, r15d
        call _ZL7img_dibPKhjjjj
cmm_LBB90_75:
        mov r14, rax
        mov r15, qword[rbp - 64]
        test rax, rax
        mov rdi, qword[rbp - 72]
        mov eax, dword[rbp - 56]
        je cmm_LBB90_81
        call _ZL11img_destroym
        jmp cmm_LBB90_80
cmm_LBB90_77:
        mov r14, qword[rbp - 72]
        mov r13d, dword[rbp - 56]
        jmp cmm_LBB90_79
cmm_LBB90_78:
        mov r14, qword[rbp - 72]
        mov r13d, eax
cmm_LBB90_79:
        mov r15, qword[rbp - 64]
cmm_LBB90_80:
        mov rdx, qword[rbp - 48]
        mov edi, dword[rbp - 80]
        mov r8d, 256
        jmp cmm_LBB90_65
cmm_LBB90_81:
        mov r14, rdi
        mov r13d, eax
        jmp cmm_LBB90_80
cmm_LBB90_82:
        mov rsi, r15
        mov r15b, byte[r13 + 1]
        lea eax, [r15 - 53]
        cmp al, 1
        ja cmm_LBB90_53
        lea rax, [r13 + 2]
        mov qword[rbp - 728], rax
        cmp esi, 2
        je cmm_LBB90_1
        movzx eax, byte[rax]
        xor esi, esi
        cmp rax, 32
        ja cmm_LBB90_2
        mov rcx, 4294983168
        bt rcx, rax
        jae cmm_LBB90_2
        add r13, qword[rbp - 88]
        lea rbx, [rbp - 728]
        mov rdi, rbx
        mov rsi, r13
        call _ZL10img_numberRPKhS0_
        mov r14d, eax
        mov rdi, rbx
        mov rsi, r13
        call _ZL10img_numberRPKhS0_
        mov r12d, eax
        mov rdi, rbx
        mov rsi, r13
        call _ZL10img_numberRPKhS0_
        mov esi, r12d
        mov r12d, eax
        test r14d, r14d
        sete al
        test esi, esi
        sete cl
        or cl, al
        lea eax, [r12 - 256]
        cmp eax, -255
        setb al
        or al, cl
        jne cmm_LBB90_1
        mov edi, r14d
        xor eax, eax
        cmp r15b, 53
        setne al
        mov ecx, esi
        imul ecx, r14d
        lea rbx, [2*rax + 1]
        imul rcx, rbx
        mov r14, qword[rbp - 728]
        sub r13, r14
        cmp rcx, r13
        ja cmm_LBB90_1
        push 2
        pop rdx
        mov dword[rbp - 88], edi
        mov dword[rbp - 104], esi
        call _ZL10img_createjjj
        xor ecx, ecx
        test rax, rax
        je cmm_LBB90_1
        mov rsi, rax
        xor eax, eax
        cmp r15b, 53
        setne al
        mov qword[rbp - 64], rax
        mov eax, dword[rbp - 88]
        mov qword[rbp - 72], rsi
cmm_LBB90_90:
        cmp ecx, dword[rbp - 104]
        je cmm_LBB90_2
        mov r13, rcx
        xor r15d, r15d
cmm_LBB90_92:
        cmp eax, r15d
        je cmm_LBB90_97
        movzx eax, byte[r14]
        cmp r12d, eax
        jb cmm_LBB90_254
        mov rcx, qword[rbp - 64]
        movzx edi, byte[r14 + rcx]
        cmp r12d, edi
        jb cmm_LBB90_254
        movzx esi, byte[r14 + rbx - 1]
        cmp r12d, esi
        jb cmm_LBB90_254
        add r14, rbx
        imul eax, eax, 255
        xor edx, edx
        div r12d
        mov ecx, eax
        shl ecx, 16
        imul eax, edi, 255
        xor edx, edx
        div r12d
        shl eax, 8
        or ecx, eax
        imul eax, esi, 255
        xor edx, edx
        div r12d
        or ecx, eax
        mov rdi, qword[rbp - 72]
        mov esi, r15d
        mov edx, r13d
        call _ZL9img_storeP12libimg_imagejjj
        mov eax, dword[rbp - 88]
        inc r15d
        jmp cmm_LBB90_92
cmm_LBB90_97:
        mov rcx, r13
        inc ecx
        mov rsi, qword[rbp - 72]
        jmp cmm_LBB90_90
cmm_LBB90_98:
        cmp byte[r13 + 1], 77
        jne cmm_LBB90_1
        mov dword[rbp - 712], 1
        movzx eax, word[r13 + 2]
        rol ax, 8
        mov r14b, 1
        push 1
        pop r12
cmm_LBB90_100:
        cmp ax, 42
        jne cmm_LBB90_1
        lea rdi, [r13 + 4]
        mov esi, r12d
        call _ZN8kiv_tiffL10tiff_dwordEPKhi
        mov ecx, eax
        cmp r15d, eax
        setb dl
        mov rax, rbx
        sub rax, rcx
        cmp rax, 2
        setb sil
        or sil, dl
        jne cmm_LBB90_1
        cmp ecx, 8
        jb cmm_LBB90_1
        test r14b, r14b
        je cmm_LBB90_202
        movzx edx, word[r13 + rcx]
        rol dx, 8
        jmp cmm_LBB90_203
cmm_LBB90_105:
        test rsi, rsi
        jne cmm_LBB90_2
cmm_LBB90_106:
        cmp r15d, 18
        jb cmm_LBB90_110
        cmp byte[r13 + 1], 0
        jne cmm_LBB90_110
        movzx r14d, byte[r13 + 17]
        cmp r14d, 63
        ja cmm_LBB90_110
        movzx ebx, byte[r13]
        lea eax, [r15 - 18]
        cmp eax, ebx
        jae cmm_LBB90_149
cmm_LBB90_110:
        movzx eax, word[r13]
        test ax, ax
        jne cmm_LBB90_116
        lea rax, [rbp - 184]
        mov qword[rax], r13
        lea rcx, [rbp - 248]
        mov dword[rcx], r15d
        lea rdx, [rbp - 328]
        mov dword[rdx], 2
        lea r14, [rbp - 728]
        mov qword[r14], rdx
        mov qword[r14 + 8], rcx
        mov qword[r14 + 16], rax
        mov rdi, r14
        call _ZZL8img_wbmpPKhjENK3$_0clEv
        mov ebx, eax
        mov rdi, r14
        call _ZZL8img_wbmpPKhjENK3$_0clEv
        mov ecx, -65536
        lea edx, [rbx + rcx]
        mov esi, -65535
        cmp edx, esi
        setb dl
        add ecx, eax
        cmp ecx, esi
        setb cl
        or cl, dl
        jne cmm_LBB90_115
        lea ecx, [rbx + 7]
        shr ecx, 3
        imul ecx, eax
        mov edx, dword[rbp - 248]
        sub edx, dword[rbp - 328]
        cmp ecx, edx
        jne cmm_LBB90_115
        push 6
        pop rdx
        mov edi, ebx
        mov esi, eax
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB90_115
        mov rdi, qword[rax + 40]
        mov rbx, rax
        mov esi, dword[rbp - 328]
        mov edx, dword[rbp - 248]
        sub edx, esi
        add rsi, qword[rbp - 184]
        call _ZL6memmovmmj
        mov rsi, rbx
        jmp cmm_LBB90_2
cmm_LBB90_115:
        mov al, byte[r13]
cmm_LBB90_116:
        cmp al, 47
        mov rdx, qword[rbp - 88]
        ja cmm_LBB90_290
        movzx eax, al
        mov rcx, 140776143076864
        bt rcx, rax
        jae cmm_LBB90_290
        mov qword[rbp - 64], r15
        lea rcx, [rbp - 728]
        mov qword[rcx], r13
        mov qword[rbp - 104], r13
        lea rax, [rdx + r13]
        mov qword[rcx + 8], rax
        mov qword[rbp - 48], 0
        xor eax, eax
        xor r12d, r12d
        mov qword[rbp - 72], 0
cmm_LBB90_119:
        mov qword[rbp - 56], rax
        mov ecx, r12d
cmm_LBB90_120:
        mov r12d, ecx
cmm_LBB90_121:
        lea r15, [rbp - 728]
        mov rdi, r15
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        mov r14d, edx
        mov rdi, rax
        mov esi, edx
        lea rdx, [cmm_L_str_71]
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB90_136
        mov rdi, r15
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rdi, rax
        mov esi, edx
        lea rdx, [cmm_L_str_72]
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB90_289
        mov rdi, r15
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov r13, rax
        mov ebx, edx
        mov rdi, r15
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov r15, rax
        mov r14d, edx
        test r12d, r12d
        jne cmm_LBB90_132
        xor r12d, r12d
        cmp ebx, 7
        jb cmm_LBB90_121
        mov r12d, ebx
        lea rdi, [r12 + r13]
        add rdi, -6
        push 6
        pop rsi
        lea rdx, [cmm_L_str_73]
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        jne cmm_LBB90_129
        mov rdi, r13
        add rdi, r12
        cmp ebx, 7
        mov r12d, 0
        je cmm_LBB90_121
        add rdi, -7
        push 7
        pop rsi
        lea rdx, [cmm_L_str_74]
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB90_121
        push -7
        jmp cmm_LBB90_130
cmm_LBB90_129:
        push -6
cmm_LBB90_130:
        pop r12
        xor ecx, ecx
        mov qword[rbp - 72], r13
        add r12d, ebx
        je cmm_LBB90_120
cmm_LBB90_132:
        mov rdi, r13
        mov esi, ebx
        mov rdx, qword[rbp - 72]
        mov qword[rbp - 72], rdx
        mov ecx, r12d
        lea r8, [cmm_L_str_73]
        call _ZN7kiv_xbmL5fieldENS_9xbm_tokenES0_PKc
        test eax, eax
        jne cmm_LBB90_135
        mov rdi, r13
        mov esi, ebx
        mov rdx, qword[rbp - 72]
        mov ecx, r12d
        lea r8, [cmm_L_str_74]
        call _ZN7kiv_xbmL5fieldENS_9xbm_tokenES0_PKc
        mov ecx, r12d
        test eax, eax
        je cmm_LBB90_120
        mov rdi, r15
        mov esi, r14d
        mov edx, 8192
        call _ZN7kiv_xbmL6numberENS_9xbm_tokenEj
        mov qword[rbp - 48], rax
        mov rax, qword[rbp - 56]
        jmp cmm_LBB90_119
cmm_LBB90_135:
        mov rdi, r15
        mov esi, r14d
        mov edx, 8192
        call _ZN7kiv_xbmL6numberENS_9xbm_tokenEj
        jmp cmm_LBB90_119
cmm_LBB90_136:
        mov eax, 8192
        mov ecx, 8192
        sub ecx, dword[rbp - 56]
        sub eax, dword[rbp - 48]
        or eax, ecx
        cmp eax, 8191
        ja cmm_LBB90_289
        lea rdx, [cmm_L_str_75]
        mov rdi, rbx
        mov esi, r14d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB90_289
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        mov r15d, edx
        lea rdx, [cmm_L_str_76]
        mov rdi, rax
        mov esi, r15d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB90_140
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        mov r15d, edx
cmm_LBB90_140:
        lea rdx, [cmm_L_str_77]
        mov rdi, rbx
        mov esi, r15d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB90_142
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        mov r15d, edx
cmm_LBB90_142:
        lea rdx, [cmm_L_str_78]
        mov rdi, rbx
        mov esi, r15d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        mov r14d, eax
        test eax, eax
        jne cmm_LBB90_144
        lea rdx, [cmm_L_str_79]
        mov rdi, rbx
        mov esi, r15d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB90_289
cmm_LBB90_144:
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        lea r8, [cmm_L_str_80]
        mov rdi, rax
        mov esi, edx
        mov rdx, qword[rbp - 72]
        mov ecx, r12d
        call _ZN7kiv_xbmL5fieldENS_9xbm_tokenES0_PKc
        test eax, eax
        je cmm_LBB90_289
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        lea rcx, [cmm_L_str_81]
        mov rdi, rax
        mov esi, edx
        mov rdx, rcx
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB90_289
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        test edx, edx
        je cmm_LBB90_183
        mov r15d, edx
        movzx edi, byte[rbx]
        call _ZN7kiv_xbmL7is_nameEj
        test eax, eax
        je cmm_LBB90_184
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        mov r15d, edx
        jmp cmm_LBB90_184
cmm_LBB90_149:
        movzx r12d, byte[r13 + 2]
        cmp r12d, 11
        ja cmm_LBB90_110
        mov eax, 3084
        bt eax, r12d
        jae cmm_LBB90_110
        mov eax, r12d
        and al, -9
        movzx ecx, word[r13 + 12]
        mov dword[rbp - 56], ecx
        movzx ecx, word[r13 + 14]
        mov dword[rbp - 48], ecx
        movzx ecx, byte[r13 + 16]
        mov byte[rbp - 80], al
        cmp al, 3
        mov dword[rbp - 112], ecx
        jne cmm_LBB90_154
        cmp ecx, 8
        mov eax, ecx
        je cmm_LBB90_156
        cmp eax, 16
        jne cmm_LBB90_110
        jmp cmm_LBB90_156
cmm_LBB90_154:
        cmp ecx, 32
        ja cmm_LBB90_110
        mov eax, dword[rbp - 112]
        mov rcx, 4311810048
        bt rcx, rax
        mov eax, dword[rbp - 112]
        jae cmm_LBB90_110
cmm_LBB90_156:
        mov ecx, r14d
        and ecx, 15
        mov dword[rbp - 120], ecx
        je cmm_LBB90_160
        cmp byte[rbp - 80], 3
        setne cl
        cmp eax, 16
        sete dl
        push 1
        pop rax
        test cl, dl
        jne cmm_LBB90_159
        mov al, byte[rbp - 80]
        xor al, 3
        mov edx, dword[rbp - 112]
        cmp dl, 32
        sete cl
        xor dl, 16
        or dl, al
        sete al
        or al, cl
        movzx eax, al
        shl eax, 3
cmm_LBB90_159:
        cmp dword[rbp - 120], eax
        jne cmm_LBB90_110
cmm_LBB90_160:
        mov eax, dword[rbp - 48]
        imul eax, dword[rbp - 56]
        mov qword[rbp - 144], rax
        add eax, -16777216
        cmp eax, -16777215
        mov eax, dword[rbp - 112]
        jb cmm_LBB90_110
        shr eax, 3
        mov dword[rbp - 96], eax
        cmp r12b, 9
        ja cmm_LBB90_163
        mov rax, qword[rbp - 144]
        imul eax, dword[rbp - 96]
        mov rcx, qword[rbp - 88]
        sub rcx, rbx
        add rcx, -18
        cmp rcx, rax
        jb cmm_LBB90_110
cmm_LBB90_163:
        push 3
        pop rdx
        mov edi, dword[rbp - 56]
        mov esi, dword[rbp - 48]
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB90_110
        mov rsi, rax
        mov qword[rbp - 64], r15
        mov rax, qword[rbp - 88]
        add rax, r13
        mov qword[rbp - 192], rax
        mov qword[rbp - 104], r13
        lea r15, [rbx + r13]
        add r15, 18
        xor r13d, r13d
        mov qword[rbp - 72], rsi
        mov dword[rbp - 168], r12d
cmm_LBB90_165:
        mov rax, qword[rbp - 144]
        sub eax, r13d
        jbe cmm_LBB90_268
        cmp r15, qword[rbp - 192]
        jae cmm_LBB90_268
        xor ecx, ecx
        cmp r12b, 10
        jb cmm_LBB90_169
        movzx ecx, byte[r15]
        inc r15
cmm_LBB90_169:
        mov ebx, ecx
        and ebx, 127
        inc ebx
        cmp r12b, 10
        cmovb ebx, dword[rbp - 144]
        cmp ebx, eax
        ja cmm_LBB90_268
        cmp ecx, 128
        push 1
        pop rax
        mov edx, eax
        cmovb edx, ebx
        imul edx, dword[rbp - 96]
        mov rax, qword[rbp - 192]
        sub rax, r15
        mov qword[rbp - 224], rdx
        cmp rax, rdx
        jb cmm_LBB90_268
        xor r12d, r12d
        mov dword[rbp - 128], ecx
cmm_LBB90_172:
        sub ebx, 1
        jb cmm_LBB90_182
        cmp ecx, 128
        mov ecx, 0
        cmovb ecx, r12d
        cmp byte[rbp - 80], 3
        jne cmm_LBB90_176
        movzx eax, byte[r15 + rcx]
        imul edi, eax, 65793
        cmp dword[rbp - 120], 0
        je cmm_LBB90_180
        movzx ecx, byte[r15 + rcx + 1]
        jmp cmm_LBB90_181
cmm_LBB90_176:
        movzx eax, word[r15 + rcx]
        cmp dword[rbp - 112], 16
        jne cmm_LBB90_178
        mov ecx, eax
        shl ecx, 9
        and ecx, 16252928
        mov edx, eax
        shl edx, 4
        and edx, 458752
        mov esi, eax
        shl esi, 6
        and esi, 63488
        mov edi, eax
        and edi, 896
        mov r8d, eax
        and r8d, 31
        mov r9d, r8d
        shr r9d, 2
        lea r8d, [r9 + 8*r8]
        lea edi, [r8 + 2*rdi]
        or edi, esi
        or edi, edx
        or edi, ecx
        test ax, ax
        mov ecx, 255
        mov eax, 0
        cmovns ecx, eax
        cmp dword[rbp - 120], 0
        mov eax, 255
        cmove ecx, eax
        jmp cmm_LBB90_181
cmm_LBB90_178:
        movzx edi, byte[r15 + rcx + 2]
        shl edi, 16
        or edi, eax
        cmp dword[rbp - 120], 0
        je cmm_LBB90_180
        movzx ecx, byte[r15 + rcx + 3]
        jmp cmm_LBB90_181
cmm_LBB90_180:
        mov ecx, 255
cmm_LBB90_181:
        mov eax, r13d
        xor edx, edx
        mov r8d, dword[rbp - 56]
        div r8d
        mov esi, edx
        not esi
        add esi, r8d
        test r14b, 16
        cmove esi, edx
        mov edx, eax
        not edx
        add edx, dword[rbp - 48]
        cmp r14b, 32
        cmovae edx, eax
        shl ecx, 24
        or ecx, edi
        mov rdi, qword[rbp - 72]
        call _ZL9img_storeP12libimg_imagejjj
        inc r13d
        add r12d, dword[rbp - 96]
        mov ecx, dword[rbp - 128]
        jmp cmm_LBB90_172
cmm_LBB90_182:
        add r15, qword[rbp - 224]
        mov rsi, qword[rbp - 72]
        mov r12d, dword[rbp - 168]
        jmp cmm_LBB90_165
cmm_LBB90_183:
        xor r15d, r15d
cmm_LBB90_184:
        lea rdx, [cmm_L_str_82]
        mov rdi, rbx
        mov esi, r15d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB90_289
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        lea rcx, [cmm_L_str_83]
        mov rdi, rax
        mov esi, edx
        mov rdx, rcx
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB90_289
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        lea rcx, [cmm_L_str_84]
        mov rdi, rax
        mov esi, edx
        mov rdx, rcx
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB90_289
        mov rax, qword[rbp - 728]
        mov rcx, qword[rbp - 720]
        mov qword[rbp - 176], rcx
        mov qword[rbp - 184], rax
        push 3
        pop rdx
        mov r12, qword[rbp - 56]
        mov edi, r12d
        mov r15, qword[rbp - 48]
        mov esi, r15d
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB90_289
        lea r14d, [8*r14 + 8]
        mov r13, qword[rax + 40]
        mov rdx, qword[rbp - 184]
        mov rcx, qword[rbp - 176]
        lea rsi, [rbp - 728]
        mov qword[rsi + 8], rcx
        mov qword[rsi], rdx
        mov ecx, r14d
        push -1
        pop rdx
        shl edx, cl
        not edx
        mov dword[rbp - 80], edx
        mov ebx, r12d
        mov edx, r15d
        lea rcx, [4*rbx]
        mov qword[rbp - 144], rcx
        xor esi, esi
        mov r15d, 16777215
        mov qword[rbp - 192], r13
        mov rcx, r12
        mov qword[rbp - 72], rax
        mov qword[rbp - 96], rdx
cmm_LBB90_189:
        cmp rsi, rdx
        je cmm_LBB90_282
        inc rsi
        mov qword[rbp - 128], rsi
        xor r12d, r12d
cmm_LBB90_191:
        cmp r12d, ecx
        jae cmm_LBB90_201
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rdi, rax
        mov esi, edx
        mov edx, dword[rbp - 80]
        call _ZN7kiv_xbmL6numberENS_9xbm_tokenEj
        cmp eax, dword[rbp - 80]
        ja cmm_LBB90_288
        mov r12d, r12d
        xor ecx, ecx
cmm_LBB90_194:
        cmp ecx, r14d
        jae cmm_LBB90_197
        cmp r12, rbx
        jae cmm_LBB90_197
        bt eax, ecx
        mov edx, 0
        cmovae edx, r15d
        mov dword[r13 + 4*r12], edx
        inc ecx
        inc r12
        jmp cmm_LBB90_194
cmm_LBB90_197:
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rdi, rax
        mov r8d, edx
        mov rax, qword[rbp - 128]
        cmp rax, qword[rbp - 96]
        jb cmm_LBB90_199
        cmp r12, rbx
        jae cmm_LBB90_200
cmm_LBB90_199:
        mov qword[rbp - 120], rdi
        mov rdi, qword[rbp - 120]
        mov esi, r8d
        lea rdx, [cmm_L_str_7]
        mov dword[rbp - 112], r8d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        mov r8d, dword[rbp - 112]
        mov rdi, qword[rbp - 120]
        test eax, eax
        je cmm_LBB90_288
cmm_LBB90_200:
        mov rcx, qword[rbp - 56]
        mov rdx, qword[rbp - 96]
        jmp cmm_LBB90_191
cmm_LBB90_201:
        add r13, qword[rbp - 144]
        mov rsi, qword[rbp - 128]
        jmp cmm_LBB90_189
cmm_LBB90_202:
        movzx edx, word[r13 + rcx]
cmm_LBB90_203:
        movzx esi, dx
        imul rdx, rsi, 12
        add rdx, 6
        cmp rdx, rax
        ja cmm_LBB90_1
        lea rdi, [rcx + r13]
        add rdi, 10
        mov qword[rbp - 80], r14
        mov qword[rbp - 104], r13
        mov qword[rbp - 64], r15
        mov qword[rbp - 88], rbx
        mov qword[rbp - 48], r12
cmm_LBB90_205:
        sub esi, 1
        jb cmm_LBB90_255
        test r14b, r14b
        je cmm_LBB90_208
        movzx eax, word[rdi - 8]
        rol ax, 8
        jmp cmm_LBB90_209
cmm_LBB90_208:
        movzx eax, word[rdi - 8]
cmm_LBB90_209:
        cmp ax, 256
        je cmm_LBB90_232
        movzx eax, ax
        cmp eax, 339
        je cmm_LBB90_226
        cmp eax, 258
        je cmm_LBB90_238
        cmp eax, 259
        je cmm_LBB90_229
        cmp eax, 262
        je cmm_LBB90_227
        cmp eax, 266
        je cmm_LBB90_228
        cmp eax, 273
        je cmm_LBB90_240
        cmp eax, 274
        je cmm_LBB90_239
        cmp eax, 277
        je cmm_LBB90_231
        cmp eax, 278
        je cmm_LBB90_237
        cmp eax, 279
        je cmm_LBB90_235
        cmp eax, 284
        je cmm_LBB90_236
        cmp eax, 317
        je cmm_LBB90_234
        cmp eax, 320
        je cmm_LBB90_230
        cmp eax, 338
        je cmm_LBB90_233
        cmp eax, 257
        jne cmm_LBB90_253
        push 1
        jmp cmm_LBB90_241
cmm_LBB90_226:
        push 15
        jmp cmm_LBB90_241
cmm_LBB90_227:
        push 4
        jmp cmm_LBB90_241
cmm_LBB90_228:
        push 5
        jmp cmm_LBB90_241
cmm_LBB90_229:
        push 3
        jmp cmm_LBB90_241
cmm_LBB90_230:
        push 13
        jmp cmm_LBB90_241
cmm_LBB90_231:
        push 8
        jmp cmm_LBB90_241
cmm_LBB90_232:
        xor ebx, ebx
        jmp cmm_LBB90_242
cmm_LBB90_233:
        push 14
        jmp cmm_LBB90_241
cmm_LBB90_234:
        push 12
        jmp cmm_LBB90_241
cmm_LBB90_235:
        push 10
        jmp cmm_LBB90_241
cmm_LBB90_236:
        push 11
        jmp cmm_LBB90_241
cmm_LBB90_237:
        push 9
        jmp cmm_LBB90_241
cmm_LBB90_238:
        push 2
        jmp cmm_LBB90_241
cmm_LBB90_239:
        push 7
        jmp cmm_LBB90_241
cmm_LBB90_240:
        push 6
cmm_LBB90_241:
        pop rbx
cmm_LBB90_242:
        test r14b, r14b
        mov qword[rbp - 56], rsi
        je cmm_LBB90_244
        movzx r15d, word[rdi - 6]
        rol r15w, 8
        jmp cmm_LBB90_245
cmm_LBB90_244:
        movzx r15d, word[rdi - 6]
cmm_LBB90_245:
        mov qword[rbp - 72], rdi
        add rdi, -4
        mov esi, r12d
        call _ZN8kiv_tiffL10tiff_dwordEPKhi
        mov r14d, eax
        lea eax, [r15 - 5]
        cmp ax, -2
        jb cmm_LBB90_1
        test r14d, r14d
        je cmm_LBB90_1
        shl ebx, 4
        lea rax, [rbp - 704]
        cmp qword[rax + rbx], 0
        mov esi, 0
        jne cmm_LBB90_2
        xor r12d, r12d
        cmp r15w, 3
        sete al
        setne r15b
        mov r13d, r14d
        mov cl, 2
        sub cl, al
        shl r13, cl
        mov rdi, qword[rbp - 72]
        mov rax, rdi
        cmp r13, 5
        jb cmm_LBB90_252
        mov rsi, qword[rbp - 48]
        call _ZN8kiv_tiffL10tiff_dwordEPKhi
        cmp dword[rbp - 64], eax
        jb cmm_LBB90_1
        mov eax, eax
        mov rcx, qword[rbp - 88]
        sub rcx, rax
        mov esi, 0
        cmp r13, rcx
        ja cmm_LBB90_2
        add rax, qword[rbp - 104]
        mov rdi, qword[rbp - 72]
cmm_LBB90_252:
        lea rcx, [rbp - 704]
        add rbx, rcx
        mov r12b, r15b
        lea ecx, [2*r12 + 2]
        mov qword[rbx], rax
        mov dword[rbx + 8], r14d
        mov dword[rbx + 12], ecx
        mov r12, qword[rbp - 48]
        mov r14, qword[rbp - 80]
        mov rsi, qword[rbp - 56]
cmm_LBB90_253:
        add rdi, 12
        jmp cmm_LBB90_205
cmm_LBB90_254:
        mov rdi, qword[rbp - 72]
        call _ZL11img_destroym
        jmp cmm_LBB90_1
cmm_LBB90_255:
        lea r15, [rbp - 728]
        mov rdi, r15
        xor esi, esi
        xor edx, edx
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov r12d, eax
        mov dword[r15 + 280], eax
        push 1
        pop r13
        mov rdi, r15
        mov esi, r13d
        xor edx, edx
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov ebx, eax
        mov dword[r15 + 284], eax
        push 8
        pop rsi
        mov rdi, r15
        mov edx, r13d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov qword[rbp - 104], rax
        mov dword[r15 + 308], eax
        push 4
        pop rsi
        push -1
        pop rdx
        mov rdi, r15
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov dword[rbp - 88], eax
        mov dword[r15 + 296], eax
        push 3
        pop rsi
        mov rdi, r15
        mov edx, r13d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov dword[rbp - 48], eax
        mov dword[r15 + 292], eax
        push 11
        pop rsi
        mov rdi, r15
        mov edx, r13d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov qword[rbp - 64], rax
        mov dword[r15 + 316], eax
        push 5
        pop rsi
        mov rdi, r15
        mov edx, r13d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov dword[rbp - 56], eax
        mov dword[r15 + 300], eax
        push 12
        pop rsi
        mov rdi, r15
        mov edx, r13d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov qword[rbp - 80], rax
        mov dword[r15 + 320], eax
        push 7
        pop rsi
        mov rdi, r15
        mov edx, r13d
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov qword[rbp - 72], rax
        mov dword[r15 + 304], eax
        push 9
        pop rsi
        mov rdi, r15
        mov edx, ebx
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov r14d, eax
        mov dword[r15 + 312], eax
        push 14
        pop rsi
        mov rdi, r15
        xor edx, edx
        call _ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj
        mov dword[r15 + 324], eax
        test r12d, r12d
        je cmm_LBB90_1
        cmp r12d, 65536
        setae sil
        lea ecx, [rbx - 65536]
        cmp ecx, -65535
        setb cl
        mov edx, ebx
        imul edx, r12d
        cmp edx, 16777216
        setae dl
        or cl, sil
        test r14d, r14d
        sete sil
        or sil, cl
        or sil, dl
        jne cmm_LBB90_1
        mov dword[rbp - 96], r14d
        mov qword[rbp - 120], rbx
        mov dword[rbp - 128], r12d
        xor esi, esi
        cmp dword[rbp - 88], 3
        ja cmm_LBB90_2
        cmp dword[rbp - 552], 1
        ja cmm_LBB90_2
        mov dword[rbp - 112], eax
        mov rax, qword[rbp - 64]
        add eax, -3
        xor esi, esi
        cmp eax, -2
        jb cmm_LBB90_2
        mov rax, qword[rbp - 72]
        add eax, -9
        cmp eax, -8
        jb cmm_LBB90_1
        mov rax, qword[rbp - 104]
        add eax, -5
        cmp eax, -4
        jb cmm_LBB90_1
        cmp dword[rbp - 112], 2
        mov esi, 0
        ja cmm_LBB90_2
        cmp dword[rbp - 56], 1
        jne cmm_LBB90_313
        mov rax, qword[rbp - 80]
        dec eax
        cmp eax, 1
        ja cmm_LBB90_1
        cmp dword[rbp - 48], 5
        ja cmm_LBB90_267
        push 38
        pop rax
        mov ecx, dword[rbp - 48]
        bt eax, ecx
        jb cmm_LBB90_314
cmm_LBB90_267:
        cmp dword[rbp - 48], 32773
        jne cmm_LBB90_1
        jmp cmm_LBB90_314
cmm_LBB90_268:
        cmp dword[rbp - 144], r13d
        je cmm_LBB90_2
        mov rdi, rsi
        call _ZL11img_destroym
        mov r13, qword[rbp - 104]
        mov r15, qword[rbp - 64]
        jmp cmm_LBB90_110
cmm_LBB90_270:
        cmp byte[rbx], 118
        jne cmm_LBB90_1
        cmp byte[r13 + 10], 48
        jne cmm_LBB90_1
        cmp byte[r13 + 11], 48
        jne cmm_LBB90_1
        movzx r12d, byte[r13 + 12]
        lea eax, [r12 - 49]
        cmp al, 2
        ja cmm_LBB90_1
        add r12d, -48
        jmp cmm_LBB90_21
cmm_LBB90_275:
        mov ecx, dword[rbp - 120]
        mov dword[rbp - 672], ecx
        mov rax, qword[rbp - 96]
        mov qword[rbp - 712], rax
        mov eax, dword[rbp - 80]
        mov dword[rbp - 680], eax
        test ecx, ecx
        sete al
        test byte[rbp - 48], al
        jne cmm_LBB90_1
        mov rbx, qword[rbp - 184]
        mov r15, qword[rbp - 176]
        mov qword[rbp - 720], rbx
        sub r15, rbx
        xor r14d, r14d
        mov qword[rbp - 224], rbx
cmm_LBB90_277:
        cmp r15, 4
        jb cmm_LBB90_1
        test rbx, rbx
        je cmm_LBB90_1
        mov rdi, rbx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        test eax, eax
        je cmm_LBB90_320
        cmp dword[rbp - 64], eax
        jbe cmm_LBB90_1
        add rbx, 4
        add r15, -4
        cmp r14d, 254
        lea r14, [r14 + 1]
        ja cmm_LBB90_1
        jmp cmm_LBB90_277
cmm_LBB90_282:
        lea rdx, [cmm_L_str_7]
        mov rbx, rdi
        mov r14d, r8d
        mov esi, r8d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB90_284
        lea rdi, [rbp - 728]
        call _ZN7kiv_xbmL4nextEPNS_9xbm_inputE
        mov rbx, rax
        mov r14d, edx
cmm_LBB90_284:
        lea rdx, [cmm_L_str_85]
        mov rdi, rbx
        mov esi, r14d
        call _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
        test eax, eax
        je cmm_LBB90_288
        mov rcx, qword[rbp - 56]
        imul ecx, dword[rbp - 48]
        xor eax, eax
        mov rdx, qword[rbp - 192]
cmm_LBB90_286:
        cmp rcx, rax
        je cmm_LBB90_506
        mov byte[rdx + 4*rax + 3], -1
        inc rax
        jmp cmm_LBB90_286
cmm_LBB90_288:
        mov rdi, qword[rbp - 72]
        call _ZL11img_destroym
cmm_LBB90_289:
        mov r13, qword[rbp - 104]
        mov r15, qword[rbp - 64]
        mov rdx, qword[rbp - 88]
cmm_LBB90_290:
        cmp r15d, 6929
        je cmm_LBB90_292
        cmp r15d, 6912
        jne cmm_LBB90_1
cmm_LBB90_292:
        push 2
        pop rax
        lea rcx, [rdx + r13]
        lea rbx, [rdx + r13]
        add rbx, -6912
        mov rdx, -768
        push 1
        pop r15
        push 32
        pop rsi
        mov dword[rbp - 64], esi
cmm_LBB90_293:
        xor r14d, r14d
        test rdx, rdx
        je cmm_LBB90_296
        cmp byte[rcx + rdx], 0
        lea rdx, [rdx + 1]
        jns cmm_LBB90_293
        mov r15d, eax
        jmp cmm_LBB90_297
cmm_LBB90_296:
        mov dword[rbp - 64], 0
cmm_LBB90_297:
        lea eax, [r15 - 1]
        mov dword[rbp - 72], eax
        mov qword[rbp - 88], 0
        mov qword[rbp - 104], r15
cmm_LBB90_298:
        cmp r14d, r15d
        je cmm_LBB90_310
        mov edi, 256
        mov esi, 192
        push 3
        pop rdx
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB90_311
        test r14d, r14d
        je cmm_LBB90_302
        mov rcx, qword[rbp - 88]
        mov qword[rcx + 16], rax
        mov qword[rax + 24], rcx
        jmp cmm_LBB90_303
cmm_LBB90_302:
        mov qword[rbp - 88], rax
cmm_LBB90_303:
        mov ecx, dword[rbp - 72]
        mov dword[rax + 64], ecx
        mov ecx, dword[rbp - 64]
        mov dword[rax + 68], ecx
        mov r15, qword[rax + 40]
        mov r13, r15
        xor r12d, r12d
cmm_LBB90_304:
        cmp r12, 192
        je cmm_LBB90_306
        mov rdi, r13
        mov rsi, rbx
        mov edx, r12d
        mov ecx, r14d
        call cmm_spectrum_row
        inc r12
        add r13, 1024
        jmp cmm_LBB90_304
cmm_LBB90_306:
        xor eax, eax
cmm_LBB90_307:
        cmp rax, 49152
        je cmm_LBB90_309
        mov byte[r15 + 4*rax + 3], -1
        inc rax
        jmp cmm_LBB90_307
cmm_LBB90_309:
        inc r14d
        mov r15, qword[rbp - 104]
        jmp cmm_LBB90_298
cmm_LBB90_310:
        mov r14d, r15d
        mov rbx, qword[rbp - 88]
        jmp cmm_LBB90_312
cmm_LBB90_311:
        mov rbx, qword[rbp - 88]
        mov rdi, rbx
        call _ZL11img_destroym
cmm_LBB90_312:
        xor esi, esi
        cmp r14d, r15d
        cmovae rsi, rbx
        jmp cmm_LBB90_2
cmm_LBB90_313:
        mov eax, dword[rbp - 48]
        xor eax, 2
        mov ecx, dword[rbp - 56]
        xor ecx, 2
        or ecx, eax
        sete al
        mov rcx, qword[rbp - 80]
        dec ecx
        cmp ecx, 2
        setb cl
        test al, cl
        je cmm_LBB90_1
cmm_LBB90_314:
        mov ebx, dword[rbp - 664]
        mov r12d, r13d
        test ebx, ebx
        je cmm_LBB90_317
        cmp ebx, dword[rbp - 104]
        jne cmm_LBB90_1
        lea rdi, [rbp - 728]
        push 2
        pop rsi
        xor edx, edx
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        mov r12d, eax
cmm_LBB90_317:
        lea r14, [rbp - 728]
        mov dword[r14 + 288], r12d
        push 2
        pop r15
cmm_LBB90_318:
        cmp r13d, ebx
        jae cmm_LBB90_324
        mov rdi, r14
        mov esi, r15d
        mov edx, r13d
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        inc r13d
        cmp eax, r12d
        jne cmm_LBB90_1
        jmp cmm_LBB90_318
cmm_LBB90_320:
        mov dword[rbp - 676], r14d
        add r15, -4
        add rbx, 4
cmm_LBB90_321:
        sub r15, 4
        jb cmm_LBB90_1
        mov rdi, rbx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        test eax, eax
        je cmm_LBB90_328
        add rbx, 4
        cmp dword[rbp - 64], eax
        jbe cmm_LBB90_1
        jmp cmm_LBB90_321
cmm_LBB90_324:
        mov ebx, dword[rbp - 456]
        test ebx, ebx
        setne al
        cmp ebx, dword[rbp - 104]
        setne cl
        test al, cl
        jne cmm_LBB90_1
        lea r14, [rbp - 728]
        push 15
        pop r15
        xor r13d, r13d
cmm_LBB90_326:
        cmp ebx, r13d
        je cmm_LBB90_333
        mov rdi, r14
        mov esi, r15d
        mov edx, r13d
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        inc r13d
        cmp eax, 1
        jne cmm_LBB90_1
        jmp cmm_LBB90_326
cmm_LBB90_328:
        mov edi, 20480
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 264], rax
        test rax, rax
        je cmm_LBB90_1
        push 3
        pop rdx
        mov edi, dword[rbp - 128]
        mov rsi, qword[rbp - 112]
        call _ZL10img_createjjj
        mov qword[rbp - 72], rax
        test rax, rax
        je cmm_LBB90_503
        mov rax, qword[rbp - 72]
        mov rax, qword[rax + 40]
        mov qword[rbp - 144], rax
        mov ecx, dword[rbp - 128]
        mov eax, dword[rbp - 112]
        mov qword[rbp - 808], rax
        mov qword[rbp - 160], rcx
        imul rax, rcx
        xor ecx, ecx
        mov rdx, qword[rbp - 144]
cmm_LBB90_331:
        cmp rax, rcx
        je cmm_LBB90_340
        and dword[rdx + 4*rcx], 0
        inc rcx
        jmp cmm_LBB90_331
cmm_LBB90_333:
        cmp r12d, 16
        ja cmm_LBB90_1
        mov eax, 65814
        bt eax, r12d
        mov esi, 0
        jae cmm_LBB90_2
        cmp dword[rbp - 48], 2
        jne cmm_LBB90_507
        cmp dword[rbp - 80], 1
        jne cmm_LBB90_1
        cmp dword[rbp - 104], 1
        jne cmm_LBB90_1
        cmp dword[rbp - 88], 1
        ja cmm_LBB90_1
        cmp r12d, 1
        mov esi, 0
        mov rdi, qword[rbp - 104]
        jne cmm_LBB90_2
        jmp cmm_LBB90_515
cmm_LBB90_340:
        mov rax, qword[rbp - 264]
        add rax, 16384
        mov qword[rbp - 792], rax
        mov eax, 536870880
        mov qword[rbp - 800], rax
        push 1
        pop rax
        mov dword[rbp - 112], eax
        mov qword[rbp - 384], r14
cmm_LBB90_341:
        sub qword[rbp - 384], 1
        jb cmm_LBB90_504
        lea edi, [4*r14 - 4]
        add rdi, qword[rbp - 224]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, 26
        jb cmm_LBB90_502
        cmp dword[rbp - 64], eax
        jbe cmm_LBB90_502
        mov ebx, eax
        mov rax, qword[rbp - 192]
        mov qword[rbp - 176], rax
        mov rax, qword[rbp - 88]
        sub eax, ebx
        cmp eax, 12
        jb cmm_LBB90_502
        mov r14, qword[rbp - 104]
        lea rdi, [r14 + rbx]
        lea rax, [r14 + rbx]
        add rax, 12
        mov qword[rbp - 184], rax
        mov qword[rbp - 248], rdi
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov r15d, eax
        lea rdi, [r14 + rbx]
        add rdi, 4
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov dword[rbp - 148], eax
        lea rdi, [r14 + rbx]
        add rdi, 8
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov qword[rbp - 216], rax
        mov dword[rbp - 132], r15d
        test r15d, r15d
        je cmm_LBB90_502
        cmp dword[rbp - 148], 0
        je cmm_LBB90_502
        mov rax, qword[rbp - 216]
        shr eax, 1
        cmp eax, dword[rbp - 56]
        jne cmm_LBB90_502
        lea rdi, [rbp - 184]
        call _ZN7kiv_xcfL10xcf_stringEPNS_6CursorE
        test eax, eax
        je cmm_LBB90_502
        mov eax, dword[rbp - 148]
        mov dword[rbp - 200], eax
        mov dword[rbp - 228], 255
        mov dword[rbp - 128], 0
        mov dword[rbp - 80], 0
        xor ecx, ecx
        push 1
        pop rsi
        mov edx, esi
        xor edi, edi
        xor r8d, r8d
cmm_LBB90_350:
        mov r12d, r8d
        mov eax, edi
        mov qword[rbp - 48], rax
        mov ebx, esi
        mov r13d, edx
        mov r15d, ecx
        lea rdi, [rbp - 184]
        lea rsi, [rbp - 328]
        lea rdx, [rbp - 280]
        lea rcx, [rbp - 248]
        xor r8d, r8d
        call _ZN7kiv_xcfL12xcf_propertyEPNS_6CursorEPjS2_PPKhi
        test eax, eax
        je cmm_LBB90_502
        mov r14d, dword[rbp - 328]
        cmp r14d, 29
        ja cmm_LBB90_364
        mov eax, 10688
        bt eax, r14d
        jae cmm_LBB90_360
        cmp dword[rbp - 280], 4
        jne cmm_LBB90_502
        mov rdi, qword[rbp - 248]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov ecx, eax
        mov edx, r13d
        mov esi, ebx
        mov rdi, qword[rbp - 48]
        mov r8d, r12d
        cmp r14d, 13
        je cmm_LBB90_350
        mov ecx, r15d
        mov edx, r13d
        mov esi, ebx
        mov edi, eax
        mov r8d, eax
        cmp r14d, 7
        je cmm_LBB90_350
        mov ecx, r15d
        mov edx, r13d
        mov esi, eax
        mov rdi, qword[rbp - 48]
        mov r8d, r12d
        cmp r14d, 8
        je cmm_LBB90_350
        mov ecx, r15d
        mov edx, eax
        mov esi, ebx
        mov rdi, qword[rbp - 48]
        mov r8d, r12d
        cmp r14d, 11
        je cmm_LBB90_350
        mov ecx, r15d
        mov edx, r13d
        mov esi, ebx
        mov rdi, qword[rbp - 48]
        mov r8d, r12d
        cmp r14d, 6
        jne cmm_LBB90_350
        mov ecx, r15d
        mov edx, r13d
        mov esi, ebx
        mov rdi, qword[rbp - 48]
        mov dword[rbp - 228], eax
        mov r8d, r12d
        jmp cmm_LBB90_350
cmm_LBB90_360:
        cmp r14d, 15
        jne cmm_LBB90_363
        cmp dword[rbp - 280], 8
        jne cmm_LBB90_502
        mov r14, qword[rbp - 248]
        mov rdi, r14
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov dword[rbp - 80], eax
        add r14, 4
        mov rdi, r14
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov dword[rbp - 128], eax
        mov ecx, r15d
        mov edx, r13d
        mov esi, ebx
        mov rax, qword[rbp - 48]
        mov edi, eax
        mov r8d, r12d
        jmp cmm_LBB90_350
cmm_LBB90_363:
        mov eax, 536870944
        bt eax, r14d
        jb cmm_LBB90_502
cmm_LBB90_364:
        mov ecx, r15d
        mov edx, r13d
        mov esi, ebx
        mov rax, qword[rbp - 48]
        mov edi, eax
        mov r8d, r12d
        test r14d, r14d
        jne cmm_LBB90_350
        mov r14, qword[rbp - 184]
        test r14, r14
        je cmm_LBB90_502
        mov rax, qword[rbp - 176]
        sub rax, r14
        cmp rax, 8
        jb cmm_LBB90_502
        cmp dword[rbp - 228], 255
        ja cmm_LBB90_502
        cmp r12d, 21
        ja cmm_LBB90_502
        mov rdi, r14
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov dword[rbp - 288], eax
        add r14, 4
        mov rdi, r14
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        test ebx, ebx
        je cmm_LBB90_501
        mov r14d, eax
        mov eax, dword[rbp - 148]
        or eax, dword[rbp - 132]
        cmp eax, 65535
        ja cmm_LBB90_502
        mov ecx, dword[rbp - 132]
        mov eax, dword[rbp - 148]
        imul rax, rcx
        cmp rax, 16777215
        ja cmm_LBB90_502
        sub qword[rbp - 800], rax
        jb cmm_LBB90_502
        cmp dword[rbp - 56], 2
        sete al
        cmp dword[rbp - 112], 0
        setne cl
        or cl, al
        je cmm_LBB90_375
        cmp dword[rbp - 48], 2
        ja cmm_LBB90_377
        jmp cmm_LBB90_378
cmm_LBB90_375:
        cmp dword[rbp - 56], 1
        jne cmm_LBB90_378
        mov rax, qword[rbp - 48]
        add eax, -11
        cmp eax, 4
        jae cmm_LBB90_378
cmm_LBB90_377:
        mov qword[rbp - 48], 0
        jmp cmm_LBB90_379
cmm_LBB90_378:
        cmp dword[rbp - 48], 2
        je cmm_LBB90_502
cmm_LBB90_379:
        xor ebx, ebx
        mov rax, qword[rbp - 216]
        cmp eax, 2
        setb bl
        and eax, 1
        mov qword[rbp - 216], rax
        lea r8d, [rax + 2*rbx]
        inc r8d
        lea rdi, [rbp - 728]
        mov esi, dword[rbp - 288]
        mov edx, dword[rbp - 132]
        mov ecx, dword[rbp - 200]
        mov dword[rbp - 292], r8d
        lea r9, [rbp - 248]
        call _ZN7kiv_xcfL14xcf_read_levelEPKNS_3XcfEjjjjPNS_5LevelE
        test eax, eax
        je cmm_LBB90_502
        test r14d, r14d
        je cmm_LBB90_393
        test r15d, r15d
        setne al
        mov dword[rbp - 204], eax
        or r13d, r15d
        je cmm_LBB90_393
        cmp r14d, 26
        jb cmm_LBB90_502
        cmp dword[rbp - 64], r14d
        jbe cmm_LBB90_502
        mov rax, qword[rbp - 192]
        mov qword[rbp - 176], rax
        mov rax, qword[rbp - 88]
        sub eax, r14d
        cmp eax, 8
        jb cmm_LBB90_502
        mov r14d, r14d
        add r14, qword[rbp - 104]
        lea rax, [r14 + 8]
        mov qword[rbp - 184], rax
        mov rdi, r14
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, dword[rbp - 132]
        jne cmm_LBB90_502
        add r14, 4
        mov rdi, r14
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, dword[rbp - 148]
        jne cmm_LBB90_502
        lea rdi, [rbp - 184]
        call _ZN7kiv_xcfL10xcf_stringEPNS_6CursorE
        test eax, eax
        je cmm_LBB90_502
cmm_LBB90_388:
        lea rdi, [rbp - 184]
        lea rsi, [rbp - 368]
        lea rdx, [rbp - 828]
        lea rcx, [rbp - 280]
        xor r8d, r8d
        call _ZN7kiv_xcfL12xcf_propertyEPNS_6CursorEPjS2_PPKhi
        test eax, eax
        je cmm_LBB90_502
        cmp dword[rbp - 368], 0
        jne cmm_LBB90_388
        mov rdi, qword[rbp - 184]
        test rdi, rdi
        je cmm_LBB90_502
        mov rax, qword[rbp - 176]
        sub rax, rdi
        cmp rax, 3
        jbe cmm_LBB90_502
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        lea rdi, [rbp - 728]
        mov esi, eax
        mov edx, dword[rbp - 132]
        mov ecx, dword[rbp - 200]
        push 1
        pop r8
        lea r9, [rbp - 328]
        call _ZN7kiv_xcfL14xcf_read_levelEPKNS_3XcfEjjjjPNS_5LevelE
        mov cl, 1
        mov dword[rbp - 196], ecx
        test eax, eax
        je cmm_LBB90_502
        jmp cmm_LBB90_394
cmm_LBB90_393:
        mov dword[rbp - 196], 0
        mov dword[rbp - 204], 0
cmm_LBB90_394:
        lea eax, [2*rbx + 1]
        mov ecx, dword[rbp - 240]
        mov qword[rbp - 376], rcx
        mov ecx, dword[rbp - 236]
        mov qword[rbp - 744], rcx
        mov eax, eax
        mov qword[rbp - 816], rax
        mov r13, qword[rbp - 48]
        cmp r13d, 3
        setb al
        or al, byte[rbp - 204]
        mov byte[rbp - 152], al
        mov eax, 0
        cmovne r13d, eax
        lea eax, [r13 - 11]
        mov dword[rbp - 360], eax
        movsxd rax, dword[rbp - 128]
        mov qword[rbp - 736], rax
        movsxd rax, dword[rbp - 80]
        mov qword[rbp - 752], rax
        mov qword[rbp - 336], 0
cmm_LBB90_395:
        mov ecx, dword[rbp - 200]
        cmp ecx, 64
        push 64
        pop rax
        cmovb eax, ecx
        mov qword[rbp - 784], rax
        mov rax, qword[rbp - 336]
        cmp rax, qword[rbp - 744]
        je cmm_LBB90_500
        mov rcx, qword[rbp - 336]
        mov eax, ecx
        shl eax, 6
        imul rcx, qword[rbp - 376]
        mov qword[rbp - 760], rcx
        mov edx, dword[rbp - 148]
        sub edx, eax
        cmp edx, 64
        push 64
        pop rcx
        cmovae edx, ecx
        mov dword[rbp - 356], edx
        mov rcx, qword[rbp - 736]
        add rax, rcx
        mov qword[rbp - 776], rax
        mov eax, dword[rbp - 132]
        mov dword[rbp - 284], eax
        mov qword[rbp - 344], 0
cmm_LBB90_397:
        mov ecx, dword[rbp - 284]
        cmp ecx, 64
        push 64
        pop rax
        cmovb eax, ecx
        mov qword[rbp - 352], rax
        mov rax, qword[rbp - 344]
        cmp rax, qword[rbp - 376]
        je cmm_LBB90_499
        mov rcx, qword[rbp - 344]
        mov r14d, ecx
        shl r14d, 6
        mov ebx, dword[rbp - 132]
        sub ebx, r14d
        cmp ebx, 64
        push 64
        pop rax
        cmovae ebx, eax
        mov rax, qword[rbp - 760]
        lea r15, [rcx + rax]
        mov r12d, ebx
        imul r12d, dword[rbp - 356]
        lea rdi, [rbp - 728]
        lea rsi, [rbp - 248]
        mov rdx, r15
        mov ecx, r12d
        mov r8d, dword[rbp - 292]
        mov r9, qword[rbp - 264]
        call _ZN7kiv_xcfL13xcf_read_tileEPKNS_3XcfEPKNS_5LevelEmjjPh
        mov qword[rbp - 392], rax
        cmp byte[rbp - 196], 0
        je cmm_LBB90_400
        lea rdi, [rbp - 728]
        lea rsi, [rbp - 328]
        mov rdx, r15
        mov ecx, r12d
        push 1
        pop r8
        mov r9, qword[rbp - 792]
        call _ZN7kiv_xcfL13xcf_read_tileEPKNS_3XcfEPKNS_5LevelEmjjPh
        mov qword[rbp - 312], rax
        jmp cmm_LBB90_401
cmm_LBB90_400:
        mov qword[rbp - 312], 0
cmm_LBB90_401:
        cmp qword[rbp - 312], 0
        sete al
        cmp qword[rbp - 392], 0
        je cmm_LBB90_502
        and al, byte[rbp - 196]
        jne cmm_LBB90_502
        mov eax, r14d
        add rax, qword[rbp - 752]
        mov qword[rbp - 272], rax
        mov eax, ebx
        mov qword[rbp - 768], rax
        mov qword[rbp - 304], 0
cmm_LBB90_404:
        mov rax, qword[rbp - 304]
        cmp rax, qword[rbp - 784]
        je cmm_LBB90_498
        mov rax, qword[rbp - 776]
        add rax, qword[rbp - 304]
        setns cl
        cmp rax, qword[rbp - 808]
        setb dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB90_497
        mov rcx, qword[rbp - 304]
        imul rcx, qword[rbp - 768]
        mov qword[rbp - 824], rcx
        imul edx, eax, -2048144789
        imul rax, qword[rbp - 160]
        mov rcx, qword[rbp - 144]
        lea rax, [rcx + 4*rax]
        mov qword[rbp - 256], rax
        xor edx, dword[rbp - 288]
        mov dword[rbp - 364], edx
        mov qword[rbp - 112], 0
cmm_LBB90_407:
        mov rax, qword[rbp - 112]
        cmp rax, qword[rbp - 352]
        je cmm_LBB90_497
        mov rdx, qword[rbp - 272]
        add rdx, qword[rbp - 112]
        setns al
        mov qword[rbp - 168], rdx
        cmp rdx, qword[rbp - 160]
        setb cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB90_496
        mov rax, qword[rbp - 824]
        mov rcx, qword[rbp - 112]
        add rax, rcx
        mov ecx, dword[rbp - 292]
        mov edx, ecx
        imul edx, eax
        add rdx, qword[rbp - 392]
        mov ebx, 255
        mov ecx, 255
        cmp dword[rbp - 216], 0
        je cmm_LBB90_411
        mov rcx, qword[rbp - 816]
        movzx ecx, byte[rdx + rcx]
cmm_LBB90_411:
        add rax, qword[rbp - 312]
        mov r9d, dword[rbp - 204]
        test r9b, r9b
        mov rsi, rdx
        cmovne rsi, rax
        movzx esi, byte[rsi]
        mov r8d, esi
        shl r8d, 16
        mov edi, esi
        shl edi, 8
        or edi, r8d
        or edi, esi
        test r9b, r9b
        jne cmm_LBB90_423
        cmp dword[rbp - 56], 0
        je cmm_LBB90_416
        cmp qword[rbp - 96], 0
        je cmm_LBB90_417
        cmp dword[rbp - 120], esi
        jbe cmm_LBB90_502
        lea rdx, [rsi + 2*rsi]
        add rdx, qword[rbp - 96]
cmm_LBB90_416:
        movzx esi, byte[rdx]
        movzx edi, byte[rdx + 1]
        movzx edx, byte[rdx + 2]
        shl esi, 16
        shl edi, 8
        or edi, esi
        or edi, edx
cmm_LBB90_417:
        cmp qword[rbp - 312], 0
        je cmm_LBB90_419
        movzx eax, byte[rax]
        imul ecx, eax
        add ecx, 127
        mov eax, ecx
        xor edx, edx
        mov cx, 255
        div cx
        movzx ecx, ax
cmm_LBB90_419:
        imul ecx, dword[rbp - 228]
        lea esi, [rcx + 127]
        mov eax, esi
        xor edx, edx
        mov r8d, 255
        div r8d
        mov ebx, eax
        cmp dword[rbp - 48], 1
        jne cmm_LBB90_421
        imul eax, dword[rbp - 168], -1640531527
        xor eax, dword[rbp - 364]
        mov edx, eax
        shr edx, 16
        xor edx, eax
        imul eax, edx, 2146121005
        add ecx, -64898
        shr eax, 24
        cmp eax, ebx
        mov ebx, 0
        mov eax, 255
        cmovb ebx, eax
        cmp ecx, eax
        cmovb ebx, eax
        jmp cmm_LBB90_423
cmm_LBB90_421:
        cmp dword[rbp - 56], 2
        jne cmm_LBB90_423
        cmp esi, 32640
        mov ebx, 0
        mov eax, 255
        cmovae ebx, eax
cmm_LBB90_423:
        mov rax, qword[rbp - 256]
        mov rcx, qword[rbp - 168]
        mov eax, dword[rax + 4*rcx]
        mov dword[rbp - 80], eax
        cmp eax, 16777216
        setae al
        test ebx, ebx
        je cmm_LBB90_495
        or al, byte[rbp - 152]
        je cmm_LBB90_495
        cmp ebx, 255
        setne al
        mov cl, byte[rbp - 152]
        xor cl, 1
        or cl, al
        jne cmm_LBB90_427
        or edi, -16777216
        mov dword[rbp - 80], edi
        jmp cmm_LBB90_495
cmm_LBB90_427:
        mov r14d, dword[rbp - 80]
        shr r14d, 24
        cmp dword[rbp - 360], 3
        ja cmm_LBB90_433
        mov ecx, dword[rbp - 80]
        mov eax, ecx
        shr eax, 16
        mov r10d, 255
        and eax, r10d
        mov edx, ecx
        shr edx, 8
        and edx, r10d
        and ecx, r10d
        cmp edx, ecx
        mov esi, ecx
        cmovb esi, edx
        cmova ecx, edx
        cmp eax, esi
        cmovb esi, eax
        cmp eax, ecx
        cmova ecx, eax
        mov eax, edi
        shr eax, 16
        mov r9d, edi
        shr r9d, 8
        and r9d, r10d
        mov r8d, edi
        and r8d, r10d
        cmp r9d, r8d
        mov edx, r8d
        cmovb edx, r9d
        cmova r8d, r9d
        cmp eax, edx
        cmovb edx, eax
        cmp eax, r8d
        cmova r8d, eax
        cmp r13d, 14
        je cmm_LBB90_434
        cmp r13d, 12
        je cmm_LBB90_437
        cmp r13d, 11
        jne cmm_LBB90_441
        mov eax, dword[rbp - 80]
        cmp r8d, edx
        je cmm_LBB90_446
        jmp cmm_LBB90_440
cmm_LBB90_433:
        mov eax, edi
        cmp byte[rbp - 152], 0
        je cmm_LBB90_446
        jmp cmm_LBB90_447
cmm_LBB90_434:
        mov eax, r8d
        test ecx, ecx
        je cmm_LBB90_436
        imul esi, r8d
        mov eax, ecx
        shr eax, 1
        add eax, esi
        xor edx, edx
        div cx
        movzx eax, ax
cmm_LBB90_436:
        mov edi, dword[rbp - 80]
        mov esi, eax
        mov edx, r8d
        jmp cmm_LBB90_445
cmm_LBB90_437:
        mov esi, ecx
        test r8d, r8d
        je cmm_LBB90_439
        imul edx, ecx
        mov eax, r8d
        shr eax, 1
        add eax, edx
        xor edx, edx
        div r8w
        movzx esi, ax
cmm_LBB90_439:
        mov edi, dword[rbp - 80]
cmm_LBB90_440:
        mov edx, ecx
        jmp cmm_LBB90_445
cmm_LBB90_441:
        add esi, ecx
        lea eax, [rdx + r8]
        mov ecx, 510
        sub ecx, eax
        cmp eax, ecx
        cmovb ecx, eax
        test ecx, ecx
        je cmm_LBB90_443
        sub r8d, edx
        mov eax, 510
        sub eax, esi
        cmp esi, eax
        cmovb eax, esi
        imul eax, r8d
        xor edx, edx
        div ecx
        jmp cmm_LBB90_444
cmm_LBB90_443:
        xor eax, eax
cmm_LBB90_444:
        lea edx, [rsi + rax]
        inc edx
        shr edx, 1
        mov esi, edx
        sub esi, eax
cmm_LBB90_445:
        call _ZN7kiv_xcfL16xcf_adjust_rangeEjjj
cmm_LBB90_446:
        cmp ebx, r14d
        cmovae ebx, r14d
        mov edi, eax
cmm_LBB90_447:
        imul eax, ebx, 255
        mov r10d, 255
        sub r10d, ebx
        imul r10d, r14d
        mov qword[rbp - 128], rax
        lea r11d, [r10 + rax]
        cmp byte[rbp - 152], 0
        je cmm_LBB90_449
        lea eax, [r11 + 127]
        xor edx, edx
        mov ecx, 255
        div ecx
        mov r14d, eax
cmm_LBB90_449:
        shl r14d, 24
        mov r9d, r11d
        shr r9d, 1
        xor ecx, ecx
cmm_LBB90_450:
        cmp ecx, 23
        ja cmm_LBB90_494
        mov eax, dword[rbp - 80]
        mov esi, eax
        shr esi, cl
        mov r8d, edi
        shr r8d, cl
        mov eax, 255
        and esi, eax
        and r8d, eax
        cmp r13d, 21
        je cmm_LBB90_474
        cmp r13d, 4
        je cmm_LBB90_468
        cmp r13d, 5
        je cmm_LBB90_467
        cmp r13d, 6
        je cmm_LBB90_469
        cmp r13d, 7
        je cmm_LBB90_470
        cmp r13d, 8
        je cmm_LBB90_480
        cmp r13d, 9
        je cmm_LBB90_476
        cmp r13d, 10
        je cmm_LBB90_482
        cmp r13d, 15
        je cmm_LBB90_477
        cmp r13d, 16
        je cmm_LBB90_483
        cmp r13d, 17
        je cmm_LBB90_485
        cmp r13d, 18
        je cmm_LBB90_471
        cmp r13d, 19
        je cmm_LBB90_467
        cmp r13d, 20
        je cmm_LBB90_479
        cmp r13d, 3
        jne cmm_LBB90_493
        imul r8d, esi
        add r8d, 127
        mov eax, r8d
        jmp cmm_LBB90_473
cmm_LBB90_467:
        mov eax, esi
        imul eax, esi
        add eax, 127
        xor edx, edx
        mov r12w, 255
        div r12w
        movzx ebx, ax
        mov eax, esi
        mov r15d, 255
        xor eax, r15d
        imul eax, esi
        add eax, 127
        xor edx, edx
        div r12w
        add eax, eax
        movzx eax, ax
        imul r8d, eax
        add r8d, 127
        mov eax, r8d
        xor edx, edx
        div r15d
        mov r8d, eax
        add r8d, ebx
        jmp cmm_LBB90_493
cmm_LBB90_468:
        mov eax, esi
        mov edx, 255
        xor eax, edx
        jmp cmm_LBB90_488
cmm_LBB90_469:
        mov eax, esi
        sub eax, r8d
        sub r8d, esi
        cmovb r8d, eax
        jmp cmm_LBB90_493
cmm_LBB90_470:
        add r8d, esi
        jmp cmm_LBB90_475
cmm_LBB90_471:
        lea eax, [rsi + rsi]
        cmp r8d, 127
        ja cmm_LBB90_487
        imul eax, r8d
        add eax, 127
cmm_LBB90_473:
        xor edx, edx
        mov r8w, 255
        div r8w
        movzx r8d, ax
        jmp cmm_LBB90_493
cmm_LBB90_474:
        add r8d, esi
        sub r8d, 128
        mov eax, 0
        cmovb r8d, eax
        mov eax, 255
cmm_LBB90_475:
        cmp r8d, eax
        cmovae r8d, eax
        jmp cmm_LBB90_493
cmm_LBB90_476:
        cmp esi, r8d
        cmovb r8d, esi
        jmp cmm_LBB90_493
cmm_LBB90_477:
        test r8d, r8d
        je cmm_LBB90_484
        imul eax, esi, 255
        xor edx, edx
        div r8w
        cmp ax, 255
        mov edx, 255
        cmovb edx, eax
        movzx r8d, dx
        jmp cmm_LBB90_493
cmm_LBB90_479:
        mov eax, esi
        sub eax, r8d
        cmp eax, -127
        push -128
        pop rdx
        cmovl eax, edx
        sub eax, -128
        mov edx, 255
        cmp eax, edx
        cmovae eax, edx
        jmp cmm_LBB90_481
cmm_LBB90_480:
        mov eax, esi
        sub eax, r8d
        mov edx, 0
        cmovb eax, edx
cmm_LBB90_481:
        mov r8d, eax
        jmp cmm_LBB90_493
cmm_LBB90_482:
        cmp esi, r8d
        cmova r8d, esi
        jmp cmm_LBB90_493
cmm_LBB90_483:
        cmp r8d, 255
        jne cmm_LBB90_489
cmm_LBB90_484:
        test esi, esi
        mov r8d, 255
        jmp cmm_LBB90_492
cmm_LBB90_485:
        test r8d, r8d
        je cmm_LBB90_491
        mov eax, esi
        mov ebx, 255
        xor eax, ebx
        imul eax, eax, 255
        xor edx, edx
        div r8w
        cmp ax, 255
        cmovae eax, ebx
        xor eax, ebx
        jmp cmm_LBB90_490
cmm_LBB90_487:
        xor eax, 510
        mov edx, 255
cmm_LBB90_488:
        xor r8d, edx
        imul r8d, eax
        add r8d, 127
        mov eax, r8d
        xor edx, edx
        mov r8w, 255
        div r8w
        movzx eax, ax
        mov r8d, 255
        sub r8d, eax
        jmp cmm_LBB90_493
cmm_LBB90_489:
        imul eax, esi, 255
        mov ebx, 255
        xor r8d, ebx
        xor edx, edx
        div r8w
        cmp ax, 255
        cmovae eax, ebx
cmm_LBB90_490:
        movzx r8d, ax
        jmp cmm_LBB90_493
cmm_LBB90_491:
        cmp esi, 255
        mov r8d, 0
cmm_LBB90_492:
        cmove r8d, esi
cmm_LBB90_493:
        imul r8d, dword[rbp - 128]
        imul esi, r10d
        add esi, r9d
        add esi, r8d
        mov eax, esi
        xor edx, edx
        div r11d
        shl eax, cl
        or r14d, eax
        add ecx, 8
        jmp cmm_LBB90_450
cmm_LBB90_494:
        mov dword[rbp - 80], r14d
cmm_LBB90_495:
        mov rax, qword[rbp - 256]
        mov rcx, qword[rbp - 168]
        mov edx, dword[rbp - 80]
        mov dword[rax + 4*rcx], edx
cmm_LBB90_496:
        inc qword[rbp - 112]
        jmp cmm_LBB90_407
cmm_LBB90_497:
        inc qword[rbp - 304]
        jmp cmm_LBB90_404
cmm_LBB90_498:
        inc qword[rbp - 344]
        add dword[rbp - 284], -64
        jmp cmm_LBB90_397
cmm_LBB90_499:
        inc qword[rbp - 336]
        add dword[rbp - 200], -64
        jmp cmm_LBB90_395
cmm_LBB90_500:
        mov dword[rbp - 112], 0
cmm_LBB90_501:
        mov r14, qword[rbp - 384]
        jmp cmm_LBB90_341
cmm_LBB90_502:
        mov rdi, qword[rbp - 72]
        call _ZL11img_destroym
cmm_LBB90_503:
        mov qword[rbp - 72], 0
cmm_LBB90_504:
        mov rsi, qword[rbp - 264]
cmm_LBB90_505:
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
cmm_LBB90_506:
        mov rsi, qword[rbp - 72]
        jmp cmm_LBB90_2
cmm_LBB90_507:
        cmp dword[rbp - 104], 1
        jbe cmm_LBB90_509
        cmp r12d, 8
        jb cmm_LBB90_1
        jmp cmm_LBB90_510
cmm_LBB90_509:
        cmp dword[rbp - 80], 2
        sete al
        cmp r12d, 8
        setb cl
        test al, cl
        jne cmm_LBB90_1
cmm_LBB90_510:
        cmp dword[rbp - 88], 3
        mov rdi, qword[rbp - 104]
        jne cmm_LBB90_515
        cmp edi, 1
        jne cmm_LBB90_1
        cmp r12d, 16
        je cmm_LBB90_1
        cmp dword[rbp - 484], 2
        mov esi, 0
        mov rdi, qword[rbp - 104]
        jne cmm_LBB90_2
        mov ecx, r12d
        push 3
        pop rax
        shl eax, cl
        cmp dword[rbp - 488], eax
        jne cmm_LBB90_1
cmm_LBB90_515:
        xor ecx, ecx
        cmp dword[rbp - 88], 2
        sete cl
        lea eax, [2*rcx + 1]
        cmp edi, eax
        setb dl
        lea ecx, [2*rcx + 2]
        cmp edi, ecx
        seta cl
        or cl, dl
        jne cmm_LBB90_1
        cmp dword[rbp - 112], 0
        setne cl
        cmp dword[rbp - 104], eax
        sete al
        test al, cl
        jne cmm_LBB90_1
        mov eax, dword[rbp - 96]
        cmp eax, dword[rbp - 120]
        jbe cmm_LBB90_519
        mov rax, qword[rbp - 120]
        mov dword[rbp - 416], eax
        mov dword[rbp - 96], eax
cmm_LBB90_519:
        mov rax, qword[rbp - 120]
        dec eax
        xor edx, edx
        div dword[rbp - 96]
        mov r14d, eax
        inc r14d
        mov dword[rbp - 400], r14d
        cmp dword[rbp - 64], 2
        push 1
        pop rcx
        cmove ecx, dword[rbp - 104]
        mov eax, r14d
        mov dword[rbp - 152], ecx
        imul eax, ecx
        cmp dword[rbp - 600], eax
        jne cmm_LBB90_1
        cmp dword[rbp - 536], eax
        mov esi, 0
        mov rax, qword[rbp - 104]
        jne cmm_LBB90_2
        cmp dword[rbp - 64], 2
        push 1
        pop rcx
        cmove eax, ecx
        imul r12d, dword[rbp - 128]
        mov qword[rbp - 104], rax
        imul r12d, eax
        add r12d, 7
        shr r12d, 3
        mov dword[rbp - 396], r12d
        mov ebx, dword[rbp - 96]
        imul rbx, r12
        inc rbx
        and rbx, -2
        xor edi, edi
        cmp dword[rbp - 48], 5
        sete dil
        shl edi, 14
        add rdi, rbx
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 160], rax
        test rax, rax
        je cmm_LBB90_1
        cmp dword[rbp - 72], 5
        mov eax, dword[rbp - 128]
        mov edi, eax
        mov rsi, qword[rbp - 120]
        cmovae edi, esi
        cmovae esi, eax
        push 3
        pop rdx
        call _ZL10img_createjjj
        mov qword[rbp - 72], rax
        test rax, rax
        je cmm_LBB90_641
        mov rax, qword[rbp - 72]
        mov rax, qword[rax + 40]
        mov qword[rbp - 120], rax
        mov rax, qword[rbp - 160]
        lea rcx, [rax + rbx]
        mov qword[rbp - 216], rcx
        add rax, rbx
        add rax, 12287
        mov qword[rbp - 264], rax
        mov qword[rbp - 80], 0
cmm_LBB90_524:
        mov rax, qword[rbp - 80]
        cmp eax, dword[rbp - 152]
        je cmm_LBB90_643
        mov rax, qword[rbp - 80]
        lea eax, [8*rax]
        push 16
        pop rcx
        sub ecx, eax
        mov dword[rbp - 144], ecx
        mov dword[rbp - 272], 0
        mov dword[rbp - 256], 0
cmm_LBB90_526:
        cmp dword[rbp - 256], r14d
        jae cmm_LBB90_639
        imul r14d, dword[rbp - 80]
        mov r13d, dword[rbp - 256]
        add r14d, r13d
        lea rbx, [rbp - 728]
        mov rdi, rbx
        push 10
        pop rsi
        mov edx, r14d
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        mov r15d, eax
        mov rdi, rbx
        push 6
        pop rsi
        mov edx, r14d
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        mov esi, dword[rbp - 416]
        mov ecx, esi
        imul ecx, r13d
        mov edx, dword[rbp - 444]
        mov qword[rbp - 168], rdx
        mov qword[rbp - 352], rcx
        sub edx, ecx
        cmp edx, esi
        mov dword[rbp - 88], esi
        cmovae edx, esi
        test r15d, r15d
        je cmm_LBB90_640
        mov eax, eax
        mov rcx, qword[rbp - 720]
        cmp rcx, rax
        jb cmm_LBB90_640
        mov r13d, r15d
        sub rcx, rax
        cmp rcx, r13
        jb cmm_LBB90_640
        mov rcx, qword[rbp - 728]
        test rcx, rcx
        je cmm_LBB90_640
        mov r12, rcx
        add r12, rax
        mov ecx, dword[rbp - 396]
        mov rax, rdx
        imul rax, rcx
        mov qword[rbp - 64], rax
        mov eax, dword[rbp - 436]
        cmp eax, 1
        je cmm_LBB90_547
        cmp eax, 2
        je cmm_LBB90_549
        cmp eax, 32773
        jne cmm_LBB90_569
        xor ebx, ebx
        xor r15d, r15d
cmm_LBB90_535:
        cmp r15, r13
        jae cmm_LBB90_600
        movzx eax, byte[r12 + r15]
        inc r15
        cmp eax, 128
        je cmm_LBB90_535
        mov ecx, 257
        sub ecx, eax
        mov r14d, eax
        inc r14d
        test al, al
        cmovs r14d, ecx
        mov rcx, qword[rbp - 64]
        sub rcx, rbx
        cmp rcx, r14
        jb cmm_LBB90_640
        test al, al
        js cmm_LBB90_541
        mov rax, r13
        sub rax, r15
        cmp rax, r14
        jb cmm_LBB90_640
        mov rax, qword[rbp - 160]
        lea rdi, [rax + rbx]
        lea rsi, [r12 + r15]
        mov rdx, r14
        call _ZN8kiv_tiffL9tiff_copyEPhPKhm
        add r15, r14
        jmp cmm_LBB90_546
cmm_LBB90_541:
        cmp r13, r15
        je cmm_LBB90_640
        mov al, byte[r12 + r15]
        mov rcx, qword[rbp - 160]
        add rcx, rbx
        xor edx, edx
cmm_LBB90_543:
        cmp r14, rdx
        je cmm_LBB90_545
        mov byte[rcx + rdx], al
        inc rdx
        jmp cmm_LBB90_543
cmm_LBB90_545:
        inc r15
cmm_LBB90_546:
        add rbx, r14
        jmp cmm_LBB90_535
cmm_LBB90_547:
        cmp qword[rbp - 64], r13
        ja cmm_LBB90_640
        mov rdi, qword[rbp - 160]
        mov rsi, r12
        mov rdx, qword[rbp - 64]
        call _ZN8kiv_tiffL9tiff_copyEPhPKhm
        jmp cmm_LBB90_601
cmm_LBB90_549:
        shl r13, 3
        xor r10d, r10d
        cmp dword[rbp - 428], 1
        mov esi, 0
        push 7
        pop rax
        cmove esi, eax
        mov edi, dword[rbp - 88]
        mov eax, edi
        imul eax, dword[rbp - 272]
        add eax, dword[rbp - 168]
        cmp edi, eax
        cmovb eax, edi
        mov dword[rbp - 56], 0
        mov r9, qword[rbp - 160]
cmm_LBB90_550:
        cmp dword[rbp - 56], edx
        je cmm_LBB90_599
        xor edi, edi
cmm_LBB90_552:
        mov ecx, ecx
        cmp rdi, rcx
        jae cmm_LBB90_554
        mov byte[r9 + rdi], 0
        inc rdi
        mov ecx, dword[rbp - 396]
        jmp cmm_LBB90_552
cmm_LBB90_554:
        mov qword[rbp - 64], 0
        mov dword[rbp - 48], 0
cmm_LBB90_555:
        mov ecx, dword[rbp - 448]
        cmp dword[rbp - 64], ecx
        jae cmm_LBB90_568
        cmp dword[rbp - 48], 0
        lea r14, [_ZN8kiv_tiffL16tiff_ccitt_blackE]
        lea rdi, [_ZN8kiv_tiffL16tiff_ccitt_whiteE]
        cmove r14, rdi
        xor ebx, ebx
cmm_LBB90_557:
        mov rdi, r10
        xor r15d, r15d
cmm_LBB90_558:
        cmp r13, rdi
        je cmm_LBB90_598
        lea r10, [rdi + 1]
        mov r8d, edi
        and r8d, 7
        xor r8d, esi
        mov r15d, r15d
        shr rdi, 3
        movzx edi, byte[r12 + rdi]
        xor r11d, r11d
        bt edi, r8d
        setb r11b
        lea rdi, [r14 + 4*r15]
        movsx r15d, word[rdi + 2*r11]
        mov rdi, r10
        test r15d, r15d
        jg cmm_LBB90_558
        test r15w, r15w
        jns cmm_LBB90_598
        mov edi, r15d
        not edi
        mov r8, qword[rbp - 64]
        add r8d, ebx
        mov r11d, ecx
        sub r11d, r8d
        cmp r11d, edi
        jb cmm_LBB90_598
        add ebx, edi
        cmp r15w, -64
        jb cmm_LBB90_557
        test ebx, ebx
        setne cl
        mov edi, dword[rbp - 48]
        or edi, dword[rbp - 64]
        sete dil
        or dil, cl
        cmp dil, 1
        jne cmm_LBB90_598
        add ebx, dword[rbp - 64]
        cmp dword[rbp - 48], 0
        je cmm_LBB90_567
cmm_LBB90_565:
        cmp dword[rbp - 64], ebx
        jae cmm_LBB90_567
        mov r8, qword[rbp - 64]
        mov ecx, r8d
        and cl, 7
        mov edi, 128
        shr edi, cl
        mov ecx, r8d
        shr ecx, 3
        or byte[r9 + rcx], dil
        inc r8d
        mov qword[rbp - 64], r8
        jmp cmm_LBB90_565
cmm_LBB90_567:
        xor dword[rbp - 48], 1
        mov qword[rbp - 64], rbx
        jmp cmm_LBB90_555
cmm_LBB90_568:
        add r10, 7
        and r10, -8
        inc dword[rbp - 56]
        mov ecx, dword[rbp - 396]
        add r9, rcx
        jmp cmm_LBB90_550
cmm_LBB90_569:
        cmp r13d, 2
        jb cmm_LBB90_640
        xor eax, eax
        cmp al, byte[r12]
        jno cmm_LBB90_640
        cmp byte[r12 + 1], 0
        js cmm_LBB90_640
        mov r14d, 4096
        mov r8d, 258
        xor esi, esi
        mov qword[rbp - 96], 0
        xor r10d, r10d
        xor r9d, r9d
        push 9
        pop rax
        mov dword[rbp - 56], 0
cmm_LBB90_573:
        mov edx, r10d
        mov r15d, eax
        mov ecx, r8d
        mov edi, r14d
cmm_LBB90_574:
        mov dword[rbp - 48], edi
        mov r8d, ecx
        mov eax, r15d
        mov r10d, edx
cmm_LBB90_575:
        sub edx, eax
        jae cmm_LBB90_578
        cmp r13, rsi
        je cmm_LBB90_640
        shl r9d, 8
        movzx ecx, byte[r12 + rsi]
        inc rsi
        or r9d, ecx
        add r10d, 8
        mov edx, r10d
        jmp cmm_LBB90_575
cmm_LBB90_578:
        mov r14d, r9d
        mov ecx, edx
        shr r14d, cl
        push -1
        pop rbx
        mov ecx, eax
        shl ebx, cl
        not ebx
        and r14d, ebx
        mov edi, 4096
        mov ecx, 258
        push 9
        pop r15
        cmp r14d, 256
        je cmm_LBB90_574
        cmp r14d, 257
        je cmm_LBB90_638
        cmp r8d, 4095
        ja cmm_LBB90_584
        cmp dword[rbp - 48], 4096
        je cmm_LBB90_584
        cmp r14d, r8d
        jne cmm_LBB90_584
        mov rcx, qword[rbp - 216]
        mov edx, dword[rbp - 56]
        mov byte[rcx + 12288], dl
        push 1
        pop rcx
        mov edx, dword[rbp - 48]
        mov dword[rbp - 56], edx
        jmp cmm_LBB90_586
cmm_LBB90_584:
        cmp r14d, r8d
        jae cmm_LBB90_640
        xor ecx, ecx
        mov dword[rbp - 56], r14d
cmm_LBB90_586:
        sub r10d, eax
        mov rdx, qword[rbp - 264]
        add rdx, rcx
cmm_LBB90_587:
        cmp dword[rbp - 56], 258
        jb cmm_LBB90_590
        cmp rcx, 4095
        je cmm_LBB90_640
        mov edi, dword[rbp - 56]
        mov r15, qword[rbp - 216]
        mov r11b, byte[r15 + rdi + 8192]
        mov byte[r15 + rcx + 12288], r11b
        inc rcx
        movzx edi, word[r15 + 2*rdi]
        mov dword[rbp - 56], edi
        inc rdx
        jmp cmm_LBB90_587
cmm_LBB90_590:
        cmp dword[rbp - 56], 255
        ja cmm_LBB90_640
        lea rdi, [rcx + 1]
        mov r15, qword[rbp - 64]
        sub r15, qword[rbp - 96]
        cmp r15, rdi
        jb cmm_LBB90_640
        mov rdi, qword[rbp - 160]
        mov r15, qword[rbp - 96]
        add rdi, r15
        mov qword[rbp - 128], rdi
        xor edi, edi
        mov r11d, dword[rbp - 56]
        mov r15d, r11d
cmm_LBB90_593:
        mov r11, qword[rbp - 128]
        mov byte[r11 + rdi], r15b
        cmp rcx, rdi
        je cmm_LBB90_595
        mov r15b, byte[rdx]
        inc rdi
        dec rdx
        jmp cmm_LBB90_593
cmm_LBB90_595:
        mov rcx, qword[rbp - 96]
        add rcx, rdi
        inc rcx
        mov qword[rbp - 96], rcx
        cmp r8d, 4095
        ja cmm_LBB90_573
        cmp dword[rbp - 48], 4096
        je cmm_LBB90_573
        mov ecx, r8d
        mov rdx, qword[rbp - 216]
        mov edi, dword[rbp - 48]
        mov word[rdx + 2*rcx], di
        inc r8d
        mov edi, dword[rbp - 56]
        mov byte[rdx + rcx + 8192], dil
        cmp eax, 12
        setb cl
        cmp r8d, ebx
        sete dl
        and dl, cl
        movzx ecx, dl
        add eax, ecx
        jmp cmm_LBB90_573
cmm_LBB90_598:
        mov eax, dword[rbp - 56]
cmm_LBB90_599:
        cmp eax, edx
        jb cmm_LBB90_640
        jmp cmm_LBB90_601
cmm_LBB90_600:
        cmp qword[rbp - 64], rbx
        jne cmm_LBB90_640
cmm_LBB90_601:
        mov edx, dword[rbp - 88]
        mov eax, edx
        imul eax, dword[rbp - 272]
        mov rcx, qword[rbp - 168]
        add ecx, eax
        cmp edx, ecx
        cmovb ecx, edx
        mov qword[rbp - 168], rcx
        mov qword[rbp - 224], 0
cmm_LBB90_602:
        mov rax, qword[rbp - 224]
        cmp rax, qword[rbp - 168]
        je cmm_LBB90_637
        mov esi, dword[rbp - 396]
        mov rax, qword[rbp - 224]
        imul rax, rsi
        add rax, qword[rbp - 160]
        mov qword[rbp - 48], rax
        cmp dword[rbp - 408], 2
        jne cmm_LBB90_613
        mov edi, dword[rbp - 440]
        mov eax, edi
        shr eax, 3
        imul eax, dword[rbp - 104]
        mov r10, rax
        neg r10
        mov edx, eax
cmm_LBB90_605:
        cmp edx, esi
        jae cmm_LBB90_613
        mov esi, edx
        cmp edi, 8
        jne cmm_LBB90_608
        mov edi, edx
        sub edi, eax
        mov r8, qword[rbp - 48]
        mov dil, byte[r8 + rdi]
        add byte[r8 + rsi], dil
        jmp cmm_LBB90_612
cmm_LBB90_608:
        mov rdi, qword[rbp - 48]
        lea r9, [rdi + rsi]
        mov edi, dword[rbp - 712]
        test edi, edi
        je cmm_LBB90_610
        movzx r8d, word[r9]
        rol r8w, 8
        movzx r8d, r8w
        movzx r9d, word[r9 + r10]
        rol r9w, 8
        jmp cmm_LBB90_611
cmm_LBB90_610:
        movzx r8d, word[r9]
        movzx r9d, word[r9 + r10]
cmm_LBB90_611:
        movzx ebx, r9w
        add ebx, r8d
        add edi, edx
        mov rcx, qword[rbp - 48]
        mov byte[rcx + rdi], bl
        cmp dword[rbp - 712], 1
        adc rsi, 0
        mov byte[rcx + rsi], bh
cmm_LBB90_612:
        mov edi, dword[rbp - 440]
        mov esi, dword[rbp - 396]
        mov r8d, edi
        shr r8d, 3
        add edx, r8d
        jmp cmm_LBB90_605
cmm_LBB90_613:
        cmp dword[rbp - 412], 2
        push 1
        pop rax
        mov dword[rbp - 96], eax
        je cmm_LBB90_615
        mov eax, dword[rbp - 420]
        mov dword[rbp - 96], eax
cmm_LBB90_615:
        mov rax, qword[rbp - 352]
        mov rcx, qword[rbp - 224]
        add eax, ecx
        mov dword[rbp - 128], eax
        not eax
        mov qword[rbp - 112], rax
        xor r14d, r14d
        push 1
        pop rax
        mov qword[rbp - 88], rax
        push -1
        pop rax
        mov qword[rbp - 64], rax
cmm_LBB90_616:
        mov eax, dword[rbp - 448]
        cmp r14d, eax
        jae cmm_LBB90_636
        mov ecx, dword[rbp - 424]
        mov edx, ecx
        cmp ecx, 5
        jb cmm_LBB90_619
        and edx, -2
        mov esi, dword[rbp - 444]
        mov rdi, qword[rbp - 112]
        lea ebx, [rsi + rdi]
        cmp edx, 6
        cmovne ebx, dword[rbp - 128]
        add eax, dword[rbp - 64]
        cmp ecx, 7
        mov ecx, eax
        cmovb ecx, r14d
        mov eax, esi
        jmp cmm_LBB90_622
cmm_LBB90_619:
        and edx, 6
        mov rsi, qword[rbp - 64]
        lea ebx, [rsi + rax]
        cmp edx, 2
        cmovne ebx, r14d
        cmp ecx, 3
        jb cmm_LBB90_621
        mov ecx, dword[rbp - 444]
        add ecx, dword[rbp - 112]
        jmp cmm_LBB90_622
cmm_LBB90_621:
        mov ecx, dword[rbp - 128]
cmm_LBB90_622:
        mov ecx, ecx
        mov r12d, eax
        imul r12, rcx
        mov rax, qword[rbp - 88]
        lea edx, [rax - 1]
        lea rdi, [rbp - 728]
        mov rsi, qword[rbp - 48]
        call _ZN8kiv_tiffL11tiff_sampleEPKNS_4TiffEPKhj
        mov r15d, eax
        mov eax, ebx
        mov qword[rbp - 56], rax
        mov rax, qword[rbp - 120]
        lea rbx, [rax + 4*r12]
        mov eax, dword[rbp - 432]
        cmp dword[rbp - 80], 0
        je cmm_LBB90_625
        cmp dword[rbp - 412], 2
        jne cmm_LBB90_625
        cmp eax, 2
        push 24
        pop rax
        mov ecx, eax
        cmove ecx, dword[rbp - 144]
        cmp dword[rbp - 80], 3
        cmovae ecx, eax
        shl r15d, cl
        mov rax, qword[rbp - 56]
        or r15d, dword[rbx + 4*rax]
        jmp cmm_LBB90_634
cmm_LBB90_625:
        cmp eax, 3
        je cmm_LBB90_630
        cmp eax, 2
        jne cmm_LBB90_631
        shl r15d, 16
        mov rax, qword[rbp - 56]
        mov dword[rbx + 4*rax], r15d
        cmp dword[rbp - 96], 3
        jb cmm_LBB90_635
        lea rdi, [rbp - 728]
        mov rsi, qword[rbp - 48]
        mov r12, qword[rbp - 88]
        mov edx, r12d
        call _ZN8kiv_tiffL11tiff_sampleEPKNS_4TiffEPKhj
        mov r13d, eax
        shl r13d, 8
        lea edx, [r12 + 1]
        lea rdi, [rbp - 728]
        mov rsi, qword[rbp - 48]
        call _ZN8kiv_tiffL11tiff_sampleEPKNS_4TiffEPKhj
        mov r12d, eax
        or r12d, r13d
        or r12d, r15d
        mov rax, qword[rbp - 56]
        mov dword[rbx + 4*rax], r12d
        cmp dword[rbp - 96], 4
        jne cmm_LBB90_635
        mov rax, qword[rbp - 88]
        lea edx, [rax + 2]
        lea rdi, [rbp - 728]
        mov rsi, qword[rbp - 48]
        jmp cmm_LBB90_633
cmm_LBB90_630:
        mov cl, byte[rbp - 440]
        mov byte[rbp - 192], cl
        push 1
        pop r13
        shl r13d, cl
        lea rdi, [rbp - 728]
        push 13
        pop rsi
        mov edx, r15d
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        mov r12d, eax
        add r13d, r15d
        lea rdi, [rbp - 728]
        push 13
        pop rsi
        mov edx, r13d
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        mov r13d, eax
        and r13d, -256
        push 2
        pop rdx
        mov cl, byte[rbp - 192]
        shl edx, cl
        add edx, r15d
        lea rdi, [rbp - 728]
        push 13
        pop rsi
        call _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
        shr eax, 8
        shl r12d, 8
        and r12d, -65536
        or r12d, r13d
        or r12d, eax
        mov r15d, r12d
        jmp cmm_LBB90_634
cmm_LBB90_631:
        mov ecx, dword[rbp - 440]
        push -1
        pop rsi
        shl esi, cl
        cmp ecx, 9
        not esi
        mov ecx, 255
        cmovae esi, ecx
        mov ecx, esi
        sub ecx, r15d
        test eax, eax
        cmovne ecx, r15d
        imul eax, ecx, 255
        xor edx, edx
        div esi
        imul r12d, eax, 65793
        mov rax, qword[rbp - 56]
        mov dword[rbx + 4*rax], r12d
        cmp dword[rbp - 96], 2
        jne cmm_LBB90_635
        lea rdi, [rbp - 728]
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rbp - 88]
cmm_LBB90_633:
        call _ZN8kiv_tiffL11tiff_sampleEPKNS_4TiffEPKhj
        mov r15d, eax
        shl r15d, 24
        or r15d, r12d
cmm_LBB90_634:
        mov rax, qword[rbp - 56]
        mov dword[rbx + 4*rax], r15d
cmm_LBB90_635:
        inc r14d
        mov rax, qword[rbp - 64]
        dec eax
        mov qword[rbp - 64], rax
        mov rax, qword[rbp - 88]
        add eax, dword[rbp - 96]
        mov qword[rbp - 88], rax
        jmp cmm_LBB90_616
cmm_LBB90_636:
        inc qword[rbp - 224]
        jmp cmm_LBB90_602
cmm_LBB90_637:
        inc dword[rbp - 256]
        dec dword[rbp - 272]
        mov r14d, dword[rbp - 400]
        jmp cmm_LBB90_526
cmm_LBB90_638:
        mov rax, qword[rbp - 96]
        cmp qword[rbp - 64], rax
        je cmm_LBB90_601
        jmp cmm_LBB90_640
cmm_LBB90_639:
        mov rax, qword[rbp - 80]
        inc eax
        mov qword[rbp - 80], rax
        jmp cmm_LBB90_524
cmm_LBB90_640:
        mov rdi, qword[rbp - 72]
        call _ZL11img_destroym
cmm_LBB90_641:
        mov qword[rbp - 72], 0
cmm_LBB90_642:
        mov rsi, qword[rbp - 160]
        jmp cmm_LBB90_505
cmm_LBB90_643:
        xor esi, esi
        mov r11d, 255
cmm_LBB90_644:
        mov eax, dword[rbp - 448]
        mov ecx, dword[rbp - 444]
        imul rcx, rax
        cmp rsi, rcx
        jae cmm_LBB90_642
        mov eax, dword[rbp - 404]
        cmp eax, 1
        je cmm_LBB90_648
        test eax, eax
        jne cmm_LBB90_655
        mov rax, qword[rbp - 120]
        mov byte[rax + 4*rsi + 3], -1
        jmp cmm_LBB90_655
cmm_LBB90_648:
        mov rax, qword[rbp - 120]
        mov edi, dword[rax + 4*rsi]
        mov r8d, edi
        shr r8d, 24
        mov r9d, edi
        and r9d, -16777216
        mov r10d, edi
        shr r10d, 25
        xor ecx, ecx
cmm_LBB90_649:
        cmp edi, 16777216
        jb cmm_LBB90_654
        cmp ecx, 24
        jae cmm_LBB90_654
        mov eax, edi
        shr eax, cl
        and eax, r11d
        imul eax, eax, 255
        add eax, r10d
        xor edx, edx
        div r8d
        cmp eax, r11d
        jb cmm_LBB90_653
        mov eax, 255
cmm_LBB90_653:
        shl eax, cl
        or r9d, eax
        add ecx, 8
        jmp cmm_LBB90_649
cmm_LBB90_654:
        mov rax, qword[rbp - 120]
        mov dword[rax + 4*rsi], r9d
cmm_LBB90_655:
        inc rsi
        jmp cmm_LBB90_644
_ZL11cmm_file_oplmmjm:
        push rbp
        mov rbp, rsp
        mov rax, rdx
        mov rdx, rsi
        mov rsi, rdi
        mov r8d, ecx
        push 11
        pop rdi
        mov rcx, rax
        xor r9d, r9d
        pop rbp
        jmp cmm_call_at
_ZL6img_bePKh:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        bswap eax
        pop rbp
        ret
_ZL10img_pluginPKhjb:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov r12d, edx
        mov r15d, esi
        mov r13, rdi
        lea rax, [cmm_L_str_67]
        lea rdx, [cmm_L_str_68]
        test r12d, r12d
        cmovne rdx, rax
        xor r14d, r14d
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB93_74
        mov rbx, rax
        mov qword[rbp - 168], r13
        and qword[rbp - 160], 0
        and dword[rbp - 152], 0
        mov dword[rbp - 148], r15d
        lea rcx, [cmm_L_str_69]
        mov qword[rbp - 48], 0
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB93_70
        cmp dword[rax], 65538
        jne cmm_LBB93_3
        lea rcx, [cmm_L_str_70]
        mov qword[rbp - 48], 0
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB93_70
        lea r14, [rbp - 168]
        mov rdi, r14
        call rax
        or eax, dword[r14 + 16]
        sete al
        mov r8, qword[r14 + 8]
        test r8, r8
        setne cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB93_6
        test r12b, r12b
        je cmm_LBB93_63
        cmp r15d, 13
        jb cmm_LBB93_3
        cmp dword[r8], 827801938
        jne cmm_LBB93_3
        mov ecx, dword[r8 + 4]
        mov qword[rbp - 48], 0
        test ecx, ecx
        je cmm_LBB93_70
        mov r12d, dword[r8 + 8]
        test r12d, r12d
        je cmm_LBB93_70
        mov esi, dword[r8 + 12]
        test esi, esi
        je cmm_LBB93_70
        cmp r12d, 65535
        ja cmm_LBB93_70
        cmp esi, 65535
        ja cmm_LBB93_70
        mov rdi, r12
        imul rdi, rsi
        shl rdi, 2
        mov qword[rbp - 48], 0
        mov eax, 67108864
        xor edx, edx
        div ecx
        cmp rdi, rax
        ja cmm_LBB93_70
        movzx ecx, byte[r13 + 10]
        test cl, cl
        mov qword[rbp - 80], rsi
        jns cmm_LBB93_17
        movzx eax, byte[r13 + 11]
        and cl, 7
        push 2
        pop rdx
        shl edx, cl
        cmp edx, eax
        jbe cmm_LBB93_17
        mov r14, r8
        lea rax, [rax + 2*rax]
        lea ecx, [rax + 16]
        cmp r15d, ecx
        jb cmm_LBB93_21
        movzx ecx, byte[r13 + rax + 13]
        shl ecx, 16
        movzx edx, byte[r13 + rax + 14]
        shl edx, 8
        or edx, ecx
        movzx eax, byte[r13 + rax + 15]
        or eax, edx
        or eax, -16777216
        mov qword[rbp - 48], rax
        jmp cmm_LBB93_21
cmm_LBB93_6:
        mov qword[rbp - 48], 0
        jmp cmm_LBB93_71
cmm_LBB93_63:
        cmp dword[r8], 542589266
        movzx eax, word[r8 + 18]
        sete cl
        mov edx, eax
        and edx, 65533
        cmp dx, 1
        sete dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB93_3
        cmp word[r8 + 16], 8
        jne cmm_LBB93_3
        movzx eax, ax
        lea ecx, [8*rax]
        cmp dword[r8 + 12], ecx
        jne cmm_LBB93_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        shl ecx, 10
        or ecx, 44
        cmp dword[r8 + 28], ecx
        jne cmm_LBB93_3
        mov edi, dword[r8 + 4]
        mov esi, dword[r8 + 8]
        mov ecx, eax
        mov rdx, rdi
        imul rdx, rsi
        imul rdx, rcx
        mov ecx, dword[r8 + 32]
        cmp rdx, rcx
        jne cmm_LBB93_3
        mov r14, r8
        xor ecx, ecx
        cmp eax, 1
        sete cl
        lea edx, [rcx + 4*rcx]
        add edx, 2
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB93_3
        mov qword[rbp - 48], rax
        mov rdi, qword[rax + 40]
        mov esi, dword[r14 + 28]
        mov edx, dword[r14 + 32]
        add rsi, r14
        call _ZL6memmovmmj
        jmp cmm_LBB93_70
cmm_LBB93_17:
        mov r14, r8
cmm_LBB93_21:
        mov qword[rbp - 112], rdi
        call _ZL16cmm_try_allocatem
        xor r9d, r9d
        mov qword[rbp - 64], rax
        test rax, rax
        je cmm_LBB93_3
        mov r8, r14
        lea rax, [r14 + 16]
        mov qword[rbp - 96], rax
        mov rsi, qword[rbp - 80]
        mov ecx, esi
        imul ecx, r12d
        mov rdi, qword[rbp - 48]
        mov rax, qword[rbp - 64]
cmm_LBB93_23:
        cmp rcx, r9
        je cmm_LBB93_24
        test byte[r8 + 30], 1
        mov edx, 0
        cmove edx, edi
        mov dword[rax + 4*r9], edx
        inc r9
        jmp cmm_LBB93_23
cmm_LBB93_3:
        mov qword[rbp - 48], 0
cmm_LBB93_70:
        mov r8, qword[rbp - 160]
cmm_LBB93_71:
        test r8, r8
        je cmm_LBB93_73
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r8
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB93_73:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r14, qword[rbp - 48]
cmm_LBB93_74:
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB93_24:
        mov qword[rbp - 104], rbx
        mov eax, dword[r8 + 4]
        mov rdx, rax
        shl rdx, 4
        add rdx, 16
        xor edi, edi
        xor r14d, r14d
        mov qword[rbp - 72], 0
        mov qword[rbp - 88], r8
cmm_LBB93_25:
        cmp edi, eax
        jae cmm_LBB93_60
        mov r15d, edi
        shl r15, 4
        mov rax, qword[rbp - 96]
        mov eax, dword[rax + r15]
        cmp rdx, rax
        jne cmm_LBB93_60
        cmp dword[r8 + rdx], 542589266
        jne cmm_LBB93_60
        lea r13, [r8 + rdx]
        cmp dword[r13 + 12], 8
        jne cmm_LBB93_60
        cmp word[r13 + 18], 1
        jne cmm_LBB93_60
        cmp dword[r13 + 20], 44
        jne cmm_LBB93_60
        cmp dword[r13 + 24], 1024
        jne cmm_LBB93_60
        cmp dword[r13 + 28], 1068
        jne cmm_LBB93_60
        mov ebx, dword[r8 + rdx + 4]
        test ebx, ebx
        je cmm_LBB93_60
        mov eax, dword[r8 + rdx + 8]
        mov dword[rbp - 52], eax
        test eax, eax
        je cmm_LBB93_60
        cmp r12d, ebx
        jb cmm_LBB93_60
        mov eax, esi
        sub eax, dword[rbp - 52]
        jb cmm_LBB93_60
        add r15, qword[rbp - 96]
        mov ecx, r12d
        sub ecx, ebx
        cmp dword[r15 + 4], ecx
        ja cmm_LBB93_60
        cmp dword[r15 + 8], eax
        ja cmm_LBB93_60
        mov r9d, dword[r13 + 32]
        mov eax, dword[rbp - 52]
        imul eax, ebx
        mov qword[rbp - 144], r9
        cmp r9d, eax
        jne cmm_LBB93_60
        mov qword[rbp - 136], rdi
        mov edi, r12d
        mov qword[rbp - 128], rdx
        push 3
        pop rdx
        call _ZL10img_createjjj
        mov rcx, qword[rbp - 88]
        test rax, rax
        je cmm_LBB93_60
        mov rdx, rax
        test r14, r14
        je cmm_LBB93_42
        mov qword[r14 + 16], rdx
        jmp cmm_LBB93_44
cmm_LBB93_42:
        mov qword[rbp - 72], rdx
cmm_LBB93_44:
        mov qword[rdx + 24], r14
        xor eax, eax
        cmp dword[rcx + 4], 2
        setae al
        mov dword[rdx + 64], eax
        movzx eax, word[r15 + 12]
        mov dword[rdx + 68], eax
        mov rdi, qword[rdx + 40]
        mov rsi, qword[rbp - 64]
        mov r14, rdx
        mov rdx, qword[rbp - 112]
        call _ZL6memmovmmj
        movzx eax, byte[r15 + 14]
        mov ecx, eax
        shr ecx, 2
        and ecx, 7
        mov edx, dword[r13 + 28]
        add rdx, r13
        mov qword[rbp - 120], r14
        mov rsi, qword[r14 + 40]
        xor edi, edi
        test al, 1
        mov r8d, 0
        cmove r8d, dword[rbp - 48]
cmm_LBB93_45:
        cmp edi, dword[rbp - 52]
        je cmm_LBB93_58
        xor r9d, r9d
cmm_LBB93_47:
        cmp ebx, r9d
        je cmm_LBB93_48
        mov r10d, dword[r15 + 8]
        add r10d, edi
        imul r10d, r12d
        add r10d, dword[r15 + 4]
        add r10, r9
        movzx r11d, byte[rdx + r9]
        test al, 1
        je cmm_LBB93_51
        cmp byte[r15 + 15], r11b
        je cmm_LBB93_52
cmm_LBB93_51:
        mov r11d, dword[r13 + 4*r11 + 44]
        mov r14d, -16777216
        or r11d, r14d
        mov r14d, r10d
        mov dword[rsi + 4*r14], r11d
cmm_LBB93_52:
        cmp ecx, 3
        je cmm_LBB93_57
        mov r10d, r10d
        cmp ecx, 2
        jne cmm_LBB93_55
        mov r11d, r8d
        jmp cmm_LBB93_56
cmm_LBB93_55:
        mov r11d, dword[rsi + 4*r10]
cmm_LBB93_56:
        mov r14, qword[rbp - 64]
        mov dword[r14 + 4*r10], r11d
cmm_LBB93_57:
        inc r9
        jmp cmm_LBB93_47
cmm_LBB93_48:
        inc edi
        add rdx, r9
        jmp cmm_LBB93_45
cmm_LBB93_58:
        mov rdi, qword[rbp - 136]
        inc edi
        mov r8, qword[rbp - 88]
        mov eax, dword[r8 + 4]
        cmp edi, eax
        je cmm_LBB93_61
        mov rdx, qword[rbp - 128]
        mov rcx, qword[rbp - 144]
        add rdx, rcx
        add rdx, 1071
        and rdx, -4
        mov r14, qword[rbp - 120]
        mov rsi, qword[rbp - 80]
        jmp cmm_LBB93_25
cmm_LBB93_60:
        mov rdi, qword[rbp - 72]
        call _ZL11img_destroym
        mov qword[rbp - 48], 0
cmm_LBB93_62:
        mov rsi, qword[rbp - 64]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
        mov rbx, qword[rbp - 104]
        jmp cmm_LBB93_70
cmm_LBB93_61:
        mov rax, qword[rbp - 72]
        mov qword[rbp - 48], rax
        jmp cmm_LBB93_62
_ZL7img_dibPKhjjjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        cmp esi, 40
        jb cmm_LBB94_1
        mov r14, rdi
        mov r15d, dword[rdi]
        cmp r15, 40
        jb cmm_LBB94_1
        mov ebx, ecx
        mov edi, dword[r14 + 4]
        mov r12d, dword[r14 + 8]
        cmp esi, r15d
        setb al
        mov ecx, -65536
        lea r9d, [rdi + rcx]
        cmp r9d, -65535
        setb r10b
        test r12d, r12d
        sete r9b
        or r9b, al
        or r9b, r10b
        add ecx, r12d
        cmp ecx, -131071
        setb al
        or al, r9b
        jne cmm_LBB94_1
        cmp word[r14 + 12], 1
        jne cmm_LBB94_1
        cmp dword[r14 + 16], 0
        je cmm_LBB94_7
cmm_LBB94_1:
        xor r13d, r13d
cmm_LBB94_2:
        mov rax, r13
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB94_7:
        movzx ecx, word[r14 + 14]
        mov eax, ecx
        and eax, -17
        cmp eax, 8
        je cmm_LBB94_10
        xor r13d, r13d
        cmp ecx, 32
        ja cmm_LBB94_2
        mov eax, ecx
        mov r9, 4294967314
        bt r9, rax
        jae cmm_LBB94_2
cmm_LBB94_10:
        mov r10d, dword[r14 + 32]
        cmp cx, 8
        ja cmm_LBB94_12
        push 1
        pop rax
        shl eax, cl
        test r10d, r10d
        cmove r10d, eax
        cmp r10d, eax
        ja cmm_LBB94_1
cmm_LBB94_12:
        mov eax, esi
        sub eax, r15d
        shr eax, 2
        cmp r10d, eax
        ja cmm_LBB94_1
        lea eax, [r15 + 4*r10]
        test ebx, ebx
        je cmm_LBB94_15
        mov r9d, edi
        xor r9d, ebx
        lea edx, [r8 + r8]
        xor edx, r12d
        or edx, r9d
        mov edx, eax
        jne cmm_LBB94_1
cmm_LBB94_15:
        cmp edx, eax
        setb al
        sub esi, edx
        setb r9b
        or r9b, al
        jne cmm_LBB94_1
        mov r9d, r12d
        neg r9d
        cmovs r9d, r12d
        test ebx, ebx
        cmovne r9d, r8d
        mov r11d, edi
        imul r11d, ecx
        add r11d, 31
        shr r11d, 3
        and r11d, -4
        mov rax, r9
        imul rax, r11
        cmp rax, rsi
        ja cmm_LBB94_1
        lea eax, [rdi + 31]
        shr eax, 3
        and eax, 16380
        mov dword[rbp - 52], eax
        test ebx, ebx
        sete al
        mov r13d, edx
        add r13, r14
        mov edx, r11d
        imul edx, r9d
        mov qword[rbp - 48], rdx
        cmp ecx, 32
        setne dl
        or dl, al
        jne cmm_LBB94_22
        push 3
        pop rax
cmm_LBB94_19:
        cmp rax, qword[rbp - 48]
        jae cmm_LBB94_22
        cmp byte[r13 + rax], 0
        lea rax, [rax + 4]
        je cmm_LBB94_19
        mov al, 1
        mov qword[rbp - 64], rax
        jmp cmm_LBB94_25
cmm_LBB94_22:
        test ebx, ebx
        je cmm_LBB94_23
        imul r8d, dword[rbp - 52]
        sub esi, dword[rbp - 48]
        mov qword[rbp - 64], 0
        cmp r8d, esi
        ja cmm_LBB94_1
        jmp cmm_LBB94_25
cmm_LBB94_23:
        mov qword[rbp - 64], 0
cmm_LBB94_25:
        mov qword[rbp - 88], r13
        mov qword[rbp - 120], r11
        mov qword[rbp - 136], r10
        mov dword[rbp - 56], ecx
        cmp ebx, 1
        push 2
        pop rdx
        sbb edx, -1
        mov qword[rbp - 96], rdi
        mov qword[rbp - 128], r9
        mov esi, r9d
        call _ZL10img_createjjj
        xor esi, esi
        test rax, rax
        je cmm_LBB94_1
        mov r13, rax
        mov rax, qword[rbp - 48]
        add rax, qword[rbp - 88]
        mov qword[rbp - 48], rax
        push -1
        pop rax
        mov ecx, dword[rbp - 56]
        shl eax, cl
        mov edx, ecx
        shr edx, 3
        mov dword[rbp - 76], edx
        not eax
        mov dword[rbp - 72], eax
        add r14, r15
        mov rax, qword[rbp - 96]
cmm_LBB94_27:
        mov rdx, qword[rbp - 128]
        cmp esi, edx
        je cmm_LBB94_2
        mov edi, esi
        not edi
        add edi, edx
        test r12d, r12d
        mov qword[rbp - 104], rsi
        cmovs edi, esi
        mov edx, edi
        imul edx, dword[rbp - 120]
        add rdx, qword[rbp - 88]
        mov qword[rbp - 112], rdx
        imul edi, dword[rbp - 52]
        mov dword[rbp - 68], edi
        xor r8d, r8d
        xor r9d, r9d
        xor r15d, r15d
cmm_LBB94_29:
        cmp rax, r15
        je cmm_LBB94_38
        mov eax, r9d
        mov rdi, qword[rbp - 112]
        cmp cx, 8
        ja cmm_LBB94_33
        mov eax, r8d
        shr eax, 3
        mov rdx, qword[rbp - 112]
        movzx eax, byte[rdx + rax]
        mov edx, r8d
        and edx, 7
        add edx, ecx
        mov cl, 8
        sub cl, dl
        shr eax, cl
        and eax, dword[rbp - 72]
        cmp eax, dword[rbp - 136]
        jae cmm_LBB94_39
        shl eax, 2
        mov rdi, r14
cmm_LBB94_33:
        mov edx, eax
        movzx ecx, word[rdi + rdx]
        movzx eax, byte[rdi + rdx + 2]
        shl eax, 16
        or eax, ecx
        cmp byte[rbp - 64], 0
        mov qword[rbp - 144], r8
        mov dword[rbp - 80], r9d
        je cmm_LBB94_35
        movzx ecx, byte[rdi + rdx + 3]
        shl ecx, 24
        or eax, ecx
        jmp cmm_LBB94_37
cmm_LBB94_35:
        test ebx, ebx
        je cmm_LBB94_37
        mov ecx, r15d
        shr ecx, 3
        add ecx, dword[rbp - 68]
        mov rdx, qword[rbp - 48]
        movzx edx, byte[rdx + rcx]
        mov ecx, r15d
        and cl, 7
        shl edx, cl
        lea ecx, [rax - 16777216]
        test dl, dl
        cmovs ecx, eax
        mov eax, ecx
cmm_LBB94_37:
        mov rdi, r13
        mov esi, r15d
        mov rdx, qword[rbp - 104]
        mov ecx, eax
        call _ZL9img_storeP12libimg_imagejjj
        inc r15
        mov r9d, dword[rbp - 80]
        add r9d, dword[rbp - 76]
        mov ecx, dword[rbp - 56]
        mov r8, qword[rbp - 144]
        add r8d, ecx
        mov rax, qword[rbp - 96]
        jmp cmm_LBB94_29
cmm_LBB94_38:
        mov rsi, qword[rbp - 104]
        inc esi
        jmp cmm_LBB94_27
cmm_LBB94_39:
        mov rdi, r13
        call _ZL11img_destroym
        jmp cmm_LBB94_1
_ZL12img_read_pngPKhj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 248
        cmp esi, 45
        jb cmm_LBB95_8
        mov r15d, esi
        mov r12, rdi
        call _ZL6img_bePKh
        cmp eax, -1991225785
        jne cmm_LBB95_8
        lea rdi, [r12 + 4]
        call _ZL6img_bePKh
        cmp eax, 218765834
        jne cmm_LBB95_8
        lea rdi, [r12 + 8]
        call _ZL6img_bePKh
        cmp eax, 13
        jne cmm_LBB95_8
        lea rdi, [r12 + 12]
        call _ZL6img_bePKh
        cmp eax, 1229472850
        jne cmm_LBB95_8
        cmp byte[r12 + 26], 0
        jne cmm_LBB95_8
        cmp byte[r12 + 27], 0
        jne cmm_LBB95_8
        cmp byte[r12 + 28], 1
        jbe cmm_LBB95_10
cmm_LBB95_8:
        xor r13d, r13d
cmm_LBB95_9:
        mov rax, r13
        add rsp, 248
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB95_10:
        lea rdi, [r12 + 16]
        call _ZL6img_bePKh
        mov ebx, eax
        lea rdi, [r12 + 20]
        call _ZL6img_bePKh
        mov edx, -65536
        lea ecx, [rbx + rdx]
        xor r13d, r13d
        cmp ecx, -65535
        jb cmm_LBB95_9
        add edx, eax
        cmp edx, -65535
        jb cmm_LBB95_9
        mov ecx, eax
        imul ecx, ebx
        cmp ecx, 16777215
        ja cmm_LBB95_9
        movzx ecx, byte[r12 + 24]
        movzx r10d, byte[r12 + 25]
        push 1
        pop r9
        mov r8b, 1
        test r10d, r10d
        je cmm_LBB95_19
        cmp r10d, 6
        je cmm_LBB95_20
        cmp r10d, 3
        je cmm_LBB95_19
        cmp r10d, 4
        je cmm_LBB95_23
        cmp r10d, 2
        jne cmm_LBB95_8
        push 3
        jmp cmm_LBB95_21
cmm_LBB95_19:
        mov sil, 1
        jmp cmm_LBB95_24
cmm_LBB95_20:
        push 4
cmm_LBB95_21:
        pop r9
        xor esi, esi
        xor r8d, r8d
        jmp cmm_LBB95_24
cmm_LBB95_23:
        push 2
        pop r9
        xor esi, esi
cmm_LBB95_24:
        cmp ecx, 8
        je cmm_LBB95_29
        cmp ecx, 16
        mov rdi, rcx
        sete cl
        cmp r10b, 3
        setne dl
        test cl, dl
        mov rcx, rdi
        jne cmm_LBB95_29
        test sil, sil
        je cmm_LBB95_8
        xor r13d, r13d
        cmp ecx, 4
        ja cmm_LBB95_9
        mov rdx, rcx
        push 22
        pop rcx
        bt ecx, edx
        mov rcx, rdx
        jae cmm_LBB95_9
cmm_LBB95_29:
        mov r14d, r10d
        mov dword[rbp - 60], r9d
        mov dword[rbp - 208], r8d
        mov qword[rbp - 160], rcx
        mov qword[rbp - 120], rax
        mov edi, r15d
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 200], rax
        test rax, rax
        je cmm_LBB95_8
        mov qword[rbp - 128], rbx
        mov r9d, r14d
        test r9b, -5
        sete byte[rbp - 96]
        push 1
        pop rax
        mov rcx, qword[rbp - 160]
        shl eax, cl
        mov dword[rbp - 192], eax
        push 8
        pop r10
        mov dword[rbp - 56], 0
        xor r13d, r13d
        mov dword[rbp - 64], 0
        mov dword[rbp - 104], 0
        xor esi, esi
        mov qword[rbp - 136], 0
        mov dword[rbp - 100], r14d
cmm_LBB95_31:
        mov qword[rbp - 80], rsi
        mov ebx, r15d
        sub ebx, r10d
        cmp ebx, 12
        jb cmm_LBB95_129
        mov qword[rbp - 144], r10
        mov r14d, r10d
        lea rdi, [r12 + r14]
        call _ZL6img_bePKh
        mov qword[rbp - 88], rax
        mov qword[rbp - 48], r14
        add r14, r12
        add r14, 4
        mov rdi, r14
        call _ZL6img_bePKh
        mov rcx, qword[rbp - 88]
        mov dword[rbp - 72], eax
        add ebx, -12
        cmp ecx, ebx
        ja cmm_LBB95_129
        mov rax, qword[rbp - 48]
        add rax, r12
        add rax, 8
        mov qword[rbp - 48], rax
        lea esi, [rcx + 4]
        mov qword[rbp - 168], r14
        mov rdi, r14
        mov rbx, rcx
        call _ZL7img_crcPKhj
        mov r14d, eax
        mov edi, ebx
        add rdi, qword[rbp - 48]
        call _ZL6img_bePKh
        cmp r14d, eax
        mov ebx, dword[rbp - 104]
        jne cmm_LBB95_129
        mov edi, r13d
        mov eax, dword[rbp - 72]
        cmp eax, 1229209940
        mov r9d, dword[rbp - 100]
        mov rsi, qword[rbp - 80]
        mov r10, qword[rbp - 144]
        je cmm_LBB95_55
        cmp eax, 1229472850
        mov r8, qword[rbp - 88]
        je cmm_LBB95_41
        cmp eax, 1347179589
        je cmm_LBB95_48
        cmp eax, 1951551059
        je cmm_LBB95_42
        cmp eax, 1229278788
        je cmm_LBB95_64
        mov rax, qword[rbp - 168]
        test byte[rax], 32
        je cmm_LBB95_129
        test r13d, r13d
        setne al
        or al, byte[rbp - 56]
        mov dword[rbp - 56], eax
        jmp cmm_LBB95_63
cmm_LBB95_41:
        cmp r10d, 8
        je cmm_LBB95_63
        jmp cmm_LBB95_129
cmm_LBB95_42:
        test rsi, rsi
        jne cmm_LBB95_129
        test r13d, r13d
        jne cmm_LBB95_129
        mov r13d, 0
        test r8d, r8d
        je cmm_LBB95_130
        xor r13d, r13d
        cmp r9d, 3
        jne cmm_LBB95_57
        cmp r8d, ebx
        ja cmm_LBB95_130
        mov dword[rbp - 64], r8d
        jmp cmm_LBB95_62
cmm_LBB95_48:
        cmp qword[rbp - 136], 0
        jne cmm_LBB95_129
        test r13d, r13d
        jne cmm_LBB95_129
        mov r13d, 0
        test r8d, r8d
        je cmm_LBB95_130
        mov eax, r8d
        xor edx, edx
        push 3
        pop rcx
        div ecx
        test edx, edx
        setne al
        cmp r8d, 769
        setae cl
        or cl, byte[rbp - 96]
        or cl, al
        jne cmm_LBB95_129
        xor r13d, r13d
        mov eax, r8d
        xor edx, edx
        mov cx, 3
        div cx
        movzx ebx, ax
        cmp r9d, 3
        jne cmm_LBB95_54
        cmp dword[rbp - 192], ebx
        jb cmm_LBB95_130
cmm_LBB95_54:
        mov rax, qword[rbp - 48]
        mov qword[rbp - 136], rax
        jmp cmm_LBB95_63
cmm_LBB95_55:
        cmp r9b, 3
        sete al
        cmp qword[rbp - 136], 0
        sete cl
        and cl, al
        mov eax, dword[rbp - 56]
        or al, cl
        test al, 1
        mov rdx, qword[rbp - 88]
        jne cmm_LBB95_129
        add rdi, qword[rbp - 200]
        mov rsi, qword[rbp - 48]
        call _ZL6memmovmmj
        mov r8, qword[rbp - 88]
        add r13d, r8d
        mov dword[rbp - 56], 0
        mov rsi, qword[rbp - 80]
        mov r10, qword[rbp - 144]
        jmp cmm_LBB95_63
cmm_LBB95_57:
        test r9d, r9d
        je cmm_LBB95_60
        cmp r9d, 2
        jne cmm_LBB95_130
        push 6
        pop rax
        mov dword[rbp - 64], eax
        mov rsi, qword[rbp - 48]
        cmp r8d, 6
        jne cmm_LBB95_130
        jmp cmm_LBB95_63
cmm_LBB95_60:
        cmp r8d, 2
        jne cmm_LBB95_130
        push 2
        pop rax
        mov dword[rbp - 64], eax
cmm_LBB95_62:
        mov rsi, qword[rbp - 48]
cmm_LBB95_63:
        mov dword[rbp - 104], ebx
        add r10d, r8d
        add r10d, 12
        jmp cmm_LBB95_31
cmm_LBB95_64:
        mov qword[rbp - 48], rdi
        add r15d, -12
        xor r10d, r15d
        or r10d, r8d
        sete al
        test r13d, r13d
        setne cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB95_129
        movzx r12d, byte[r12 + 28]
        mov rsi, qword[rbp - 120]
        lea r15d, [rsi - 1]
        test r12, r12
        lea rdx, [rbp - 284]
        mov rax, qword[rbp - 128]
        mov dword[rdx], eax
        mov eax, dword[rbp - 60]
        mov dword[rdx + 4], eax
        push 7
        pop rcx
        cmove rcx, r12
        mov rax, qword[rbp - 160]
        mov dword[rdx + 8], eax
        xor ebx, ebx
        lea rdx, [_ZZL12img_read_pngPKhjE6passes]
        mov qword[rbp - 112], r12
        mov qword[rbp - 240], rcx
cmm_LBB95_66:
        cmp r12, rcx
        ja cmm_LBB95_71
        movzx eax, byte[rdx + 4*r12]
        cmp dword[rbp - 128], eax
        jbe cmm_LBB95_70
        movzx r13d, byte[rdx + 4*r12 + 1]
        cmp esi, r13d
        jbe cmm_LBB95_70
        movzx ecx, byte[rdx + 4*r12 + 2]
        movzx r14d, byte[rdx + 4*r12 + 3]
        mov edx, r14d
        shl edx, 24
        shl ecx, 16
        or ecx, edx
        mov esi, r13d
        shl esi, 8
        or esi, ecx
        or esi, eax
        lea rdi, [rbp - 284]
        call _ZZL12img_read_pngPKhjENK3$_0clEZL12img_read_pngS0_jE4Pass
        mov rsi, qword[rbp - 120]
        mov ecx, eax
        lea eax, [r15 + r14]
        sub eax, r13d
        xor edx, edx
        div r14d
        lea rdx, [_ZZL12img_read_pngPKhjE6passes]
        imul rax, rcx
        mov rcx, qword[rbp - 240]
        add rbx, rax
cmm_LBB95_70:
        inc r12
        jmp cmm_LBB95_66
cmm_LBB95_71:
        mov rdi, rbx
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 176], rax
        test rax, rax
        je cmm_LBB95_129
        mov rdi, qword[rbp - 200]
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rbp - 176]
        mov rcx, rbx
        call cmm_inflate
        test eax, eax
        jne cmm_LBB95_132
        push 3
        pop rdx
        mov rdi, qword[rbp - 128]
        mov rsi, qword[rbp - 120]
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB95_132
        mov r13, rax
        mov esi, dword[rbp - 60]
        mov edi, esi
        mov rcx, qword[rbp - 160]
        imul edi, ecx
        add edi, 7
        shr edi, 3
        mov edx, dword[rbp - 100]
        cmp edx, 3
        sete al
        cmp cl, 8
        setb r8b
        or r8b, al
        mov byte[rbp - 56], r8b
        mov ebx, ecx
        shr ebx, 3
        mov eax, edx
        and al, -3
        mov byte[rbp - 49], al
        mov eax, edi
        sub eax, ebx
        mov qword[rbp - 264], rax
        push -1
        pop rax
        shl eax, cl
        not eax
        mov dword[rbp - 152], eax
        mov dword[rbp - 144], edi
        mov eax, edi
        mov r12d, esi
        push 1
        pop rcx
        mov qword[rbp - 272], rax
        sub rcx, rax
        mov qword[rbp - 248], rcx
        neg r12
        mov rax, qword[rbp - 176]
        mov qword[rbp - 72], rax
cmm_LBB95_75:
        mov rax, qword[rbp - 240]
        cmp qword[rbp - 112], rax
        ja cmm_LBB95_133
        mov rax, qword[rbp - 112]
        lea rcx, [_ZZL12img_read_pngPKhjE6passes]
        movzx eax, byte[rcx + 4*rax]
        mov dword[rbp - 148], eax
        cmp dword[rbp - 128], eax
        jbe cmm_LBB95_128
        mov rax, qword[rbp - 112]
        lea rcx, [_ZZL12img_read_pngPKhjE6passes]
        movzx eax, byte[rcx + 4*rax + 1]
        mov dword[rbp - 92], eax
        cmp dword[rbp - 120], eax
        jbe cmm_LBB95_128
        mov rax, qword[rbp - 112]
        lea rcx, [_ZZL12img_read_pngPKhjE6passes]
        movzx edx, byte[rcx + 4*rax + 2]
        movzx eax, byte[rcx + 4*rax + 3]
        mov dword[rbp - 204], eax
        shl eax, 24
        mov dword[rbp - 96], edx
        mov ecx, edx
        shl ecx, 16
        or ecx, eax
        mov r14d, dword[rbp - 92]
        mov esi, r14d
        shl esi, 8
        or esi, ecx
        add esi, dword[rbp - 148]
        lea rdi, [rbp - 284]
        call _ZZL12img_read_pngPKhjENK3$_0clEZL12img_read_pngS0_jE4Pass
        mov edx, eax
        dec eax
        mov qword[rbp - 192], rax
        mov rcx, qword[rbp - 72]
        mov rax, rcx
        sub rax, rdx
        inc rax
        mov qword[rbp - 184], rax
        mov rax, qword[rbp - 248]
        add rcx, rax
        mov qword[rbp - 232], rcx
        mov qword[rbp - 216], rdx
        sub rcx, rdx
        mov qword[rbp - 224], rcx
        mov dword[rbp - 48], r14d
cmm_LBB95_79:
        mov eax, dword[rbp - 48]
        cmp eax, dword[rbp - 120]
        jae cmm_LBB95_128
        mov rax, qword[rbp - 72]
        mov al, byte[rax]
        cmp al, 4
        ja cmm_LBB95_131
        test al, al
        je cmm_LBB95_99
        xor ecx, ecx
cmm_LBB95_83:
        cmp qword[rbp - 192], rcx
        je cmm_LBB95_99
        cmp rcx, qword[rbp - 272]
        jae cmm_LBB95_87
        xor edx, edx
        mov edi, 0
        mov esi, 0
        mov r8d, dword[rbp - 48]
        cmp r8d, dword[rbp - 92]
        jbe cmm_LBB95_90
        mov rdx, qword[rbp - 184]
        mov dil, byte[rdx + rcx]
        xor edx, edx
        jmp cmm_LBB95_89
cmm_LBB95_87:
        xor edi, edi
        mov rdx, qword[rbp - 232]
        mov dl, byte[rdx + rcx]
        mov esi, dword[rbp - 48]
        cmp esi, dword[rbp - 92]
        jbe cmm_LBB95_89
        mov rsi, qword[rbp - 184]
        mov dil, byte[rsi + rcx]
        mov rsi, qword[rbp - 224]
        movzx esi, byte[rsi + rcx]
        jmp cmm_LBB95_90
cmm_LBB95_89:
        xor esi, esi
cmm_LBB95_90:
        movzx edx, dl
        cmp al, 1
        je cmm_LBB95_98
        movzx edi, dil
        movzx r8d, al
        cmp r8d, 3
        je cmm_LBB95_94
        cmp r8d, 2
        jne cmm_LBB95_95
        mov edx, edi
        jmp cmm_LBB95_98
cmm_LBB95_94:
        add edx, edi
        shr edx, 1
        jmp cmm_LBB95_98
cmm_LBB95_95:
        mov r9d, esi
        sub r9d, edi
        mov r8d, edi
        sub r8d, esi
        cmovb r8d, r9d
        mov r10d, esi
        sub r10d, edx
        mov r9d, edx
        sub r9d, esi
        cmovb r9d, r10d
        lea r10d, [rdx + rdi]
        mov r11d, esi
        add r11d, esi
        mov r14d, r11d
        sub r14d, r10d
        sub r10d, r11d
        cmovb r10d, r14d
        cmp r9d, r10d
        ja cmm_LBB95_97
        mov esi, edi
cmm_LBB95_97:
        cmp r8d, r10d
        cmova edx, esi
        cmp r8d, r9d
        cmova edx, esi
cmm_LBB95_98:
        mov rsi, qword[rbp - 72]
        add byte[rsi + rcx + 1], dl
        inc rcx
        jmp cmm_LBB95_83
cmm_LBB95_99:
        mov rax, qword[rbp - 72]
        lea rcx, [rax + 1]
        mov qword[rbp - 168], rcx
        mov rcx, qword[rbp - 216]
        add rax, rcx
        mov qword[rbp - 256], rax
        mov dword[rbp - 88], 0
        mov r14d, dword[rbp - 148]
        xor r15d, r15d
cmm_LBB95_100:
        cmp r14d, dword[rbp - 128]
        jae cmm_LBB95_127
        cmp byte[rbp - 56], 0
        je cmm_LBB95_106
        mov r8d, r15d
        mov eax, r15d
        mov rdx, qword[rbp - 160]
        imul eax, edx
        mov ecx, eax
        shr ecx, 3
        mov rsi, qword[rbp - 168]
        movzx edi, byte[rsi + rcx]
        and eax, 7
        add eax, edx
        mov cl, 8
        sub cl, al
        shr edi, cl
        and edi, dword[rbp - 152]
        cmp dword[rbp - 100], 3
        jne cmm_LBB95_121
        cmp edi, dword[rbp - 104]
        jae cmm_LBB95_131
        mov eax, edi
        lea rdx, [rax + 2*rax]
        mov rsi, qword[rbp - 136]
        movzx eax, byte[rsi + rdx]
        movzx ecx, byte[rsi + rdx + 1]
        movzx edx, byte[rsi + rdx + 2]
        mov esi, 255
        cmp edi, dword[rbp - 64]
        jae cmm_LBB95_125
        mov rsi, qword[rbp - 80]
        movzx esi, byte[rsi + rdi]
        jmp cmm_LBB95_125
cmm_LBB95_106:
        mov dword[rbp - 60], r15d
        mov eax, r15d
        imul eax, dword[rbp - 144]
        mov rcx, qword[rbp - 168]
        lea rdi, [rcx + rax]
        movzx eax, byte[rcx + rax]
        mov ecx, eax
        mov edx, eax
        cmp byte[rbp - 208], 0
        jne cmm_LBB95_108
        movzx ecx, byte[rdi + rbx]
        movzx edx, byte[rdi + 2*rbx]
cmm_LBB95_108:
        mov esi, 255
        cmp byte[rbp - 49], 4
        jne cmm_LBB95_110
        mov rsi, qword[rbp - 264]
        movzx esi, byte[rdi + rsi]
cmm_LBB95_110:
        cmp qword[rbp - 80], 0
        je cmm_LBB95_120
        mov edi, dword[rbp - 88]
        add rdi, qword[rbp - 72]
        xor r8d, r8d
        xor esi, esi
        mov r15, qword[rbp - 80]
cmm_LBB95_112:
        inc r8
        mov r9, rbx
        imul r9, r8
cmm_LBB95_113:
        lea r10, [r12 + r8]
        cmp r10, 1
        je cmm_LBB95_120
        xor r10d, r10d
        cmp ebx, 2
        jne cmm_LBB95_116
        movzx r10d, byte[rdi + 2*r8 - 1]
cmm_LBB95_116:
        movzx r11d, byte[r15 + 2*r8 - 2]
        cmp r10d, r11d
        jne cmm_LBB95_119
        mov r10b, byte[r15 + 2*r8 - 1]
        inc r8
        cmp r10b, byte[rdi + r9]
        lea r9, [r9 + rbx]
        je cmm_LBB95_113
        dec r8
cmm_LBB95_119:
        mov esi, 255
        jmp cmm_LBB95_112
cmm_LBB95_120:
        mov r15d, dword[rbp - 60]
        jmp cmm_LBB95_126
cmm_LBB95_121:
        imul eax, edi, 255
        xor edx, edx
        div dword[rbp - 152]
        mov esi, 255
        cmp qword[rbp - 80], 0
        je cmm_LBB95_124
        mov rcx, qword[rbp - 80]
        cmp byte[rcx], 0
        jne cmm_LBB95_124
        mov rcx, qword[rbp - 80]
        movzx ecx, byte[rcx + 1]
        cmp edi, ecx
        mov ecx, 0
        cmove esi, ecx
cmm_LBB95_124:
        mov ecx, eax
        mov edx, eax
cmm_LBB95_125:
        mov r15d, r8d
cmm_LBB95_126:
        shl esi, 24
        or esi, edx
        shl eax, 16
        shl ecx, 8
        or ecx, eax
        or ecx, esi
        mov rdi, r13
        mov esi, r14d
        mov edx, dword[rbp - 48]
        call _ZL9img_storeP12libimg_imagejjj
        add r14d, dword[rbp - 96]
        inc r15d
        mov eax, dword[rbp - 88]
        add eax, dword[rbp - 144]
        mov dword[rbp - 88], eax
        jmp cmm_LBB95_100
cmm_LBB95_127:
        mov eax, dword[rbp - 48]
        add eax, dword[rbp - 204]
        mov dword[rbp - 48], eax
        mov rax, qword[rbp - 216]
        add qword[rbp - 184], rax
        add qword[rbp - 224], rax
        add qword[rbp - 232], rax
        mov rax, qword[rbp - 256]
        mov qword[rbp - 72], rax
        jmp cmm_LBB95_79
cmm_LBB95_128:
        inc qword[rbp - 112]
        jmp cmm_LBB95_75
cmm_LBB95_129:
        xor r13d, r13d
cmm_LBB95_130:
        mov rsi, qword[rbp - 200]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
        jmp cmm_LBB95_9
cmm_LBB95_131:
        mov rdi, r13
        call _ZL11img_destroym
cmm_LBB95_132:
        xor r13d, r13d
cmm_LBB95_133:
        mov rsi, qword[rbp - 176]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
        jmp cmm_LBB95_130
_ZN8kiv_tiffL10tiff_dwordEPKhi:
        push rbp
        mov rbp, rsp
        test esi, esi
        je cmm_LBB96_2
        mov eax, dword[rdi]
        bswap eax
        jmp cmm_LBB96_3
cmm_LBB96_2:
        mov eax, dword[rdi]
cmm_LBB96_3:
        pop rbp
        ret
_ZN8kiv_tiffL11tiff_scalarEPKNS_4TiffENS_3TagEj:
        push rbp
        mov rbp, rsp
        mov eax, esi
        shl rax, 4
        mov ecx, dword[rdi + rax + 32]
        cmp ecx, 1
        jne cmm_LBB97_1
        xor edx, edx
        pop rbp
        jmp _ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj
cmm_LBB97_1:
        xor eax, eax
        neg ecx
        sbb eax, eax
        or eax, edx
        pop rbp
        ret
_ZN8kiv_tiffL10tiff_valueEPKNS_4TiffENS_3TagEj:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, esi
        shl rcx, 4
        mov edi, edx
        mov edx, dword[rax + rcx + 36]
        imul rdi, rdx
        add rdi, qword[rax + rcx + 24]
        mov esi, dword[rax + 16]
        cmp rdx, 2
        jne cmm_LBB98_5
        test esi, esi
        je cmm_LBB98_3
        movzx eax, word[rdi]
        rol ax, 8
        jmp cmm_LBB98_4
cmm_LBB98_5:
        pop rbp
        jmp _ZN8kiv_tiffL10tiff_dwordEPKhi
cmm_LBB98_3:
        movzx eax, word[rdi]
cmm_LBB98_4:
        movzx eax, ax
        pop rbp
        ret
_ZN8kiv_tiffL9tiff_copyEPhPKhm:
        push rbp
        mov rbp, rsp
        xor eax, eax
cmm_LBB99_1:
        cmp rdx, rax
        je cmm_LBB99_2
        mov cl, byte[rsi + rax]
        mov byte[rdi + rax], cl
        inc rax
        jmp cmm_LBB99_1
cmm_LBB99_2:
        pop rbp
        ret
_ZN8kiv_tiffL11tiff_sampleEPKNS_4TiffEPKhj:
        push rbp
        mov rbp, rsp
        mov r8d, dword[rdi + 288]
        cmp r8d, 8
        je cmm_LBB100_6
        cmp r8d, 16
        jne cmm_LBB100_7
        add edx, edx
        cmp dword[rdi + 16], 0
        je cmm_LBB100_4
        movzx eax, byte[rsi + rdx]
        jmp cmm_LBB100_5
cmm_LBB100_6:
        mov eax, edx
        movzx eax, byte[rsi + rax]
        jmp cmm_LBB100_8
cmm_LBB100_7:
        imul edx, r8d
        mov eax, edx
        shr eax, 3
        movzx esi, byte[rsi + rax]
        and edx, 7
        add edx, r8d
        mov cl, 8
        sub cl, dl
        shr esi, cl
        push -1
        pop rax
        mov ecx, r8d
        shl eax, cl
        not eax
        and eax, esi
        jmp cmm_LBB100_8
cmm_LBB100_4:
        movzx eax, byte[rsi + rdx + 1]
cmm_LBB100_5:
        movzx eax, ax
cmm_LBB100_8:
        pop rbp
        ret
_ZN7kiv_xcfL9xcf_dwordEPKh:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        bswap eax
        pop rbp
        ret
_ZN7kiv_xcfL12xcf_propertyEPNS_6CursorEPjS2_PPKhi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r12, rdi
        mov r15, qword[rdi]
        mov r13, qword[rdi + 8]
        mov rdi, r13
        sub rdi, r15
        xor eax, eax
        cmp rdi, 8
        jb cmm_LBB102_14
        lea rdi, [r15 + 8]
        mov qword[r12], rdi
        test r15, r15
        je cmm_LBB102_14
        mov r14d, r8d
        mov qword[rbp - 48], rcx
        mov qword[rbp - 64], rdi
        mov rdi, r15
        mov rbx, rsi
        mov qword[rbp - 56], rdx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov dword[rbx], eax
        add r15, 4
        mov rdi, r15
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov rdi, qword[rbp - 64]
        mov r15d, eax
        mov rax, qword[rbp - 56]
        mov dword[rax], r15d
        sub r13, rdi
        test r14d, r14d
        je cmm_LBB102_9
        cmp dword[rbx], 1
        jne cmm_LBB102_9
        cmp r13, 4
        jl cmm_LBB102_5
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        lea ecx, [rax - 257]
        cmp ecx, -256
        jb cmm_LBB102_5
        lea ecx, [rax + 4]
        cmp r15d, ecx
        sete cl
        lea eax, [rax + 2*rax]
        add eax, 4
        cmp r15d, eax
        sete dl
        or dl, cl
        cmp dl, 1
        jne cmm_LBB102_5
        mov rcx, qword[rbp - 56]
        mov dword[rcx], eax
        mov r15d, eax
        mov rdi, qword[rbp - 64]
cmm_LBB102_9:
        mov edx, r15d
        cmp r13, rdx
        jae cmm_LBB102_11
        mov rax, qword[rbp - 48]
        and qword[rax], 0
cmm_LBB102_5:
        xor eax, eax
cmm_LBB102_14:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB102_11:
        lea rcx, [rdi + rdx]
        mov qword[r12], rcx
        mov rcx, qword[rbp - 48]
        mov qword[rcx], rdi
        cmp dword[rbx], 0
        je cmm_LBB102_13
        push 1
        pop rax
        jmp cmm_LBB102_14
cmm_LBB102_13:
        xor eax, eax
        test rdx, rdx
        sete al
        jmp cmm_LBB102_14
_ZN7kiv_xcfL10xcf_stringEPNS_6CursorE:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rdi
        mov rdi, qword[rdi]
        mov r12, qword[r14 + 8]
        mov rax, r12
        sub rax, rdi
        xor ebx, ebx
        cmp rax, 4
        jb cmm_LBB103_6
        lea r15, [rdi + 4]
        mov qword[r14], r15
        test rdi, rdi
        je cmm_LBB103_6
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov eax, eax
        sub r12, r15
        cmp r12, rax
        jb cmm_LBB103_6
        lea rcx, [r15 + rax]
        mov qword[r14], rcx
        test rax, rax
        je cmm_LBB103_4
        dec eax
        xor ebx, ebx
        cmp byte[r15 + rax], 0
        sete bl
        jmp cmm_LBB103_6
cmm_LBB103_4:
        push 1
        pop rbx
cmm_LBB103_6:
        mov eax, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZN7kiv_xcfL14xcf_read_levelEPKNS_3XcfEjjjjPNS_5LevelE:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        xor r14d, r14d
        cmp esi, 26
        jb cmm_LBB104_19
        mov r13d, edx
        mov ebx, esi
        mov rdx, qword[rdi + 24]
        mov rax, rdx
        sub rax, rbx
        jbe cmm_LBB104_19
        cmp rax, 16
        jb cmm_LBB104_19
        mov r15, r9
        mov r12d, r8d
        mov qword[rbp - 64], rdx
        mov qword[rbp - 48], rcx
        mov rax, qword[rdi]
        mov qword[rbp - 56], rax
        add rbx, rax
        mov rdi, rbx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, r13d
        jne cmm_LBB104_19
        lea rdi, [rbx + 4]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, dword[rbp - 48]
        jne cmm_LBB104_19
        lea rdi, [rbx + 8]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, r12d
        jne cmm_LBB104_19
        add rbx, 12
        mov rdi, rbx
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, 26
        jb cmm_LBB104_19
        mov r12d, eax
        mov rbx, qword[rbp - 64]
        sub rbx, r12
        jbe cmm_LBB104_19
        cmp rbx, 8
        jb cmm_LBB104_19
        add r12, qword[rbp - 56]
        mov rdi, r12
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        cmp eax, r13d
        jne cmm_LBB104_19
        lea rdi, [r12 + 4]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov rcx, qword[rbp - 48]
        cmp eax, ecx
        jne cmm_LBB104_19
        add r13d, 63
        shr r13d, 6
        mov dword[r15 + 8], r13d
        add ecx, 63
        shr ecx, 6
        mov dword[r15 + 12], ecx
        imul rcx, r13
        lea r13, [4*rcx + 4]
        add rbx, -8
        cmp r13, rbx
        jbe cmm_LBB104_13
        and qword[r15], 0
        jmp cmm_LBB104_19
cmm_LBB104_13:
        add r12, 8
        mov qword[rbp - 48], rcx
        lea rdi, [4*rcx]
        mov qword[r15], r12
        add rdi, r12
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        test eax, eax
        jne cmm_LBB104_19
        add r13, r12
        mov r14, qword[rbp - 56]
        not r14
        add r14, r13
        xor eax, eax
cmm_LBB104_15:
        mov rbx, rax
        cmp qword[rbp - 48], rax
        je cmm_LBB104_18
        mov rdi, r12
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov ecx, eax
        cmp r14, rcx
        jae cmm_LBB104_18
        lea rax, [rbx + 1]
        add r12, 4
        mov r14, rcx
        cmp qword[rbp - 64], rcx
        ja cmm_LBB104_15
cmm_LBB104_18:
        xor r14d, r14d
        cmp rbx, qword[rbp - 48]
        setae r14b
cmm_LBB104_19:
        mov eax, r14d
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZN7kiv_xcfL13xcf_read_tileEPKNS_3XcfEPKNS_5LevelEmjjPh:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 56], r9
        mov dword[rbp - 44], r8d
        mov r14d, ecx
        mov rbx, rdx
        mov r12, rdi
        mov r15, qword[rsi]
        lea rdi, [r15 + 4*rdx]
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        mov r13d, eax
        lea rdi, [r15 + 4*rbx]
        add rdi, 4
        call _ZN7kiv_xcfL9xcf_dwordEPKh
        test eax, eax
        je cmm_LBB105_2
        mov edx, eax
        jmp cmm_LBB105_3
cmm_LBB105_2:
        mov rdx, qword[r12 + 24]
cmm_LBB105_3:
        mov rcx, qword[r12]
        mov esi, r13d
        lea r9, [rcx + rsi]
        cmp dword[r12 + 48], 0
        mov eax, dword[rbp - 44]
        je cmm_LBB105_23
        add rcx, rdx
        push 1
        pop rdx
        mov rsi, qword[rbp - 56]
        xor edi, edi
cmm_LBB105_5:
        cmp rdi, rax
        je cmm_LBB105_6
        mov qword[rbp - 64], rdi
        xor r8d, r8d
cmm_LBB105_8:
        mov r12d, r14d
        sub r12d, r8d
        jbe cmm_LBB105_22
        cmp rcx, r9
        je cmm_LBB105_10
        test r9, r9
        je cmm_LBB105_10
        lea r11, [r9 + 1]
        movzx r10d, byte[r9]
        lea edi, [r10 - 127]
        cmp dil, 1
        ja cmm_LBB105_15
        mov rdi, rcx
        sub rdi, r11
        cmp rdi, 2
        jb cmm_LBB105_10
        movzx edi, word[r9 + 1]
        add r9, 3
        rol di, 8
        movzx ebx, di
        mov r11, r9
        jmp cmm_LBB105_16
cmm_LBB105_15:
        mov edi, 256
        sub edi, r10d
        lea ebx, [r10 + 1]
        test r10b, r10b
        cmovs ebx, edi
cmm_LBB105_16:
        lea edi, [rbx - 1]
        cmp edi, r12d
        jae cmm_LBB105_10
        test r10b, r10b
        mov r12d, ebx
        mov r9, rdx
        cmovs r9, r12
        mov rdi, rcx
        sub rdi, r11
        cmp r9, rdi
        ja cmm_LBB105_10
        mov r13d, r8d
        imul r13d, dword[rbp - 44]
        add r13, rsi
        xor edi, edi
cmm_LBB105_19:
        cmp r12, rdi
        je cmm_LBB105_21
        test r10b, r10b
        mov r15d, 0
        cmovs r15, rdi
        mov r15b, byte[r11 + r15]
        mov byte[r13], r15b
        inc rdi
        add r13, rax
        jmp cmm_LBB105_19
cmm_LBB105_21:
        add r11, r9
        add ebx, r8d
        mov r9, r11
        mov r8d, ebx
        jmp cmm_LBB105_8
cmm_LBB105_22:
        mov rdi, qword[rbp - 64]
        inc rdi
        inc rsi
        jmp cmm_LBB105_5
cmm_LBB105_10:
        xor eax, eax
        jmp cmm_LBB105_24
cmm_LBB105_23:
        mov ecx, r14d
        imul rax, rcx
        sub rdx, rsi
        xor ecx, ecx
        cmp rax, rdx
        cmova r9, rcx
        mov rax, r9
cmm_LBB105_24:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB105_6:
        mov rax, qword[rbp - 56]
        jmp cmm_LBB105_24
_ZN7kiv_xcfL16xcf_adjust_rangeEjjj:
        mov r8d, edx
        mov eax, edi
        shr eax, 16
        mov r10d, 255
        and eax, r10d
        mov ecx, edi
        shr ecx, 8
        and ecx, r10d
        and r10d, edi
        cmp ecx, r10d
        mov r11d, r10d
        cmovb r11d, ecx
        cmova r10d, ecx
        cmp eax, r11d
        cmovb r11d, eax
        cmp eax, r10d
        cmova r10d, eax
        sub r10d, r11d
        jne cmm_LBB106_1
        shl r8d, 16
        mov r9d, esi
        shl r9d, 8
        or r9d, r8d
        or r9d, esi
        jmp cmm_LBB106_6
cmm_LBB106_1:
        push rbp
        mov rbp, rsp
        push rbx
        sub r8d, esi
        mov ebx, r10d
        shr ebx, 1
        xor r9d, r9d
        xor ecx, ecx
cmm_LBB106_2:
        cmp ecx, 23
        ja cmm_LBB106_3
        mov eax, edi
        shr eax, cl
        movzx eax, al
        sub eax, r11d
        imul eax, r8d
        add eax, ebx
        xor edx, edx
        div r10d
        add eax, esi
        shl eax, cl
        or r9d, eax
        add ecx, 8
        jmp cmm_LBB106_2
cmm_LBB106_3:
        pop rbx
        pop rbp
cmm_LBB106_6:
        mov eax, r9d
        ret
_ZL10img_numberRPKhS0_:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
cmm_LBB107_1:
        cmp rcx, rsi
        je cmm_LBB107_2
        movzx eax, byte[rcx]
        lea edx, [rax - 9]
        cmp edx, 5
        jb cmm_LBB107_13
        cmp eax, 32
        je cmm_LBB107_13
        cmp eax, 35
        jne cmm_LBB107_2
cmm_LBB107_9:
        cmp rcx, rsi
        je cmm_LBB107_1
        movzx eax, byte[rcx]
        cmp eax, 10
        je cmm_LBB107_1
        cmp eax, 13
        je cmm_LBB107_1
        inc rcx
        mov qword[rdi], rcx
        jmp cmm_LBB107_9
cmm_LBB107_13:
        inc rcx
        mov qword[rdi], rcx
        jmp cmm_LBB107_1
cmm_LBB107_2:
        xor eax, eax
        xor edx, edx
cmm_LBB107_3:
        cmp rcx, rsi
        je cmm_LBB107_17
        movzx r8d, byte[rcx]
        lea r9d, [r8 - 48]
        cmp r9b, 9
        ja cmm_LBB107_14
        imul edx, edx, 10
        lea r8, [rcx + 1]
        mov qword[rdi], r8
        movzx ecx, byte[rcx]
        add edx, ecx
        add edx, -48
        mov rcx, r8
        cmp edx, 65535
        jbe cmm_LBB107_3
        jmp cmm_LBB107_17
cmm_LBB107_14:
        cmp r8d, 32
        ja cmm_LBB107_17
        mov esi, r8d
        mov r8, 4294983168
        bt r8, rsi
        jae cmm_LBB107_17
        inc rcx
        mov qword[rdi], rcx
        mov eax, edx
cmm_LBB107_17:
        pop rbp
        ret
        align 2, 0x90
_ZZL12img_read_pngPKhjENK3$_0clEZL12img_read_pngS0_jE4Pass:
        push rbp
        mov rbp, rsp
        mov eax, esi
        not eax
        shr esi, 16
        movzx ecx, sil
        or eax, -256
        add eax, ecx
        add eax, dword[rdi]
        xor edx, edx
        div ecx
        imul eax, dword[rdi + 4]
        imul eax, dword[rdi + 8]
        add eax, 7
        shr eax, 3
        inc eax
        pop rbp
        ret
        align 2, 0x90
_ZZL8img_wbmpPKhjENK3$_0clEv:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        mov rdx, qword[rdi + 8]
        mov rsi, qword[rdi + 16]
        xor eax, eax
        push 4
        pop rdi
cmm_LBB109_1:
        dec edi
        je cmm_LBB109_2
        mov r8d, dword[rcx]
        cmp r8d, dword[rdx]
        jae cmm_LBB109_2
        mov r9, qword[rsi]
        lea r10d, [r8 + 1]
        mov dword[rcx], r10d
        movzx r8d, byte[r9 + r8]
        shl eax, 7
        mov r9d, r8d
        and r9d, 127
        or eax, r9d
        test r8b, r8b
        js cmm_LBB109_1
        jmp cmm_LBB109_5
cmm_LBB109_2:
        xor eax, eax
cmm_LBB109_5:
        pop rbp
        ret
_ZN7kiv_xbmL4nextEPNS_9xbm_inputE:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov r14, qword[rdi]
        mov r12, qword[rdi + 8]
        lea rax, [r12 - 2]
        mov rcx, 4294983168
cmm_LBB110_1:
        cmp r14, r12
        jae cmm_LBB110_24
        movzx edi, byte[r14]
        cmp rdi, 32
        ja cmm_LBB110_5
        bt rcx, rdi
        jae cmm_LBB110_5
        inc r14
        jmp cmm_LBB110_1
cmm_LBB110_5:
        mov rdx, r12
        sub rdx, r14
        cmp rdx, 2
        jl cmm_LBB110_20
        cmp dil, 47
        jne cmm_LBB110_20
        movzx edx, byte[r14 + 1]
        cmp edx, 47
        je cmm_LBB110_15
        cmp edx, 42
        jne cmm_LBB110_20
        mov rdx, rax
        sub rdx, r14
        add r14, 4
cmm_LBB110_10:
        cmp rdx, 2
        jl cmm_LBB110_14
        cmp byte[r14 - 2], 42
        jne cmm_LBB110_13
        cmp byte[r14 - 1], 47
        je cmm_LBB110_14
cmm_LBB110_13:
        inc r14
        dec rdx
        jmp cmm_LBB110_10
cmm_LBB110_15:
        inc r14
cmm_LBB110_16:
        cmp r14, r12
        jae cmm_LBB110_17
        lea rdx, [r14 + 1]
        cmp byte[r14], 10
        mov r14, rdx
        jne cmm_LBB110_16
        dec rdx
        mov r14, rdx
        jmp cmm_LBB110_1
cmm_LBB110_14:
        cmp rdx, 2
        cmovl r14, r12
        jmp cmm_LBB110_1
cmm_LBB110_17:
        mov r14, r12
        jmp cmm_LBB110_1
cmm_LBB110_20:
        call _ZN7kiv_xbmL7is_nameEj
        test eax, eax
        je cmm_LBB110_24
        lea rcx, [r14 + 1]
cmm_LBB110_22:
        mov r15, rcx
        cmp rcx, r12
        jae cmm_LBB110_25
        movzx edi, byte[r15]
        call _ZN7kiv_xbmL7is_nameEj
        lea rcx, [r15 + 1]
        test eax, eax
        jne cmm_LBB110_22
        jmp cmm_LBB110_25
cmm_LBB110_24:
        cmp r14, r12
        mov r15, r14
        adc r15, 0
cmm_LBB110_25:
        mov qword[rbx], r15
        sub r15d, r14d
        mov rax, r14
        mov edx, r15d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor esi, esi
cmm_LBB111_1:
        cmp rcx, rsi
        je cmm_LBB111_6
        mov al, byte[rdx + rsi]
        test al, al
        je cmm_LBB111_5
        cmp byte[rdi + rsi], al
        jne cmm_LBB111_5
        inc rsi
        jmp cmm_LBB111_1
cmm_LBB111_5:
        xor eax, eax
        cmp ecx, esi
        jne cmm_LBB111_7
cmm_LBB111_6:
        xor eax, eax
        cmp byte[rdx + rcx], 0
        sete al
cmm_LBB111_7:
        pop rbp
        ret
_ZN7kiv_xbmL5fieldENS_9xbm_tokenES0_PKc:
        push rbp
        mov rbp, rsp
        sub esi, ecx
        jbe cmm_LBB112_4
        mov eax, ecx
        xor ecx, ecx
cmm_LBB112_2:
        cmp rax, rcx
        je cmm_LBB112_5
        mov r9b, byte[rdi + rcx]
        cmp r9b, byte[rdx + rcx]
        lea rcx, [rcx + 1]
        je cmm_LBB112_2
cmm_LBB112_4:
        xor eax, eax
        pop rbp
        ret
cmm_LBB112_5:
        add rdi, rax
        mov rdx, r8
        pop rbp
        jmp _ZN7kiv_xbmL5equalENS_9xbm_tokenEPKc
_ZN7kiv_xbmL6numberENS_9xbm_tokenEj:
        mov ecx, edx
        mov r8d, esi
        add r8, rdi
        push 10
        pop r9
        cmp esi, 2
        jb cmm_LBB113_3
        cmp byte[rdi], 48
        jne cmm_LBB113_3
        mov al, byte[rdi + 1]
        and al, -33
        xor edx, edx
        cmp al, 88
        sete dl
        lea r9d, [8*rdx + 8]
        lea rdi, [rdi + 2*rdx]
cmm_LBB113_3:
        cmp rdi, r8
        je cmm_LBB113_11
        push rbp
        mov rbp, rsp
        xor esi, esi
cmm_LBB113_5:
        cmp rdi, r8
        jae cmm_LBB113_9
        movzx r10d, byte[rdi]
        lea eax, [r10 - 48]
        lea edx, [r10 - 48]
        or r10d, 32
        add r10d, -87
        cmp al, 10
        cmovb r10d, edx
        cmp r10d, r9d
        jae cmm_LBB113_8
        mov eax, ecx
        xor edx, edx
        div r9d
        cmp esi, eax
        ja cmm_LBB113_8
        inc rdi
        imul esi, r9d
        add r10d, esi
        mov esi, r10d
        jmp cmm_LBB113_5
cmm_LBB113_8:
        inc ecx
        mov esi, ecx
cmm_LBB113_9:
        pop rbp
        jmp cmm_LBB113_12
cmm_LBB113_11:
        inc ecx
        mov esi, ecx
cmm_LBB113_12:
        mov eax, esi
        ret
_ZN7kiv_xbmL7is_nameEj:
        push rbp
        mov rbp, rsp
        cmp edi, 95
        sete al
        lea ecx, [rdi - 48]
        cmp ecx, 10
        setb cl
        or edi, 32
        add edi, -97
        cmp edi, 26
        setb dl
        or cl, al
        or cl, dl
        movzx eax, cl
        pop rbp
        ret
cmm_L_str:
        db 75,101,101,112,32,114,97,116,105,111,0
cmm_L_str_1:
        db 70,111,114,109,97,116,0
cmm_L_str_2:
        db 80,78,71,0
cmm_L_str_3:
        db 80,78,77,0
cmm_L_str_4:
        db 66,77,80,0
cmm_L_str_5:
        db 69,120,112,111,114,116,0
cmm_L_str_6:
        db 67,114,111,112,0
cmm_L_str_7:
        db 44,0
cmm_L_str_8:
        db 32,32,0
cmm_L_str_9:
        db 120,0
cmm_L_str_10:
        db 65,112,112,108,121,0
cmm_L_str_11:
        db 68,114,97,103,32,116,111,32,115,101,108,101,99,116,32,112,105,120,101,108,115,0
cmm_L_str_12:
        db 67,97,110,99,101,108,0
cmm_L_str_13:
        db 67,111,108,111,114,32,100,101,112,116,104,0
cmm_L_str_14:
        db 50,52,0
cmm_L_str_15:
        db 51,50,0
cmm_L_str_16:
        db 109,111,110,111,0
cmm_L_str_17:
        db 56,103,114,97,121,0
cmm_L_str_18:
        db 70,108,105,112,0
cmm_L_str_19:
        db 82,111,116,97,116,101,0
cmm_L_str_20:
        db 78,101,119,32,115,105,122,101,0
cmm_L_str_21:
        db 87,101,108,99,111,109,101,32,116,111,32,73,109,97,103,101,69,100,105,116,111,114,32,80,114,111,33,32,84,114,121,32,116,111,32,111,112,101,110,32,97,32,102,105,108,101,46,0
cmm_L_str_22:
        db 69,110,116,101,114,32,97,112,112,108,105,101,115,46,32,82,105,103,104,116,45,99,108,105,99,107,32,109,111,118,101,115,32,116,104,101,32,102,97,114,32,99,111,114,110,101,114,46,0
cmm_L_str_23:
        db 64,0
cmm_L_str_24:
        db 73,109,97,103,101,69,100,105,116,111,114,32,80,114,111,0
cmm_L_str_25:
        db 79,112,101,110,32,105,109,97,103,101,32,32,0
cmm_L_str_26:
        db 69,120,112,111,114,116,32,105,109,97,103,101,0
cmm_L_str_27:
        db 67,111,108,111,114,32,100,101,112,116,104,32,0
cmm_L_str_28:
        db 70,108,105,112,47,82,111,116,97,116,101,32,0
cmm_L_str_29:
        db 83,99,97,108,101,32,32,32,32,32,32,32,0
cmm_L_str_30:
        db 67,114,111,112,32,32,67,116,114,108,43,75,0
cmm_L_str_31:
        db 32,47,32,0
cmm_L_str_32:
        db 60,0
cmm_L_str_33:
        db 80,97,117,115,101,0
cmm_L_str_34:
        db 80,108,97,121,32,0
cmm_L_str_35:
        db 62,0
cmm_L_str_36:
        db 85,110,97,98,108,101,32,116,111,32,108,111,97,100,32,105,109,97,103,101,0
cmm_L_str_37:
        db 95,73,69,80,46,112,110,103,0
cmm_L_str_38:
        db 95,73,69,80,46,98,109,112,0
cmm_L_str_39:
        db 95,73,69,80,46,112,110,109,0
cmm_L_str_40:
        db 85,110,97,98,108,101,32,116,111,32,101,110,99,111,100,101,32,105,109,97,103,101,0
cmm_L_str_41:
        db 85,110,97,98,108,101,32,116,111,32,115,97,118,101,32,105,109,97,103,101,0
cmm_L_str_42:
        db 1 dup 0
cmm_L_str_43:
        db 73,110,118,97,108,105,100,32,100,105,109,101,110,115,105,111,110,115,0
cmm_L_str_44:
        db 85,110,97,98,108,101,32,116,111,32,99,114,111,112,32,105,109,97,103,101,0
cmm_L_str_45:
        db 85,110,97,98,108,101,32,116,111,32,115,99,97,108,101,32,105,109,97,103,101,0
cmm_L_str_46:
        db 85,110,97,98,108,101,32,116,111,32,114,111,116,97,116,101,32,105,109,97,103,101,0
cmm_L_str_47:
        db 85,110,97,98,108,101,32,116,111,32,99,111,110,118,101,114,116,32,105,109,97,103,101,0
cmm_L_str_48:
        db 47,115,121,115,47,105,99,111,110,115,49,56,46,112,110,103,0
        align 8
_ZZL11edit_canvasmE7unicode:
        dq _ZL7DrawBariiiij
        dq _ZL13WriteTextUTF8iiijPKc
        align 8
_ZZL10cmm_canvasvE6canvas:
        dq _ZL7DrawBariiiij
        dq _ZL9WriteTextiiijPKc
cmm_L_str_49:
        db 47,70,79,78,84,83,47,67,74,75,49,54,46,82,65,87,0
cmm_L_str_50:
        db 80,97,116,104,83,104,111,119,95,112,114,101,112,97,114,101,0
cmm_L_str_51:
        db 80,97,116,104,83,104,111,119,95,100,114,97,119,0
        align 8
_ZZL13PathShow_drawmE7unicode:
        dq _ZL7DrawBariiiij
        dq _ZL13WriteTextUTF8iiijPKc
cmm_L_str_52:
        db 115,99,114,111,108,108,98,97,114,95,118,95,100,114,97,119,0
cmm_L_str_53:
        db 115,99,114,111,108,108,98,97,114,95,104,95,100,114,97,119,0
cmm_L_str_54:
        db 115,99,114,111,108,108,98,97,114,95,118,95,109,111,117,115,101,0
cmm_L_str_55:
        db 115,99,114,111,108,108,98,97,114,95,104,95,109,111,117,115,101,0
cmm_L_str_56:
        db 47,76,73,66,47,66,79,88,76,73,66,46,75,54,52,0
cmm_L_str_57:
        db 101,100,105,116,95,98,111,120,0
cmm_L_str_58:
        db 101,100,105,116,95,98,111,120,95,115,101,116,95,116,101,120,116,0
cmm_L_str_59:
        db 101,100,105,116,95,98,111,120,95,114,101,112,108,97,99,101,0
cmm_L_str_60:
        db 101,100,105,116,95,98,111,120,95,107,101,121,0
cmm_L_str_61:
        db 101,100,105,116,95,98,111,120,95,109,111,117,115,101,0
cmm_L_str_62:
        db 112,114,111,103,114,101,115,115,98,97,114,95,100,114,97,119,0
cmm_L_str_63:
        db 112,114,111,103,114,101,115,115,98,97,114,95,112,114,111,103,114,101,115,115,0
cmm_L_str_64:
        db 47,76,73,66,47,80,82,79,67,95,76,73,66,46,75,54,52,0
cmm_L_str_65:
        db 79,112,101,110,68,105,97,108,111,103,95,105,110,105,116,0
cmm_L_str_66:
        db 79,112,101,110,68,105,97,108,111,103,95,115,116,97,114,116,0
        align 16
_ZN8kiv_tiffL16tiff_ccitt_blackE:
        dw 1
        dw 2
        dw 3
        dw 4
        dw 65532
        dw 65533
        dw 5
        dw 6
        dw 65534
        dw 65531
        dw 7
        dw 8
        dw 65529
        dw 65530
        dw 9
        dw 10
        dw 11
        dw 65528
        dw 12
        dw 13
        dw 14
        dw 15
        dw 65526
        dw 65527
        dw 16
        dw 17
        dw 18
        dw 19
        dw 65525
        dw 65524
        dw 20
        dw 65523
        dw 0
        dw 21
        dw 22
        dw 23
        dw 65522
        dw 24
        dw 25
        dw 65521
        dw 26
        dw 27
        dw 28
        dw 29
        dw 30
        dw 31
        dw 32
        dw 33
        dw 34
        dw 35
        dw 36
        dw 37
        dw 65520
        dw 38
        dw 39
        dw 40
        dw 41
        dw 42
        dw 43
        dw 44
        dw 65517
        dw 45
        dw 46
        dw 47
        dw 48
        dw 49
        dw 50
        dw 65471
        dw 51
        dw 52
        dw 53
        dw 65519
        dw 65518
        dw 54
        dw 55
        dw 56
        dw 57
        dw 58
        dw 59
        dw 60
        dw 61
        dw 65535
        dw 63743
        dw 62
        dw 63
        dw 64
        dw 63679
        dw 63615
        dw 65
        dw 66
        dw 67
        dw 68
        dw 69
        dw 70
        dw 71
        dw 65511
        dw 65510
        dw 72
        dw 73
        dw 74
        dw 75
        dw 76
        dw 65512
        dw 77
        dw 78
        dw 79
        dw 80
        dw 81
        dw 82
        dw 83
        dw 84
        dw 85
        dw 86
        dw 65513
        dw 87
        dw 88
        dw 89
        dw 65516
        dw 65515
        dw 90
        dw 91
        dw 92
        dw 65514
        dw 93
        dw 63551
        dw 63487
        dw 63423
        dw 63359
        dw 63295
        dw 63231
        dw 63167
        dw 63103
        dw 63039
        dw 62975
        dw 65483
        dw 94
        dw 95
        dw 65480
        dw 65479
        dw 96
        dw 97
        dw 65476
        dw 65475
        dw 98
        dw 99
        dw 65215
        dw 65151
        dw 65087
        dw 100
        dw 65482
        dw 65481
        dw 101
        dw 102
        dw 103
        dw 65485
        dw 65484
        dw 65491
        dw 65490
        dw 65489
        dw 65488
        dw 65478
        dw 65477
        dw 65474
        dw 65279
        dw 65487
        dw 65486
        dw 65473
        dw 65472
        dw 65505
        dw 65504
        dw 65503
        dw 65502
        dw 65495
        dw 65494
        dw 65407
        dw 65343
        dw 65509
        dw 65508
        dw 65507
        dw 65506
        dw 65501
        dw 65500
        dw 65499
        dw 65498
        dw 65497
        dw 65496
        dw 65493
        dw 65492
        dw 64895
        dw 64831
        dw 64767
        dw 64703
        dw 64255
        dw 64191
        dw 64127
        dw 64063
        dw 63999
        dw 63935
        dw 63871
        dw 63807
        dw 65023
        dw 64959
        dw 64639
        dw 64575
        dw 64511
        dw 64447
        dw 64383
        dw 64319
        align 16
_ZN8kiv_tiffL16tiff_ccitt_whiteE:
        dw 1
        dw 2
        dw 3
        dw 4
        dw 5
        dw 6
        dw 7
        dw 8
        dw 9
        dw 10
        dw 11
        dw 12
        dw 13
        dw 14
        dw 15
        dw 16
        dw 17
        dw 18
        dw 19
        dw 20
        dw 21
        dw 65533
        dw 65532
        dw 22
        dw 23
        dw 65531
        dw 65530
        dw 24
        dw 65529
        dw 65528
        dw 25
        dw 26
        dw 27
        dw 28
        dw 29
        dw 30
        dw 31
        dw 65525
        dw 65524
        dw 32
        dw 33
        dw 34
        dw 35
        dw 36
        dw 65407
        dw 65527
        dw 65526
        dw 37
        dw 38
        dw 65471
        dw 39
        dw 40
        dw 41
        dw 65522
        dw 42
        dw 43
        dw 44
        dw 65534
        dw 65523
        dw 45
        dw 46
        dw 47
        dw 48
        dw 49
        dw 50
        dw 51
        dw 52
        dw 53
        dw 54
        dw 65343
        dw 63871
        dw 55
        dw 56
        dw 57
        dw 65519
        dw 65518
        dw 65521
        dw 65520
        dw 58
        dw 59
        dw 60
        dw 65513
        dw 65512
        dw 61
        dw 65515
        dw 62
        dw 63
        dw 64
        dw 65516
        dw 65
        dw 66
        dw 65509
        dw 67
        dw 68
        dw 69
        dw 65514
        dw 65507
        dw 70
        dw 71
        dw 72
        dw 65508
        dw 73
        dw 74
        dw 65517
        dw 65511
        dw 75
        dw 76
        dw 65510
        dw 77
        dw 78
        dw 79
        dw 80
        dw 81
        dw 82
        dw 83
        dw 65279
        dw 0
        dw 84
        dw 65506
        dw 65505
        dw 65490
        dw 65489
        dw 65488
        dw 65487
        dw 65502
        dw 65501
        dw 65500
        dw 65499
        dw 65498
        dw 65497
        dw 65504
        dw 65503
        dw 65482
        dw 65481
        dw 65496
        dw 65495
        dw 65494
        dw 65493
        dw 65492
        dw 65491
        dw 65474
        dw 65473
        dw 65472
        dw 65535
        dw 65215
        dw 65151
        dw 65476
        dw 65475
        dw 85
        dw 86
        dw 65486
        dw 65485
        dw 65484
        dw 65483
        dw 65480
        dw 65479
        dw 65478
        dw 65477
        dw 65087
        dw 65023
        dw 87
        dw 64895
        dw 64959
        dw 88
        dw 89
        dw 90
        dw 91
        dw 92
        dw 93
        dw 94
        dw 64063
        dw 63999
        dw 63935
        dw 63807
        dw 64831
        dw 64767
        dw 64703
        dw 64639
        dw 64575
        dw 64511
        dw 64447
        dw 64383
        dw 64319
        dw 64255
        dw 64191
        dw 64127
        dw 95
        dw 96
        dw 97
        dw 98
        dw 63743
        dw 99
        dw 100
        dw 101
        dw 63679
        dw 63615
        dw 102
        dw 103
        dw 63551
        dw 63487
        dw 63423
        dw 63359
        dw 63295
        dw 63231
        dw 63167
        dw 63103
        dw 63039
        dw 62975
cmm_L_str_67:
        db 47,76,73,66,47,67,78,86,95,71,73,70,46,75,54,52,0
cmm_L_str_68:
        db 47,76,73,66,47,67,78,86,95,74,80,69,71,46,75,54,52,0
cmm_L_str_69:
        db 118,101,114,115,105,111,110,0
cmm_L_str_70:
        db 83,84,65,82,84,0
        align 16
_ZZL12img_read_pngPKhjE6passes:
        db 0
        db 0
        db 1
        db 1
        db 0
        db 0
        db 8
        db 8
        db 4
        db 0
        db 8
        db 8
        db 0
        db 4
        db 4
        db 8
        db 2
        db 0
        db 4
        db 4
        db 0
        db 2
        db 2
        db 4
        db 1
        db 0
        db 2
        db 2
        db 0
        db 1
        db 1
        db 2
cmm_L_str_71:
        db 35,0
cmm_L_str_72:
        db 100,101,102,105,110,101,0
cmm_L_str_73:
        db 95,119,105,100,116,104,0
cmm_L_str_74:
        db 95,104,101,105,103,104,116,0
cmm_L_str_75:
        db 115,116,97,116,105,99,0
cmm_L_str_76:
        db 99,111,110,115,116,0
cmm_L_str_77:
        db 117,110,115,105,103,110,101,100,0
cmm_L_str_78:
        db 115,104,111,114,116,0
cmm_L_str_79:
        db 99,104,97,114,0
cmm_L_str_80:
        db 95,98,105,116,115,0
cmm_L_str_81:
        db 91,0
cmm_L_str_82:
        db 93,0
cmm_L_str_83:
        db 61,0
cmm_L_str_84:
        db 123,0
cmm_L_str_85:
        db 125,0
align 16
cmm_initial:
        align 16
        default_dir = cmm_rw + ($ - cmm_initial)
        db 47,115,121,115,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        align 4
        filter2 = cmm_rw + ($ - cmm_initial)
        dd 80
        db 66,77,80,0,80,78,71,0,80,78,77,0,80,80,77,0,80,71,77,0,71,73,70,0,74,80,71,0,74,80,69,71,0,74,80,69,0,73,67,79,0,67,85,82,0,84,71,65,0,87,66,77,80,0,84,73,70,0,84,73,70,70,0,88,66,77,0,88,67,70,0,90,56,48,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        db 2 dup 0
        align 16
        _ZL23communication_area_name = cmm_rw + ($ - cmm_initial)
        db 70,70,70,70,70,70,70,70,95,111,112,101,110,95,100,105,97,108,111,103,0
        align 16
        _ZL16open_dialog_path = cmm_rw + ($ - cmm_initial)
        db 47,115,121,115,47,70,105,108,101,32,77,97,110,97,103,101,114,115,47,79,80,69,78,68,73,65,76,0
        align 8
        o_dialog = cmm_rw + ($ - cmm_initial)
        dd 0
        db 4 dup 0
        dq pr_inf
        dq _ZL23communication_area_name
        dq 0
        dq opendir_path
        dq 3072
        dq default_dir
        dq _ZL16open_dialog_path
        dq _Z11draw_windowv
        dd 0
        db 4 dup 0
        dq openfile_path
        dq 4096
        dq filename_area
        dq 1024
        dq filter2
        dw 420
        dw 200
        dw 320
        dw 120
        align 4
        scroll_v = cmm_rw + ($ - cmm_initial)
        dw 15
        dw 0
        dw 0
        dw 42
        dd 15
        dd 2
        dd 0
        dd 0
        dd 0
        dd 1907997
        dd 4342338
        dd 65793
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        align 4
        scroll_h = cmm_rw + ($ - cmm_initial)
        dw 0
        dw 163
        dw 15
        dw 0
        dd 15
        dd 2
        dd 0
        dd 0
        dd 0
        dd 1907997
        dd 4342338
        dd 65793
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        dd 0
        align 8
        edit_w = cmm_rw + ($ - cmm_initial)
        dd 56
        dd 252
        dd 10
        dd 15658734
        dd 9744078
        dd 1614540
        dd 15658734
        dd 0
        dd 5
        db 4 dup 0
        dq text_w
        dq 0
        dd 32770
        dd 0
        dd 0
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
        align 8
        edit_h = cmm_rw + ($ - cmm_initial)
        dd 56
        dd 336
        dd 10
        dd 15658734
        dd 9744078
        dd 1614540
        dd 15658734
        dd 0
        dd 5
        db 4 dup 0
        dq text_h
        dq 0
        dd 32768
        dd 0
        dd 0
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
        align 8
        keep_ratio = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str
        db 1
        db 0
        db 2 dup 0
        dd 0
        dd 0
        dd 0
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
rgb:
        rb 3
        align 8
_ZZN8checkbox4drawEjjE13checkbox_flag:
        rb 8
        align 4
_ZL2sc.0:
        rb 1
        align 4
_ZL2sc.1:
        rb 1
        align 4
_ZL2sc.2:
        rb 1
        align 4
_ZL2sc.3:
        rb 1
        align 4
_ZL2sc.4:
        rb 1
        align 4
pr_inf:
        rb 20
        align 16
opendir_path:
        rb 3072
        align 16
openfile_path:
        rb 4096
        align 16
filename_area:
        rb 1024
        align 8
icons18:
        rb 80
        align 8
icons18a:
        rb 80
        align 8
main_image:
        rb 80
        align 4
active_tool:
        dd 0
        align 4
saving_type:
        dd 0
        align 4
crop_start_x:
        dd 0
        align 4
crop_start_y:
        dd 0
        align 4
crop_x:
        dd 0
        align 4
crop_y:
        dd 0
        align 4
crop_w:
        dd 0
        align 4
crop_h:
        dd 0
crop_drag:
        db 0
        align 4
frame_index:
        dd 0
        align 4
frame_count:
        dd 0
playing:
        db 0
        align 8
frame_deadline:
        dq 0
        align 8
first_frame:
        dq 0
        align 8
last_frame:
        dq 0
        align 4
Form:
        rb 20
        align 4
win_w:
        dd 0
        align 4
win_h:
        dd 0
        align 4
canvas_w:
        dd 0
        align 4
canvas_h:
        dd 0
        align 4
scroll_x:
        dd 0
        align 4
scroll_y:
        dd 0
        align 16
text_w:
        rb 16
        align 16
text_h:
        rb 16
        align 16
info:
        rb 128
        align 16
current_path:
        rb 4096
        align 8
message:
        dq 0
        align 8
_ZL5mouse:
        rb 88
        align 16
_ZL5param:
        rb 4096
        align 8
_ZZL16cmm_try_allocatemE4used:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE6mapped:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4base:
        rb 8
        align 16
_ZL8cmm_bins:
        rb 184
        align 4
_ZL9cmm_dirty:
        rb 1
        align 4
_ZL9cmm_count:
        rb 4
        align 16
_ZL11cmm_buttons:
        rb 10240
        align 1
_ZZL4itoaiE3buf:
        rb 12
        align 8
_ZL7cmm_box:
        rb 64
        align 8
_ZZL14cmm_wide_glyphjE5tiles:
        rb 8
        align 1
_ZZL14cmm_wide_glyphjE5tried:
        rb 1
        align 8
_ZZL16PathShow_preparemE7prepare:
        rb 8
        align 8
_ZZL13PathShow_drawmE4draw:
        rb 8
        align 8
_ZL10cmm_scroll:
        rb 32
        align 4
_ZL12cmm_min_size:
        rb 1
        align 4
_ZL8cmm_left:
        rb 4
        align 4
_ZL7cmm_top:
        rb 4
        align 8
_ZL8cmm_proc:
        rb 9384
        align 8
_ZL7cmm_key:
        rb 8
        align 4
_ZL11key_editbox:
        rb 4
        align 4
_ZL17cmm_pending_mouse:
        rb 1
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
        align 8
_ZL12cmm_retry_at:
        rb 8
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
