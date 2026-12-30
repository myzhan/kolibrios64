; Generated native x86-64 assembly.
_Z13load_settingsv:
        push rbp
        mov rbp, rsp
        lea rdi, [cmm_L_str]
        mov qword[_ZL8ini_path], rdi
        lea rsi, [data]
        mov edx, 65536
        call load_bounded
        mov dword[bytes], eax
        cmp eax, -3
        jne cmm_LBB0_2
        lea rdi, [cmm_L_str_1]
        mov qword[_ZL8ini_path], rdi
        lea rsi, [data]
        mov edx, 65536
        call load_bounded
        mov rcx, rax
        xor eax, eax
        cmp ecx, -3
        cmovne eax, ecx
        mov dword[bytes], eax
cmm_LBB0_2:
        not eax
        shr eax, 31
        pop rbp
        ret
_Z3getPKcS0_Pci:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov r9d, ecx
        mov rbx, rdx
        mov ecx, dword[bytes]
        test ecx, ecx
        js cmm_LBB1_2
        lea rdx, [data]
        mov r8, rbx
        call get_setting
        test eax, eax
        jne cmm_LBB1_3
cmm_LBB1_2:
        mov byte[rbx], 0
cmm_LBB1_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z3putPKcS0_S0_:
        push rbp
        mov rbp, rsp
        mov r8, rdx
        mov rdx, rsi
        mov rsi, rdi
        mov ecx, dword[bytes]
        lea rdi, [data]
        mov r9d, 65536
        call ini_store
        mov dword[bytes], eax
        not eax
        shr eax, 31
        pop rbp
        ret
_Z6commitv:
        push rbp
        mov rbp, rsp
        mov rdx, qword[_ZL8ini_path]
        movsxd r8, dword[bytes]
        lea rcx, [data]
        push 11
        pop rdi
        xor esi, esi
        call cmm_call
        xor ecx, ecx
        test rax, rax
        sete cl
        mov eax, ecx
        pop rbp
        ret
_Z5savedv:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 152
        push 13
        pop rdi
        push 29
        pop rsi
        lea rbx, [rbp - 160]
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp dword[rbx + 12], 2
        lea rcx, [cmm_L_str_2]
        lea rdx, [cmm_L_str_3]
        cmovne rcx, rdx
        test rax, rax
        cmovne rcx, rdx
        mov qword[notice], rcx
        add rsp, 152
        pop rbx
        pop rbp
        ret
_Z14GetIniSettingsv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        call _Z13load_settingsv
        lea rbx, [_ZL5style]
        lea rsi, [cmm_L_str_4]
        lea rdx, [default_skin]
        mov rdi, rbx
        mov ecx, 4096
        call _Z3getPKcS0_Pci
        lea rsi, [cmm_L_str_5]
        lea rdx, [default_wallp]
        mov rdi, rbx
        mov ecx, 4096
        call _Z3getPKcS0_Pci
        lea rsi, [cmm_L_str_6]
        lea rdx, [previous_skin]
        mov rdi, rbx
        mov ecx, 4096
        call _Z3getPKcS0_Pci
        lea rsi, [cmm_L_str_7]
        lea rdx, [previous_wallp]
        mov rdi, rbx
        mov ecx, 4096
        call _Z3getPKcS0_Pci
        lea r14, [_ZL13saver_section]
        lea rsi, [cmm_L_str_8]
        lea rdx, [ss_available]
        mov rdi, r14
        mov ecx, 4097
        call _Z3getPKcS0_Pci
        lea rsi, [cmm_L_str_9]
        lea rdx, [previous_ss]
        mov rdi, r14
        mov ecx, 4096
        call _Z3getPKcS0_Pci
        lea rsi, [cmm_L_str_10]
        lea rbx, [rbp - 28]
        push 12
        pop rcx
        mov rdi, r14
        mov rdx, rbx
        call _Z3getPKcS0_Pci
        and dword[minutes], 0
        xor eax, eax
cmm_LBB5_1:
        mov cl, byte[rbx]
        test cl, cl
        je cmm_LBB5_6
        cmp cl, 48
        jl cmm_LBB5_8
        cmp cl, 57
        ja cmm_LBB5_8
        cmp eax, 90
        jg cmm_LBB5_8
        imul edx, eax, 10
        add cl, -48
        movzx eax, cl
        add eax, edx
        mov dword[minutes], eax
        inc rbx
        jmp cmm_LBB5_1
cmm_LBB5_6:
        test eax, eax
        je cmm_LBB5_8
        cmp eax, 91
        jl cmm_LBB5_9
cmm_LBB5_8:
        mov dword[minutes], 10
cmm_LBB5_9:
        cmp byte[ss_available], 0
        jne cmm_LBB5_11
        lea rdi, [ss_available]
        lea rdx, [cmm_L_str_11]
        push -1
        pop r8
        mov esi, 4097
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
cmm_LBB5_11:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
_ZL16cmm_string_write9CmmOutputmbm:
        xor eax, eax
        test rdx, rdx
        je cmm_LBB6_18
        test rsi, rsi
        je cmm_LBB6_18
        xor eax, eax
        test cl, cl
        je cmm_LBB6_6
cmm_LBB6_3:
        cmp rsi, rax
        je cmm_LBB6_17
        cmp byte[rdi + rax], 0
        je cmm_LBB6_6
        inc rax
        jmp cmm_LBB6_3
cmm_LBB6_6:
        push rbp
        mov rbp, rsp
        sub rsi, rax
        cmp rsi, r8
        cmovb r8, rsi
        xor ecx, ecx
cmm_LBB6_7:
        cmp r8, rcx
        je cmm_LBB6_11
        cmp byte[rdx + rcx], 0
        je cmm_LBB6_10
        inc rcx
        jmp cmm_LBB6_7
cmm_LBB6_10:
        mov r8, rcx
cmm_LBB6_11:
        cmp r8, rsi
        jne cmm_LBB6_13
        xor eax, eax
        jmp cmm_LBB6_23
cmm_LBB6_13:
        add rax, rdi
        mov ecx, r8d
        cmp rax, rdx
        jbe cmm_LBB6_19
        mov rsi, rcx
cmm_LBB6_15:
        sub rsi, 1
        jb cmm_LBB6_22
        mov dil, byte[rdx + rcx - 1]
        mov byte[rax + rcx - 1], dil
        mov rcx, rsi
        jmp cmm_LBB6_15
cmm_LBB6_17:
        xor eax, eax
cmm_LBB6_18:
        ret
cmm_LBB6_19:
        xor esi, esi
cmm_LBB6_20:
        cmp rcx, rsi
        je cmm_LBB6_22
        mov dil, byte[rdx + rsi]
        mov byte[rax + rsi], dil
        inc rsi
        jmp cmm_LBB6_20
cmm_LBB6_22:
        mov byte[r8 + rax], 0
        mov al, 1
cmm_LBB6_23:
        pop rbp
        ret
_Z28add_filesnames_into_the_listv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 8216
        lea rbx, [folder_path]
        push 4
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB7_48
        mov r14, rax
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        dec eax
        cmp byte[rax + rbx], 47
        je cmm_LBB7_3
        lea rdx, [rbp - 4160]
        mov byte[rdx], 47
        lea rdi, [folder_path]
        push 1
        pop rcx
        push 1
        pop r8
        mov esi, 4096
        call _ZL16cmm_string_write9CmmOutputmbm
cmm_LBB7_3:
        lea r15, [record]
        push 13
        pop rbx
        lea r12, [rbp - 8256]
cmm_LBB7_4:
        cmp dword[list+8], 511
        ja cmm_LBB7_33
        mov r8d, 1024
        mov rdi, rbx
        push 105
        pop rsi
        mov rdx, r14
        mov rcx, r15
        call cmm_call
        cmp rax, 1024
        jne cmm_LBB7_33
        test byte[record], 16
        jne cmm_LBB7_4
        cmp byte[record+32], 0
        lea r13, [record+32]
        jne cmm_LBB7_11
        xor ecx, ecx
        push -11
        pop rax
cmm_LBB7_9:
        movsxd rsi, ecx
        test rax, rax
        je cmm_LBB7_10
        mov dl, byte[rax + r15 + 27]
        cmp dl, 32
        je cmm_LBB7_19
        cmp rax, -3
        jne cmm_LBB7_18
        lea ecx, [rsi + 1]
        mov byte[rbp + rsi - 57], 46
cmm_LBB7_18:
        movsxd rsi, ecx
        inc ecx
        mov byte[rbp + rsi - 57], dl
cmm_LBB7_19:
        inc rax
        jmp cmm_LBB7_9
cmm_LBB7_10:
        mov byte[rbp + rsi - 57], 0
        lea r13, [rbp - 57]
cmm_LBB7_11:
        mov rdi, r13
        push 46
        pop rsi
        call _ZL11cmm_strrchrPKhh
        test eax, eax
        je cmm_LBB7_4
        mov edx, eax
        add rdx, r13
        mov esi, 4096
        mov rdi, r12
        xor ecx, ecx
        push -1
        pop r8
        call _ZL16cmm_string_write9CmmOutputmbm
        mov rax, r12
cmm_LBB7_13:
        mov cl, byte[rax]
        test cl, cl
        je cmm_LBB7_20
        lea edx, [rcx - 65]
        lea esi, [rcx + 32]
        cmp dl, 26
        movzx ecx, cl
        movzx edx, sil
        cmovae edx, ecx
        mov byte[rax], dl
        inc rax
        jmp cmm_LBB7_13
cmm_LBB7_20:
        cmp dword[tabs], 0
        je cmm_LBB7_21
        mov rdi, r12
        lea rsi, [cmm_L_str_13]
        call _ZL9cmm_equalPKcS0_
        test al, al
        jne cmm_LBB7_23
        mov rdi, r12
        lea rsi, [cmm_L_str_14]
        call _ZL9cmm_equalPKcS0_
        test al, al
        jne cmm_LBB7_23
        mov rdi, r12
        lea rsi, [cmm_L_str_15]
        call _ZL9cmm_equalPKcS0_
        test al, al
        jne cmm_LBB7_23
        mov rdi, r12
        lea rsi, [cmm_L_str_16]
        call _ZL9cmm_equalPKcS0_
        test al, al
        jne cmm_LBB7_23
        mov rdi, r12
        lea rsi, [cmm_L_str_17]
        call _ZL9cmm_equalPKcS0_
        test al, al
        jne cmm_LBB7_23
        mov rdi, r12
        lea rsi, [cmm_L_str_18]
        call _ZL9cmm_equalPKcS0_
        test al, al
        jne cmm_LBB7_23
        mov rdi, r12
        lea rsi, [cmm_L_str_19]
        call _ZL9cmm_equalPKcS0_
        test al, al
        jne cmm_LBB7_23
        mov rdi, r12
        lea rsi, [cmm_L_str_20]
        jmp cmm_LBB7_22
cmm_LBB7_21:
        mov rdi, r12
        lea rsi, [cmm_L_str_12]
cmm_LBB7_22:
        call _ZL9cmm_equalPKcS0_
        test al, al
        je cmm_LBB7_4
cmm_LBB7_23:
        mov esi, 4096
        lea rdi, [rbp - 4160]
        lea rdx, [folder_path]
        xor ecx, ecx
        mov r15, r14
        mov r14, r12
        mov r12, rbx
        push -1
        pop rbx
        mov r8, rbx
        call _ZL16cmm_string_write9CmmOutputmbm
        mov esi, 4096
        lea rdi, [rbp - 4160]
        mov rdx, r13
        push 1
        pop rcx
        mov r8, rbx
        mov rbx, r12
        mov r12, r14
        mov r14, r15
        lea r15, [record]
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB7_4
        lea rdi, [list]
        lea rsi, [rbp - 4160]
        call _ZN10collection3addEPKc
        jmp cmm_LBB7_4
cmm_LBB7_33:
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov ebx, dword[list+8]
        lea r13d, [rbx - 1]
cmm_LBB7_34:
        cmp r13d, 2
        jb cmm_LBB7_48
        shr r13d, 1
        push 1
        pop rax
        mov r14d, r13d
cmm_LBB7_37:
        inc r14d
        cmp r14d, ebx
        jae cmm_LBB7_34
        mov dword[rbp - 44], eax
        mov r15d, eax
cmm_LBB7_39:
        lea r12d, [r15 + r13]
        cmp r12d, r13d
        jbe cmm_LBB7_36
        cmp ebx, r15d
        jbe cmm_LBB7_41
        mov rax, qword[list]
        mov ecx, r15d
        mov rdi, qword[rax + 8*rcx]
        jmp cmm_LBB7_43
cmm_LBB7_41:
        xor edi, edi
cmm_LBB7_43:
        cmp ebx, r12d
        jbe cmm_LBB7_44
        mov rax, qword[list]
        mov ecx, r12d
        mov rsi, qword[rax + 8*rcx]
        jmp cmm_LBB7_46
cmm_LBB7_44:
        xor esi, esi
cmm_LBB7_46:
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        jle cmm_LBB7_36
        lea rdi, [list]
        mov esi, r15d
        mov edx, r12d
        call _ZN9CmmVectorIPcE4swapEjj
        mov ebx, dword[list+8]
        sub r15d, r13d
        jmp cmm_LBB7_39
cmm_LBB7_36:
        mov eax, dword[rbp - 44]
        inc eax
        jmp cmm_LBB7_37
cmm_LBB7_48:
        add rsp, 8216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL11cmm_strrchrPKhh:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
        xor eax, eax
cmm_LBB8_1:
        mov dl, byte[rdi + rcx]
        inc rcx
        cmp dl, sil
        cmove eax, ecx
        test dl, dl
        jne cmm_LBB8_1
        pop rbp
        ret
_ZL9cmm_equalPKcS0_:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB9_8
        test rsi, rsi
        je cmm_LBB9_8
        xor ecx, ecx
cmm_LBB9_3:
        movzx eax, byte[rdi + rcx]
        mov dl, byte[rsi + rcx]
        test eax, eax
        je cmm_LBB9_6
        cmp al, dl
        jne cmm_LBB9_6
        inc rcx
        jmp cmm_LBB9_3
cmm_LBB9_8:
        xor eax, eax
        test rdi, rdi
        setne al
        cmp rsi, 1
        adc eax, -1
        jmp cmm_LBB9_7
cmm_LBB9_6:
        movzx ecx, dl
        sub eax, ecx
cmm_LBB9_7:
        test eax, eax
        sete al
        pop rbp
        ret
_ZL15cmm_str_comparePKhS0_ji:
        push rbp
        mov rbp, rsp
        xor eax, eax
        xor ecx, ecx
cmm_LBB10_1:
        cmp ecx, -1
        je cmm_LBB10_5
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
        jne cmm_LBB10_4
        inc rcx
        test dl, dl
        jne cmm_LBB10_1
cmm_LBB10_4:
        movzx ecx, r8b
        movzx eax, dl
        sub eax, ecx
cmm_LBB10_5:
        pop rbp
        ret
        align 2, 0x90
_ZN9CmmVectorIPcE4swapEjj:
        mov eax, dword[rdi + 8]
        cmp eax, esi
        jbe cmm_LBB11_3
        cmp eax, edx
        jbe cmm_LBB11_3
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        mov ecx, esi
        mov rsi, qword[rax + 8*rcx]
        mov edx, edx
        mov r8, qword[rax + 8*rdx]
        mov qword[rax + 8*rcx], r8
        mov rax, qword[rdi]
        mov qword[rax + 8*rdx], rsi
        pop rbp
cmm_LBB11_3:
        ret
_Z16RestoreSelectionm:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov r14d, dword[list+8]
        mov r15, qword[list]
        xor r12d, r12d
cmm_LBB12_1:
        cmp r14, r12
        je cmm_LBB12_5
        mov rdi, qword[r15 + 8*r12]
        mov rsi, rbx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        jne cmm_LBB12_4
        mov dword[select_list], r12d
cmm_LBB12_4:
        inc r12
        jmp cmm_LBB12_1
cmm_LBB12_5:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_Z8Open_Dirv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        cmp dword[tabs], 0
        je cmm_LBB13_1
        cmp byte[default_wallp], 47
        lea rax, [default_wallp]
        lea rsi, [cmm_L_str_22]
        cmove rsi, rax
        lea rdi, [list]
        call _ZN10collection3addEPKc
        cmp byte[previous_wallp], 92
        jne cmm_LBB13_3
        lea rbx, [previous_wallp]
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        cmp eax, 4
        jb cmm_LBB13_6
        mov al, byte[previous_wallp+1]
        and al, -33
        xor ecx, ecx
        cmp al, 84
        sete cl
        mov dword[mode], ecx
        lea rbx, [previous_wallp+4]
        jmp cmm_LBB13_6
cmm_LBB13_1:
        cmp byte[default_skin], 47
        lea rax, [default_skin]
        lea rsi, [cmm_L_str_21]
        cmove rsi, rax
        lea rdi, [list]
        call _ZN10collection3addEPKc
        lea rbx, [previous_skin]
        jmp cmm_LBB13_6
cmm_LBB13_3:
        lea rbx, [previous_wallp]
cmm_LBB13_6:
        cmp byte[folder_path], 0
        je cmm_LBB13_8
        call _Z28add_filesnames_into_the_listv
cmm_LBB13_8:
        mov eax, dword[list+8]
        mov dword[listed_count], eax
        mov rdi, rbx
        call _Z16RestoreSelectionm
        cmp byte[rbx], 47
        jne cmm_LBB13_15
        cmp dword[select_list], 0
        jne cmm_LBB13_15
        mov r14d, dword[list+8]
        test r14d, r14d
        je cmm_LBB13_11
        mov rax, qword[list]
        mov rdi, qword[rax]
        jmp cmm_LBB13_13
cmm_LBB13_11:
        xor edi, edi
cmm_LBB13_13:
        mov rsi, rbx
        call _ZL15cmm_str_comparePKhS0_ji
        cmp r14d, 511
        ja cmm_LBB13_15
        test eax, eax
        je cmm_LBB13_15
        mov dword[select_list], r14d
        lea rdi, [list]
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp _ZN10collection3addEPKc
cmm_LBB13_15:
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN10collection3addEPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rsi
        mov rbx, rdi
        xor r15d, r15d
cmm_LBB14_1:
        cmp byte[r14 + r15], 0
        lea r15, [r15 + 1]
        jne cmm_LBB14_1
        mov rdi, r15
        call _ZL12cmm_allocatem
        mov r12, rax
        xor eax, eax
cmm_LBB14_3:
        cmp r15, rax
        je cmm_LBB14_5
        mov cl, byte[r14 + rax]
        mov byte[r12 + rax], cl
        inc rax
        jmp cmm_LBB14_3
cmm_LBB14_5:
        mov rdi, rbx
        mov rsi, r12
        call _ZN9CmmVectorIPcE3addES0_
        mov rax, r12
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_Z7previewv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea r12, [thumbnail]
        xor r13d, r13d
        lea rbx, [scan]
        push 126
        pop r15
        mov r14d, 240
cmm_LBB15_1:
        cmp r13, 180
        je cmm_LBB15_7
        imul eax, r13d, 768
        xor edx, edx
        mov ecx, 180
        div ecx
        mov r8d, 4096
        push 13
        pop rdi
        mov rsi, r15
        mov rdx, rbx
        mov rcx, rax
        call cmm_call
        test rax, rax
        js cmm_LBB15_7
        mov rsi, r12
        xor ecx, ecx
cmm_LBB15_4:
        cmp rcx, 245760
        je cmm_LBB15_5
        mov eax, ecx
        xor edx, edx
        div r14d
        mov eax, dword[rbx + 4*rax]
        mov dword[rsi], eax
        add rcx, 1024
        add rsi, 4
        jmp cmm_LBB15_4
cmm_LBB15_5:
        inc r13
        add r12, 960
        jmp cmm_LBB15_1
cmm_LBB15_7:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z18EventTabSkinsClickv:
        push rbp
        mov rbp, rsp
        lea rdi, [folder_path]
        lea rdx, [cmm_L_str_23]
        push -1
        pop r8
        mov esi, 4096
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        pop rbp
        jmp _Z8Open_Dirv
_Z24EventTabWallpappersClickv:
        push rbp
        mov rbp, rsp
        cmp byte[opendir_path], 0
        lea rax, [opendir_path]
        lea rdx, [cmm_L_str_24]
        cmovne rdx, rax
        lea rdi, [folder_path]
        push -1
        pop r8
        mov esi, 4096
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        call _Z8Open_Dirv
        pop rbp
        jmp _Z7previewv
_Z24EventTabScreensaverClickv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4104
        lea rdi, [list]
        lea rsi, [cmm_L_str_25]
        call _ZN10collection3addEPKc
        lea r14, [ss_available]
        push 124
        pop r15
        lea r12, [rbp - 4144]
        push -1
        pop rbx
cmm_LBB18_1:
        mov rdi, r14
        mov esi, r15d
        call _ZL11cmm_strrchrPKhh
        mov r13d, eax
        movzx eax, byte[r13 + r14]
        test eax, eax
        je cmm_LBB18_7
        cmp eax, 47
        jne cmm_LBB18_4
        mov byte[rbp - 4144], 0
        jmp cmm_LBB18_5
cmm_LBB18_4:
        mov esi, 4096
        mov rdi, r12
        lea rdx, [cmm_L_str_26]
        xor ecx, ecx
        mov r8, rbx
        call _ZL16cmm_string_write9CmmOutputmbm
cmm_LBB18_5:
        lea rdx, [r14 + r13]
        mov esi, 4096
        mov rdi, r12
        push 1
        pop rcx
        mov r8, rbx
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB18_7
        lea rdi, [list]
        mov rsi, r12
        call _ZN10collection3addEPKc
cmm_LBB18_7:
        test r13, r13
        je cmm_LBB18_9
        mov byte[r13 + r14 - 1], 0
        cmp dword[list+8], 512
        jb cmm_LBB18_1
cmm_LBB18_9:
        lea rdi, [previous_ss]
        call _Z16RestoreSelectionm
        add rsp, 4104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z9SelectTabi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        and dword[edit_focus], 0
        mov dword[tabs], edi
        lea rdi, [list]
        call _ZN10collection4dropEv
        and qword[select_list], 0
        lea rax, [cmm_L_str_25]
        mov qword[notice], rax
        call _Z14GetIniSettingsv
        cmp ebx, 2
        je cmm_LBB19_5
        cmp ebx, 1
        je cmm_LBB19_4
        test ebx, ebx
        jne cmm_LBB19_6
        call _Z18EventTabSkinsClickv
        jmp cmm_LBB19_6
cmm_LBB19_4:
        call _Z24EventTabWallpappersClickv
        jmp cmm_LBB19_6
cmm_LBB19_5:
        call _Z24EventTabScreensaverClickv
cmm_LBB19_6:
        mov eax, dword[select_list]
        cmp eax, 16
        jl cmm_LBB19_8
        add eax, -15
        mov dword[select_list+4], eax
cmm_LBB19_8:
        add rsp, 8
        pop rbx
        pop rbp
        ret
        align 2, 0x90
_ZN10collection4dropEv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        xor esi, esi
        call _ZN10collection8truncateEj
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZN9CmmVectorIPcE4dropEv
_Z22EventSelectWallpFolderv:
        push rbp
        mov rbp, rsp
        lea rdi, [opendir_path]
        call pick_folder
        test eax, eax
        je cmm_LBB21_1
        push 1
        pop rdi
        pop rbp
        jmp _Z9SelectTabi
cmm_LBB21_1:
        pop rbp
        ret
_Z10EventApplyv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4104
        mov ecx, dword[select_list]
        cmp dword[list+8], ecx
        jbe cmm_LBB22_26
        mov rdx, qword[list]
        mov rbx, qword[rdx + 8*rcx]
        lea rax, [cmm_L_str_27]
        mov qword[notice], rax
        mov eax, dword[tabs]
        test eax, eax
        jne cmm_LBB22_10
        mov r14, qword[rdx + 8*rcx]
        jmp cmm_LBB22_3
cmm_LBB22_26:
        lea rax, [cmm_L_str_27]
        mov qword[notice], rax
        mov eax, dword[tabs]
        xor ebx, ebx
        mov r14d, 0
        test eax, eax
        jne cmm_LBB22_10
cmm_LBB22_3:
        mov rdi, r14
        call install_skin
        test eax, eax
        je cmm_LBB22_5
        lea rax, [cmm_L_str_28]
        mov qword[notice], rax
        xor r15d, r15d
        jmp cmm_LBB22_25
cmm_LBB22_5:
        call _Z13load_settingsv
        test eax, eax
        je cmm_LBB22_9
        lea rdi, [_ZL5style]
        lea rsi, [cmm_L_str_6]
        mov rdx, r14
        call _Z3putPKcS0_S0_
        test eax, eax
        je cmm_LBB22_9
        call _Z6commitv
        test eax, eax
        je cmm_LBB22_9
        call _Z5savedv
        push 1
        pop r15
        jmp cmm_LBB22_25
cmm_LBB22_9:
        mov eax, dword[tabs]
cmm_LBB22_10:
        xor r15d, r15d
        cmp eax, 1
        jne cmm_LBB22_25
        lea rdx, [cmm_L_str_29]
        lea r12, [rbp - 4144]
        xor r15d, r15d
        push -1
        pop r13
        mov esi, 4096
        mov rdi, r12
        xor ecx, ecx
        mov r8, r13
        call _ZL16cmm_string_write9CmmOutputmbm
        push 1
        pop r14
        mov esi, 4096
        mov rdi, r12
        mov rdx, rbx
        mov ecx, r14d
        mov r8, r13
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB22_12
        mov eax, dword[mode]
        cmp eax, 1
        je cmm_LBB22_15
        cmp dword[select_list], 0
        jne cmm_LBB22_16
cmm_LBB22_15:
        mov byte[rbp - 4143], 116
cmm_LBB22_16:
        cmp eax, 2
        jne cmm_LBB22_20
        push 47
        pop rsi
        mov rdi, rbx
        call _ZL11cmm_strrchrPKhh
        mov eax, eax
        cmp byte[rbx + rax], 84
        jne cmm_LBB22_20
        cmp byte[rbx + rax + 1], 95
        jne cmm_LBB22_20
        mov byte[rbp - 4143], 116
cmm_LBB22_20:
        lea rdx, [cmm_L_str_31]
        xor r15d, r15d
        push 10
        pop rdi
        push 26
        pop rsi
        lea rcx, [rbp - 4144]
        xor r8d, r8d
        call cmm_call
        test eax, eax
        jle cmm_LBB22_22
        mov edi, eax
        call wait_result
        test eax, eax
        je cmm_LBB22_23
cmm_LBB22_22:
        lea rax, [cmm_L_str_32]
        mov qword[notice], rax
        jmp cmm_LBB22_24
cmm_LBB22_12:
        lea rax, [cmm_L_str_30]
        mov qword[notice], rax
        jmp cmm_LBB22_25
cmm_LBB22_23:
        call _Z5savedv
        mov r15d, r14d
cmm_LBB22_24:
        call _Z7previewv
cmm_LBB22_25:
        mov eax, r15d
        add rsp, 4104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z9CanDeletev:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        cmp dword[tabs], 2
        jne cmm_LBB23_3
        lea r14, [cmm_L_str_33]
cmm_LBB23_2:
        mov qword[notice], r14
        xor eax, eax
cmm_LBB23_17:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB23_3:
        mov eax, dword[select_list]
        mov ecx, dword[list+8]
        cmp ecx, eax
        jbe cmm_LBB23_4
        mov rdx, qword[list]
        mov rbx, qword[rdx + 8*rax]
        jmp cmm_LBB23_6
cmm_LBB23_4:
        xor ebx, ebx
cmm_LBB23_6:
        cmp byte[rbx], 48
        mov rdi, rbx
        jne cmm_LBB23_8
        xor edx, edx
        cmp byte[rbx + 1], 58
        sete dl
        lea rdi, [rbx + 2*rdx]
cmm_LBB23_8:
        lea r14, [cmm_L_str_34]
        test rax, rax
        je cmm_LBB23_2
        cmp eax, dword[listed_count]
        jge cmm_LBB23_2
        test ecx, ecx
        je cmm_LBB23_11
        mov rax, qword[list]
        mov rsi, qword[rax]
        jmp cmm_LBB23_13
cmm_LBB23_11:
        xor esi, esi
cmm_LBB23_13:
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        je cmm_LBB23_2
        lea rdx, [record]
        push 8
        pop rdi
        mov rsi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        lea r14, [cmm_L_str_35]
        test rax, rax
        js cmm_LBB23_2
        test byte[record+8], 17
        jne cmm_LBB23_2
        push 1
        pop rax
        jmp cmm_LBB23_17
_Z15EventDeleteFilev:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        and dword[confirm_delete], 0
        call _Z9CanDeletev
        test eax, eax
        je cmm_LBB24_8
        mov eax, dword[select_list]
        cmp dword[list+8], eax
        jbe cmm_LBB24_2
        mov rcx, qword[list]
        mov rbx, qword[rcx + 8*rax]
        jmp cmm_LBB24_4
cmm_LBB24_2:
        xor ebx, ebx
cmm_LBB24_4:
        mov r14, qword[select_list]
        and qword[select_list], 0
        call _Z10EventApplyv
        test eax, eax
        je cmm_LBB24_5
        push 11
        pop rdi
        push 2
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        xor r9d, r9d
        call cmm_call_at
        mov rbx, rax
        mov r14d, dword[mode]
        mov edi, dword[tabs]
        call _Z9SelectTabi
        mov dword[mode], r14d
        test ebx, ebx
        lea rcx, [cmm_L_str_38]
        lea rax, [cmm_L_str_37]
        cmove rax, rcx
        jmp cmm_LBB24_7
cmm_LBB24_5:
        mov qword[select_list], r14
        lea rax, [cmm_L_str_36]
cmm_LBB24_7:
        mov qword[notice], rax
cmm_LBB24_8:
        pop rbx
        pop r14
        pop rbp
        ret
_Z17EventSetWallpModejjj:
        push rbp
        mov rbp, rsp
        or edi, esi
        or edi, edx
        je cmm_LBB25_2
        xor eax, eax
        test esi, esi
        setne al
        test edx, edx
        push 2
        pop rcx
        cmove ecx, eax
        mov dword[mode], ecx
cmm_LBB25_2:
        pop rbp
        jmp _Z10EventApplyv
_Z13EventOpenFilev:
        push rbp
        mov rbp, rsp
        mov eax, dword[tabs]
        cmp eax, 2
        je cmm_LBB26_11
        cmp eax, 1
        je cmm_LBB26_7
        test eax, eax
        jne cmm_LBB26_17
        mov eax, dword[select_list]
        cmp dword[list+8], eax
        jbe cmm_LBB26_4
        mov rcx, qword[list]
        mov rcx, qword[rcx + 8*rax]
        jmp cmm_LBB26_6
cmm_LBB26_7:
        mov eax, dword[select_list]
        cmp dword[list+8], eax
        jbe cmm_LBB26_8
        mov rcx, qword[list]
        mov rcx, qword[rcx + 8*rax]
        jmp cmm_LBB26_10
cmm_LBB26_11:
        mov eax, dword[select_list]
        test rax, rax
        je cmm_LBB26_18
        cmp dword[list+8], eax
        jbe cmm_LBB26_13
        mov rcx, qword[list]
        mov rdx, qword[rcx + 8*rax]
        jmp cmm_LBB26_15
cmm_LBB26_8:
        xor ecx, ecx
cmm_LBB26_10:
        lea rdx, [cmm_L_str_31]
        jmp cmm_LBB26_16
cmm_LBB26_4:
        xor ecx, ecx
cmm_LBB26_6:
        lea rdx, [cmm_L_str_39]
        jmp cmm_LBB26_16
cmm_LBB26_13:
        xor edx, edx
cmm_LBB26_15:
        lea rcx, [cmm_L_str_40]
cmm_LBB26_16:
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call cmm_call
        test eax, eax
        jg cmm_LBB26_18
cmm_LBB26_17:
        lea rax, [cmm_L_str_41]
        mov qword[notice], rax
cmm_LBB26_18:
        pop rbp
        ret
_Z10EventSetSsv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[select_list]
        xor esi, esi
        cmp dword[list+8], eax
        jbe cmm_LBB27_1
        mov rcx, qword[list]
        mov rbx, qword[rcx + 8*rax]
        jmp cmm_LBB27_3
cmm_LBB27_1:
        xor ebx, ebx
cmm_LBB27_3:
        mov ecx, dword[minutes]
        push 10
        pop rdi
        cmp ecx, 10
        jl cmm_LBB27_5
        mov eax, ecx
        xor edx, edx
        div edi
        add al, 48
        mov byte[rbp - 11], al
        push 1
        pop rsi
cmm_LBB27_5:
        mov eax, ecx
        cdq
        idiv edi
        add dl, 48
        mov eax, esi
        mov byte[rbp + rax - 11], dl
        mov byte[rbp + rax - 10], 0
        lea rax, [cmm_L_str_27]
        mov qword[notice], rax
        call _Z13load_settingsv
        test eax, eax
        je cmm_LBB27_11
        lea rdi, [_ZL13saver_section]
        lea rsi, [cmm_L_str_9]
        mov rdx, rbx
        call _Z3putPKcS0_S0_
        test eax, eax
        je cmm_LBB27_11
        lea rdi, [_ZL13saver_section]
        lea rsi, [cmm_L_str_10]
        lea rdx, [rbp - 11]
        call _Z3putPKcS0_S0_
        test eax, eax
        je cmm_LBB27_11
        call _Z6commitv
        test eax, eax
        je cmm_LBB27_11
        push 13
        pop rdi
        push 125
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB27_11
        call _Z5savedv
cmm_LBB27_11:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z19SelectList_DrawLinei:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 32
        mov ebx, edi
        mov r12d, dword[select_list+4]
        add r12d, edi
        cmp dword[list+8], r12d
        jbe cmm_LBB28_1
        mov rax, qword[list]
        mov ecx, r12d
        mov r15, qword[rax + 8*rcx]
        jmp cmm_LBB28_3
cmm_LBB28_1:
        xor r15d, r15d
cmm_LBB28_3:
        push 47
        pop rsi
        mov rdi, r15
        call _ZL11cmm_strrchrPKhh
        mov eax, eax
        lea r14, [rax + r15]
        cmp byte[rax + r15], 84
        jne cmm_LBB28_5
        lea rax, [r14 + 2]
        cmp byte[r14 + 1], 95
        cmove r14, rax
cmm_LBB28_5:
        lea rdi, [rbp - 64]
        push 31
        pop rsi
        push 30
        pop r8
        mov rdx, r14
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        push 46
        pop rsi
        mov rdi, r14
        call _ZL11cmm_strrchrPKhh
        lea ecx, [rax - 1]
        cmp ecx, 29
        ja cmm_LBB28_7
        mov eax, eax
        mov byte[rbp + rax - 64], 0
cmm_LBB28_7:
        test r12d, r12d
        jne cmm_LBB28_9
        cmp dword[tabs], 2
        lea rax, [cmm_L_str_42]
        lea rdx, [cmm_L_str_43]
        cmove rdx, rax
        lea rdi, [rbp - 64]
        push 31
        pop rsi
        push -1
        pop r8
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
cmm_LBB28_9:
        imul ebx, ebx, 22
        mov eax, dword[select_list]
        cmp eax, r12d
        jne cmm_LBB28_11
        lea esi, [rbx + 51]
        push 9
        pop rdi
        push 22
        pop rcx
        mov edx, 258
        mov r8d, 3303044
        call _ZL7DrawBariiiij
        mov eax, dword[select_list]
cmm_LBB28_11:
        add ebx, 54
        cmp eax, r12d
        mov eax, 16777215
        mov edx, 1184274
        cmove edx, eax
        push 16
        pop rdi
        lea rcx, [rbp - 64]
        mov esi, ebx
        call draw_text
        add rsp, 32
        pop rbx
        pop r12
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
cmm_LBB29_1:
        cmp rsi, rcx
        jge cmm_LBB29_6
        mov r11, rax
cmm_LBB29_3:
        cmp r11, rdx
        jge cmm_LBB29_4
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
        jmp cmm_LBB29_3
cmm_LBB29_4:
        inc rsi
        add rdi, r9
        jmp cmm_LBB29_1
cmm_LBB29_6:
        pop rbx
        pop rbp
        ret
_Z12draw_timeoutv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        mov eax, dword[minutes]
        push 10
        pop rcx
        cdq
        idiv ecx
        add al, 48
        lea rbx, [rbp - 19]
        mov byte[rbx], al
        add dl, 48
        mov byte[rbx + 1], dl
        mov byte[rbx + 2], 0
        lea rcx, [cmm_L_str_44]
        push 56
        pop r14
        mov edi, 292
        mov esi, r14d
        mov edx, 1184274
        call draw_text
        mov edi, 486
        mov esi, r14d
        mov edx, 1184274
        mov rcx, rbx
        call draw_text
        push 91
        pop rsi
        push 6
        pop rcx
        mov edi, 292
        mov edx, 240
        mov r8d, 11184810
        call _ZL7DrawBariiiij
        imul eax, dword[minutes], 228
        add eax, -228
        push 89
        pop rcx
        cdq
        idiv ecx
        lea edi, [rax + 292]
        push 84
        pop rsi
        push 12
        pop rdx
        push 20
        pop rcx
        mov r8d, 3303044
        call _ZL7DrawBariiiij
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
_Z6buttoniiiPKci:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rcx
        mov r12d, edx
        mov r14d, esi
        imul eax, esi, 560
        cdqe
        lea rcx, [frame]
        lea rax, [rcx + 4*rax]
        movsxd r15, edi
        lea rdi, [rax + 4*r15]
        test r8d, r8d
        mov eax, 14475495
        mov ecx, 3303044
        cmove ecx, eax
        mov eax, 1184274
        mov r13d, 16777215
        cmove r13d, eax
        push 28
        pop r8
        xor esi, esi
        call draw_button
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        shl eax, 3
        sub r12d, eax
        push 2
        pop rcx
        mov eax, r12d
        cdq
        idiv ecx
        add r15d, eax
        add r14d, 6
        mov edi, r15d
        mov esi, r14d
        mov edx, r13d
        mov rcx, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_text
_Z13PreviewButtoniiiiPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, r8
        mov r12d, ecx
        mov r13d, edx
        mov r14d, esi
        imul eax, esi, 560
        cdqe
        lea rcx, [frame]
        lea rax, [rcx + 4*rax]
        movsxd r15, edi
        lea rdi, [rax + 4*r15]
        mov ecx, dword[colors+24]
        xor esi, esi
        mov r8d, r12d
        call draw_button
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        shl eax, 3
        sub r13d, eax
        push 2
        pop rcx
        mov eax, r13d
        cdq
        idiv ecx
        add r15d, eax
        add r12d, -16
        mov eax, r12d
        cdq
        idiv ecx
        add r14d, eax
        mov edx, dword[colors+28]
        mov edi, r15d
        mov esi, r14d
        mov rcx, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_text
_Z12PreviewFieldii:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, esi
        cmp esi, 1
        lea r12, [edit_cmm]
        lea r13, [edit_st]
        mov r15, r13
        cmove r15, r12
        mov ebx, edi
        mov r8d, 3303044
        cmp dword[edit_focus], esi
        je cmm_LBB33_2
        mov r8d, dword[colors+8]
cmm_LBB33_2:
        push 23
        pop rcx
        mov edi, 312
        mov esi, ebx
        mov edx, 180
        call _ZL7DrawBariiiij
        lea esi, [rbx + 1]
        push 21
        pop rcx
        mov edi, 313
        mov edx, 178
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        add ebx, 3
        mov edi, 317
        mov esi, ebx
        mov edx, 1184274
        mov rcx, r15
        call draw_text
        cmp dword[edit_focus], r14d
        jne cmm_LBB33_3
        cmp r14d, 1
        cmove r13, r12
        mov eax, dword[r13 + 28]
        lea edi, [8*rax + 317]
        push 1
        pop rdx
        push 16
        pop rcx
        mov esi, ebx
        mov r8d, 1184274
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7DrawBariiiij
cmm_LBB33_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z21DrawUiElementsPreviewv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r8d, dword[colors+8]
        push 80
        pop rsi
        mov edi, 292
        mov edx, 240
        mov ecx, 202
        call _ZL7DrawBariiiij
        mov r8d, dword[colors+20]
        push 81
        pop rsi
        mov edi, 293
        mov edx, 238
        mov ecx, 200
        call _ZL7DrawBariiiij
        mov r8d, dword[colors+8]
        push 94
        pop rsi
        push 36
        pop rdx
        push 22
        pop rcx
        mov edi, 312
        call _ZL7DrawBariiiij
        push 95
        pop rsi
        push 34
        pop rdx
        push 20
        pop rcx
        mov edi, 313
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        mov esi, dword[spin_value]
        mov ecx, esi
        neg ecx
        cmovs ecx, esi
        lea rbx, [_ZZL4itoaiE3buf+10]
        push 10
        pop rdi
cmm_LBB34_1:
        mov eax, ecx
        xor edx, edx
        div edi
        or dl, 48
        mov byte[rbx], dl
        dec rbx
        cmp ecx, 9
        mov ecx, eax
        ja cmm_LBB34_1
        test esi, esi
        js cmm_LBB34_4
        inc rbx
        jmp cmm_LBB34_5
cmm_LBB34_4:
        mov byte[rbx], 45
cmm_LBB34_5:
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        shl eax, 3
        mov edi, 342
        sub edi, eax
        push 97
        pop r14
        mov esi, r14d
        mov edx, 3355443
        mov rcx, rbx
        call draw_text
        lea r8, [cmm_L_str_45]
        push 94
        pop rbx
        push 22
        pop r15
        mov edi, 348
        mov esi, ebx
        mov edx, r15d
        mov ecx, r15d
        call _Z13PreviewButtoniiiiPKc
        lea r8, [cmm_L_str_46]
        mov edi, 370
        mov esi, ebx
        mov edx, r15d
        mov ecx, r15d
        call _Z13PreviewButtoniiiiPKc
        mov edx, dword[colors+32]
        lea rcx, [cmm_L_str_47]
        mov edi, 402
        mov esi, r14d
        call draw_text
        mov edx, dword[colors+32]
        lea rcx, [cmm_L_str_48]
        mov edi, 312
        mov esi, 128
        call draw_text
        push 1
        pop rsi
        mov edi, 148
        call _Z12PreviewFieldii
        mov edx, dword[colors+32]
        lea rcx, [cmm_L_str_49]
        mov edi, 312
        mov esi, 181
        call draw_text
        push 2
        pop rsi
        mov edi, 201
        call _Z12PreviewFieldii
        lea r8, [cmm_L_str_50]
        push 84
        pop rbx
        push 28
        pop r14
        mov edi, 312
        mov esi, 239
        mov edx, ebx
        mov ecx, r14d
        call _Z13PreviewButtoniiiiPKc
        lea r8, [cmm_L_str_51]
        mov edi, 408
        mov esi, 239
        mov edx, ebx
        mov ecx, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _Z13PreviewButtoniiiiPKc
_Z12PreviewClickii:
        lea eax, [rsi - 94]
        cmp eax, 21
        ja cmm_LBB35_7
        lea ecx, [rdi - 348]
        mov eax, dword[spin_value]
        cmp ecx, 21
        ja cmm_LBB35_4
        cmp eax, 998
        jg cmm_LBB35_4
        inc eax
        mov dword[spin_value], eax
cmm_LBB35_4:
        lea ecx, [rdi - 370]
        cmp ecx, 21
        ja cmm_LBB35_7
        test eax, eax
        jle cmm_LBB35_7
        dec eax
        mov dword[spin_value], eax
        jmp cmm_LBB35_8
cmm_LBB35_7:
        lea eax, [rdi - 492]
        cmp eax, -180
        jb cmm_LBB35_13
cmm_LBB35_8:
        lea eax, [rsi - 148]
        add esi, -201
        cmp eax, 23
        jb cmm_LBB35_10
        cmp esi, 22
        jbe cmm_LBB35_10
        mov ecx, dword[edit_focus]
        test ecx, ecx
        jne cmm_LBB35_12
cmm_LBB35_13:
        ret
cmm_LBB35_10:
        xor ecx, ecx
        cmp esi, 23
        adc ecx, 1
        mov dword[edit_focus], ecx
cmm_LBB35_12:
        push rbp
        mov rbp, rsp
        add edi, -313
        mov si, 8
        mov eax, edi
        cwd
        idiv si
        cmp ecx, 1
        movzx eax, ax
        lea rcx, [edit_cmm]
        lea rdx, [edit_st]
        cmove rdx, rcx
        lea rcx, [edit_cmm+24]
        lea rsi, [edit_st+24]
        cmove rsi, rcx
        mov ecx, dword[rsi]
        cmp ecx, eax
        cmovl eax, ecx
        mov dword[rdx + 28], eax
        pop rbp
        ret
_Z10PreviewKeyjh:
        push rbp
        mov rbp, rsp
        mov edx, dword[edit_focus]
        cmp edx, 1
        lea r8, [edit_cmm]
        lea rcx, [edit_st]
        mov rax, rcx
        cmove rax, r8
        cmp edi, 1
        je cmm_LBB36_8
        cmp edi, 14
        je cmm_LBB36_15
        cmp edi, 339
        je cmm_LBB36_17
        cmp edi, 327
        je cmm_LBB36_21
        cmp edi, 331
        je cmm_LBB36_9
        cmp edi, 333
        je cmm_LBB36_13
        cmp edi, 335
        je cmm_LBB36_12
        cmp edi, 28
        jne cmm_LBB36_24
cmm_LBB36_8:
        and dword[edit_focus], 0
        jmp cmm_LBB36_32
cmm_LBB36_9:
        cmp edx, 1
        mov r9, rcx
        cmove r9, r8
        mov r10d, dword[r9 + 28]
        mov edi, 331
        test r10d, r10d
        je cmm_LBB36_24
        dec r10d
        jmp cmm_LBB36_11
cmm_LBB36_12:
        cmp edx, 1
        lea rdi, [edit_cmm+24]
        lea r9, [edit_st+24]
        cmove r9, rdi
        mov edi, dword[r9]
        mov r9, rcx
        cmove r9, r8
        mov dword[r9 + 28], edi
        mov edi, 335
        jmp cmm_LBB36_24
cmm_LBB36_13:
        cmp edx, 1
        mov r9, rcx
        cmove r9, r8
        lea rdi, [edit_cmm+24]
        lea r11, [edit_st+24]
        cmove r11, rdi
        mov r10d, dword[r9 + 28]
        mov edi, 333
        cmp r10d, dword[r11]
        jge cmm_LBB36_24
        inc r10d
cmm_LBB36_11:
        mov dword[r9 + 28], r10d
        jmp cmm_LBB36_24
cmm_LBB36_15:
        cmp edx, 1
        mov rdi, rcx
        cmove rdi, r8
        mov r9d, dword[rdi + 28]
        test r9d, r9d
        je cmm_LBB36_23
        dec r9d
        mov dword[rdi + 28], r9d
cmm_LBB36_17:
        cmp edx, 1
        lea rdi, [edit_cmm+28]
        lea r10, [edit_st+28]
        cmove r10, rdi
        mov r9, rcx
        cmove r9, r8
        mov r11d, dword[r10]
        mov r10d, dword[r9 + 24]
        mov edi, 339
        cmp r11d, r10d
        jge cmm_LBB36_24
        movsxd rcx, r11d
cmm_LBB36_19:
        movsxd rdx, r10d
        cmp rcx, rdx
        jge cmm_LBB36_22
        mov dl, byte[rax + rcx + 1]
        mov byte[rax + rcx], dl
        inc rcx
        mov r10d, dword[r9 + 24]
        jmp cmm_LBB36_19
cmm_LBB36_21:
        cmp edx, 1
        mov rdi, rcx
        cmove rdi, r8
        and dword[rdi + 28], 0
        mov edi, 327
        jmp cmm_LBB36_24
cmm_LBB36_22:
        dec r10d
        mov dword[r9 + 24], r10d
        jmp cmm_LBB36_32
cmm_LBB36_23:
        push 14
        pop rdi
cmm_LBB36_24:
        cmp sil, 127
        je cmm_LBB36_32
        cmp sil, 32
        jb cmm_LBB36_32
        cmp edi, 127
        ja cmm_LBB36_32
        cmp edx, 1
        mov rdi, rcx
        cmove rdi, r8
        movsxd r9, dword[rdi + 24]
        push 21
        pop r10
        push 15
        pop r11
        cmove r11d, r10d
        cmp r9d, r11d
        jge cmm_LBB36_32
        inc r9
        cmp edx, 1
        cmove rcx, r8
cmm_LBB36_29:
        movsxd rdx, dword[rcx + 28]
        cmp r9, rdx
        jle cmm_LBB36_31
        mov dl, byte[rax + r9 - 1]
        mov byte[rax + r9], dl
        dec r9
        jmp cmm_LBB36_29
cmm_LBB36_31:
        lea r8d, [rdx + 1]
        mov dword[rcx + 28], r8d
        mov byte[rax + rdx], sil
        inc dword[rdi + 24]
cmm_LBB36_32:
        pop rbp
        ret
_Z11draw_windowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call read_button_style
        xor r15d, r15d
        xor edi, edi
        xor esi, esi
        mov edx, 560
        mov ecx, 445
        mov r8d, 15790320
        call _ZL7DrawBariiiij
        lea r12, [reltable._Z11draw_windowv]
        push 8
        pop rbx
        mov r14d, ebx
        mov r13, r12
cmm_LBB37_1:
        cmp r15, 3
        je cmm_LBB37_2
        movsxd rcx, dword[r13]
        add rcx, r12
        mov eax, dword[tabs]
        xor r8d, r8d
        cmp r15, rax
        sete r8b
        mov edi, r14d
        mov esi, ebx
        mov edx, 178
        call _Z6buttoniiiPKci
        inc r15
        add r13, 4
        add r14d, 182
        jmp cmm_LBB37_1
cmm_LBB37_2:
        push 8
        pop rdi
        push 50
        pop rsi
        mov edx, 260
        mov ecx, 354
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        xor ebx, ebx
cmm_LBB37_3:
        cmp ebx, 16
        je cmm_LBB37_5
        mov eax, dword[select_list+4]
        add eax, ebx
        cmp eax, dword[list+8]
        jge cmm_LBB37_5
        mov edi, ebx
        call _Z19SelectList_DrawLinei
        inc ebx
        jmp cmm_LBB37_3
cmm_LBB37_5:
        mov eax, dword[tabs]
        test eax, eax
        je cmm_LBB37_13
        cmp eax, 1
        jne cmm_LBB37_20
        lea rax, [thumbnail]
        lea rcx, [frame+113168]
        xor edx, edx
cmm_LBB37_8:
        cmp rdx, 180
        je cmm_LBB37_15
        xor esi, esi
cmm_LBB37_10:
        cmp rsi, 240
        je cmm_LBB37_11
        mov edi, dword[rax + 4*rsi]
        mov dword[rcx + 4*rsi], edi
        inc rsi
        jmp cmm_LBB37_10
cmm_LBB37_11:
        inc rdx
        add rax, 960
        add rcx, 2240
        jmp cmm_LBB37_8
cmm_LBB37_15:
        lea rcx, [cmm_L_str_54]
        mov ebx, 292
        mov edi, 292
        mov esi, 242
        mov edx, 1184274
        call draw_text
        lea r15, [reltable._Z11draw_windowv.68]
        xor r12d, r12d
        push 78
        pop r14
        mov r13, r15
cmm_LBB37_16:
        cmp r12, 3
        je cmm_LBB37_17
        movsxd rcx, dword[r13]
        add rcx, r15
        mov eax, dword[mode]
        xor r8d, r8d
        cmp r12, rax
        sete r8b
        mov edi, ebx
        mov esi, 264
        mov edx, r14d
        call _Z6buttoniiiPKci
        inc r12
        add r13, 4
        add ebx, 81
        jmp cmm_LBB37_16
cmm_LBB37_17:
        lea rcx, [cmm_L_str_55]
        mov edi, 292
        mov esi, 304
        mov edx, 240
        xor r8d, r8d
        call _Z6buttoniiiPKci
        lea rcx, [cmm_L_str_56]
        mov edi, 292
        mov esi, 344
        jmp cmm_LBB37_18
cmm_LBB37_13:
        lea rdx, [colors]
        push 13
        pop rdi
        push 120
        pop rsi
        push 40
        pop rcx
        xor r8d, r8d
        call cmm_call
        lea rcx, [cmm_L_str_52]
        push 56
        pop rsi
        mov edi, 292
        mov edx, 1184274
        call draw_text
        call _Z21DrawUiElementsPreviewv
        lea rcx, [cmm_L_str_53]
        mov edi, 292
        mov esi, 300
cmm_LBB37_18:
        mov edx, 240
        jmp cmm_LBB37_21
cmm_LBB37_20:
        call _Z12draw_timeoutv
        lea rcx, [cmm_L_str_56]
        push 112
        pop rbx
        mov edi, 292
        mov esi, 128
        mov edx, ebx
        xor r8d, r8d
        call _Z6buttoniiiPKci
        lea rcx, [cmm_L_str_57]
        mov edi, 420
        mov esi, 128
        mov edx, ebx
cmm_LBB37_21:
        xor r8d, r8d
        call _Z6buttoniiiPKci
        cmp dword[confirm_delete], 0
        je cmm_LBB37_23
        lea rcx, [cmm_L_str_58]
        push 12
        pop rdi
        mov esi, 416
        mov edx, 1184274
        call draw_text
        lea rcx, [cmm_L_str_59]
        push 112
        pop rbx
        mov edi, 292
        mov esi, 409
        mov edx, ebx
        xor r8d, r8d
        call _Z6buttoniiiPKci
        lea rcx, [cmm_L_str_60]
        mov edi, 420
        mov esi, 409
        mov edx, ebx
        xor r8d, r8d
        call _Z6buttoniiiPKci
        jmp cmm_LBB37_25
cmm_LBB37_23:
        mov rcx, qword[notice]
        push 12
        pop rdi
        mov esi, 416
        mov edx, 1184274
        call draw_text
        cmp dword[tabs], 2
        je cmm_LBB37_25
        lea rcx, [cmm_L_str_61]
        mov edi, 436
        mov esi, 416
        mov edx, 1184274
        call draw_text
cmm_LBB37_25:
        mov edi, 560
        mov esi, 445
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
_Z6choosei:
        push rbp
        mov rbp, rsp
        test edi, edi
        js cmm_LBB38_6
        cmp dword[list+8], edi
        jle cmm_LBB38_6
        mov edx, dword[select_list+4]
        cmp edx, edi
        mov eax, edi
        cmovl eax, edx
        lea ecx, [rax + 16]
        mov dword[select_list], edi
        cmp edx, edi
        jg cmm_LBB38_4
        cmp ecx, edi
        jg cmm_LBB38_5
cmm_LBB38_4:
        lea edx, [rdi - 15]
        cmp ecx, edi
        cmovle eax, edx
        mov dword[select_list+4], eax
cmm_LBB38_5:
        lea rax, [cmm_L_str_25]
        mov qword[notice], rax
        cmp dword[tabs], 2
        jne cmm_LBB38_7
cmm_LBB38_6:
        pop rbp
        ret
cmm_LBB38_7:
        pop rbp
        jmp _Z10EventApplyv
_Z8FindNexth:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea eax, [rdi - 127]
        cmp al, -94
        jae cmm_LBB39_1
cmm_LBB39_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB39_1:
        lea eax, [rdi - 65]
        movzx ecx, dil
        or dil, 32
        cmp al, 26
        movzx r12d, dil
        cmovae r12d, ecx
        mov ebx, dword[select_list]
        mov r13d, dword[list+8]
        mov r14, qword[list]
cmm_LBB39_2:
        inc ebx
        cmp ebx, r13d
        jae cmm_LBB39_5
        mov eax, ebx
        mov r15, qword[r14 + 8*rax]
        mov rdi, r15
        push 47
        pop rsi
        call _ZL11cmm_strrchrPKhh
        mov eax, eax
        movzx eax, byte[rax + r15]
        lea ecx, [rax - 65]
        mov edx, eax
        or dl, 32
        cmp cl, 26
        movzx ecx, dl
        cmovae ecx, eax
        cmp cl, r12b
        jne cmm_LBB39_2
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z6choosei
_Z18SetTimeoutPositioni:
        push rbp
        mov rbp, rsp
        sub edi, dword[drag_offset]
        add edi, -292
        xor eax, eax
        test edi, edi
        cmovle edi, eax
        mov eax, 228
        cmp edi, eax
        cmovae edi, eax
        imul eax, edi, 89
        add eax, 114
        mov cx, 228
        xor edx, edx
        div cx
        inc eax
        movzx eax, ax
        mov dword[minutes], eax
        lea rax, [cmm_L_str_25]
        mov qword[notice], rax
        pop rbp
        ret
_Z5clickjj:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov ebx, edi
        cmp dword[confirm_delete], 0
        je cmm_LBB41_5
        add r14d, -409
        cmp r14d, 27
        ja cmm_LBB41_27
        lea eax, [rbx - 292]
        cmp eax, 111
        ja cmm_LBB41_3
        pop rbx
        pop r14
        pop rbp
        jmp _Z15EventDeleteFilev
cmm_LBB41_5:
        and dword[edit_focus], 0
        lea eax, [rbx - 8]
        cmp eax, 545
        ja cmm_LBB41_7
        lea ecx, [r14 - 8]
        cmp ecx, 27
        ja cmm_LBB41_7
        mov cx, 182
        xor edx, edx
        div cx
        movzx edi, ax
        pop rbx
        pop r14
        pop rbp
        jmp _Z9SelectTabi
cmm_LBB41_7:
        cmp eax, 259
        ja cmm_LBB41_9
        lea eax, [r14 - 51]
        cmp eax, 351
        ja cmm_LBB41_9
        mov cx, 22
        xor edx, edx
        div cx
        movzx edi, ax
        add edi, dword[select_list+4]
        pop rbx
        pop r14
        pop rbp
        jmp _Z6choosei
cmm_LBB41_3:
        add ebx, -420
        cmp ebx, 111
        ja cmm_LBB41_27
        and dword[confirm_delete], 0
        jmp cmm_LBB41_27
cmm_LBB41_9:
        lea eax, [rbx - 532]
        cmp eax, -240
        jb cmm_LBB41_27
        mov eax, dword[tabs]
        test eax, eax
        jne cmm_LBB41_15
        lea eax, [r14 - 300]
        cmp eax, 27
        ja cmm_LBB41_13
        call _Z13EventOpenFilev
        jmp cmm_LBB41_14
cmm_LBB41_13:
        mov edi, ebx
        mov esi, r14d
        call _Z12PreviewClickii
cmm_LBB41_14:
        mov eax, dword[tabs]
cmm_LBB41_15:
        cmp eax, 1
        jne cmm_LBB41_22
        lea eax, [r14 - 264]
        cmp eax, 27
        ja cmm_LBB41_18
        lea eax, [rbx - 292]
        xor edi, edi
        cmp eax, 81
        setb dil
        lea eax, [rbx - 373]
        xor esi, esi
        cmp eax, 81
        setb sil
        lea eax, [rbx - 454]
        xor edx, edx
        cmp eax, 81
        setb dl
        call _Z17EventSetWallpModejjj
        jmp cmm_LBB41_22
cmm_LBB41_18:
        lea eax, [r14 - 304]
        cmp eax, 27
        ja cmm_LBB41_20
        call _Z22EventSelectWallpFolderv
        jmp cmm_LBB41_22
cmm_LBB41_20:
        lea eax, [r14 - 344]
        cmp eax, 27
        ja cmm_LBB41_22
        call _Z13EventOpenFilev
cmm_LBB41_22:
        cmp dword[tabs], 2
        jne cmm_LBB41_27
        lea eax, [r14 - 80]
        cmp eax, 29
        ja cmm_LBB41_24
        mov dword[dragging], 1
        imul eax, dword[minutes], 228
        add eax, -228
        push -89
        pop rcx
        cdq
        idiv ecx
        add eax, ebx
        add eax, -292
        cmp eax, 12
        push 6
        pop rcx
        cmovb ecx, eax
        mov dword[drag_offset], ecx
        mov edi, ebx
        pop rbx
        pop r14
        pop rbp
        jmp _Z18SetTimeoutPositioni
cmm_LBB41_24:
        add r14d, -128
        cmp r14d, 27
        ja cmm_LBB41_27
        cmp ebx, 403
        ja cmm_LBB41_26
        pop rbx
        pop r14
        pop rbp
        jmp _Z13EventOpenFilev
cmm_LBB41_26:
        cmp ebx, 420
        jb cmm_LBB41_27
        pop rbx
        pop r14
        pop rbp
        jmp _Z10EventSetSsv
cmm_LBB41_27:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[mode], 2
        mov dword[spin_value], 23
        xor edi, edi
        call _Z9SelectTabi
        push 15
        pop rbx
        mov r15, -9223372036854775792
cmm_LBB42_1:
        call _Z11draw_windowv
        xor esi, esi
        cmp dword[dragging], 0
        setne sil
        lea rdx, [4*rsi - 1]
        shl esi, 26
        or rsi, 33556507
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r12, rax
        bt r12d, 25
        jae cmm_LBB42_3
        and dword[dragging], 0
cmm_LBB42_3:
        test r12, r15
        jne cmm_LBB42_60
        test r12b, 1
        jne cmm_LBB42_5
cmm_LBB42_46:
        test r12b, 2
        jne cmm_LBB42_48
        cmp dword[dragging], 0
        je cmm_LBB42_55
cmm_LBB42_48:
        call appearance_pointer
        cmp eax, -1
        je cmm_LBB42_49
        mov rcx, rax
        shr rcx, 32
        bt ecx, 8
        jb cmm_LBB42_51
        test cl, 1
        jne cmm_LBB42_53
cmm_LBB42_49:
        and dword[dragging], 0
        jmp cmm_LBB42_55
cmm_LBB42_5:
        call key_event
        mov r14d, eax
        test r14w, r14w
        js cmm_LBB42_1
        and dword[dragging], 0
        mov r13d, r14d
        shr r13d, 8
        cmp dword[confirm_delete], 0
        je cmm_LBB42_11
        cmp r13d, 28
        je cmm_LBB42_10
        cmp r13d, 1
        jne cmm_LBB42_1
        and dword[confirm_delete], 0
        jmp cmm_LBB42_1
cmm_LBB42_11:
        lea eax, [r14 - 15872]
        cmp eax, -769
        ja cmm_LBB42_15
        cmp r13d, 15
        je cmm_LBB42_15
        cmp dword[edit_focus], 0
        je cmm_LBB42_15
        movzx esi, r14b
        mov edi, r13d
        call _Z10PreviewKeyjh
        jmp cmm_LBB42_1
cmm_LBB42_51:
        and dword[dragging], 0
        movzx edi, ax
        shr eax, 16
        mov esi, eax
        call _Z5clickjj
        jmp cmm_LBB42_55
cmm_LBB42_10:
        call _Z15EventDeleteFilev
        jmp cmm_LBB42_1
cmm_LBB42_15:
        cmp r13d, 339
        je cmm_LBB42_61
        cmp r13d, 1
        je cmm_LBB42_60
        lea eax, [r14 - 15104]
        cmp eax, 767
        ja cmm_LBB42_19
        lea edi, [r13 - 59]
        call _Z9SelectTabi
cmm_LBB42_19:
        cmp r13d, 337
        je cmm_LBB42_33
        cmp r13d, 327
        je cmm_LBB42_30
        cmp r13d, 328
        je cmm_LBB42_27
        cmp r13d, 329
        je cmm_LBB42_32
        cmp r13d, 335
        je cmm_LBB42_31
        cmp r13d, 336
        je cmm_LBB42_29
        cmp r13d, 15
        jne cmm_LBB42_35
        mov eax, dword[tabs]
        lea edi, [rax + 1]
        cmp eax, 2
        mov eax, 0
        cmove edi, eax
        call _Z9SelectTabi
        jmp cmm_LBB42_35
cmm_LBB42_53:
        cmp dword[dragging], 0
        je cmm_LBB42_55
        movzx edi, ax
        call _Z18SetTimeoutPositioni
cmm_LBB42_55:
        test r12b, 8
        je cmm_LBB42_1
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB42_1
        cmp dword[confirm_delete], 0
        jne cmm_LBB42_1
        cmp dword[dragging], 0
        jne cmm_LBB42_1
        mov ecx, dword[select_list]
        xor edx, edx
        test rax, rax
        setle dl
        lea edi, [rcx + 2*rdx]
        dec edi
        call _Z6choosei
        jmp cmm_LBB42_1
cmm_LBB42_61:
        call _Z9CanDeletev
        mov dword[confirm_delete], eax
        jmp cmm_LBB42_1
cmm_LBB42_32:
        mov eax, dword[select_list+4]
        lea edi, [rax - 16]
        cmp eax, 17
        mov eax, 0
        cmovl edi, eax
        jmp cmm_LBB42_34
cmm_LBB42_29:
        mov edi, dword[select_list]
        inc edi
        jmp cmm_LBB42_34
cmm_LBB42_31:
        mov edi, dword[list+8]
        jmp cmm_LBB42_28
cmm_LBB42_33:
        mov eax, dword[select_list+4]
        add eax, 31
        mov ecx, dword[list+8]
        lea edi, [rcx - 1]
        cmp eax, ecx
        cmovl edi, eax
        jmp cmm_LBB42_34
cmm_LBB42_27:
        mov edi, dword[select_list]
cmm_LBB42_28:
        dec edi
        jmp cmm_LBB42_34
cmm_LBB42_30:
        xor edi, edi
cmm_LBB42_34:
        call _Z6choosei
cmm_LBB42_35:
        cmp dword[tabs], 2
        jne cmm_LBB42_40
        mov eax, dword[minutes]
        cmp r13d, 331
        jne cmm_LBB42_38
        push -1
        pop rcx
        cmp eax, 1
        jg cmm_LBB42_43
cmm_LBB42_38:
        cmp r13d, 333
        jne cmm_LBB42_40
        push 1
        pop rcx
        cmp eax, 90
        jge cmm_LBB42_40
cmm_LBB42_43:
        add eax, ecx
        mov dword[minutes], eax
        jmp cmm_LBB42_44
cmm_LBB42_40:
        cmp r13d, 57
        je cmm_LBB42_42
        cmp r13d, 28
        jne cmm_LBB42_44
cmm_LBB42_42:
        call _Z13EventOpenFilev
        jmp cmm_LBB42_46
cmm_LBB42_44:
        cmp r14d, 32767
        ja cmm_LBB42_46
        movzx edi, r14b
        call _Z8FindNexth
        jmp cmm_LBB42_46
cmm_LBB42_60:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB43_1
        push -1
        pop rax
cmm_LBB43_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB43_3
        jmp cmm_LBB43_4
cmm_LBB43_1:
        xor eax, eax
cmm_LBB43_4:
        pop rbp
        ret
        align 2, 0x90
_ZN9CmmVectorIPcE3addES0_:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov ecx, dword[rdi + 8]
        cmp ecx, dword[rdi + 12]
        jne cmm_LBB44_1
        lea eax, [rcx + rcx]
        test ecx, ecx
        push 16
        pop rdi
        cmovne edi, eax
        mov dword[r14 + 12], edi
        shl rdi, 3
        call _ZL12cmm_allocatem
        mov ecx, dword[r14 + 8]
        xor edx, edx
cmm_LBB44_3:
        mov rsi, qword[r14]
        cmp rcx, rdx
        je cmm_LBB44_4
        mov rsi, qword[rsi + 8*rdx]
        mov qword[rax + 8*rdx], rsi
        inc rdx
        jmp cmm_LBB44_3
cmm_LBB44_1:
        mov rax, qword[r14]
        jmp cmm_LBB44_7
cmm_LBB44_4:
        test rsi, rsi
        je cmm_LBB44_6
        mov edx, dword[rsi - 16]
        lea rdi, [_ZL8cmm_bins]
        mov r8, qword[rdi + 8*rdx]
        mov qword[rsi], r8
        mov qword[rdi + 8*rdx], rsi
cmm_LBB44_6:
        mov qword[r14], rax
cmm_LBB44_7:
        mov edx, ecx
        inc edx
        mov dword[r14 + 8], edx
        mov qword[rax + 8*rcx], rbx
        pop rbx
        pop r14
        pop rbp
        ret
_ZL12cmm_allocatem:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        push 16
        pop rcx
        lea rdx, [_ZL8cmm_bins]
cmm_LBB45_1:
        cmp rcx, rdi
        jae cmm_LBB45_4
        cmp ebx, 22
        je cmm_LBB45_13
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB45_1
cmm_LBB45_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB45_7
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB45_6
cmm_LBB45_7:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB45_8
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
        js cmm_LBB45_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB45_11
cmm_LBB45_8:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB45_11:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB45_6:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB45_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
cmm_LBB45_13:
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
        align 2, 0x90
_ZN10collection8truncateEj:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
cmm_LBB47_1:
        cmp dword[r14 + 8], ebx
        jbe cmm_LBB47_3
        mov rdi, r14
        call _ZN10collection3popEv
        jmp cmm_LBB47_1
cmm_LBB47_3:
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN9CmmVectorIPcE4dropEv:
        mov rax, qword[rdi]
        test rax, rax
        je cmm_LBB48_2
        push rbp
        mov rbp, rsp
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
        pop rbp
cmm_LBB48_2:
        and qword[rdi], 0
        and qword[rdi + 8], 0
        ret
        align 2, 0x90
_ZN10collection3popEv:
        mov eax, dword[rdi + 8]
        test eax, eax
        je cmm_LBB49_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        lea edx, [rax - 1]
        mov dword[rdi + 8], edx
        mov rcx, qword[rcx + 8*rdx]
        test rcx, rcx
        je cmm_LBB49_3
        mov edx, dword[rcx - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdi, qword[rsi + 8*rdx]
        mov qword[rcx], rdi
        mov qword[rsi + 8*rdx], rcx
cmm_LBB49_3:
        pop rbp
cmm_LBB49_4:
        test eax, eax
        setne al
        ret
cmm_L_str:
        db 47,83,89,83,47,83,69,84,84,73,78,71,83,47,83,89,83,84,69,77,46,73,78,73,0
cmm_L_str_1:
        db 47,83,69,84,84,73,78,71,83,47,83,89,83,84,69,77,46,73,78,73,0
cmm_L_str_2:
        db 83,97,118,101,100,32,111,110,32,82,65,77,32,100,105,115,107,32,117,110,116,105,108,32,115,104,117,116,100,111,119,110,46,0
cmm_L_str_3:
        db 83,101,116,116,105,110,103,115,32,115,97,118,101,100,46,0
_ZL5style:
        db 115,116,121,108,101,0
cmm_L_str_4:
        db 100,101,102,97,117,108,116,95,115,107,105,110,0
cmm_L_str_5:
        db 100,101,102,97,117,108,116,95,119,97,108,108,112,0
cmm_L_str_6:
        db 115,107,105,110,0
cmm_L_str_7:
        db 98,103,95,112,97,114,97,109,0
_ZL13saver_section:
        db 115,99,114,101,101,110,115,97,118,101,114,0
cmm_L_str_8:
        db 97,118,97,105,108,97,98,108,101,0
cmm_L_str_9:
        db 112,114,111,103,114,97,109,0
cmm_L_str_10:
        db 116,105,109,101,111,117,116,0
cmm_L_str_11:
        db 51,100,47,99,114,111,119,110,115,99,114,124,100,101,109,111,115,47,119,101,98,124,100,101,109,111,115,47,122,101,114,111,108,105,110,101,124,100,101,109,111,115,47,115,112,105,114,97,108,0
cmm_L_str_12:
        db 115,107,110,0
cmm_L_str_13:
        db 112,110,103,0
cmm_L_str_14:
        db 106,112,103,0
cmm_L_str_15:
        db 106,112,101,103,0
cmm_L_str_16:
        db 98,109,112,0
cmm_L_str_17:
        db 103,105,102,0
cmm_L_str_18:
        db 112,99,120,0
cmm_L_str_19:
        db 116,103,97,0
cmm_L_str_20:
        db 112,112,109,0
cmm_L_str_21:
        db 47,83,89,83,47,68,69,70,65,85,76,84,46,83,75,78,0
cmm_L_str_22:
        db 47,83,89,83,47,72,79,77,69,46,80,78,71,0
cmm_L_str_23:
        db 47,75,79,76,73,66,82,73,79,83,47,82,69,83,47,83,75,73,78,83,0
cmm_L_str_24:
        db 47,75,79,76,73,66,82,73,79,83,47,82,69,83,47,87,65,76,76,80,65,80,69,82,83,0
cmm_L_str_25:
        db 1 dup 0
cmm_L_str_26:
        db 47,115,121,115,47,0
cmm_L_str_27:
        db 67,111,117,108,100,32,110,111,116,32,115,97,118,101,32,115,101,116,116,105,110,103,115,46,0
cmm_L_str_28:
        db 67,97,110,110,111,116,32,108,111,97,100,32,115,107,105,110,46,0
cmm_L_str_29:
        db 92,115,32,0
cmm_L_str_30:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,32,102,111,114,32,75,73,86,46,0
cmm_L_str_31:
        db 47,115,121,115,47,109,101,100,105,97,47,107,105,118,0
cmm_L_str_32:
        db 67,111,117,108,100,32,110,111,116,32,97,112,112,108,121,32,111,114,32,115,97,118,101,32,116,104,101,32,119,97,108,108,112,97,112,101,114,46,0
cmm_L_str_33:
        db 83,99,114,101,101,110,115,97,118,101,114,32,112,114,111,103,114,97,109,115,32,97,114,101,32,112,114,111,116,101,99,116,101,100,46,0
cmm_L_str_34:
        db 84,104,105,115,32,102,105,108,101,32,105,115,32,112,114,111,116,101,99,116,101,100,46,0
cmm_L_str_35:
        db 70,105,108,101,32,105,115,32,114,101,97,100,45,111,110,108,121,32,111,114,32,117,110,97,118,97,105,108,97,98,108,101,46,0
cmm_L_str_36:
        db 67,111,117,108,100,32,110,111,116,32,97,112,112,108,121,32,100,101,102,97,117,108,116,46,32,70,105,108,101,32,110,111,116,32,100,101,108,101,116,101,100,46,0
cmm_L_str_37:
        db 67,111,117,108,100,32,110,111,116,32,100,101,108,101,116,101,32,102,105,108,101,46,32,68,101,102,97,117,108,116,32,105,115,32,97,99,116,105,118,101,46,0
cmm_L_str_38:
        db 70,105,108,101,32,100,101,108,101,116,101,100,46,0
cmm_L_str_39:
        db 47,115,121,115,47,115,107,105,110,99,102,103,0
cmm_L_str_40:
        db 64,115,115,0
cmm_L_str_41:
        db 67,97,110,110,111,116,32,111,112,101,110,32,115,101,108,101,99,116,105,111,110,46,0
cmm_L_str_42:
        db 91,68,105,115,97,98,108,101,93,0
cmm_L_str_43:
        db 91,68,101,102,97,117,108,116,93,0
cmm_L_str_44:
        db 87,97,105,116,32,105,110,32,109,105,110,117,116,101,115,0
cmm_L_str_45:
        db 43,0
cmm_L_str_46:
        db 45,0
cmm_L_str_47:
        db 83,112,105,110,66,111,120,0
cmm_L_str_48:
        db 67,45,45,32,69,100,105,116,0
cmm_L_str_49:
        db 83,116,97,110,100,97,114,100,32,69,100,105,116,0
cmm_L_str_50:
        db 66,117,116,116,111,110,49,0
cmm_L_str_51:
        db 66,117,116,116,111,110,50,0
        align 4
reltable._Z11draw_windowv:
        dd cmm_L_str_62-reltable._Z11draw_windowv
        dd cmm_L_str_63-reltable._Z11draw_windowv
        dd cmm_L_str_64-reltable._Z11draw_windowv
cmm_L_str_52:
        db 67,111,109,112,111,110,101,110,116,115,32,80,114,101,118,105,101,119,0
cmm_L_str_53:
        db 83,107,105,110,32,67,111,110,102,105,103,0
cmm_L_str_54:
        db 80,105,99,116,117,114,101,32,77,111,100,101,0
        align 4
reltable._Z11draw_windowv.68:
        dd cmm_L_str_65-reltable._Z11draw_windowv.68
        dd cmm_L_str_66-reltable._Z11draw_windowv.68
        dd cmm_L_str_67-reltable._Z11draw_windowv.68
cmm_L_str_55:
        db 83,101,108,101,99,116,32,102,111,108,100,101,114,0
cmm_L_str_56:
        db 86,105,101,119,0
cmm_L_str_57:
        db 83,101,116,0
cmm_L_str_58:
        db 68,101,108,101,116,101,32,115,101,108,101,99,116,101,100,32,102,105,108,101,63,0
cmm_L_str_59:
        db 68,101,108,101,116,101,0
cmm_L_str_60:
        db 67,97,110,99,101,108,0
cmm_L_str_61:
        db 68,101,108,32,45,32,68,101,108,101,116,101,0
cmm_L_str_62:
        db 83,107,105,110,115,0
cmm_L_str_63:
        db 87,97,108,108,112,97,112,101,114,115,0
cmm_L_str_64:
        db 83,99,114,101,101,110,115,97,118,101,114,0
cmm_L_str_65:
        db 83,116,114,101,116,99,104,0
cmm_L_str_66:
        db 84,105,108,101,100,0
cmm_L_str_67:
        db 65,117,116,111,0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 8
list:
        rb 16
        align 4
tabs:
        rb 4
        align 8
select_list:
        rb 8
        align 16
data:
        rb 65536
        align 16
folder_path:
        rb 4096
        align 16
opendir_path:
        rb 4096
        align 16
default_skin:
        rb 4096
        align 16
default_wallp:
        rb 4096
        align 16
previous_skin:
        rb 4096
        align 16
previous_wallp:
        rb 4096
        align 16
ss_available:
        rb 4097
        align 16
previous_ss:
        rb 4096
        align 4
bytes:
        dd 0
        align 4
minutes:
        dd 0
        align 4
mode:
        dd 0
        align 4
listed_count:
        dd 0
        align 4
confirm_delete:
        dd 0
        align 4
dragging:
        dd 0
        align 4
drag_offset:
        dd 0
        align 4
edit_cmm:
        rb 32
        align 4
edit_st:
        rb 32
        align 4
edit_focus:
        dd 0
        align 4
spin_value:
        dd 0
        align 8
notice:
        dq 0
        align 16
colors:
        rb 40
        align 16
scan:
        rb 4096
        align 16
thumbnail:
        rb 172800
        align 16
record:
        rb 1024
        align 8
_ZL8ini_path:
        rb 8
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
        align 1
_ZZL4itoaiE3buf:
        rb 12
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
