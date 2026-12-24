; Generated native x86-64 assembly.
_Z11AddAttachedPKc:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rsi, [cmm_L_str]
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        jne cmm_LBB0_2
        mov rdi, rbx
        call _ZL11file_existsIPKcEbT_
        lea rcx, [cmm_L_str_1]
        test al, al
        cmove rbx, rcx
cmm_LBB0_2:
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        movsxd rdx, dword[attached_count]
        xor ecx, ecx
        cmp rdx, 31
        jg cmm_LBB0_9
        lea esi, [rax - 256]
        push 1
        pop rcx
        cmp esi, -255
        jb cmm_LBB0_9
        cmp byte[rbx], 47
        jne cmm_LBB0_9
        mov esi, eax
        cmp byte[rbx + rsi - 1], 47
        je cmm_LBB0_9
        inc eax
        mov rcx, rdx
        shl rcx, 8
        xor esi, esi
        lea rdi, [attached]
cmm_LBB0_7:
        cmp rax, rsi
        je cmm_LBB0_8
        mov r8b, byte[rbx + rsi]
        lea r9, [rcx + rsi]
        mov byte[rdi + r9], r8b
        inc rsi
        jmp cmm_LBB0_7
cmm_LBB0_8:
        lea eax, [rdx + 1]
        mov dword[attached_count], eax
        xor ecx, ecx
        cmp edx, 31
        setne cl
cmm_LBB0_9:
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL15cmm_str_comparePKhS0_ji:
        push rbp
        mov rbp, rsp
        xor eax, eax
        xor ecx, ecx
cmm_LBB1_1:
        cmp ecx, -1
        je cmm_LBB1_5
        movzx r8d, byte[rdi + rcx]
        lea edx, [r8 - 65]
        lea r9d, [r8 + 32]
        cmp dl, 26
        movzx edx, r9b
        cmovae edx, r8d
        movzx r9d, byte[rsi + rcx]
        lea r8d, [r9 - 65]
        lea r10d, [r9 + 32]
        cmp r8b, 26
        movzx r8d, r10b
        cmovae r8d, r9d
        cmp dl, r8b
        jne cmm_LBB1_4
        inc rcx
        test dl, dl
        jne cmm_LBB1_1
cmm_LBB1_4:
        movzx ecx, r8b
        movzx eax, dl
        sub eax, ecx
cmm_LBB1_5:
        pop rbp
        ret
_ZL11file_existsIPKcEbT_:
        push rbp
        mov rbp, rsp
        sub rsp, 48
        mov rdx, rdi
        push 11
        pop rdi
        push 34
        pop rsi
        lea rcx, [rbp - 40]
        push 40
        pop r8
        xor r9d, r9d
        call cmm_call_at
        test eax, eax
        sete al
        add rsp, 48
        pop rbp
        ret
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB3_1
        push -1
        pop rax
cmm_LBB3_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB3_3
        jmp cmm_LBB3_4
cmm_LBB3_1:
        xor eax, eax
cmm_LBB3_4:
        pop rbp
        ret
_Z12ReadAttachedPcS_S_S_:
        push rbp
        mov rbp, rsp
        mov rdi, rsi
        pop rbp
        jmp _Z11AddAttachedPKc
_Z8ReadIconPcS_S_S_:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        movsxd r15, dword[icon_count]
        xor ecx, ecx
        cmp r15, 255
        jg cmm_LBB5_11
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call _ZL10cmm_lengthPKc
        lea edx, [rax - 32]
        push 1
        pop rcx
        cmp edx, -31
        jb cmm_LBB5_11
        mov sil, byte[r14]
        test sil, sil
        je cmm_LBB5_11
        inc r14
        xor edx, edx
cmm_LBB5_5:
        test sil, sil
        je cmm_LBB5_6
        lea edi, [rsi - 58]
        cmp dil, -10
        jb cmm_LBB5_11
        imul edi, edx, 10
        add sil, -48
        movzx edx, sil
        add edx, edi
        cmp edx, 65535
        jg cmm_LBB5_11
        mov sil, byte[r14]
        inc r14
        jmp cmm_LBB5_5
cmm_LBB5_6:
        inc eax
        mov rcx, r15
        shl rcx, 5
        xor esi, esi
        lea rdi, [icon_names]
cmm_LBB5_7:
        cmp rax, rsi
        je cmm_LBB5_8
        mov r8b, byte[rbx + rsi]
        lea r9, [rcx + rsi]
        mov byte[rdi + r9], r8b
        inc rsi
        jmp cmm_LBB5_7
cmm_LBB5_8:
        lea eax, [r15 + 1]
        mov dword[icon_count], eax
        lea rax, [icon_ids]
        mov dword[rax + 4*r15], edx
        xor ecx, ecx
        cmp r15d, 255
        setne cl
cmm_LBB5_11:
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_Z16GetAttachedItemsv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        and dword[attached_count], 0
        and dword[icon_count], 0
        and dword[first_pin], 0
        or dword[edge], -1
        lea r14, [cmm_L_str_2]
        mov rdi, r14
        call _ZL11file_existsIPKcEbT_
        lea rbx, [cmm_L_str_3]
        test al, al
        cmovne rbx, r14
        mov rdi, rbx
        call _ZL11file_existsIPKcEbT_
        test al, al
        je cmm_LBB6_2
        call _ZL12cmm_load_inib
        lea rsi, [cmm_L_str_4]
        lea rdx, [_ZL8cmm_keysIXadL_Z12ReadAttachedPcS0_S0_S0_EEEiPKcS2_S2_S2_]
        mov rdi, rbx
        call qword[_ZL7cmm_ini+56]
        call _ZL12cmm_load_inib
        lea rsi, [cmm_L_str_5]
        lea rdx, [_ZL8cmm_keysIXadL_Z8ReadIconPcS0_S0_S0_EEEiPKcS2_S2_S2_]
        mov rdi, rbx
        call qword[_ZL7cmm_ini+56]
        jmp cmm_LBB6_3
cmm_LBB6_2:
        lea rdi, [cmm_L_str_6]
        call _Z11AddAttachedPKc
        lea rdi, [cmm_L_str_7]
        call _Z11AddAttachedPKc
        lea rdi, [cmm_L_str_8]
        call _Z11AddAttachedPKc
        lea rdi, [cmm_L_str_1]
        call _Z11AddAttachedPKc
        lea rdi, [cmm_L_str_9]
        call _Z11AddAttachedPKc
cmm_LBB6_3:
        lea r14, [cmm_L_str_10]
        mov rdi, r14
        call _ZL11file_existsIPKcEbT_
        test al, al
        cmovne rbx, r14
        mov rdi, rbx
        call _ZL11file_existsIPKcEbT_
        test al, al
        je cmm_LBB6_5
        lea rdi, [rbp - 32]
        mov qword[rdi], rbx
        lea rax, [cmm_L_str_11]
        mov qword[rdi + 8], rax
        lea rsi, [cmm_L_str_12]
        push -1
        pop rdx
        call _ZNK4_ini6GetIntEPKci
        mov dword[edge], eax
cmm_LBB6_5:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZNK4_ini6GetIntEPKci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov r15, rdi
        call _ZL12cmm_load_inib
        mov rax, qword[_ZL7cmm_ini+24]
        mov rdi, qword[r15]
        mov rsi, qword[r15 + 8]
        mov rdx, r14
        mov ecx, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp rax
_Z7IconForPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov r12d, dword[icon_count]
        xor r15d, r15d
        test r12d, r12d
        cmovle r12d, r15d
        lea r14, [icon_names]
cmm_LBB8_1:
        cmp r12, r15
        je cmm_LBB8_4
        mov rdi, rbx
        mov rsi, r14
        call _ZL15cmm_str_comparePKhS0_ji
        inc r15
        add r14, 32
        test eax, eax
        jne cmm_LBB8_1
        lea rax, [icon_ids]
        mov eax, dword[rax + 4*r15 - 4]
        jmp cmm_LBB8_20
cmm_LBB8_4:
        lea rsi, [cmm_L_str_13]
        mov rdi, rbx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        je cmm_LBB8_12
        lea rsi, [cmm_L_str_14]
        mov rdi, rbx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        je cmm_LBB8_13
        lea rsi, [cmm_L_str_15]
        mov rdi, rbx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        je cmm_LBB8_14
        lea rsi, [cmm_L_str_16]
        mov rdi, rbx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        je cmm_LBB8_15
        lea rsi, [cmm_L_str_17]
        mov rdi, rbx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        je cmm_LBB8_16
        lea rsi, [cmm_L_str_18]
        mov rdi, rbx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        je cmm_LBB8_17
        lea rsi, [cmm_L_str_19]
        mov rdi, rbx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        je cmm_LBB8_18
        lea rsi, [cmm_L_str_20]
        mov rdi, rbx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        push 60
        pop rcx
        push 2
        pop rax
        cmove eax, ecx
        jmp cmm_LBB8_20
cmm_LBB8_12:
        push 49
        jmp cmm_LBB8_19
cmm_LBB8_13:
        push 1
        jmp cmm_LBB8_19
cmm_LBB8_14:
        push 9
        jmp cmm_LBB8_19
cmm_LBB8_15:
        push 65
        jmp cmm_LBB8_19
cmm_LBB8_16:
        push 31
        jmp cmm_LBB8_19
cmm_LBB8_17:
        push 52
        jmp cmm_LBB8_19
cmm_LBB8_18:
        push 4
cmm_LBB8_19:
        pop rax
cmm_LBB8_20:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_Z12DrawAttachedi:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        cmp edi, 1
        push 12
        pop rax
        mov ecx, 352
        cmove ecx, eax
        mov dword[rbp - 48], ecx
        cmp edi, 2
        push 60
        pop rax
        mov ecx, 290
        cmove ecx, eax
        mov dword[rbp - 44], ecx
        xor ebx, ebx
        lea rdx, [attached]
        or edi, 2
        mov dword[rbp - 52], edi
cmm_LBB9_1:
        cmp ebx, 5
        je cmm_LBB9_15
        movsxd rax, dword[first_pin]
        movsxd r14, ebx
        add r14, rax
        mov ecx, dword[attached_count]
        cmp r14d, ecx
        jge cmm_LBB9_16
        mov ecx, dword[rbp - 48]
        mov r12d, ecx
        cmp edi, 3
        je cmm_LBB9_5
        imul r12d, ebx, 85
        add r12d, 12
cmm_LBB9_5:
        mov ecx, dword[rbp - 44]
        mov r13d, ecx
        cmp edi, 3
        jne cmm_LBB9_7
        imul r13d, ebx, 56
        add r13d, 60
cmm_LBB9_7:
        shl r14, 8
        lea rcx, [attached]
        add r14, rcx
        shl rax, 8
        mov qword[rbp - 88], rdx
        add rax, rdx
        xor ecx, ecx
        xor edx, edx
cmm_LBB9_8:
        mov esi, edx
        mov dil, byte[rax + rcx]
        inc rcx
        cmp dil, 47
        cmove edx, ecx
        test dil, dil
        jne cmm_LBB9_8
        mov ecx, esi
        add r14, rcx
        add rax, rcx
        xor r15d, r15d
        mov qword[rbp - 64], rbx
cmm_LBB9_10:
        cmp r15, 10
        je cmm_LBB9_11
        mov cl, byte[rax + r15]
        test cl, cl
        je cmm_LBB9_12
        mov byte[rbp + r15 - 75], cl
        inc r15
        jmp cmm_LBB9_10
cmm_LBB9_11:
        push 10
        pop rax
        mov r15d, eax
cmm_LBB9_12:
        mov eax, r15d
        mov byte[rbp + rax - 75], 0
        mov edi, r12d
        mov esi, r13d
        push 83
        pop rbx
        mov edx, ebx
        push 52
        pop rcx
        mov r8d, 3289650
        call _ZL7DrawBariiiij
        mov rax, qword[rbp - 64]
        lea r8d, [rax + 1610612766]
        mov edi, r12d
        mov esi, r13d
        mov edx, ebx
        push 52
        pop rcx
        call _ZL12DefineButtoniiiijj
        lea eax, [r12 + 25]
        lea ebx, [r13 + 2]
        mov rdi, r14
        mov r14d, eax
        call _Z7IconForPKc
        mov edi, r14d
        mov dword[rbp - 56], ebx
        mov esi, ebx
        mov edx, eax
        call _ZL12draw_icon_32iijj
        test eax, eax
        jne cmm_LBB9_14
        mov edi, r14d
        mov esi, dword[rbp - 56]
        push 2
        pop rdx
        call _ZL12draw_icon_32iijj
cmm_LBB9_14:
        shl r15d, 2
        sub r12d, r15d
        add r12d, 41
        add r13d, 35
        mov edi, r12d
        mov esi, r13d
        mov edx, 16777215
        lea rcx, [rbp - 75]
        call _ZL9WriteTextiiijPKc
        mov rbx, qword[rbp - 64]
        inc ebx
        mov rdx, qword[rbp - 88]
        add rdx, 256
        mov edi, dword[rbp - 52]
        jmp cmm_LBB9_1
cmm_LBB9_15:
        mov ecx, dword[attached_count]
cmm_LBB9_16:
        cmp ecx, 5
        jle cmm_LBB9_18
        push 68
        pop rdx
        push 24
        pop rcx
        mov edi, 368
        mov esi, 345
        mov r8d, 1610612756
        call _ZL12DefineButtoniiiijj
        lea rcx, [cmm_L_str_21]
        mov edi, 378
        mov esi, 348
        mov edx, 16777215
        call _ZL9WriteTextiiijPKc
cmm_LBB9_18:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL7DrawBariiiij:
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
cmm_LBB10_1:
        mov r11, rax
        cmp rsi, rcx
        jge cmm_LBB10_5
        jmp cmm_LBB10_2
cmm_LBB10_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB10_2:
        cmp r11, rdx
        jl cmm_LBB10_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB10_1
cmm_LBB10_5:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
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
        mov eax, dword[_ZL9cmm_count]
        test r8d, r8d
        js cmm_LBB11_1
        mov r14d, ecx
        mov r13d, edx
        mov r12d, esi
        mov r15d, edi
        lea rdx, [_ZL11cmm_buttons+16]
        xor ecx, ecx
cmm_LBB11_7:
        cmp rax, rcx
        je cmm_LBB11_10
        cmp dword[rdx], ebx
        je cmm_LBB11_11
        inc rcx
        add rdx, 20
        jmp cmm_LBB11_7
cmm_LBB11_1:
        imul rax, rax, 20
        xor ecx, ecx
        lea rdx, [_ZL11cmm_buttons]
        xor esi, esi
cmm_LBB11_2:
        cmp rax, rcx
        je cmm_LBB11_17
        mov edi, dword[rcx + rdx + 16]
        xor edi, ebx
        test edi, 16777215
        je cmm_LBB11_5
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
cmm_LBB11_5:
        add rcx, 20
        jmp cmm_LBB11_2
cmm_LBB11_17:
        mov dword[_ZL9cmm_count], esi
        jmp cmm_LBB11_18
cmm_LBB11_10:
        mov ecx, eax
cmm_LBB11_11:
        cmp ecx, 512
        je cmm_LBB11_18
        cmp ecx, eax
        jne cmm_LBB11_14
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB11_14:
        mov eax, ecx
        imul rax, rax, 20
        lea rcx, [_ZL11cmm_buttons]
        mov dword[rax + rcx], r15d
        mov dword[rax + rcx + 4], r12d
        mov dword[rax + rcx + 8], r13d
        mov dword[rax + rcx + 12], r14d
        mov dword[rax + rcx + 16], ebx
        cmp ebx, 1073741823
        ja cmm_LBB11_18
        mov edi, r15d
        mov esi, r12d
        mov edx, r13d
        mov ecx, r14d
        xor r8d, r8d
        call _ZL7DrawBariiiij
        cmp ebx, 536870911
        ja cmm_LBB11_18
        lea eax, [r13 - 1]
        mov dword[rbp - 48], eax
        lea eax, [r14 - 1]
        mov dword[rbp - 44], eax
        push 1
        pop rcx
        mov edi, r15d
        mov esi, r12d
        mov edx, r13d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea ebx, [r12 + 1]
        lea ecx, [r14 - 2]
        mov edi, r15d
        mov esi, ebx
        push 1
        pop rdx
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea edi, [r15 + r13]
        dec edi
        mov esi, ebx
        push 1
        pop rbx
        mov edx, ebx
        mov ecx, dword[rbp - 44]
        mov r8d, 8421504
        call _ZL7DrawBariiiij
        lea esi, [r14 + r12]
        dec esi
        mov edi, r15d
        mov edx, dword[rbp - 48]
        mov ecx, ebx
        mov r8d, 8421504
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7DrawBariiiij
cmm_LBB11_18:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL12draw_icon_32iijj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 4096
        mov r14d, esi
        mov ebx, edi
        mov r12d, edx
        shl r12, 12
        lea rsi, [r12 + 4096]
        xor r15d, r15d
        xor edi, edi
        call cmm_icon_region
        test rax, rax
        je cmm_LBB12_9
        add rax, r12
        xor ecx, ecx
        mov edx, 3289650
cmm_LBB12_2:
        cmp rcx, 1024
        je cmm_LBB12_3
        mov esi, dword[rax + 4*rcx]
        test esi, esi
        cmove esi, edx
        mov dword[rbp + 4*rcx - 4128], esi
        inc rcx
        jmp cmm_LBB12_2
cmm_LBB12_3:
        cmp ebx, -31
        setl al
        cmp r14d, -31
        setl cl
        or cl, al
        jne cmm_LBB12_8
        mov eax, dword[frame_w]
        mov ecx, eax
        sub ecx, ebx
        setg dl
        mov esi, dword[frame_h]
        sub esi, r14d
        setg dil
        and dil, dl
        cmp dil, 1
        jne cmm_LBB12_8
        push 32
        pop rdx
        cmp ecx, edx
        cmovge ecx, edx
        cmp esi, edx
        cmovl edx, esi
        mov esi, r14d
        neg esi
        mov r8d, r14d
        sar r8d, 31
        and r8d, esi
        mov esi, ebx
        neg esi
        mov edi, ebx
        sar edi, 31
        and edi, esi
        movsxd rsi, edi
        xor edi, edi
        test ebx, ebx
        cmovle ebx, edi
        movsxd r8, r8d
        test r14d, r14d
        cmovg edi, r14d
        imul edi, eax
        add edi, ebx
        lea r9, [rbp - 4128]
        lea r10, [frame]
cmm_LBB12_6:
        cmp r8, rdx
        jge cmm_LBB12_7
        mov r11, r8
        shl r11, 7
        add r11, r9
        add r11, 2
        mov ebx, edi
        mov r14, rsi
cmm_LBB12_11:
        cmp r14, rcx
        jge cmm_LBB12_12
        movzx r15d, word[r11 + 4*r14 - 2]
        movzx r12d, byte[r11 + 4*r14]
        shl r12d, 16
        or r12d, r15d
        mov r15d, ebx
        mov dword[r10 + 4*r15], r12d
        inc r14
        inc ebx
        jmp cmm_LBB12_11
cmm_LBB12_12:
        inc r8
        add edi, eax
        jmp cmm_LBB12_6
cmm_LBB12_7:
        mov byte[_ZL9cmm_dirty], 1
cmm_LBB12_8:
        push 1
        pop r15
cmm_LBB12_9:
        mov eax, r15d
        add rsp, 4096
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 52], edx
        test rcx, rcx
        setne r8b
        mov qword[rbp - 64], rsi
        cmp esi, dword[frame_h]
        setl dl
        mov eax, dword[frame_w]
        cmp edi, eax
        setl sil
        and sil, dl
        and sil, r8b
        cmp sil, 1
        jne cmm_LBB13_12
        mov r12d, edi
        push 1
        pop r13
cmm_LBB13_2:
        movzx edx, byte[rcx]
        mov qword[rbp - 48], rdx
        test rdx, rdx
        je cmm_LBB13_12
        cmp r12d, eax
        jge cmm_LBB13_12
        mov rax, qword[rbp - 48]
        shl eax, 4
        mov qword[rbp - 48], rax
        xor edx, edx
        mov qword[rbp - 72], rcx
cmm_LBB13_5:
        cmp rdx, 16
        je cmm_LBB13_13
        mov rax, qword[rbp - 48]
        add rax, rdx
        lea rcx, [cmm_font8]
        movzx r15d, byte[rcx + rax]
        mov rax, qword[rbp - 64]
        mov qword[rbp - 80], rdx
        lea ebx, [rax + rdx]
        xor r14d, r14d
cmm_LBB13_7:
        cmp r14d, 8
        je cmm_LBB13_8
        bt r15d, r14d
        jae cmm_LBB13_11
        lea edi, [r12 + r14]
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 52]
        call _ZL7DrawBariiiij
cmm_LBB13_11:
        inc r14d
        jmp cmm_LBB13_7
cmm_LBB13_8:
        mov rdx, qword[rbp - 80]
        inc rdx
        mov rcx, qword[rbp - 72]
        jmp cmm_LBB13_5
cmm_LBB13_13:
        inc rcx
        add r12d, 8
        mov eax, dword[frame_w]
        jmp cmm_LBB13_2
cmm_LBB13_12:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z15DrawProcessIconiiPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r14d, edi
        mov rdi, rdx
        call _Z7IconForPKc
        mov r15d, eax
        shl eax, 12
        add eax, 4096
        movsxd rsi, eax
        xor edi, edi
        call cmm_icon_region
        test rax, rax
        jne cmm_LBB14_3
        mov esi, 12288
        xor edi, edi
        call cmm_icon_region
        test rax, rax
        je cmm_LBB14_13
        push 2
        pop r15
cmm_LBB14_3:
        shl r15d, 10
        movsxd rcx, r15d
        lea rax, [rax + 4*rcx]
        mov ecx, dword[frame_w]
        mov edx, dword[frame_h]
        movsxd r8, r14d
        lea rsi, [frame]
        lea rsi, [rsi + 4*r8]
        mov edi, ecx
        imul edi, ebx
        mov r8d, r8d
        xor r9d, r9d
cmm_LBB14_4:
        cmp r9, 16
        je cmm_LBB14_13
        mov r10d, edi
        lea r10, [rsi + 4*r10]
        lea r11d, [rbx + r9]
        xor r14d, r14d
cmm_LBB14_6:
        cmp r14, 16
        je cmm_LBB14_7
        mov r15d, dword[rax + 8*r14]
        test r15d, r15d
        je cmm_LBB14_12
        lea r12d, [r8 + r14]
        cmp ecx, r12d
        jbe cmm_LBB14_12
        cmp r11d, edx
        jae cmm_LBB14_12
        and r15d, 16777215
        mov dword[r10 + 4*r14], r15d
        mov byte[_ZL9cmm_dirty], 1
cmm_LBB14_12:
        inc r14
        jmp cmm_LBB14_6
cmm_LBB14_7:
        inc r9
        add rax, 256
        add edi, ecx
        jmp cmm_LBB14_4
cmm_LBB14_13:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_Z14RestartTaskbarv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 13
        pop rbx
        push 82
        pop rsi
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        push 96
        pop rsi
        push 2
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        shr rax, 63
        xor edi, edi
        mov rsi, rax
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp cmm_call
_Z14GetProcessListv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        and dword[count], 0
        call active_pid
        mov qword[current_process_id], rax
        lea rbx, [snapshot]
        xor r12d, r12d
        push 13
        pop rdi
        push 1
        pop rsi
        mov ecx, 528
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        cmp rax, 11
        push 11
        pop rdx
        cmovl rdx, rax
        lea r15, [snapshot+7]
        mov qword[rbp - 48], rdx
cmm_LBB16_1:
        cmp r12, rdx
        jge cmm_LBB16_14
        imul rax, r12, 48
        mov byte[rax + rbx + 39], 0
        mov r13, qword[rax + rbx]
        test r13, r13
        je cmm_LBB16_13
        cmp r13, qword[self]
        je cmm_LBB16_13
        add rax, rbx
        cmp dword[rax + 44], 2
        ja cmm_LBB16_13
        mov r14, r15
cmm_LBB16_6:
        movzx eax, byte[r14 + 1]
        inc r14
        cmp eax, 32
        je cmm_LBB16_6
        test eax, eax
        je cmm_LBB16_13
        cmp eax, 64
        je cmm_LBB16_13
        mov rdi, r14
        lea rsi, [cmm_L_str_22]
        call _ZL15cmm_str_comparePKhS0_ji
        mov rdx, qword[rbp - 48]
        test eax, eax
        je cmm_LBB16_13
        mov rdi, r14
        lea rsi, [cmm_L_str_23]
        call _ZL15cmm_str_comparePKhS0_ji
        mov rdx, qword[rbp - 48]
        test eax, eax
        je cmm_LBB16_13
        push 13
        pop rdi
        push 99
        pop rsi
        xor edx, edx
        mov rcx, r13
        xor r8d, r8d
        call cmm_call
        mov rdx, qword[rbp - 48]
        test rax, rax
        js cmm_LBB16_13
        movsxd rax, dword[count]
        lea ecx, [rax + 1]
        mov dword[count], ecx
        lea rcx, [proc_list]
        mov dword[rcx + 4*rax], r12d
cmm_LBB16_13:
        inc r12
        add r15, 48
        jmp cmm_LBB16_1
cmm_LBB16_14:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z12DrawSettingsv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rcx, [config]
        push 13
        pop rdi
        push 96
        pop rsi
        xor edx, edx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB17_2
        mov r13d, dword[config+4]
        lea rbx, [rbp - 48]
        mov dword[rbx], 1881157680
        mov word[rbx + 4], 120
        mov eax, dword[config+8]
        push 10
        pop r14
        xor edx, edx
        div r14d
        mov ecx, edx
        xor edx, edx
        div r14d
        or dl, 48
        mov byte[rbx], dl
        or cl, 48
        mov byte[rbx + 1], cl
        test r13b, 1
        lea rax, [cmm_L_str_26]
        lea rcx, [cmm_L_str_25]
        cmove rcx, rax
        push 14
        pop r15
        mov edi, r15d
        mov esi, r14d
        mov edx, 16777215
        call _ZL9WriteTextiiijPKc
        test r13b, 2
        lea rax, [cmm_L_str_28]
        lea rcx, [cmm_L_str_27]
        cmove rcx, rax
        push 110
        pop r12
        mov edi, r12d
        mov esi, r14d
        mov edx, 16777215
        call _ZL9WriteTextiiijPKc
        mov edi, 190
        mov esi, r14d
        mov edx, 16777215
        mov rcx, rbx
        call _ZL9WriteTextiiijPKc
        test r13b, 4
        mov edx, 10066329
        mov eax, 16777215
        cmovne edx, eax
        lea rax, [cmm_L_str_30]
        lea rcx, [cmm_L_str_29]
        cmove rcx, rax
        push 36
        pop rbx
        mov edi, r15d
        mov esi, ebx
        call _ZL9WriteTextiiijPKc
        test r13b, 8
        lea rax, [cmm_L_str_32]
        lea rcx, [cmm_L_str_31]
        cmove rcx, rax
        mov edi, r12d
        mov esi, ebx
        mov edx, 16777215
        call _ZL9WriteTextiiijPKc
        bt r13d, 8
        lea rax, [cmm_L_str_34]
        lea rcx, [cmm_L_str_33]
        cmovae rcx, rax
        mov edi, 214
        mov esi, ebx
        mov edx, 16777215
        call _ZL9WriteTextiiijPKc
        bt r13d, 9
        lea rax, [cmm_L_str_36]
        lea rcx, [cmm_L_str_35]
        cmovae rcx, rax
        mov edi, 350
        mov esi, ebx
        mov edx, 16777215
        call _ZL9WriteTextiiijPKc
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB17_2:
        lea rcx, [cmm_L_str_24]
        push 14
        pop rdi
        push 12
        pop rsi
        mov edx, 16777215
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_Z15DrawProcessListv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        and dword[_ZL9cmm_count], 0
        xor r14d, r14d
        xor edi, edi
        xor esi, esi
        mov edx, 448
        mov ecx, 376
        mov r8d, 3881787
        call _ZL7DrawBariiiij
        call _Z12DrawSettingsv
        call _Z14GetProcessListv
        mov eax, dword[edge]
        mov r15d, dword[config+4]
        and r15d, 2
        cmp eax, 4
        cmovb r15d, eax
        cmp dword[attached_count], 0
        je cmm_LBB18_2
        mov edi, r15d
        call _Z12DrawAttachedi
        cmp dword[attached_count], 0
        setne r14b
cmm_LBB18_2:
        cmp r15d, 1
        sete bl
        and bl, r14b
        push 100
        pop rax
        push 12
        pop r13
        cmovne r13d, eax
        cmp r15d, 3
        sete cl
        and cl, r14b
        mov eax, 348
        mov edx, 436
        cmovne edx, eax
        cmp r15d, 2
        push 115
        pop r12
        push 60
        pop rax
        cmovne r12d, eax
        test r14b, r14b
        cmove r12d, eax
        cmp dword[count], 0
        jne cmm_LBB18_4
        mov qword[rbp - 56], rdx
        mov edi, r13d
        or edi, 2
        mov r14d, ecx
        lea rcx, [cmm_L_str_37]
        mov esi, r12d
        mov edx, 16777215
        call _ZL9WriteTextiiijPKc
        mov rdx, qword[rbp - 56]
        mov ecx, r14d
cmm_LBB18_4:
        mov eax, edx
        sub eax, r13d
        lea esi, [rdx - 3]
        push 3
        pop rdi
        cmp r15d, edi
        cmovne esi, r13d
        mov dword[rbp - 76], esi
        test r15d, -3
        mov esi, edi
        mov dword[rbp - 80], eax
        cmove esi, eax
        mov dword[rbp - 68], esi
        push 22
        pop rax
        cmovne edi, eax
        mov dword[rbp - 72], edi
        lea eax, [r13 + 6]
        mov dword[rbp - 64], eax
        or cl, bl
        mov byte[rbp - 41], cl
        lea eax, [r13 + 30]
        mov dword[rbp - 60], eax
        add edx, -88
        mov qword[rbp - 56], rdx
        lea rcx, [proc_list]
        xor edx, edx
        mov rbx, r13
        mov dword[rbp - 84], r15d
        mov qword[rbp - 112], r13
cmm_LBB18_5:
        movsxd rax, dword[count]
        cmp rdx, rax
        jge cmm_LBB18_18
        mov qword[rbp - 96], r12
        movsxd rax, dword[rcx]
        imul rax, rax, 48
        lea rsi, [snapshot]
        lea rdi, [rsi + rax]
        mov rax, qword[rax + rsi]
        cmp rax, qword[current_process_id]
        mov qword[rbp - 128], rcx
        mov qword[rbp - 104], rdx
        mov qword[rbp - 120], rdi
        mov r13d, r15d
        jne cmm_LBB18_7
        cmp dword[rdi + 44], 2
        setne al
        mov dword[rbp - 48], eax
        jmp cmm_LBB18_9
cmm_LBB18_7:
        mov dword[rbp - 48], 0
cmm_LBB18_9:
        mov edi, ebx
        mov r12, qword[rbp - 96]
        mov esi, r12d
        mov r15d, dword[rbp - 80]
        mov edx, r15d
        push 22
        pop r14
        mov ecx, r14d
        mov r8d, 3289650
        call _ZL7DrawBariiiij
        mov rax, qword[rbp - 104]
        lea r8d, [rax + 1610612836]
        mov edi, ebx
        mov esi, r12d
        mov edx, r15d
        mov ecx, r14d
        call _ZL12DefineButtoniiiijj
        lea esi, [r12 + 19]
        test r13d, r13d
        cmovne esi, r12d
        mov r8d, 39423
        mov r13d, dword[rbp - 48]
        test r13b, r13b
        jne cmm_LBB18_11
        mov r8d, 10066329
cmm_LBB18_11:
        mov edi, dword[rbp - 76]
        mov edx, dword[rbp - 68]
        mov ecx, dword[rbp - 72]
        call _ZL7DrawBariiiij
        mov r14, qword[rbp - 120]
        lea r15, [r14 + 8]
        mov r12, qword[rbp - 96]
        lea ebx, [r12 + 3]
        mov edi, dword[rbp - 64]
        mov esi, ebx
        mov rdx, r15
        call _Z15DrawProcessIconiiPKc
        cmp byte[rbp - 41], 0
        je cmm_LBB18_13
        mov byte[r14 + 34], 0
cmm_LBB18_13:
        mov edi, dword[rbp - 60]
        mov esi, ebx
        mov edx, 16777215
        mov rcx, r15
        call _ZL9WriteTextiiijPKc
        lea rcx, [cmm_L_str_38]
        test r13b, r13b
        mov r15d, dword[rbp - 84]
        mov rdi, qword[rbp - 56]
        jne cmm_LBB18_17
        mov eax, dword[r14 + 44]
        lea rcx, [cmm_L_str_39]
        cmp eax, 2
        je cmm_LBB18_17
        lea rcx, [cmm_L_str_40]
        cmp eax, 1
        je cmm_LBB18_17
        lea rcx, [cmm_L_str_41]
cmm_LBB18_17:
        mov esi, ebx
        mov edx, 16777215
        call _ZL9WriteTextiiijPKc
        mov rdx, qword[rbp - 104]
        inc rdx
        add r12d, 23
        mov rcx, qword[rbp - 128]
        add rcx, 4
        mov rbx, qword[rbp - 112]
        jmp cmm_LBB18_5
cmm_LBB18_18:
        mov rax, qword[notice]
        test rax, rax
        lea rcx, [cmm_L_str_42]
        cmovne rcx, rax
        push 14
        pop rdi
        mov esi, 348
        mov edx, 16777215
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_Z21EventSetActiveProcessi:
        push rbp
        mov rbp, rsp
        test edi, edi
        js cmm_LBB19_6
        cmp edi, dword[count]
        jge cmm_LBB19_6
        mov eax, edi
        lea rcx, [proc_list]
        movsxd rax, dword[rcx + 4*rax]
        imul rdx, rax, 48
        lea rax, [snapshot]
        mov rcx, qword[rdx + rax]
        cmp qword[current_process_id], rcx
        jne cmm_LBB19_3
        add rax, rdx
        xor edx, edx
        cmp dword[rax + 44], 2
        sete dl
        lea rdx, [2*rdx + 2]
        jmp cmm_LBB19_5
cmm_LBB19_6:
        pop rbp
        ret
cmm_LBB19_3:
        push 4
        pop rdx
cmm_LBB19_5:
        push 13
        pop rdi
        push 99
        pop rsi
        xor r8d, r8d
        pop rbp
        jmp cmm_call
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor eax, eax
        lea rcx, [cmm_L_str_43]
cmm_LBB20_1:
        cmp rax, 7
        je cmm_LBB20_4
        mov dl, byte[rdi + rax]
        cmp dl, byte[rax + rcx]
        jne cmm_LBB20_42
        inc rax
        jmp cmm_LBB20_1
cmm_LBB20_4:
        cmp byte[rdi + 7], 0
        je cmm_LBB20_5
cmm_LBB20_42:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z14RestartTaskbarv
cmm_LBB20_5:
        push 10
        pop rdi
        push 1
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov qword[self], rax
        call _Z16GetAttachedItemsv
        push 13
        pop r13
        lea rbx, [_ZL11cmm_buttons]
        mov r14b, 1
        push 14
        pop r15
cmm_LBB20_6:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB20_7
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB20_18
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB20_18:
        xor eax, eax
        cmp dword[_ZL9cmm_count], 0
        setne al
        lea rsi, [rax + rax + 2065]
        push 15
        pop rdi
        push 50
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB20_43
        mov r12, rax
        test r12b, 16
        jne cmm_LBB20_31
        bt r12d, 11
        jb cmm_LBB20_8
        test r12b, 2
        je cmm_LBB20_28
        push 3
        pop rdi
        call cmm_read_input
        bt rax, 40
        jb cmm_LBB20_23
cmm_LBB20_28:
        test r12b, 1
        je cmm_LBB20_41
        call cmm_box_event
        mov rdx, rax
        shr rdx, 32
        movzx ecx, dl
        test al, al
        cmp dl, 63
        je cmm_LBB20_32
        cmp ecx, 1
        je cmm_LBB20_31
        jmp cmm_LBB20_41
cmm_LBB20_7:
        mov byte[_ZZL16WaitEventTimeoutlE7started], 1
        mov rdi, r13
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB20_8:
        cmp dword[cmm_frame_pixels], 168447
        jbe cmm_LBB20_43
        cmp dword[frame_w], 448
        jne cmm_LBB20_13
        cmp dword[frame_h], 376
        jne cmm_LBB20_13
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB20_13
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB20_15
cmm_LBB20_13:
        mov edx, 24641984
        mov ecx, 5898360
        mov rdi, r13
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB20_43
        mov byte[_ZL8cmm_left], r14b
        mov byte[_ZL7cmm_top], r14b
        mov dword[frame_w], 448
        mov dword[frame_h], 376
cmm_LBB20_15:
        mov rdi, r13
        push 35
        pop rsi
        lea rdx, [cmm_L_str_44]
        mov rcx, r15
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, 448
        mov ecx, 376
        mov r8d, 3881787
        call _ZL7DrawBariiiij
cmm_LBB20_41:
        call _Z15DrawProcessListv
        jmp cmm_LBB20_6
cmm_LBB20_23:
        movsx ecx, ax
        sar eax, 16
        mov edx, dword[_ZL9cmm_count]
        imul rdx, rdx, 20
cmm_LBB20_24:
        test rdx, rdx
        je cmm_LBB20_28
        mov esi, ecx
        sub esi, dword[rdx + rbx - 20]
        cmp esi, dword[rdx + rbx - 12]
        jae cmm_LBB20_27
        mov esi, eax
        sub esi, dword[rdx + rbx - 16]
        cmp esi, dword[rdx + rbx - 8]
        jb cmm_LBB20_33
cmm_LBB20_27:
        add rdx, -20
        jmp cmm_LBB20_24
cmm_LBB20_32:
        mov rdi, r13
        push 96
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        sar rax, 63
        lea rcx, [cmm_L_str_45]
        and rax, rcx
        mov qword[notice], rax
        call _Z16GetAttachedItemsv
        jmp cmm_LBB20_41
cmm_LBB20_33:
        mov eax, dword[rdx + rbx - 4]
        cmp ax, 1
        je cmm_LBB20_31
        and qword[notice], 0
        cmp ax, 20
        jne cmm_LBB20_36
        mov eax, dword[first_pin]
        add eax, 5
        cmp eax, dword[attached_count]
        mov ecx, 0
        cmovge eax, ecx
        mov dword[first_pin], eax
        jmp cmm_LBB20_41
cmm_LBB20_36:
        movzx edi, ax
        add eax, -30
        cmp ax, 4
        ja cmm_LBB20_40
        mov eax, dword[first_pin]
        add eax, edi
        add eax, -30
        cmp eax, dword[attached_count]
        jge cmm_LBB20_41
        movsxd rdx, eax
        shl rdx, 8
        lea rax, [attached]
        add rdx, rax
        push 10
        pop rdi
        push 26
        pop rsi
        lea rcx, [cmm_L_str_46]
        xor r8d, r8d
        call cmm_call
        test eax, eax
        jg cmm_LBB20_41
        lea rax, [cmm_L_str_47]
        mov qword[notice], rax
        jmp cmm_LBB20_41
cmm_LBB20_40:
        add edi, -100
        call _Z21EventSetActiveProcessi
        jmp cmm_LBB20_41
cmm_LBB20_31:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB20_43:
        call _ZL11ExitProcessv
_ZL12cmm_load_inib:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_ini], 0
        jne cmm_LBB21_11
        lea rdx, [cmm_L_str_48]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB21_16
        mov rbx, rax
        lea rcx, [cmm_L_str_49]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB21_15
        mov qword[_ZL7cmm_ini+16], rax
        lea rcx, [cmm_L_str_50]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB21_15
        mov qword[_ZL7cmm_ini+32], rax
        lea rsi, [cmm_L_str_51]
        lea rdx, [_ZL7cmm_ini+24]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB21_15
        lea rcx, [cmm_L_str_52]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB21_15
        mov qword[_ZL7cmm_ini+48], rax
        lea rsi, [cmm_L_str_53]
        lea rdx, [_ZL7cmm_ini+40]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB21_15
        lea rsi, [cmm_L_str_54]
        lea rdx, [_ZL7cmm_ini+72]
        mov rdi, rbx
        call _ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_
        test al, al
        je cmm_LBB21_15
        lea rcx, [cmm_L_str_55]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB21_15
        mov qword[_ZL7cmm_ini+56], rax
        lea rcx, [cmm_L_str_56]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB21_15
        mov qword[_ZL7cmm_ini+64], rax
        mov qword[_ZL7cmm_ini], rbx
cmm_LBB21_11:
        cmp byte[_ZL7cmm_ini+8], 0
        jne cmm_LBB21_14
        call qword[_ZL7cmm_ini+16]
        test eax, eax
        jne cmm_LBB21_16
        mov byte[_ZL7cmm_ini+8], 1
cmm_LBB21_14:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB21_15:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB21_16:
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
_ZL10cmm_importIPFiPKcS1_S1_iEEblS1_RT_:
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
        jle cmm_LBB23_2
        mov qword[rbx], rax
cmm_LBB23_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL8cmm_keysIXadL_Z12ReadAttachedPcS0_S0_S0_EEEiPKcS2_S2_S2_:
        push rbp
        mov rbp, rsp
        mov rdi, rdx
        pop rbp
        jmp _Z11AddAttachedPKc
_ZL8cmm_keysIXadL_Z8ReadIconPcS0_S0_S0_EEEiPKcS2_S2_S2_:
        push rbp
        mov rbp, rsp
        mov rdi, rcx
        mov rsi, rdx
        pop rbp
        jmp _Z8ReadIconPcS_S_S_
cmm_L_str:
        db 47,115,121,115,47,109,101,100,105,97,47,112,105,120,105,101,47,112,105,120,105,101,0
cmm_L_str_1:
        db 47,83,89,83,47,77,69,68,73,65,47,80,73,88,73,69,0
cmm_L_str_2:
        db 47,83,89,83,47,83,69,84,84,73,78,71,83,47,65,80,80,73,67,79,78,83,46,73,78,73,0
cmm_L_str_3:
        db 47,83,69,84,84,73,78,71,83,47,65,80,80,73,67,79,78,83,46,73,78,73,0
cmm_L_str_4:
        db 97,116,116,97,99,104,101,100,0
cmm_L_str_5:
        db 105,99,111,110,115,0
cmm_L_str_6:
        db 47,83,89,83,47,64,77,69,78,85,0
cmm_L_str_7:
        db 47,83,89,83,47,70,105,108,101,32,77,97,110,97,103,101,114,115,47,69,111,108,105,116,101,0
cmm_L_str_8:
        db 47,83,89,83,47,84,73,78,89,80,65,68,0
cmm_L_str_9:
        db 47,83,89,83,47,78,69,84,87,79,82,75,47,87,69,66,86,73,69,87,0
cmm_L_str_10:
        db 47,83,89,83,47,65,80,80,73,67,79,78,83,46,73,78,73,0
cmm_L_str_11:
        db 116,97,115,107,98,97,114,0
cmm_L_str_12:
        db 97,116,116,97,99,104,101,109,101,110,116,0
cmm_L_str_13:
        db 64,109,101,110,117,0
cmm_L_str_14:
        db 101,111,108,105,116,101,0
cmm_L_str_15:
        db 116,105,110,121,112,97,100,0
cmm_L_str_16:
        db 112,105,120,105,101,0
cmm_L_str_17:
        db 119,101,98,118,105,101,119,0
cmm_L_str_18:
        db 99,97,108,101,110,100,97,114,0
cmm_L_str_19:
        db 99,97,108,99,0
cmm_L_str_20:
        db 99,112,117,0
cmm_L_str_21:
        db 77,111,114,101,32,62,0
cmm_L_str_22:
        db 73,68,76,69,0
cmm_L_str_23:
        db 79,83,0
cmm_L_str_24:
        db 67,97,110,110,111,116,32,114,101,97,100,32,116,97,115,107,98,97,114,32,115,101,116,116,105,110,103,115,0
cmm_L__const__Z12DrawSettingsv_height:
        db 48,48,32,112,120,0
cmm_L_str_25:
        db 69,110,97,98,108,101,100,0
cmm_L_str_26:
        db 68,105,115,97,98,108,101,100,0
cmm_L_str_27:
        db 84,111,112,0
cmm_L_str_28:
        db 66,111,116,116,111,109,0
cmm_L_str_29:
        db 77,101,110,117,32,111,110,0
cmm_L_str_30:
        db 77,101,110,117,32,111,102,102,0
cmm_L_str_31:
        db 67,108,111,99,107,32,111,110,0
cmm_L_str_32:
        db 67,108,111,99,107,32,111,102,102,0
cmm_L_str_33:
        db 76,97,110,103,117,97,103,101,32,111,110,0
cmm_L_str_34:
        db 76,97,110,103,117,97,103,101,32,111,102,102,0
cmm_L_str_35:
        db 67,80,85,32,111,110,0
cmm_L_str_36:
        db 67,80,85,32,111,102,102,0
cmm_L_str_37:
        db 78,111,32,111,116,104,101,114,32,119,105,110,100,111,119,115,0
cmm_L_str_38:
        db 65,99,116,105,118,101,0
cmm_L_str_39:
        db 77,105,110,105,109,105,122,101,100,0
cmm_L_str_40:
        db 77,97,120,105,109,105,122,101,100,0
cmm_L_str_41:
        db 79,112,101,110,0
cmm_L_str_42:
        db 67,108,105,99,107,32,116,111,32,102,111,99,117,115,47,109,105,110,105,109,105,122,101,32,32,32,70,53,32,114,101,108,111,97,100,115,32,73,78,73,0
cmm_L_str_43:
        db 47,115,116,97,116,117,115,0
cmm_L_str_44:
        db 84,97,115,107,98,97,114,32,115,116,97,116,117,115,0
cmm_L_str_45:
        db 84,97,115,107,98,97,114,32,73,78,73,32,114,101,108,111,97,100,32,102,97,105,108,101,100,0
cmm_L_str_46:
        db 1 dup 0
cmm_L_str_47:
        db 67,97,110,110,111,116,32,108,97,117,110,99,104,32,115,104,111,114,116,99,117,116,0
cmm_L_str_48:
        db 47,76,73,66,47,76,73,66,73,78,73,46,75,54,52,0
cmm_L_str_49:
        db 108,105,98,95,105,110,105,116,0
cmm_L_str_50:
        db 105,110,105,95,103,101,116,95,115,116,114,0
cmm_L_str_51:
        db 105,110,105,95,103,101,116,95,105,110,116,0
cmm_L_str_52:
        db 105,110,105,95,115,101,116,95,115,116,114,0
cmm_L_str_53:
        db 105,110,105,95,115,101,116,95,105,110,116,0
cmm_L_str_54:
        db 105,110,105,95,103,101,116,95,99,111,108,111,114,0
cmm_L_str_55:
        db 105,110,105,95,101,110,117,109,95,107,101,121,115,0
cmm_L_str_56:
        db 105,110,105,95,101,110,117,109,95,115,101,99,116,105,111,110,115,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
config:
        rb 24
        align 16
snapshot:
        rb 528
        align 16
proc_list:
        rb 44
        align 4
count:
        dd 0
        align 8
current_process_id:
        dq 0
        align 8
self:
        dq 0
        align 16
attached:
        rb 8192
        align 16
icon_names:
        rb 8192
        align 16
icon_ids:
        rb 1024
        align 4
icon_count:
        dd 0
        align 4
attached_count:
        dd 0
        align 4
first_pin:
        dd 0
        align 4
edge:
        dd 0
        align 8
notice:
        dq 0
        align 4
_ZL9cmm_count:
        rb 4
        align 8
_ZL7cmm_ini:
        rb 80
        align 4
_ZL9cmm_dirty:
        rb 1
        align 16
_ZL11cmm_buttons:
        rb 10240
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
        align 4
_ZL8cmm_left:
        rb 1
        align 4
_ZL7cmm_top:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
