; Generated native x86-64 assembly.
soko_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 3047424
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js soko_LBB0_61
        mov r14, rax
        mov edi, 320
        mov esi, 200
        call place
        test eax, eax
        je soko_LBB0_61
        mov qword[pixels], r14
        lea rdi, [soko_L_str]
        lea rsi, [skin]
        mov edx, 11520
        call load_bounded
        cmp rax, 11520
        jne soko_LBB0_8
        mov eax, dword[used]
        test rbx, rbx
        je soko_LBB0_9
        lea rcx, [filename]
soko_LBB0_5:
        cmp rax, 4094
        ja soko_LBB0_9
        mov dl, byte[rbx + rax]
        test dl, dl
        je soko_LBB0_9
        mov byte[rax + rcx], dl
        inc rax
        mov dword[used], eax
        jmp soko_LBB0_5
soko_LBB0_8:
        lea rax, [soko_L_str_1]
        mov qword[notice], rax
        jmp soko_LBB0_10
soko_LBB0_9:
        mov eax, eax
        lea rcx, [filename]
        mov byte[rax + rcx], 0
        call open_set
soko_LBB0_10:
        push 15
        pop rbx
        push 3
        pop r14
        push -1
        pop r15
        push -1
        pop r13
soko_LBB0_11:
        call redraw
        mov rdi, rbx
        mov rsi, r14
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js soko_LBB0_61
        mov r12, rax
        test r12b, 1
        je soko_LBB0_16
        call key_event
        test ax, ax
        js soko_LBB0_16
        cmp dword[result], 0
        je soko_LBB0_23
soko_LBB0_15:
        call back
soko_LBB0_16:
        test r12b, 2
        je soko_LBB0_11
        call click_event
        test eax, eax
        js soko_LBB0_11
        cmp dword[result], 0
        je soko_LBB0_20
        call back
        jmp soko_LBB0_11
soko_LBB0_20:
        mov ecx, eax
        movzx edx, cx
        shr eax, 16
        cmp byte[playing], 0
        jne soko_LBB0_11
        mov esi, ecx
        and esi, 2146435072
        cmp esi, 10485760
        sete sil
        lea edi, [rdx - 10]
        cmp edi, 300
        setb dil
        and dil, sil
        cmp dil, 1
        jne soko_LBB0_34
        mov byte[editing], 1
        jmp soko_LBB0_11
soko_LBB0_23:
        mov edx, eax
        shr edx, 8
        and edx, 127
        cmp byte[playing], 1
        jne soko_LBB0_30
        cmp edx, 1
        je soko_LBB0_55
        cmp edx, 80
        je soko_LBB0_53
        cmp edx, 72
        je soko_LBB0_49
        cmp edx, 75
        je soko_LBB0_51
        cmp edx, 77
        je soko_LBB0_50
        cmp edx, 71
        je soko_LBB0_15
        jmp soko_LBB0_16
soko_LBB0_30:
        movzx ecx, al
        cmp byte[editing], 1
        jne soko_LBB0_36
        cmp edx, 28
        je soko_LBB0_46
        cmp edx, 1
        jne soko_LBB0_47
        mov byte[editing], 0
        jmp soko_LBB0_16
soko_LBB0_34:
        lea esi, [rcx - 11796480]
        cmp esi, 983040
        setb sil
        lea edi, [rdx - 130]
        cmp edi, 66
        setb dil
        and dil, sil
        cmp dil, 1
        jne soko_LBB0_39
        call open_set
        jmp soko_LBB0_11
soko_LBB0_36:
        cmp edx, 1
        je soko_LBB0_61
        cmp edx, 73
        sete al
        mov edi, dword[page]
        cmp edi, 10
        setge sil
        and sil, al
        cmp sil, 1
        jne soko_LBB0_41
        add edi, -10
        mov dword[page], edi
        jmp soko_LBB0_16
soko_LBB0_39:
        add ecx, -2949120
        cmp ecx, 6553600
        setb cl
        add edx, -40
        cmp edx, 270
        setb dl
        and dl, cl
        cmp dl, 1
        jne soko_LBB0_11
        add eax, -45
        xor edx, edx
        push 10
        pop rcx
        div ecx
        add eax, dword[page]
        mov edi, eax
        call select_level
        jmp soko_LBB0_11
soko_LBB0_41:
        cmp edx, 81
        jne soko_LBB0_44
        lea eax, [rdi + 10]
        cmp eax, dword[level_count]
        jge soko_LBB0_44
        mov dword[page], eax
        jmp soko_LBB0_16
soko_LBB0_44:
        lea eax, [rcx - 48]
        cmp eax, 9
        ja soko_LBB0_57
        add edi, eax
        jmp soko_LBB0_56
soko_LBB0_46:
        call open_set
        jmp soko_LBB0_16
soko_LBB0_47:
        cmp edx, 14
        sete sil
        mov edi, dword[used]
        mov edx, edi
        test edi, edi
        setne dil
        and dil, sil
        cmp dil, 1
        jne soko_LBB0_59
        dec edx
        mov dword[used], edx
        lea rax, [filename]
        mov byte[rdx + rax], 0
        jmp soko_LBB0_16
soko_LBB0_49:
        xor edi, edi
        mov esi, r13d
        jmp soko_LBB0_54
soko_LBB0_50:
        push 1
        pop rdi
        jmp soko_LBB0_52
soko_LBB0_51:
        mov edi, r13d
soko_LBB0_52:
        xor esi, esi
        jmp soko_LBB0_54
soko_LBB0_53:
        xor edi, edi
        push 1
        pop rsi
soko_LBB0_54:
        call move_player
        mov dword[result], eax
        jmp soko_LBB0_16
soko_LBB0_55:
        mov edi, dword[current]
soko_LBB0_56:
        call select_level
        jmp soko_LBB0_16
soko_LBB0_57:
        cmp ecx, 32
        jne soko_LBB0_16
        mov byte[editing], 1
        jmp soko_LBB0_16
soko_LBB0_59:
        cmp ecx, 32
        setae sil
        cmp ecx, 127
        setne cl
        and cl, sil
        cmp edx, 4095
        setb sil
        and sil, cl
        cmp sil, 1
        jne soko_LBB0_16
        lea rcx, [rdx + 1]
        mov dword[used], ecx
        lea rcx, [filename]
        mov byte[rdx + rcx], al
        mov byte[rdx + rcx + 1], 0
        jmp soko_LBB0_16
soko_LBB0_61:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
place:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp edi, 129
        mov r15d, 128
        cmovae r15d, edi
        cmp edi, 1025
        setae al
        cmp esi, 745
        setae cl
        xor r14d, r14d
        or cl, al
        jne soko_LBB1_3
        mov ebx, esi
        mov eax, 1024
        sub eax, r15d
        cmp edi, 875
        mov esi, 150
        cmovae esi, eax
        mov edx, ebx
        shl edx, 16
        mov eax, 48758784
        sub eax, edx
        or edx, r15d
        cmp ebx, 695
        mov ecx, 3276800
        cmovae ecx, eax
        or ecx, esi
        xor r14d, r14d
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        js soko_LBB1_3
        mov dword[W], r15d
        mov dword[H], ebx
        push 1
        pop r14
soko_LBB1_3:
        mov eax, r14d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
open_set:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        and dword[page], 0
        and qword[notice], 0
        mov byte[editing], 0
        mov eax, dword[used]
        test eax, eax
        je soko_LBB2_5
        xor edx, edx
        cmp byte[filename], 47
        push 22
        pop rcx
        cmove ecx, edx
        add eax, ecx
        cmp eax, 4095
        ja soko_LBB2_4
        mov ebx, ecx
        lea r14, [path]
        lea rsi, [soko_L_str_2]
        mov rdi, r14
        mov rdx, rbx
        call memcpy
        add rbx, r14
        mov edx, dword[used]
        inc edx
        lea rsi, [filename]
        mov rdi, rbx
        call memcpy
        lea rsi, [lev_buffer]
        mov edx, 131072
        mov rdi, r14
        call load_bounded
        test rax, rax
        jle soko_LBB2_4
        mov edi, eax
        call load_levels
        test eax, eax
        jne soko_LBB2_10
soko_LBB2_4:
        lea rax, [soko_L_str_3]
        mov qword[notice], rax
        and dword[used], 0
        mov byte[filename], 0
soko_LBB2_5:
        movaps xmm0, dqword[soko_L__const_standard_file+16]
        lea rbx, [rbp - 80]
        movaps dqword[rbx + 16], xmm0
        movaps xmm0, dqword[soko_L__const_standard_file]
        movaps dqword[rbx], xmm0
        mov byte[rbx + 32], 0
        xor r15d, r15d
        push -6
        pop r12
        lea r13, [lev_buffer]
        xor r14d, r14d
soko_LBB2_6:
        test r12d, r12d
        je soko_LBB2_7
        lea eax, [r12 + 58]
        mov byte[rbp - 53], al
        mov esi, r14d
        add rsi, r13
        mov edx, 131072
        sub edx, r14d
        mov rdi, rbx
        call load_bounded
        test rax, rax
        cmovle rax, r15
        add eax, r14d
        inc r12d
        mov r14d, eax
        jmp soko_LBB2_6
soko_LBB2_7:
        test r14d, r14d
        je soko_LBB2_9
        mov edi, r14d
        call load_levels
        test eax, eax
        jne soko_LBB2_10
soko_LBB2_9:
        and dword[level_count], 0
        lea rax, [soko_L_str_4]
        mov qword[notice], rax
soko_LBB2_10:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
redraw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov edx, dword[W]
        mov ecx, dword[H]
        mov r14d, 11189196
        xor edi, edi
        xor esi, esi
        mov r8d, 11189196
        call box
        cmp byte[playing], 1
        jne soko_LBB3_30
        mov edi, dword[current]
        call level_name
        push 43
        pop rdi
        push 9
        pop rsi
        mov rdx, rax
        mov ecx, 5112039
        call label6
        mov eax, dword[result]
        test eax, eax
        je soko_LBB3_3
        cmp dword[W], 300
        mov ecx, 135
        push 5
        pop rdi
        cmovge edi, ecx
        cmp eax, 1
        lea rax, [soko_L_str_5]
        lea rdx, [soko_L_str_6]
        cmove rdx, rax
        push 25
        pop rsi
        mov ecx, 11272192
        jmp soko_LBB3_5
soko_LBB3_30:
        mov r15b, byte[editing]
        test r15b, r15b
        mov eax, 14737632
        cmovne r14d, eax
        push 10
        pop rbx
        push 16
        pop rcx
        mov edi, ebx
        mov esi, 160
        mov edx, 300
        mov r8d, r14d
        call box
        mov eax, dword[used]
        test eax, eax
        je soko_LBB3_32
        xor ecx, ecx
        sub eax, 48
        cmovb eax, ecx
        lea rdx, [filename]
        add rdx, rax
        jmp soko_LBB3_33
soko_LBB3_3:
        cmp dword[used], 0
        je soko_LBB3_6
        lea rdx, [filename]
        push 43
        pop rdi
        push 25
        pop rsi
        mov ecx, 5112039
soko_LBB3_5:
        call label6
soko_LBB3_6:
        mov r11d, dword[width]
        mov r13d, dword[height]
        imul r13d, r11d
        mov r14d, dword[mode]
        xor ebx, ebx
        test r13d, r13d
        cmovle r13d, ebx
        mov r15d, dword[W]
        mov dword[rbp - 52], r11d
        mov dword[rbp - 60], r14d
soko_LBB3_7:
        cmp rbx, r13
        je soko_LBB3_38
        mov eax, ebx
        cdq
        idiv r11d
        mov r12d, edx
        shl r12d, 4
        shl eax, 4
        lea ecx, [rax + 40]
        mov dword[rbp - 56], ecx
        lea rcx, [field]
        movzx ecx, byte[rbx + rcx]
        cmp r14d, 243
        jne soko_LBB3_11
        lea edx, [rcx - 7]
        cmp edx, 8
        ja soko_LBB3_11
        mov ecx, edx
        lea rdx, [tile.nex]
soko_LBB3_16:
        movzx ecx, byte[rcx + rdx]
        jmp soko_LBB3_17
soko_LBB3_11:
        cmp r14d, 242
        jne soko_LBB3_14
        mov edx, ecx
        and edx, -4
        cmp edx, 8
        jne soko_LBB3_14
        add ecx, 3
soko_LBB3_17:
        cmp ecx, 15
        je soko_LBB3_24
        imul ecx, ecx, 768
        lea rdx, [skin]
        add rcx, rdx
        mov rdx, qword[pixels]
        mov esi, r15d
        imul esi, dword[rbp - 56]
        add esi, r12d
        add esi, 40
        add rsi, 3
        xor edi, edi
soko_LBB3_19:
        cmp edi, 16
        je soko_LBB3_24
        xor r8d, r8d
soko_LBB3_21:
        cmp r8, 16
        je soko_LBB3_22
        movzx r9d, word[rcx]
        movzx r10d, byte[rcx + 2]
        shl r10d, 16
        or r10d, r9d
        lea r9d, [rsi + r8]
        movsxd r9, r9d
        mov dword[rdx + 4*r9], r10d
        inc r8
        add rcx, 3
        jmp soko_LBB3_21
soko_LBB3_22:
        inc edi
        add rsi, r15
        jmp soko_LBB3_19
soko_LBB3_14:
        cmp cl, 7
        ja soko_LBB3_24
        mov ecx, ecx
        lea rdx, [tile.basic]
        jmp soko_LBB3_16
soko_LBB3_24:
        cmp r14d, 243
        jne soko_LBB3_29
        mov r14, r13
        lea rcx, [beams]
        mov r13b, byte[rbx + rcx]
        test r13b, 1
        je soko_LBB3_27
        lea edi, [r12 + 43]
        add eax, 47
        mov esi, eax
        push 16
        pop rdx
        push 2
        pop rcx
        mov r8d, 15327836
        call box
        mov r11d, dword[rbp - 52]
soko_LBB3_27:
        test r13b, 2
        mov r13, r14
        mov r14d, dword[rbp - 60]
        je soko_LBB3_29
        add r12d, 50
        mov edi, r12d
        mov esi, dword[rbp - 56]
        push 2
        pop rdx
        push 16
        pop rcx
        mov r8d, 15327836
        call box
        mov r11d, dword[rbp - 52]
soko_LBB3_29:
        inc rbx
        jmp soko_LBB3_7
soko_LBB3_32:
        lea rax, [soko_L_str_7]
        lea rdx, [soko_L_str_8]
        test r15b, r15b
        cmovne rdx, rax
soko_LBB3_33:
        push 15
        pop rdi
        mov esi, 164
        mov ecx, 1079856
        call label6
        push 66
        pop r15
        push 1
        pop r14
        mov edi, 130
        mov esi, 180
        mov edx, r15d
        mov ecx, r14d
        mov r8d, 16777215
        call box
        push 14
        pop r12
        mov edi, 130
        mov esi, 181
        mov edx, r14d
        mov ecx, r12d
        mov r8d, 16777215
        call box
        mov edi, 130
        mov esi, 194
        mov edx, r15d
        mov ecx, r14d
        mov r8d, 6846600
        call box
        mov edi, 195
        mov esi, 180
        mov edx, r14d
        mov ecx, r12d
        mov r8d, 6846600
        call box
        lea rdx, [soko_L_str_9]
        mov edi, 135
        mov esi, 184
        mov ecx, 1079856
        call label6
        xor r12d, r12d
        push 45
        pop r14
        push 65
        pop r13
soko_LBB3_34:
        cmp r12d, 10
        je soko_LBB3_36
        mov r15d, dword[page]
        add r15d, r12d
        cmp r15d, dword[level_count]
        jge soko_LBB3_36
        mov eax, r15d
        cdq
        push 100
        pop rcx
        idiv ecx
        cdq
        idiv ebx
        add dl, 48
        mov byte[rbp - 45], dl
        mov eax, r15d
        cdq
        idiv ebx
        cdq
        idiv ebx
        add dl, 48
        mov byte[rbp - 44], dl
        lea eax, [r12 + 48]
        mov byte[rbp - 43], al
        mov word[rbp - 42], 46
        push 40
        pop rdi
        mov esi, r14d
        lea rdx, [rbp - 45]
        mov ecx, 5112039
        call label6
        mov edi, r15d
        call level_name
        mov edi, r13d
        mov esi, r14d
        mov rdx, rax
        mov ecx, 5112039
        call label6
        inc r12d
        add r14d, ebx
        jmp soko_LBB3_34
soko_LBB3_36:
        lea rdx, [soko_L_str_10]
        push 40
        pop rdi
        mov esi, 148
        mov ecx, 5112039
        call label6
        mov rdx, qword[notice]
        test rdx, rdx
        je soko_LBB3_38
        push 10
        pop rdi
        push 25
        pop rsi
        mov ecx, 11272192
        call label6
soko_LBB3_38:
        mov edi, dword[W]
        mov esi, dword[H]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
load_levels:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4120
        xor esi, esi
        lea r8, [lev_buffer]
        xor r9d, r9d
soko_LBB4_1:
        mov r11d, edi
        sub r11d, r9d
        jbe soko_LBB4_38
        mov r10d, r9d
        movzx ebx, byte[r10 + r8]
        mov eax, ebx
        xor eax, 240
        mov ecx, r11d
        xor ecx, 1
        or ecx, eax
        je soko_LBB4_38
        xor eax, eax
        cmp rsi, 1024
        je soko_LBB4_43
        cmp r11d, 5
        jb soko_LBB4_43
        movzx ecx, byte[r10 + r8 + 1]
        test ecx, ecx
        je soko_LBB4_43
        movzx r14d, byte[r10 + r8 + 2]
        test r14d, r14d
        je soko_LBB4_43
        movzx r12d, byte[r10 + r8 + 3]
        lea edx, [r11 - 4]
        cmp edx, r12d
        jbe soko_LBB4_43
        cmp ebx, 241
        mov qword[rbp - 56], rsi
        mov dword[rbp - 44], edi
        je soko_LBB4_9
        cmp ebx, 243
        je soko_LBB4_13
        cmp ebx, 242
        jne soko_LBB4_43
        mov r15d, 3861
        jmp soko_LBB4_14
soko_LBB4_13:
        mov r15d, 65429
        jmp soko_LBB4_14
soko_LBB4_9:
        mov r15d, 223
soko_LBB4_14:
        lea rbx, [r12 + 4]
        lea rsi, [r10 + r8]
        add rsi, 4
        mov r13d, r12d
        xor edx, edx
soko_LBB4_15:
        cmp r13, rdx
        je soko_LBB4_19
        movzx edi, byte[rsi + rdx]
        test edi, edi
        je soko_LBB4_43
        cmp edi, 255
        je soko_LBB4_43
        inc rdx
        jmp soko_LBB4_15
soko_LBB4_19:
        mov rax, rbx
        add rax, r10
        cmp byte[r8 + rax], -1
        je soko_LBB4_20
        imul r14d, ecx
        xor r12d, r12d
soko_LBB4_22:
        mov ecx, ebx
        test r14d, r14d
        je soko_LBB4_28
        xor eax, eax
        cmp r11d, ebx
        je soko_LBB4_43
        add rcx, r10
        movzx esi, byte[r8 + rcx]
        cmp esi, 255
        je soko_LBB4_43
        mov ecx, esi
        shr ecx, 4
        mov r13d, esi
        and r13d, 15
        push 1
        pop rdx
        shl edx, cl
        cmp r13d, r14d
        jae soko_LBB4_43
        and edx, r15d
        je soko_LBB4_43
        inc r13d
        inc ebx
        and esi, -32
        cmp esi, 32
        mov eax, 0
        cmove eax, r13d
        add r12d, eax
        sub r14d, r13d
        jmp soko_LBB4_22
soko_LBB4_20:
        add r12d, 5
        mov ebx, r12d
        jmp soko_LBB4_37
soko_LBB4_28:
        cmp ebx, r11d
        jae soko_LBB4_33
        add rcx, r10
        movzx eax, byte[r8 + rcx]
        test eax, eax
        je soko_LBB4_32
        cmp eax, 15
        je soko_LBB4_32
        cmp eax, 79
        jne soko_LBB4_33
soko_LBB4_32:
        inc ebx
soko_LBB4_33:
        xor eax, eax
        cmp r12d, 1
        jne soko_LBB4_43
        cmp ebx, r11d
        je soko_LBB4_43
        mov ecx, ebx
        add r10, rcx
        inc ebx
        sete cl
        cmp byte[r8 + r10], -1
        jne soko_LBB4_43
        test cl, cl
        jne soko_LBB4_43
soko_LBB4_37:
        mov rsi, qword[rbp - 56]
        mov dword[rbp + 4*rsi - 4160], r9d
        inc rsi
        add ebx, r9d
        mov r9d, ebx
        mov edi, dword[rbp - 44]
        jmp soko_LBB4_1
soko_LBB4_38:
        test rsi, rsi
        je soko_LBB4_39
        lea rax, [level_offsets]
        xor ecx, ecx
soko_LBB4_41:
        cmp rsi, rcx
        je soko_LBB4_42
        mov edx, dword[rbp + 4*rcx - 4160]
        mov dword[rax], edx
        inc rcx
        add rax, 4
        jmp soko_LBB4_41
soko_LBB4_42:
        mov qword[level_data], r8
        mov dword[level_count], esi
        push 1
        pop rax
        jmp soko_LBB4_43
soko_LBB4_39:
        xor eax, eax
soko_LBB4_43:
        add rsp, 4120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        mov eax, dword[H]
        cmp ecx, eax
        cmovge ecx, eax
        add edx, edi
        mov r9d, dword[W]
        cmp edx, r9d
        cmovge edx, r9d
        movsxd rax, edi
        movsxd rdx, edx
        movsxd rsi, esi
        movsxd rdi, r9d
        movsxd rcx, ecx
        mov r9, rdi
        imul r9, rsi
        shl r9, 2
        shl rdi, 2
soko_LBB5_1:
        cmp rsi, rcx
        jge soko_LBB5_6
        mov r10, qword[pixels]
        add r10, r9
        mov r11, rax
soko_LBB5_3:
        cmp r11, rdx
        jge soko_LBB5_4
        mov dword[r10 + 4*r11], r8d
        inc r11
        jmp soko_LBB5_3
soko_LBB5_4:
        inc rsi
        add r9, rdi
        jmp soko_LBB5_1
soko_LBB5_6:
        pop rbp
        ret
label6:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, ecx
        mov r14, rdx
        mov r15d, esi
        mov r12d, edi
        call glyphs
        mov qword[rbp - 48], rax
        movsxd rcx, dword[W]
        mov eax, dword[H]
        movsxd rdi, r15d
        add r15d, 9
        mov esi, r12d
        imul rdi, rcx
        lea r8, [4*rsi]
        lea rdi, [r8 + 4*rdi]
        lea r8, [4*rcx]
soko_LBB6_1:
        movzx r9d, byte[r14]
        test r9, r9
        je soko_LBB6_12
        add rsi, 6
        cmp rsi, rcx
        jg soko_LBB6_12
        cmp r15d, eax
        jg soko_LBB6_12
        lea r9, [r9 + 8*r9]
        add r9, qword[rbp - 48]
        mov r10, rdi
        xor r11d, r11d
soko_LBB6_5:
        cmp r11, 9
        je soko_LBB6_13
        mov r12, qword[pixels]
        add r12, r10
        xor r13d, r13d
soko_LBB6_7:
        cmp r13, 6
        je soko_LBB6_8
        movzx edx, byte[r9 + r11]
        bt edx, r13d
        jae soko_LBB6_11
        mov dword[r12 + 4*r13], ebx
soko_LBB6_11:
        inc r13
        jmp soko_LBB6_7
soko_LBB6_8:
        inc r11
        add r10, r8
        jmp soko_LBB6_5
soko_LBB6_13:
        inc r14
        add rdi, 24
        jmp soko_LBB6_1
soko_LBB6_12:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
level_name:
        cmp edi, dword[level_count]
        jae soko_LBB7_1
        push rbp
        mov rbp, rsp
        movsxd rax, edi
        lea rcx, [level_offsets]
        mov ecx, dword[rcx + 4*rax]
        add rcx, qword[level_data]
        xor edx, edx
        lea rax, [level_name.title]
soko_LBB7_3:
        movzx esi, byte[rcx + 3]
        cmp rdx, rsi
        jae soko_LBB7_4
        mov sil, byte[rcx + rdx + 4]
        mov byte[rdx + rax], sil
        inc rdx
        jmp soko_LBB7_3
soko_LBB7_4:
        mov byte[rsi + rax], 0
        pop rbp
        ret
soko_LBB7_1:
        lea rax, [soko_L_str_7]
        ret
back:
        push rbp
        mov rbp, rsp
        xor eax, eax
        and dword[result], 0
        mov byte[editing], al
        mov byte[playing], al
        mov edi, 320
        mov esi, 200
        pop rbp
        jmp place
select_level:
        cmp edi, dword[level_count]
        jge soko_LBB9_16
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        jae soko_LBB9_11
        mov ebx, edi
        mov rax, qword[level_data]
        movsxd rcx, edi
        lea rdx, [level_offsets]
        mov edx, dword[rdx + 4*rcx]
        lea rcx, [rax + rdx]
        movzx eax, byte[rax + rdx + 3]
        cmp byte[rax + rcx + 4], -1
        je soko_LBB9_11
        add rax, rcx
        add rax, 4
        movzx edx, byte[rcx]
        mov dword[mode], edx
        movzx edi, byte[rcx + 1]
        mov dword[width], edi
        movzx esi, byte[rcx + 2]
        mov dword[height], esi
        mov ecx, esi
        imul ecx, edi
        xor edx, edx
        lea r8, [field]
soko_LBB9_4:
        cmp edx, ecx
        jge soko_LBB9_10
        movzx r10d, byte[rax]
        mov r9d, r10d
        and r9d, -32
        cmp r9d, 32
        jne soko_LBB9_7
        mov dword[player], edx
soko_LBB9_7:
        inc rax
        mov r9d, r10d
        shr r9b, 4
        and r10d, 15
        movsxd r11, edx
        add edx, r10d
        inc edx
        movsxd r10, edx
soko_LBB9_8:
        cmp r10, r11
        je soko_LBB9_4
        mov byte[r11 + r8], r9b
        inc r11
        jmp soko_LBB9_8
soko_LBB9_10:
        shl edi, 4
        add edi, 61
        shl esi, 4
        add esi, 62
        call place
        test eax, eax
        je soko_LBB9_11
        and qword[notice], 0
        mov byte[playing], 1
        mov dword[current], ebx
        xor eax, eax
        cmp dword[mode], 243
        jne soko_LBB9_14
        call lasers
soko_LBB9_14:
        mov dword[result], eax
        jmp soko_LBB9_15
soko_LBB9_11:
        lea rax, [soko_L_str_11]
        mov qword[notice], rax
        mov byte[playing], 0
soko_LBB9_15:
        add rsp, 8
        pop rbx
        pop rbp
soko_LBB9_16:
        ret
move_player:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov eax, dword[width]
        test eax, eax
        setle cl
        mov r15d, dword[height]
        test r15d, r15d
        setle dl
        xor ebx, ebx
        or dl, cl
        jne soko_LBB10_41
        mov r14d, dword[player]
        imul r15d, eax
        cmp r14d, r15d
        jae soko_LBB10_41
        mov r13d, esi
        test esi, esi
        je soko_LBB10_3
        test edi, edi
        jne soko_LBB10_41
        cmp r13d, 1
        je soko_LBB10_8
        cmp r13d, -1
        jne soko_LBB10_41
soko_LBB10_8:
        shr r13d, 31
        inc r13d
        jmp soko_LBB10_9
soko_LBB10_3:
        test edi, edi
        je soko_LBB10_41
        not edi
        shr edi, 31
        lea r13d, [rdi + 2*rdi]
soko_LBB10_9:
        mov edi, r14d
        mov esi, r13d
        call soko_adjacent
        test eax, eax
        js soko_LBB10_41
        mov esi, eax
        lea rdx, [field]
        movzx edi, byte[rsi + rdx]
        mov r12d, dword[mode]
        cmp r12d, 241
        sete r8b
        cmp dil, r8b
        jbe soko_LBB10_26
        cmp r12d, 241
        jne soko_LBB10_13
        mov ecx, edi
        and ecx, -2
        cmp ecx, 6
        je soko_LBB10_17
        jmp soko_LBB10_41
soko_LBB10_13:
        cmp r12d, 243
        je soko_LBB10_16
        cmp r12d, 242
        jne soko_LBB10_41
        lea ecx, [rdi - 12]
        cmp cl, -4
        jae soko_LBB10_17
        jmp soko_LBB10_41
soko_LBB10_16:
        cmp edi, 9
        sete dl
        mov ecx, edi
        and cl, -8
        cmp cl, 8
        setne cl
        or cl, dl
        jne soko_LBB10_41
soko_LBB10_17:
        mov qword[rbp - 64], rsi
        mov byte[rbp - 72], r8b
        mov qword[rbp - 56], rdi
        mov dword[rbp - 44], eax
        mov edi, eax
        mov esi, r13d
        call soko_adjacent
        test eax, eax
        js soko_LBB10_41
        mov r9d, eax
        lea rsi, [field]
        mov cl, byte[r9 + rsi]
        mov r8b, byte[rbp - 72]
        cmp cl, r8b
        jbe soko_LBB10_19
        cmp r12d, 243
        mov rdi, qword[rbp - 56]
        jne soko_LBB10_41
        cmp dil, 10
        jb soko_LBB10_41
        cmp cl, 7
        jne soko_LBB10_41
        cmp edi, 10
        mov rdx, rsi
        mov eax, dword[rbp - 44]
        mov rsi, qword[rbp - 64]
        jne soko_LBB10_26
        xor ecx, ecx
        mov rsi, rdx
        jmp soko_LBB10_25
soko_LBB10_19:
        mov edx, r8d
        not dl
        mov rdi, qword[rbp - 56]
        and dl, dil
        or cl, dl
soko_LBB10_25:
        mov byte[r9 + rsi], cl
        mov rdx, rsi
        mov eax, dword[rbp - 44]
        mov rsi, qword[rbp - 64]
soko_LBB10_26:
        cmp r12d, 241
        sete cl
        and byte[r14 + rdx], cl
        mov ecx, edi
        and cl, 1
        or cl, 2
        mov dword[player], eax
        cmp r12d, 241
        movzx eax, cl
        push 2
        pop rcx
        cmovne eax, ecx
        mov byte[rsi + rdx], al
        mov r14, rdx
        jne soko_LBB10_32
        cmp dil, r8b
        jbe soko_LBB10_41
        mov eax, r15d
        xor edx, edx
soko_LBB10_29:
        mov rcx, rdx
        cmp rax, rdx
        je soko_LBB10_31
        lea rdx, [rcx + 1]
        cmp byte[rcx + r14], 6
        jne soko_LBB10_29
soko_LBB10_31:
        xor ebx, ebx
        cmp rcx, rax
        setae bl
        jmp soko_LBB10_41
soko_LBB10_32:
        xor ebx, ebx
        cmp dil, r8b
        jbe soko_LBB10_40
        call soko_group
        test eax, eax
        js soko_LBB10_40
        mov ebx, r15d
        xor eax, eax
        lea rcx, [beams]
soko_LBB10_35:
        cmp rbx, rax
        je soko_LBB10_36
        mov byte[rax + rcx], 0
        inc rax
        jmp soko_LBB10_35
soko_LBB10_36:
        xor r15d, r15d
        push 1
        pop r13
        xor r12d, r12d
        mov qword[rbp - 80], rbx
soko_LBB10_37:
        cmp r15, rbx
        je soko_LBB10_38
        movzx edi, byte[r15 + r14]
        call soko_group
        mov dword[rbp - 56], eax
        test eax, eax
        js soko_LBB10_56
        lea rax, [beams]
        cmp byte[r15 + rax], 0
        jne soko_LBB10_56
        mov eax, r13d
        mov ecx, dword[rbp - 56]
        shl eax, cl
        bt r12d, ecx
        jb soko_LBB10_39
        mov dword[rbp - 64], eax
        mov dword[rbp - 44], r12d
        mov word[soko_queue], r15w
        lea rax, [beams]
        mov qword[rbp - 72], r15
        mov byte[r15 + rax], 1
        xor ebx, ebx
soko_LBB10_46:
        movsxd rax, r13d
        cmp rbx, rax
        jge soko_LBB10_55
        xor r14d, r14d
soko_LBB10_48:
        cmp r14d, 4
        je soko_LBB10_49
        lea rax, [soko_queue]
        movzx edi, word[rax + 2*rbx]
        mov esi, r14d
        call soko_adjacent
        test eax, eax
        js soko_LBB10_54
        mov r15d, eax
        mov r12d, eax
        lea rax, [beams]
        cmp byte[r12 + rax], 0
        jne soko_LBB10_54
        lea rax, [field]
        movzx edi, byte[r12 + rax]
        call soko_group
        cmp eax, dword[rbp - 56]
        jne soko_LBB10_54
        lea rax, [beams]
        mov byte[r12 + rax], 1
        movsxd rax, r13d
        inc r13d
        lea rcx, [soko_queue]
        mov word[rcx + 2*rax], r15w
soko_LBB10_54:
        inc r14d
        jmp soko_LBB10_48
soko_LBB10_49:
        inc rbx
        jmp soko_LBB10_46
soko_LBB10_55:
        mov r12d, dword[rbp - 44]
        or r12d, dword[rbp - 64]
        lea r14, [field]
        mov rbx, qword[rbp - 80]
        mov r15, qword[rbp - 72]
        push 1
        pop r13
soko_LBB10_56:
        inc r15
        jmp soko_LBB10_37
soko_LBB10_38:
        mov r15, rbx
soko_LBB10_39:
        cmp r15, rbx
        setae al
        test r12d, r12d
        setne cl
        and cl, al
        movzx ebx, cl
soko_LBB10_40:
        call lasers
        test eax, eax
        push 2
        pop rax
        cmove eax, ebx
        mov ebx, eax
soko_LBB10_41:
        mov eax, ebx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
lasers:
        mov eax, dword[width]
        test eax, eax
        setle cl
        mov esi, dword[height]
        test esi, esi
        setle dl
        or dl, cl
        jne soko_LBB11_1
        imul esi, eax
        xor eax, eax
        lea rcx, [beams]
soko_LBB11_4:
        cmp rsi, rax
        je soko_LBB11_5
        mov byte[rax + rcx], 0
        inc rax
        jmp soko_LBB11_4
soko_LBB11_5:
        cmp dword[mode], 243
        jne soko_LBB11_1
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        xor ebx, ebx
        lea r12, [field]
        mov dword[rbp - 44], 0
        mov qword[rbp - 56], rsi
soko_LBB11_7:
        cmp ebx, 2
        je soko_LBB11_8
        xor r14d, r14d
soko_LBB11_10:
        cmp r14, rsi
        je soko_LBB11_11
        movzx r15d, byte[r14 + r12]
        add r15d, -12
        cmp r15d, 3
        ja soko_LBB11_16
        mov edi, r14d
        mov esi, r15d
        call soko_adjacent
        test r15d, r15d
        sete cl
        cmp r15d, 3
        sete dl
        or dl, cl
        mov r13b, 2
        sub r13b, dl
soko_LBB11_14:
        test eax, eax
        js soko_LBB11_15
        mov ecx, eax
        movzx edx, byte[rcx + r12]
        cmp edx, 7
        je soko_LBB11_19
        test edx, edx
        jne soko_LBB11_21
soko_LBB11_19:
        test ebx, ebx
        je soko_LBB11_24
        lea rdx, [beams]
        or byte[rcx + rdx], r13b
        jmp soko_LBB11_24
soko_LBB11_21:
        test ebx, ebx
        jne soko_LBB11_26
        lea esi, [rdx - 11]
        cmp sil, 4
        ja soko_LBB11_26
        mov byte[rcx + r12], 0
soko_LBB11_24:
        mov edi, eax
        mov esi, r15d
        call soko_adjacent
        jmp soko_LBB11_14
soko_LBB11_26:
        cmp dl, 2
        mov ecx, dword[rbp - 44]
        mov eax, ecx
        push 2
        pop rdx
        cmove eax, edx
        test ebx, ebx
        cmove ecx, eax
        mov dword[rbp - 44], ecx
soko_LBB11_15:
        mov rsi, qword[rbp - 56]
soko_LBB11_16:
        inc r14
        jmp soko_LBB11_10
soko_LBB11_11:
        inc ebx
        jmp soko_LBB11_7
soko_LBB11_1:
        xor eax, eax
        ret
soko_LBB11_8:
        mov eax, dword[rbp - 44]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
soko_adjacent:
        cmp esi, 2
        je soko_LBB12_5
        cmp esi, 1
        je soko_LBB12_7
        push rbp
        mov rbp, rsp
        test esi, esi
        jne soko_LBB12_6
        mov eax, edi
        cdq
        idiv dword[width]
        dec edi
        jmp soko_LBB12_4
soko_LBB12_7:
        mov eax, dword[width]
        add edi, eax
        imul eax, dword[height]
        cmp edi, eax
        push -1
        pop rax
        cmovl eax, edi
        ret
soko_LBB12_5:
        sub edi, dword[width]
        push -1
        pop rax
        cmovge eax, edi
        ret
soko_LBB12_6:
        inc edi
        mov eax, edi
        cdq
        idiv dword[width]
soko_LBB12_4:
        xor eax, eax
        cmp edx, 1
        sbb eax, eax
        or eax, edi
        pop rbp
        ret
soko_group:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov ecx, dword[mode]
        mov edx, ecx
        xor edx, 242
        mov esi, edi
        and esi, 252
        xor esi, 8
        or esi, edx
        jne soko_LBB13_2
        add eax, -8
        jmp soko_LBB13_3
soko_LBB13_2:
        xor ecx, 243
        and eax, 254
        xor eax, 8
        xor edx, edx
        or eax, ecx
        setne dl
        neg edx
        mov eax, edx
soko_LBB13_3:
        pop rbp
        ret
soko_L_str:
        db 47,75,79,76,73,66,82,73,79,83,47,71,65,77,69,83,47,83,79,75,79,47,83,75,73,78,46,82,65,87,0
soko_L_str_1:
        db 67,97,110,110,111,116,32,111,112,101,110,32,83,75,73,78,46,82,65,87,0
soko_L_str_2:
        db 47,75,79,76,73,66,82,73,79,83,47,71,65,77,69,83,47,83,79,75,79,47,0
soko_L_str_3:
        db 67,97,110,110,111,116,32,108,111,97,100,32,108,101,118,101,108,32,115,101,116,0
soko_L_str_4:
        db 67,97,110,110,111,116,32,108,111,97,100,32,115,116,97,110,100,97,114,100,32,108,101,118,101,108,115,0
        align 16
soko_L__const_standard_file:
        db 47,75,79,76,73,66,82,73,79,83,47,71,65,77,69,83,47,83,79,75,79,47,83,79,75,79,45,52,46,76,69,86,0
soko_L_str_5:
        db 89,111,117,39,118,101,32,99,111,109,112,108,101,116,101,100,32,116,104,101,32,108,101,118,101,108,33,0
soko_L_str_6:
        db 89,111,117,32,99,97,110,39,116,32,109,111,118,101,33,32,71,97,109,101,32,111,118,101,114,46,46,46,0
soko_L_str_7:
        db 1 dup 0
tile.basic:
        db 15,9,0,0,1,1,5,6
tile.nex:
        db 2,7,8,3,4,10,10,10,10
soko_L_str_8:
        db 111,114,32,101,110,116,101,114,32,97,32,102,105,108,101,110,97,109,101,0
soko_L_str_9:
        db 79,112,101,110,32,102,105,108,101,0
soko_L_str_10:
        db 67,104,111,111,115,101,32,97,32,108,101,118,101,108,32,40,48,45,57,44,32,80,103,85,112,44,32,80,103,68,110,41,0
soko_L_str_11:
        db 67,97,110,110,111,116,32,100,105,115,112,108,97,121,32,108,101,118,101,108,0
virtual at soko_bss
        align 8
pixels:
        dq 0
        align 16
skin:
        rb 11520
        align 8
notice:
        rb 8
        align 4
used:
        rb 4
        align 16
filename:
        rb 4096
        align 4
W:
        rb 4
        align 4
H:
        rb 4
        align 4
editing:
        rb 1
        align 4
page:
        rb 4
        align 16
path:
        rb 4096
        align 16
lev_buffer:
        rb 131072
        align 4
level_count:
        rb 4
        align 16
level_offsets:
        rb 4096
        align 8
level_data:
        rb 8
        align 4
playing:
        rb 1
        align 4
current:
        rb 4
        align 4
result:
        rb 4
        align 4
width:
        rb 4
        align 4
height:
        rb 4
        align 16
field:
        rb 65536
        align 4
mode:
        rb 4
        align 16
beams:
        rb 65536
        align 16
level_name.title:
        rb 256
        align 4
player:
        rb 4
        align 16
soko_queue:
        rb 131072
end virtual
