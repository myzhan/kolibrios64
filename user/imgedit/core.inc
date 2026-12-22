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
        mov rbx, rdi
        mov ecx, dword[frame_w]
        mov r8d, dword[rdi + 4]
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 48]
        lea rdx, [rbp - 56]
        mov dword[rbp - 44], ecx
        call _ZL8img_clipRiS_S_jj
        test al, al
        je cmm_LBB6_10
        mov ecx, dword[frame_h]
        mov r8d, dword[rbx + 8]
        lea rdi, [rbp - 60]
        lea rsi, [rbp + 16]
        lea rdx, [rbp - 52]
        call _ZL8img_clipRiS_S_jj
        test al, al
        je cmm_LBB6_10
        mov eax, dword[rbp - 52]
        mov ecx, dword[rbp - 56]
        mov edx, dword[rbp - 48]
        mov dword[rbp - 68], edx
        mov edx, dword[rbp + 16]
        mov qword[rbp - 88], rdx
        xor edx, edx
        test ecx, ecx
        cmovle ecx, edx
        mov qword[rbp - 96], rcx
        test eax, eax
        cmovle eax, edx
        mov dword[rbp - 72], eax
        mov r13d, dword[rbp - 60]
        imul r13d, dword[rbp - 44]
        add r13d, dword[rbp - 64]
cmm_LBB6_4:
        cmp edx, dword[rbp - 72]
        je cmm_LBB6_9
        mov rax, qword[rbp - 88]
        mov qword[rbp - 104], rdx
        lea r15d, [rax + rdx]
        mov r14, qword[rbp - 96]
        mov r12d, dword[rbp - 68]
        mov dword[rbp - 76], r13d
cmm_LBB6_6:
        sub r14, 1
        jb cmm_LBB6_7
        mov rdi, rbx
        mov esi, r12d
        mov edx, r15d
        call _ZL9img_pixelPK12libimg_imagejj
        and eax, 16777215
        mov ecx, r13d
        lea rdx, [frame]
        mov dword[rdx + 4*rcx], eax
        inc r13d
        inc r12d
        jmp cmm_LBB6_6
cmm_LBB6_7:
        mov rdx, qword[rbp - 104]
        inc edx
        mov r13d, dword[rbp - 76]
        add r13d, dword[rbp - 44]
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
        lea r11d, [r8 + 1]
        cmp r10d, -12
        setl cl
        cmp r11d, -12
        setl dl
        or dl, cl
        jne cmm_LBB13_24
        mov ecx, dword[frame_w]
        mov edx, ecx
        sub edx, r10d
        setg sil
        mov r9d, dword[frame_h]
        sub r9d, r11d
        setg r14b
        and r14b, sil
        cmp r14b, 1
        jne cmm_LBB13_24
        push 13
        pop rsi
        cmp edx, esi
        cmovge edx, esi
        cmp r9d, esi
        cmovl esi, r9d
        not r8d
        mov r9d, r11d
        sar r9d, 31
        and r9d, r8d
        not edi
        mov r8d, r10d
        sar r8d, 31
        and r8d, edi
        movsxd rdi, r8d
        movsxd r8, r9d
        xor r9d, r9d
        test r10d, r10d
        cmovle r10d, r9d
        test r11d, r11d
        cmovg r9d, r11d
        imul r9d, ecx
        add r9d, r10d
        lea r10, [rdi + 2*rdi]
        add r10, 2
        add rax, r10
        lea r10, [frame]
cmm_LBB13_16:
        cmp r8, rsi
        jge cmm_LBB13_17
        imul r11, r8, 39
        add r11, rax
        mov r14d, r9d
        mov r15, rdi
cmm_LBB13_19:
        cmp r15, rdx
        jge cmm_LBB13_20
        movzx r12d, word[r11 - 2]
        movzx r13d, byte[r11]
        shl r13d, 16
        or r13d, r12d
        mov r12d, r14d
        mov dword[r10 + 4*r12], r13d
        inc r15
        inc r14d
        add r11, 3
        jmp cmm_LBB13_19
cmm_LBB13_20:
        inc r8
        add r9d, ecx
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
        jne cmm_LBB18_4
        push rbp
        mov rbp, rsp
        push rbx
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
        mov edi, dword[frame_w]
        movsxd r9, dword[frame_h]
        cmp rcx, r9
        cmovge rcx, r9
        movsxd r9, edi
        cmp rdx, r9
        cmovge rdx, r9
        mov edi, esi
        imul edi, r9d
        mov r9d, r9d
        lea r10, [frame]
cmm_LBB18_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB18_6
        jmp cmm_LBB18_3
cmm_LBB18_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB18_6:
        cmp r11, rdx
        jl cmm_LBB18_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB18_2
cmm_LBB18_3:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB18_4:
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
        mov r12d, eax
        mov r14d, dword[win_w]
        mov eax, -65536
        lea ecx, [r14 + rax]
        cmp ecx, -65535
        jb cmm_LBB20_15
        mov r15d, dword[win_h]
        add eax, r15d
        cmp eax, -65535
        jb cmm_LBB20_15
        mov rax, r15
        imul rax, r14
        cmp rax, 480000
        ja cmm_LBB20_15
        mov ecx, dword[cmm_frame_pixels]
        cmp rax, rcx
        ja cmm_LBB20_15
        cmp dword[frame_w], r14d
        jne cmm_LBB20_8
        cmp dword[frame_h], r15d
        jne cmm_LBB20_8
        cmp dword[_ZL8cmm_left], ebx
        jne cmm_LBB20_8
        cmp dword[_ZL7cmm_top], r12d
        je cmm_LBB20_10
cmm_LBB20_8:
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
        js cmm_LBB20_15
        mov dword[_ZL8cmm_left], ebx
        mov dword[_ZL7cmm_top], r12d
        mov dword[frame_w], r14d
        mov dword[frame_h], r15d
cmm_LBB20_10:
        lea rbx, [cmm_L_str_18]
        push 13
        pop rdi
        push 35
        pop rsi
        push 15
        pop rcx
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, r14d
        mov ecx, r15d
        mov r8d, 2368548
        call _ZL7DrawBariiiij
        push 2
        pop rdi
        push 39
        pop rcx
        mov esi, edi
        mov edx, 160
        mov r8d, 1907997
        call _ZL7DrawBariiiij
        push 18
        pop rdi
        push 13
        pop r14
        mov esi, r14d
        mov edx, 144
        mov ecx, 12500670
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
        mov ecx, dword[win_h]
        push 1
        pop rbx
        mov edi, 162
        xor esi, esi
        mov edx, ebx
        mov r8d, 65793
        call _ZL7DrawBariiiij
        mov edx, -163
        add edx, dword[win_w]
        push 41
        pop rsi
        mov edi, 163
        mov ecx, ebx
        mov r8d, 65793
        call _ZL7DrawBariiiij
        lea r8, [cmm_L_str_19]
        push 10
        pop rdi
        push 53
        pop rdx
        mov esi, r14d
        xor ecx, ecx
        xor r9d, r9d
        call _Z13draw_tool_btniiiiPKcb
        cmp qword[main_image+72], 0
        je cmm_LBB20_12
        xor r9d, r9d
        cmp dword[active_tool], 11
        sete r9b
        lea r8, [cmm_L_str_20]
        push 11
        pop rdi
        push 13
        pop rbx
        push 87
        pop rdx
        push 5
        pop rcx
        mov esi, ebx
        call _Z13draw_tool_btniiiiPKcb
        xor r9d, r9d
        cmp dword[active_tool], 12
        sete r9b
        lea r8, [cmm_L_str_21]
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
        lea r8, [cmm_L_str_22]
        push 36
        pop rcx
        mov edi, ebx
        mov esi, ebx
        mov edx, 170
        call _Z13draw_tool_btniiiiPKcb
        xor r9d, r9d
        cmp dword[active_tool], 14
        sete r9b
        lea r8, [cmm_L_str_23]
        push 14
        pop rdi
        push 6
        pop rcx
        mov esi, ebx
        mov edx, 204
        call _Z13draw_tool_btniiiiPKcb
cmm_LBB20_12:
        cmp dword[frame_count], 2
        jl cmm_LBB20_14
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
        lea rdx, [cmm_L_str_24]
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
        mov esi, 246
        mov edx, 144
        mov ecx, 12500670
        mov r8, rbx
        call _ZL9WriteTextiiijPKc
        lea r8, [cmm_L_str_25]
        push 24
        pop rdi
        push 13
        pop rsi
        push -1
        pop rbx
        mov edx, 270
        mov ecx, ebx
        xor r9d, r9d
        call _Z13draw_tool_btniiiiPKcb
        movzx r9d, byte[playing]
        lea rax, [cmm_L_str_26]
        lea r8, [cmm_L_str_27]
        test r9d, r9d
        cmovne r8, rax
        push 25
        pop rdi
        push 44
        pop rsi
        mov edx, 270
        mov ecx, ebx
        call _Z13draw_tool_btniiiiPKcb
        lea r8, [cmm_L_str_28]
        push 26
        pop rdi
        push 108
        pop rsi
        mov edx, 270
        mov ecx, ebx
        xor r9d, r9d
        call _Z13draw_tool_btniiiiPKcb
cmm_LBB20_14:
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
cmm_LBB20_15:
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
        push rbp
        mov rbp, rsp
        mov eax, dword[frame_w]
        cmp edi, eax
        jae cmm_LBB26_3
        cmp esi, dword[frame_h]
        jae cmm_LBB26_3
        imul eax, esi
        lea rcx, [frame]
        lea rax, [rcx + 4*rax]
        movsxd rcx, edi
        mov dword[rax + 4*rcx], 2368548
        mov byte[_ZL9cmm_dirty], 1
cmm_LBB26_3:
        pop rbp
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
        cmp eax, 14
        je cmm_LBB29_10
        cmp eax, 12
        je cmm_LBB29_8
        cmp eax, 13
        je cmm_LBB29_9
        cmp eax, 11
        jne cmm_LBB29_11
        lea rsi, [cmm_L_str_1]
        mov edi, 175
        call _Z10panel_textiPKc
        xor r9d, r9d
        cmp dword[saving_type], 20
        sete r9b
        lea r8, [cmm_L_str_2]
        push 20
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
        cmp dword[saving_type], 21
        sete r9b
        lea r8, [cmm_L_str_3]
        push 21
        pop rdi
        mov esi, 288
        mov edx, ebx
        mov ecx, r14d
        call _Z13draw_tool_btniiiiPKcb
        xor r9d, r9d
        cmp dword[saving_type], 22
        sete r9b
        lea r8, [cmm_L_str_4]
        push 22
        pop rdi
        mov esi, 340
        mov edx, ebx
        mov ecx, r14d
        call _Z13draw_tool_btniiiiPKcb
        cmp dword[saving_type], 0
        je cmm_LBB29_12
        lea r8, [cmm_L_str_5]
        push 23
        pop rdi
        push 7
        pop rdx
        push 53
        pop rcx
        mov esi, 405
        jmp cmm_LBB29_6
cmm_LBB29_8:
        lea rsi, [cmm_L_str_6]
        mov edi, 175
        call _Z10panel_textiPKc
        xor r9d, r9d
        cmp dword[main_image+32], 2
        sete r9b
        lea r8, [cmm_L_str_7]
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
        lea r8, [cmm_L_str_8]
        push 43
        pop rdi
        mov esi, 313
        mov edx, ebx
        mov ecx, r14d
        call _Z13draw_tool_btniiiiPKcb
        xor r9d, r9d
        cmp dword[main_image+32], 6
        sete r9b
        lea r8, [cmm_L_str_9]
        push 46
        pop rdi
        mov esi, 350
        mov edx, ebx
        mov ecx, r14d
        call _Z13draw_tool_btniiiiPKcb
        xor r9d, r9d
        cmp dword[main_image+32], 7
        sete r9b
        lea r8, [cmm_L_str_10]
        push 47
        pop rdi
        mov esi, 403
        mov edx, ebx
        mov ecx, r14d
        jmp cmm_LBB29_7
cmm_LBB29_9:
        lea rsi, [cmm_L_str_11]
        mov edi, 175
        call _Z10panel_textiPKc
        push 15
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
        push 16
        pop rdi
        push 35
        pop rcx
        mov esi, 255
        mov edx, ebx
        xor r8d, r8d
        xor r9d, r9d
        call _Z13draw_tool_btniiiiPKcb
        lea rsi, [cmm_L_str_12]
        mov edi, 317
        call _Z10panel_textiPKc
        push 17
        pop rdi
        push 37
        pop rcx
        mov esi, 375
        mov edx, ebx
        xor r8d, r8d
        xor r9d, r9d
        call _Z13draw_tool_btniiiiPKcb
        push 18
        pop rdi
        push 36
        pop rcx
        mov esi, 415
        mov edx, ebx
        xor r8d, r8d
        jmp cmm_LBB29_6
cmm_LBB29_10:
        lea rsi, [cmm_L_str_13]
        mov edi, 175
        call _Z10panel_textiPKc
        lea rsi, [cmm_L_str_14]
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
        lea r8, [cmm_L_str_15]
        push 19
        pop rdi
        push 7
        pop rdx
        push -1
        pop rcx
        mov esi, 545
cmm_LBB29_6:
        xor r9d, r9d
cmm_LBB29_7:
        pop rbx
        pop r14
        pop rbp
        jmp _Z13draw_tool_btniiiiPKcb
cmm_LBB29_11:
        cmp qword[main_image+72], 0
        je cmm_LBB29_13
cmm_LBB29_12:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB29_13:
        lea rsi, [cmm_L_str_16]
        mov edi, 175
        pop rbx
        pop r14
        pop rbp
        jmp _Z10panel_textiPKc
_ZL13edit_box_drawm:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZL10cmm_canvasv
        mov rax, qword[_ZL7cmm_box+8]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp rax
_Z15draw_status_barv:
        mov r8, qword[message]
        test r8, r8
        je cmm_LBB31_1
        mov esi, dword[win_h]
        add esi, -18
        mov edi, 166
        mov edx, 144
        mov ecx, 1614540
        jmp _ZL9WriteTextiiijPKc
cmm_LBB31_1:
        cmp qword[main_image+72], 0
        je cmm_LBB31_2
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov edi, dword[main_image+4]
        call _ZL4itoai
        lea rbx, [info]
        xor r15d, r15d
        mov esi, 128
        mov rdi, rbx
        mov rdx, rax
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdx, [cmm_L_str_14]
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
        lea rdx, [cmm_L_str_17]
        mov esi, 128
        mov rdi, rbx
        mov ecx, r14d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov eax, dword[main_image+32]
        cmp eax, 2
        lea rcx, [cmm_L_str_7]
        lea rdx, [cmm_L_str_8]
        cmove rdx, rcx
        cmp eax, 7
        lea rcx, [cmm_L_str_10]
        cmovne rcx, rdx
        cmp eax, 6
        lea rdx, [cmm_L_str_9]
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
        lea rbx, [current_path]
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov ecx, eax
        mov eax, -334
        add eax, dword[win_w]
        push 8
        pop rsi
        cdq
        idiv esi
        mov esi, dword[win_h]
        add esi, -18
        sub ecx, eax
        cmovle ecx, r15d
        movsxd r8, ecx
        add r8, rbx
        mov edi, 326
        mov edx, 144
        mov ecx, 1614540
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijPKc
cmm_LBB31_2:
        ret
_ZL16cmm_string_write9CmmOutputmbm:
        test rdx, rdx
        setne al
        test rsi, rsi
        setne r8b
        and r8b, al
        cmp r8b, 1
        jne cmm_LBB32_11
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        test cl, cl
        je cmm_LBB32_2
cmm_LBB32_6:
        cmp rsi, rbx
        je cmm_LBB32_10
        cmp byte[rdi + rbx], 0
        je cmm_LBB32_2
        inc rbx
        jmp cmm_LBB32_6
cmm_LBB32_2:
        sub rsi, rbx
        xor r14d, r14d
cmm_LBB32_3:
        cmp rsi, r14
        je cmm_LBB32_10
        cmp byte[rdx + r14], 0
        je cmm_LBB32_9
        inc r14
        jmp cmm_LBB32_3
cmm_LBB32_9:
        add rbx, rdi
        mov rdi, rbx
        mov rsi, rdx
        mov edx, r14d
        call _ZL6memmovmmj
        mov byte[r14 + rbx], 0
cmm_LBB32_10:
        pop rbx
        pop r14
        pop rbp
cmm_LBB32_11:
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
cmm_LBB33_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB33_1
        test edi, edi
        js cmm_LBB33_4
        inc rcx
        jmp cmm_LBB33_5
cmm_LBB33_4:
        mov byte[rcx], 45
cmm_LBB33_5:
        mov rax, rcx
        pop rbp
        ret
_Z12thumb_lengthii:
        push rbp
        mov rbp, rsp
        mov eax, edi
        imul eax, edi
        xor edx, edx
        idiv esi
        cmp eax, 16
        push 15
        pop rcx
        cmovl eax, ecx
        pop rbp
        ret
_Z11draw_canvasv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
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
        je cmm_LBB35_10
        mov ecx, dword[canvas_w]
        mov r8d, dword[canvas_h]
        mov r9d, dword[scroll_x]
        mov eax, dword[scroll_y]
        mov dword[rsp], eax
        push 42
        pop rdx
        mov esi, 163
        call _ZL8img_drawmiiiiii
        mov esi, dword[main_image+4]
        mov ecx, dword[canvas_w]
        push 15
        pop rbx
        cmp esi, ecx
        jle cmm_LBB35_9
        mov eax, ecx
        imul eax, ecx
        xor edx, edx
        idiv esi
        mov r14d, eax
        cmp eax, 16
        cmovl r14d, ebx
        mov esi, dword[canvas_h]
        add esi, 42
        mov edi, 163
        mov edx, ecx
        mov ecx, ebx
        mov r8d, 1907997
        call _ZL7DrawBariiiij
        mov ecx, dword[canvas_w]
        mov eax, ecx
        sub eax, r14d
        imul eax, dword[scroll_x]
        mov esi, dword[main_image+4]
        sub esi, ecx
        xor edx, edx
        div esi
        lea edi, [rax + 163]
        mov esi, dword[canvas_h]
        add esi, 42
        mov edx, r14d
        mov ecx, ebx
        mov r8d, 4342338
        call _ZL7DrawBariiiij
cmm_LBB35_9:
        mov esi, dword[main_image+8]
        mov ecx, dword[canvas_h]
        cmp esi, ecx
        jle cmm_LBB35_10
        mov eax, ecx
        imul eax, ecx
        xor edx, edx
        idiv esi
        mov r14d, eax
        cmp eax, 16
        cmovl r14d, ebx
        mov r15d, 163
        mov edi, dword[canvas_w]
        add edi, r15d
        push 42
        pop rsi
        mov edx, ebx
        mov r8d, 1907997
        call _ZL7DrawBariiiij
        add r15d, dword[canvas_w]
        mov eax, dword[canvas_h]
        mov ecx, dword[main_image+8]
        sub ecx, eax
        sub eax, r14d
        imul eax, dword[scroll_y]
        xor edx, edx
        div ecx
        lea esi, [rax + 42]
        mov edi, r15d
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 4342338
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZL7DrawBariiiij
cmm_LBB35_10:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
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
        and dword[drag_axis], 0
        and dword[scroll_y], 0
        and dword[scroll_x], 0
        and dword[active_tool], 0
        xor eax, eax
        jmp cmm_LBB38_8
cmm_LBB38_1:
        lea rax, [cmm_L_str_29]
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
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov r15, rsi
        mov rbx, rdi
        push 34
        pop rdi
        lea rdx, [rbp - 192]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB39_120
        test byte[rbp - 192], 24
        setne al
        mov rdi, qword[rbp - 160]
        mov ecx, 4294967294
        cmp rdi, rcx
        seta cl
        or cl, al
        jne cmm_LBB39_120
        inc rdi
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB39_120
        mov r14, rax
        mov rcx, qword[rbp - 160]
        test rcx, rcx
        je cmm_LBB39_6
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
        jmp cmm_LBB39_120
cmm_LBB39_6:
        xor eax, eax
        jmp cmm_LBB39_8
cmm_LBB39_7:
        mov rax, qword[rbp - 160]
cmm_LBB39_8:
        mov byte[r14 + rax], 0
        mov r12, qword[rbp - 160]
        cmp r12d, 2
        jb cmm_LBB39_117
        mov ecx, r12d
        movzx eax, byte[r14]
        cmp eax, 255
        je cmm_LBB39_15
        mov qword[rbp - 96], rcx
        cmp r12d, 6
        setae r15b
        jb cmm_LBB39_19
        cmp al, 71
        jne cmm_LBB39_19
        mov r15b, 1
        cmp byte[r14 + 1], 73
        jne cmm_LBB39_43
        cmp byte[r14 + 2], 70
        jne cmm_LBB39_43
        push 1
        pop rdx
        mov rdi, r14
        mov esi, r12d
        jmp cmm_LBB39_17
cmm_LBB39_15:
        cmp byte[r14 + 1], -40
        jne cmm_LBB39_25
        mov rdi, r14
        mov esi, r12d
        xor edx, edx
cmm_LBB39_17:
        call _ZL10img_pluginPKhjb
        jmp cmm_LBB39_18
cmm_LBB39_19:
        cmp eax, 80
        je cmm_LBB39_26
        cmp eax, 66
        jne cmm_LBB39_42
        cmp byte[r14 + 1], 77
        jne cmm_LBB39_42
        cmp r12d, 54
        jb cmm_LBB39_117
        mov edx, dword[r14 + 10]
        cmp edx, 54
        jb cmm_LBB39_117
        mov rdi, r14
        add rdi, 14
        add r12d, -14
        add edx, -14
        mov esi, r12d
        xor ecx, ecx
        xor r8d, r8d
        call _ZL7img_dibPKhjjjj
        jmp cmm_LBB39_18
cmm_LBB39_25:
        mov qword[rbp - 96], rcx
        cmp r12d, 6
        setae r15b
        jmp cmm_LBB39_42
cmm_LBB39_26:
        mov cl, byte[r14 + 1]
        lea eax, [rcx - 53]
        cmp al, 1
        ja cmm_LBB39_42
        lea rax, [r14 + 2]
        mov qword[rbp - 192], rax
        cmp r12d, 2
        je cmm_LBB39_117
        movzx eax, byte[rax]
        xor r15d, r15d
        cmp rax, 32
        ja cmm_LBB39_118
        mov qword[rbp - 64], rcx
        mov rcx, 4294983168
        bt rcx, rax
        jae cmm_LBB39_118
        mov r15, r14
        add r15, qword[rbp - 96]
        lea r12, [rbp - 192]
        mov rdi, r12
        mov rsi, r15
        call _ZL10img_numberRPKhS0_
        mov r13d, eax
        mov rdi, r12
        mov rsi, r15
        call _ZL10img_numberRPKhS0_
        mov rdi, r12
        mov r12d, eax
        mov rsi, r15
        call _ZL10img_numberRPKhS0_
        mov edi, r13d
        mov r13d, eax
        test edi, edi
        sete al
        test r12d, r12d
        sete cl
        or cl, al
        lea eax, [r13 - 256]
        cmp eax, -255
        setb al
        or al, cl
        jne cmm_LBB39_117
        xor eax, eax
        cmp byte[rbp - 64], 53
        setne al
        mov ecx, r12d
        imul ecx, edi
        lea rax, [2*rax + 1]
        imul rcx, rax
        mov esi, r12d
        mov r12, qword[rbp - 192]
        sub r15, r12
        cmp rcx, r15
        ja cmm_LBB39_117
        mov qword[rbp - 80], rax
        push 2
        pop rdx
        mov dword[rbp - 88], edi
        mov dword[rbp - 44], esi
        call _ZL10img_createjjj
        mov qword[rbp - 96], 0
        mov qword[rbp - 56], rax
        test rax, rax
        je cmm_LBB39_117
        xor eax, eax
        cmp byte[rbp - 64], 53
        setne al
        mov qword[rbp - 64], rax
        mov eax, dword[rbp - 88]
cmm_LBB39_34:
        mov rcx, qword[rbp - 96]
        cmp ecx, dword[rbp - 44]
        je cmm_LBB39_123
        xor r15d, r15d
cmm_LBB39_36:
        cmp eax, r15d
        je cmm_LBB39_41
        movzx eax, byte[r12]
        cmp r13d, eax
        mov rcx, qword[rbp - 80]
        jb cmm_LBB39_116
        mov rdx, qword[rbp - 64]
        movzx edi, byte[r12 + rdx]
        cmp r13d, edi
        jb cmm_LBB39_116
        movzx esi, byte[r12 + rcx - 1]
        cmp r13d, esi
        jb cmm_LBB39_116
        add r12, rcx
        imul eax, eax, 255
        xor edx, edx
        div r13d
        mov ecx, eax
        shl ecx, 16
        imul eax, edi, 255
        xor edx, edx
        div r13d
        shl eax, 8
        or ecx, eax
        imul eax, esi, 255
        xor edx, edx
        div r13d
        or ecx, eax
        mov rdi, qword[rbp - 56]
        mov esi, r15d
        mov rdx, qword[rbp - 96]
        call _ZL9img_storeP12libimg_imagejjj
        inc r15d
        mov eax, dword[rbp - 88]
        jmp cmm_LBB39_36
cmm_LBB39_41:
        mov rcx, qword[rbp - 96]
        inc ecx
        mov qword[rbp - 96], rcx
        jmp cmm_LBB39_34
cmm_LBB39_42:
        cmp r12d, 4
        jb cmm_LBB39_45
cmm_LBB39_43:
        mov rdi, r14
        call _ZL6img_bePKh
        cmp eax, -1991225785
        jne cmm_LBB39_45
        mov rdi, r14
        mov esi, r12d
        call _ZL12img_read_pngPKhj
cmm_LBB39_18:
        mov r15, rax
        jmp cmm_LBB39_118
cmm_LBB39_45:
        test r15b, r15b
        je cmm_LBB39_73
        cmp word[r14], 0
        jne cmm_LBB39_73
        movzx eax, word[r14 + 2]
        dec eax
        cmp ax, 1
        ja cmm_LBB39_73
        movzx ecx, word[r14 + 4]
        lea eax, [r12 - 6]
        shr eax, 4
        cmp eax, ecx
        jb cmm_LBB39_73
        mov qword[rbp - 112], r12
        shl ecx, 4
        lea edx, [rcx + 6]
        xor r12d, r12d
        mov esi, 256
        xor r15d, r15d
        xor r8d, r8d
        mov qword[rbp - 64], rcx
        mov dword[rbp - 44], edx
cmm_LBB39_50:
        cmp rcx, r12
        je cmm_LBB39_72
        mov qword[rbp - 56], r15
        movzx r13d, byte[r14 + r12 + 6]
        test r13d, r13d
        cmove r13d, esi
        movzx r15d, byte[r14 + r12 + 7]
        test r15d, r15d
        cmove r15d, esi
        cmp byte[r14 + r12 + 9], 0
        je cmm_LBB39_54
cmm_LBB39_52:
        mov r15, qword[rbp - 56]
        mov edi, r8d
cmm_LBB39_53:
        add r12, 16
        mov r8d, edi
        jmp cmm_LBB39_50
cmm_LBB39_54:
        mov edi, dword[r14 + r12 + 18]
        cmp edi, edx
        jb cmm_LBB39_52
        cmp dword[rbp - 112], edi
        jb cmm_LBB39_52
        mov r9d, dword[r14 + r12 + 14]
        cmp r9d, 24
        jb cmm_LBB39_52
        mov rax, qword[rbp - 112]
        sub eax, edi
        cmp r9d, eax
        ja cmm_LBB39_52
        mov dword[rbp - 72], r9d
        mov dword[rbp - 80], r8d
        add rdi, r14
        mov qword[rbp - 88], rdi
        call _ZL6img_bePKh
        cmp eax, -1991225785
        jne cmm_LBB39_63
        mov rax, qword[rbp - 88]
        lea rdi, [rax + 16]
        call _ZL6img_bePKh
        cmp eax, r13d
        jne cmm_LBB39_67
        mov rax, qword[rbp - 88]
        lea rdi, [rax + 20]
        call _ZL6img_bePKh
        cmp eax, r15d
        jne cmm_LBB39_67
        imul r15d, r13d
        shl r15d, 6
        or r15d, 32
        mov eax, dword[rbp - 80]
        cmp r15d, eax
        jbe cmm_LBB39_68
        mov dword[rbp - 68], r15d
        mov rdi, qword[rbp - 88]
        mov esi, dword[rbp - 72]
        call _ZL12img_read_pngPKhj
        jmp cmm_LBB39_65
cmm_LBB39_63:
        mov eax, r15d
        imul eax, r13d
        shl eax, 6
        mov rdi, qword[rbp - 88]
        movzx ecx, word[rdi + 14]
        add ecx, eax
        mov eax, dword[rbp - 80]
        cmp ecx, eax
        jbe cmm_LBB39_68
        mov dword[rbp - 68], ecx
        mov esi, dword[rbp - 72]
        xor edx, edx
        mov ecx, r13d
        mov r8d, r15d
        call _ZL7img_dibPKhjjjj
cmm_LBB39_65:
        mov r15, rax
        mov rdi, qword[rbp - 56]
        test rax, rax
        je cmm_LBB39_69
        call _ZL11img_destroym
        mov rcx, qword[rbp - 64]
        mov edx, dword[rbp - 44]
        mov esi, 256
        mov edi, dword[rbp - 68]
        jmp cmm_LBB39_53
cmm_LBB39_67:
        mov r15, qword[rbp - 56]
        jmp cmm_LBB39_70
cmm_LBB39_68:
        mov r15, qword[rbp - 56]
        mov edi, eax
        jmp cmm_LBB39_71
cmm_LBB39_69:
        mov r15, rdi
cmm_LBB39_70:
        mov edi, dword[rbp - 80]
cmm_LBB39_71:
        mov rcx, qword[rbp - 64]
        mov edx, dword[rbp - 44]
        mov esi, 256
        jmp cmm_LBB39_53
cmm_LBB39_72:
        test r15, r15
        mov r12, qword[rbp - 112]
        jne cmm_LBB39_118
cmm_LBB39_73:
        cmp r12d, 18
        jb cmm_LBB39_77
        cmp byte[r14 + 1], 0
        jne cmm_LBB39_77
        movzx eax, byte[r14 + 17]
        mov dword[rbp - 88], eax
        cmp eax, 63
        ja cmm_LBB39_77
        movzx r15d, byte[r14]
        lea eax, [r12 - 18]
        cmp eax, r15d
        jae cmm_LBB39_82
cmm_LBB39_77:
        cmp word[r14], 0
        jne cmm_LBB39_117
        lea rax, [rbp - 200]
        mov qword[rax], r14
        lea rcx, [rbp - 124]
        mov dword[rcx], r12d
        lea rdx, [rbp - 120]
        mov dword[rdx], 2
        lea r12, [rbp - 192]
        mov qword[r12], rdx
        mov qword[r12 + 8], rcx
        mov qword[r12 + 16], rax
        mov rdi, r12
        call _ZZL8img_wbmpPKhjENK3$_0clEv
        mov r15d, eax
        mov rdi, r12
        call _ZZL8img_wbmpPKhjENK3$_0clEv
        mov ecx, -65536
        lea edx, [r15 + rcx]
        mov esi, -65535
        cmp edx, esi
        setb dl
        add ecx, eax
        cmp ecx, esi
        setb cl
        or cl, dl
        jne cmm_LBB39_117
        lea ecx, [r15 + 7]
        shr ecx, 3
        imul ecx, eax
        mov edx, dword[rbp - 124]
        sub edx, dword[rbp - 120]
        cmp ecx, edx
        jne cmm_LBB39_117
        push 6
        pop rdx
        mov edi, r15d
        mov esi, eax
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB39_117
        mov r15, rax
        mov rdi, qword[rax + 40]
        mov esi, dword[rbp - 120]
        mov edx, dword[rbp - 124]
        sub edx, esi
        add rsi, qword[rbp - 200]
        call _ZL6memmovmmj
        jmp cmm_LBB39_118
cmm_LBB39_82:
        movzx r13d, byte[r14 + 2]
        cmp r13d, 11
        ja cmm_LBB39_77
        mov eax, 3084
        bt eax, r13d
        jae cmm_LBB39_77
        mov eax, r13d
        and al, -9
        movzx ecx, word[r14 + 12]
        mov dword[rbp - 80], ecx
        movzx ecx, word[r14 + 14]
        mov dword[rbp - 64], ecx
        movzx ecx, byte[r14 + 16]
        mov byte[rbp - 44], al
        cmp al, 3
        mov dword[rbp - 100], ecx
        jne cmm_LBB39_87
        cmp ecx, 8
        je cmm_LBB39_89
        cmp ecx, 16
        jne cmm_LBB39_77
        jmp cmm_LBB39_89
cmm_LBB39_87:
        cmp ecx, 32
        ja cmm_LBB39_77
        mov eax, ecx
        mov rcx, 4311810048
        bt rcx, rax
        mov ecx, dword[rbp - 100]
        jae cmm_LBB39_77
cmm_LBB39_89:
        mov eax, dword[rbp - 88]
        and eax, 15
        mov dword[rbp - 68], eax
        je cmm_LBB39_93
        cmp byte[rbp - 44], 3
        mov eax, ecx
        setne cl
        cmp eax, 16
        sete dl
        push 1
        pop rax
        test cl, dl
        jne cmm_LBB39_92
        mov al, byte[rbp - 44]
        xor al, 3
        mov edx, dword[rbp - 100]
        cmp dl, 32
        sete cl
        xor dl, 16
        or dl, al
        sete al
        or al, cl
        movzx eax, al
        shl eax, 3
cmm_LBB39_92:
        cmp dword[rbp - 68], eax
        mov ecx, dword[rbp - 100]
        jne cmm_LBB39_77
cmm_LBB39_93:
        mov eax, dword[rbp - 64]
        imul eax, dword[rbp - 80]
        mov qword[rbp - 136], rax
        add eax, -16777216
        cmp eax, -16777215
        jb cmm_LBB39_77
        shr ecx, 3
        mov dword[rbp - 72], ecx
        cmp r13b, 9
        ja cmm_LBB39_96
        mov rax, qword[rbp - 136]
        imul eax, dword[rbp - 72]
        mov rcx, qword[rbp - 96]
        sub rcx, r15
        add rcx, -18
        cmp rcx, rax
        jb cmm_LBB39_77
cmm_LBB39_96:
        push 3
        pop rdx
        mov edi, dword[rbp - 80]
        mov esi, dword[rbp - 64]
        call _ZL10img_createjjj
        mov qword[rbp - 56], rax
        test rax, rax
        je cmm_LBB39_77
        mov dword[rbp - 116], r13d
        mov qword[rbp - 112], r12
        add qword[rbp - 96], r14
        lea rsi, [r14 + r15]
        add rsi, 18
        xor r13d, r13d
cmm_LBB39_98:
        mov rdx, qword[rbp - 136]
        mov eax, edx
        sub eax, r13d
        mov rcx, qword[rbp - 96]
        jbe cmm_LBB39_122
        cmp rsi, rcx
        jae cmm_LBB39_122
        xor edi, edi
        cmp byte[rbp - 116], 10
        jb cmm_LBB39_102
        movzx edi, byte[rsi]
        inc rsi
cmm_LBB39_102:
        mov r12d, edi
        and r12d, 127
        inc r12d
        cmp byte[rbp - 116], 10
        cmovb r12d, edx
        cmp r12d, eax
        ja cmm_LBB39_122
        cmp edi, 128
        push 1
        pop rax
        mov r8d, eax
        cmovb r8d, r12d
        imul r8d, dword[rbp - 72]
        mov rax, rcx
        sub rax, rsi
        mov qword[rbp - 144], r8
        cmp rax, r8
        jb cmm_LBB39_122
        xor r15d, r15d
        mov qword[rbp - 152], rsi
        mov dword[rbp - 128], edi
cmm_LBB39_105:
        sub r12d, 1
        jb cmm_LBB39_115
        cmp edi, 128
        mov ecx, 0
        cmovb ecx, r15d
        cmp byte[rbp - 44], 3
        jne cmm_LBB39_109
        movzx eax, byte[rsi + rcx]
        imul edi, eax, 65793
        cmp dword[rbp - 68], 0
        je cmm_LBB39_113
        movzx ecx, byte[rsi + rcx + 1]
        jmp cmm_LBB39_114
cmm_LBB39_109:
        movzx eax, word[rsi + rcx]
        cmp dword[rbp - 100], 16
        jne cmm_LBB39_111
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
        cmp dword[rbp - 68], 0
        mov eax, 255
        cmove ecx, eax
        jmp cmm_LBB39_114
cmm_LBB39_111:
        movzx edi, byte[rsi + rcx + 2]
        shl edi, 16
        or edi, eax
        cmp dword[rbp - 68], 0
        je cmm_LBB39_113
        movzx ecx, byte[rsi + rcx + 3]
        jmp cmm_LBB39_114
cmm_LBB39_113:
        mov ecx, 255
cmm_LBB39_114:
        mov eax, r13d
        xor edx, edx
        mov r8d, dword[rbp - 80]
        div r8d
        mov esi, edx
        not esi
        add esi, r8d
        mov r8d, dword[rbp - 88]
        test r8b, 16
        cmove esi, edx
        mov edx, eax
        not edx
        add edx, dword[rbp - 64]
        cmp r8b, 32
        cmovae edx, eax
        shl ecx, 24
        or ecx, edi
        mov rdi, qword[rbp - 56]
        call _ZL9img_storeP12libimg_imagejjj
        inc r13d
        add r15d, dword[rbp - 72]
        mov rsi, qword[rbp - 152]
        mov edi, dword[rbp - 128]
        jmp cmm_LBB39_105
cmm_LBB39_115:
        add rsi, qword[rbp - 144]
        jmp cmm_LBB39_98
cmm_LBB39_116:
        mov rdi, qword[rbp - 56]
        call _ZL11img_destroym
cmm_LBB39_117:
        xor r15d, r15d
cmm_LBB39_118:
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
        test r15, r15
        je cmm_LBB39_120
        mov rdi, qword[rbx + 72]
        call _ZL11img_destroym
        mov qword[rbx + 72], r15
        push 80
        pop rcx
        mov rdi, rbx
        mov rsi, r15
        rep movsb
        mov al, 1
        jmp cmm_LBB39_121
cmm_LBB39_120:
        xor eax, eax
cmm_LBB39_121:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB39_122:
        cmp edx, r13d
        jne cmm_LBB39_124
cmm_LBB39_123:
        mov r15, qword[rbp - 56]
        jmp cmm_LBB39_118
cmm_LBB39_124:
        mov rdi, qword[rbp - 56]
        call _ZL11img_destroym
        mov r12, qword[rbp - 112]
        jmp cmm_LBB39_77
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
        cmp eax, 20
        jne cmm_LBB45_8
        lea rdi, [filename_area]
        lea rdx, [cmm_L_str_30]
        push 1
        pop rcx
        mov esi, 1024
        call _ZL16cmm_string_write9CmmOutputmbm
        mov eax, dword[saving_type]
cmm_LBB45_8:
        cmp eax, 22
        jne cmm_LBB45_9
        push 1
        pop rbx
        lea rdi, [filename_area]
        lea rdx, [cmm_L_str_31]
        mov esi, 1024
        mov ecx, ebx
        call _ZL16cmm_string_write9CmmOutputmbm
        mov eax, dword[saving_type]
        jmp cmm_LBB45_13
cmm_LBB45_9:
        push 5
        pop rbx
cmm_LBB45_13:
        cmp eax, 21
        jne cmm_LBB45_15
        lea rdi, [filename_area]
        lea rdx, [cmm_L_str_32]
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
        lea rax, [cmm_L_str_33]
        jmp cmm_LBB45_21
cmm_LBB45_20:
        lea rax, [cmm_L_str_34]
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
        call _ZL10cmm_canvasv
        mov rax, qword[_ZL7cmm_box+16]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdi, r14
        mov rdx, rbx
        pop rbx
        pop r14
        pop rbp
        jmp rax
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
        lea rsi, [cmm_L_str_35]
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
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        lea rdi, [text_w]
        call _Z9dimensionPKc
        mov ebx, eax
        lea rdi, [text_h]
        call _Z9dimensionPKc
        mov qword[rbp - 72], rbx
        test ebx, ebx
        setne dl
        mov qword[rbp - 64], rax
        test eax, eax
        setne cl
        test dl, cl
        je cmm_LBB51_22
        mov rdi, qword[main_image+72]
        mov ebx, dword[main_image+4]
        mov r14d, dword[main_image+8]
        mov qword[rbp - 104], rdi
        call _ZL9img_firstm
        test rax, rax
        je cmm_LBB51_29
        mov edx, ebx
        add edx, -1
        setb cl
        mov esi, r14d
        add esi, -1
        setb dil
        and dil, cl
        mov byte[rbp - 41], dil
        shl rdx, 8
        mov qword[rbp - 160], rdx
        mov rdx, qword[rbp - 72]
        lea ecx, [rdx - 1]
        mov qword[rbp - 144], rcx
        shl rsi, 8
        mov qword[rbp - 120], rsi
        mov rcx, qword[rbp - 64]
        lea esi, [rcx - 1]
        mov qword[rbp - 136], rsi
        mov ecx, ecx
        mov qword[rbp - 128], rcx
        mov rcx, rax
        mov eax, edx
        mov qword[rbp - 192], rax
        xor r15d, r15d
        xor eax, eax
        mov dword[rbp - 52], ebx
        mov dword[rbp - 48], r14d
cmm_LBB51_3:
        test rcx, rcx
        je cmm_LBB51_23
        cmp byte[rbp - 41], 0
        je cmm_LBB51_27
        mov qword[rbp - 112], rax
        mov eax, dword[rcx + 4]
        test eax, eax
        je cmm_LBB51_28
        cmp ebx, eax
        ja cmm_LBB51_28
        cmp r14d, dword[rcx + 8]
        ja cmm_LBB51_28
        mov qword[rbp - 96], rcx
        mov edx, dword[rcx + 32]
        mov rdi, qword[rbp - 72]
        mov rsi, qword[rbp - 64]
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB51_28
        mov r14, rax
        xor ebx, ebx
        mov qword[rbp - 176], r15
        mov qword[rbp - 168], rax
cmm_LBB51_10:
        cmp rbx, qword[rbp - 128]
        je cmm_LBB51_19
        mov rax, qword[rbp - 120]
        imul rax, rbx
        mov qword[rbp - 152], rax
        xor ecx, ecx
        xor r12d, r12d
        mov qword[rbp - 184], rbx
cmm_LBB51_12:
        cmp qword[rbp - 192], r12
        je cmm_LBB51_18
        xor esi, esi
        mov edi, 0
        cmp dword[rbp - 72], 1
        je cmm_LBB51_15
        mov rax, rcx
        xor edx, edx
        div qword[rbp - 144]
        mov rdi, rax
cmm_LBB51_15:
        mov qword[rbp - 208], r12
        mov qword[rbp - 216], rcx
        cmp dword[rbp - 64], 1
        mov ecx, dword[rbp - 52]
        je cmm_LBB51_17
        mov rax, qword[rbp - 152]
        xor edx, edx
        div qword[rbp - 136]
        mov rsi, rax
cmm_LBB51_17:
        mov r15d, edi
        shr r15d, 8
        mov qword[rbp - 200], rsi
        mov r13d, esi
        shr r13d, 8
        lea eax, [r15 + 1]
        cmp eax, ecx
        mov r12d, r15d
        adc r12d, 0
        lea eax, [r13 + 1]
        cmp eax, dword[rbp - 48]
        mov ebx, r13d
        adc ebx, 0
        mov r14, qword[rbp - 96]
        mov qword[rbp - 80], rdi
        mov rdi, r14
        mov esi, r15d
        mov edx, r13d
        call _ZL9img_pixelPK12libimg_imagejj
        mov dword[rbp - 84], eax
        mov rdi, r14
        mov esi, r12d
        mov edx, r13d
        call _ZL9img_pixelPK12libimg_imagejj
        mov ecx, 255
        mov r13, qword[rbp - 80]
        and r13d, ecx
        mov edi, dword[rbp - 84]
        mov esi, eax
        mov edx, r13d
        call _ZL8img_lerpjjj
        mov dword[rbp - 80], eax
        mov rdi, r14
        mov esi, r15d
        mov edx, ebx
        call _ZL9img_pixelPK12libimg_imagejj
        mov r15d, eax
        mov rdi, r14
        mov esi, r12d
        mov edx, ebx
        call _ZL9img_pixelPK12libimg_imagejj
        mov edi, r15d
        mov esi, eax
        mov edx, r13d
        call _ZL8img_lerpjjj
        mov rdx, qword[rbp - 200]
        mov ecx, 255
        and edx, ecx
        mov edi, dword[rbp - 80]
        mov esi, eax
        call _ZL8img_lerpjjj
        mov r14, qword[rbp - 168]
        mov rdi, r14
        mov r12, qword[rbp - 208]
        mov esi, r12d
        mov rbx, qword[rbp - 184]
        mov edx, ebx
        mov ecx, eax
        call _ZL9img_storeP12libimg_imagejjj
        inc r12
        mov rcx, qword[rbp - 216]
        add rcx, qword[rbp - 160]
        mov r15, qword[rbp - 176]
        jmp cmm_LBB51_12
cmm_LBB51_18:
        inc rbx
        jmp cmm_LBB51_10
cmm_LBB51_19:
        test r15, r15
        je cmm_LBB51_21
        mov qword[r15 + 16], r14
        mov qword[r14 + 24], r15
cmm_LBB51_21:
        mov rcx, qword[rbp - 96]
        mov eax, dword[rcx + 64]
        mov dword[r14 + 64], eax
        mov eax, dword[rcx + 68]
        mov dword[r14 + 68], eax
        cmp qword[rbp - 104], rcx
        mov rax, qword[rbp - 112]
        cmove rax, r14
        mov rcx, qword[rcx + 16]
        mov r15, r14
        mov ebx, dword[rbp - 52]
        mov r14d, dword[rbp - 48]
        jmp cmm_LBB51_3
cmm_LBB51_22:
        lea rax, [cmm_L_str_36]
        jmp cmm_LBB51_30
cmm_LBB51_23:
        test rax, rax
        je cmm_LBB51_29
        mov rdi, qword[main_image+72]
        mov rbx, rax
        call _ZL11img_destroym
        mov qword[main_image+72], rbx
        call _Z15index_animationv
        mov rsi, qword[main_image+72]
        test rsi, rsi
        je cmm_LBB51_26
        lea rdi, [main_image]
        push 80
        pop rcx
        rep movsb
cmm_LBB51_26:
        and dword[scroll_y], 0
        and dword[scroll_x], 0
        jmp cmm_LBB51_31
cmm_LBB51_27:
        xor r15d, r15d
cmm_LBB51_28:
        mov rdi, r15
        call _ZL11img_destroym
cmm_LBB51_29:
        lea rax, [cmm_L_str_37]
cmm_LBB51_30:
        mov qword[message], rax
cmm_LBB51_31:
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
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
        cmp edi, 1
        je cmm_LBB52_72
        mov r12d, edi
        mov eax, dword[frame_count]
        cmp eax, 2
        setl cl
        cmp edi, 25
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
        cmp r12d, 26
        je cmm_LBB52_7
        cmp r12d, 24
        jne cmm_LBB52_10
cmm_LBB52_7:
        xor edi, edi
        cmp r12d, 26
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
        je cmm_LBB52_65
        lea eax, [r12 - 11]
        cmp eax, 3
        ja cmm_LBB52_14
        mov dword[active_tool], r12d
        cmp r12d, 14
        jne cmm_LBB52_65
cmm_LBB52_13:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z20set_text_scale_editsv
cmm_LBB52_14:
        lea eax, [r12 - 15]
        cmp eax, 1
        ja cmm_LBB52_16
        xor esi, esi
        cmp r12d, 15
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
cmm_LBB52_16:
        lea eax, [r12 - 17]
        cmp eax, 1
        ja cmm_LBB52_23
        call _ZL9img_firstm
        test rax, rax
        je cmm_LBB52_63
        mov ecx, dword[rax + 32]
        cmp ecx, 7
        je cmm_LBB52_33
        cmp ecx, 3
        je cmm_LBB52_31
        cmp ecx, 6
        je cmm_LBB52_32
        cmp ecx, 2
        jne cmm_LBB52_63
        push 3
        jmp cmm_LBB52_34
cmm_LBB52_23:
        cmp r12d, 41
        jl cmm_LBB52_26
        add r12d, -40
        lea rdi, [main_image]
        mov esi, r12d
        call _ZN12libimg_image12convert_intoEj
        test al, al
        je cmm_LBB52_28
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z15index_animationv
cmm_LBB52_26:
        cmp r12d, 19
        jne cmm_LBB52_29
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z11event_scalev
cmm_LBB52_28:
        lea rax, [cmm_L_str_39]
        jmp cmm_LBB52_64
cmm_LBB52_29:
        lea eax, [r12 - 20]
        cmp eax, 2
        ja cmm_LBB52_43
        mov dword[saving_type], r12d
        jmp cmm_LBB52_65
cmm_LBB52_31:
        push 4
        jmp cmm_LBB52_34
cmm_LBB52_32:
        xor edi, edi
        mov dl, 1
        mov dword[rbp - 44], edx
        jmp cmm_LBB52_35
cmm_LBB52_33:
        push 1
cmm_LBB52_34:
        pop rdi
        mov dword[rbp - 44], 0
cmm_LBB52_35:
        mov rdx, rax
cmm_LBB52_36:
        test rdx, rdx
        je cmm_LBB52_41
        cmp dword[rdx + 32], ecx
        jne cmm_LBB52_63
        mov esi, dword[rdx + 4]
        cmp esi, dword[rax + 4]
        jne cmm_LBB52_63
        mov esi, dword[rdx + 8]
        cmp esi, dword[rax + 8]
        jne cmm_LBB52_63
        mov rdx, qword[rdx + 16]
        jmp cmm_LBB52_36
cmm_LBB52_41:
        cmp byte[rbp - 44], 0
        je cmm_LBB52_45
        mov edi, dword[rax + 8]
        add edi, 7
        shr edi, 3
        mov rbx, rax
        imul edi, dword[rax + 4]
        jmp cmm_LBB52_46
cmm_LBB52_43:
        cmp r12d, 23
        jne cmm_LBB52_69
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z10event_savev
cmm_LBB52_45:
        imul edi, dword[rax + 4]
        mov rbx, rax
        imul edi, dword[rax + 8]
cmm_LBB52_46:
        mov r15d, edi
        mov rdi, r15
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB52_63
        mov r14, rax
        mov rdx, rbx
        mov qword[rbp - 80], rax
        mov qword[rbp - 72], r15
cmm_LBB52_48:
        test rdx, rdx
        je cmm_LBB52_66
        cmp byte[rbp - 44], 0
        je cmm_LBB52_53
        xor eax, eax
cmm_LBB52_51:
        cmp r15, rax
        je cmm_LBB52_53
        mov byte[r14 + rax], 0
        inc rax
        jmp cmm_LBB52_51
cmm_LBB52_53:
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
cmm_LBB52_54:
        cmp r13d, eax
        jae cmm_LBB52_62
        mov eax, r13d
        not eax
        mov dword[rbp - 56], eax
        xor r15d, r15d
cmm_LBB52_56:
        cmp r15d, ebx
        jae cmm_LBB52_61
        mov r14, r12
        cmp r12d, 17
        jne cmm_LBB52_59
        mov eax, r15d
        not eax
        add ebx, eax
        mov r12d, r13d
        jmp cmm_LBB52_60
cmm_LBB52_59:
        mov r12d, dword[rdx + 8]
        add r12d, dword[rbp - 56]
        mov ebx, r15d
cmm_LBB52_60:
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
        jmp cmm_LBB52_56
cmm_LBB52_61:
        inc r13d
        mov eax, dword[rdx + 8]
        jmp cmm_LBB52_54
cmm_LBB52_62:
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
        jmp cmm_LBB52_48
cmm_LBB52_63:
        lea rax, [cmm_L_str_38]
cmm_LBB52_64:
        mov qword[message], rax
cmm_LBB52_65:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB52_66:
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
        mov rsi, qword[main_image+72]
        test rsi, rsi
        je cmm_LBB52_68
        lea rdi, [main_image]
        push 80
        pop rcx
        rep movsb
cmm_LBB52_68:
        and dword[scroll_y], 0
        and dword[scroll_x], 0
        cmp dword[active_tool], 14
        je cmm_LBB52_13
        jmp cmm_LBB52_65
cmm_LBB52_69:
        cmp dword[active_tool], 14
        jne cmm_LBB52_65
        lea rdi, [keep_ratio]
        mov esi, r12d
        call _ZN8checkbox5clickEj
        test al, al
        je cmm_LBB52_65
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z12adjust_ratiov
cmm_LBB52_72:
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
        sub rsp, 24
        call cmm_box_event
        mov qword[_ZL7cmm_key], rax
        mov rdx, rax
        shr rdx, 32
        mov byte[_ZL12key_scancode], dl
        cmp dl, 1
        je cmm_LBB55_75
        cmp dword[frame_count], 2
        movzx ecx, dl
        jl cmm_LBB55_6
        cmp dl, 81
        je cmm_LBB55_16
        cmp ecx, 73
        je cmm_LBB55_16
        cmp ecx, 57
        jne cmm_LBB55_6
        push 25
        jmp cmm_LBB55_50
cmm_LBB55_6:
        bt rax, 42
        jb cmm_LBB55_13
        mov eax, dword[active_tool]
cmm_LBB55_8:
        cmp eax, 14
        jne cmm_LBB55_17
        mov r14d, dword[edit_w+56]
        mov eax, dword[edit_h+56]
        mov esi, eax
        or esi, r14d
        test sil, 2
        je cmm_LBB55_19
        cmp dl, 28
        je cmm_LBB55_34
        cmp ecx, 15
        jne cmm_LBB55_35
        xor r14d, 2
        mov dword[edit_w+56], r14d
        xor eax, 2
        mov dword[edit_h+56], eax
        jmp cmm_LBB55_66
cmm_LBB55_13:
        cmp dl, 31
        je cmm_LBB55_24
        cmp ecx, 24
        jne cmm_LBB55_25
        push 10
        jmp cmm_LBB55_50
cmm_LBB55_16:
        xor eax, eax
        cmp dl, 73
        setne al
        lea edi, [2*rax + 24]
        jmp cmm_LBB55_51
cmm_LBB55_17:
        cmp dl, 28
        setne sil
        cmp eax, 11
        setne al
        or al, sil
        jne cmm_LBB55_19
        push 23
        jmp cmm_LBB55_50
cmm_LBB55_19:
        cmp dl, 80
        je cmm_LBB55_33
        cmp ecx, 75
        je cmm_LBB55_31
        cmp ecx, 77
        je cmm_LBB55_32
        cmp ecx, 72
        jne cmm_LBB55_66
        add dword[scroll_y], -25
        jmp cmm_LBB55_66
cmm_LBB55_24:
        push 11
        jmp cmm_LBB55_50
cmm_LBB55_25:
        mov eax, dword[active_tool]
        cmp eax, 13
        jne cmm_LBB55_8
        cmp dl, 19
        je cmm_LBB55_49
        cmp ecx, 47
        je cmm_LBB55_47
        cmp ecx, 38
        je cmm_LBB55_48
        cmp ecx, 35
        jne cmm_LBB55_66
        push 15
        jmp cmm_LBB55_50
cmm_LBB55_31:
        add dword[scroll_x], -25
        jmp cmm_LBB55_66
cmm_LBB55_32:
        add dword[scroll_x], 25
        jmp cmm_LBB55_66
cmm_LBB55_33:
        add dword[scroll_y], 25
        jmp cmm_LBB55_66
cmm_LBB55_34:
        push 19
        jmp cmm_LBB55_50
cmm_LBB55_35:
        call _ZL10cmm_canvasv
        test r14b, 2
        lea rsi, [edit_h]
        lea rdi, [edit_w]
        mov rbx, rdi
        cmove rbx, rsi
        mov rax, qword[_ZL7cmm_key]
        mov rcx, rax
        shr rcx, 40
        mov edx, ecx
        and edx, 12
        cmp edx, 4
        jne cmm_LBB55_64
        test r14b, 2
        mov rdx, rdi
        cmove rdx, rsi
        mov rdx, qword[rdx + 40]
        test rdx, rdx
        je cmm_LBB55_64
        test r14b, 2
        cmove rdi, rsi
        mov esi, dword[rdi + 56]
        mov edi, esi
        and edi, 2050
        cmp edi, 2
        jne cmm_LBB55_64
        mov dil, byte[_ZL12key_scancode]
        lea r8d, [rdi - 45]
        cmp r8b, 1
        ja cmm_LBB55_52
        test sil, 4
        je cmm_LBB55_65
        test r14b, 2
        lea rax, [edit_h+64]
        lea rcx, [edit_w+64]
        cmove rcx, rax
        mov eax, dword[rcx]
        lea rcx, [edit_h+76]
        lea rsi, [edit_w+76]
        cmove rsi, rcx
        movzx ecx, word[rsi]
        cmp eax, ecx
        je cmm_LBB55_65
        test r14b, 2
        lea rsi, [edit_h+60]
        lea rdi, [edit_w+60]
        cmove rdi, rsi
        mov esi, dword[rdi]
        lea r8, [edit_h+32]
        lea rdi, [edit_w+32]
        cmove rdi, r8
        cmp esi, ecx
        jb cmm_LBB55_65
        cmp eax, esi
        ja cmm_LBB55_65
        cmp esi, dword[rdi]
        ja cmm_LBB55_65
        mov esi, eax
        sub esi, ecx
        mov edi, ecx
        cmovb edi, eax
        add rdx, rdi
        sub ecx, eax
        cmovb ecx, esi
        push 13
        pop rdi
        push 1
        pop r8
        mov esi, 131
        call cmm_call
        test rax, rax
        jne cmm_LBB55_65
        cmp byte[_ZL12key_scancode], 45
        jne cmm_LBB55_65
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        call qword[_ZL7cmm_box+24]
        jmp cmm_LBB55_65
cmm_LBB55_47:
        push 16
        jmp cmm_LBB55_50
cmm_LBB55_48:
        push 17
        jmp cmm_LBB55_50
cmm_LBB55_49:
        push 18
cmm_LBB55_50:
        pop rdi
cmm_LBB55_51:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z7commandi
cmm_LBB55_52:
        cmp dil, 47
        jne cmm_LBB55_64
        lea rdi, [rbp - 64]
        call cmm_clip_count
        test rax, rax
        jle cmm_LBB55_65
        mov r13, rax
        sub r13d, 1
        jb cmm_LBB55_65
        mov rcx, qword[rbp - 64]
        lea r8, [rbp - 48]
        mov edi, r13d
        xor esi, esi
        xor edx, edx
        call cmm_clip_read
        mov r12, rax
        add rax, -8388609
        cmp rax, -8388608
        jb cmm_LBB55_65
        cmp r12, 196605
        ja cmm_LBB55_65
        cmp dword[rbp - 48], 0
        jne cmm_LBB55_65
        lea rdi, [r12 + 13]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB55_65
        mov r14, rax
        mov r15, rax
        add r15, 12
        mov rcx, qword[rbp - 64]
        lea r8, [rbp - 48]
        mov edi, r13d
        mov rsi, r15
        mov rdx, r12
        call cmm_clip_read
        cmp rax, r12
        jne cmm_LBB55_74
        lea eax, [r12 + 12]
        mov dword[r14], eax
        mov eax, dword[rbp - 48]
        xor ecx, ecx
        cmp eax, 1
        sete cl
        xor ecx, 3
        test eax, eax
        cmove ecx, eax
        mov dword[r14 + 4], ecx
        jne cmm_LBB55_62
        mov eax, dword[rbp - 44]
        mov dword[r14 + 8], eax
cmm_LBB55_62:
        mov byte[r14 + r12 + 12], 0
        mov ecx, dword[r14]
        mov eax, ecx
        add eax, -12
        je cmm_LBB55_67
        add ecx, -13
        cmp byte[r15 + rcx], 0
        cmove eax, ecx
        jmp cmm_LBB55_68
cmm_LBB55_64:
        movzx r8d, cl
        movzx ecx, byte[_ZL12key_scancode]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdi, rbx
        mov edx, eax
        call qword[_ZL7cmm_box+32]
cmm_LBB55_65:
        call _Z12adjust_ratiov
cmm_LBB55_66:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB55_67:
        xor eax, eax
cmm_LBB55_68:
        mov r12d, eax
        test eax, eax
        je cmm_LBB55_72
        mov eax, dword[r14 + 8]
        mov dword[rbp - 52], eax
        cmp eax, 1
        je cmm_LBB55_72
        mov rdi, r12
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB55_74
        mov r13, rax
        mov rdi, r15
        mov rsi, rax
        mov edx, r12d
        mov ecx, dword[rbp - 52]
        call cmm_clip_convert
        mov r12, rax
        mov eax, dword[r13 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r13], rdx
        mov qword[rcx + 8*rax], r13
cmm_LBB55_72:
        test r12, r12
        jle cmm_LBB55_74
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdi, rbx
        mov rdx, r15
        mov ecx, r12d
        call qword[_ZL7cmm_box+24]
cmm_LBB55_74:
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
        jmp cmm_LBB55_65
cmm_LBB55_75:
        call _ZL11ExitProcessv
_Z10move_thumbiiii:
        push rbp
        mov rbp, rsp
        mov r8d, edx
        mov eax, edx
        imul eax, edx
        xor edx, edx
        idiv ecx
        cmp eax, 16
        push 15
        pop r9
        cmovge r9d, eax
        sub ecx, r8d
        sub r8d, r9d
        cmp dword[_ZL5mouse.7], 0
        je cmm_LBB56_1
        imul edi, r8d
        mov eax, edi
        cdq
        idiv ecx
        mov edx, esi
        sub edx, eax
        lea edi, [rax + r9]
        shr r9d, 1
        cmp esi, edi
        cmovge edx, r9d
        cmp esi, eax
        cmovl edx, r9d
        mov dword[drag_offset], edx
        jmp cmm_LBB56_3
cmm_LBB56_1:
        mov edx, dword[drag_offset]
cmm_LBB56_3:
        sub esi, edx
        cmp esi, r8d
        mov edx, r8d
        cmovl edx, esi
        xor eax, eax
        or esi, r8d
        cmovns eax, edx
        imul eax, ecx
        cdq
        idiv r8d
        pop rbp
        ret
_Z7pointerv:
        push rbp
        mov rbp, rsp
        call _ZL13cmm_mouse_getv
        cmp dword[active_tool], 14
        jne cmm_LBB57_2
        lea rdi, [edit_w]
        call _ZL14edit_box_mousem
        lea rdi, [edit_h]
        call _ZL14edit_box_mousem
cmm_LBB57_2:
        mov eax, dword[_ZL5mouse.19]
        mov ecx, dword[_ZL5mouse.13]
        mov edx, eax
        or edx, ecx
        je cmm_LBB57_4
        imul ecx, ecx, 25
        add dword[scroll_x], ecx
        imul eax, eax, 25
        add dword[scroll_y], eax
        call _Z11draw_canvasv
cmm_LBB57_4:
        cmp dword[_ZL5mouse.7], 0
        je cmm_LBB57_15
        and dword[drag_axis], 0
        mov eax, dword[_ZL5mouse.0]
        mov edx, 163
        cmp eax, edx
        setge sil
        mov ecx, dword[canvas_w]
        add edx, ecx
        cmp eax, edx
        setl dil
        and dil, sil
        cmp dil, 1
        jne cmm_LBB57_10
        mov esi, dword[_ZL5mouse.1]
        mov edi, dword[canvas_h]
        lea r8d, [rdi + 42]
        cmp esi, r8d
        jl cmm_LBB57_10
        add edi, 57
        cmp esi, edi
        jge cmm_LBB57_10
        cmp dword[main_image+4], ecx
        jle cmm_LBB57_10
        mov dword[drag_axis], 1
cmm_LBB57_10:
        cmp eax, edx
        jl cmm_LBB57_15
        add ecx, 178
        cmp eax, ecx
        setl cl
        mov eax, dword[_ZL5mouse.1]
        cmp eax, 42
        setge dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB57_15
        mov ecx, dword[canvas_h]
        lea edx, [rcx + 42]
        cmp eax, edx
        jge cmm_LBB57_15
        cmp dword[main_image+8], ecx
        jle cmm_LBB57_15
        mov dword[drag_axis], 2
cmm_LBB57_15:
        cmp dword[_ZL5mouse.14], 0
        je cmm_LBB57_16
        mov eax, dword[drag_axis]
        cmp eax, 1
        jne cmm_LBB57_20
        mov ecx, dword[main_image+4]
        mov edx, dword[canvas_w]
        cmp ecx, edx
        jle cmm_LBB57_25
        mov edi, dword[scroll_x]
        mov esi, -163
        add esi, dword[_ZL5mouse.0]
        call _Z10move_thumbiiii
        mov dword[scroll_x], eax
        mov eax, dword[drag_axis]
cmm_LBB57_20:
        cmp eax, 2
        jne cmm_LBB57_23
        mov ecx, dword[main_image+8]
        mov edx, dword[canvas_h]
        cmp ecx, edx
        jle cmm_LBB57_25
        mov edi, dword[scroll_y]
        mov esi, dword[_ZL5mouse.1]
        add esi, -42
        call _Z10move_thumbiiii
        mov dword[scroll_y], eax
        mov eax, dword[drag_axis]
cmm_LBB57_23:
        test eax, eax
        je cmm_LBB57_24
cmm_LBB57_25:
        pop rbp
        jmp _Z11draw_canvasv
cmm_LBB57_16:
        and dword[drag_axis], 0
cmm_LBB57_24:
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
        and dword[_ZL5mouse.19], 0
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
        and dword[_ZL5mouse.13], 0
        or r13d, ecx
        and r13d, 7
        mov edx, dword[_ZL5mouse.0]
        mov esi, dword[_ZL5mouse.14]
        test esi, esi
        setne al
        test r13d, r13d
        sete r8b
        and r8b, al
        mov eax, r13d
        cmovne eax, esi
        mov edi, dword[_ZL5mouse.1]
        xor r9d, r9d
        mov dword[_ZL5mouse.3], eax
        movzx eax, r8b
        mov dword[_ZL5mouse.8], eax
        test cl, 7
        setne r9b
        mov dword[_ZL5mouse.7], r9d
        je cmm_LBB58_4
        mov byte[_ZL5mouse.10], 0
        mov cl, 1
        jmp cmm_LBB58_8
cmm_LBB58_4:
        xor edx, r15d
        xor edi, r12d
        or edi, edx
        setne cl
        test esi, esi
        je cmm_LBB58_6
        test cl, cl
        je cmm_LBB58_6
        mov byte[_ZL5mouse.10], 1
        xor ecx, ecx
        jmp cmm_LBB58_8
cmm_LBB58_6:
        mov cl, byte[_ZL5mouse.10]
        xor cl, 1
cmm_LBB58_8:
        mov byte[_ZL5mouse.12], 0
        test eax, eax
        je cmm_LBB58_16
        test cl, 1
        je cmm_LBB58_16
        call cmm_ticks
        mov r14, rax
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
        mov ecx, dword[_ZL5mouse.3]
        cmp dword[_ZL5mouse.15], ecx
        jne cmm_LBB58_15
        cmp r15d, dword[_ZL5mouse.16]
        jne cmm_LBB58_15
        cmp r12d, dword[_ZL5mouse.17]
        sete dl
        test rax, rax
        setg sil
        and sil, dl
        cmp sil, 1
        jne cmm_LBB58_15
        mov rdx, r14
        sub rdx, qword[_ZL5mouse.18]
        cmp rdx, rax
        ja cmm_LBB58_15
        mov byte[_ZL5mouse.12], 1
cmm_LBB58_15:
        mov qword[_ZL5mouse.18], r14
        mov dword[_ZL5mouse.16], r15d
        mov dword[_ZL5mouse.17], r12d
        cmp byte[_ZL5mouse.12], 0
        mov eax, 0
        cmovne ecx, eax
        mov dword[_ZL5mouse.15], ecx
        mov eax, dword[_ZL5mouse.8]
cmm_LBB58_16:
        test eax, eax
        je cmm_LBB58_18
        mov byte[_ZL5mouse.10], 0
cmm_LBB58_18:
        mov dword[_ZL5mouse.14], r13d
        mov dword[_ZL5mouse.0], r15d
        mov dword[_ZL5mouse.1], r12d
        mov dword[_ZL5mouse.2], ebx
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
        call _ZL10cmm_canvasv
        mov rax, qword[_ZL7cmm_box+40]
        mov edx, dword[_ZL5mouse.0]
        mov ecx, dword[_ZL5mouse.1]
        mov r8d, dword[_ZL5mouse.2]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp rax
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
        lea r14, [cmm_L_str_40]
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
        cmp byte[playing], 1
        push -1
        pop r12
        jne cmm_LBB60_9
        call cmm_ticks
        mov r12, qword[frame_deadline]
        sub r12, rax
        mov eax, 0
        cmovb r12, rax
cmm_LBB60_9:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB60_10
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB60_19
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB60_19:
        mov byte[_ZL17cmm_pending_mouse], 0
        mov ebx, dword[_ZL5mouse.14]
        mov rax, r12
cmm_LBB60_20:
        add rax, -1
        mov qword[rbp - 48], rax
        mov rcx, r12
        push 1
        pop rax
        cmovb rcx, rax
        test ebx, ebx
        cmove rcx, r12
        mov qword[rbp - 56], rcx
cmm_LBB60_21:
        mov esi, 33557023
        push 15
        pop rdi
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test ebx, ebx
        je cmm_LBB60_30
        test rax, rax
        jne cmm_LBB60_30
        mov r13d, dword[_ZL5mouse.0]
        mov r15d, dword[_ZL5mouse.1]
        mov r14d, dword[_ZL5mouse.14]
        mov byte[_ZL17cmm_pending_mouse], 0
        call _ZL13cmm_mouse_getv
        cmp r13d, dword[_ZL5mouse.0]
        jne cmm_LBB60_27
        cmp r15d, dword[_ZL5mouse.1]
        jne cmm_LBB60_27
        mov eax, dword[_ZL5mouse.2]
        mov ecx, eax
        and ecx, 7
        cmp r14d, ecx
        jne cmm_LBB60_27
        and eax, 1792
        jne cmm_LBB60_27
        test r12, r12
        js cmm_LBB60_21
        cmp r12, 2
        mov rax, qword[rbp - 48]
        mov r12, rax
        jb cmm_LBB60_12
        jmp cmm_LBB60_20
cmm_LBB60_10:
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
cmm_LBB60_11:
        call _Z11draw_windowv
        jmp cmm_LBB60_12
cmm_LBB60_27:
        mov byte[_ZL17cmm_pending_mouse], 1
        push 2
        pop rax
cmm_LBB60_34:
        mov rcx, rax
        or rcx, 2
        test eax, 67108868
        cmove rcx, rax
        mov eax, ecx
        and eax, 514
        cmp eax, 512
        jne cmm_LBB60_36
        call _ZL13cmm_mouse_getv
        push 13
        pop rdi
        push 102
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[_ZL5mouse.13], eax
cmm_LBB60_46:
        mov byte[_ZL17cmm_pending_mouse], 1
        call _Z7pointerv
cmm_LBB60_12:
        cmp byte[playing], 1
        jne cmm_LBB60_7
        call cmm_ticks
        cmp rax, qword[frame_deadline]
        jb cmm_LBB60_7
        push 1
        pop rdi
        call _Z13advance_frameb
        call _Z11draw_windowv
        jmp cmm_LBB60_7
cmm_LBB60_36:
        bt ecx, 11
        jb cmm_LBB60_11
        test cl, 2
        jne cmm_LBB60_38
        test cl, 8
        jne cmm_LBB60_45
        test cl, 1
        je cmm_LBB60_12
        call _Z8keyboardv
        jmp cmm_LBB60_11
cmm_LBB60_30:
        test rax, rax
        js cmm_LBB60_51
        push 1
        pop rdi
        test al, 16
        jne cmm_LBB60_48
        bt eax, 25
        jae cmm_LBB60_34
        and dword[_ZL5mouse.2], 0
        and dword[_ZL5mouse.15], 0
        mov byte[_ZL5mouse.10], 0
        and dword[_ZL5mouse.14], 0
        jmp cmm_LBB60_34
cmm_LBB60_38:
        call _ZL13cmm_mouse_getv
        test byte[_ZL5mouse.2+1], 1
        lea rdi, [_ZL11cmm_buttons]
        je cmm_LBB60_46
        mov ecx, dword[_ZL9cmm_count]
        mov eax, dword[_ZL5mouse.0]
        mov edx, dword[_ZL5mouse.1]
        imul rcx, rcx, 20
cmm_LBB60_40:
        test rcx, rcx
        je cmm_LBB60_46
        mov esi, eax
        sub esi, dword[rcx + rdi - 20]
        cmp esi, dword[rcx + rdi - 12]
        jae cmm_LBB60_43
        mov esi, edx
        sub esi, dword[rcx + rdi - 16]
        cmp esi, dword[rcx + rdi - 8]
        jb cmm_LBB60_47
cmm_LBB60_43:
        add rcx, -20
        jmp cmm_LBB60_40
cmm_LBB60_45:
        call _ZL13cmm_mouse_getv
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[_ZL5mouse.19], eax
        jmp cmm_LBB60_46
cmm_LBB60_47:
        movzx edi, word[rcx + rdi - 4]
cmm_LBB60_48:
        call _Z7commandi
        jmp cmm_LBB60_11
cmm_LBB60_51:
        call _ZL11ExitProcessv
_ZL12cmm_load_boxi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_box], 0
        jne cmm_LBB61_10
        lea rdx, [cmm_L_str_41]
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
        lea rcx, [cmm_L_str_42]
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
        lea rcx, [cmm_L_str_43]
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
        lea rcx, [cmm_L_str_44]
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
        lea rcx, [cmm_L_str_45]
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
        lea rcx, [cmm_L_str_46]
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
        lea rsi, [cmm_L_str_47]
        lea rdx, [_ZL7cmm_box+48]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB61_11
        lea rsi, [cmm_L_str_48]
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
        lea rdx, [cmm_L_str_49]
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
        lea rcx, [cmm_L_str_50]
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
        lea rcx, [cmm_L_str_51]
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
        sub rsp, 72
        mov dword[rbp - 60], r9d
        mov dword[rbp - 64], ecx
        mov qword[rbp - 80], r8
        test r8, r8
        setne cl
        mov dword[rbp - 52], esi
        cmp esi, dword[frame_h]
        setl sil
        mov eax, dword[frame_w]
        mov dword[rbp - 44], edi
        cmp edi, eax
        setl dil
        and dil, sil
        and dil, cl
        cmp dil, 1
        jne cmm_LBB71_14
        mov ebx, edx
        and ebx, 15
        inc ebx
        and edx, 16
        mov esi, edx
        shr esi, 3
        add esi, 6
        test edx, edx
        push 9
        pop rcx
        push 16
        pop rdx
        cmove edx, ecx
        lea rcx, [cmm_font6]
        lea rdi, [cmm_font8]
        cmove rdi, rcx
        mov qword[rbp - 96], rdi
        mov dword[rbp - 68], esi
        imul esi, ebx
        mov dword[rbp - 48], esi
        mov qword[rbp - 88], rdx
        mov ecx, edx
        imul ecx, ebx
        mov dword[rbp - 56], ecx
cmm_LBB71_2:
        mov rcx, qword[rbp - 80]
        movzx ecx, byte[rcx]
        test rcx, rcx
        je cmm_LBB71_14
        cmp dword[rbp - 44], eax
        jge cmm_LBB71_14
        mov r14, rcx
        cmp dword[rbp - 60], 0
        je cmm_LBB71_6
        mov edi, dword[rbp - 44]
        mov esi, dword[rbp - 52]
        mov edx, dword[rbp - 48]
        mov ecx, dword[rbp - 56]
        mov r8d, dword[rbp + 16]
        call _ZL7DrawBariiiij
cmm_LBB71_6:
        inc qword[rbp - 80]
        imul r14, qword[rbp - 88]
        add r14, qword[rbp - 96]
        mov qword[rbp - 104], r14
        xor ecx, ecx
cmm_LBB71_7:
        cmp rcx, qword[rbp - 88]
        je cmm_LBB71_15
        mov rax, qword[rbp - 104]
        movzx r15d, byte[rax + rcx]
        mov r14d, ebx
        mov qword[rbp - 112], rcx
        imul r14d, ecx
        add r14d, dword[rbp - 52]
        xor r12d, r12d
        mov r13d, dword[rbp - 44]
cmm_LBB71_9:
        cmp dword[rbp - 68], r12d
        je cmm_LBB71_10
        bt r15d, r12d
        jae cmm_LBB71_13
        mov edi, r13d
        mov esi, r14d
        mov edx, ebx
        mov ecx, ebx
        mov r8d, dword[rbp - 64]
        call _ZL7DrawBariiiij
cmm_LBB71_13:
        inc r12d
        add r13d, ebx
        jmp cmm_LBB71_9
cmm_LBB71_10:
        mov rcx, qword[rbp - 112]
        inc rcx
        jmp cmm_LBB71_7
cmm_LBB71_15:
        mov eax, dword[rbp - 48]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB71_2
cmm_LBB71_14:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL10cmm_canvasv:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZL12cmm_load_boxi
_ZL10cmm_dialogP10opendialogb:
        and dword[o_dialog+72], 0
        cmp qword[o_dialog+80], 0
        je cmm_LBB73_31
        cmp dword[o_dialog], 2
        ja cmm_LBB73_31
        cmp byte[_ZL8cmm_proc+9376], 0
        jne cmm_LBB73_31
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        call _ZL13cmm_load_proci
        test al, al
        je cmm_LBB73_30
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
        je cmm_LBB73_30
        lea rdi, [_ZL8cmm_proc+32]
        call qword[_ZL8cmm_proc+8]
        cmp dword[_ZL8cmm_proc+36], 2
        je cmm_LBB73_30
        test bl, bl
        je cmm_LBB73_25
        mov rsi, qword[o_dialog+32]
        test rsi, rsi
        je cmm_LBB73_9
        mov rdx, qword[o_dialog+40]
        lea rdi, [_ZL8cmm_proc+4136]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB73_30
cmm_LBB73_9:
        mov rax, qword[o_dialog+96]
        test rax, rax
        je cmm_LBB73_14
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
cmm_LBB73_11:
        lea r8, [rdx + rsi]
        cmp r8, -1
        je cmm_LBB73_30
        mov r8b, byte[rax + rsi + 1]
        mov byte[rsi + rdi + 8233], r8b
        inc rsi
        test r8b, r8b
        jne cmm_LBB73_11
        cmp rsi, rcx
        jae cmm_LBB73_30
cmm_LBB73_14:
        mov rax, qword[o_dialog+112]
        cmp dword[_ZL8cmm_proc+32], 0
        sete cl
        test rax, rax
        setne dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB73_24
        mov ecx, dword[rax]
        test ecx, ecx
        je cmm_LBB73_24
        lea edx, [rcx - 95]
        cmp edx, -90
        jb cmm_LBB73_30
        lea edx, [rcx - 5]
        cmp byte[rax + rdx + 4], 0
        jne cmm_LBB73_30
        mov rsi, rax
        add rsi, 4
        add ecx, -4
        push 1
        pop rdx
cmm_LBB73_19:
        cmp rcx, 2
        jb cmm_LBB73_23
        cmp byte[rax + rcx + 2], 0
        jne cmm_LBB73_22
        dec rcx
        jmp cmm_LBB73_19
cmm_LBB73_22:
        mov edx, ecx
cmm_LBB73_23:
        mov dword[_ZL8cmm_proc+9280], edx
        lea r14, [_ZL8cmm_proc+9280]
        lea rdi, [_ZL8cmm_proc+9284]
        call _ZL6memmovmmj
        mov qword[_ZL8cmm_proc+9264], r14
cmm_LBB73_24:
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
        jne cmm_LBB73_30
cmm_LBB73_25:
        mov rdi, qword[o_dialog+80]
        mov rsi, qword[o_dialog+88]
        lea rdx, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB73_30
        mov r14, qword[o_dialog+32]
        mov rsi, qword[o_dialog+40]
        lea rdx, [_ZL8cmm_proc+4136]
        mov rdi, r14
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB73_30
        mov rdi, qword[o_dialog+96]
        mov rsi, qword[o_dialog+104]
        lea rdx, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB73_30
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
        je cmm_LBB73_30
        mov dword[o_dialog+72], 1
cmm_LBB73_30:
        pop rbx
        pop r14
        pop rbp
cmm_LBB73_31:
        ret
_ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer:
        mov byte[rdi], 0
        test rsi, rsi
        je cmm_LBB74_1
        push rbp
        mov rbp, rsp
        mov ecx, 4096
        cmp rdx, rcx
        cmovb rcx, rdx
        xor edx, edx
cmm_LBB74_4:
        cmp rcx, rdx
        setne al
        je cmm_LBB74_6
        mov r8b, byte[rsi + rdx]
        mov byte[rdi + rdx], r8b
        inc rdx
        test r8b, r8b
        jne cmm_LBB74_4
cmm_LBB74_6:
        pop rbp
        ret
cmm_LBB74_1:
        mov al, 1
        ret
_ZL17cmm_dialog_redrawv:
        push rbp
        mov rbp, rsp
        call qword[_ZL8cmm_proc+24]
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB75_2
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB75_2:
        pop rbp
        ret
_ZL15cmm_dialog_fits15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB76_1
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
cmm_LBB76_1:
        mov al, 1
        ret
_ZL15cmm_dialog_copy15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB77_1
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
cmm_LBB77_1:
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
cmm_LBB79_2:
        sub esi, 1
        jb cmm_LBB79_6
        movzx edx, byte[rdi]
        xor eax, edx
        mov edx, ecx
cmm_LBB79_4:
        sub edx, 1
        jb cmm_LBB79_1
        mov r8d, eax
        shr r8d, 1
        and eax, 1
        neg eax
        and eax, -306674912
        xor eax, r8d
        jmp cmm_LBB79_4
cmm_LBB79_1:
        inc rdi
        jmp cmm_LBB79_2
cmm_LBB79_6:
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
cmm_LBB80_1:
        cmp ecx, eax
        ja cmm_LBB80_2
        imul ecx, ecx, 10
        jmp cmm_LBB80_1
cmm_LBB80_2:
        push rbp
        mov rbp, rsp
cmm_LBB80_3:
        test ecx, ecx
        je cmm_LBB80_5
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
        jmp cmm_LBB80_3
cmm_LBB80_5:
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
cmm_LBB81_1:
        cmp ecx, 32
        jae cmm_LBB81_2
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
        jmp cmm_LBB81_1
cmm_LBB81_2:
        pop rbp
        ret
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
        jle cmm_LBB82_2
        mov qword[rbx], rax
cmm_LBB82_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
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
        lea rax, [cmm_L_str_52]
        lea rdx, [cmm_L_str_53]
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
        jle cmm_LBB84_74
        mov rbx, rax
        mov qword[rbp - 168], r13
        and qword[rbp - 160], 0
        and dword[rbp - 152], 0
        mov dword[rbp - 148], r15d
        lea rcx, [cmm_L_str_54]
        mov qword[rbp - 48], 0
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB84_70
        cmp dword[rax], 65538
        jne cmm_LBB84_3
        lea rcx, [cmm_L_str_55]
        mov qword[rbp - 48], 0
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB84_70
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
        jne cmm_LBB84_6
        test r12b, r12b
        je cmm_LBB84_63
        cmp r15d, 13
        jb cmm_LBB84_3
        cmp dword[r8], 827801938
        jne cmm_LBB84_3
        mov ecx, dword[r8 + 4]
        mov qword[rbp - 48], 0
        test ecx, ecx
        je cmm_LBB84_70
        mov r12d, dword[r8 + 8]
        test r12d, r12d
        je cmm_LBB84_70
        mov esi, dword[r8 + 12]
        test esi, esi
        je cmm_LBB84_70
        cmp r12d, 65535
        ja cmm_LBB84_70
        cmp esi, 65535
        ja cmm_LBB84_70
        mov rdi, r12
        imul rdi, rsi
        shl rdi, 2
        mov qword[rbp - 48], 0
        mov eax, 67108864
        xor edx, edx
        div ecx
        cmp rdi, rax
        ja cmm_LBB84_70
        movzx ecx, byte[r13 + 10]
        test cl, cl
        mov qword[rbp - 80], rsi
        jns cmm_LBB84_17
        movzx eax, byte[r13 + 11]
        and cl, 7
        push 2
        pop rdx
        shl edx, cl
        cmp edx, eax
        jbe cmm_LBB84_17
        mov r14, r8
        lea rax, [rax + 2*rax]
        lea ecx, [rax + 16]
        cmp r15d, ecx
        jb cmm_LBB84_21
        movzx ecx, byte[r13 + rax + 13]
        shl ecx, 16
        movzx edx, byte[r13 + rax + 14]
        shl edx, 8
        or edx, ecx
        movzx eax, byte[r13 + rax + 15]
        or eax, edx
        or eax, -16777216
        mov qword[rbp - 48], rax
        jmp cmm_LBB84_21
cmm_LBB84_6:
        mov qword[rbp - 48], 0
        jmp cmm_LBB84_71
cmm_LBB84_63:
        cmp dword[r8], 542589266
        movzx eax, word[r8 + 18]
        sete cl
        mov edx, eax
        and edx, 65533
        cmp dx, 1
        sete dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB84_3
        cmp word[r8 + 16], 8
        jne cmm_LBB84_3
        movzx eax, ax
        lea ecx, [8*rax]
        cmp dword[r8 + 12], ecx
        jne cmm_LBB84_3
        xor ecx, ecx
        cmp eax, 1
        sete cl
        shl ecx, 10
        or ecx, 44
        cmp dword[r8 + 28], ecx
        jne cmm_LBB84_3
        mov edi, dword[r8 + 4]
        mov esi, dword[r8 + 8]
        mov ecx, eax
        mov rdx, rdi
        imul rdx, rsi
        imul rdx, rcx
        mov ecx, dword[r8 + 32]
        cmp rdx, rcx
        jne cmm_LBB84_3
        mov r14, r8
        xor ecx, ecx
        cmp eax, 1
        sete cl
        lea edx, [rcx + 4*rcx]
        add edx, 2
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB84_3
        mov qword[rbp - 48], rax
        mov rdi, qword[rax + 40]
        mov esi, dword[r14 + 28]
        mov edx, dword[r14 + 32]
        add rsi, r14
        call _ZL6memmovmmj
        jmp cmm_LBB84_70
cmm_LBB84_17:
        mov r14, r8
cmm_LBB84_21:
        mov qword[rbp - 112], rdi
        call _ZL16cmm_try_allocatem
        xor r9d, r9d
        mov qword[rbp - 64], rax
        test rax, rax
        je cmm_LBB84_3
        mov r8, r14
        lea rax, [r14 + 16]
        mov qword[rbp - 96], rax
        mov rsi, qword[rbp - 80]
        mov ecx, esi
        imul ecx, r12d
        mov rdi, qword[rbp - 48]
        mov rax, qword[rbp - 64]
cmm_LBB84_23:
        cmp rcx, r9
        je cmm_LBB84_24
        test byte[r8 + 30], 1
        mov edx, 0
        cmove edx, edi
        mov dword[rax + 4*r9], edx
        inc r9
        jmp cmm_LBB84_23
cmm_LBB84_3:
        mov qword[rbp - 48], 0
cmm_LBB84_70:
        mov r8, qword[rbp - 160]
cmm_LBB84_71:
        test r8, r8
        je cmm_LBB84_73
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r8
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB84_73:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r14, qword[rbp - 48]
cmm_LBB84_74:
        mov rax, r14
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB84_24:
        mov qword[rbp - 104], rbx
        mov eax, dword[r8 + 4]
        mov rdx, rax
        shl rdx, 4
        add rdx, 16
        xor edi, edi
        xor r14d, r14d
        mov qword[rbp - 72], 0
        mov qword[rbp - 88], r8
cmm_LBB84_25:
        cmp edi, eax
        jae cmm_LBB84_60
        mov r15d, edi
        shl r15, 4
        mov rax, qword[rbp - 96]
        mov eax, dword[rax + r15]
        cmp rdx, rax
        jne cmm_LBB84_60
        cmp dword[r8 + rdx], 542589266
        jne cmm_LBB84_60
        lea r13, [r8 + rdx]
        cmp dword[r13 + 12], 8
        jne cmm_LBB84_60
        cmp word[r13 + 18], 1
        jne cmm_LBB84_60
        cmp dword[r13 + 20], 44
        jne cmm_LBB84_60
        cmp dword[r13 + 24], 1024
        jne cmm_LBB84_60
        cmp dword[r13 + 28], 1068
        jne cmm_LBB84_60
        mov ebx, dword[r8 + rdx + 4]
        test ebx, ebx
        je cmm_LBB84_60
        mov eax, dword[r8 + rdx + 8]
        mov dword[rbp - 52], eax
        test eax, eax
        je cmm_LBB84_60
        cmp r12d, ebx
        jb cmm_LBB84_60
        mov eax, esi
        sub eax, dword[rbp - 52]
        jb cmm_LBB84_60
        add r15, qword[rbp - 96]
        mov ecx, r12d
        sub ecx, ebx
        cmp dword[r15 + 4], ecx
        ja cmm_LBB84_60
        cmp dword[r15 + 8], eax
        ja cmm_LBB84_60
        mov r9d, dword[r13 + 32]
        mov eax, dword[rbp - 52]
        imul eax, ebx
        mov qword[rbp - 144], r9
        cmp r9d, eax
        jne cmm_LBB84_60
        mov qword[rbp - 136], rdi
        mov edi, r12d
        mov qword[rbp - 128], rdx
        push 3
        pop rdx
        call _ZL10img_createjjj
        mov rcx, qword[rbp - 88]
        test rax, rax
        je cmm_LBB84_60
        mov rdx, rax
        test r14, r14
        je cmm_LBB84_42
        mov qword[r14 + 16], rdx
        jmp cmm_LBB84_44
cmm_LBB84_42:
        mov qword[rbp - 72], rdx
cmm_LBB84_44:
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
cmm_LBB84_45:
        cmp edi, dword[rbp - 52]
        je cmm_LBB84_58
        xor r9d, r9d
cmm_LBB84_47:
        cmp ebx, r9d
        je cmm_LBB84_48
        mov r10d, dword[r15 + 8]
        add r10d, edi
        imul r10d, r12d
        add r10d, dword[r15 + 4]
        add r10, r9
        movzx r11d, byte[rdx + r9]
        test al, 1
        je cmm_LBB84_51
        cmp byte[r15 + 15], r11b
        je cmm_LBB84_52
cmm_LBB84_51:
        mov r11d, dword[r13 + 4*r11 + 44]
        mov r14d, -16777216
        or r11d, r14d
        mov r14d, r10d
        mov dword[rsi + 4*r14], r11d
cmm_LBB84_52:
        cmp ecx, 3
        je cmm_LBB84_57
        mov r10d, r10d
        cmp ecx, 2
        jne cmm_LBB84_55
        mov r11d, r8d
        jmp cmm_LBB84_56
cmm_LBB84_55:
        mov r11d, dword[rsi + 4*r10]
cmm_LBB84_56:
        mov r14, qword[rbp - 64]
        mov dword[r14 + 4*r10], r11d
cmm_LBB84_57:
        inc r9
        jmp cmm_LBB84_47
cmm_LBB84_48:
        inc edi
        add rdx, r9
        jmp cmm_LBB84_45
cmm_LBB84_58:
        mov rdi, qword[rbp - 136]
        inc edi
        mov r8, qword[rbp - 88]
        mov eax, dword[r8 + 4]
        cmp edi, eax
        je cmm_LBB84_61
        mov rdx, qword[rbp - 128]
        mov rcx, qword[rbp - 144]
        add rdx, rcx
        add rdx, 1071
        and rdx, -4
        mov r14, qword[rbp - 120]
        mov rsi, qword[rbp - 80]
        jmp cmm_LBB84_25
cmm_LBB84_60:
        mov rdi, qword[rbp - 72]
        call _ZL11img_destroym
        mov qword[rbp - 48], 0
cmm_LBB84_62:
        mov rsi, qword[rbp - 64]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
        mov rbx, qword[rbp - 104]
        jmp cmm_LBB84_70
cmm_LBB84_61:
        mov rax, qword[rbp - 72]
        mov qword[rbp - 48], rax
        jmp cmm_LBB84_62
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
        jb cmm_LBB85_1
        mov r14, rdi
        mov r15d, dword[rdi]
        cmp r15, 40
        jb cmm_LBB85_1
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
        jne cmm_LBB85_1
        cmp word[r14 + 12], 1
        jne cmm_LBB85_1
        cmp dword[r14 + 16], 0
        je cmm_LBB85_7
cmm_LBB85_1:
        xor r13d, r13d
cmm_LBB85_2:
        mov rax, r13
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB85_7:
        movzx ecx, word[r14 + 14]
        mov eax, ecx
        and eax, -17
        cmp eax, 8
        je cmm_LBB85_10
        xor r13d, r13d
        cmp ecx, 32
        ja cmm_LBB85_2
        mov eax, ecx
        mov r9, 4294967314
        bt r9, rax
        jae cmm_LBB85_2
cmm_LBB85_10:
        mov r10d, dword[r14 + 32]
        cmp cx, 8
        ja cmm_LBB85_12
        push 1
        pop rax
        shl eax, cl
        test r10d, r10d
        cmove r10d, eax
        cmp r10d, eax
        ja cmm_LBB85_1
cmm_LBB85_12:
        mov eax, esi
        sub eax, r15d
        shr eax, 2
        cmp r10d, eax
        ja cmm_LBB85_1
        lea eax, [r15 + 4*r10]
        test ebx, ebx
        je cmm_LBB85_15
        mov r9d, edi
        xor r9d, ebx
        lea edx, [r8 + r8]
        xor edx, r12d
        or edx, r9d
        mov edx, eax
        jne cmm_LBB85_1
cmm_LBB85_15:
        cmp edx, eax
        setb al
        sub esi, edx
        setb r9b
        or r9b, al
        jne cmm_LBB85_1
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
        ja cmm_LBB85_1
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
        jne cmm_LBB85_22
        push 3
        pop rax
cmm_LBB85_19:
        cmp rax, qword[rbp - 48]
        jae cmm_LBB85_22
        cmp byte[r13 + rax], 0
        lea rax, [rax + 4]
        je cmm_LBB85_19
        mov al, 1
        mov qword[rbp - 64], rax
        jmp cmm_LBB85_25
cmm_LBB85_22:
        test ebx, ebx
        je cmm_LBB85_23
        imul r8d, dword[rbp - 52]
        sub esi, dword[rbp - 48]
        mov qword[rbp - 64], 0
        cmp r8d, esi
        ja cmm_LBB85_1
        jmp cmm_LBB85_25
cmm_LBB85_23:
        mov qword[rbp - 64], 0
cmm_LBB85_25:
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
        je cmm_LBB85_1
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
cmm_LBB85_27:
        mov rdx, qword[rbp - 128]
        cmp esi, edx
        je cmm_LBB85_2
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
cmm_LBB85_29:
        cmp rax, r15
        je cmm_LBB85_38
        mov eax, r9d
        mov rdi, qword[rbp - 112]
        cmp cx, 8
        ja cmm_LBB85_33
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
        jae cmm_LBB85_39
        shl eax, 2
        mov rdi, r14
cmm_LBB85_33:
        mov edx, eax
        movzx ecx, word[rdi + rdx]
        movzx eax, byte[rdi + rdx + 2]
        shl eax, 16
        or eax, ecx
        cmp byte[rbp - 64], 0
        mov qword[rbp - 144], r8
        mov dword[rbp - 80], r9d
        je cmm_LBB85_35
        movzx ecx, byte[rdi + rdx + 3]
        shl ecx, 24
        or eax, ecx
        jmp cmm_LBB85_37
cmm_LBB85_35:
        test ebx, ebx
        je cmm_LBB85_37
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
cmm_LBB85_37:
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
        jmp cmm_LBB85_29
cmm_LBB85_38:
        mov rsi, qword[rbp - 104]
        inc esi
        jmp cmm_LBB85_27
cmm_LBB85_39:
        mov rdi, r13
        call _ZL11img_destroym
        jmp cmm_LBB85_1
_ZL6img_bePKh:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        bswap eax
        pop rbp
        ret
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
        jb cmm_LBB87_8
        mov r15d, esi
        mov r12, rdi
        call _ZL6img_bePKh
        cmp eax, -1991225785
        jne cmm_LBB87_8
        lea rdi, [r12 + 4]
        call _ZL6img_bePKh
        cmp eax, 218765834
        jne cmm_LBB87_8
        lea rdi, [r12 + 8]
        call _ZL6img_bePKh
        cmp eax, 13
        jne cmm_LBB87_8
        lea rdi, [r12 + 12]
        call _ZL6img_bePKh
        cmp eax, 1229472850
        jne cmm_LBB87_8
        cmp byte[r12 + 26], 0
        jne cmm_LBB87_8
        cmp byte[r12 + 27], 0
        jne cmm_LBB87_8
        cmp byte[r12 + 28], 1
        jbe cmm_LBB87_10
cmm_LBB87_8:
        xor r13d, r13d
cmm_LBB87_9:
        mov rax, r13
        add rsp, 248
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB87_10:
        lea rdi, [r12 + 16]
        call _ZL6img_bePKh
        mov ebx, eax
        lea rdi, [r12 + 20]
        call _ZL6img_bePKh
        mov edx, -65536
        lea ecx, [rbx + rdx]
        xor r13d, r13d
        cmp ecx, -65535
        jb cmm_LBB87_9
        add edx, eax
        cmp edx, -65535
        jb cmm_LBB87_9
        mov ecx, eax
        imul ecx, ebx
        cmp ecx, 16777215
        ja cmm_LBB87_9
        movzx ecx, byte[r12 + 24]
        movzx r10d, byte[r12 + 25]
        push 1
        pop r9
        mov r8b, 1
        test r10d, r10d
        je cmm_LBB87_19
        cmp r10d, 6
        je cmm_LBB87_20
        cmp r10d, 3
        je cmm_LBB87_19
        cmp r10d, 4
        je cmm_LBB87_23
        cmp r10d, 2
        jne cmm_LBB87_8
        push 3
        jmp cmm_LBB87_21
cmm_LBB87_19:
        mov sil, 1
        jmp cmm_LBB87_24
cmm_LBB87_20:
        push 4
cmm_LBB87_21:
        pop r9
        xor esi, esi
        xor r8d, r8d
        jmp cmm_LBB87_24
cmm_LBB87_23:
        push 2
        pop r9
        xor esi, esi
cmm_LBB87_24:
        cmp ecx, 8
        je cmm_LBB87_29
        cmp ecx, 16
        mov rdi, rcx
        sete cl
        cmp r10b, 3
        setne dl
        test cl, dl
        mov rcx, rdi
        jne cmm_LBB87_29
        test sil, sil
        je cmm_LBB87_8
        xor r13d, r13d
        cmp ecx, 4
        ja cmm_LBB87_9
        mov rdx, rcx
        push 22
        pop rcx
        bt ecx, edx
        mov rcx, rdx
        jae cmm_LBB87_9
cmm_LBB87_29:
        mov r14d, r10d
        mov dword[rbp - 60], r9d
        mov dword[rbp - 208], r8d
        mov qword[rbp - 160], rcx
        mov qword[rbp - 120], rax
        mov edi, r15d
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 200], rax
        test rax, rax
        je cmm_LBB87_8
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
cmm_LBB87_31:
        mov qword[rbp - 80], rsi
        mov ebx, r15d
        sub ebx, r10d
        cmp ebx, 12
        jb cmm_LBB87_129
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
        ja cmm_LBB87_129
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
        jne cmm_LBB87_129
        mov edi, r13d
        mov eax, dword[rbp - 72]
        cmp eax, 1229209940
        mov r9d, dword[rbp - 100]
        mov rsi, qword[rbp - 80]
        mov r10, qword[rbp - 144]
        je cmm_LBB87_55
        cmp eax, 1229472850
        mov r8, qword[rbp - 88]
        je cmm_LBB87_41
        cmp eax, 1347179589
        je cmm_LBB87_48
        cmp eax, 1951551059
        je cmm_LBB87_42
        cmp eax, 1229278788
        je cmm_LBB87_64
        mov rax, qword[rbp - 168]
        test byte[rax], 32
        je cmm_LBB87_129
        test r13d, r13d
        setne al
        or al, byte[rbp - 56]
        mov dword[rbp - 56], eax
        jmp cmm_LBB87_63
cmm_LBB87_41:
        cmp r10d, 8
        je cmm_LBB87_63
        jmp cmm_LBB87_129
cmm_LBB87_42:
        test rsi, rsi
        jne cmm_LBB87_129
        test r13d, r13d
        jne cmm_LBB87_129
        mov r13d, 0
        test r8d, r8d
        je cmm_LBB87_130
        xor r13d, r13d
        cmp r9d, 3
        jne cmm_LBB87_57
        cmp r8d, ebx
        ja cmm_LBB87_130
        mov dword[rbp - 64], r8d
        jmp cmm_LBB87_62
cmm_LBB87_48:
        cmp qword[rbp - 136], 0
        jne cmm_LBB87_129
        test r13d, r13d
        jne cmm_LBB87_129
        mov r13d, 0
        test r8d, r8d
        je cmm_LBB87_130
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
        jne cmm_LBB87_129
        xor r13d, r13d
        mov eax, r8d
        xor edx, edx
        mov cx, 3
        div cx
        movzx ebx, ax
        cmp r9d, 3
        jne cmm_LBB87_54
        cmp dword[rbp - 192], ebx
        jb cmm_LBB87_130
cmm_LBB87_54:
        mov rax, qword[rbp - 48]
        mov qword[rbp - 136], rax
        jmp cmm_LBB87_63
cmm_LBB87_55:
        cmp r9b, 3
        sete al
        cmp qword[rbp - 136], 0
        sete cl
        and cl, al
        mov eax, dword[rbp - 56]
        or al, cl
        test al, 1
        mov rdx, qword[rbp - 88]
        jne cmm_LBB87_129
        add rdi, qword[rbp - 200]
        mov rsi, qword[rbp - 48]
        call _ZL6memmovmmj
        mov r8, qword[rbp - 88]
        add r13d, r8d
        mov dword[rbp - 56], 0
        mov rsi, qword[rbp - 80]
        mov r10, qword[rbp - 144]
        jmp cmm_LBB87_63
cmm_LBB87_57:
        test r9d, r9d
        je cmm_LBB87_60
        cmp r9d, 2
        jne cmm_LBB87_130
        push 6
        pop rax
        mov dword[rbp - 64], eax
        mov rsi, qword[rbp - 48]
        cmp r8d, 6
        jne cmm_LBB87_130
        jmp cmm_LBB87_63
cmm_LBB87_60:
        cmp r8d, 2
        jne cmm_LBB87_130
        push 2
        pop rax
        mov dword[rbp - 64], eax
cmm_LBB87_62:
        mov rsi, qword[rbp - 48]
cmm_LBB87_63:
        mov dword[rbp - 104], ebx
        add r10d, r8d
        add r10d, 12
        jmp cmm_LBB87_31
cmm_LBB87_64:
        mov qword[rbp - 48], rdi
        add r15d, -12
        xor r10d, r15d
        or r10d, r8d
        sete al
        test r13d, r13d
        setne cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB87_129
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
cmm_LBB87_66:
        cmp r12, rcx
        ja cmm_LBB87_71
        movzx eax, byte[rdx + 4*r12]
        cmp dword[rbp - 128], eax
        jbe cmm_LBB87_70
        movzx r13d, byte[rdx + 4*r12 + 1]
        cmp esi, r13d
        jbe cmm_LBB87_70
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
cmm_LBB87_70:
        inc r12
        jmp cmm_LBB87_66
cmm_LBB87_71:
        mov rdi, rbx
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 176], rax
        test rax, rax
        je cmm_LBB87_129
        mov rdi, qword[rbp - 200]
        mov rsi, qword[rbp - 48]
        mov rdx, qword[rbp - 176]
        mov rcx, rbx
        call cmm_inflate
        test eax, eax
        jne cmm_LBB87_132
        push 3
        pop rdx
        mov rdi, qword[rbp - 128]
        mov rsi, qword[rbp - 120]
        call _ZL10img_createjjj
        test rax, rax
        je cmm_LBB87_132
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
cmm_LBB87_75:
        mov rax, qword[rbp - 240]
        cmp qword[rbp - 112], rax
        ja cmm_LBB87_133
        mov rax, qword[rbp - 112]
        lea rcx, [_ZZL12img_read_pngPKhjE6passes]
        movzx eax, byte[rcx + 4*rax]
        mov dword[rbp - 148], eax
        cmp dword[rbp - 128], eax
        jbe cmm_LBB87_128
        mov rax, qword[rbp - 112]
        lea rcx, [_ZZL12img_read_pngPKhjE6passes]
        movzx eax, byte[rcx + 4*rax + 1]
        mov dword[rbp - 92], eax
        cmp dword[rbp - 120], eax
        jbe cmm_LBB87_128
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
cmm_LBB87_79:
        mov eax, dword[rbp - 48]
        cmp eax, dword[rbp - 120]
        jae cmm_LBB87_128
        mov rax, qword[rbp - 72]
        mov al, byte[rax]
        cmp al, 4
        ja cmm_LBB87_131
        test al, al
        je cmm_LBB87_99
        xor ecx, ecx
cmm_LBB87_83:
        cmp qword[rbp - 192], rcx
        je cmm_LBB87_99
        cmp rcx, qword[rbp - 272]
        jae cmm_LBB87_87
        xor edx, edx
        mov edi, 0
        mov esi, 0
        mov r8d, dword[rbp - 48]
        cmp r8d, dword[rbp - 92]
        jbe cmm_LBB87_90
        mov rdx, qword[rbp - 184]
        mov dil, byte[rdx + rcx]
        xor edx, edx
        jmp cmm_LBB87_89
cmm_LBB87_87:
        xor edi, edi
        mov rdx, qword[rbp - 232]
        mov dl, byte[rdx + rcx]
        mov esi, dword[rbp - 48]
        cmp esi, dword[rbp - 92]
        jbe cmm_LBB87_89
        mov rsi, qword[rbp - 184]
        mov dil, byte[rsi + rcx]
        mov rsi, qword[rbp - 224]
        movzx esi, byte[rsi + rcx]
        jmp cmm_LBB87_90
cmm_LBB87_89:
        xor esi, esi
cmm_LBB87_90:
        movzx edx, dl
        cmp al, 1
        je cmm_LBB87_98
        movzx edi, dil
        movzx r8d, al
        cmp r8d, 3
        je cmm_LBB87_94
        cmp r8d, 2
        jne cmm_LBB87_95
        mov edx, edi
        jmp cmm_LBB87_98
cmm_LBB87_94:
        add edx, edi
        shr edx, 1
        jmp cmm_LBB87_98
cmm_LBB87_95:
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
        ja cmm_LBB87_97
        mov esi, edi
cmm_LBB87_97:
        cmp r8d, r10d
        cmova edx, esi
        cmp r8d, r9d
        cmova edx, esi
cmm_LBB87_98:
        mov rsi, qword[rbp - 72]
        add byte[rsi + rcx + 1], dl
        inc rcx
        jmp cmm_LBB87_83
cmm_LBB87_99:
        mov rax, qword[rbp - 72]
        lea rcx, [rax + 1]
        mov qword[rbp - 168], rcx
        mov rcx, qword[rbp - 216]
        add rax, rcx
        mov qword[rbp - 256], rax
        mov dword[rbp - 88], 0
        mov r14d, dword[rbp - 148]
        xor r15d, r15d
cmm_LBB87_100:
        cmp r14d, dword[rbp - 128]
        jae cmm_LBB87_127
        cmp byte[rbp - 56], 0
        je cmm_LBB87_106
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
        jne cmm_LBB87_121
        cmp edi, dword[rbp - 104]
        jae cmm_LBB87_131
        mov eax, edi
        lea rdx, [rax + 2*rax]
        mov rsi, qword[rbp - 136]
        movzx eax, byte[rsi + rdx]
        movzx ecx, byte[rsi + rdx + 1]
        movzx edx, byte[rsi + rdx + 2]
        mov esi, 255
        cmp edi, dword[rbp - 64]
        jae cmm_LBB87_125
        mov rsi, qword[rbp - 80]
        movzx esi, byte[rsi + rdi]
        jmp cmm_LBB87_125
cmm_LBB87_106:
        mov dword[rbp - 60], r15d
        mov eax, r15d
        imul eax, dword[rbp - 144]
        mov rcx, qword[rbp - 168]
        lea rdi, [rcx + rax]
        movzx eax, byte[rcx + rax]
        mov ecx, eax
        mov edx, eax
        cmp byte[rbp - 208], 0
        jne cmm_LBB87_108
        movzx ecx, byte[rdi + rbx]
        movzx edx, byte[rdi + 2*rbx]
cmm_LBB87_108:
        mov esi, 255
        cmp byte[rbp - 49], 4
        jne cmm_LBB87_110
        mov rsi, qword[rbp - 264]
        movzx esi, byte[rdi + rsi]
cmm_LBB87_110:
        cmp qword[rbp - 80], 0
        je cmm_LBB87_120
        mov edi, dword[rbp - 88]
        add rdi, qword[rbp - 72]
        xor r8d, r8d
        xor esi, esi
        mov r15, qword[rbp - 80]
cmm_LBB87_112:
        inc r8
        mov r9, rbx
        imul r9, r8
cmm_LBB87_113:
        lea r10, [r12 + r8]
        cmp r10, 1
        je cmm_LBB87_120
        xor r10d, r10d
        cmp ebx, 2
        jne cmm_LBB87_116
        movzx r10d, byte[rdi + 2*r8 - 1]
cmm_LBB87_116:
        movzx r11d, byte[r15 + 2*r8 - 2]
        cmp r10d, r11d
        jne cmm_LBB87_119
        mov r10b, byte[r15 + 2*r8 - 1]
        inc r8
        cmp r10b, byte[rdi + r9]
        lea r9, [r9 + rbx]
        je cmm_LBB87_113
        dec r8
cmm_LBB87_119:
        mov esi, 255
        jmp cmm_LBB87_112
cmm_LBB87_120:
        mov r15d, dword[rbp - 60]
        jmp cmm_LBB87_126
cmm_LBB87_121:
        imul eax, edi, 255
        xor edx, edx
        div dword[rbp - 152]
        mov esi, 255
        cmp qword[rbp - 80], 0
        je cmm_LBB87_124
        mov rcx, qword[rbp - 80]
        cmp byte[rcx], 0
        jne cmm_LBB87_124
        mov rcx, qword[rbp - 80]
        movzx ecx, byte[rcx + 1]
        cmp edi, ecx
        mov ecx, 0
        cmove esi, ecx
cmm_LBB87_124:
        mov ecx, eax
        mov edx, eax
cmm_LBB87_125:
        mov r15d, r8d
cmm_LBB87_126:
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
        jmp cmm_LBB87_100
cmm_LBB87_127:
        mov eax, dword[rbp - 48]
        add eax, dword[rbp - 204]
        mov dword[rbp - 48], eax
        mov rax, qword[rbp - 216]
        add qword[rbp - 184], rax
        add qword[rbp - 224], rax
        add qword[rbp - 232], rax
        mov rax, qword[rbp - 256]
        mov qword[rbp - 72], rax
        jmp cmm_LBB87_79
cmm_LBB87_128:
        inc qword[rbp - 112]
        jmp cmm_LBB87_75
cmm_LBB87_129:
        xor r13d, r13d
cmm_LBB87_130:
        mov rsi, qword[rbp - 200]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
        jmp cmm_LBB87_9
cmm_LBB87_131:
        mov rdi, r13
        call _ZL11img_destroym
cmm_LBB87_132:
        xor r13d, r13d
cmm_LBB87_133:
        mov rsi, qword[rbp - 176]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
        jmp cmm_LBB87_130
_ZL10img_numberRPKhS0_:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
cmm_LBB88_1:
        cmp rcx, rsi
        je cmm_LBB88_2
        movzx eax, byte[rcx]
        lea edx, [rax - 9]
        cmp edx, 5
        jb cmm_LBB88_13
        cmp eax, 32
        je cmm_LBB88_13
        cmp eax, 35
        jne cmm_LBB88_2
cmm_LBB88_9:
        cmp rcx, rsi
        je cmm_LBB88_1
        movzx eax, byte[rcx]
        cmp eax, 10
        je cmm_LBB88_1
        cmp eax, 13
        je cmm_LBB88_1
        inc rcx
        mov qword[rdi], rcx
        jmp cmm_LBB88_9
cmm_LBB88_13:
        inc rcx
        mov qword[rdi], rcx
        jmp cmm_LBB88_1
cmm_LBB88_2:
        xor eax, eax
        xor edx, edx
cmm_LBB88_3:
        cmp rcx, rsi
        je cmm_LBB88_17
        movzx r8d, byte[rcx]
        lea r9d, [r8 - 48]
        cmp r9b, 9
        ja cmm_LBB88_14
        imul edx, edx, 10
        lea r8, [rcx + 1]
        mov qword[rdi], r8
        movzx ecx, byte[rcx]
        add edx, ecx
        add edx, -48
        mov rcx, r8
        cmp edx, 65535
        jbe cmm_LBB88_3
        jmp cmm_LBB88_17
cmm_LBB88_14:
        cmp r8d, 32
        ja cmm_LBB88_17
        mov esi, r8d
        mov r8, 4294983168
        bt r8, rsi
        jae cmm_LBB88_17
        inc rcx
        mov qword[rdi], rcx
        mov eax, edx
cmm_LBB88_17:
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
cmm_LBB90_1:
        dec edi
        je cmm_LBB90_2
        mov r8d, dword[rcx]
        cmp r8d, dword[rdx]
        jae cmm_LBB90_2
        mov r9, qword[rsi]
        lea r10d, [r8 + 1]
        mov dword[rcx], r10d
        movzx r8d, byte[r9 + r8]
        shl eax, 7
        mov r9d, r8d
        and r9d, 127
        or eax, r9d
        test r8b, r8b
        js cmm_LBB90_1
        jmp cmm_LBB90_5
cmm_LBB90_2:
        xor eax, eax
cmm_LBB90_5:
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
        db 67,111,108,111,114,32,100,101,112,116,104,0
cmm_L_str_7:
        db 50,52,0
cmm_L_str_8:
        db 51,50,0
cmm_L_str_9:
        db 109,111,110,111,0
cmm_L_str_10:
        db 56,103,114,97,121,0
cmm_L_str_11:
        db 70,108,105,112,0
cmm_L_str_12:
        db 82,111,116,97,116,101,0
cmm_L_str_13:
        db 78,101,119,32,115,105,122,101,0
cmm_L_str_14:
        db 120,0
cmm_L_str_15:
        db 65,112,112,108,121,0
cmm_L_str_16:
        db 87,101,108,99,111,109,101,32,116,111,32,73,109,97,103,101,69,100,105,116,111,114,32,80,114,111,33,32,84,114,121,32,116,111,32,111,112,101,110,32,97,32,102,105,108,101,46,0
cmm_L_str_17:
        db 64,0
cmm_L_str_18:
        db 73,109,97,103,101,69,100,105,116,111,114,32,80,114,111,0
cmm_L_str_19:
        db 79,112,101,110,32,105,109,97,103,101,32,32,0
cmm_L_str_20:
        db 69,120,112,111,114,116,32,105,109,97,103,101,0
cmm_L_str_21:
        db 67,111,108,111,114,32,100,101,112,116,104,32,0
cmm_L_str_22:
        db 70,108,105,112,47,82,111,116,97,116,101,32,0
cmm_L_str_23:
        db 83,99,97,108,101,32,32,32,32,32,32,32,0
cmm_L_str_24:
        db 32,47,32,0
cmm_L_str_25:
        db 60,0
cmm_L_str_26:
        db 80,97,117,115,101,0
cmm_L_str_27:
        db 80,108,97,121,32,0
cmm_L_str_28:
        db 62,0
cmm_L_str_29:
        db 85,110,97,98,108,101,32,116,111,32,108,111,97,100,32,105,109,97,103,101,0
cmm_L_str_30:
        db 95,73,69,80,46,112,110,103,0
cmm_L_str_31:
        db 95,73,69,80,46,98,109,112,0
cmm_L_str_32:
        db 95,73,69,80,46,112,110,109,0
cmm_L_str_33:
        db 85,110,97,98,108,101,32,116,111,32,101,110,99,111,100,101,32,105,109,97,103,101,0
cmm_L_str_34:
        db 85,110,97,98,108,101,32,116,111,32,115,97,118,101,32,105,109,97,103,101,0
cmm_L_str_35:
        db 1 dup 0
cmm_L_str_36:
        db 73,110,118,97,108,105,100,32,100,105,109,101,110,115,105,111,110,115,0
cmm_L_str_37:
        db 85,110,97,98,108,101,32,116,111,32,115,99,97,108,101,32,105,109,97,103,101,0
cmm_L_str_38:
        db 85,110,97,98,108,101,32,116,111,32,114,111,116,97,116,101,32,105,109,97,103,101,0
cmm_L_str_39:
        db 85,110,97,98,108,101,32,116,111,32,99,111,110,118,101,114,116,32,105,109,97,103,101,0
cmm_L_str_40:
        db 47,115,121,115,47,105,99,111,110,115,49,56,46,112,110,103,0
        align 8
_ZZL10cmm_canvasvE6canvas:
        dq _ZL7DrawBariiiij
        dq _ZL9WriteTextiiijPKc
cmm_L_str_41:
        db 47,76,73,66,47,66,79,88,76,73,66,46,75,54,52,0
cmm_L_str_42:
        db 101,100,105,116,95,98,111,120,0
cmm_L_str_43:
        db 101,100,105,116,95,98,111,120,95,115,101,116,95,116,101,120,116,0
cmm_L_str_44:
        db 101,100,105,116,95,98,111,120,95,114,101,112,108,97,99,101,0
cmm_L_str_45:
        db 101,100,105,116,95,98,111,120,95,107,101,121,0
cmm_L_str_46:
        db 101,100,105,116,95,98,111,120,95,109,111,117,115,101,0
cmm_L_str_47:
        db 112,114,111,103,114,101,115,115,98,97,114,95,100,114,97,119,0
cmm_L_str_48:
        db 112,114,111,103,114,101,115,115,98,97,114,95,112,114,111,103,114,101,115,115,0
cmm_L_str_49:
        db 47,76,73,66,47,80,82,79,67,95,76,73,66,46,75,54,52,0
cmm_L_str_50:
        db 79,112,101,110,68,105,97,108,111,103,95,105,110,105,116,0
cmm_L_str_51:
        db 79,112,101,110,68,105,97,108,111,103,95,115,116,97,114,116,0
cmm_L_str_52:
        db 47,76,73,66,47,67,78,86,95,71,73,70,46,75,54,52,0
cmm_L_str_53:
        db 47,76,73,66,47,67,78,86,95,74,80,69,71,46,75,54,52,0
cmm_L_str_54:
        db 118,101,114,115,105,111,110,0
cmm_L_str_55:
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
align 16
cmm_initial:
        align 16
        default_dir = cmm_rw + ($ - cmm_initial)
        db 47,115,121,115,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        align 4
        filter2 = cmm_rw + ($ - cmm_initial)
        dd 59
        db 66,77,80,0,80,78,71,0,80,78,77,0,80,80,77,0,80,71,77,0,71,73,70,0,74,80,71,0,74,80,69,71,0,74,80,69,0,73,67,79,0,67,85,82,0,84,71,65,0,87,66,77,80,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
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
        align 4
drag_axis:
        dd 0
        align 4
drag_offset:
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
        align 1
_ZL12key_scancode:
        rb 1
        align 8
_ZL7cmm_key:
        rb 8
        align 8
_ZL5mouse.0:
        rb 4
        align 4
_ZL5mouse.1:
        rb 4
        align 8
_ZL5mouse.2:
        rb 4
        align 4
_ZL5mouse.3:
        rb 4
        align 4
_ZL5mouse.7:
        rb 4
        align 8
_ZL5mouse.8:
        rb 4
        align 8
_ZL5mouse.10:
        rb 1
        align 8
_ZL5mouse.12:
        rb 1
        align 4
_ZL5mouse.13:
        rb 4
        align 8
_ZL5mouse.14:
        rb 4
        align 4
_ZL5mouse.15:
        rb 4
        align 8
_ZL5mouse.16:
        rb 4
        align 4
_ZL5mouse.17:
        rb 4
        align 8
_ZL5mouse.18:
        rb 8
        align 8
_ZL5mouse.19:
        rb 4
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
        align 8
_ZL7cmm_box:
        rb 64
        align 1
_ZZL4itoaiE3buf:
        rb 12
        align 4
_ZL8cmm_left:
        rb 4
        align 4
_ZL7cmm_top:
        rb 4
        align 8
_ZL8cmm_proc:
        rb 9384
        align 4
_ZL17cmm_pending_mouse:
        rb 1
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
