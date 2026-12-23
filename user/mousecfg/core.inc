; Generated native x86-64 assembly.
DrawMouseImage:
        test edi, edi
        mov eax, 16777215
        mov edi, 16711680
        mov r8d, 16711680
        cmove r8d, eax
        mov dword[pal+12], r8d
        test esi, esi
        mov esi, 16711680
        cmove esi, eax
        test ecx, ecx
        mov ecx, 2962749
        mov r8d, 16776960
        cmove r8d, ecx
        mov dword[pal+16], esi
        test edx, edx
        cmovne r8d, edi
        mov dword[pal+20], r8d
        mov ecx, dword[frame_w]
        cmp ecx, 49
        setl dl
        mov edi, dword[frame_h]
        cmp edi, 35
        setl sil
        or sil, dl
        jne cmm_LBB0_8
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        cmp ecx, 107
        push 107
        pop rdx
        cmovb edx, ecx
        add edx, -48
        mov esi, 134
        cmp edi, esi
        cmovb esi, edi
        add esi, -34
        imul edi, ecx, 34
        add edi, 48
        xor r8d, r8d
        lea r9, [panels_img_data]
        lea r10, [pal]
        lea r11, [frame]
cmm_LBB0_2:
        cmp r8, rsi
        je cmm_LBB0_7
        imul rbx, r8, 59
        xor r14d, r14d
cmm_LBB0_4:
        cmp rdx, r14
        je cmm_LBB0_5
        lea r15, [rbx + r14]
        movzx r15d, byte[r9 + r15]
        mov r15d, dword[r10 + 4*r15]
        and r15d, eax
        lea r12d, [rdi + r14]
        mov dword[r11 + 4*r12], r15d
        inc r14
        jmp cmm_LBB0_4
cmm_LBB0_5:
        inc r8
        add rdi, rcx
        jmp cmm_LBB0_2
cmm_LBB0_7:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
cmm_LBB0_8:
        ret
DrawControls:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, 163
        xor r13d, r13d
        push 17
        pop r14
        push 18
        pop r15
cmm_LBB1_1:
        cmp r13, 3
        je cmm_LBB1_2
        lea esi, [rbx - 1]
        mov edi, r14d
        push 72
        pop rdx
        push 20
        pop rcx
        mov r8d, 12959161
        call DrawBar
        mov edi, r15d
        mov esi, ebx
        push 35
        pop rdx
        mov ecx, r15d
        mov r8d, 8289918
        call DrawBar
        lea r12d, [rbx + 1]
        push 19
        pop rdi
        mov esi, r12d
        push 33
        pop rdx
        push 16
        pop rcx
        mov r8d, 16777215
        call DrawBar
        push 53
        pop rdi
        mov esi, ebx
        mov edx, r14d
        mov ecx, r15d
        mov r8d, 7899046
        call DrawBar
        push 71
        pop rdi
        mov esi, ebx
        mov edx, r14d
        mov ecx, r15d
        mov r8d, 7899046
        call DrawBar
        push 58
        pop rdi
        mov esi, r12d
        mov edx, 16711422
        lea rcx, [cmm_L_str]
        call draw_text
        push 76
        pop rdi
        mov esi, r12d
        mov edx, 16711422
        lea rcx, [cmm_L_str_1]
        call draw_text
        lea rax, [values]
        mov edi, dword[rax + 4*r13]
        call itoa
        mov rcx, rax
        push 47
        pop rdi
cmm_LBB1_9:
        cmp byte[rcx], 0
        je cmm_LBB1_10
        add edi, -8
        inc rcx
        jmp cmm_LBB1_9
cmm_LBB1_10:
        lea r12d, [rbx + 2]
        mov esi, r12d
        mov edx, 3355443
        mov rcx, rax
        call draw_text
        lea rax, [labels]
        mov rcx, qword[rax + 8*r13]
        push 98
        pop rdi
        mov esi, r12d
        xor edx, edx
        call draw_text
        inc r13
        add ebx, 30
        jmp cmm_LBB1_1
cmm_LBB1_2:
        mov ebx, 259
        xor r14d, r14d
        push 12
        pop r13
cmm_LBB1_3:
        cmp r14, 4
        je cmm_LBB1_12
        lea r12d, [rbx - 3]
        lea rax, [check_order]
        movzx r15d, byte[r14 + rax]
        push 18
        pop rdi
        mov esi, r12d
        push 14
        pop rcx
        mov edx, ecx
        mov r8d, 8289918
        call DrawBar
        inc r12d
        push 19
        pop rdi
        mov esi, r12d
        mov edx, r13d
        mov ecx, r13d
        mov r8d, 16777215
        call DrawBar
        lea rax, [values]
        cmp dword[rax + 4*r15], 1
        je cmm_LBB1_6
        lea rax, [resident]
        cmp qword[rax + 8*r15], 0
        je cmm_LBB1_7
cmm_LBB1_6:
        push 21
        pop rdi
        mov esi, ebx
        push 8
        pop rcx
        mov edx, ecx
        mov r8d, 5793670
        call DrawBar
cmm_LBB1_7:
        lea rax, [labels]
        mov rcx, qword[rax + 8*r15]
        dec r12d
        push 40
        pop rdi
        mov esi, r12d
        xor edx, edx
        call draw_text
        inc r14
        add ebx, 27
        jmp cmm_LBB1_3
cmm_LBB1_12:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
DrawBar:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB2_8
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
        mov esi, edi
        movsxd rdi, dword[frame_h]
        cmp rax, rdi
        cmovge rax, rdi
        movsxd r9, r9d
        cmp rdx, r9
        cmovge rdx, r9
        mov edi, ecx
        imul edi, r9d
        mov r9d, r9d
        lea r10, [frame]
cmm_LBB2_2:
        cmp rcx, rax
        jge cmm_LBB2_7
        mov r11, rsi
cmm_LBB2_4:
        cmp r11, rdx
        jge cmm_LBB2_5
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
        jmp cmm_LBB2_4
cmm_LBB2_5:
        inc rcx
        add rdi, r9
        jmp cmm_LBB2_2
cmm_LBB2_7:
        pop rbx
        pop rbp
cmm_LBB2_8:
        ret
itoa:
        push rbp
        mov rbp, rsp
        mov esi, edi
        neg esi
        cmovs esi, edi
        lea rcx, [itoa.buf+10]
        push 10
        pop r8
cmm_LBB3_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB3_1
        test edi, edi
        js cmm_LBB3_4
        inc rcx
        jmp cmm_LBB3_5
cmm_LBB3_4:
        mov byte[rcx], 45
cmm_LBB3_5:
        mov rax, rcx
        pop rbp
        ret
ReDraw:
        push rbp
        mov rbp, rsp
        mov edx, dword[frame_w]
        mov ecx, dword[frame_h]
        xor edi, edi
        xor esi, esi
        mov r8d, 14538703
        call DrawBar
        mov edx, dword[frame_w]
        add edx, -36
        push 18
        pop rdi
        mov esi, edi
        mov ecx, 130
        mov r8d, 15790835
        call DrawBar
        lea rcx, [cmm_L_str_2]
        push 43
        pop rsi
        mov edi, 128
        mov edx, 2896956
        call draw_text
        lea rcx, [cmm_L_str_3]
        push 63
        pop rsi
        mov edi, 128
        mov edx, 2896956
        call draw_text
        mov edx, dword[held]
        mov edi, edx
        and edi, 1
        mov esi, edx
        and esi, 2
        and edx, 4
        xor ecx, ecx
        cmp qword[wheel_until], 0
        setne cl
        call DrawMouseImage
        call DrawControls
        cmp qword[resident+24], 0
        mov rax, qword[resident+32]
        je cmm_LBB4_2
        test rax, rax
        lea rax, [cmm_L_str_19]
        lea rcx, [cmm_L_str_18]
        cmove rcx, rax
        jmp cmm_LBB4_4
cmm_LBB4_2:
        test rax, rax
        je cmm_LBB4_5
        lea rcx, [cmm_L_str_20]
cmm_LBB4_4:
        push 84
        pop rsi
        mov edi, 128
        mov edx, 2896956
        call draw_text
cmm_LBB4_5:
        mov rcx, qword[message]
        test rcx, rcx
        je cmm_LBB4_7
        push 104
        pop rsi
        mov edi, 128
        mov edx, 2896956
        call draw_text
cmm_LBB4_7:
        xor eax, eax
        pop rbp
        jmp present_canvas
LoadCfg:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        lea r15, [values]
        xor ebx, ebx
        push -1
        pop r14
cmm_LBB5_1:
        cmp rbx, 7
        je cmm_LBB5_3
        mov edi, ebx
        mov rsi, r14
        call pointer_setting
        mov dword[r15], eax
        inc rbx
        add r15, 4
        jmp cmm_LBB5_1
cmm_LBB5_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp RefreshHelpers
SaveCfg:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r15d, edi
        lea rdi, [ini_path]
        lea rsi, [ini_data]
        mov edx, 16384
        call load_bounded
        xor r14d, r14d
        cmp rax, -3
        cmovne r14, rax
        test r14, r14
        js cmm_LBB6_3
        cmp r15d, 5
        lea rax, [mouse_driver_section]
        lea r12, [mouse_ini_section]
        cmove r12, rax
        movsxd rax, r15d
        lea rcx, [mouse_ini_keys]
        mov r15, qword[rcx + 8*rax]
        mov edi, ebx
        call itoa
        lea rdi, [ini_data]
        mov rsi, r12
        mov rdx, r15
        mov ecx, r14d
        mov r8, rax
        mov r9d, 16384
        call ini_store
        test eax, eax
        js cmm_LBB6_3
        mov edx, eax
        lea rdi, [ini_path]
        lea rsi, [ini_data]
        call write_ini
        test rax, rax
        jns cmm_LBB6_4
cmm_LBB6_3:
        lea rax, [cmm_L_str_4]
        mov qword[message], rax
cmm_LBB6_4:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
ApplyCfg:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        movsxd rsi, esi
        call pointer_setting
        test eax, eax
        js cmm_LBB7_4
        movsxd rcx, ebx
        lea rdx, [values]
        mov dword[rdx + 4*rcx], eax
        and qword[message], 0
        mov ecx, ebx
        xor ecx, 5
        mov edx, eax
        xor edx, 2
        or edx, ecx
        jne cmm_LBB7_3
        lea rax, [cmm_L_str_5]
        mov qword[message], rax
        jmp cmm_LBB7_4
cmm_LBB7_3:
        mov edi, ebx
        mov esi, eax
        call SaveCfg
cmm_LBB7_4:
        add rsp, 8
        pop rbx
        pop rbp
        jmp ReDraw
Toggle:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edi
        lea eax, [rbx - 3]
        cmp eax, 2
        jae cmm_LBB8_1
        mov r15d, ebx
        lea r12, [resident]
        mov r14, qword[r12 + 8*r15]
        lea rax, [values]
        mov r13d, dword[rax + 4*r15]
        call RefreshHelpers
        test eax, eax
        js cmm_LBB8_3
        cmp r14, qword[r12 + 8*r15]
        jne cmm_LBB8_5
        lea rax, [values]
        cmp r13d, dword[rax + 4*r15]
        jne cmm_LBB8_5
        test r14, r14
        je cmm_LBB8_13
        mov rdi, r14
        call hidden_helper
        test eax, eax
        je cmm_LBB8_11
        mov rdi, r14
        call request_close
        test eax, eax
        js cmm_LBB8_11
        and qword[r12 + 8*r15], 0
        and qword[message], 0
        lea rax, [values]
        mov r13d, dword[rax + 4*r15]
        test r13d, r13d
        jne cmm_LBB8_13
        jmp cmm_LBB8_5
cmm_LBB8_1:
        movsxd rax, ebx
        lea rcx, [values]
        mov r13d, dword[rcx + 4*rax]
cmm_LBB8_13:
        add r13d, -3
        xor esi, esi
        cmp r13d, -2
        setb sil
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp ApplyCfg
cmm_LBB8_3:
        lea rax, [cmm_L_str_6]
cmm_LBB8_4:
        mov qword[message], rax
cmm_LBB8_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp ReDraw
cmm_LBB8_11:
        lea rax, [cmm_L_str_7]
        jmp cmm_LBB8_4
CheckComMouse:
        push rbp
        mov rbp, rsp
        cmp dword[values+20], 2
        jne cmm_LBB9_2
        push 5
        pop rdi
        push -1
        pop rsi
        call pointer_setting
        cmp eax, 2
        jne cmm_LBB9_3
cmm_LBB9_2:
        pop rbp
        ret
cmm_LBB9_3:
        mov dword[values+20], eax
        xor esi, esi
        cmp eax, 1
        sete sil
        lea rax, [cmm_L_str_8]
        lea rcx, [cmm_L_str_9]
        cmove rcx, rax
        mov qword[message], rcx
        push 5
        pop rdi
        call SaveCfg
        pop rbp
        jmp ReDraw
ClickControl:
        push rbp
        mov rbp, rsp
        cmp esi, 256
        jl cmm_LBB10_5
        add edi, -17
        cmp edi, 412
        ja cmm_LBB10_8
        movzx eax, sil
        mov cl, 27
        div cl
        lea edx, [rsi - 256]
        movzx ecx, ah
        cmp edx, 107
        ja cmm_LBB10_8
        cmp cl, 14
        ja cmm_LBB10_8
        movzx eax, al
        lea rcx, [check_order]
        movzx edi, byte[rax + rcx]
        pop rbp
        jmp Toggle
cmm_LBB10_5:
        lea eax, [rsi - 163]
        push 30
        pop rcx
        xor edx, edx
        div ecx
        lea ecx, [rdi - 88]
        cmp ecx, -35
        jb cmm_LBB10_8
        lea ecx, [rsi - 241]
        cmp ecx, -78
        jb cmm_LBB10_8
        cmp edx, 17
        ja cmm_LBB10_8
        add esi, -223
        cmp esi, 30
        push 8
        pop rcx
        push 1
        pop rdx
        cmovb edx, ecx
        mov ecx, 999
        push 64
        pop r8
        cmovb r8d, ecx
        mov ecx, eax
        mov r9d, edx
        neg r9d
        cmp edi, 70
        cmovb r9d, edx
        lea rdx, [values]
        add r9d, dword[rdx + 4*rcx]
        xor esi, esi
        test r9d, r9d
        cmovg esi, r9d
        cmp r9d, r8d
        cmovg esi, r8d
        mov edi, eax
        pop rbp
        jmp ApplyCfg
cmm_LBB10_8:
        pop rbp
        ret
Hovered:
        push rbp
        mov rbp, rsp
        movzx eax, di
        shr edi, 16
        add eax, -18
        mov ecx, dword[frame_w]
        add ecx, -36
        cmp eax, ecx
        setb al
        add edi, -18
        cmp edi, 130
        setb cl
        and cl, al
        movzx eax, cl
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
        sub rsp, 24
        call LoadCfg
        call ReDraw
        push 4
        pop r12
        push 50
        pop r13
        lea rbx, [rbp - 48]
        xor r14d, r14d
cmm_LBB12_1:
        mov rax, qword[wheel_until]
        cmp dword[values+20], 2
        mov rdi, r12
        je cmm_LBB12_3
        mov rdi, r13
cmm_LBB12_3:
        test rax, rax
        cmovne rdi, r12
        cmp dword[held], 0
        cmovne rdi, r12
        mov rsi, rbx
        call wait_input
        test ax, 520
        je cmm_LBB12_6
        mov edi, eax
        call read_scroll
        mov edi, eax
        call Hovered
        test eax, eax
        je cmm_LBB12_9
        mov rax, qword[rbp - 48]
        add rax, 10
        mov qword[wheel_until], rax
        jmp cmm_LBB12_8
cmm_LBB12_6:
        mov rcx, qword[wheel_until]
        dec rcx
        cmp rcx, qword[rbp - 48]
        jae cmm_LBB12_13
        and qword[wheel_until], 0
cmm_LBB12_8:
        call ReDraw
cmm_LBB12_9:
        mov r15, qword[rbp - 48]
        cmp r15, r14
        jb cmm_LBB12_1
        add r15, 50
        call RefreshHelpers
        test eax, eax
        jle cmm_LBB12_12
        call ReDraw
cmm_LBB12_12:
        mov r14, r15
        jmp cmm_LBB12_1
cmm_LBB12_13:
        test al, 1
        jne cmm_LBB12_17
        lea rdi, [rbp - 52]
        call poll_client
        mov r15d, eax
        mov edi, eax
        call Hovered
        mov ecx, dword[rbp - 52]
        mov edx, ecx
        and edx, 7
        test eax, eax
        cmove edx, eax
        cmp dword[held], edx
        jne cmm_LBB12_21
        bt ecx, 8
        setae cl
        or cl, al
        je cmm_LBB12_22
        call CheckComMouse
        jmp cmm_LBB12_9
cmm_LBB12_17:
        xor eax, eax
        call read_scan
        cmp eax, 59
        je cmm_LBB12_24
        cmp eax, 60
        je cmm_LBB12_23
        cmp eax, 61
        je cmm_LBB12_26
        cmp eax, 1
        jne cmm_LBB12_9
        jmp cmm_LBB12_27
cmm_LBB12_21:
        mov dword[held], edx
        jmp cmm_LBB12_8
cmm_LBB12_22:
        movzx edi, r15w
        shr r15d, 16
        mov esi, r15d
        call ClickControl
        jmp cmm_LBB12_9
cmm_LBB12_23:
        push 5
        jmp cmm_LBB12_25
cmm_LBB12_24:
        push 3
        jmp cmm_LBB12_25
cmm_LBB12_26:
        push 6
cmm_LBB12_25:
        pop rdi
        call Toggle
        jmp cmm_LBB12_9
cmm_LBB12_27:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
RefreshHelpers:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        xor ebx, ebx
        push 3
        pop r14
        lea r12, [resident]
        lea r13, [values]
        push 1
        pop r15
cmm_LBB13_1:
        cmp r14, 5
        je cmm_LBB13_4
        mov edi, r14d
        call pointer_owner
        test rax, rax
        js cmm_LBB13_3
        cmp rdx, -1
        je cmm_LBB13_3
        cmp qword[r12 + 8*r14], rdx
        jne cmm_LBB13_8
        movsxd rcx, dword[r13 + 4*r14]
        cmp rax, rcx
        je cmm_LBB13_9
cmm_LBB13_8:
        lea rcx, [8*r14]
        mov qword[rcx + r12], rdx
        mov dword[r13 + 4*r14], eax
        mov ebx, r15d
cmm_LBB13_9:
        inc r14
        jmp cmm_LBB13_1
cmm_LBB13_3:
        push -1
        pop rbx
cmm_LBB13_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_L_str:
        db 43,0
cmm_L_str_1:
        db 45,0
        align 16
labels:
        dq cmm_L_str_11
        dq cmm_L_str_12
        dq cmm_L_str_13
        dq cmm_L_str_14
        dq cmm_L_str_15
        dq cmm_L_str_16
        dq cmm_L_str_17
check_order:
        db 3,5,4,6
cmm_L_str_2:
        db 67,108,105,99,107,32,111,110,32,116,104,105,115,32,97,114,101,97,32,116,111,0
cmm_L_str_3:
        db 99,104,101,99,107,32,121,111,117,114,32,109,111,117,115,101,32,98,117,116,116,111,110,115,0
        align 16
ini_path:
        db 47,83,69,84,84,73,78,71,83,47,83,89,83,84,69,77,46,73,78,73,0
cmm_L_str_4:
        db 67,111,117,108,100,32,110,111,116,32,115,97,118,101,32,115,101,116,116,105,110,103,115,0
cmm_L_str_5:
        db 68,101,116,101,99,116,105,110,103,32,115,101,114,105,97,108,32,109,111,117,115,101,46,46,46,0
cmm_L_str_6:
        db 67,111,117,108,100,32,110,111,116,32,99,104,101,99,107,32,109,111,117,115,101,32,104,101,108,112,101,114,115,0
cmm_L_str_7:
        db 67,111,117,108,100,32,110,111,116,32,115,116,111,112,32,109,111,117,115,101,32,104,101,108,112,101,114,0
cmm_L_str_8:
        db 83,101,114,105,97,108,32,109,111,117,115,101,32,100,101,116,101,99,116,101,100,0
cmm_L_str_9:
        db 83,101,114,105,97,108,32,109,111,117,115,101,32,110,111,116,32,102,111,117,110,100,0
        align 16
panels_img_data:
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,2,2,2,2,2,2,1,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,2,2,2,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,2,2,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,2,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,2,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,2,2,2,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,0,0,0,0,0,0,0,0,0,0,0,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,5,5,5,5,5,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,0,0,0,0,0,0,0,0,0,0,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,5,5,5,5,5,5,5,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,0,0,0,0,0,0,0,0,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,5,5,5,5,5,5,5,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,0,0,0,0,0,0,0,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,5,5,5,5,5,5,5,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,0,0,0,0,0,0,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,5,5,5,5,5,5,5,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,0,0,0,0,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,5,5,5,5,5,5,5,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,0,0,0,0,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,5,5,5,5,5,5,5,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,0,0,0,0,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,5,5,5,5,5,5,5,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,0,0,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,5,5,5,5,5,5,5,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,0,0,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,5,5,5,5,5,5,5,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,0,0,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,5,5,5,5,5,5,5,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,0,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,5,5,5,5,5,5,5,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,5,5,5,5,5,5,5,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,5,5,5,5,5,5,5,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,5,5,5,5,5,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,2,2,2,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,1,1,2,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,2,1,1,2,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,2,1,1,2,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,2,1,1,2,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,2,1,1,2,2,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,2,1,1,2,2,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,2,2,1,0,2,2,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,2,2,1,0,2,2,2,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,2,2,2,0,0,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,0,0,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,0,0,1,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,1,0,0,1,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,1,0,0,0,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,0,0,0,0,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,0,0,0,0,1,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,1,0,0,0,0,1,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,1,0,0,0,0,1,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,1,0,0,0,0,1,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,2,1,0,0,0,0,2,2,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,2,1,0,0,0,0,2,2,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,2,2,0,0,0,0,2,2,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,2,2,0,0,0,0,2,2,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,2,2,2,0,0,0,1,2,2,2,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,2,2,2,0,0,0,1,2,2,2,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,2,2,2,0,0,0,1,2,2,2,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,2,2,2,2,1,0,0,1,2,2,2,2,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,2,2,2,2,1,0,0,2,2,2,2,2,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,2,2,2,2,1,0,0,2,2,2,2,2,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,2,2,2,2,2,1,0,0,2,2,2,2,2,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,2,2,2,2,2,2,0,0,2,2,2,2,2,2,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,2,2,2,2,2,2,0,0,2,2,2,2,2,2,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,2,2,2,2,2,2,2,0,1,2,2,2,2,2,2,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,2,2,2,2,2,2,2,0,1,2,2,2,2,2,2,2,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,2,2,2,2,2,2,2,0,1,2,2,2,2,2,2,2,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,2,2,2,2,2,2,2,0,1,2,2,2,2,2,2,2,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,2,2,2,2,2,2,2,2,0,1,2,2,2,2,2,2,2,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,2,2,2,2,2,2,2,2,0,1,2,2,2,2,2,2,2,2,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,2,2,2,2,2,2,2,2,0,0,2,2,2,2,2,2,2,2,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,2,2,2,2,2,2,2,2,2,0,0,2,2,2,2,2,2,2,2,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,2,2,2,2,2,2,2,2,2,0,0,2,2,2,2,2,2,2,2,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,2,2,2,2,2,2,2,2,2,0,0,2,2,2,2,2,2,2,2,2,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,2,2,2,2,2,2,2,2,2,0,0,2,2,2,2,2,2,2,2,2,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,2,2,2,2,2,2,2,2,2,1,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,2,2,2,2,2,2,2,2,2,1,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,0,0,2,2,2,2,2,2,2,2,2,2,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,0,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,2,2,2,2,2,2,2,2,2,2,2,2,2,1,0,0,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,2,2,2,2,2,2,2,2,2,2,1,0,0,0,0,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,0,0,0,0,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,0,0,0,0,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,0,0,0,0,0,0,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,1,1,1,1,1,1,1,1,1,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,0,0,0,0,0,0,0,0,0,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,2,2,2,2,2,2,2,2,2,1,1,1
        db 22 dup 0
cmm_L_str_11:
        db 77,111,117,115,101,32,112,111,105,110,116,101,114,32,115,112,101,101,100,32,100,105,118,105,100,101,114,0
cmm_L_str_12:
        db 77,111,117,115,101,32,112,111,105,110,116,101,114,32,115,101,110,115,105,116,105,118,105,116,121,0
cmm_L_str_13:
        db 77,111,117,115,101,32,100,111,117,98,108,101,32,99,108,105,99,107,32,100,101,108,97,121,0
cmm_L_str_14:
        db 69,110,97,98,108,101,32,109,111,117,115,101,32,101,109,117,108,97,116,105,111,110,32,117,115,105,110,103,32,107,101,121,98,111,97,114,100,32,78,117,109,80,97,100,32,40,70,49,41,0
cmm_L_str_15:
        db 84,104,114,111,117,103,104,32,115,99,114,101,101,110,32,115,105,100,101,115,32,102,111,114,32,112,111,105,110,116,101,114,0
cmm_L_str_16:
        db 76,111,97,100,32,109,111,117,115,101,32,100,114,105,118,101,114,32,102,111,114,32,67,79,77,45,112,111,114,116,32,40,70,50,41,0
cmm_L_str_17:
        db 76,101,103,97,99,121,32,80,83,47,50,32,100,117,97,108,45,119,104,101,101,108,32,101,110,99,111,100,105,110,103,32,40,70,51,41,0
cmm_L_str_18:
        db 77,111,117,115,101,77,117,108,32,97,110,100,32,77,97,100,32,77,111,117,115,101,32,97,99,116,105,118,101,0
cmm_L_str_19:
        db 77,111,117,115,101,77,117,108,32,97,99,116,105,118,101,0
cmm_L_str_20:
        db 77,97,100,32,77,111,117,115,101,32,97,99,116,105,118,101,0
align 16
cmm_initial:
        align 4
        pal = cmm_rw + ($ - cmm_initial)
        dd 15790835
        dd 11251890
        dd 2962749
        dd 16777215
        dd 16777215
        dd 2962749
        dd 16777215
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 16
values:
        rb 28
        align 16
resident:
        rb 56
        align 4
held:
        rb 4
        align 8
wheel_until:
        rb 8
        align 8
message:
        rb 8
        align 16
ini_data:
        rb 16384
        align 1
itoa.buf:
        rb 12
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
