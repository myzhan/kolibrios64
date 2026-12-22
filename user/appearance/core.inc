; Generated native x86-64 assembly.
_Z13load_settingsv:
        push rbp
        mov rbp, rsp
        lea rdi, [_ZL8ini_path]
        lea rsi, [data]
        mov edx, 4096
        call load_bounded
        xor ecx, ecx
        cmp eax, -3
        cmove eax, ecx
        mov dword[bytes], eax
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
        mov r9d, 4096
        call ini_store
        mov dword[bytes], eax
        not eax
        shr eax, 31
        pop rbp
        ret
_Z6commitv:
        push rbp
        mov rbp, rsp
        movsxd r8, dword[bytes]
        lea rdx, [_ZL8ini_path]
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
        lea rcx, [cmm_L_str]
        lea rdx, [cmm_L_str_1]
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
        lea rsi, [cmm_L_str_2]
        lea rdx, [default_skin]
        mov rdi, rbx
        mov ecx, 4096
        call _Z3getPKcS0_Pci
        lea rsi, [cmm_L_str_3]
        lea rdx, [default_wallp]
        mov rdi, rbx
        mov ecx, 4096
        call _Z3getPKcS0_Pci
        lea rsi, [cmm_L_str_4]
        lea rdx, [previous_skin]
        mov rdi, rbx
        mov ecx, 4096
        call _Z3getPKcS0_Pci
        lea rsi, [cmm_L_str_5]
        lea rdx, [previous_wallp]
        mov rdi, rbx
        mov ecx, 4096
        call _Z3getPKcS0_Pci
        lea r14, [_ZL13saver_section]
        lea rsi, [cmm_L_str_6]
        lea rdx, [ss_available]
        mov rdi, r14
        mov ecx, 4097
        call _Z3getPKcS0_Pci
        lea rsi, [cmm_L_str_7]
        lea rdx, [previous_ss]
        mov rdi, r14
        mov ecx, 4096
        call _Z3getPKcS0_Pci
        lea rsi, [cmm_L_str_8]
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
        jl cmm_LBB5_7
        cmp cl, 57
        ja cmm_LBB5_7
        cmp eax, 90
        jg cmm_LBB5_7
        imul edx, eax, 10
        add cl, -48
        movzx eax, cl
        add eax, edx
        mov dword[minutes], eax
        inc rbx
        jmp cmm_LBB5_1
cmm_LBB5_6:
        test eax, eax
        setne cl
        cmp eax, 91
        setl al
        test cl, al
        jne cmm_LBB5_8
cmm_LBB5_7:
        mov dword[minutes], 10
cmm_LBB5_8:
        cmp byte[ss_available], 0
        jne cmm_LBB5_10
        lea rdi, [ss_available]
        lea rdx, [cmm_L_str_9]
        push -1
        pop r8
        mov esi, 4097
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
cmm_LBB5_10:
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
_ZL16cmm_string_write9CmmOutputmbm:
        test rdx, rdx
        setne al
        test rsi, rsi
        setne r9b
        and r9b, al
        cmp r9b, 1
        jne cmm_LBB6_5
        xor eax, eax
        test cl, cl
        je cmm_LBB6_7
cmm_LBB6_2:
        cmp rsi, rax
        je cmm_LBB6_5
        cmp byte[rdi + rax], 0
        je cmm_LBB6_7
        inc rax
        jmp cmm_LBB6_2
cmm_LBB6_5:
        xor eax, eax
        ret
cmm_LBB6_7:
        push rbp
        mov rbp, rsp
        sub rsi, rax
        cmp rsi, r8
        cmovb r8, rsi
        xor ecx, ecx
cmm_LBB6_8:
        cmp r8, rcx
        je cmm_LBB6_12
        cmp byte[rdx + rcx], 0
        je cmm_LBB6_11
        inc rcx
        jmp cmm_LBB6_8
cmm_LBB6_11:
        mov r8, rcx
cmm_LBB6_12:
        cmp r8, rsi
        jne cmm_LBB6_14
        xor eax, eax
        jmp cmm_LBB6_22
cmm_LBB6_14:
        add rax, rdi
        mov ecx, r8d
        cmp rax, rdx
        jbe cmm_LBB6_18
        mov rsi, rcx
cmm_LBB6_16:
        sub rsi, 1
        jb cmm_LBB6_21
        mov dil, byte[rdx + rcx - 1]
        mov byte[rax + rcx - 1], dil
        mov rcx, rsi
        jmp cmm_LBB6_16
cmm_LBB6_18:
        xor esi, esi
cmm_LBB6_19:
        cmp rcx, rsi
        je cmm_LBB6_21
        mov dil, byte[rdx + rsi]
        mov byte[rax + rsi], dil
        inc rsi
        jmp cmm_LBB6_19
cmm_LBB6_21:
        mov byte[r8 + rax], 0
        mov al, 1
cmm_LBB6_22:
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
        lea r14, [folder_path]
        push 4
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB7_34
        mov rbx, rax
        mov rdi, r14
        call _ZL10cmm_lengthPKc
        dec eax
        cmp byte[rax + r14], 47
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
        lea r14, [record]
        push 105
        pop r12
        lea r13, [rbp - 8256]
cmm_LBB7_4:
        cmp dword[list+8], 511
        ja cmm_LBB7_33
        mov r8d, 1024
        push 13
        pop rdi
        mov rsi, r12
        mov rdx, rbx
        mov rcx, r14
        call cmm_call
        cmp rax, 1024
        jne cmm_LBB7_33
        test byte[record], 16
        jne cmm_LBB7_4
        cmp byte[record+32], 0
        lea r15, [record+32]
        jne cmm_LBB7_11
        xor ecx, ecx
        push -11
        pop rax
cmm_LBB7_9:
        movsxd rsi, ecx
        test rax, rax
        je cmm_LBB7_10
        mov dl, byte[rax + r14 + 27]
        cmp dl, 32
        je cmm_LBB7_19
        cmp rax, -3
        jne cmm_LBB7_18
        lea ecx, [rsi + 1]
        mov byte[rbp + rsi - 53], 46
cmm_LBB7_18:
        movsxd rsi, ecx
        inc ecx
        mov byte[rbp + rsi - 53], dl
cmm_LBB7_19:
        inc rax
        jmp cmm_LBB7_9
cmm_LBB7_10:
        mov byte[rbp + rsi - 53], 0
        lea r15, [rbp - 53]
cmm_LBB7_11:
        mov rdi, r15
        push 46
        pop rsi
        call _ZL11cmm_strrchrPKhh
        test eax, eax
        je cmm_LBB7_4
        mov edx, eax
        add rdx, r15
        mov esi, 4096
        mov rdi, r13
        xor ecx, ecx
        push -1
        pop r8
        call _ZL16cmm_string_write9CmmOutputmbm
        mov rax, r13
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
        mov rdi, r13
        lea rsi, [cmm_L_str_11]
        call _ZL9cmm_equalPKcS0_
        test al, al
        jne cmm_LBB7_23
        mov rdi, r13
        lea rsi, [cmm_L_str_12]
        call _ZL9cmm_equalPKcS0_
        test al, al
        jne cmm_LBB7_23
        mov rdi, r13
        lea rsi, [cmm_L_str_13]
        call _ZL9cmm_equalPKcS0_
        test al, al
        jne cmm_LBB7_23
        mov rdi, r13
        lea rsi, [cmm_L_str_14]
        call _ZL9cmm_equalPKcS0_
        test al, al
        jne cmm_LBB7_23
        mov rdi, r13
        lea rsi, [cmm_L_str_15]
        call _ZL9cmm_equalPKcS0_
        test al, al
        jne cmm_LBB7_23
        mov rdi, r13
        lea rsi, [cmm_L_str_16]
        call _ZL9cmm_equalPKcS0_
        test al, al
        jne cmm_LBB7_23
        mov rdi, r13
        lea rsi, [cmm_L_str_17]
        call _ZL9cmm_equalPKcS0_
        test al, al
        jne cmm_LBB7_23
        mov rdi, r13
        lea rsi, [cmm_L_str_18]
        jmp cmm_LBB7_22
cmm_LBB7_21:
        mov rdi, r13
        lea rsi, [cmm_L_str_10]
cmm_LBB7_22:
        call _ZL9cmm_equalPKcS0_
        test al, al
        je cmm_LBB7_4
cmm_LBB7_23:
        mov esi, 4096
        lea rdi, [rbp - 4160]
        lea rdx, [folder_path]
        xor ecx, ecx
        mov r14, rbx
        mov rbx, r13
        mov r13, r12
        push -1
        pop r12
        mov r8, r12
        call _ZL16cmm_string_write9CmmOutputmbm
        mov esi, 4096
        lea rdi, [rbp - 4160]
        mov rdx, r15
        push 1
        pop rcx
        mov r8, r12
        mov r12, r13
        mov r13, rbx
        mov rbx, r14
        lea r14, [record]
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
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB7_34:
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
        test rsi, rsi
        je cmm_LBB9_1
        xor ecx, ecx
cmm_LBB9_4:
        mov dl, byte[rdi + rcx]
        mov r8b, byte[rsi + rcx]
        cmp dl, r8b
        sete al
        test dl, dl
        je cmm_LBB9_2
        cmp dl, r8b
        jne cmm_LBB9_2
        inc rcx
        jmp cmm_LBB9_4
cmm_LBB9_1:
        xor eax, eax
cmm_LBB9_2:
        pop rbp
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
cmm_LBB10_1:
        cmp r12, r14
        jae cmm_LBB10_5
        mov rdi, qword[r15 + 8*r12]
        mov rsi, rbx
        call _ZL15cmm_str_comparePKhS0_ji
        test eax, eax
        jne cmm_LBB10_4
        mov dword[select_list], r12d
cmm_LBB10_4:
        inc r12
        jmp cmm_LBB10_1
cmm_LBB10_5:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL15cmm_str_comparePKhS0_ji:
        push rbp
        mov rbp, rsp
        xor eax, eax
        xor ecx, ecx
cmm_LBB11_1:
        cmp ecx, -1
        je cmm_LBB11_5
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
        jne cmm_LBB11_4
        inc rcx
        test dl, dl
        jne cmm_LBB11_1
cmm_LBB11_4:
        movzx ecx, r8b
        movzx eax, dl
        sub eax, ecx
cmm_LBB11_5:
        pop rbp
        ret
_Z8Open_Dirv:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        cmp dword[tabs], 0
        je cmm_LBB12_1
        cmp byte[default_wallp], 47
        lea rax, [default_wallp]
        lea rsi, [cmm_L_str_20]
        cmove rsi, rax
        lea rdi, [list]
        call _ZN10collection3addEPKc
        cmp byte[previous_wallp], 92
        jne cmm_LBB12_3
        lea rbx, [previous_wallp]
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        cmp eax, 4
        jb cmm_LBB12_6
        mov al, byte[previous_wallp+1]
        and al, -33
        xor ecx, ecx
        cmp al, 84
        sete cl
        mov dword[mode], ecx
        lea rbx, [previous_wallp+4]
        jmp cmm_LBB12_6
cmm_LBB12_1:
        cmp byte[default_skin], 47
        lea rax, [default_skin]
        lea rsi, [cmm_L_str_19]
        cmove rsi, rax
        lea rdi, [list]
        call _ZN10collection3addEPKc
        lea rbx, [previous_skin]
        jmp cmm_LBB12_6
cmm_LBB12_3:
        lea rbx, [previous_wallp]
cmm_LBB12_6:
        cmp byte[folder_path], 0
        je cmm_LBB12_8
        call _Z28add_filesnames_into_the_listv
cmm_LBB12_8:
        mov rdi, rbx
        call _Z16RestoreSelectionm
        cmp byte[rbx], 47
        jne cmm_LBB12_15
        cmp dword[select_list], 0
        jne cmm_LBB12_15
        mov r14d, dword[list+8]
        test r14d, r14d
        je cmm_LBB12_11
        mov rax, qword[list]
        mov rdi, qword[rax]
        jmp cmm_LBB12_13
cmm_LBB12_11:
        xor edi, edi
cmm_LBB12_13:
        mov rsi, rbx
        call _ZL15cmm_str_comparePKhS0_ji
        cmp r14d, 511
        ja cmm_LBB12_15
        test eax, eax
        je cmm_LBB12_15
        mov dword[select_list], r14d
        lea rdi, [list]
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp _ZN10collection3addEPKc
cmm_LBB12_15:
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
cmm_LBB13_1:
        cmp byte[r14 + r15], 0
        lea r15, [r15 + 1]
        jne cmm_LBB13_1
        mov rdi, r15
        call _ZL12cmm_allocatem
        mov r12, rax
        xor eax, eax
cmm_LBB13_3:
        cmp r15, rax
        je cmm_LBB13_5
        mov cl, byte[r14 + rax]
        mov byte[r12 + rax], cl
        inc rax
        jmp cmm_LBB13_3
cmm_LBB13_5:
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
cmm_LBB14_1:
        cmp r13, 180
        je cmm_LBB14_7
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
        js cmm_LBB14_7
        mov rsi, r12
        xor ecx, ecx
cmm_LBB14_4:
        cmp rcx, 245760
        je cmm_LBB14_5
        mov eax, ecx
        xor edx, edx
        div r14d
        mov eax, dword[rbx + 4*rax]
        mov dword[rsi], eax
        add rcx, 1024
        add rsi, 4
        jmp cmm_LBB14_4
cmm_LBB14_5:
        inc r13
        add r12, 960
        jmp cmm_LBB14_1
cmm_LBB14_7:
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
        lea rdx, [cmm_L_str_21]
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
        lea rdx, [cmm_L_str_22]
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
        lea rsi, [cmm_L_str_23]
        call _ZN10collection3addEPKc
        lea r14, [ss_available]
        push 124
        pop r15
        lea r12, [rbp - 4144]
        push -1
        pop rbx
cmm_LBB17_1:
        mov rdi, r14
        mov esi, r15d
        call _ZL11cmm_strrchrPKhh
        mov r13d, eax
        movzx eax, byte[r13 + r14]
        test eax, eax
        je cmm_LBB17_7
        cmp eax, 47
        jne cmm_LBB17_4
        mov byte[rbp - 4144], 0
        jmp cmm_LBB17_5
cmm_LBB17_4:
        mov esi, 4096
        mov rdi, r12
        lea rdx, [cmm_L_str_24]
        xor ecx, ecx
        mov r8, rbx
        call _ZL16cmm_string_write9CmmOutputmbm
cmm_LBB17_5:
        lea rdx, [r14 + r13]
        mov esi, 4096
        mov rdi, r12
        push 1
        pop rcx
        mov r8, rbx
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB17_7
        lea rdi, [list]
        mov rsi, r12
        call _ZN10collection3addEPKc
cmm_LBB17_7:
        test r13, r13
        je cmm_LBB17_9
        mov byte[r13 + r14 - 1], 0
        cmp dword[list+8], 512
        jb cmm_LBB17_1
cmm_LBB17_9:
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
        mov dword[tabs], edi
        lea rdi, [list]
        call _ZN10collection4dropEv
        and qword[select_list], 0
        lea rax, [cmm_L_str_23]
        mov qword[notice], rax
        call _Z14GetIniSettingsv
        cmp ebx, 2
        je cmm_LBB18_5
        cmp ebx, 1
        je cmm_LBB18_4
        test ebx, ebx
        jne cmm_LBB18_6
        call _Z18EventTabSkinsClickv
        jmp cmm_LBB18_6
cmm_LBB18_4:
        call _Z24EventTabWallpappersClickv
        jmp cmm_LBB18_6
cmm_LBB18_5:
        call _Z24EventTabScreensaverClickv
cmm_LBB18_6:
        mov eax, dword[select_list]
        cmp eax, 16
        jl cmm_LBB18_8
        add eax, -15
        mov dword[select_list+4], eax
cmm_LBB18_8:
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
        je cmm_LBB20_1
        push 1
        pop rdi
        pop rbp
        jmp _Z9SelectTabi
cmm_LBB20_1:
        pop rbp
        ret
_Z10EventApplyv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 4104
        mov ecx, dword[select_list]
        cmp ecx, dword[list+8]
        jae cmm_LBB21_3
        mov rdx, qword[list]
        mov rbx, qword[rdx + 8*rcx]
        lea rax, [cmm_L_str_25]
        mov qword[notice], rax
        mov eax, dword[tabs]
        test eax, eax
        jne cmm_LBB21_4
        mov r14, qword[rdx + 8*rcx]
        jmp cmm_LBB21_16
cmm_LBB21_3:
        lea rax, [cmm_L_str_25]
        mov qword[notice], rax
        mov eax, dword[tabs]
        xor ebx, ebx
        mov r14d, 0
        test eax, eax
        je cmm_LBB21_16
cmm_LBB21_4:
        cmp eax, 1
        jne cmm_LBB21_27
cmm_LBB21_5:
        lea rdx, [cmm_L_str_27]
        lea r14, [rbp - 4128]
        push -1
        pop r15
        mov esi, 4096
        mov rdi, r14
        xor ecx, ecx
        mov r8, r15
        call _ZL16cmm_string_write9CmmOutputmbm
        push 1
        pop rcx
        mov esi, 4096
        mov rdi, r14
        mov rdx, rbx
        mov r8, r15
        call _ZL16cmm_string_write9CmmOutputmbm
        test al, al
        je cmm_LBB21_19
        mov eax, dword[mode]
        cmp eax, 1
        je cmm_LBB21_8
        cmp dword[select_list], 0
        jne cmm_LBB21_9
cmm_LBB21_8:
        mov byte[rbp - 4127], 116
cmm_LBB21_9:
        cmp eax, 2
        jne cmm_LBB21_13
        push 47
        pop rsi
        mov rdi, rbx
        call _ZL11cmm_strrchrPKhh
        mov eax, eax
        cmp byte[rbx + rax], 84
        jne cmm_LBB21_13
        cmp byte[rbx + rax + 1], 95
        jne cmm_LBB21_13
        mov byte[rbp - 4127], 116
cmm_LBB21_13:
        lea rdx, [cmm_L_str_29]
        push 10
        pop rdi
        push 26
        pop rsi
        lea rcx, [rbp - 4128]
        xor r8d, r8d
        call cmm_call
        test eax, eax
        jle cmm_LBB21_15
        and eax, 2147483647
        mov rdi, rax
        call wait_result
        test eax, eax
        je cmm_LBB21_25
cmm_LBB21_15:
        lea rax, [cmm_L_str_30]
        mov qword[notice], rax
        jmp cmm_LBB21_26
cmm_LBB21_16:
        mov rdi, r14
        call install_skin
        test eax, eax
        je cmm_LBB21_20
        lea rax, [cmm_L_str_26]
        jmp cmm_LBB21_18
cmm_LBB21_19:
        lea rax, [cmm_L_str_28]
cmm_LBB21_18:
        mov qword[notice], rax
        jmp cmm_LBB21_27
cmm_LBB21_20:
        call _Z13load_settingsv
        test eax, eax
        je cmm_LBB21_24
        lea rdi, [_ZL5style]
        lea rsi, [cmm_L_str_4]
        mov rdx, r14
        call _Z3putPKcS0_S0_
        test eax, eax
        je cmm_LBB21_24
        call _Z6commitv
        test eax, eax
        je cmm_LBB21_24
        call _Z5savedv
cmm_LBB21_24:
        cmp dword[tabs], 1
        je cmm_LBB21_5
        jmp cmm_LBB21_27
cmm_LBB21_25:
        call _Z5savedv
cmm_LBB21_26:
        call _Z7previewv
cmm_LBB21_27:
        add rsp, 4104
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_Z17EventSetWallpModejjj:
        push rbp
        mov rbp, rsp
        or edi, esi
        or edi, edx
        je cmm_LBB22_2
        xor eax, eax
        test esi, esi
        setne al
        test edx, edx
        push 2
        pop rcx
        cmove ecx, eax
        mov dword[mode], ecx
cmm_LBB22_2:
        pop rbp
        jmp _Z10EventApplyv
_Z13EventOpenFilev:
        push rbp
        mov rbp, rsp
        mov eax, dword[tabs]
        cmp eax, 2
        je cmm_LBB23_11
        cmp eax, 1
        je cmm_LBB23_7
        test eax, eax
        jne cmm_LBB23_17
        mov eax, dword[select_list]
        cmp eax, dword[list+8]
        jae cmm_LBB23_4
        mov rcx, qword[list]
        mov rcx, qword[rcx + 8*rax]
        jmp cmm_LBB23_6
cmm_LBB23_7:
        mov eax, dword[select_list]
        cmp eax, dword[list+8]
        jae cmm_LBB23_8
        mov rcx, qword[list]
        mov rcx, qword[rcx + 8*rax]
        jmp cmm_LBB23_10
cmm_LBB23_11:
        mov eax, dword[select_list]
        test rax, rax
        je cmm_LBB23_18
        cmp eax, dword[list+8]
        jae cmm_LBB23_13
        mov rcx, qword[list]
        mov rdx, qword[rcx + 8*rax]
        jmp cmm_LBB23_15
cmm_LBB23_8:
        xor ecx, ecx
cmm_LBB23_10:
        lea rdx, [cmm_L_str_29]
        jmp cmm_LBB23_16
cmm_LBB23_4:
        xor ecx, ecx
cmm_LBB23_6:
        lea rdx, [cmm_L_str_31]
        jmp cmm_LBB23_16
cmm_LBB23_13:
        xor edx, edx
cmm_LBB23_15:
        lea rcx, [cmm_L_str_32]
cmm_LBB23_16:
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call cmm_call
        test eax, eax
        jg cmm_LBB23_18
cmm_LBB23_17:
        lea rax, [cmm_L_str_33]
        mov qword[notice], rax
cmm_LBB23_18:
        pop rbp
        ret
_Z10EventSetSsv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[select_list]
        xor esi, esi
        cmp eax, dword[list+8]
        jae cmm_LBB24_1
        mov rcx, qword[list]
        mov rbx, qword[rcx + 8*rax]
        jmp cmm_LBB24_3
cmm_LBB24_1:
        xor ebx, ebx
cmm_LBB24_3:
        mov ecx, dword[minutes]
        push 10
        pop rdi
        cmp ecx, 10
        jl cmm_LBB24_5
        mov eax, ecx
        xor edx, edx
        div edi
        add al, 48
        mov byte[rbp - 11], al
        push 1
        pop rsi
cmm_LBB24_5:
        mov eax, ecx
        cdq
        idiv edi
        add dl, 48
        mov eax, esi
        mov byte[rbp + rax - 11], dl
        mov byte[rbp + rax - 10], 0
        lea rax, [cmm_L_str_25]
        mov qword[notice], rax
        call _Z13load_settingsv
        test eax, eax
        je cmm_LBB24_11
        lea rdi, [_ZL13saver_section]
        lea rsi, [cmm_L_str_7]
        mov rdx, rbx
        call _Z3putPKcS0_S0_
        test eax, eax
        je cmm_LBB24_11
        lea rdi, [_ZL13saver_section]
        lea rsi, [cmm_L_str_8]
        lea rdx, [rbp - 11]
        call _Z3putPKcS0_S0_
        test eax, eax
        je cmm_LBB24_11
        call _Z6commitv
        test eax, eax
        je cmm_LBB24_11
        push 13
        pop rdi
        push 125
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB24_11
        call _Z5savedv
cmm_LBB24_11:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z19SelectList_DrawLinei:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 40
        mov ebx, edi
        mov r15d, dword[select_list+4]
        add r15d, edi
        cmp r15d, dword[list+8]
        jae cmm_LBB25_1
        mov rax, qword[list]
        mov ecx, r15d
        mov r14, qword[rax + 8*rcx]
        jmp cmm_LBB25_3
cmm_LBB25_1:
        xor r14d, r14d
cmm_LBB25_3:
        push 47
        pop rsi
        mov rdi, r14
        call _ZL11cmm_strrchrPKhh
        mov edx, eax
        add rdx, r14
        lea rdi, [rbp - 64]
        push 31
        pop rsi
        push 30
        pop r8
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        test r15d, r15d
        jne cmm_LBB25_5
        cmp dword[tabs], 2
        lea rax, [cmm_L_str_34]
        lea rdx, [cmm_L_str_35]
        cmove rdx, rax
        lea rdi, [rbp - 64]
        push 31
        pop rsi
        push -1
        pop r8
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
cmm_LBB25_5:
        imul ebx, ebx, 22
        mov eax, dword[select_list]
        cmp eax, r15d
        jne cmm_LBB25_7
        lea esi, [rbx + 51]
        push 9
        pop rdi
        push 22
        pop rcx
        mov edx, 258
        mov r8d, 3303044
        call _ZL7DrawBariiiij
        mov eax, dword[select_list]
cmm_LBB25_7:
        add ebx, 54
        cmp eax, r15d
        mov eax, 16777215
        mov edx, 1184274
        cmove edx, eax
        push 16
        pop rdi
        lea rcx, [rbp - 64]
        mov esi, ebx
        call draw_text
        add rsp, 40
        pop rbx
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
cmm_LBB26_1:
        cmp rsi, rcx
        jge cmm_LBB26_6
        mov r11, rax
cmm_LBB26_3:
        cmp r11, rdx
        jge cmm_LBB26_4
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
        jmp cmm_LBB26_3
cmm_LBB26_4:
        inc rsi
        add rdi, r9
        jmp cmm_LBB26_1
cmm_LBB26_6:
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
        lea rcx, [cmm_L_str_36]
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
        lea r12, [_ZL5pages.rel]
        push 8
        pop rbx
        mov r14d, ebx
        mov r13, r12
cmm_LBB29_1:
        cmp r15, 3
        je cmm_LBB29_2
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
        jmp cmm_LBB29_1
cmm_LBB29_2:
        push 8
        pop rdi
        push 50
        pop rsi
        mov edx, 260
        mov ecx, 354
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        xor ebx, ebx
cmm_LBB29_3:
        cmp ebx, 16
        je cmm_LBB29_5
        mov eax, dword[select_list+4]
        add eax, ebx
        cmp eax, dword[list+8]
        jge cmm_LBB29_5
        mov edi, ebx
        call _Z19SelectList_DrawLinei
        inc ebx
        jmp cmm_LBB29_3
cmm_LBB29_5:
        mov eax, dword[tabs]
        test eax, eax
        je cmm_LBB29_13
        cmp eax, 1
        jne cmm_LBB29_20
        lea rax, [thumbnail]
        lea rcx, [frame+113168]
        xor edx, edx
cmm_LBB29_8:
        cmp rdx, 180
        je cmm_LBB29_15
        xor esi, esi
cmm_LBB29_10:
        cmp rsi, 240
        je cmm_LBB29_11
        mov edi, dword[rax + 4*rsi]
        mov dword[rcx + 4*rsi], edi
        inc rsi
        jmp cmm_LBB29_10
cmm_LBB29_11:
        inc rdx
        add rax, 960
        add rcx, 2240
        jmp cmm_LBB29_8
cmm_LBB29_15:
        lea rcx, [cmm_L_str_42]
        mov ebx, 292
        mov edi, 292
        mov esi, 242
        mov edx, 1184274
        call draw_text
        lea r15, [_ZL5modes.rel]
        xor r12d, r12d
        push 78
        pop r14
        mov r13, r15
cmm_LBB29_16:
        cmp r12, 3
        je cmm_LBB29_17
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
        jmp cmm_LBB29_16
cmm_LBB29_17:
        lea rcx, [cmm_L_str_43]
        mov edi, 292
        mov esi, 304
        mov edx, 240
        xor r8d, r8d
        call _Z6buttoniiiPKci
        lea rcx, [cmm_L_str_44]
        mov edi, 292
        mov esi, 344
        jmp cmm_LBB29_18
cmm_LBB29_13:
        lea rdx, [colors]
        push 13
        pop rdi
        push 120
        pop rsi
        push 40
        pop rcx
        xor r8d, r8d
        call cmm_call
        lea rcx, [cmm_L_str_37]
        push 56
        pop rsi
        mov edi, 292
        mov edx, 1184274
        call draw_text
        mov r8d, dword[colors]
        push 86
        pop rsi
        mov edi, 292
        mov edx, 240
        mov ecx, 134
        call _ZL7DrawBariiiij
        mov r8d, dword[colors+4]
        push 88
        pop rsi
        push 26
        pop rcx
        mov edi, 294
        mov edx, 236
        call _ZL7DrawBariiiij
        mov edx, dword[colors+16]
        lea rcx, [cmm_L_str_38]
        push 93
        pop rsi
        mov edi, 302
        call draw_text
        mov r8d, dword[colors+20]
        push 114
        pop rsi
        push 104
        pop rbx
        mov edi, 294
        mov edx, 236
        mov ecx, ebx
        call _ZL7DrawBariiiij
        mov edx, dword[colors+32]
        lea rcx, [cmm_L_str_39]
        mov edi, 304
        mov esi, 130
        call draw_text
        mov ecx, dword[colors+24]
        lea rdi, [frame+373056]
        push 28
        pop r8
        xor esi, esi
        mov edx, ebx
        call draw_button
        mov edx, dword[colors+28]
        lea rcx, [cmm_L_str_40]
        mov edi, 332
        mov esi, 172
        call draw_text
        lea rcx, [cmm_L_str_41]
        mov edi, 292
        mov esi, 244
cmm_LBB29_18:
        mov edx, 240
        jmp cmm_LBB29_21
cmm_LBB29_20:
        call _Z12draw_timeoutv
        lea rcx, [cmm_L_str_44]
        push 112
        pop rbx
        mov edi, 292
        mov esi, 128
        mov edx, ebx
        xor r8d, r8d
        call _Z6buttoniiiPKci
        lea rcx, [cmm_L_str_45]
        mov edi, 420
        mov esi, 128
        mov edx, ebx
cmm_LBB29_21:
        xor r8d, r8d
        call _Z6buttoniiiPKci
        mov rcx, qword[notice]
        push 12
        pop rdi
        mov esi, 416
        mov edx, 1184274
        call draw_text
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
        js cmm_LBB30_5
        cmp edi, dword[list+8]
        jge cmm_LBB30_5
        mov dword[select_list], edi
        mov eax, dword[select_list+4]
        cmp edi, eax
        setge dl
        cmovl eax, edi
        lea ecx, [rax + 16]
        cmp edi, ecx
        setl sil
        test dl, sil
        jne cmm_LBB30_4
        lea edx, [rdi - 15]
        cmp edi, ecx
        cmovge eax, edx
        mov dword[select_list+4], eax
cmm_LBB30_4:
        lea rax, [cmm_L_str_23]
        mov qword[notice], rax
        cmp dword[tabs], 2
        jne cmm_LBB30_6
cmm_LBB30_5:
        pop rbp
        ret
cmm_LBB30_6:
        pop rbp
        jmp _Z10EventApplyv
_Z5clickjj:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov ebx, edi
        lea eax, [r14 - 8]
        cmp eax, 28
        setae cl
        lea eax, [rbx - 8]
        cmp eax, 546
        setae dl
        or dl, cl
        jne cmm_LBB31_1
        mov cx, 182
        xor edx, edx
        div cx
        movzx edi, ax
        pop rbx
        pop r14
        pop rbp
        jmp _Z9SelectTabi
cmm_LBB31_1:
        cmp eax, 260
        setae cl
        lea eax, [r14 - 51]
        cmp eax, 352
        setae dl
        or dl, cl
        jne cmm_LBB31_2
        mov cx, 22
        xor edx, edx
        div cx
        movzx edi, ax
        add edi, dword[select_list+4]
        pop rbx
        pop r14
        pop rbp
        jmp _Z6choosei
cmm_LBB31_2:
        lea eax, [rbx - 532]
        cmp eax, -240
        jb cmm_LBB31_18
        mov eax, dword[tabs]
        test eax, eax
        setne cl
        lea edx, [r14 - 244]
        cmp edx, 28
        setae dl
        or dl, cl
        jne cmm_LBB31_5
        call _Z13EventOpenFilev
        mov eax, dword[tabs]
cmm_LBB31_5:
        cmp eax, 1
        jne cmm_LBB31_12
        lea eax, [r14 - 264]
        cmp eax, 27
        ja cmm_LBB31_8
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
        jmp cmm_LBB31_12
cmm_LBB31_8:
        lea eax, [r14 - 304]
        cmp eax, 27
        ja cmm_LBB31_10
        call _Z22EventSelectWallpFolderv
        jmp cmm_LBB31_12
cmm_LBB31_10:
        lea eax, [r14 - 344]
        cmp eax, 27
        ja cmm_LBB31_12
        call _Z13EventOpenFilev
cmm_LBB31_12:
        cmp dword[tabs], 2
        jne cmm_LBB31_18
        lea eax, [r14 - 80]
        cmp eax, 29
        ja cmm_LBB31_15
        imul eax, ebx, 89
        add eax, -25988
        mov cx, 239
        xor edx, edx
        div cx
        inc eax
        movzx eax, ax
        mov dword[minutes], eax
        jmp cmm_LBB31_18
cmm_LBB31_15:
        add r14d, -128
        cmp r14d, 27
        ja cmm_LBB31_18
        cmp ebx, 403
        ja cmm_LBB31_17
        pop rbx
        pop r14
        pop rbp
        jmp _Z13EventOpenFilev
cmm_LBB31_17:
        cmp ebx, 420
        jb cmm_LBB31_18
        pop rbx
        pop r14
        pop rbp
        jmp _Z10EventSetSsv
cmm_LBB31_18:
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
        xor edi, edi
        call _Z9SelectTabi
        push 15
        pop rbx
        push -1
        pop r14
        mov r15, -9223372036854775792
cmm_LBB32_1:
        call _Z11draw_windowv
        mov esi, 2075
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, r15
        jne cmm_LBB32_35
        mov r13, rax
        test r13b, 1
        je cmm_LBB32_29
        call key_event
        mov r12d, eax
        shr r12d, 8
        cmp r12d, 1
        je cmm_LBB32_35
        add eax, -15104
        cmp eax, 767
        ja cmm_LBB32_6
        lea edi, [r12 - 59]
        call _Z9SelectTabi
cmm_LBB32_6:
        cmp r12d, 336
        je cmm_LBB32_16
        cmp r12d, 327
        je cmm_LBB32_12
        cmp r12d, 328
        je cmm_LBB32_14
        cmp r12d, 335
        je cmm_LBB32_13
        cmp r12d, 15
        jne cmm_LBB32_18
        mov eax, dword[tabs]
        lea edi, [rax + 1]
        cmp eax, 2
        mov eax, 0
        cmove edi, eax
        call _Z9SelectTabi
        jmp cmm_LBB32_18
cmm_LBB32_12:
        xor edi, edi
        jmp cmm_LBB32_17
cmm_LBB32_13:
        mov edi, dword[list+8]
        jmp cmm_LBB32_15
cmm_LBB32_14:
        mov edi, dword[select_list]
cmm_LBB32_15:
        dec edi
        jmp cmm_LBB32_17
cmm_LBB32_16:
        mov edi, dword[select_list]
        inc edi
cmm_LBB32_17:
        call _Z6choosei
cmm_LBB32_18:
        cmp r12d, 331
        sete cl
        mov eax, dword[minutes]
        cmp eax, 2
        setge dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB32_21
        dec eax
        jmp cmm_LBB32_20
cmm_LBB32_21:
        cmp r12d, 333
        sete cl
        cmp eax, 90
        setl dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB32_23
        inc eax
cmm_LBB32_20:
        mov dword[minutes], eax
cmm_LBB32_29:
        test r13b, 2
        je cmm_LBB32_32
        call click_event
        cmp eax, -1
        je cmm_LBB32_32
        movzx edi, ax
        shr eax, 16
        mov esi, eax
        call _Z5clickjj
cmm_LBB32_32:
        test r13b, 8
        je cmm_LBB32_1
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB32_1
        mov eax, dword[select_list]
        setle cl
        movzx ecx, cl
        lea edi, [rax + 2*rcx]
        dec edi
        call _Z6choosei
        jmp cmm_LBB32_1
cmm_LBB32_23:
        cmp r12d, 57
        je cmm_LBB32_27
        cmp r12d, 28
        jne cmm_LBB32_29
        cmp dword[tabs], 2
        jne cmm_LBB32_28
        call _Z10EventSetSsv
        jmp cmm_LBB32_29
cmm_LBB32_27:
        call _Z13EventOpenFilev
        jmp cmm_LBB32_29
cmm_LBB32_28:
        call _Z10EventApplyv
        jmp cmm_LBB32_29
cmm_LBB32_35:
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
        je cmm_LBB33_1
        push -1
        pop rax
cmm_LBB33_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB33_3
        jmp cmm_LBB33_4
cmm_LBB33_1:
        xor eax, eax
cmm_LBB33_4:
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
        jne cmm_LBB34_1
        lea eax, [rcx + rcx]
        test ecx, ecx
        push 16
        pop rdi
        cmovne edi, eax
        mov dword[r14 + 12], edi
        shl rdi, 3
        call _ZL12cmm_allocatem
        mov ecx, dword[r14 + 8]
        mov rdx, qword[r14]
        xor esi, esi
cmm_LBB34_3:
        cmp rsi, rcx
        jae cmm_LBB34_4
        mov rdi, qword[rdx + 8*rsi]
        mov qword[rax + 8*rsi], rdi
        inc rsi
        jmp cmm_LBB34_3
cmm_LBB34_4:
        test rdx, rdx
        je cmm_LBB34_6
        mov esi, dword[rdx - 16]
        lea rdi, [_ZL8cmm_bins]
        mov r8, qword[rdi + 8*rsi]
        mov qword[rdx], r8
        mov qword[rdi + 8*rsi], rdx
cmm_LBB34_6:
        mov qword[r14], rax
        jmp cmm_LBB34_7
cmm_LBB34_1:
        mov rax, qword[r14]
cmm_LBB34_7:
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
cmm_LBB35_1:
        cmp rcx, rdi
        jae cmm_LBB35_4
        cmp ebx, 22
        je cmm_LBB35_13
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB35_1
cmm_LBB35_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB35_7
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB35_6
cmm_LBB35_7:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB35_8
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
        js cmm_LBB35_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB35_11
cmm_LBB35_8:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB35_11:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB35_6:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB35_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
cmm_LBB35_13:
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
cmm_LBB37_1:
        cmp dword[r14 + 8], ebx
        jbe cmm_LBB37_3
        mov rdi, r14
        call _ZN10collection3popEv
        jmp cmm_LBB37_1
cmm_LBB37_3:
        pop rbx
        pop r14
        pop rbp
        ret
        align 2, 0x90
_ZN9CmmVectorIPcE4dropEv:
        mov rax, qword[rdi]
        test rax, rax
        je cmm_LBB38_2
        push rbp
        mov rbp, rsp
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
        pop rbp
cmm_LBB38_2:
        and qword[rdi], 0
        and qword[rdi + 8], 0
        ret
        align 2, 0x90
_ZN10collection3popEv:
        mov eax, dword[rdi + 8]
        test eax, eax
        je cmm_LBB39_4
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi]
        lea edx, [rax - 1]
        mov dword[rdi + 8], edx
        mov rcx, qword[rcx + 8*rdx]
        test rcx, rcx
        je cmm_LBB39_3
        mov edx, dword[rcx - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdi, qword[rsi + 8*rdx]
        mov qword[rcx], rdi
        mov qword[rsi + 8*rdx], rcx
cmm_LBB39_3:
        pop rbp
cmm_LBB39_4:
        test eax, eax
        setne al
        ret
        align 16
_ZL8ini_path:
        db 47,83,69,84,84,73,78,71,83,47,83,89,83,84,69,77,46,73,78,73,0
cmm_L_str:
        db 83,97,118,101,100,32,111,110,32,82,65,77,32,100,105,115,107,32,117,110,116,105,108,32,115,104,117,116,100,111,119,110,46,0
cmm_L_str_1:
        db 83,101,116,116,105,110,103,115,32,115,97,118,101,100,46,0
_ZL5style:
        db 115,116,121,108,101,0
cmm_L_str_2:
        db 100,101,102,97,117,108,116,95,115,107,105,110,0
cmm_L_str_3:
        db 100,101,102,97,117,108,116,95,119,97,108,108,112,0
cmm_L_str_4:
        db 115,107,105,110,0
cmm_L_str_5:
        db 98,103,95,112,97,114,97,109,0
_ZL13saver_section:
        db 115,99,114,101,101,110,115,97,118,101,114,0
cmm_L_str_6:
        db 97,118,97,105,108,97,98,108,101,0
cmm_L_str_7:
        db 112,114,111,103,114,97,109,0
cmm_L_str_8:
        db 116,105,109,101,111,117,116,0
cmm_L_str_9:
        db 51,100,47,99,114,111,119,110,115,99,114,124,100,101,109,111,115,47,119,101,98,124,100,101,109,111,115,47,122,101,114,111,108,105,110,101,124,100,101,109,111,115,47,115,112,105,114,97,108,0
cmm_L_str_10:
        db 115,107,110,0
cmm_L_str_11:
        db 112,110,103,0
cmm_L_str_12:
        db 106,112,103,0
cmm_L_str_13:
        db 106,112,101,103,0
cmm_L_str_14:
        db 98,109,112,0
cmm_L_str_15:
        db 103,105,102,0
cmm_L_str_16:
        db 112,99,120,0
cmm_L_str_17:
        db 116,103,97,0
cmm_L_str_18:
        db 112,112,109,0
cmm_L_str_19:
        db 47,83,89,83,47,68,69,70,65,85,76,84,46,83,75,78,0
cmm_L_str_20:
        db 47,83,89,83,47,72,79,77,69,46,80,78,71,0
cmm_L_str_21:
        db 47,75,79,76,73,66,82,73,79,83,47,82,69,83,47,83,75,73,78,83,0
cmm_L_str_22:
        db 47,75,79,76,73,66,82,73,79,83,47,82,69,83,47,87,65,76,76,80,65,80,69,82,83,0
cmm_L_str_23:
        db 1 dup 0
cmm_L_str_24:
        db 47,115,121,115,47,0
cmm_L_str_25:
        db 67,111,117,108,100,32,110,111,116,32,115,97,118,101,32,115,101,116,116,105,110,103,115,46,0
cmm_L_str_26:
        db 67,97,110,110,111,116,32,108,111,97,100,32,115,107,105,110,46,0
cmm_L_str_27:
        db 92,115,32,0
cmm_L_str_28:
        db 80,97,116,104,32,116,111,111,32,108,111,110,103,32,102,111,114,32,75,73,86,46,0
cmm_L_str_29:
        db 47,115,121,115,47,109,101,100,105,97,47,107,105,118,0
cmm_L_str_30:
        db 67,111,117,108,100,32,110,111,116,32,97,112,112,108,121,32,111,114,32,115,97,118,101,32,116,104,101,32,119,97,108,108,112,97,112,101,114,46,0
cmm_L_str_31:
        db 47,115,121,115,47,115,107,105,110,99,102,103,0
cmm_L_str_32:
        db 64,115,115,0
cmm_L_str_33:
        db 67,97,110,110,111,116,32,111,112,101,110,32,115,101,108,101,99,116,105,111,110,46,0
cmm_L_str_34:
        db 91,68,105,115,97,98,108,101,93,0
cmm_L_str_35:
        db 91,68,101,102,97,117,108,116,93,0
cmm_L_str_36:
        db 87,97,105,116,32,105,110,32,109,105,110,117,116,101,115,0
        align 4
_ZL5pages.rel:
        dd cmm_L_str_46-_ZL5pages.rel
        dd cmm_L_str_47-_ZL5pages.rel
        dd cmm_L_str_48-_ZL5pages.rel
cmm_L_str_37:
        db 67,111,109,112,111,110,101,110,116,115,32,80,114,101,118,105,101,119,0
cmm_L_str_38:
        db 87,105,110,100,111,119,0
cmm_L_str_39:
        db 87,105,110,100,111,119,32,116,101,120,116,0
cmm_L_str_40:
        db 66,117,116,116,111,110,0
cmm_L_str_41:
        db 83,107,105,110,32,67,111,110,102,105,103,0
cmm_L_str_42:
        db 80,105,99,116,117,114,101,32,77,111,100,101,0
        align 4
_ZL5modes.rel:
        dd cmm_L_str_49-_ZL5modes.rel
        dd cmm_L_str_50-_ZL5modes.rel
        dd cmm_L_str_51-_ZL5modes.rel
cmm_L_str_43:
        db 83,101,108,101,99,116,32,102,111,108,100,101,114,0
cmm_L_str_44:
        db 86,105,101,119,0
cmm_L_str_45:
        db 83,101,116,0
cmm_L_str_46:
        db 83,107,105,110,115,0
cmm_L_str_47:
        db 87,97,108,108,112,97,112,101,114,115,0
cmm_L_str_48:
        db 83,99,114,101,101,110,115,97,118,101,114,0
cmm_L_str_49:
        db 83,116,114,101,116,99,104,0
cmm_L_str_50:
        db 84,105,108,101,100,0
cmm_L_str_51:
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
        align 4
select_list:
        rb 8
        align 16
data:
        rb 4096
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
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
