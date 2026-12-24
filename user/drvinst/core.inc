; Generated native x86-64 assembly.
ReadInventory:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rdx, [snapshot]
        xor ebx, ebx
        push 13
        pop rdi
        push 104
        pop rsi
        mov ecx, 1280
        xor r8d, r8d
        call cmm_call
        cmp rax, 33
        cmovae eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
NativePackage:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        and qword[rbp - 32], 0
        xor ebx, ebx
        cmp byte[rdi], 47
        jne cmm_LBB1_3
        mov rsi, rdi
        xor ebx, ebx
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB1_3
        mov r14, rax
        push 5
        pop rdi
        lea rbx, [rbp - 32]
        push 8
        pop rcx
        mov rsi, rax
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        mov r15, rax
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        xor r15, 8
        mov rax, 3544421212362126923
        xor rax, qword[rbx]
        xor ebx, ebx
        or rax, r15
        sete bl
        dec ebx
        or ebx, 1
cmm_LBB1_3:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
Space:
        push rbp
        mov rbp, rsp
        cmp edi, 32
        sete cl
        cmp edi, 9
        sete al
        or al, cl
        pop rbp
        ret
EnumSections:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rsi
        lea r14, [ini]
        mov edx, 65536
        mov rsi, r14
        call load_bounded
        mov dword[ini_size], eax
        cmp eax, 3
        setge cl
        mov dl, byte[ini]
        xor dl, -17
        mov sil, byte[ini+1]
        xor sil, -69
        or sil, dl
        mov dl, byte[ini+2]
        xor dl, -65
        or dl, sil
        sete dl
        and dl, cl
        movzx ecx, dl
        lea r12d, [rcx + 2*rcx]
        mov r15, 4294967296
cmm_LBB3_1:
        movsxd rdx, eax
        mov r9d, r12d
cmm_LBB3_2:
        cmp r9d, eax
        jge cmm_LBB3_37
        movsxd rcx, r9d
        mov rsi, rcx
cmm_LBB3_4:
        cmp rdx, rsi
        je cmm_LBB3_5
        movzx edi, byte[rsi + r14]
        cmp edi, 10
        je cmm_LBB3_6
        cmp edi, 13
        je cmm_LBB3_6
        inc rsi
        jmp cmm_LBB3_4
cmm_LBB3_5:
        mov esi, eax
cmm_LBB3_6:
        lea r12d, [rsi + 1]
        movsxd r8, esi
        cmp r8d, r9d
        cmovg r9d, r8d
cmm_LBB3_7:
        cmp rcx, r8
        jge cmm_LBB3_8
        movzx edi, byte[rcx + r14]
        cmp edi, 32
        je cmm_LBB3_19
        cmp edi, 9
        jne cmm_LBB3_9
cmm_LBB3_19:
        inc rcx
        jmp cmm_LBB3_7
cmm_LBB3_8:
        mov ecx, r9d
cmm_LBB3_9:
        movsxd rdi, ecx
        cmp esi, edi
        cmovge esi, edi
cmm_LBB3_10:
        cmp r8, rdi
        jle cmm_LBB3_21
        movzx r9d, byte[r8 + r14 - 1]
        cmp r9d, 32
        je cmm_LBB3_13
        cmp r9d, 9
        jne cmm_LBB3_20
cmm_LBB3_13:
        dec r8
        jmp cmm_LBB3_10
cmm_LBB3_20:
        mov esi, r8d
cmm_LBB3_21:
        mov r8d, esi
        sub r8d, ecx
        mov r9d, r12d
        cmp r8d, 3
        jl cmm_LBB3_2
        cmp byte[rdi + r14], 91
        mov r9d, r12d
        jne cmm_LBB3_2
        movsxd r8, esi
        cmp byte[r8 + r14 - 1], 93
        mov r9d, r12d
        jne cmm_LBB3_2
        dec r8
        mov esi, r8d
        inc ecx
        cmp r8d, ecx
        cmovg ecx, r8d
        mov rax, rdi
        shl rax, 32
cmm_LBB3_25:
        inc rdi
        cmp rdi, r8
        jge cmm_LBB3_30
        movzx edx, byte[rdi + r14]
        cmp edx, 32
        je cmm_LBB3_28
        cmp edx, 9
        jne cmm_LBB3_29
cmm_LBB3_28:
        add rax, r15
        jmp cmm_LBB3_25
cmm_LBB3_29:
        mov ecx, edi
cmm_LBB3_30:
        movsxd rdx, ecx
        cmp edx, esi
        cmovl esi, edx
cmm_LBB3_31:
        cmp r8, rdx
        jle cmm_LBB3_36
        movzx edi, byte[r8 + r14 - 1]
        cmp edi, 32
        je cmm_LBB3_34
        cmp edi, 9
        jne cmm_LBB3_35
cmm_LBB3_34:
        dec r8
        jmp cmm_LBB3_31
cmm_LBB3_35:
        mov esi, r8d
cmm_LBB3_36:
        sar rax, 32
        lea rdi, [rax + r14]
        inc rdi
        sub esi, ecx
        call rbx
        mov ecx, eax
        mov eax, dword[ini_size]
        test cl, cl
        jne cmm_LBB3_1
cmm_LBB3_37:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ReadField:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov r9d, ecx
        mov rbx, rdx
        mov ecx, dword[ini_size]
        lea rdx, [ini]
        mov r8, rbx
        call get_setting
        test eax, eax
        jne cmm_LBB4_2
        mov byte[rbx], 0
cmm_LBB4_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
ReadIcon:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rsi, [cmm_L_str_8]
        lea rdx, [rbp - 8]
        push 8
        pop rcx
        call ReadField
        xor ecx, ecx
        xor eax, eax
cmm_LBB5_1:
        cmp rcx, 7
        je cmm_LBB5_4
        movzx edx, byte[rbp + rcx - 8]
        lea esi, [rdx - 48]
        cmp sil, 9
        ja cmm_LBB5_4
        imul eax, eax, 10
        inc rcx
        add eax, edx
        add eax, -48
        jmp cmm_LBB5_1
cmm_LBB5_4:
        add rsp, 16
        pop rbp
        ret
DrawPackageIcon:
        push rbp
        mov rbp, rsp
        cmp edx, 37
        je cmm_LBB6_1
        cmp edx, 61
        jne cmm_LBB6_3
        mov eax, 2048
        jmp cmm_LBB6_5
cmm_LBB6_1:
        xor eax, eax
        jmp cmm_LBB6_5
cmm_LBB6_3:
        xor eax, eax
        cmp edx, 64
        sete al
        shl eax, 11
        or rax, 1024
cmm_LBB6_5:
        shl eax, 2
        xor ecx, ecx
        lea rdx, [icons]
        lea r8, [frame]
cmm_LBB6_6:
        cmp rcx, 1024
        je cmm_LBB6_7
        lea r9, [rax + 4*rcx]
        mov r9d, dword[rdx + r9]
        mov r10d, ecx
        shr r10d, 5
        add r10d, esi
        imul r10d, r10d, 600
        mov r11d, ecx
        and r11d, 31
        add r11d, edi
        add r11d, r10d
        movsxd r10, r11d
        mov dword[r8 + 4*r10], r9d
        inc rcx
        jmp cmm_LBB6_6
cmm_LBB6_7:
        pop rbp
        ret
DrawTextViewArea:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov rbx, r8
        mov dword[rbp - 44], ecx
        mov r15d, esi
        mov r12d, edi
        xor r13d, r13d
        test edx, edx
        cmovg r13d, edx
        mov al, byte[r8]
cmm_LBB7_1:
        test al, al
        je cmm_LBB7_14
        lea eax, [r15 + 16]
        cmp eax, dword[rbp - 44]
        jg cmm_LBB7_14
        xor eax, eax
        xor r14d, r14d
cmm_LBB7_4:
        cmp r13, rax
        je cmm_LBB7_5
        movzx ecx, byte[rbx + rax]
        cmp ecx, 32
        je cmm_LBB7_12
        test ecx, ecx
        je cmm_LBB7_8
        jmp cmm_LBB7_13
cmm_LBB7_12:
        mov r14d, eax
cmm_LBB7_13:
        mov byte[rbp + rax - 128], cl
        inc rax
        jmp cmm_LBB7_4
cmm_LBB7_5:
        mov rax, r13
        mov ecx, r13d
        jmp cmm_LBB7_9
cmm_LBB7_8:
        mov ecx, eax
cmm_LBB7_9:
        test r14d, r14d
        cmove r14d, ecx
        cmp byte[rbx + rax], 0
        cmove r14d, ecx
        mov byte[rbp + r14 - 128], 0
        mov edi, r12d
        mov esi, r15d
        mov edx, 1184274
        lea rcx, [rbp - 128]
        call draw_text
        add rbx, r14
        dec rbx
cmm_LBB7_10:
        mov al, byte[rbx + 1]
        inc rbx
        cmp al, 32
        je cmm_LBB7_10
        add r15d, 18
        jmp cmm_LBB7_1
cmm_LBB7_14:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
process_sections:
        lea ecx, [rsi - 64]
        mov al, 1
        cmp ecx, -63
        jb cmm_LBB8_7
        movsxd rax, dword[select_list]
        cmp rax, 127
        jle cmm_LBB8_3
        xor eax, eax
cmm_LBB8_7:
        ret
cmm_LBB8_3:
        push rbp
        mov rbp, rsp
        lea ecx, [rax + 1]
        mov dword[select_list], ecx
        mov ecx, esi
        mov rdx, rax
        shl rdx, 6
        xor r8d, r8d
        lea rsi, [ini_sections]
cmm_LBB8_4:
        cmp rcx, r8
        je cmm_LBB8_6
        mov r9b, byte[rdi + r8]
        lea r10, [rdx + r8]
        mov byte[rsi + r10], r9b
        inc r8
        jmp cmm_LBB8_4
cmm_LBB8_6:
        add rsi, rdx
        mov byte[rcx + rsi], 0
        cmp eax, 127
        setne al
        pop rbp
        ret
GetIniData:
        push rbp
        mov rbp, rsp
        and dword[select_list], 0
        lea rdi, [drvinf_path]
        lea rsi, [process_sections]
        pop rbp
        jmp EnumSections
GetCurrentSectionData:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        movsxd rax, dword[select_list+4]
        shl rax, 6
        lea rbx, [ini_sections]
        add rbx, rax
        lea rsi, [cmm_L_str_9]
        lea rdx, [cur_version]
        push 33
        pop rcx
        mov rdi, rbx
        call ReadField
        mov rdi, rbx
        call ReadIcon
        mov dword[cur_icon], eax
        lea rsi, [description_name]
        lea rdx, [cur_description]
        mov rdi, rbx
        mov ecx, 1024
        call ReadField
        lea rsi, [cmm_L_str_10]
        lea rdx, [cur_readme_path]
        mov rdi, rbx
        mov ecx, 4096
        call ReadField
        lea rsi, [cmm_L_str_11]
        lea r14, [cur_install_path]
        mov rdi, rbx
        mov rdx, r14
        mov ecx, 4096
        call ReadField
        mov rdi, r14
        call NativePackage
        cmp byte[cur_readme_path], 0
        setne cl
        test eax, eax
        lea rdx, [cmm_L_str_13]
        lea rsi, [cmm_L_str_14]
        cmovs rsi, rdx
        mov dword[ready], eax
        cmp eax, 1
        setne al
        lea rdx, [cmm_L_str_12]
        cmovne rdx, rsi
        and al, cl
        movzx eax, al
        push 12
        pop rcx
        sub ecx, eax
        mov dword[active_button_id], ecx
        mov qword[notice], rdx
        pop rbx
        pop r14
        pop rbp
        ret
SelectList_LineChanged:
        push rbp
        mov rbp, rsp
        mov eax, dword[select_list]
        test eax, eax
        je cmm_LBB11_1
        xor ecx, ecx
        test edi, edi
        cmovg ecx, edi
        dec eax
        cmp ecx, eax
        cmovl eax, ecx
        mov dword[select_list+4], eax
        mov ecx, dword[select_list+8]
        cmp eax, ecx
        setge sil
        cmovl ecx, eax
        lea edx, [rcx + 15]
        cmp eax, edx
        setl dil
        test sil, dil
        jne cmm_LBB11_4
        lea esi, [rax - 14]
        cmp eax, edx
        cmovge ecx, esi
        mov dword[select_list+8], ecx
cmm_LBB11_4:
        cmp dword[live], 0
        je cmm_LBB11_7
        lea rax, [cmm_L_str_17]
        mov qword[notice], rax
        jmp cmm_LBB11_6
cmm_LBB11_1:
        cmp dword[live], 0
        lea rax, [cmm_L_str_16]
        lea rcx, [cmm_L_str_15]
        cmove rcx, rax
        mov qword[notice], rcx
cmm_LBB11_6:
        pop rbp
        ret
cmm_LBB11_7:
        pop rbp
        jmp GetCurrentSectionData
Refresh:
        push rbp
        mov rbp, rsp
        mov dword[live], edi
        and qword[select_list+4], 0
        test edi, edi
        je cmm_LBB12_2
        call ReadInventory
        mov dword[select_list], eax
        jmp cmm_LBB12_3
cmm_LBB12_2:
        call GetIniData
cmm_LBB12_3:
        xor edi, edi
        pop rbp
        jmp SelectList_LineChanged
Event_AsseptRisk:
        push rbp
        mov rbp, rsp
        mov byte[window_step], 2
        mov dword[active_button_id], 12
        xor edi, edi
        pop rbp
        jmp Refresh
Event_ShowReadme:
        cmp byte[cur_readme_path], 47
        jne cmm_LBB14_3
        push rbp
        mov rbp, rsp
        lea rdx, [cmm_L_str_18]
        lea rcx, [cur_readme_path]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        pop rbp
        js cmm_LBB14_2
cmm_LBB14_3:
        ret
cmm_LBB14_2:
        lea rax, [cmm_L_str_19]
        mov qword[notice], rax
        ret
Event_RunInstall:
        push rbp
        mov rbp, rsp
        cmp dword[ready], 1
        jne cmm_LBB15_4
        lea rdi, [cur_install_path]
        call NativePackage
        cmp eax, 1
        jne cmm_LBB15_3
        lea rdx, [cur_install_path]
        push 10
        pop rdi
        push 26
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB15_3
        lea rdx, [cmm_L_str_21]
        mov qword[notice], rdx
        push 13
        pop rdi
        push 63
        pop rsi
        push 18
        pop rcx
        xor r8d, r8d
        pop rbp
        jmp cmm_call
cmm_LBB15_3:
        lea rax, [cmm_L_str_20]
        mov qword[notice], rax
cmm_LBB15_4:
        pop rbp
        ret
Event_ProcessButtonId:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp edi, 10
        jne cmm_LBB16_2
        call Event_AsseptRisk
cmm_LBB16_2:
        cmp dword[live], 0
        jne cmm_LBB16_8
        cmp dword[select_list], 0
        je cmm_LBB16_8
        cmp ebx, 12
        je cmm_LBB16_7
        cmp ebx, 11
        jne cmm_LBB16_8
        add rsp, 8
        pop rbx
        pop rbp
        jmp Event_ShowReadme
cmm_LBB16_8:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB16_7:
        add rsp, 8
        pop rbx
        pop rbp
        jmp Event_RunInstall
DrawButtonLabel:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rcx
        mov r14d, esi
        mov r15d, edi
        imul eax, esi, 600
        add eax, edi
        shl eax, 2
        cdqe
        lea rdi, [frame]
        add rdi, rax
        test r8d, r8d
        mov eax, 3303044
        mov ecx, 14475495
        cmovg ecx, eax
        mov eax, 1184274
        mov esi, 7829367
        cmove esi, eax
        mov r12d, 16777215
        cmovle r12d, esi
        push 28
        pop r8
        xor esi, esi
        call draw_button
        add r14d, 6
        add r15d, 10
        mov edi, r15d
        mov esi, r14d
        mov edx, r12d
        mov rcx, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp draw_text
Draw_IntroWindow:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rcx, [cmm_L_str_22]
        push 30
        pop rbx
        push 120
        pop rsi
        mov edi, ebx
        mov edx, 12132916
        call draw_text
        lea r8, [cmm_L_str_23]
        push 66
        pop rdx
        mov edi, ebx
        mov esi, 150
        mov ecx, 226
        call DrawTextViewArea
        mov dword[active_button_id], 10
        lea rcx, [cmm_L_str_24]
        push 1
        pop r8
        mov edi, ebx
        mov esi, 226
        mov edx, 160
        add rsp, 8
        pop rbx
        pop rbp
        jmp DrawButtonLabel
SelectList_DrawLine:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        imul ebx, edi, 22
        mov eax, dword[select_list+8]
        lea ecx, [rax + rdi]
        movsxd rcx, ecx
        imul rdx, rcx, 40
        shl rcx, 6
        lea rsi, [ini_sections]
        add rsi, rcx
        cmp dword[live], 0
        lea rcx, [snapshot]
        lea rcx, [rdx + rcx + 8]
        cmove rcx, rsi
        xor edx, edx
cmm_LBB19_1:
        cmp rdx, 29
        je cmm_LBB19_4
        mov sil, byte[rcx + rdx]
        test sil, sil
        je cmm_LBB19_4
        mov byte[rbp + rdx - 48], sil
        inc rdx
        jmp cmm_LBB19_1
cmm_LBB19_4:
        mov byte[rbp + rdx - 48], 0
        mov ecx, dword[select_list+4]
        sub ecx, eax
        mov edx, 1184274
        cmp ecx, edi
        jne cmm_LBB19_6
        lea esi, [rbx + 50]
        push 14
        pop rdi
        push 21
        pop rcx
        mov edx, 248
        mov r8d, 3303044
        call DrawBar
        mov edx, 16777215
cmm_LBB19_6:
        add ebx, 52
        push 20
        pop rdi
        lea rcx, [rbp - 48]
        mov esi, ebx
        call draw_text
        add rsp, 40
        pop rbx
        pop rbp
        ret
DrawBar:
        push rbp
        mov rbp, rsp
        push rbx
        add edx, edi
        movsxd rsi, esi
        mov eax, ecx
        add rax, rsi
        xor ecx, ecx
        test esi, esi
        cmovg ecx, esi
        mov r9d, dword[frame_w]
        cmp edx, r9d
        cmovge edx, r9d
        mov esi, edi
        movsxd rdx, edx
        movsxd rdi, dword[frame_h]
        cmp rax, rdi
        cmovge rax, rdi
        mov edi, ecx
        imul edi, r9d
        mov r9d, r9d
        lea r10, [frame]
cmm_LBB20_1:
        cmp rcx, rax
        jge cmm_LBB20_6
        mov r11, rsi
cmm_LBB20_3:
        cmp r11, rdx
        jge cmm_LBB20_4
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
        jmp cmm_LBB20_3
cmm_LBB20_4:
        inc rcx
        add rdi, r9
        jmp cmm_LBB20_1
cmm_LBB20_6:
        pop rbx
        pop rbp
        ret
DrawInventory:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        movsxd rax, edi
        imul rax, rax, 40
        lea rdx, [snapshot]
        lea rcx, [rdx + rax]
        mov r14d, dword[rax + rdx]
        mov esi, dword[rax + rdx + 4]
        lea rbx, [rbp - 17]
        mov byte[rbx], 0
        push 10
        pop rdi
cmm_LBB21_1:
        mov eax, esi
        xor edx, edx
        div edi
        or dl, 48
        mov byte[rbx - 1], dl
        dec rbx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB21_1
        add rcx, 8
        push 16
        pop rsi
        mov edi, 276
        mov edx, 1184274
        call draw_text
        cmp r14d, 7
        ja cmm_LBB21_4
        lea rax, [classes]
        mov rcx, qword[rax + 8*r14]
        push 46
        pop rsi
        mov edi, 276
        mov edx, 1184274
        call draw_text
cmm_LBB21_4:
        lea rcx, [cmm_L_str_25]
        push 76
        pop r14
        mov edi, 276
        mov esi, r14d
        mov edx, 1184274
        call draw_text
        mov edi, 420
        mov esi, r14d
        mov edx, 1184274
        mov rcx, rbx
        call draw_text
        lea rcx, [cmm_L_str_26]
        push 118
        pop rsi
        mov edi, 276
        mov edx, 1184274
        call draw_text
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
Draw_DriverListWindow:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        xor r8d, r8d
        cmp dword[live], 0
        sete r8b
        lea rcx, [cmm_L_str_27]
        push 12
        pop rbx
        push 10
        pop r14
        push 124
        pop r15
        mov edi, ebx
        mov esi, r14d
        mov edx, r15d
        call DrawButtonLabel
        mov r8d, dword[live]
        lea rcx, [cmm_L_str_28]
        mov edi, 140
        mov esi, r14d
        mov edx, r15d
        call DrawButtonLabel
        push 48
        pop rsi
        mov edi, ebx
        mov edx, 252
        mov ecx, 338
        mov r8d, 16777215
        call DrawBar
        xor ebx, ebx
cmm_LBB22_1:
        cmp ebx, 15
        je cmm_LBB22_4
        mov ecx, dword[select_list+8]
        add ecx, ebx
        mov eax, dword[select_list]
        cmp ecx, eax
        jge cmm_LBB22_5
        mov edi, ebx
        call SelectList_DrawLine
        inc ebx
        jmp cmm_LBB22_1
cmm_LBB22_4:
        mov eax, dword[select_list]
cmm_LBB22_5:
        test eax, eax
        je cmm_LBB22_10
        cmp dword[live], 0
        jne cmm_LBB22_10
        mov edx, dword[cur_icon]
        mov ebx, 276
        push 12
        pop r14
        mov edi, 276
        mov esi, r14d
        call DrawPackageIcon
        movsxd rax, dword[select_list+4]
        shl rax, 6
        lea rcx, [ini_sections]
        add rcx, rax
        mov edi, 320
        mov esi, r14d
        mov edx, 1184274
        call draw_text
        lea rcx, [cur_version]
        push 32
        pop rsi
        mov edi, 320
        mov edx, 1184274
        call draw_text
        cmp byte[cur_readme_path], 0
        je cmm_LBB22_9
        xor r8d, r8d
        cmp dword[active_button_id], 11
        sete r8b
        lea rcx, [cmm_L_str_29]
        push 58
        pop rsi
        push 90
        pop rdx
        mov edi, 276
        call DrawButtonLabel
        mov ebx, 374
cmm_LBB22_9:
        xor eax, eax
        cmp dword[active_button_id], 12
        sete al
        cmp dword[ready], 1
        push -1
        pop r8
        cmove r8d, eax
        lea rcx, [cmm_L_str_30]
        push 58
        pop rsi
        push 90
        pop rdx
        mov edi, ebx
        call DrawButtonLabel
        lea r8, [cur_description]
        push 102
        pop rsi
        push 38
        pop rbx
        mov edi, 276
        mov edx, ebx
        mov ecx, 316
        call DrawTextViewArea
        lea r8, [cur_install_path]
        mov edi, 276
        mov esi, 320
        mov edx, ebx
        mov ecx, 358
        call DrawTextViewArea
        jmp cmm_LBB22_12
cmm_LBB22_10:
        test eax, eax
        je cmm_LBB22_12
        mov edi, dword[select_list+4]
        call DrawInventory
cmm_LBB22_12:
        mov rcx, qword[notice]
        mov edi, 276
        mov esi, 366
        mov edx, 1184274
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp draw_text
Event_DrawWindow:
        push rbp
        mov rbp, rsp
        xor eax, eax
        call read_button_style
        xor edi, edi
        xor esi, esi
        mov edx, 600
        mov ecx, 400
        mov r8d, 15790320
        call DrawBar
        mov al, byte[window_step]
        cmp al, 1
        jne cmm_LBB23_2
        call Draw_IntroWindow
        mov al, byte[window_step]
cmm_LBB23_2:
        cmp al, 2
        jne cmm_LBB23_4
        call Draw_DriverListWindow
cmm_LBB23_4:
        mov edi, 600
        mov esi, 400
        pop rbp
        jmp present
SelectList_ProcessMouse:
        push rbp
        mov rbp, rsp
        cmp byte[window_step], 1
        jne cmm_LBB24_4
        add edi, -30
        cmp edi, 160
        setae al
        add esi, -226
        cmp esi, 28
        setae cl
        or cl, al
        jne cmm_LBB24_16
        push 10
cmm_LBB24_3:
        pop rdi
        pop rbp
        jmp Event_ProcessButtonId
cmm_LBB24_4:
        lea eax, [rsi - 10]
        cmp eax, 28
        setae cl
        lea eax, [rdi - 12]
        cmp eax, 252
        setae dl
        or dl, cl
        jne cmm_LBB24_6
        xor eax, eax
        cmp edi, 140
        setae al
        mov edi, eax
        pop rbp
        jmp Refresh
cmm_LBB24_6:
        cmp eax, 252
        setae cl
        lea eax, [rsi - 50]
        cmp eax, 330
        setae dl
        or dl, cl
        jne cmm_LBB24_9
        mov cx, 22
        xor edx, edx
        div cx
        movzx edi, ax
        add edi, dword[select_list+8]
        cmp edi, dword[select_list]
        jge cmm_LBB24_16
        pop rbp
        jmp SelectList_LineChanged
cmm_LBB24_9:
        cmp edi, 276
        jl cmm_LBB24_16
        add esi, -58
        cmp esi, 27
        ja cmm_LBB24_16
        cmp dword[live], 0
        jne cmm_LBB24_16
        mov al, byte[cur_readme_path]
        test al, al
        mov ecx, 276
        mov edx, 374
        cmove edx, ecx
        cmp edi, edx
        setae cl
        add edx, 90
        cmp edi, edx
        setb dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB24_14
        push 12
        jmp cmm_LBB24_3
cmm_LBB24_14:
        test al, al
        sete al
        cmp edi, 366
        setae cl
        or cl, al
        jne cmm_LBB24_16
        push 11
        jmp cmm_LBB24_3
cmm_LBB24_16:
        pop rbp
        ret
SelectList_ProcessKey:
        push rbp
        mov rbp, rsp
        cmp edi, 15
        je cmm_LBB25_20
        mov eax, edi
        mov edi, dword[select_list+4]
        cmp eax, 337
        je cmm_LBB25_12
        cmp eax, 327
        je cmm_LBB25_25
        cmp eax, 328
        je cmm_LBB25_16
        cmp eax, 329
        je cmm_LBB25_19
        cmp eax, 331
        je cmm_LBB25_17
        cmp eax, 333
        je cmm_LBB25_11
        cmp eax, 335
        je cmm_LBB25_15
        cmp eax, 336
        je cmm_LBB25_13
        cmp eax, 63
        jne cmm_LBB25_24
        mov edi, dword[live]
        jmp cmm_LBB25_18
cmm_LBB25_11:
        push 1
        pop rdi
        jmp cmm_LBB25_18
cmm_LBB25_12:
        add edi, 15
        jmp cmm_LBB25_14
cmm_LBB25_13:
        inc edi
        jmp cmm_LBB25_14
cmm_LBB25_15:
        mov edi, dword[select_list]
cmm_LBB25_16:
        dec edi
        jmp cmm_LBB25_14
cmm_LBB25_17:
        xor edi, edi
cmm_LBB25_18:
        pop rbp
        jmp Refresh
cmm_LBB25_19:
        add edi, -15
        jmp cmm_LBB25_14
cmm_LBB25_20:
        cmp dword[live], 0
        jne cmm_LBB25_24
        cmp byte[cur_readme_path], 0
        je cmm_LBB25_24
        cmp dword[ready], 1
        jne cmm_LBB25_24
        xor eax, eax
        cmp dword[active_button_id], 11
        sete al
        add eax, 11
        mov dword[active_button_id], eax
cmm_LBB25_24:
        pop rbp
        ret
cmm_LBB25_25:
        xor edi, edi
cmm_LBB25_14:
        pop rbp
        jmp SelectList_LineChanged
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push 15
        pop rbx
        push -1
        pop r14
        push 13
        pop r15
        push 50
        pop r12
cmm_LBB26_1:
        call Event_DrawWindow
        mov esi, 2059
        mov rdi, rbx
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB26_17
        mov r13, rax
        test r13b, 1
        jne cmm_LBB26_3
cmm_LBB26_10:
        test r13b, 2
        je cmm_LBB26_13
        xor eax, eax
        call click_event
        cmp eax, -1
        je cmm_LBB26_13
        movzx edi, ax
        shr eax, 16
        mov esi, eax
        call SelectList_ProcessMouse
cmm_LBB26_13:
        test r13b, 8
        je cmm_LBB26_1
        mov rdi, r15
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB26_1
        cmp byte[window_step], 2
        jne cmm_LBB26_1
        mov ecx, dword[select_list+4]
        xor edx, edx
        test rax, rax
        sets dl
        lea edi, [rcx + 2*rdx]
        dec edi
        call SelectList_LineChanged
        jmp cmm_LBB26_1
cmm_LBB26_3:
        xor eax, eax
        call key_event
        shr eax, 8
        cmp eax, 1
        je cmm_LBB26_17
        cmp byte[window_step], 1
        jne cmm_LBB26_7
        cmp eax, 28
        jne cmm_LBB26_1
        mov edi, dword[active_button_id]
        call Event_ProcessButtonId
        jmp cmm_LBB26_1
cmm_LBB26_7:
        cmp eax, 28
        jne cmm_LBB26_9
        mov edi, dword[active_button_id]
        call Event_ProcessButtonId
        jmp cmm_LBB26_10
cmm_LBB26_9:
        mov edi, eax
        call SelectList_ProcessKey
        jmp cmm_LBB26_10
cmm_LBB26_17:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_L_str:
        db 80,108,97,116,102,111,114,109,0
cmm_L_str_1:
        db 68,105,115,112,108,97,121,0
cmm_L_str_2:
        db 73,110,112,117,116,0
cmm_L_str_3:
        db 83,116,111,114,97,103,101,0
cmm_L_str_4:
        db 78,101,116,119,111,114,107,0
cmm_L_str_5:
        db 65,117,100,105,111,0
cmm_L_str_6:
        db 85,83,66,0
cmm_L_str_7:
        db 83,101,114,105,97,108,0
        align 16
classes:
        dq cmm_L_str
        dq cmm_L_str_1
        dq cmm_L_str_2
        dq cmm_L_str_3
        dq cmm_L_str_4
        dq cmm_L_str_5
        dq cmm_L_str_6
        dq cmm_L_str_7
cmm_L_str_8:
        db 105,99,111,110,0
        align 16
drvinf_path:
        db 47,75,79,76,73,66,82,73,79,83,47,68,82,73,86,69,82,83,47,68,82,86,73,78,70,46,73,78,73,0
cmm_L_str_9:
        db 118,101,114,0
description_name:
        db 100,101,115,99,114,105,112,116,105,111,110,95,101,110,0
cmm_L_str_10:
        db 114,101,97,100,109,101,0
cmm_L_str_11:
        db 105,110,115,116,97,108,108,0
cmm_L_str_12:
        db 78,97,116,105,118,101,32,105,110,115,116,97,108,108,101,114,32,97,118,97,105,108,97,98,108,101,46,0
cmm_L_str_13:
        db 85,110,115,117,112,112,111,114,116,101,100,32,101,120,101,99,117,116,97,98,108,101,32,102,111,114,109,97,116,46,0
cmm_L_str_14:
        db 78,97,116,105,118,101,32,105,110,115,116,97,108,108,101,114,32,110,111,116,32,112,97,99,107,97,103,101,100,46,0
cmm_L_str_15:
        db 78,111,32,98,111,117,110,100,32,100,114,105,118,101,114,115,46,0
cmm_L_str_16:
        db 68,114,105,118,101,114,32,99,97,116,97,108,111,103,32,117,110,97,118,97,105,108,97,98,108,101,46,0
cmm_L_str_17:
        db 1 dup 0
cmm_L_str_18:
        db 47,80,82,79,71,82,65,77,83,47,79,80,69,78,46,66,73,78,0
cmm_L_str_19:
        db 67,97,110,110,111,116,32,111,112,101,110,32,82,101,97,100,109,101,46,0
cmm_L_str_20:
        db 73,110,115,116,97,108,108,101,114,32,99,111,117,108,100,32,110,111,116,32,115,116,97,114,116,46,0
cmm_L_str_21:
        db 73,110,115,116,97,108,108,101,114,32,115,116,97,114,116,101,100,46,0
cmm_L_str_22:
        db 67,65,85,84,73,79,78,0
cmm_L_str_23:
        db 73,110,115,116,97,108,108,105,110,103,32,97,100,100,105,116,105,111,110,97,108,32,100,114,105,118,101,114,115,32,99,97,110,32,97,102,102,101,99,116,32,111,112,101,114,97,116,105,110,103,32,115,121,115,116,101,109,32,115,116,97,98,105,108,105,116,121,32,97,110,100,32,109,97,121,32,100,97,109,97,103,101,32,104,97,114,100,119,97,114,101,46,32,79,110,108,121,32,114,117,110,32,112,97,99,107,97,103,101,115,32,121,111,117,32,116,114,117,115,116,46,0
cmm_L_str_24:
        db 73,32,97,99,99,101,112,116,32,116,104,101,32,114,105,115,107,0
cmm_L_str_25:
        db 66,111,117,110,100,32,105,110,115,116,97,110,99,101,115,0
cmm_L_str_26:
        db 70,53,32,114,101,102,114,101,115,104,101,115,32,116,104,101,32,107,101,114,110,101,108,32,115,110,97,112,115,104,111,116,46,0
cmm_L_str_27:
        db 80,97,99,107,97,103,101,115,0
cmm_L_str_28:
        db 73,110,32,117,115,101,0
cmm_L_str_29:
        db 82,101,97,100,109,101,0
cmm_L_str_30:
        db 73,110,115,116,97,108,108,0
align 16
cmm_initial:
        window_step = cmm_rw + ($ - cmm_initial)
        db 1
        align 4
        active_button_id = cmm_rw + ($ - cmm_initial)
        dd 10
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 16
snapshot:
        rb 1280
        align 16
ini:
        rb 65536
        align 4
ini_size:
        dd 0
        align 4
select_list:
        rb 12
        align 16
ini_sections:
        rb 8192
        align 16
cur_version:
        rb 33
        align 4
cur_icon:
        dd 0
        align 16
cur_description:
        rb 1024
        align 16
cur_readme_path:
        rb 4096
        align 16
cur_install_path:
        rb 4096
        align 4
ready:
        dd 0
        align 8
notice:
        dq 0
        align 4
live:
        dd 0
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
