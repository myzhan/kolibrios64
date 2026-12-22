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
        push rbx
        push rax
        mov rbx, rdi
        mov rdi, qword[rdi + 72]
        call _ZL11img_convertmmjmj
        test rax, rax
        je cmm_LBB1_4
        mov rcx, qword[rbx + 72]
        test rcx, rcx
        je cmm_LBB1_3
        mov edx, dword[rcx - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdi, qword[rsi + 8*rdx]
        mov qword[rcx], rdi
        mov qword[rsi + 8*rdx], rcx
cmm_LBB1_3:
        mov qword[rbx + 72], rax
        push 80
        pop rcx
        mov rdi, rbx
        mov rsi, rax
        rep movsb
cmm_LBB1_4:
        test rax, rax
        setne al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL11img_convertmmjmj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        test rdi, rdi
        je cmm_LBB2_1
        mov edx, esi
        xor ebx, ebx
        cmp esi, 7
        ja cmm_LBB2_2
        mov eax, 204
        bt eax, edx
        jae cmm_LBB2_2
        mov r14, rdi
        mov edi, dword[rdi + 4]
        mov esi, dword[r14 + 8]
        call _ZL10img_createjjj
        xor r15d, r15d
        test rax, rax
        je cmm_LBB2_1
        mov rbx, rax
cmm_LBB2_7:
        cmp r15d, dword[r14 + 8]
        jae cmm_LBB2_2
        xor r12d, r12d
cmm_LBB2_9:
        cmp r12d, dword[r14 + 4]
        jae cmm_LBB2_10
        mov rdi, r14
        mov esi, r12d
        mov edx, r15d
        call _ZL9img_pixelPK12libimg_imagejj
        mov rdi, rbx
        mov esi, r12d
        mov edx, r15d
        mov ecx, eax
        call _ZL9img_storeP12libimg_imagejjj
        inc r12d
        jmp cmm_LBB2_9
cmm_LBB2_10:
        inc r15d
        jmp cmm_LBB2_7
cmm_LBB2_1:
        xor ebx, ebx
cmm_LBB2_2:
        mov rax, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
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
        jb cmm_LBB20_13
        mov r15d, dword[win_h]
        add eax, r15d
        cmp eax, -65535
        jb cmm_LBB20_13
        mov rax, r15
        imul rax, r14
        cmp rax, 480000
        ja cmm_LBB20_13
        mov ecx, dword[cmm_frame_pixels]
        cmp rax, rcx
        ja cmm_LBB20_13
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
        js cmm_LBB20_13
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
        call _Z17draw_active_panelv
        call _Z11draw_canvasv
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp _Z15draw_status_barv
cmm_LBB20_13:
        call _ZL11ExitProcessv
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
        je cmm_LBB22_1
        mov r12d, ecx
        mov rdi, r8
        call _ZL10cmm_lengthPKc
        test r12d, r12d
        lea ecx, [8*rax + 15]
        lea r12d, [8*rax + 41]
        cmovs r12d, ecx
        jmp cmm_LBB22_3
cmm_LBB22_1:
        push 32
        pop r12
cmm_LBB22_3:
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
        js cmm_LBB22_4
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
        jmp cmm_LBB22_6
cmm_LBB22_4:
        push 7
        pop rax
        mov ecx, dword[rbp - 44]
cmm_LBB22_6:
        mov r8, qword[rbp - 64]
        test r8, r8
        je cmm_LBB22_7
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
cmm_LBB22_7:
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
        jae cmm_LBB23_3
        cmp esi, dword[frame_h]
        jae cmm_LBB23_3
        imul eax, esi
        lea rcx, [frame]
        lea rax, [rcx + 4*rax]
        movsxd rcx, edi
        mov dword[rax + 4*rcx], 2368548
        mov byte[_ZL9cmm_dirty], 1
cmm_LBB23_3:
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
        je cmm_LBB26_10
        cmp eax, 12
        je cmm_LBB26_8
        cmp eax, 13
        je cmm_LBB26_9
        cmp eax, 11
        jne cmm_LBB26_11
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
        je cmm_LBB26_12
        lea r8, [cmm_L_str_5]
        push 23
        pop rdi
        push 7
        pop rdx
        push 53
        pop rcx
        mov esi, 405
        jmp cmm_LBB26_6
cmm_LBB26_8:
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
        jmp cmm_LBB26_7
cmm_LBB26_9:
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
        jmp cmm_LBB26_6
cmm_LBB26_10:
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
cmm_LBB26_6:
        xor r9d, r9d
cmm_LBB26_7:
        pop rbx
        pop r14
        pop rbp
        jmp _Z13draw_tool_btniiiiPKcb
cmm_LBB26_11:
        cmp qword[main_image+72], 0
        je cmm_LBB26_13
cmm_LBB26_12:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB26_13:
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
        je cmm_LBB28_1
        mov esi, dword[win_h]
        add esi, -18
        mov edi, 166
        mov edx, 144
        mov ecx, 1614540
        jmp _ZL9WriteTextiiijPKc
cmm_LBB28_1:
        cmp qword[main_image+72], 0
        je cmm_LBB28_2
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
cmm_LBB28_2:
        ret
_ZL16cmm_string_write9CmmOutputmbm:
        test rdx, rdx
        setne al
        test rsi, rsi
        setne r8b
        and r8b, al
        cmp r8b, 1
        jne cmm_LBB29_11
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        test cl, cl
        je cmm_LBB29_2
cmm_LBB29_6:
        cmp rsi, rbx
        je cmm_LBB29_10
        cmp byte[rdi + rbx], 0
        je cmm_LBB29_2
        inc rbx
        jmp cmm_LBB29_6
cmm_LBB29_2:
        sub rsi, rbx
        xor r14d, r14d
cmm_LBB29_3:
        cmp rsi, r14
        je cmm_LBB29_10
        cmp byte[rdx + r14], 0
        je cmm_LBB29_9
        inc r14
        jmp cmm_LBB29_3
cmm_LBB29_9:
        add rbx, rdi
        mov rdi, rbx
        mov rsi, rdx
        mov edx, r14d
        call _ZL6memmovmmj
        mov byte[r14 + rbx], 0
cmm_LBB29_10:
        pop rbx
        pop r14
        pop rbp
cmm_LBB29_11:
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
cmm_LBB30_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB30_1
        test edi, edi
        js cmm_LBB30_4
        inc rcx
        jmp cmm_LBB30_5
cmm_LBB30_4:
        mov byte[rcx], 45
cmm_LBB30_5:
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
        jle cmm_LBB32_2
        add ecx, -180
        mov dword[canvas_w], ecx
        mov edx, ecx
cmm_LBB32_2:
        mov esi, dword[main_image+4]
        mov ecx, edi
        cmp esi, edx
        jle cmm_LBB32_4
        add r8d, -79
        mov dword[canvas_h], r8d
        mov ecx, r8d
cmm_LBB32_4:
        cmp eax, edi
        setle dil
        sub eax, ecx
        setg r8b
        and r8b, dil
        cmp r8b, 1
        jne cmm_LBB32_6
        add edx, -16
        mov dword[canvas_w], edx
cmm_LBB32_6:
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
        je cmm_LBB32_10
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
        jle cmm_LBB32_9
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
cmm_LBB32_9:
        mov esi, dword[main_image+8]
        mov ecx, dword[canvas_h]
        cmp esi, ecx
        jle cmm_LBB32_10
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
cmm_LBB32_10:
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
        je cmm_LBB35_1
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
cmm_LBB35_3:
        movzx ecx, byte[r15 + rbx]
        cmp ecx, 47
        je cmm_LBB35_9
        test ecx, ecx
        je cmm_LBB35_5
        jmp cmm_LBB35_10
cmm_LBB35_9:
        mov eax, r15d
cmm_LBB35_10:
        inc r15
        jmp cmm_LBB35_3
cmm_LBB35_5:
        cmp eax, 3071
        jae cmm_LBB35_7
        mov r14d, eax
        lea rdx, [r14 + 1]
        lea rbx, [opendir_path]
        lea rsi, [current_path]
        mov rdi, rbx
        call _ZL6memmovmmj
        mov byte[r14 + rbx + 1], 0
cmm_LBB35_7:
        and dword[drag_axis], 0
        and dword[scroll_y], 0
        and dword[scroll_x], 0
        and dword[active_tool], 0
        xor eax, eax
        jmp cmm_LBB35_8
cmm_LBB35_1:
        lea rax, [cmm_L_str_24]
cmm_LBB35_8:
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
        sub rsp, 248
        mov r15, rsi
        mov rbx, rdi
        push 34
        pop rdi
        lea rdx, [rbp - 280]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB36_70
        test byte[rbp - 280], 24
        setne al
        mov rdi, qword[rbp - 248]
        mov ecx, 4294967294
        cmp rdi, rcx
        seta cl
        or cl, al
        jne cmm_LBB36_70
        inc rdi
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB36_70
        mov r14, rax
        mov rcx, qword[rbp - 248]
        test rcx, rcx
        je cmm_LBB36_6
        push 31
        pop rdi
        mov rsi, r15
        mov rdx, r14
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB36_7
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
        jmp cmm_LBB36_70
cmm_LBB36_6:
        xor eax, eax
        jmp cmm_LBB36_8
cmm_LBB36_7:
        mov rax, qword[rbp - 248]
cmm_LBB36_8:
        mov byte[r14 + rax], 0
        mov r13, qword[rbp - 248]
        cmp r13d, 2
        jb cmm_LBB36_65
        mov r15d, r13d
        movzx eax, byte[r14]
        cmp eax, 80
        je cmm_LBB36_32
        cmp eax, 66
        jne cmm_LBB36_48
        cmp byte[r14 + 1], 77
        jne cmm_LBB36_48
        cmp r13d, 54
        jb cmm_LBB36_65
        mov r15d, dword[r14 + 10]
        xor esi, esi
        cmp r13d, r15d
        jb cmm_LBB36_66
        cmp r15d, 54
        jb cmm_LBB36_66
        mov eax, dword[r14 + 14]
        cmp eax, 40
        jb cmm_LBB36_66
        lea ecx, [r15 - 14]
        xor esi, esi
        cmp eax, ecx
        ja cmm_LBB36_66
        mov edi, dword[r14 + 18]
        mov eax, -65536
        lea ecx, [rdi + rax]
        cmp ecx, -65535
        jb cmm_LBB36_66
        mov ecx, dword[r14 + 22]
        test ecx, ecx
        je cmm_LBB36_66
        add eax, ecx
        cmp eax, -131071
        jb cmm_LBB36_66
        cmp word[r14 + 26], 1
        jne cmm_LBB36_65
        movzx eax, word[r14 + 28]
        cmp eax, 32
        je cmm_LBB36_23
        cmp eax, 24
        jne cmm_LBB36_65
cmm_LBB36_23:
        cmp dword[r14 + 30], 0
        jne cmm_LBB36_65
        mov esi, ecx
        neg esi
        mov dword[rbp - 112], ecx
        cmovs esi, ecx
        shr eax, 3
        mov ecx, edi
        mov dword[rbp - 64], eax
        imul ecx, eax
        add ecx, 3
        and ecx, 1048572
        mov rax, rsi
        mov qword[rbp - 104], rcx
        imul rax, rcx
        sub r13d, r15d
        cmp rax, r13
        ja cmm_LBB36_65
        push 2
        pop rdx
        mov qword[rbp - 88], rdi
        mov qword[rbp - 72], rsi
        call _ZL10img_createjjj
        mov qword[rbp - 48], rax
        test rax, rax
        je cmm_LBB36_65
        mov rax, r14
        add rax, r15
        mov qword[rbp - 152], rax
        mov rax, qword[rbp - 88]
        xor esi, esi
cmm_LBB36_27:
        mov rdx, qword[rbp - 72]
        cmp esi, edx
        mov ecx, dword[rbp - 112]
        je cmm_LBB36_167
        mov r15d, esi
        not r15d
        add r15d, edx
        test ecx, ecx
        mov qword[rbp - 56], rsi
        cmovs r15d, esi
        imul r15d, dword[rbp - 104]
        add r15, qword[rbp - 152]
        xor r13d, r13d
        xor r12d, r12d
cmm_LBB36_29:
        cmp rax, r12
        je cmm_LBB36_31
        mov eax, r13d
        movzx edx, word[r15 + rax]
        movzx ecx, byte[r15 + rax + 2]
        shl ecx, 16
        or ecx, edx
        mov rdi, qword[rbp - 48]
        mov esi, r12d
        mov rdx, qword[rbp - 56]
        call _ZL9img_storeP12libimg_imagejjj
        mov rax, qword[rbp - 88]
        inc r12
        add r13d, dword[rbp - 64]
        jmp cmm_LBB36_29
cmm_LBB36_31:
        mov rsi, qword[rbp - 56]
        inc esi
        jmp cmm_LBB36_27
cmm_LBB36_32:
        mov dl, byte[r14 + 1]
        lea eax, [rdx - 53]
        cmp al, 1
        ja cmm_LBB36_48
        lea rax, [r14 + 2]
        mov qword[rbp - 280], rax
        cmp r13d, 2
        je cmm_LBB36_65
        movzx eax, byte[rax]
        xor esi, esi
        cmp rax, 32
        ja cmm_LBB36_66
        mov rcx, 4294983168
        bt rcx, rax
        jae cmm_LBB36_66
        mov qword[rbp - 56], rdx
        mov r12, r14
        add r12, r15
        lea r15, [rbp - 280]
        mov rdi, r15
        mov rsi, r12
        call _ZL10img_numberRPKhS0_
        mov r13d, eax
        mov rdi, r15
        mov rsi, r12
        call _ZL10img_numberRPKhS0_
        mov rdi, r15
        mov r15d, eax
        mov rsi, r12
        call _ZL10img_numberRPKhS0_
        mov edi, r13d
        mov r13d, eax
        test edi, edi
        sete al
        test r15d, r15d
        sete cl
        or cl, al
        lea eax, [r13 - 256]
        cmp eax, -255
        setb al
        or al, cl
        jne cmm_LBB36_65
        xor eax, eax
        cmp byte[rbp - 56], 53
        setne al
        mov ecx, r15d
        imul ecx, edi
        lea rax, [2*rax + 1]
        imul rcx, rax
        mov esi, r15d
        mov r15, qword[rbp - 280]
        sub r12, r15
        cmp rcx, r12
        ja cmm_LBB36_65
        mov qword[rbp - 88], rax
        push 2
        pop rdx
        mov dword[rbp - 64], edi
        mov dword[rbp - 104], esi
        call _ZL10img_createjjj
        xor ecx, ecx
        test rax, rax
        je cmm_LBB36_65
        mov qword[rbp - 48], rax
        xor eax, eax
        cmp byte[rbp - 56], 53
        setne al
        mov qword[rbp - 112], rax
        mov eax, dword[rbp - 64]
cmm_LBB36_40:
        mov qword[rbp - 56], rcx
        cmp ecx, dword[rbp - 104]
        je cmm_LBB36_167
        xor r12d, r12d
cmm_LBB36_42:
        cmp eax, r12d
        je cmm_LBB36_47
        movzx eax, byte[r15]
        cmp r13d, eax
        mov rcx, qword[rbp - 88]
        jb cmm_LBB36_64
        mov rdx, qword[rbp - 112]
        movzx edi, byte[r15 + rdx]
        cmp r13d, edi
        jb cmm_LBB36_64
        movzx esi, byte[r15 + rcx - 1]
        cmp r13d, esi
        jb cmm_LBB36_64
        add r15, rcx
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
        mov rdi, qword[rbp - 48]
        mov esi, r12d
        mov rdx, qword[rbp - 56]
        call _ZL9img_storeP12libimg_imagejjj
        mov eax, dword[rbp - 64]
        inc r12d
        jmp cmm_LBB36_42
cmm_LBB36_47:
        mov rcx, qword[rbp - 56]
        inc ecx
        jmp cmm_LBB36_40
cmm_LBB36_48:
        cmp r13d, 45
        jb cmm_LBB36_65
        mov rdi, r14
        call _ZL6img_bePKh
        cmp eax, -1991225785
        jne cmm_LBB36_65
        lea rdi, [r14 + 4]
        call _ZL6img_bePKh
        cmp eax, 218765834
        jne cmm_LBB36_65
        lea rdi, [r14 + 8]
        call _ZL6img_bePKh
        cmp eax, 13
        jne cmm_LBB36_65
        lea rdi, [r14 + 12]
        call _ZL6img_bePKh
        cmp eax, 1229472850
        jne cmm_LBB36_65
        cmp byte[r14 + 26], 0
        jne cmm_LBB36_65
        cmp byte[r14 + 27], 0
        jne cmm_LBB36_65
        cmp byte[r14 + 28], 0
        jne cmm_LBB36_65
        lea rdi, [r14 + 16]
        call _ZL6img_bePKh
        mov r12d, eax
        lea rdi, [r14 + 20]
        call _ZL6img_bePKh
        mov esi, -65536
        mov qword[rbp - 104], r12
        lea ecx, [r12 + rsi]
        mov edx, -65535
        cmp ecx, edx
        setb cl
        mov dword[rbp - 112], eax
        add esi, eax
        cmp esi, edx
        setb al
        or al, cl
        jne cmm_LBB36_65
        mov eax, dword[rbp - 112]
        imul eax, dword[rbp - 104]
        cmp eax, 16777215
        ja cmm_LBB36_65
        movzx eax, byte[r14 + 24]
        mov qword[rbp - 136], rax
        movzx eax, byte[r14 + 25]
        push 1
        pop rcx
        mov dword[rbp - 144], ecx
        mov cl, 1
        mov dword[rbp - 92], ecx
        mov dword[rbp - 72], eax
        test eax, eax
        je cmm_LBB36_76
        cmp dword[rbp - 72], 6
        je cmm_LBB36_72
        cmp dword[rbp - 72], 3
        je cmm_LBB36_76
        cmp dword[rbp - 72], 4
        je cmm_LBB36_73
        cmp dword[rbp - 72], 2
        jne cmm_LBB36_65
        push 3
        jmp cmm_LBB36_74
cmm_LBB36_64:
        mov rsi, qword[rbp - 48]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
cmm_LBB36_65:
        xor esi, esi
cmm_LBB36_66:
        mov ecx, dword[r14 - 16]
        lea rax, [_ZL8cmm_bins]
        mov rdx, qword[rax + 8*rcx]
        mov qword[r14], rdx
        mov qword[rax + 8*rcx], r14
        test rsi, rsi
        je cmm_LBB36_70
        mov rcx, qword[rbx + 72]
        test rcx, rcx
        je cmm_LBB36_69
        mov edx, dword[rcx - 16]
        mov rdi, qword[rax + 8*rdx]
        mov qword[rcx], rdi
        mov qword[rax + 8*rdx], rcx
cmm_LBB36_69:
        mov qword[rbx + 72], rsi
        push 80
        pop rcx
        mov rdi, rbx
        rep movsb
        mov al, 1
        jmp cmm_LBB36_71
cmm_LBB36_70:
        xor eax, eax
cmm_LBB36_71:
        add rsp, 248
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB36_72:
        push 4
        jmp cmm_LBB36_74
cmm_LBB36_73:
        push 2
cmm_LBB36_74:
        pop rax
        mov dword[rbp - 144], eax
        mov dword[rbp - 92], 0
cmm_LBB36_76:
        cmp dword[rbp - 136], 8
        je cmm_LBB36_80
        cmp byte[rbp - 92], 0
        je cmm_LBB36_65
        cmp dword[rbp - 136], 4
        ja cmm_LBB36_65
        push 22
        pop rax
        mov rcx, qword[rbp - 136]
        bt eax, ecx
        mov esi, 0
        jae cmm_LBB36_66
cmm_LBB36_80:
        mov rdi, r15
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 200], rax
        test rax, rax
        je cmm_LBB36_65
        mov eax, dword[rbp - 112]
        mov qword[rbp - 208], rax
        push 1
        pop rax
        mov rcx, qword[rbp - 136]
        shl eax, cl
        mov dword[rbp - 192], eax
        test byte[rbp - 72], -5
        sete byte[rbp - 128]
        push 8
        pop rax
        mov qword[rbp - 64], rax
        mov dword[rbp - 168], 0
        mov qword[rbp - 48], 0
        mov dword[rbp - 116], 0
        mov dword[rbp - 120], 0
        mov qword[rbp - 80], 0
        mov qword[rbp - 176], 0
cmm_LBB36_82:
        mov r15d, r13d
        sub r15d, dword[rbp - 64]
        cmp r15d, 12
        jb cmm_LBB36_165
        mov r12d, dword[rbp - 64]
        lea rdi, [r14 + r12]
        call _ZL6img_bePKh
        mov qword[rbp - 56], rax
        lea rdi, [r14 + r12]
        add rdi, 4
        mov qword[rbp - 152], rdi
        call _ZL6img_bePKh
        mov dword[rbp - 88], eax
        add r15d, -12
        mov rax, qword[rbp - 56]
        cmp eax, r15d
        ja cmm_LBB36_165
        add r12, r14
        add r12, 8
        mov r15, qword[rbp - 56]
        lea esi, [r15 + 4]
        mov rdi, qword[rbp - 152]
        call _ZL7img_crcPKhj
        mov dword[rbp - 184], eax
        mov edi, r15d
        add rdi, r12
        call _ZL6img_bePKh
        cmp dword[rbp - 184], eax
        jne cmm_LBB36_165
        mov r15d, dword[rbp - 48]
        cmp dword[rbp - 88], 1229209940
        je cmm_LBB36_106
        cmp dword[rbp - 88], 1229472850
        je cmm_LBB36_92
        cmp dword[rbp - 88], 1347179589
        je cmm_LBB36_99
        cmp dword[rbp - 88], 1951551059
        je cmm_LBB36_93
        cmp dword[rbp - 88], 1229278788
        je cmm_LBB36_115
        mov rax, qword[rbp - 152]
        test byte[rax], 32
        je cmm_LBB36_165
        cmp dword[rbp - 48], 0
        setne al
        or al, byte[rbp - 168]
        mov dword[rbp - 168], eax
        jmp cmm_LBB36_114
cmm_LBB36_92:
        cmp dword[rbp - 64], 8
        je cmm_LBB36_114
        jmp cmm_LBB36_165
cmm_LBB36_93:
        cmp qword[rbp - 80], 0
        jne cmm_LBB36_165
        cmp dword[rbp - 48], 0
        jne cmm_LBB36_165
        mov eax, 0
        mov qword[rbp - 48], rax
        cmp dword[rbp - 56], 0
        je cmm_LBB36_166
        cmp dword[rbp - 72], 3
        jne cmm_LBB36_108
        mov qword[rbp - 48], 0
        mov rax, qword[rbp - 56]
        cmp eax, dword[rbp - 120]
        ja cmm_LBB36_166
        mov rax, qword[rbp - 56]
        jmp cmm_LBB36_113
cmm_LBB36_99:
        cmp qword[rbp - 176], 0
        jne cmm_LBB36_165
        cmp dword[rbp - 48], 0
        jne cmm_LBB36_165
        mov eax, 0
        mov qword[rbp - 48], rax
        cmp dword[rbp - 56], 0
        je cmm_LBB36_166
        mov rsi, qword[rbp - 56]
        mov eax, esi
        xor edx, edx
        push 3
        pop rcx
        div ecx
        test edx, edx
        setne al
        cmp esi, 769
        setae cl
        or cl, byte[rbp - 128]
        or cl, al
        jne cmm_LBB36_165
        mov qword[rbp - 48], 0
        mov rax, qword[rbp - 56]
        xor edx, edx
        mov cx, 3
        div cx
        movzx eax, ax
        mov dword[rbp - 120], eax
        cmp dword[rbp - 72], 3
        jne cmm_LBB36_105
        mov eax, dword[rbp - 192]
        cmp eax, dword[rbp - 120]
        jb cmm_LBB36_166
cmm_LBB36_105:
        mov qword[rbp - 176], r12
        jmp cmm_LBB36_114
cmm_LBB36_106:
        cmp byte[rbp - 72], 3
        sete al
        cmp qword[rbp - 176], 0
        sete cl
        and cl, al
        mov eax, dword[rbp - 168]
        or al, cl
        test al, 1
        jne cmm_LBB36_165
        add r15, qword[rbp - 200]
        mov rdi, r15
        mov rsi, r12
        mov r15, qword[rbp - 56]
        mov edx, r15d
        call _ZL6memmovmmj
        mov rax, qword[rbp - 48]
        add eax, r15d
        mov qword[rbp - 48], rax
        mov dword[rbp - 168], 0
        jmp cmm_LBB36_114
cmm_LBB36_108:
        cmp dword[rbp - 72], 0
        je cmm_LBB36_111
        mov qword[rbp - 48], 0
        cmp dword[rbp - 72], 2
        jne cmm_LBB36_166
        push 6
        pop rax
        mov dword[rbp - 116], eax
        mov qword[rbp - 80], r12
        cmp dword[rbp - 56], 6
        jne cmm_LBB36_166
        jmp cmm_LBB36_114
cmm_LBB36_111:
        mov qword[rbp - 48], 0
        cmp dword[rbp - 56], 2
        jne cmm_LBB36_166
        push 2
        pop rax
cmm_LBB36_113:
        mov dword[rbp - 116], eax
        mov qword[rbp - 80], r12
cmm_LBB36_114:
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 56]
        add eax, ecx
        add eax, 12
        mov qword[rbp - 64], rax
        jmp cmm_LBB36_82
cmm_LBB36_115:
        add r13d, -12
        mov rax, qword[rbp - 64]
        xor eax, r13d
        or eax, dword[rbp - 56]
        sete al
        cmp dword[rbp - 48], 0
        setne cl
        and cl, al
        cmp cl, 1
        jne cmm_LBB36_165
        mov r12, qword[rbp - 104]
        imul r12d, dword[rbp - 136]
        imul r12d, dword[rbp - 144]
        add r12d, 7
        shr r12d, 3
        lea r13d, [r12 + 1]
        mov qword[rbp - 192], r13
        imul r13, qword[rbp - 208]
        mov rdi, r13
        call _ZL16cmm_try_allocatem
        mov qword[rbp - 128], rax
        test rax, rax
        je cmm_LBB36_165
        mov rdi, qword[rbp - 200]
        mov rsi, r15
        mov rdx, qword[rbp - 128]
        mov rcx, r13
        call cmm_inflate
        test eax, eax
        jne cmm_LBB36_169
        push 3
        pop rdx
        mov rdi, qword[rbp - 104]
        mov esi, dword[rbp - 112]
        call _ZL10img_createjjj
        mov qword[rbp - 48], rax
        test rax, rax
        je cmm_LBB36_169
        push -1
        pop rax
        mov rcx, qword[rbp - 136]
        shl eax, cl
        not eax
        mov dword[rbp - 152], eax
        mov edx, dword[rbp - 144]
        mov eax, r12d
        mov ecx, dword[rbp - 104]
        mov qword[rbp - 112], rcx
        mov rcx, qword[rbp - 128]
        mov rsi, rcx
        sub rsi, rax
        mov qword[rbp - 232], rsi
        mov qword[rbp - 104], rax
        add rax, rdx
        mov rsi, rcx
        sub rsi, rax
        mov qword[rbp - 224], rsi
        mov rax, rcx
        mov qword[rbp - 88], rdx
        sub rax, rdx
        mov qword[rbp - 216], rax
        lea rax, [rcx + 4]
        mov qword[rbp - 240], rax
        mov dword[rbp - 156], 0
        mov qword[rbp - 64], 0
cmm_LBB36_120:
        mov rax, qword[rbp - 64]
        cmp rax, qword[rbp - 208]
        je cmm_LBB36_170
        mov rax, qword[rbp - 192]
        mov ecx, eax
        imul ecx, dword[rbp - 64]
        mov rax, qword[rbp - 128]
        mov qword[rbp - 184], rcx
        mov al, byte[rax + rcx]
        cmp al, 4
        ja cmm_LBB36_168
        mov ecx, dword[rbp - 156]
        mov qword[rbp - 56], rcx
        test al, al
        je cmm_LBB36_142
        mov rcx, qword[rbp - 232]
        mov rdi, qword[rbp - 56]
        add rcx, rdi
        mov rdx, qword[rbp - 128]
        add rdx, rdi
        mov rsi, qword[rbp - 224]
        add rsi, rdi
        mov qword[rbp - 144], rsi
        mov rsi, qword[rbp - 216]
        add rsi, rdi
        mov qword[rbp - 168], rsi
        xor r8d, r8d
cmm_LBB36_124:
        cmp qword[rbp - 104], r8
        je cmm_LBB36_142
        cmp r8, qword[rbp - 88]
        jae cmm_LBB36_128
        cmp qword[rbp - 64], 0
        je cmm_LBB36_130
        mov r11b, byte[rcx + r8]
        xor r9d, r9d
        jmp cmm_LBB36_132
cmm_LBB36_128:
        mov rsi, qword[rbp - 168]
        mov r9b, byte[rsi + r8 + 1]
        cmp qword[rbp - 64], 0
        je cmm_LBB36_131
        mov r11b, byte[rcx + r8]
        mov rsi, qword[rbp - 144]
        movzx esi, byte[rsi + r8]
        jmp cmm_LBB36_133
cmm_LBB36_130:
        xor r9d, r9d
cmm_LBB36_131:
        xor r11d, r11d
cmm_LBB36_132:
        xor esi, esi
cmm_LBB36_133:
        movzx r9d, r9b
        cmp al, 1
        je cmm_LBB36_141
        movzx r11d, r11b
        movzx r15d, al
        cmp r15d, 3
        je cmm_LBB36_139
        cmp r15d, 2
        je cmm_LBB36_140
        mov r12d, esi
        sub r12d, r11d
        mov r15d, r11d
        sub r15d, esi
        cmovb r15d, r12d
        mov r13d, esi
        sub r13d, r9d
        mov r12d, r9d
        sub r12d, esi
        cmovb r12d, r13d
        lea r13d, [r11 + r9]
        mov r10d, esi
        add r10d, esi
        mov edi, r10d
        sub edi, r13d
        sub r13d, r10d
        cmovb r13d, edi
        cmp r12d, r13d
        ja cmm_LBB36_138
        mov esi, r11d
cmm_LBB36_138:
        cmp r15d, r13d
        cmova r9d, esi
        cmp r15d, r12d
        cmova r9d, esi
        jmp cmm_LBB36_141
cmm_LBB36_139:
        add r11d, r9d
        shr r11d, 1
cmm_LBB36_140:
        mov r9d, r11d
cmm_LBB36_141:
        add byte[rdx + r8 + 1], r9b
        inc r8
        jmp cmm_LBB36_124
cmm_LBB36_142:
        mov rax, qword[rbp - 56]
        add rax, qword[rbp - 240]
        mov qword[rbp - 56], rax
        mov rax, qword[rbp - 184]
        add rax, qword[rbp - 128]
        mov qword[rbp - 184], rax
        xor r12d, r12d
        xor r13d, r13d
cmm_LBB36_143:
        cmp qword[rbp - 112], r13
        je cmm_LBB36_164
        cmp byte[rbp - 92], 0
        je cmm_LBB36_149
        mov eax, r12d
        shr eax, 3
        mov rcx, qword[rbp - 184]
        movzx edi, byte[rcx + rax + 1]
        mov eax, r12d
        and eax, 7
        add eax, dword[rbp - 136]
        mov cl, 8
        sub cl, al
        shr edi, cl
        and edi, dword[rbp - 152]
        cmp dword[rbp - 72], 3
        jne cmm_LBB36_151
        cmp edi, dword[rbp - 120]
        jae cmm_LBB36_168
        mov eax, edi
        lea rdx, [rax + 2*rax]
        mov rsi, qword[rbp - 176]
        movzx eax, byte[rsi + rdx]
        movzx ecx, byte[rsi + rdx + 1]
        movzx edx, byte[rsi + rdx + 2]
        mov esi, 255
        cmp edi, dword[rbp - 116]
        jae cmm_LBB36_163
        mov rsi, qword[rbp - 80]
        movzx esi, byte[rsi + rdi]
        jmp cmm_LBB36_163
cmm_LBB36_149:
        mov rcx, qword[rbp - 56]
        movzx eax, byte[rcx - 3]
        mov dil, byte[rcx - 2]
        cmp dword[rbp - 72], 4
        jne cmm_LBB36_155
        mov ecx, eax
        mov edx, eax
        mov esi, edi
        jmp cmm_LBB36_162
cmm_LBB36_151:
        imul eax, edi, 255
        xor edx, edx
        div dword[rbp - 152]
        mov esi, 255
        cmp qword[rbp - 80], 0
        je cmm_LBB36_154
        mov rcx, qword[rbp - 80]
        cmp byte[rcx], 0
        jne cmm_LBB36_154
        mov rcx, qword[rbp - 80]
        movzx ecx, byte[rcx + 1]
        cmp edi, ecx
        mov ecx, 0
        cmove esi, ecx
cmm_LBB36_154:
        mov ecx, eax
        mov edx, eax
        jmp cmm_LBB36_163
cmm_LBB36_155:
        movzx ecx, dil
        mov rdx, qword[rbp - 56]
        movzx edx, byte[rdx - 1]
        cmp dword[rbp - 72], 6
        jne cmm_LBB36_157
        mov rsi, qword[rbp - 56]
        mov sil, byte[rsi]
        jmp cmm_LBB36_162
cmm_LBB36_157:
        mov sil, -1
        cmp qword[rbp - 80], 0
        je cmm_LBB36_162
        mov r9, qword[rbp - 80]
        mov r8b, byte[r9 + 2]
        or r8b, byte[r9]
        or r8b, byte[r9 + 4]
        jne cmm_LBB36_162
        mov r8, qword[rbp - 80]
        cmp al, byte[r8 + 1]
        jne cmm_LBB36_162
        mov r8, qword[rbp - 80]
        cmp dil, byte[r8 + 3]
        jne cmm_LBB36_162
        mov rsi, qword[rbp - 80]
        cmp dl, byte[rsi + 5]
        setne sil
        neg sil
cmm_LBB36_162:
        movzx esi, sil
cmm_LBB36_163:
        shl esi, 24
        shl eax, 16
        shl ecx, 8
        or ecx, eax
        or ecx, edx
        or ecx, esi
        mov rdi, qword[rbp - 48]
        mov esi, r13d
        mov rdx, qword[rbp - 64]
        call _ZL9img_storeP12libimg_imagejjj
        inc r13
        add r12, qword[rbp - 136]
        mov rax, qword[rbp - 56]
        add rax, qword[rbp - 88]
        mov qword[rbp - 56], rax
        jmp cmm_LBB36_143
cmm_LBB36_164:
        inc qword[rbp - 64]
        mov eax, dword[rbp - 156]
        add eax, dword[rbp - 192]
        mov dword[rbp - 156], eax
        jmp cmm_LBB36_120
cmm_LBB36_165:
        mov qword[rbp - 48], 0
cmm_LBB36_166:
        mov rsi, qword[rbp - 200]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
cmm_LBB36_167:
        mov rsi, qword[rbp - 48]
        jmp cmm_LBB36_66
cmm_LBB36_168:
        mov rsi, qword[rbp - 48]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
cmm_LBB36_169:
        mov qword[rbp - 48], 0
cmm_LBB36_170:
        mov rsi, qword[rbp - 128]
        mov eax, dword[rsi - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[rsi], rdx
        mov qword[rcx + 8*rax], rsi
        jmp cmm_LBB36_166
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
        jbe cmm_LBB38_1
        mov rdx, rcx
cmm_LBB38_5:
        sub rdx, 1
        jb cmm_LBB38_7
        mov dil, byte[rsi + rcx - 1]
        mov byte[rax + rcx - 1], dil
        mov rcx, rdx
        jmp cmm_LBB38_5
cmm_LBB38_1:
        xor edx, edx
cmm_LBB38_2:
        cmp rcx, rdx
        je cmm_LBB38_7
        mov dil, byte[rsi + rdx]
        mov byte[rax + rdx], dil
        inc rdx
        jmp cmm_LBB38_2
cmm_LBB38_7:
        pop rbp
        ret
_Z10event_openv:
        push rbp
        mov rbp, rsp
        and dword[o_dialog], 0
        call _ZL16OpenDialog_startm
        cmp dword[o_dialog+72], 0
        je cmm_LBB39_1
        lea rdi, [openfile_path]
        pop rbp
        jmp _Z10open_imagePKc
cmm_LBB39_1:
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
        jne cmm_LBB41_7
        push 11
        pop r15
        push 7
        pop r12
cmm_LBB41_2:
        test ebx, ebx
        je cmm_LBB41_5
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
        je cmm_LBB41_2
        jmp cmm_LBB41_4
cmm_LBB41_5:
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB41_6
cmm_LBB41_4:
        xor r15d, r15d
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB41_7:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB41_6:
        mov r15b, 1
        jmp cmm_LBB41_7
_Z10event_savev:
        cmp dword[saving_type], 0
        je cmm_LBB42_23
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
cmm_LBB42_2:
        movzx edx, byte[rcx + r14]
        cmp edx, 47
        je cmm_LBB42_10
        test edx, edx
        je cmm_LBB42_4
        jmp cmm_LBB42_11
cmm_LBB42_10:
        lea r15d, [rcx + 1]
cmm_LBB42_11:
        cmp dl, 46
        cmove eax, ecx
        inc rcx
        jmp cmm_LBB42_2
cmm_LBB42_4:
        cmp eax, r15d
        jg cmm_LBB42_6
        lea rdi, [current_path]
        call _ZL10cmm_lengthPKc
cmm_LBB42_6:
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
        jne cmm_LBB42_8
        lea rdi, [filename_area]
        lea rdx, [cmm_L_str_25]
        push 1
        pop rcx
        mov esi, 1024
        call _ZL16cmm_string_write9CmmOutputmbm
        mov eax, dword[saving_type]
cmm_LBB42_8:
        cmp eax, 22
        jne cmm_LBB42_9
        push 1
        pop rbx
        lea rdi, [filename_area]
        lea rdx, [cmm_L_str_26]
        mov esi, 1024
        mov ecx, ebx
        call _ZL16cmm_string_write9CmmOutputmbm
        mov eax, dword[saving_type]
        jmp cmm_LBB42_13
cmm_LBB42_9:
        push 5
        pop rbx
cmm_LBB42_13:
        cmp eax, 21
        jne cmm_LBB42_15
        lea rdi, [filename_area]
        lea rdx, [cmm_L_str_27]
        push 1
        pop rcx
        mov esi, 1024
        call _ZL16cmm_string_write9CmmOutputmbm
        push 11
        pop rbx
cmm_LBB42_15:
        mov dword[o_dialog], 1
        call _ZL16OpenDialog_startm
        cmp dword[o_dialog+72], 0
        je cmm_LBB42_22
        mov rdi, qword[main_image+72]
        lea rdx, [rbp - 28]
        mov esi, ebx
        call _ZL10img_encodemjjRj
        test rax, rax
        je cmm_LBB42_17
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
        je cmm_LBB42_20
        lea rdi, [current_path]
        lea rdx, [openfile_path]
        mov esi, 4096
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        jmp cmm_LBB42_22
cmm_LBB42_17:
        lea rax, [cmm_L_str_28]
        jmp cmm_LBB42_21
cmm_LBB42_20:
        lea rax, [cmm_L_str_29]
cmm_LBB42_21:
        mov qword[message], rax
cmm_LBB42_22:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
cmm_LBB42_23:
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
        je cmm_LBB43_7
        cmp qword[rdi + 40], 0
        je cmm_LBB43_7
        mov r15d, dword[rdi + 4]
        test r15, r15
        je cmm_LBB43_7
        mov r14d, esi
        mov esi, dword[rdi + 8]
        cmp r15d, 65536
        setae al
        lea ecx, [rsi - 65536]
        cmp ecx, -65535
        setb cl
        or cl, al
        jne cmm_LBB43_7
        mov ebx, dword[rdi + 32]
        mov eax, ebx
        and eax, -2
        cmp eax, 2
        je cmm_LBB43_11
        cmp eax, 6
        jne cmm_LBB43_7
        mov r15, rdx
        push 2
        pop rsi
        call _ZL11img_convertmmjmj
        test rax, rax
        je cmm_LBB43_7
        mov rbx, rax
        mov rdi, rax
        mov esi, r14d
        mov rdx, r15
        call _ZL10img_encodemjjRj
        mov ecx, dword[rbx - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rbx], rsi
        mov qword[rdx + 8*rcx], rbx
        jmp cmm_LBB43_9
cmm_LBB43_11:
        cmp r14d, 1
        mov qword[rbp - 48], rdi
        je cmm_LBB43_26
        cmp r14d, 11
        je cmm_LBB43_37
        cmp r14d, 5
        jne cmm_LBB43_7
        mov qword[rbp - 80], rdx
        xor eax, eax
        cmp ebx, 3
        sete al
        add eax, 3
        mov qword[rbp - 64], rax
        imul r15d, eax
        lea r12d, [r15 + 1]
        imul r12, rsi
        lea rax, [r12 + 65534]
        xor r14d, r14d
        mov ecx, 65535
        xor edx, edx
        div rcx
        lea r13, [rax + 4*rax]
        lea rdi, [r12 + r13]
        add rdi, 63
        mov qword[rbp - 72], rdi
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB43_8
        lea rcx, [r12 + r13]
        add rcx, 6
        mov qword[rbp - 96], rcx
        cmp ebx, 3
        sete cl
        mov rdx, 727905341920923785
        mov qword[rax], rdx
        mov r13, qword[rbp - 48]
        mov edx, dword[r13 + 4]
        bswap edx
        mov dword[rax + 16], edx
        mov ebx, dword[r13 + 8]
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
        mov rsi, qword[r13 + 40]
        mov r8, qword[rbp - 64]
        lea eax, [r8 - 1]
        mov dword[rbp - 56], eax
        push 1
        pop rbx
        mov r10d, -65521
        mov r11d, 65521
        xor ecx, ecx
        xor edx, edx
cmm_LBB43_16:
        mov rax, qword[rbp - 48]
        cmp edx, dword[rax + 8]
        jae cmm_LBB43_44
        mov dword[rbp - 64], edx
        push -1
        pop rax
cmm_LBB43_18:
        cmp r15d, eax
        je cmm_LBB43_19
        test ecx, ecx
        jne cmm_LBB43_22
        mov ecx, 65535
        cmp r12, rcx
        cmovb rcx, r12
        cmp r12, 65536
        setb byte[rdi]
        mov byte[rdi + 1], cl
        mov byte[rdi + 2], ch
        mov edx, ecx
        not edx
        mov byte[rdi + 3], dl
        mov byte[rdi + 4], dh
        add rdi, 5
        sub r12, rcx
cmm_LBB43_22:
        mov r13, r8
        mov r9d, eax
        inc r9d
        jne cmm_LBB43_24
        xor eax, eax
        jmp cmm_LBB43_25
cmm_LBB43_24:
        xor edx, edx
        div r13d
        push 2
        pop rax
        sub eax, edx
        cmp edx, 3
        cmove eax, edx
        mov al, byte[rsi + rax]
        cmp edx, dword[rbp - 56]
        mov edx, 0
        cmove edx, r13d
        add rsi, rdx
cmm_LBB43_25:
        mov byte[rdi], al
        inc rdi
        dec ecx
        movzx eax, al
        add ebx, eax
        lea edx, [rbx + r10]
        cmp ebx, r11d
        cmovb edx, ebx
        add r14d, edx
        lea r13d, [r14 + r10]
        cmp r14d, r11d
        cmovb r13d, r14d
        mov eax, r9d
        mov ebx, edx
        mov r14d, r13d
        jmp cmm_LBB43_18
cmm_LBB43_19:
        mov edx, dword[rbp - 64]
        inc edx
        jmp cmm_LBB43_16
cmm_LBB43_37:
        mov r13, rdx
        imul r15, rsi
        lea rdi, [r15 + 2*r15]
        add rdi, 19
        call _ZL16cmm_try_allocatem
        xor r14d, r14d
        test rax, rax
        je cmm_LBB43_8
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
cmm_LBB43_39:
        cmp r14d, dword[rdx + 8]
        jae cmm_LBB43_47
        xor r12d, r12d
cmm_LBB43_41:
        cmp r12d, dword[rdx + 4]
        jae cmm_LBB43_42
        mov rdi, qword[rbp - 48]
        mov esi, r12d
        mov edx, r14d
        call _ZL9img_pixelPK12libimg_imagejj
        mov rdx, qword[rbp - 48]
        mov ecx, eax
        shr ecx, 16
        mov byte[rbx], cl
        mov byte[rbx + 1], ah
        mov byte[rbx + 2], al
        add rbx, 3
        inc r12d
        jmp cmm_LBB43_41
cmm_LBB43_42:
        inc r14d
        jmp cmm_LBB43_39
cmm_LBB43_26:
        mov rbx, rdx
        lea r13, [r15 + 2*r15]
        add r13, 3
        and r13d, 524284
        imul rsi, r13
        add rsi, 54
        mov rdi, rsi
        mov r15, rsi
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB43_7
        mov r14, rax
        mov dword[rbx], r15d
        xor eax, eax
        mov rdx, qword[rbp - 48]
cmm_LBB43_28:
        cmp rax, 54
        je cmm_LBB43_29
        mov byte[r14 + rax], 0
        inc rax
        jmp cmm_LBB43_28
cmm_LBB43_7:
        xor r14d, r14d
cmm_LBB43_8:
        mov rax, r14
cmm_LBB43_9:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB43_47:
        mov r14, qword[rbp - 56]
        sub ebx, r14d
        mov dword[r13], ebx
        jmp cmm_LBB43_8
cmm_LBB43_29:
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
        mov qword[rbp - 80], r13
        mov qword[rbp - 72], rcx
cmm_LBB43_30:
        mov r12d, dword[rdx + 8]
        cmp eax, r12d
        jae cmm_LBB43_8
        mov dword[rbp - 64], esi
        mov qword[rbp - 56], rax
        mov r15d, eax
        not r15d
        add r15d, r12d
        imul r15d, r13d
        add r15, rcx
        push 2
        pop rax
        mov r13d, eax
        xor ebx, ebx
cmm_LBB43_32:
        mov eax, dword[rdx + 4]
        cmp rbx, rax
        jae cmm_LBB43_33
        mov rdi, qword[rbp - 48]
        mov esi, ebx
        mov rdx, qword[rbp - 56]
        call _ZL9img_pixelPK12libimg_imagejj
        mov rdx, qword[rbp - 48]
        lea ecx, [r13 - 2]
        mov rsi, r15
        mov byte[r15 + rcx], al
        lea ecx, [r13 - 1]
        mov byte[rsi + rcx], ah
        shr eax, 16
        mov ecx, r13d
        mov byte[r15 + rcx], al
        inc rbx
        add r13d, 3
        jmp cmm_LBB43_32
cmm_LBB43_33:
        lea eax, [rax + 2*rax]
        mov esi, dword[rbp - 64]
        add r12d, esi
        mov r13, qword[rbp - 80]
        imul r12d, r13d
        mov rcx, qword[rbp - 72]
        add r12, rcx
cmm_LBB43_34:
        cmp rax, r13
        jae cmm_LBB43_35
        mov byte[r12 + rax], 0
        inc rax
        jmp cmm_LBB43_34
cmm_LBB43_35:
        mov rax, qword[rbp - 56]
        inc eax
        dec esi
        jmp cmm_LBB43_30
cmm_LBB43_44:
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
        jmp cmm_LBB43_8
_Z9dimensionPKc:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
cmm_LBB44_1:
        movzx edx, byte[rdi]
        test edx, edx
        je cmm_LBB44_2
        lea esi, [rdx - 58]
        xor eax, eax
        cmp sil, -10
        jb cmm_LBB44_5
        imul ecx, ecx, 10
        inc rdi
        lea esi, [rcx + rdx]
        add ecx, edx
        add ecx, -48
        cmp esi, 65584
        jl cmm_LBB44_1
        jmp cmm_LBB44_5
cmm_LBB44_2:
        mov eax, ecx
cmm_LBB44_5:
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
        jne cmm_LBB47_6
        mov ebx, dword[edit_w+56]
        test bl, 2
        lea rax, [text_h]
        lea rdi, [text_w]
        cmove rdi, rax
        call _Z9dimensionPKc
        test eax, eax
        je cmm_LBB47_6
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
        jbe cmm_LBB47_4
        lea rsi, [cmm_L_str_30]
        jmp cmm_LBB47_5
cmm_LBB47_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB47_4:
        cmp esi, ecx
        push 1
        pop rcx
        cmova eax, ecx
        mov edi, eax
        call _ZL4itoai
        mov rsi, rax
cmm_LBB47_5:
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
        sub rsp, 152
        lea rdi, [text_w]
        call _Z9dimensionPKc
        mov ebx, eax
        lea rdi, [text_h]
        call _Z9dimensionPKc
        mov qword[rbp - 80], rbx
        test ebx, ebx
        setne dl
        mov qword[rbp - 72], rax
        test eax, eax
        setne cl
        test dl, cl
        je cmm_LBB48_17
        mov rax, qword[main_image+72]
        mov qword[rbp - 48], rax
        test rax, rax
        je cmm_LBB48_18
        mov eax, dword[main_image+4]
        mov ecx, dword[main_image+8]
        mov qword[rbp - 64], rax
        test eax, eax
        sete al
        mov qword[rbp - 56], rcx
        test ecx, ecx
        sete cl
        or cl, al
        jne cmm_LBB48_18
        mov rax, qword[rbp - 48]
        mov eax, dword[rax + 4]
        test eax, eax
        je cmm_LBB48_18
        cmp dword[rbp - 64], eax
        ja cmm_LBB48_18
        mov rax, qword[rbp - 48]
        mov rcx, qword[rbp - 56]
        cmp ecx, dword[rax + 8]
        ja cmm_LBB48_18
        mov rax, qword[rbp - 48]
        mov edx, dword[rax + 32]
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 72]
        call _ZL10img_createjjj
        mov qword[rbp - 104], rax
        test rax, rax
        je cmm_LBB48_18
        mov rax, qword[rbp - 64]
        dec eax
        shl rax, 8
        mov qword[rbp - 152], rax
        mov rax, qword[rbp - 80]
        lea ecx, [rax - 1]
        mov qword[rbp - 136], rcx
        mov rcx, qword[rbp - 56]
        dec ecx
        shl rcx, 8
        mov qword[rbp - 112], rcx
        mov rcx, qword[rbp - 72]
        lea edx, [rcx - 1]
        mov qword[rbp - 128], rdx
        mov ecx, ecx
        mov qword[rbp - 120], rcx
        mov eax, eax
        mov qword[rbp - 168], rax
        xor ebx, ebx
        mov r15, qword[rbp - 48]
cmm_LBB48_8:
        cmp rbx, qword[rbp - 120]
        je cmm_LBB48_21
        mov rax, qword[rbp - 112]
        imul rax, rbx
        mov qword[rbp - 144], rax
        xor ecx, ecx
        xor r14d, r14d
        mov qword[rbp - 160], rbx
cmm_LBB48_10:
        cmp qword[rbp - 168], r14
        je cmm_LBB48_16
        xor esi, esi
        mov edi, 0
        cmp dword[rbp - 80], 1
        je cmm_LBB48_13
        mov rax, rcx
        xor edx, edx
        div qword[rbp - 136]
        mov rdi, rax
cmm_LBB48_13:
        mov qword[rbp - 184], r14
        mov qword[rbp - 192], rcx
        cmp dword[rbp - 72], 1
        je cmm_LBB48_15
        mov rax, qword[rbp - 144]
        xor edx, edx
        div qword[rbp - 128]
        mov rsi, rax
cmm_LBB48_15:
        mov qword[rbp - 88], rdi
        mov r13d, edi
        shr r13d, 8
        mov qword[rbp - 176], rsi
        mov r12d, esi
        shr r12d, 8
        lea eax, [r13 + 1]
        cmp eax, dword[rbp - 64]
        mov ebx, r13d
        adc ebx, 0
        lea eax, [r12 + 1]
        cmp eax, dword[rbp - 56]
        mov r14d, r12d
        adc r14d, 0
        mov rdi, r15
        mov esi, r13d
        mov edx, r12d
        call _ZL9img_pixelPK12libimg_imagejj
        mov dword[rbp - 92], eax
        mov rdi, r15
        mov esi, ebx
        mov edx, r12d
        call _ZL9img_pixelPK12libimg_imagejj
        mov ecx, 255
        mov r12, qword[rbp - 88]
        and r12d, ecx
        mov edi, dword[rbp - 92]
        mov esi, eax
        mov edx, r12d
        call _ZL8img_lerpjjj
        mov dword[rbp - 88], eax
        mov rdi, r15
        mov esi, r13d
        mov edx, r14d
        call _ZL9img_pixelPK12libimg_imagejj
        mov r13d, eax
        mov rdi, r15
        mov esi, ebx
        mov edx, r14d
        call _ZL9img_pixelPK12libimg_imagejj
        mov edi, r13d
        mov esi, eax
        mov edx, r12d
        call _ZL8img_lerpjjj
        mov rdx, qword[rbp - 176]
        mov ecx, 255
        and edx, ecx
        mov edi, dword[rbp - 88]
        mov esi, eax
        call _ZL8img_lerpjjj
        mov rdi, qword[rbp - 104]
        mov r14, qword[rbp - 184]
        mov esi, r14d
        mov rbx, qword[rbp - 160]
        mov edx, ebx
        mov ecx, eax
        call _ZL9img_storeP12libimg_imagejjj
        inc r14
        mov rcx, qword[rbp - 192]
        add rcx, qword[rbp - 152]
        jmp cmm_LBB48_10
cmm_LBB48_16:
        inc rbx
        jmp cmm_LBB48_8
cmm_LBB48_17:
        lea rax, [cmm_L_str_31]
        jmp cmm_LBB48_19
cmm_LBB48_18:
        lea rax, [cmm_L_str_32]
cmm_LBB48_19:
        mov qword[message], rax
cmm_LBB48_20:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB48_21:
        mov rax, qword[main_image+72]
        test rax, rax
        je cmm_LBB48_23
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB48_23:
        mov rsi, qword[rbp - 104]
        mov qword[main_image+72], rsi
        lea rdi, [main_image]
        push 80
        pop rcx
        rep movsb
        and dword[scroll_y], 0
        and dword[scroll_x], 0
        jmp cmm_LBB48_20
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
        cmp edi, 10
        je cmm_LBB49_6
        mov r12d, edi
        cmp edi, 1
        je cmm_LBB49_52
        mov rdi, qword[main_image+72]
        test rdi, rdi
        je cmm_LBB49_46
        lea eax, [r12 - 11]
        cmp eax, 3
        ja cmm_LBB49_7
        mov dword[active_tool], r12d
        cmp r12d, 14
        jne cmm_LBB49_46
cmm_LBB49_5:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z20set_text_scale_editsv
cmm_LBB49_6:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z10event_openv
cmm_LBB49_7:
        lea eax, [r12 - 15]
        cmp eax, 1
        ja cmm_LBB49_9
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
cmm_LBB49_9:
        lea eax, [r12 - 17]
        cmp eax, 1
        ja cmm_LBB49_15
        mov eax, dword[rdi + 32]
        cmp eax, 7
        mov qword[rbp - 64], rdi
        je cmm_LBB49_24
        cmp eax, 3
        je cmm_LBB49_22
        cmp eax, 6
        je cmm_LBB49_23
        cmp eax, 2
        jne cmm_LBB49_44
        push 3
        jmp cmm_LBB49_25
cmm_LBB49_15:
        cmp r12d, 41
        jl cmm_LBB49_18
        add r12d, -40
        lea rdi, [main_image]
        mov esi, r12d
        call _ZN12libimg_image12convert_intoEj
        test al, al
        jne cmm_LBB49_46
        lea rax, [cmm_L_str_34]
        jmp cmm_LBB49_45
cmm_LBB49_18:
        cmp r12d, 19
        jne cmm_LBB49_20
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z11event_scalev
cmm_LBB49_20:
        lea eax, [r12 - 20]
        cmp eax, 2
        ja cmm_LBB49_47
        mov dword[saving_type], r12d
        jmp cmm_LBB49_46
cmm_LBB49_22:
        push 4
        jmp cmm_LBB49_25
cmm_LBB49_23:
        mov eax, dword[rdi + 8]
        add eax, 7
        shr eax, 3
        imul eax, dword[rdi + 4]
        mov bl, 1
        jmp cmm_LBB49_27
cmm_LBB49_24:
        push 1
cmm_LBB49_25:
        pop rax
        imul eax, dword[rdi + 4]
        imul eax, dword[rdi + 8]
        xor ebx, ebx
cmm_LBB49_27:
        mov r14d, eax
        mov rdi, r14
        call _ZL16cmm_try_allocatem
        test rax, rax
        mov rdx, qword[rbp - 64]
        je cmm_LBB49_44
        test bl, bl
        je cmm_LBB49_32
        xor ecx, ecx
cmm_LBB49_30:
        cmp r14, rcx
        je cmm_LBB49_32
        mov byte[rax + rcx], 0
        inc rcx
        jmp cmm_LBB49_30
cmm_LBB49_32:
        mov qword[rbp - 72], r14
        push 80
        pop rcx
        lea r8, [rbp - 160]
        mov rdi, r8
        mov rsi, rdx
        rep movsb
        mov ecx, dword[rdx + 8]
        mov dword[r8 + 4], ecx
        mov ebx, dword[rdx + 4]
        mov dword[r8 + 8], ebx
        mov qword[rbp - 80], rax
        mov qword[r8 + 40], rax
        xor r13d, r13d
        mov dword[rbp - 44], ebx
        mov dword[rbp - 48], ecx
        mov eax, ecx
cmm_LBB49_33:
        cmp r13d, eax
        jae cmm_LBB49_41
        mov eax, r13d
        not eax
        mov dword[rbp - 52], eax
        xor r15d, r15d
cmm_LBB49_35:
        cmp r15d, ebx
        jae cmm_LBB49_40
        mov r14, r12
        cmp r12d, 17
        jne cmm_LBB49_38
        mov eax, r15d
        not eax
        add ebx, eax
        mov r12d, r13d
        jmp cmm_LBB49_39
cmm_LBB49_38:
        mov r12d, dword[rdx + 8]
        add r12d, dword[rbp - 52]
        mov ebx, r15d
cmm_LBB49_39:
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
        jmp cmm_LBB49_35
cmm_LBB49_40:
        inc r13d
        mov eax, dword[rdx + 8]
        jmp cmm_LBB49_33
cmm_LBB49_41:
        mov rdi, qword[rdx + 40]
        mov r14, qword[rbp - 80]
        mov rsi, r14
        mov rbx, rdx
        mov rdx, qword[rbp - 72]
        call _ZL6memmovmmj
        mov eax, dword[rbp - 48]
        mov dword[rbx + 4], eax
        mov eax, dword[rbp - 44]
        mov dword[rbx + 8], eax
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
        mov rsi, qword[main_image+72]
        test rsi, rsi
        je cmm_LBB49_43
        lea rdi, [main_image]
        push 80
        pop rcx
        rep movsb
cmm_LBB49_43:
        and dword[scroll_y], 0
        and dword[scroll_x], 0
        cmp dword[active_tool], 14
        je cmm_LBB49_5
        jmp cmm_LBB49_46
cmm_LBB49_44:
        lea rax, [cmm_L_str_33]
cmm_LBB49_45:
        mov qword[message], rax
cmm_LBB49_46:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB49_47:
        cmp r12d, 23
        jne cmm_LBB49_49
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z10event_savev
cmm_LBB49_49:
        cmp dword[active_tool], 14
        jne cmm_LBB49_46
        lea rdi, [keep_ratio]
        mov esi, r12d
        call _ZN8checkbox5clickEj
        test al, al
        je cmm_LBB49_46
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z12adjust_ratiov
cmm_LBB49_52:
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
        mov eax, dword[rdi + 32]
        cmp eax, 7
        ja cmm_LBB51_13
        mov ecx, 204
        bt ecx, eax
        jae cmm_LBB51_13
        mov rbx, rdi
        xor r14d, r14d
        mov dword[rbp - 44], esi
cmm_LBB51_3:
        cmp r14d, dword[rbx + 8]
        jae cmm_LBB51_13
        mov ecx, r14d
        not ecx
        mov dword[rbp - 48], ecx
        xor r12d, r12d
        push -1
        pop rcx
cmm_LBB51_5:
        mov r13d, dword[rbx + 4]
        cmp r12d, r13d
        jae cmm_LBB51_6
        add r13d, ecx
        cmp esi, 2
        cmovb r13d, r12d
        mov r15d, r14d
        test sil, 1
        je cmm_LBB51_9
        mov r15d, dword[rbx + 8]
        add r15d, dword[rbp - 48]
        cmp r15d, r14d
        jb cmm_LBB51_12
cmm_LBB51_9:
        cmp r15d, r14d
        jne cmm_LBB51_11
        cmp r13d, r12d
        jbe cmm_LBB51_12
cmm_LBB51_11:
        mov rdi, rbx
        mov esi, r12d
        mov edx, r14d
        mov dword[rbp - 56], ecx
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
        mov ecx, dword[rbp - 56]
        mov esi, dword[rbp - 44]
cmm_LBB51_12:
        inc r12d
        dec ecx
        jmp cmm_LBB51_5
cmm_LBB51_6:
        inc r14d
        jmp cmm_LBB51_3
cmm_LBB51_13:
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
        mov rcx, rax
        shr rcx, 32
        mov byte[_ZL12key_scancode], cl
        cmp cl, 1
        je cmm_LBB52_69
        bt rax, 42
        movzx eax, cl
        jb cmm_LBB52_8
        mov edx, dword[active_tool]
cmm_LBB52_3:
        cmp edx, 14
        jne cmm_LBB52_11
        mov r14d, dword[edit_w+56]
        mov edx, dword[edit_h+56]
        mov esi, edx
        or esi, r14d
        test sil, 2
        je cmm_LBB52_13
        cmp cl, 28
        je cmm_LBB52_28
        cmp eax, 15
        jne cmm_LBB52_29
        xor r14d, 2
        mov dword[edit_w+56], r14d
        xor edx, 2
        mov dword[edit_h+56], edx
        jmp cmm_LBB52_60
cmm_LBB52_8:
        cmp cl, 31
        je cmm_LBB52_18
        cmp eax, 24
        jne cmm_LBB52_19
        push 10
        jmp cmm_LBB52_44
cmm_LBB52_11:
        cmp cl, 28
        setne sil
        cmp edx, 11
        setne dl
        or dl, sil
        jne cmm_LBB52_13
        push 23
        jmp cmm_LBB52_44
cmm_LBB52_13:
        cmp cl, 80
        je cmm_LBB52_27
        cmp eax, 75
        je cmm_LBB52_25
        cmp eax, 77
        je cmm_LBB52_26
        cmp eax, 72
        jne cmm_LBB52_60
        add dword[scroll_y], -25
        jmp cmm_LBB52_60
cmm_LBB52_18:
        push 11
        jmp cmm_LBB52_44
cmm_LBB52_19:
        mov edx, dword[active_tool]
        cmp edx, 13
        jne cmm_LBB52_3
        cmp cl, 19
        je cmm_LBB52_43
        cmp eax, 47
        je cmm_LBB52_41
        cmp eax, 38
        je cmm_LBB52_42
        cmp eax, 35
        jne cmm_LBB52_60
        push 15
        jmp cmm_LBB52_44
cmm_LBB52_25:
        add dword[scroll_x], -25
        jmp cmm_LBB52_60
cmm_LBB52_26:
        add dword[scroll_x], 25
        jmp cmm_LBB52_60
cmm_LBB52_27:
        add dword[scroll_y], 25
        jmp cmm_LBB52_60
cmm_LBB52_28:
        push 19
        jmp cmm_LBB52_44
cmm_LBB52_29:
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
        jne cmm_LBB52_58
        test r14b, 2
        mov rdx, rdi
        cmove rdx, rsi
        mov rdx, qword[rdx + 40]
        test rdx, rdx
        je cmm_LBB52_58
        test r14b, 2
        cmove rdi, rsi
        mov esi, dword[rdi + 56]
        mov edi, esi
        and edi, 2050
        cmp edi, 2
        jne cmm_LBB52_58
        mov dil, byte[_ZL12key_scancode]
        lea r8d, [rdi - 45]
        cmp r8b, 1
        ja cmm_LBB52_46
        test sil, 4
        je cmm_LBB52_59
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
        je cmm_LBB52_59
        test r14b, 2
        lea rsi, [edit_h+60]
        lea rdi, [edit_w+60]
        cmove rdi, rsi
        mov esi, dword[rdi]
        lea r8, [edit_h+32]
        lea rdi, [edit_w+32]
        cmove rdi, r8
        cmp esi, ecx
        jb cmm_LBB52_59
        cmp eax, esi
        ja cmm_LBB52_59
        cmp esi, dword[rdi]
        ja cmm_LBB52_59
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
        jne cmm_LBB52_59
        cmp byte[_ZL12key_scancode], 45
        jne cmm_LBB52_59
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        call qword[_ZL7cmm_box+24]
        jmp cmm_LBB52_59
cmm_LBB52_41:
        push 16
        jmp cmm_LBB52_44
cmm_LBB52_42:
        push 17
        jmp cmm_LBB52_44
cmm_LBB52_43:
        push 18
cmm_LBB52_44:
        pop rdi
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z7commandi
cmm_LBB52_46:
        cmp dil, 47
        jne cmm_LBB52_58
        lea rdi, [rbp - 64]
        call cmm_clip_count
        test rax, rax
        jle cmm_LBB52_59
        mov r13, rax
        sub r13d, 1
        jb cmm_LBB52_59
        mov rcx, qword[rbp - 64]
        lea r8, [rbp - 48]
        mov edi, r13d
        xor esi, esi
        xor edx, edx
        call cmm_clip_read
        mov r12, rax
        add rax, -8388609
        cmp rax, -8388608
        jb cmm_LBB52_59
        cmp r12, 196605
        ja cmm_LBB52_59
        cmp dword[rbp - 48], 0
        jne cmm_LBB52_59
        lea rdi, [r12 + 13]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB52_59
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
        jne cmm_LBB52_68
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
        jne cmm_LBB52_56
        mov eax, dword[rbp - 44]
        mov dword[r14 + 8], eax
cmm_LBB52_56:
        mov byte[r14 + r12 + 12], 0
        mov ecx, dword[r14]
        mov eax, ecx
        add eax, -12
        je cmm_LBB52_61
        add ecx, -13
        cmp byte[r15 + rcx], 0
        cmove eax, ecx
        jmp cmm_LBB52_62
cmm_LBB52_58:
        movzx r8d, cl
        movzx ecx, byte[_ZL12key_scancode]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdi, rbx
        mov edx, eax
        call qword[_ZL7cmm_box+32]
cmm_LBB52_59:
        call _Z12adjust_ratiov
cmm_LBB52_60:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB52_61:
        xor eax, eax
cmm_LBB52_62:
        mov r12d, eax
        test eax, eax
        je cmm_LBB52_66
        mov eax, dword[r14 + 8]
        mov dword[rbp - 52], eax
        cmp eax, 1
        je cmm_LBB52_66
        mov rdi, r12
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB52_68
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
cmm_LBB52_66:
        test r12, r12
        jle cmm_LBB52_68
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        mov rdi, rbx
        mov rdx, r15
        mov ecx, r12d
        call qword[_ZL7cmm_box+24]
cmm_LBB52_68:
        mov eax, dword[r14 - 16]
        lea rcx, [_ZL8cmm_bins]
        mov rdx, qword[rcx + 8*rax]
        mov qword[r14], rdx
        mov qword[rcx + 8*rax], r14
        jmp cmm_LBB52_59
cmm_LBB52_69:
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
        je cmm_LBB53_1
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
        jmp cmm_LBB53_3
cmm_LBB53_1:
        mov edx, dword[drag_offset]
cmm_LBB53_3:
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
        jne cmm_LBB54_2
        lea rdi, [edit_w]
        call _ZL14edit_box_mousem
        lea rdi, [edit_h]
        call _ZL14edit_box_mousem
cmm_LBB54_2:
        mov eax, dword[_ZL5mouse.19]
        mov ecx, dword[_ZL5mouse.13]
        mov edx, eax
        or edx, ecx
        je cmm_LBB54_4
        imul ecx, ecx, 25
        add dword[scroll_x], ecx
        imul eax, eax, 25
        add dword[scroll_y], eax
        call _Z11draw_canvasv
cmm_LBB54_4:
        cmp dword[_ZL5mouse.7], 0
        je cmm_LBB54_15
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
        jne cmm_LBB54_10
        mov esi, dword[_ZL5mouse.1]
        mov edi, dword[canvas_h]
        lea r8d, [rdi + 42]
        cmp esi, r8d
        jl cmm_LBB54_10
        add edi, 57
        cmp esi, edi
        jge cmm_LBB54_10
        cmp dword[main_image+4], ecx
        jle cmm_LBB54_10
        mov dword[drag_axis], 1
cmm_LBB54_10:
        cmp eax, edx
        jl cmm_LBB54_15
        add ecx, 178
        cmp eax, ecx
        setl cl
        mov eax, dword[_ZL5mouse.1]
        cmp eax, 42
        setge dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB54_15
        mov ecx, dword[canvas_h]
        lea edx, [rcx + 42]
        cmp eax, edx
        jge cmm_LBB54_15
        cmp dword[main_image+8], ecx
        jle cmm_LBB54_15
        mov dword[drag_axis], 2
cmm_LBB54_15:
        cmp dword[_ZL5mouse.14], 0
        je cmm_LBB54_16
        mov eax, dword[drag_axis]
        cmp eax, 1
        jne cmm_LBB54_20
        mov ecx, dword[main_image+4]
        mov edx, dword[canvas_w]
        cmp ecx, edx
        jle cmm_LBB54_25
        mov edi, dword[scroll_x]
        mov esi, -163
        add esi, dword[_ZL5mouse.0]
        call _Z10move_thumbiiii
        mov dword[scroll_x], eax
        mov eax, dword[drag_axis]
cmm_LBB54_20:
        cmp eax, 2
        jne cmm_LBB54_23
        mov ecx, dword[main_image+8]
        mov edx, dword[canvas_h]
        cmp ecx, edx
        jle cmm_LBB54_25
        mov edi, dword[scroll_y]
        mov esi, dword[_ZL5mouse.1]
        add esi, -42
        call _Z10move_thumbiiii
        mov dword[scroll_y], eax
        mov eax, dword[drag_axis]
cmm_LBB54_23:
        test eax, eax
        je cmm_LBB54_24
cmm_LBB54_25:
        pop rbp
        jmp _Z11draw_canvasv
cmm_LBB54_16:
        and dword[drag_axis], 0
cmm_LBB54_24:
        pop rbp
        ret
_ZL13cmm_mouse_getv:
        cmp byte[_ZL17cmm_pending_mouse], 1
        jne cmm_LBB55_2
        mov byte[_ZL17cmm_pending_mouse], 0
        ret
cmm_LBB55_2:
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
        je cmm_LBB55_4
        mov byte[_ZL5mouse.10], 0
        mov cl, 1
        jmp cmm_LBB55_8
cmm_LBB55_4:
        xor edx, r15d
        xor edi, r12d
        or edi, edx
        setne cl
        test esi, esi
        je cmm_LBB55_6
        test cl, cl
        je cmm_LBB55_6
        mov byte[_ZL5mouse.10], 1
        xor ecx, ecx
        jmp cmm_LBB55_8
cmm_LBB55_6:
        mov cl, byte[_ZL5mouse.10]
        xor cl, 1
cmm_LBB55_8:
        mov byte[_ZL5mouse.12], 0
        test eax, eax
        je cmm_LBB55_16
        test cl, 1
        je cmm_LBB55_16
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
        jne cmm_LBB55_15
        cmp r15d, dword[_ZL5mouse.16]
        jne cmm_LBB55_15
        cmp r12d, dword[_ZL5mouse.17]
        sete dl
        test rax, rax
        setg sil
        and sil, dl
        cmp sil, 1
        jne cmm_LBB55_15
        mov rdx, r14
        sub rdx, qword[_ZL5mouse.18]
        cmp rdx, rax
        ja cmm_LBB55_15
        mov byte[_ZL5mouse.12], 1
cmm_LBB55_15:
        mov qword[_ZL5mouse.18], r14
        mov dword[_ZL5mouse.16], r15d
        mov dword[_ZL5mouse.17], r12d
        cmp byte[_ZL5mouse.12], 0
        mov eax, 0
        cmovne ecx, eax
        mov dword[_ZL5mouse.15], ecx
        mov eax, dword[_ZL5mouse.8]
cmm_LBB55_16:
        test eax, eax
        je cmm_LBB55_18
        mov byte[_ZL5mouse.10], 0
cmm_LBB55_18:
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
        je cmm_LBB57_5
        xor eax, eax
        lea rcx, [_ZL5param]
cmm_LBB57_2:
        cmp eax, 4095
        je cmm_LBB57_3
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB57_4
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB57_2
cmm_LBB57_3:
        mov eax, 4095
cmm_LBB57_4:
        mov byte[rax + rcx], 0
cmm_LBB57_5:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call _ZL12cmm_load_boxi
        call _ZL13cmm_load_proci
        call _ZL15OpenDialog_initm
        lea rbx, [icons18]
        lea r14, [cmm_L_str_35]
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
        je cmm_LBB57_7
        lea rdi, [_ZL5param]
        call _Z10open_imagePKc
cmm_LBB57_7:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB57_8
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB57_14
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB57_14:
        mov byte[_ZL17cmm_pending_mouse], 0
        mov r12d, dword[_ZL5mouse.14]
        xor eax, eax
        cmp r12d, 1
        setae al
        lea r15, [2*rax - 1]
cmm_LBB57_15:
        mov esi, 33557023
        push 15
        pop rdi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test r12d, r12d
        je cmm_LBB57_22
        test rax, rax
        jne cmm_LBB57_22
        mov ebx, dword[_ZL5mouse.0]
        mov r13d, dword[_ZL5mouse.1]
        mov r14d, dword[_ZL5mouse.14]
        mov byte[_ZL17cmm_pending_mouse], 0
        call _ZL13cmm_mouse_getv
        cmp ebx, dword[_ZL5mouse.0]
        jne cmm_LBB57_21
        cmp r13d, dword[_ZL5mouse.1]
        jne cmm_LBB57_21
        mov eax, dword[_ZL5mouse.2]
        mov ecx, eax
        and ecx, 7
        cmp r14d, ecx
        jne cmm_LBB57_21
        and eax, 1792
        je cmm_LBB57_15
cmm_LBB57_21:
        mov byte[_ZL17cmm_pending_mouse], 1
        push 2
        pop rax
cmm_LBB57_26:
        mov rcx, rax
        or rcx, 2
        test eax, 67108868
        cmove rcx, rax
        mov eax, ecx
        and eax, 514
        cmp eax, 512
        jne cmm_LBB57_28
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
cmm_LBB57_38:
        mov byte[_ZL17cmm_pending_mouse], 1
        call _Z7pointerv
        jmp cmm_LBB57_7
cmm_LBB57_8:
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
cmm_LBB57_9:
        call _Z11draw_windowv
        jmp cmm_LBB57_7
cmm_LBB57_28:
        bt ecx, 11
        jb cmm_LBB57_9
        test cl, 2
        jne cmm_LBB57_30
        test cl, 8
        jne cmm_LBB57_37
        test cl, 1
        je cmm_LBB57_7
        call _Z8keyboardv
        jmp cmm_LBB57_9
cmm_LBB57_22:
        test rax, rax
        js cmm_LBB57_43
        push 1
        pop rdi
        test al, 16
        jne cmm_LBB57_40
        bt eax, 25
        jae cmm_LBB57_26
        and dword[_ZL5mouse.2], 0
        and dword[_ZL5mouse.15], 0
        mov byte[_ZL5mouse.10], 0
        and dword[_ZL5mouse.14], 0
        jmp cmm_LBB57_26
cmm_LBB57_30:
        call _ZL13cmm_mouse_getv
        test byte[_ZL5mouse.2+1], 1
        lea rdi, [_ZL11cmm_buttons]
        je cmm_LBB57_38
        mov ecx, dword[_ZL9cmm_count]
        mov eax, dword[_ZL5mouse.0]
        mov edx, dword[_ZL5mouse.1]
        imul rcx, rcx, 20
cmm_LBB57_32:
        test rcx, rcx
        je cmm_LBB57_38
        mov esi, eax
        sub esi, dword[rcx + rdi - 20]
        cmp esi, dword[rcx + rdi - 12]
        jae cmm_LBB57_35
        mov esi, edx
        sub esi, dword[rcx + rdi - 16]
        cmp esi, dword[rcx + rdi - 8]
        jb cmm_LBB57_39
cmm_LBB57_35:
        add rcx, -20
        jmp cmm_LBB57_32
cmm_LBB57_37:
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
        jmp cmm_LBB57_38
cmm_LBB57_39:
        movzx edi, word[rcx + rdi - 4]
cmm_LBB57_40:
        call _Z7commandi
        jmp cmm_LBB57_9
cmm_LBB57_43:
        call _ZL11ExitProcessv
_ZL12cmm_load_boxi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_box], 0
        jne cmm_LBB58_10
        lea rdx, [cmm_L_str_36]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB58_12
        mov rbx, rax
        lea rcx, [cmm_L_str_37]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB58_11
        mov qword[_ZL7cmm_box+8], rax
        lea rcx, [cmm_L_str_38]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB58_11
        mov qword[_ZL7cmm_box+16], rax
        lea rcx, [cmm_L_str_39]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB58_11
        mov qword[_ZL7cmm_box+24], rax
        lea rcx, [cmm_L_str_40]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB58_11
        mov qword[_ZL7cmm_box+32], rax
        lea rcx, [cmm_L_str_41]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB58_11
        mov qword[_ZL7cmm_box+40], rax
        lea rsi, [cmm_L_str_42]
        lea rdx, [_ZL7cmm_box+48]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB58_11
        lea rsi, [cmm_L_str_43]
        lea rdx, [_ZL7cmm_box+56]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB58_11
        mov qword[_ZL7cmm_box], rbx
cmm_LBB58_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB58_11:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB58_12:
        call _ZL11ExitProcessv
_ZL13cmm_load_proci:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov bl, 1
        cmp qword[_ZL8cmm_proc], 0
        je cmm_LBB59_1
cmm_LBB59_7:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB59_1:
        lea rdx, [cmm_L_str_44]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB59_2
        mov r14, rax
        lea rcx, [cmm_L_str_45]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB59_5
        mov qword[_ZL8cmm_proc+8], rax
        lea rcx, [cmm_L_str_46]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB59_5
        mov qword[_ZL8cmm_proc+16], rax
        mov qword[_ZL8cmm_proc], r14
        jmp cmm_LBB59_7
cmm_LBB59_5:
        xor ebx, ebx
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        jmp cmm_LBB59_7
cmm_LBB59_2:
        xor ebx, ebx
        jmp cmm_LBB59_7
_ZL9img_storeP12libimg_imagejjj:
        mov r9d, dword[rdi + 32]
        cmp r9d, 2
        je cmm_LBB60_4
        cmp r9d, 3
        jne cmm_LBB60_5
        push 4
        jmp cmm_LBB60_3
cmm_LBB60_4:
        push 3
cmm_LBB60_3:
        pop r10
        jmp cmm_LBB60_6
cmm_LBB60_5:
        xor r10d, r10d
        cmp r9d, 7
        sete r10b
cmm_LBB60_6:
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
        jne cmm_LBB60_9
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
        jne cmm_LBB60_11
        mov cx, 3
        xor edx, edx
        div cx
        mov byte[rbx], al
        jmp cmm_LBB60_12
cmm_LBB60_9:
        mov byte[rbx], cl
        mov byte[rbx + 1], ch
        mov eax, ecx
        shr eax, 16
        mov byte[rbx + 2], al
        cmp r10d, 4
        jne cmm_LBB60_12
        shr ecx, 24
        mov byte[rbx + 3], cl
        jmp cmm_LBB60_12
cmm_LBB60_11:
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
cmm_LBB60_12:
        pop rbx
        pop rbp
        ret
_ZL9img_pixelPK12libimg_imagejj:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 32]
        cmp ecx, 2
        je cmm_LBB61_4
        cmp ecx, 3
        jne cmm_LBB61_5
        push 4
        jmp cmm_LBB61_3
cmm_LBB61_4:
        push 3
cmm_LBB61_3:
        pop r8
        jmp cmm_LBB61_6
cmm_LBB61_5:
        xor r8d, r8d
        cmp ecx, 7
        sete r8b
cmm_LBB61_6:
        mov r9d, dword[rdi + 4]
        mov eax, r9d
        imul eax, edx
        add eax, esi
        imul eax, r8d
        add rax, qword[rdi + 40]
        cmp ecx, 6
        jne cmm_LBB61_8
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
        jmp cmm_LBB61_14
cmm_LBB61_8:
        cmp r8d, 4
        je cmm_LBB61_11
        cmp r8d, 1
        jne cmm_LBB61_12
        movzx eax, byte[rax]
        imul eax, eax, 65793
        jmp cmm_LBB61_13
cmm_LBB61_11:
        mov eax, dword[rax]
        jmp cmm_LBB61_14
cmm_LBB61_12:
        movzx ecx, word[rax + 1]
        shl ecx, 8
        movzx eax, byte[rax]
        or eax, ecx
cmm_LBB61_13:
        or eax, -16777216
cmm_LBB61_14:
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
        jne cmm_LBB62_14
        mov r14d, esi
        cmp ebx, 6
        je cmm_LBB62_8
        mov r13d, r14d
        imul r13d, r15d
        cmp ebx, 3
        je cmm_LBB62_5
        cmp ebx, 2
        jne cmm_LBB62_9
        push 3
        jmp cmm_LBB62_6
cmm_LBB62_5:
        push 4
cmm_LBB62_6:
        pop rax
        imul r13, rax
        xor edx, edx
        jmp cmm_LBB62_10
cmm_LBB62_8:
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
        jmp cmm_LBB62_10
cmm_LBB62_9:
        cmp ebx, 7
        setne al
        test r13d, r13d
        sete cl
        xor edx, edx
        or cl, al
        jne cmm_LBB62_14
cmm_LBB62_10:
        mov qword[rbp - 48], rdx
        lea r12, [r13 + 80]
        mov rdi, r12
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB62_14
        xor ecx, ecx
        mov rdx, qword[rbp - 48]
cmm_LBB62_12:
        cmp r12, rcx
        je cmm_LBB62_15
        mov byte[rax + rcx], 0
        inc rcx
        jmp cmm_LBB62_12
cmm_LBB62_14:
        xor eax, eax
        jmp cmm_LBB62_18
cmm_LBB62_15:
        mov dword[rax + 4], r15d
        mov dword[rax + 8], r14d
        mov dword[rax + 32], ebx
        lea rcx, [rax + 80]
        mov qword[rax + 40], rcx
        test dl, dl
        je cmm_LBB62_17
        add rcx, r13
        add rcx, -8
        mov qword[rax + 48], rcx
        or dword[rax + r13 + 76], -1
cmm_LBB62_17:
        mov qword[rax + 72], rax
cmm_LBB62_18:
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
cmm_LBB63_1:
        cmp rcx, rdi
        jae cmm_LBB63_4
        cmp ebx, 22
        je cmm_LBB63_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB63_1
cmm_LBB63_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB63_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB63_11
cmm_LBB63_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB63_7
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
        js cmm_LBB63_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB63_10
cmm_LBB63_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB63_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB63_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB63_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB63_11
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
        jle cmm_LBB64_2
        add eax, r9d
        mov dword[rdi], eax
        add dword[rsi], r9d
        mov eax, ecx
        sub eax, r9d
        mov dword[rdx], eax
cmm_LBB64_2:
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
        jne cmm_LBB65_14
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
cmm_LBB65_2:
        mov rcx, qword[rbp - 80]
        movzx ecx, byte[rcx]
        test rcx, rcx
        je cmm_LBB65_14
        cmp dword[rbp - 44], eax
        jge cmm_LBB65_14
        mov r14, rcx
        cmp dword[rbp - 60], 0
        je cmm_LBB65_6
        mov edi, dword[rbp - 44]
        mov esi, dword[rbp - 52]
        mov edx, dword[rbp - 48]
        mov ecx, dword[rbp - 56]
        mov r8d, dword[rbp + 16]
        call _ZL7DrawBariiiij
cmm_LBB65_6:
        inc qword[rbp - 80]
        imul r14, qword[rbp - 88]
        add r14, qword[rbp - 96]
        mov qword[rbp - 104], r14
        xor ecx, ecx
cmm_LBB65_7:
        cmp rcx, qword[rbp - 88]
        je cmm_LBB65_15
        mov rax, qword[rbp - 104]
        movzx r15d, byte[rax + rcx]
        mov r14d, ebx
        mov qword[rbp - 112], rcx
        imul r14d, ecx
        add r14d, dword[rbp - 52]
        xor r12d, r12d
        mov r13d, dword[rbp - 44]
cmm_LBB65_9:
        cmp dword[rbp - 68], r12d
        je cmm_LBB65_10
        bt r15d, r12d
        jae cmm_LBB65_13
        mov edi, r13d
        mov esi, r14d
        mov edx, ebx
        mov ecx, ebx
        mov r8d, dword[rbp - 64]
        call _ZL7DrawBariiiij
cmm_LBB65_13:
        inc r12d
        add r13d, ebx
        jmp cmm_LBB65_9
cmm_LBB65_10:
        mov rcx, qword[rbp - 112]
        inc rcx
        jmp cmm_LBB65_7
cmm_LBB65_15:
        mov eax, dword[rbp - 48]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB65_2
cmm_LBB65_14:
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
        je cmm_LBB67_31
        cmp dword[o_dialog], 2
        ja cmm_LBB67_31
        cmp byte[_ZL8cmm_proc+9376], 0
        jne cmm_LBB67_31
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        call _ZL13cmm_load_proci
        test al, al
        je cmm_LBB67_30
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
        je cmm_LBB67_30
        lea rdi, [_ZL8cmm_proc+32]
        call qword[_ZL8cmm_proc+8]
        cmp dword[_ZL8cmm_proc+36], 2
        je cmm_LBB67_30
        test bl, bl
        je cmm_LBB67_25
        mov rsi, qword[o_dialog+32]
        test rsi, rsi
        je cmm_LBB67_9
        mov rdx, qword[o_dialog+40]
        lea rdi, [_ZL8cmm_proc+4136]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB67_30
cmm_LBB67_9:
        mov rax, qword[o_dialog+96]
        test rax, rax
        je cmm_LBB67_14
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
cmm_LBB67_11:
        lea r8, [rdx + rsi]
        cmp r8, -1
        je cmm_LBB67_30
        mov r8b, byte[rax + rsi + 1]
        mov byte[rsi + rdi + 8233], r8b
        inc rsi
        test r8b, r8b
        jne cmm_LBB67_11
        cmp rsi, rcx
        jae cmm_LBB67_30
cmm_LBB67_14:
        mov rax, qword[o_dialog+112]
        cmp dword[_ZL8cmm_proc+32], 0
        sete cl
        test rax, rax
        setne dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB67_24
        mov ecx, dword[rax]
        test ecx, ecx
        je cmm_LBB67_24
        lea edx, [rcx - 95]
        cmp edx, -90
        jb cmm_LBB67_30
        lea edx, [rcx - 5]
        cmp byte[rax + rdx + 4], 0
        jne cmm_LBB67_30
        mov rsi, rax
        add rsi, 4
        add ecx, -4
        push 1
        pop rdx
cmm_LBB67_19:
        cmp rcx, 2
        jb cmm_LBB67_23
        cmp byte[rax + rcx + 2], 0
        jne cmm_LBB67_22
        dec rcx
        jmp cmm_LBB67_19
cmm_LBB67_22:
        mov edx, ecx
cmm_LBB67_23:
        mov dword[_ZL8cmm_proc+9280], edx
        lea r14, [_ZL8cmm_proc+9280]
        lea rdi, [_ZL8cmm_proc+9284]
        call _ZL6memmovmmj
        mov qword[_ZL8cmm_proc+9264], r14
cmm_LBB67_24:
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
        jne cmm_LBB67_30
cmm_LBB67_25:
        mov rdi, qword[o_dialog+80]
        mov rsi, qword[o_dialog+88]
        lea rdx, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB67_30
        mov r14, qword[o_dialog+32]
        mov rsi, qword[o_dialog+40]
        lea rdx, [_ZL8cmm_proc+4136]
        mov rdi, r14
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB67_30
        mov rdi, qword[o_dialog+96]
        mov rsi, qword[o_dialog+104]
        lea rdx, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB67_30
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
        je cmm_LBB67_30
        mov dword[o_dialog+72], 1
cmm_LBB67_30:
        pop rbx
        pop r14
        pop rbp
cmm_LBB67_31:
        ret
_ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer:
        mov byte[rdi], 0
        test rsi, rsi
        je cmm_LBB68_1
        push rbp
        mov rbp, rsp
        mov ecx, 4096
        cmp rdx, rcx
        cmovb rcx, rdx
        xor edx, edx
cmm_LBB68_4:
        cmp rcx, rdx
        setne al
        je cmm_LBB68_6
        mov r8b, byte[rsi + rdx]
        mov byte[rdi + rdx], r8b
        inc rdx
        test r8b, r8b
        jne cmm_LBB68_4
cmm_LBB68_6:
        pop rbp
        ret
cmm_LBB68_1:
        mov al, 1
        ret
_ZL17cmm_dialog_redrawv:
        push rbp
        mov rbp, rsp
        call qword[_ZL8cmm_proc+24]
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB69_2
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB69_2:
        pop rbp
        ret
_ZL15cmm_dialog_fits15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB70_1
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
cmm_LBB70_1:
        mov al, 1
        ret
_ZL15cmm_dialog_copy15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB71_1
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
cmm_LBB71_1:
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
cmm_LBB73_2:
        sub esi, 1
        jb cmm_LBB73_6
        movzx edx, byte[rdi]
        xor eax, edx
        mov edx, ecx
cmm_LBB73_4:
        sub edx, 1
        jb cmm_LBB73_1
        mov r8d, eax
        shr r8d, 1
        and eax, 1
        neg eax
        and eax, -306674912
        xor eax, r8d
        jmp cmm_LBB73_4
cmm_LBB73_1:
        inc rdi
        jmp cmm_LBB73_2
cmm_LBB73_6:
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
cmm_LBB74_1:
        cmp ecx, eax
        ja cmm_LBB74_2
        imul ecx, ecx, 10
        jmp cmm_LBB74_1
cmm_LBB74_2:
        push rbp
        mov rbp, rsp
cmm_LBB74_3:
        test ecx, ecx
        je cmm_LBB74_5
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
        jmp cmm_LBB74_3
cmm_LBB74_5:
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
cmm_LBB75_1:
        cmp ecx, 32
        jae cmm_LBB75_2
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
        jmp cmm_LBB75_1
cmm_LBB75_2:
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
        jle cmm_LBB76_2
        mov qword[rbx], rax
cmm_LBB76_2:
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
_ZL6img_bePKh:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        bswap eax
        pop rbp
        ret
_ZL10img_numberRPKhS0_:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
cmm_LBB79_1:
        cmp rcx, rsi
        je cmm_LBB79_2
        movzx eax, byte[rcx]
        lea edx, [rax - 9]
        cmp edx, 5
        jb cmm_LBB79_13
        cmp eax, 32
        je cmm_LBB79_13
        cmp eax, 35
        jne cmm_LBB79_2
cmm_LBB79_9:
        cmp rcx, rsi
        je cmm_LBB79_1
        movzx eax, byte[rcx]
        cmp eax, 10
        je cmm_LBB79_1
        cmp eax, 13
        je cmm_LBB79_1
        inc rcx
        mov qword[rdi], rcx
        jmp cmm_LBB79_9
cmm_LBB79_13:
        inc rcx
        mov qword[rdi], rcx
        jmp cmm_LBB79_1
cmm_LBB79_2:
        xor eax, eax
        xor edx, edx
cmm_LBB79_3:
        cmp rcx, rsi
        je cmm_LBB79_17
        movzx r8d, byte[rcx]
        lea r9d, [r8 - 48]
        cmp r9b, 9
        ja cmm_LBB79_14
        imul edx, edx, 10
        lea r8, [rcx + 1]
        mov qword[rdi], r8
        movzx ecx, byte[rcx]
        add edx, ecx
        add edx, -48
        mov rcx, r8
        cmp edx, 65535
        jbe cmm_LBB79_3
        jmp cmm_LBB79_17
cmm_LBB79_14:
        cmp r8d, 32
        ja cmm_LBB79_17
        mov esi, r8d
        mov r8, 4294983168
        bt r8, rsi
        jae cmm_LBB79_17
        inc rcx
        mov qword[rdi], rcx
        mov eax, edx
cmm_LBB79_17:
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
        db 85,110,97,98,108,101,32,116,111,32,108,111,97,100,32,105,109,97,103,101,0
cmm_L_str_25:
        db 95,73,69,80,46,112,110,103,0
cmm_L_str_26:
        db 95,73,69,80,46,98,109,112,0
cmm_L_str_27:
        db 95,73,69,80,46,112,110,109,0
cmm_L_str_28:
        db 85,110,97,98,108,101,32,116,111,32,101,110,99,111,100,101,32,105,109,97,103,101,0
cmm_L_str_29:
        db 85,110,97,98,108,101,32,116,111,32,115,97,118,101,32,105,109,97,103,101,0
cmm_L_str_30:
        db 1 dup 0
cmm_L_str_31:
        db 73,110,118,97,108,105,100,32,100,105,109,101,110,115,105,111,110,115,0
cmm_L_str_32:
        db 85,110,97,98,108,101,32,116,111,32,115,99,97,108,101,32,105,109,97,103,101,0
cmm_L_str_33:
        db 85,110,97,98,108,101,32,116,111,32,114,111,116,97,116,101,32,105,109,97,103,101,0
cmm_L_str_34:
        db 85,110,97,98,108,101,32,116,111,32,99,111,110,118,101,114,116,32,105,109,97,103,101,0
cmm_L_str_35:
        db 47,115,121,115,47,105,99,111,110,115,49,56,46,112,110,103,0
        align 8
_ZZL10cmm_canvasvE6canvas:
        dq _ZL7DrawBariiiij
        dq _ZL9WriteTextiiijPKc
cmm_L_str_36:
        db 47,76,73,66,47,66,79,88,76,73,66,46,75,54,52,0
cmm_L_str_37:
        db 101,100,105,116,95,98,111,120,0
cmm_L_str_38:
        db 101,100,105,116,95,98,111,120,95,115,101,116,95,116,101,120,116,0
cmm_L_str_39:
        db 101,100,105,116,95,98,111,120,95,114,101,112,108,97,99,101,0
cmm_L_str_40:
        db 101,100,105,116,95,98,111,120,95,107,101,121,0
cmm_L_str_41:
        db 101,100,105,116,95,98,111,120,95,109,111,117,115,101,0
cmm_L_str_42:
        db 112,114,111,103,114,101,115,115,98,97,114,95,100,114,97,119,0
cmm_L_str_43:
        db 112,114,111,103,114,101,115,115,98,97,114,95,112,114,111,103,114,101,115,115,0
cmm_L_str_44:
        db 47,76,73,66,47,80,82,79,67,95,76,73,66,46,75,54,52,0
cmm_L_str_45:
        db 79,112,101,110,68,105,97,108,111,103,95,105,110,105,116,0
cmm_L_str_46:
        db 79,112,101,110,68,105,97,108,111,103,95,115,116,97,114,116,0
align 16
cmm_initial:
        align 16
        default_dir = cmm_rw + ($ - cmm_initial)
        db 47,115,121,115,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        align 4
        filter2 = cmm_rw + ($ - cmm_initial)
        dd 25
        db 66,77,80,0,80,78,71,0,80,78,77,0,80,80,77,0,80,71,77,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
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
