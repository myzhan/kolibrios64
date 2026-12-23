; Generated native x86-64 assembly.
_Z15DrawPanelsImagejjjjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, edx
        mov r14d, esi
        mov ebx, edi
        test r8d, r8d
        je cmm_LBB0_2
        mov eax, ecx
        add eax, 1073741824
        push 37
        pop rdx
        push 27
        pop rcx
        mov edi, ebx
        mov esi, r14d
        mov r8d, eax
        xor r9d, r9d
        call _ZL12DefineButtoniiiijj
cmm_LBB0_2:
        imul ecx, r15d, 999
        lea rax, [_ZL15panels_img_data]
        add rax, rcx
        je cmm_LBB0_11
        cmp ebx, -36
        setl cl
        cmp r14d, -26
        setl dl
        or dl, cl
        jne cmm_LBB0_11
        mov esi, dword[frame_w]
        mov dword[rbp - 44], esi
        sub esi, ebx
        setg dl
        mov edi, dword[frame_h]
        sub edi, r14d
        setg r8b
        and r8b, dl
        cmp r8b, 1
        jne cmm_LBB0_11
        push 37
        pop rdx
        cmp esi, 37
        cmovl edx, esi
        push 27
        pop rsi
        cmp edi, 27
        cmovl esi, edi
        mov edi, r14d
        neg edi
        mov r8d, r14d
        sar r8d, 31
        and r8d, edi
        mov edi, ebx
        neg edi
        mov r9d, ebx
        sar r9d, 31
        and r9d, edi
        movsxd rdi, r9d
        movsxd r8, r8d
        xor r9d, r9d
        test ebx, ebx
        cmovle ebx, r9d
        test r14d, r14d
        cmovg r9d, r14d
        imul r9d, dword[rbp - 44]
        add r9d, ebx
        lea r10, [panels_img_pal]
        mov r11d, 16777215
        lea rbx, [frame]
cmm_LBB0_6:
        cmp r8, rsi
        jge cmm_LBB0_11
        imul r14, r8, 37
        add r14, rax
        mov r15d, r9d
        mov r12, rdi
cmm_LBB0_8:
        cmp r12, rdx
        jge cmm_LBB0_9
        movzx r13d, byte[r14 + r12]
        mov r13d, dword[r10 + 4*r13]
        and r13d, r11d
        mov ecx, r15d
        mov dword[rbx + 4*rcx], r13d
        inc r12
        inc r15d
        jmp cmm_LBB0_8
cmm_LBB0_9:
        inc r8
        add r9d, dword[rbp - 44]
        jmp cmm_LBB0_6
cmm_LBB0_11:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
        js cmm_LBB1_1
        mov r15d, edx
        test edx, edx
        jle cmm_LBB1_19
        mov r14d, ecx
        mov r12d, esi
        mov r13d, edi
        mov eax, dword[_ZL9cmm_count]
        lea rdx, [_ZL11cmm_buttons+16]
        xor ecx, ecx
cmm_LBB1_8:
        cmp rax, rcx
        je cmm_LBB1_11
        cmp dword[rdx], ebx
        je cmm_LBB1_12
        inc rcx
        add rdx, 20
        jmp cmm_LBB1_8
cmm_LBB1_1:
        mov eax, dword[_ZL9cmm_count]
        imul rax, rax, 20
        xor ecx, ecx
        lea rdx, [_ZL11cmm_buttons]
        xor esi, esi
cmm_LBB1_2:
        cmp rax, rcx
        je cmm_LBB1_18
        mov edi, dword[rcx + rdx + 16]
        xor edi, ebx
        test edi, 16777215
        je cmm_LBB1_5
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
cmm_LBB1_5:
        add rcx, 20
        jmp cmm_LBB1_2
cmm_LBB1_18:
        mov dword[_ZL9cmm_count], esi
        jmp cmm_LBB1_19
cmm_LBB1_11:
        mov ecx, eax
cmm_LBB1_12:
        cmp ecx, 512
        je cmm_LBB1_19
        cmp ecx, eax
        jne cmm_LBB1_15
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB1_15:
        mov eax, ecx
        imul rax, rax, 20
        lea rcx, [_ZL11cmm_buttons]
        mov dword[rax + rcx], r13d
        mov dword[rax + rcx + 4], r12d
        mov dword[rax + rcx + 8], r15d
        mov dword[rax + rcx + 12], r14d
        mov dword[rax + rcx + 16], ebx
        cmp ebx, 1073741823
        ja cmm_LBB1_19
        mov edi, r13d
        mov esi, r12d
        mov edx, r15d
        mov ecx, r14d
        mov r8d, r9d
        call _ZL7DrawBariiiij
        cmp ebx, 536870911
        ja cmm_LBB1_19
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
cmm_LBB1_19:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z8disabledj:
        push rbp
        mov rbp, rsp
        cmp edi, dword[dkFsize+8]
        jne cmm_LBB2_1
cmm_LBB2_3:
        cmp dword[dock_config+4], 0
cmm_LBB2_8:
        sete al
cmm_LBB2_9:
        pop rbp
        ret
cmm_LBB2_1:
        cmp edi, 200
        je cmm_LBB2_3
        cmp edi, dword[dkAshow+8]
        je cmm_LBB2_3
        cmp edi, 260
        je cmm_LBB2_7
        lea ecx, [rdi - 116]
        xor eax, eax
        cmp ecx, -16
        jb cmm_LBB2_9
        cmp edi, dword[taskbar_on+8]
        je cmm_LBB2_9
cmm_LBB2_7:
        cmp dword[taskbar_on+12], 0
        jmp cmm_LBB2_8
        align 2, 0x90
_ZN8checkbox4drawEjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14d, esi
        mov r15, rdi
        mov r13d, dword[rdi + 8]
        mov edi, r13d
        call _Z8disabledj
        test al, al
        mov r9d, 14348026
        mov eax, 14869736
        cmovne r9d, eax
        mov ecx, 1184274
        mov r12d, 7831174
        cmove r12d, ecx
        cmp dword[r15 + 12], 0
        cmove r9d, eax
        add r13d, 536870912
        push 22
        pop rcx
        mov edi, r14d
        mov esi, ebx
        mov edx, 278
        mov r8d, r13d
        call _ZL12DefineButtoniiiijj
        lea edi, [r14 + 6]
        add ebx, 3
        cmp dword[r15 + 12], 0
        lea rax, [cmm_L_str_13]
        lea rcx, [cmm_L_str_12]
        cmove rcx, rax
        mov esi, ebx
        mov edx, r12d
        call draw_text
        add r14d, 36
        mov rcx, qword[r15]
        mov edi, r14d
        mov esi, ebx
        mov edx, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_text
        align 2, 0x90
_ZN8checkbox5clickEj:
        push rbp
        mov rbp, rsp
        cmp esi, dword[rdi + 8]
        jne cmm_LBB4_1
        xor byte[rdi + 12], 1
        mov al, 1
        jmp cmm_LBB4_3
cmm_LBB4_1:
        xor eax, eax
cmm_LBB4_3:
        pop rbp
        ret
        align 2, 0x90
_ZN13more_less_box4drawEjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r13d, esi
        mov r14, rdi
        mov eax, dword[rdi]
        push 10
        pop rcx
        xor edx, edx
        div ecx
        add al, 48
        lea rcx, [rbp - 42]
        mov byte[rcx - 1], al
        or dl, 48
        mov byte[rcx], dl
        mov byte[rcx + 1], 0
        lea r15d, [rbx + 3]
        mov edi, dword[rdi + 24]
        call _Z8disabledj
        test al, al
        mov eax, 1184274
        mov r12d, 7831174
        mov edx, 7831174
        cmove edx, eax
        mov rcx, qword[r14 + 16]
        mov edi, r13d
        mov esi, r15d
        call draw_text
        mov r9d, dword[r14 + 24]
        lea r8, [cmm_L_str_17]
        push 25
        pop r13
        mov edi, 204
        mov esi, ebx
        mov edx, r13d
        mov ecx, 14869736
        call _Z6buttonjjjjPKcj
        mov edi, dword[r14 + 24]
        call _Z8disabledj
        test al, al
        mov eax, 1184274
        cmove r12d, eax
        cmp dword[r14], 10
        lea rcx, [rbp - 43]
        lea rax, [rbp - 42]
        cmovb rcx, rax
        mov edi, 244
        mov esi, r15d
        mov edx, r12d
        call draw_text
        mov r9d, dword[r14 + 24]
        inc r9d
        lea r8, [cmm_L_str_18]
        mov edi, 280
        mov esi, ebx
        mov edx, r13d
        mov ecx, 14869736
        call _Z6buttonjjjjPKcj
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z6buttonjjjjPKcj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r15d, r9d
        mov rbx, r8
        mov r9d, ecx
        mov r14d, esi
        mov r12d, edi
        lea r8d, [r15 + 536870912]
        push 22
        pop rcx
        call _ZL12DefineButtoniiiijj
        add r12d, 6
        add r14d, 3
        mov edi, r15d
        call _Z8disabledj
        test al, al
        mov eax, 1184274
        mov edx, 7831174
        cmove edx, eax
        mov edi, r12d
        mov esi, r14d
        mov rcx, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp draw_text
        align 2, 0x90
_ZN13more_less_box5clickEj:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 24]
        cmp esi, ecx
        jne cmm_LBB7_3
        mov eax, dword[rdi]
        cmp eax, dword[rdi + 4]
        jbe cmm_LBB7_3
        dec eax
        jmp cmm_LBB7_7
cmm_LBB7_3:
        inc ecx
        cmp esi, ecx
        jne cmm_LBB7_4
        mov eax, dword[rdi]
        cmp eax, dword[rdi + 8]
        jae cmm_LBB7_4
        inc eax
cmm_LBB7_7:
        mov dword[rdi], eax
        mov al, 1
        jmp cmm_LBB7_8
cmm_LBB7_4:
        xor eax, eax
cmm_LBB7_8:
        pop rbp
        ret
_Z11LoadTaskbarv:
        push rbp
        mov rbp, rsp
        mov eax, dword[taskbar_config+4]
        mov ecx, eax
        and ecx, 1
        mov dword[taskbar_on+12], ecx
        mov ecx, eax
        shr ecx, 1
        and ecx, 1
        mov dword[tbAttach+12], ecx
        mov ecx, eax
        shr ecx, 2
        and ecx, 1
        mov dword[tbMenuButton+12], ecx
        mov ecx, eax
        shr ecx, 3
        and ecx, 1
        mov dword[tbClock+12], ecx
        mov ecx, eax
        shr ecx, 4
        and ecx, 1
        mov dword[tbMinLeftButton+12], ecx
        mov ecx, eax
        shr ecx, 5
        and ecx, 1
        mov dword[tbMinRightButton+12], ecx
        mov ecx, eax
        shr ecx, 6
        and ecx, 1
        mov dword[tbSoftenUp+12], ecx
        mov ecx, eax
        shr ecx, 7
        and ecx, 1
        mov dword[tbSoftenDown+12], ecx
        mov ecx, eax
        shr ecx, 8
        and ecx, 1
        mov dword[tbChangeLang+12], ecx
        shr eax, 9
        and eax, 1
        mov dword[tbCpuUsage+12], eax
        mov eax, dword[taskbar_config+8]
        mov dword[tbPanelHeight], eax
        mov eax, dword[taskbar_config+12]
        mov dword[tbSoftenHeight], eax
        mov eax, dword[taskbar_config+16]
        mov dword[tbButtonOffset], eax
        pop rbp
        ret
_Z7LoadCfgv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        lea rcx, [dock_config]
        xor ebx, ebx
        push 13
        pop rdi
        push 95
        pop rsi
        push 6
        pop rdx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB9_3
        lea rcx, [taskbar_config]
        xor ebx, ebx
        push 13
        pop rdi
        push 96
        pop rsi
        xor edx, edx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB9_3
        call _Z11LoadTaskbarv
        mov eax, dword[dock_config+4]
        mov ecx, dword[dock_config+8]
        mov edx, ecx
        shr edx, 8
        and edx, 7
        test eax, eax
        cmovne edx, eax
        test edx, edx
        push 2
        pop rax
        cmovne eax, edx
        mov dword[preferred_edge], eax
        mov eax, ecx
        and eax, 1
        mov dword[dkFsize+12], eax
        shr ecx, 1
        and ecx, 1
        mov dword[dkAshow+12], ecx
        mov bl, 1
cmm_LBB9_3:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z29SaveSettingsAndRestartProcessh:
        push rbp
        mov rbp, rsp
        test edi, edi
        je cmm_LBB10_2
        lea rcx, [dock_config]
        mov eax, dword[dock_config+8]
        and eax, -4
        or eax, dword[dkFsize+12]
        mov edx, dword[dkAshow+12]
        add edx, edx
        or edx, eax
        mov dword[dock_config+8], edx
        push 13
        pop rdi
        push 95
        pop rsi
        push 7
        jmp cmm_LBB10_3
cmm_LBB10_2:
        lea rcx, [taskbar_config]
        mov eax, -1024
        and eax, dword[taskbar_config+4]
        or eax, dword[taskbar_on+12]
        mov edx, dword[tbAttach+12]
        add edx, edx
        mov esi, dword[tbMenuButton+12]
        shl esi, 2
        or esi, edx
        or esi, eax
        mov eax, dword[tbClock+12]
        shl eax, 3
        mov edx, dword[tbMinLeftButton+12]
        shl edx, 4
        or edx, eax
        mov eax, dword[tbMinRightButton+12]
        shl eax, 5
        or eax, edx
        or eax, esi
        mov edx, dword[tbSoftenUp+12]
        shl edx, 6
        mov esi, dword[tbSoftenDown+12]
        shl esi, 7
        or esi, edx
        mov edx, dword[tbChangeLang+12]
        shl edx, 8
        or edx, esi
        mov esi, dword[tbCpuUsage+12]
        shl esi, 9
        or esi, edx
        or esi, eax
        mov dword[taskbar_config+4], esi
        mov eax, dword[tbPanelHeight]
        mov dword[taskbar_config+8], eax
        mov eax, dword[tbSoftenHeight]
        mov dword[taskbar_config+12], eax
        mov eax, dword[tbButtonOffset]
        mov dword[taskbar_config+16], eax
        push 13
        pop rdi
        push 96
        pop rsi
        push 1
cmm_LBB10_3:
        pop rdx
        xor r8d, r8d
        call cmm_call
        xor ecx, ecx
        neg rax
        setae cl
        lea eax, [2*rcx - 1]
        mov dword[status], eax
        pop rbp
        ret
_Z17ApplyDockPositionjjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edx
        mov r14d, esi
        mov r15d, edi
        or dword[status], -1
        lea rcx, [live_dock]
        push 13
        pop rdi
        push 95
        pop rsi
        push 6
        pop rdx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB11_6
        mov dword[live_dock+4], r15d
        lea rcx, [live_dock]
        mov eax, dword[live_dock+8]
        and eax, -4
        lea r12d, [rbx + rbx]
        or r12d, r14d
        or eax, r12d
        mov dword[live_dock+8], eax
        push 13
        pop rdi
        push 95
        pop rsi
        push 7
        pop rdx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB11_6
        mov dword[dock_config+4], r15d
        test r15d, r15d
        je cmm_LBB11_3
        mov dword[preferred_edge], r15d
        mov eax, r15d
        jmp cmm_LBB11_5
cmm_LBB11_3:
        mov eax, dword[preferred_edge]
cmm_LBB11_5:
        shl eax, 8
        xor ecx, ecx
        test r15d, r15d
        cmove ecx, eax
        or r12d, ecx
        mov dword[dock_config+8], r12d
        mov dword[dkFsize+12], r14d
        mov dword[dkAshow+12], ebx
        mov dword[status], 3
cmm_LBB11_6:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_Z14reload_taskbarv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 13
        pop rdi
        push 96
        pop rsi
        push 2
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        push -2
        pop rbx
        test rax, rax
        js cmm_LBB12_3
        lea rcx, [taskbar_config]
        push 13
        pop rdi
        push 96
        pop rsi
        xor edx, edx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB12_3
        call _Z11LoadTaskbarv
        push 2
        pop rbx
cmm_LBB12_3:
        mov dword[status], ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z6lengthPKc:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
cmm_LBB13_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB13_1
        pop rbp
        ret
_Z5fieldjjPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 56
        mov r15, rdx
        mov ebx, esi
        mov r14d, edi
        mov rdi, rdx
        call _Z6lengthPKc
        mov ecx, dword[edit_field]
        lea esi, [rax - 50]
        xor edx, edx
        cmp ebx, ecx
        cmovne rsi, rdx
        cmp eax, 51
        cmovb rsi, rdx
        add rsi, r15
cmm_LBB14_1:
        cmp rdx, 50
        je cmm_LBB14_4
        mov al, byte[rsi + rdx]
        test al, al
        je cmm_LBB14_4
        mov byte[rbp + rdx - 80], al
        inc rdx
        jmp cmm_LBB14_1
cmm_LBB14_4:
        cmp ebx, ecx
        mov byte[rbp + rdx - 80], 0
        mov eax, 14348026
        mov ecx, 16777215
        cmove ecx, eax
        add ebx, 240
        lea r8, [rbp - 80]
        mov edi, 269
        mov esi, r14d
        mov edx, 414
        mov r9d, ebx
        call _Z6buttonjjjjPKcj
        add rsp, 56
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
_Z16DrawDockControlsh:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        cmp dword[dock_config+4], 0
        mov eax, 14869736
        mov r15d, 14348026
        cmove r15d, eax
        lea rax, [cmm_L_str_20]
        lea r12, [cmm_L_str_19]
        cmove r12, rax
        cmp dword[dkFsize+12], 0
        lea rax, [cmm_L_str_22]
        lea r14, [cmm_L_str_21]
        cmove r14, rax
        cmp dword[dkAshow+12], 0
        lea rax, [cmm_L_str_24]
        lea rbx, [cmm_L_str_23]
        cmove rbx, rax
        test edi, edi
        je cmm_LBB15_2
        push 122
        pop rcx
        mov edi, 506
        mov esi, 198
        mov edx, 179
        mov r8d, 10331565
        mov r9d, 16777215
        call _ZL15DrawRectangle3Diiiijj
        push 119
        pop rdx
        mov edi, 512
        mov esi, 205
        mov ecx, r15d
        mov r8, r12
        mov r9d, 259
        call _Z6buttonjjjjPKcj
        mov edx, dword[preferred_edge]
        inc edx
        mov r8d, dword[dock_config+4]
        mov edi, 642
        mov esi, 202
        mov ecx, 200
        call _Z15DrawPanelsImagejjjjj
        cmp dword[dock_config+4], 0
        mov eax, 7831174
        mov edx, 1184274
        cmove edx, eax
        mov eax, dword[preferred_edge]
        lea rcx, [_ZL5edges]
        mov rcx, qword[rcx + 8*rax]
        mov edi, 518
        mov esi, 231
        call draw_text
        mov r9d, dword[dkFsize+8]
        mov edi, 512
        mov esi, 253
        mov edx, 167
        mov ecx, 14869736
        mov r8, r14
        call _Z6buttonjjjjPKcj
        mov r9d, dword[dkAshow+8]
        mov edi, 512
        mov esi, 293
        mov edx, 167
        mov ecx, 14869736
        mov r8, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z6buttonjjjjPKcj
cmm_LBB15_2:
        mov r9d, dword[dkFsize+8]
        push 17
        pop rdi
        push 50
        pop r13
        mov esi, r13d
        mov edx, 137
        mov ecx, 14869736
        mov r8, r14
        call _Z6buttonjjjjPKcj
        mov r9d, dword[dkAshow+8]
        mov edi, 165
        mov esi, r13d
        mov edx, 161
        mov ecx, 14869736
        mov r8, rbx
        call _Z6buttonjjjjPKcj
        push 93
        pop rdx
        mov edi, 590
        mov esi, r13d
        mov ecx, r15d
        mov r8, r12
        mov r9d, 259
        call _Z6buttonjjjjPKcj
        mov edx, dword[preferred_edge]
        inc edx
        mov r8d, dword[dock_config+4]
        push 79
        pop rsi
        mov edi, 646
        mov ecx, 200
        call _Z15DrawPanelsImagejjjjj
        cmp dword[dock_config+4], 0
        mov eax, 7831174
        mov edx, 1184274
        cmove edx, eax
        lea rcx, [cmm_L_str_25]
        push 85
        pop rsi
        mov edi, 370
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_text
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
_Z14draw_dock_pagev:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov eax, dword[selected]
        imul rsi, rax, 8232
        lea rax, [dock_config]
        mov ecx, dword[rsi + rax + 16]
        push 10
        pop rdi
        cmp ecx, 100
        jb cmm_LBB17_2
        push 1
        pop r8
        push 100
        pop r9
        mov eax, ecx
        xor edx, edx
        div r9d
        add al, 48
        mov byte[rbp - 44], al
        jmp cmm_LBB17_3
cmm_LBB17_2:
        xor r8d, r8d
        cmp ecx, 10
        jb cmm_LBB17_4
cmm_LBB17_3:
        mov eax, ecx
        xor edx, edx
        div edi
        xor edx, edx
        div edi
        or dl, 48
        mov eax, r8d
        inc r8d
        mov byte[rbp + rax - 44], dl
cmm_LBB17_4:
        lea rax, [dock_config]
        add rax, rsi
        add rax, 16
        mov qword[rbp - 56], rax
        xor ebx, ebx
        mov eax, ecx
        xor edx, edx
        div edi
        or dl, 48
        mov eax, r8d
        mov byte[rbp + rax - 44], dl
        mov byte[rbp + rax - 43], 0
        lea rcx, [cmm_L_str_26]
        push 17
        pop rdi
        push 18
        pop rsi
        mov edx, 1184274
        call draw_text
        mov r14d, 151
        lea r13, [_ZL5edges]
        push 14
        pop r15
        push 98
        pop r12
cmm_LBB17_5:
        cmp rbx, 5
        je cmm_LBB17_6
        mov eax, dword[dock_config+4]
        cmp rbx, rax
        mov ecx, 14869736
        mov eax, 14348026
        cmove ecx, eax
        mov r8, qword[r13]
        lea r9d, [rbx + 210]
        mov edi, r14d
        mov esi, r15d
        mov edx, r12d
        call _Z6buttonjjjjPKcj
        inc rbx
        add r14d, 105
        add r13, 8
        jmp cmm_LBB17_5
cmm_LBB17_6:
        xor r15d, r15d
        xor edi, edi
        call _Z16DrawDockControlsh
        mov rax, qword[rbp - 56]
        cmp dword[rax + 4], 1
        lea rax, [cmm_L_str_27]
        lea r8, [cmm_L_str_28]
        cmove r8, rax
        push 50
        pop rsi
        mov edi, 340
        mov edx, 243
        mov ecx, 14869736
        mov r9d, 258
        call _Z6buttonjjjjPKcj
        lea rcx, [cmm_L_str_29]
        push 17
        pop r14
        push 90
        pop rsi
        mov edi, r14d
        mov edx, 1184274
        call draw_text
        push 114
        pop rsi
        mov edi, r14d
        mov edx, 225
        mov ecx, 242
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        mov ebx, 14348026
        lea r13, [cmm_L_str_30]
        lea r12, [rbp - 96]
cmm_LBB17_7:
        cmp r15d, 11
        je cmm_LBB17_16
        mov r9d, dword[list_top]
        add r9d, r15d
        cmp r9d, dword[dock_config+12]
        jae cmm_LBB17_16
        imul rax, r9, 8232
        lea rcx, [dock_config]
        add rcx, rax
        add rcx, 24
        xor eax, eax
cmm_LBB17_10:
        cmp rax, 26
        je cmm_LBB17_11
        mov dl, byte[rcx + rax]
        test dl, dl
        je cmm_LBB17_12
        mov byte[rbp + rax - 96], dl
        inc rax
        jmp cmm_LBB17_10
cmm_LBB17_11:
        push 26
        pop rax
cmm_LBB17_12:
        mov ecx, eax
        mov byte[rbp + rcx - 96], 0
        imul esi, r15d, 22
        add esi, 114
        cmp r9d, dword[selected]
        mov ecx, 16777215
        cmove ecx, ebx
        test eax, eax
        mov r8, r12
        cmove r8, r13
        add r9d, 220
        mov edi, r14d
        mov edx, 225
        call _Z6buttonjjjjPKcj
        inc r15d
        jmp cmm_LBB17_7
cmm_LBB17_16:
        lea rcx, [cmm_L_str_31]
        push 90
        pop rsi
        mov edi, 269
        mov edx, 1184274
        call draw_text
        mov rbx, qword[rbp - 56]
        lea rdx, [rbx + 8]
        push 114
        pop rdi
        push 1
        pop rsi
        call _Z5fieldjjPKc
        lea rcx, [cmm_L_str_32]
        mov edi, 269
        mov esi, 151
        mov edx, 1184274
        call draw_text
        lea rdx, [rbx + 40]
        push 2
        pop rsi
        mov edi, 174
        call _Z5fieldjjPKc
        lea r8, [cmm_L_str_33]
        push 94
        pop rdx
        mov edi, 269
        mov esi, 203
        mov ecx, 14869736
        mov r9d, 250
        call _Z6buttonjjjjPKcj
        lea rcx, [cmm_L_str_34]
        mov edi, 269
        mov esi, 238
        mov edx, 1184274
        call draw_text
        add rbx, 4136
        push 3
        pop rsi
        mov edi, 261
        mov rdx, rbx
        call _Z5fieldjjPKc
        lea rcx, [cmm_L_str_35]
        mov edi, 269
        mov esi, 300
        mov edx, 1184274
        call draw_text
        push 4
        pop rsi
        lea rdx, [rbp - 44]
        mov edi, 323
        call _Z5fieldjjPKc
        lea r8, [cmm_L_str_36]
        push 17
        pop rdi
        push 91
        pop rdx
        mov esi, 370
        mov ecx, 14869736
        mov r9d, 251
        call _Z6buttonjjjjPKcj
        lea r8, [cmm_L_str_37]
        push 120
        pop rdi
        push 122
        pop rdx
        mov esi, 370
        mov ecx, 14869736
        mov r9d, 252
        call _Z6buttonjjjjPKcj
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_ZL7DrawBariiiij:
        test edx, edx
        je cmm_LBB18_8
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
        cmp rsi, rcx
        jge cmm_LBB18_7
        mov r11, rax
cmm_LBB18_4:
        cmp r11, rdx
        jge cmm_LBB18_5
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
        jmp cmm_LBB18_4
cmm_LBB18_5:
        inc rsi
        add rdi, r9
        jmp cmm_LBB18_2
cmm_LBB18_7:
        pop rbx
        pop rbp
cmm_LBB18_8:
        ret
_Z11DrawTaskbarv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        lea rdi, [taskbar_on]
        push 17
        pop rbx
        push 22
        pop r14
        mov esi, ebx
        mov edx, r14d
        call _ZN8checkbox4drawEjj
        lea rdi, [tbAttach]
        push 58
        pop r15
        mov esi, ebx
        mov edx, r15d
        call _ZN8checkbox4drawEjj
        lea rdi, [tbMenuButton]
        push 94
        pop r12
        mov esi, ebx
        mov edx, r12d
        call _ZN8checkbox4drawEjj
        lea rdi, [tbClock]
        mov esi, ebx
        mov edx, 130
        call _ZN8checkbox4drawEjj
        lea rdi, [tbMinLeftButton]
        mov esi, ebx
        mov edx, 166
        call _ZN8checkbox4drawEjj
        lea rdi, [tbMinRightButton]
        mov esi, 318
        mov edx, r14d
        call _ZN8checkbox4drawEjj
        lea rdi, [tbSoftenUp]
        mov esi, 318
        mov edx, r15d
        call _ZN8checkbox4drawEjj
        lea rdi, [tbSoftenDown]
        mov esi, 318
        mov edx, r12d
        call _ZN8checkbox4drawEjj
        lea rdi, [tbChangeLang]
        mov esi, 318
        mov edx, 130
        call _ZN8checkbox4drawEjj
        lea rdi, [tbCpuUsage]
        mov esi, 318
        mov edx, 166
        call _ZN8checkbox4drawEjj
        lea rdi, [tbPanelHeight]
        mov esi, ebx
        mov edx, 213
        call _ZN13more_less_box4drawEjj
        lea rdi, [tbSoftenHeight]
        mov esi, ebx
        mov edx, 253
        call _ZN13more_less_box4drawEjj
        lea rdi, [tbButtonOffset]
        mov esi, ebx
        mov edx, 293
        call _ZN13more_less_box4drawEjj
        lea rcx, [cmm_L_str_38]
        mov r14d, 1184274
        mov edi, 318
        mov esi, 216
        mov edx, 1184274
        call draw_text
        mov eax, dword[taskbar_config+20]
        lea rcx, [_ZL16keyboard_layouts.rel]
        movsxd r8, dword[rcx + 4*rax]
        add r8, rcx
        mov edi, 318
        mov esi, 253
        mov edx, 175
        mov ecx, 14869736
        mov r9d, 256
        call _Z6buttonjjjjPKcj
        lea r8, [cmm_L_str_39]
        mov edi, 318
        mov esi, 293
        mov edx, 175
        mov ecx, 14869736
        mov r9d, 257
        call _Z6buttonjjjjPKcj
        push 1
        pop rdi
        call _Z16DrawDockControlsh
        xor edx, edx
        cmp dword[tbAttach+12], 0
        sete dl
        mov r8d, dword[taskbar_on+12]
        mov edi, 318
        mov esi, 328
        mov ecx, 260
        call _Z15DrawPanelsImagejjjjj
        cmp dword[taskbar_on+12], 0
        mov edx, 7831174
        cmovne edx, r14d
        lea rcx, [cmm_L_str_25]
        mov edi, 366
        mov esi, 334
        call draw_text
        lea rcx, [cmm_L_str_40]
        mov edi, ebx
        mov esi, 370
        mov edx, 1184274
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp draw_text
_Z17DrawWindowContentv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, 700
        mov ecx, 445
        mov r8d, 15790320
        call _ZL7DrawBariiiij
        cmp byte[panel_type], 0
        je cmm_LBB20_1
        call _Z14draw_dock_pagev
        jmp cmm_LBB20_3
cmm_LBB20_1:
        call _Z11DrawTaskbarv
cmm_LBB20_3:
        lea r8, [cmm_L_str_41]
        push 104
        pop rdx
        mov ebx, 14348026
        mov edi, 269
        mov esi, 370
        mov ecx, 14348026
        mov r9d, 253
        call _Z6buttonjjjjPKcj
        cmp byte[panel_type], 0
        mov r15d, 14869736
        mov ecx, 14869736
        cmove ecx, ebx
        lea r8, [cmm_L_str_42]
        push 109
        pop r14
        mov edi, 400
        mov esi, 370
        mov edx, r14d
        mov r9d, 254
        call _Z6buttonjjjjPKcj
        cmp byte[panel_type], 0
        cmove ebx, r15d
        lea r8, [cmm_L_str_29]
        mov edi, 525
        mov esi, 370
        mov edx, r14d
        mov ecx, ebx
        mov r9d, 255
        call _Z6buttonjjjjPKcj
        mov eax, dword[status]
        cmp eax, -2
        je cmm_LBB20_10
        cmp eax, 2
        je cmm_LBB20_11
        cmp eax, 4
        je cmm_LBB20_6
        mov cl, byte[panel_type]
        cmp eax, 3
        jne cmm_LBB20_9
        test cl, cl
        lea rdx, [cmm_L_str_46]
        lea rcx, [cmm_L_str_47]
        cmove rcx, rdx
        jmp cmm_LBB20_12
cmm_LBB20_11:
        lea rcx, [cmm_L_str_49]
        jmp cmm_LBB20_12
cmm_LBB20_6:
        lea rcx, [cmm_L_str_45]
        jmp cmm_LBB20_12
cmm_LBB20_10:
        lea rcx, [cmm_L_str_48]
        jmp cmm_LBB20_12
cmm_LBB20_9:
        test cl, cl
        lea rcx, [cmm_L_str_43]
        lea rdx, [cmm_L_str_44]
        cmove rdx, rcx
        test eax, eax
        lea rsi, [cmm_L_str_51]
        cmove rsi, rdx
        lea rcx, [cmm_L_str_50]
        cmovns rcx, rsi
cmm_LBB20_12:
        test eax, eax
        mov eax, 1184274
        mov esi, 3303044
        cmove esi, eax
        mov edx, 11942471
        cmovns edx, esi
        push 17
        pop rdi
        mov esi, 408
        call draw_text
        mov edi, 700
        mov esi, 445
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp present
_Z10select_pinj:
        push rbp
        mov rbp, rsp
        cmp edi, dword[dock_config+12]
        jae cmm_LBB21_5
        mov dword[selected], edi
        mov eax, dword[list_top]
        cmp edi, eax
        jb cmm_LBB21_4
        add eax, 11
        cmp edi, eax
        jb cmm_LBB21_5
        add edi, -10
cmm_LBB21_4:
        mov dword[list_top], edi
cmm_LBB21_5:
        pop rbp
        ret
_Z6browsev:
        cmp qword[dialog_pid], 0
        je cmm_LBB22_1
cmm_LBB22_3:
        ret
cmm_LBB22_1:
        push rbp
        mov rbp, rsp
        mov eax, dword[selected]
        mov dword[browse_pin], eax
        call open_file_dialog
        test rax, rax
        pop rbp
        jns cmm_LBB22_3
        or dword[status], -1
        ret
_Z7add_pinv:
        mov edx, dword[dock_config+12]
        cmp rdx, 16
        je cmm_LBB23_2
        push rbp
        mov rbp, rsp
        sub rsp, 32
        and dword[rbp - 8], 0
        and qword[rbp - 16], 0
        lea eax, [rdx + 1]
        and qword[rbp - 24], 0
        mov dword[dock_config+12], eax
        lea rax, [dock_config]
        mov qword[rbp - 32], 1953850228
        imul rcx, rdx, 8232
        lea rdi, [rcx + rax]
        add rdi, 56
        mov dword[rdi - 40], 6
        mov rax, 8245924148430241792
        mov qword[rdi - 36], rax
        mov rax, qword[rbp - 32]
        mov rcx, qword[rbp - 24]
        mov qword[rdi - 28], rax
        mov qword[rdi - 20], rcx
        mov rax, qword[rbp - 16]
        mov qword[rdi - 12], rax
        mov eax, dword[rbp - 8]
        mov dword[rdi - 4], eax
        mov ecx, 2048
        xor eax, eax
        rep stosd
        mov edi, edx
        call _Z10select_pinj
        mov dword[edit_field], 2
        add rsp, 32
        pop rbp
cmm_LBB23_2:
        ret
_Z10remove_pinv:
        mov eax, dword[dock_config+12]
        cmp eax, 2
        jb cmm_LBB24_5
        cmp qword[dialog_pid], 0
        jne cmm_LBB24_5
        push rbp
        mov rbp, rsp
        lea r8d, [rax - 1]
        mov dword[dock_config+12], r8d
        lea rcx, [dock_config]
        mov r9d, dword[selected]
        imul rdx, r9, 8232
        add rdx, rcx
        add rdx, 8248
        mov r10, r9
cmm_LBB24_3:
        cmp r10, r8
        jae cmm_LBB24_6
        inc r10
        lea rdi, [rdx - 8232]
        mov ecx, 8232
        mov rsi, rdx
        rep movsb
        add rdx, 8232
        jmp cmm_LBB24_3
cmm_LBB24_5:
        ret
cmm_LBB24_6:
        add eax, -2
        cmp r9d, r8d
        cmovb eax, r9d
        mov edi, eax
        pop rbp
        jmp _Z10select_pinj
_Z25EventTaskbarProcessButtonj:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call _Z8disabledj
        test al, al
        jne cmm_LBB25_33
        cmp ebx, 260
        je cmm_LBB25_5
        cmp ebx, 256
        je cmm_LBB25_7
        cmp ebx, 257
        je cmm_LBB25_6
        cmp ebx, 100
        jne cmm_LBB25_8
cmm_LBB25_5:
        xor byte[tbAttach+12], 1
        jmp cmm_LBB25_29
cmm_LBB25_7:
        mov eax, dword[taskbar_config+20]
        inc eax
        push 9
        pop rcx
        xor edx, edx
        div ecx
        mov dword[taskbar_config+20], edx
        jmp cmm_LBB25_29
cmm_LBB25_6:
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z14reload_taskbarv
cmm_LBB25_8:
        cmp ebx, dword[tbSoftenUp+8]
        jne cmm_LBB25_10
        xor byte[tbSoftenUp+12], 1
        jmp cmm_LBB25_29
cmm_LBB25_10:
        cmp ebx, dword[tbSoftenDown+8]
        jne cmm_LBB25_12
        xor byte[tbSoftenDown+12], 1
        jmp cmm_LBB25_29
cmm_LBB25_12:
        cmp ebx, dword[tbMinLeftButton+8]
        jne cmm_LBB25_14
        xor byte[tbMinLeftButton+12], 1
        jmp cmm_LBB25_29
cmm_LBB25_14:
        cmp ebx, dword[tbMinRightButton+8]
        jne cmm_LBB25_16
        xor byte[tbMinRightButton+12], 1
        jmp cmm_LBB25_29
cmm_LBB25_16:
        cmp ebx, dword[taskbar_on+8]
        jne cmm_LBB25_18
        xor byte[taskbar_on+12], 1
        jmp cmm_LBB25_29
cmm_LBB25_18:
        cmp ebx, dword[tbClock+8]
        jne cmm_LBB25_20
        xor byte[tbClock+12], 1
        jmp cmm_LBB25_29
cmm_LBB25_20:
        cmp ebx, dword[tbCpuUsage+8]
        jne cmm_LBB25_22
        xor byte[tbCpuUsage+12], 1
        jmp cmm_LBB25_29
cmm_LBB25_22:
        cmp ebx, dword[tbChangeLang+8]
        jne cmm_LBB25_24
        xor byte[tbChangeLang+12], 1
        jmp cmm_LBB25_29
cmm_LBB25_24:
        cmp ebx, dword[tbMenuButton+8]
        jne cmm_LBB25_26
        xor byte[tbMenuButton+12], 1
        jmp cmm_LBB25_29
cmm_LBB25_26:
        lea rdi, [tbPanelHeight]
        mov esi, ebx
        call _ZN13more_less_box5clickEj
        test al, al
        jne cmm_LBB25_29
        lea rdi, [tbSoftenHeight]
        mov esi, ebx
        call _ZN13more_less_box5clickEj
        test al, al
        jne cmm_LBB25_29
        lea rdi, [tbButtonOffset]
        mov esi, ebx
        call _ZN13more_less_box5clickEj
        test al, al
        je cmm_LBB25_33
cmm_LBB25_29:
        xor edi, edi
        call _Z29SaveSettingsAndRestartProcessh
        cmp dword[status], 0
        js cmm_LBB25_30
        mov dword[status], 4
        jmp cmm_LBB25_33
cmm_LBB25_30:
        lea rcx, [taskbar_config]
        push 13
        pop rdi
        push 96
        pop rsi
        xor edx, edx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB25_31
cmm_LBB25_33:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB25_31:
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z11LoadTaskbarv
_Z23EventDockyProcessButtonj:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call _Z8disabledj
        test al, al
        je cmm_LBB26_1
cmm_LBB26_20:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB26_1:
        cmp ebx, 259
        je cmm_LBB26_4
        cmp ebx, 200
        jne cmm_LBB26_8
        mov edi, dword[dock_config+4]
        and edi, 3
        inc edi
        jmp cmm_LBB26_6
cmm_LBB26_4:
        xor edi, edi
        cmp dword[dock_config+4], 0
        jne cmm_LBB26_6
        mov edi, dword[preferred_edge]
        jmp cmm_LBB26_6
cmm_LBB26_8:
        mov eax, dword[dkFsize+8]
        cmp ebx, eax
        sete dl
        mov ecx, dword[dkAshow+8]
        cmp ebx, ecx
        sete sil
        or sil, dl
        cmp sil, 1
        jne cmm_LBB26_10
        xor edx, edx
        cmp ebx, ecx
        sete dl
        xor esi, esi
        cmp ebx, eax
        sete sil
        xor esi, dword[dkFsize+12]
        xor edx, dword[dkAshow+12]
        mov edi, dword[dock_config+4]
        jmp cmm_LBB26_7
cmm_LBB26_10:
        lea edi, [rbx - 210]
        cmp edi, 4
        ja cmm_LBB26_11
cmm_LBB26_6:
        mov esi, dword[dkFsize+12]
        mov edx, dword[dkAshow+12]
cmm_LBB26_7:
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z17ApplyDockPositionjjj
cmm_LBB26_11:
        lea edi, [rbx - 220]
        cmp edi, 15
        ja cmm_LBB26_13
        call _Z10select_pinj
        and dword[edit_field], 0
        jmp cmm_LBB26_20
cmm_LBB26_13:
        lea eax, [rbx - 241]
        cmp eax, 3
        ja cmm_LBB26_15
        add ebx, -240
        mov dword[edit_field], ebx
        jmp cmm_LBB26_20
cmm_LBB26_15:
        cmp ebx, 250
        je cmm_LBB26_21
        cmp ebx, 251
        je cmm_LBB26_22
        cmp ebx, 252
        je cmm_LBB26_23
        cmp ebx, 258
        jne cmm_LBB26_20
        mov eax, dword[selected]
        imul rax, rax, 8232
        lea rcx, [dock_config]
        xor edx, edx
        cmp dword[rax + rcx + 20], 1
        setne dl
        mov dword[rax + rcx + 20], edx
        jmp cmm_LBB26_20
cmm_LBB26_22:
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z7add_pinv
cmm_LBB26_23:
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z10remove_pinv
cmm_LBB26_21:
        add rsp, 8
        pop rbx
        pop rbp
        jmp _Z6browsev
_Z11EventButtonj:
        push rbp
        mov rbp, rsp
        movzx esi, di
        cmp esi, 700
        setae al
        cmp edi, 29163520
        setae cl
        or cl, al
        je cmm_LBB27_1
cmm_LBB27_26:
        pop rbp
        ret
cmm_LBB27_1:
        mov eax, edi
        and dword[status], 0
        shr eax, 16
        mov ecx, dword[_ZL9cmm_count]
        imul rcx, rcx, 20
        lea rdx, [_ZL11cmm_buttons]
cmm_LBB27_2:
        test rcx, rcx
        je cmm_LBB27_3
        mov r8d, dword[rcx + rdx - 20]
        cmp esi, r8d
        jl cmm_LBB27_12
        add r8d, dword[rcx + rdx - 12]
        cmp esi, r8d
        jge cmm_LBB27_12
        mov r8d, dword[rcx + rdx - 16]
        cmp eax, r8d
        jl cmm_LBB27_12
        add r8d, dword[rcx + rdx - 8]
        cmp eax, r8d
        jl cmm_LBB27_13
cmm_LBB27_12:
        add rcx, -20
        jmp cmm_LBB27_2
cmm_LBB27_3:
        xor ecx, ecx
cmm_LBB27_4:
        cmp ecx, dword[dkFsize+8]
        je cmm_LBB27_24
        cmp ecx, dword[dkAshow+8]
        je cmm_LBB27_24
        cmp byte[panel_type], 0
        je cmm_LBB27_7
        lea eax, [rdi - 917504]
        cmp eax, 1441792
        setb dl
        lea eax, [rsi - 151]
        cmp eax, 518
        setb r8b
        and r8b, dl
        cmp r8b, 1
        jne cmm_LBB27_22
        mov cx, 105
        xor edx, edx
        div cx
        add eax, 210
        movzx ecx, ax
cmm_LBB27_22:
        add esi, -17
        cmp esi, 225
        setae al
        add edi, -7471104
        cmp edi, 15859712
        setae dl
        or dl, al
        jne cmm_LBB27_24
        and dword[edit_field], 0
cmm_LBB27_24:
        mov edi, ecx
        pop rbp
        jmp _Z23EventDockyProcessButtonj
cmm_LBB27_7:
        mov edi, ecx
        pop rbp
        jmp _Z25EventTaskbarProcessButtonj
cmm_LBB27_13:
        mov eax, dword[rcx + rdx - 4]
        movzx ecx, ax
        cmp cx, 200
        je cmm_LBB27_24
        cmp ecx, 253
        je cmm_LBB27_19
        cmp ecx, 259
        je cmm_LBB27_24
        cmp ecx, 255
        je cmm_LBB27_25
        cmp ecx, 254
        jne cmm_LBB27_4
        mov byte[panel_type], 0
        jmp cmm_LBB27_26
cmm_LBB27_19:
        movzx edi, byte[panel_type]
        pop rbp
        jmp _Z29SaveSettingsAndRestartProcessh
cmm_LBB27_25:
        mov byte[panel_type], 1
        jmp cmm_LBB27_26
_Z8EventKeyj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, edi
        mov bl, 1
        test r14w, r14w
        js cmm_LBB28_9
        mov r12d, r14d
        shr r12d, 8
        and dword[status], 0
        cmp r12d, 1
        je cmm_LBB28_6
        cmp r12d, 59
        je cmm_LBB28_5
        cmp r12d, 64
        jne cmm_LBB28_7
        xor byte[panel_type], 1
        jmp cmm_LBB28_9
cmm_LBB28_5:
        cmp dword[dock_config+4], 0
        mov eax, 259
        mov edi, 200
        cmove edi, eax
cmm_LBB28_35:
        call _Z23EventDockyProcessButtonj
        jmp cmm_LBB28_9
cmm_LBB28_6:
        xor ebx, ebx
        jmp cmm_LBB28_9
cmm_LBB28_7:
        mov ecx, r14d
        and ecx, -41216
        mov al, byte[panel_type]
        cmp ecx, 7168
        jne cmm_LBB28_10
        movzx edi, al
        call _Z29SaveSettingsAndRestartProcessh
cmm_LBB28_9:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB28_10:
        test al, al
        je cmm_LBB28_19
        cmp r12d, 336
        je cmm_LBB28_26
        cmp r12d, 61
        je cmm_LBB28_34
        cmp r12d, 62
        je cmm_LBB28_33
        cmp r12d, 63
        je cmm_LBB28_21
        cmp r12d, 66
        je cmm_LBB28_25
        cmp r12d, 328
        je cmm_LBB28_22
        cmp r12d, 15
        jne cmm_LBB28_27
        mov eax, dword[edit_field]
        inc eax
        push 5
        pop rcx
        xor edx, edx
        div ecx
        mov dword[edit_field], edx
        jmp cmm_LBB28_9
cmm_LBB28_19:
        cmp r12d, 63
        jne cmm_LBB28_9
        mov edi, 257
        call _Z25EventTaskbarProcessButtonj
        jmp cmm_LBB28_9
cmm_LBB28_21:
        mov edi, 251
        jmp cmm_LBB28_35
cmm_LBB28_22:
        mov edi, dword[selected]
        test edi, edi
        je cmm_LBB28_9
        dec edi
        jmp cmm_LBB28_24
cmm_LBB28_25:
        mov edi, 252
        jmp cmm_LBB28_35
cmm_LBB28_26:
        mov edi, dword[selected]
        inc edi
cmm_LBB28_24:
        call _Z10select_pinj
        jmp cmm_LBB28_9
cmm_LBB28_27:
        mov r13d, dword[edit_field]
        test r13d, r13d
        je cmm_LBB28_9
        movzx edx, r14b
        mov eax, dword[selected]
        imul rax, rax, 8232
        lea rcx, [dock_config]
        lea r15, [rax + rcx]
        add r15, 16
        cmp r13d, 1
        je cmm_LBB28_36
        cmp r13d, 4
        jne cmm_LBB28_37
        cmp r12d, 14
        je cmm_LBB28_46
        cmp r12d, 65
        jne cmm_LBB28_47
        and dword[r15], 0
        jmp cmm_LBB28_9
cmm_LBB28_33:
        mov edi, 258
        jmp cmm_LBB28_35
cmm_LBB28_34:
        mov edi, 250
        jmp cmm_LBB28_35
cmm_LBB28_36:
        mov dword[rbp - 44], edx
        push 8
        pop rax
        jmp cmm_LBB28_38
cmm_LBB28_37:
        mov dword[rbp - 44], edx
        xor eax, eax
        cmp r13d, 2
        setne al
        shl eax, 12
        or rax, 40
cmm_LBB28_38:
        add r15, rax
        mov rdi, r15
        call _Z6lengthPKc
        cmp r12d, 65
        jne cmm_LBB28_40
        mov byte[r15], 0
        jmp cmm_LBB28_9
cmm_LBB28_40:
        cmp r12d, 14
        jne cmm_LBB28_43
        test eax, eax
        je cmm_LBB28_43
        dec eax
        mov byte[r15 + rax], 0
        jmp cmm_LBB28_9
cmm_LBB28_43:
        mov esi, dword[rbp - 44]
        add esi, -32
        cmp r13d, 1
        push 31
        pop rdx
        mov ecx, 4095
        cmove ecx, edx
        cmp esi, 94
        ja cmm_LBB28_9
        cmp eax, ecx
        jae cmm_LBB28_9
        mov eax, eax
        mov byte[r15 + rax], r14b
        mov byte[r15 + rax + 1], 0
        jmp cmm_LBB28_9
cmm_LBB28_46:
        mov eax, dword[r15]
        push 10
        pop rcx
        xor edx, edx
        div ecx
        mov dword[r15], eax
        jmp cmm_LBB28_9
cmm_LBB28_47:
        add edx, -48
        cmp edx, 9
        ja cmm_LBB28_9
        imul eax, dword[r15], 10
        add edx, eax
        cmp edx, 130
        ja cmm_LBB28_9
        mov dword[r15], edx
        jmp cmm_LBB28_9
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        call _Z7LoadCfgv
        test al, al
        je cmm_LBB29_14
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 29164220
        mov ecx, 7274646
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB29_14
        lea rdx, [cmm_L_str_42]
        push 13
        pop rbx
        push 35
        pop rsi
        push 6
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        push -1
        pop r14
        mov r12, -9223372036854775792
        lea r13, [dock_config]
        lea rbx, [dialog_path]
cmm_LBB29_3:
        call poll_file_dialog
        test eax, eax
        je cmm_LBB29_9
        mov edi, dword[browse_pin]
        imul rax, rdi, 8232
        lea rdx, [rax + r13]
        add rdx, 56
        xor ecx, ecx
cmm_LBB29_5:
        cmp rcx, 4095
        je cmm_LBB29_8
        mov sil, byte[rcx + rbx]
        test sil, sil
        je cmm_LBB29_8
        mov byte[rdx + rcx], sil
        inc rcx
        jmp cmm_LBB29_5
cmm_LBB29_8:
        add rax, r13
        mov byte[rcx + rax + 56], 0
        call _Z10select_pinj
        mov dword[edit_field], 2
cmm_LBB29_9:
        call _Z17DrawWindowContentv
        mov r8, qword[dialog_pid]
        xor esi, esi
        test r8, r8
        setne sil
        shl esi, 8
        or rsi, 19
        push 15
        pop rdi
        mov rdx, r14
        xor ecx, ecx
        call cmm_call
        test rax, r12
        jne cmm_LBB29_15
        mov r15, rax
        test r15b, 1
        je cmm_LBB29_12
        call key_event
        mov edi, eax
        call _Z8EventKeyj
        test al, al
        je cmm_LBB29_15
cmm_LBB29_12:
        test r15b, 2
        je cmm_LBB29_3
        call click_event
        mov edi, eax
        call _Z11EventButtonj
        jmp cmm_LBB29_3
cmm_LBB29_14:
        push 1
        pop rsi
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp cmm_call
cmm_LBB29_15:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_L_str:
        db 83,104,111,119,32,116,97,115,107,98,97,114,0
cmm_L_str_1:
        db 65,116,116,97,99,104,32,97,116,32,116,111,112,0
cmm_L_str_2:
        db 77,101,110,117,32,98,117,116,116,111,110,0
cmm_L_str_3:
        db 67,108,111,99,107,0
cmm_L_str_4:
        db 77,105,110,105,109,105,122,101,32,97,108,108,32,111,110,32,108,101,102,116,0
cmm_L_str_5:
        db 77,105,110,105,109,105,122,101,32,97,108,108,32,111,110,32,114,105,103,104,116,0
cmm_L_str_6:
        db 83,111,102,116,101,110,32,116,111,112,32,101,100,103,101,0
cmm_L_str_7:
        db 83,111,102,116,101,110,32,98,111,116,116,111,109,32,101,100,103,101,0
cmm_L_str_8:
        db 76,97,110,103,117,97,103,101,32,115,119,105,116,99,104,101,114,0
cmm_L_str_9:
        db 67,80,85,32,117,115,97,103,101,0
cmm_L_str_10:
        db 70,117,108,108,32,115,105,122,101,0
cmm_L_str_11:
        db 65,108,119,97,121,115,32,115,104,111,119,0
cmm_L_str_12:
        db 91,120,93,0
cmm_L_str_13:
        db 91,32,93,0
cmm_L_str_14:
        db 80,97,110,101,108,32,104,101,105,103,104,116,0
cmm_L_str_15:
        db 83,111,102,116,101,110,32,104,101,105,103,104,116,0
cmm_L_str_16:
        db 66,117,116,116,111,110,32,111,102,102,115,101,116,0
cmm_L_str_17:
        db 45,0
cmm_L_str_18:
        db 43,0
cmm_L_str_19:
        db 91,120,93,32,68,111,99,107,121,0
cmm_L_str_20:
        db 91,32,93,32,68,111,99,107,121,0
cmm_L_str_21:
        db 91,120,93,32,70,117,108,108,32,115,105,122,101,0
cmm_L_str_22:
        db 91,32,93,32,70,117,108,108,32,115,105,122,101,0
cmm_L_str_23:
        db 91,120,93,32,65,108,119,97,121,115,32,115,104,111,119,0
cmm_L_str_24:
        db 91,32,93,32,65,108,119,97,121,115,32,115,104,111,119,0
        align 16
_ZL5edges:
        dq cmm_L_str_54
        dq cmm_L_str_55
        dq cmm_L_str_56
        dq cmm_L_str_57
        dq cmm_L_str_58
cmm_L_str_25:
        db 67,108,105,99,107,32,111,110,32,105,109,97,103,101,32,116,111,32,99,104,97,110,103,101,32,112,111,115,105,116,105,111,110,0
cmm_L_str_26:
        db 68,111,99,107,32,112,111,115,105,116,105,111,110,0
cmm_L_str_27:
        db 91,120,93,32,83,101,112,97,114,97,116,111,114,32,97,102,116,101,114,32,40,70,52,41,0
cmm_L_str_28:
        db 91,32,93,32,83,101,112,97,114,97,116,111,114,32,97,102,116,101,114,32,40,70,52,41,0
cmm_L_str_29:
        db 83,104,111,114,116,99,117,116,115,0
cmm_L_str_30:
        db 40,117,110,110,97,109,101,100,41,0
cmm_L_str_31:
        db 78,97,109,101,0
cmm_L_str_32:
        db 80,114,111,103,114,97,109,32,112,97,116,104,0
cmm_L_str_33:
        db 66,114,111,119,115,101,0
cmm_L_str_34:
        db 65,114,103,117,109,101,110,116,115,0
cmm_L_str_35:
        db 73,99,111,110,32,105,110,100,101,120,32,40,48,45,49,51,48,41,0
cmm_L_str_36:
        db 65,100,100,0
cmm_L_str_37:
        db 82,101,109,111,118,101,0
cmm_L_str_38:
        db 83,116,97,114,116,117,112,32,107,101,121,98,111,97,114,100,32,108,97,121,111,117,116,0
        align 4
_ZL16keyboard_layouts.rel:
        dd cmm_L_str_59-_ZL16keyboard_layouts.rel
        dd cmm_L_str_60-_ZL16keyboard_layouts.rel
        dd cmm_L_str_61-_ZL16keyboard_layouts.rel
        dd cmm_L_str_62-_ZL16keyboard_layouts.rel
        dd cmm_L_str_63-_ZL16keyboard_layouts.rel
        dd cmm_L_str_64-_ZL16keyboard_layouts.rel
        dd cmm_L_str_65-_ZL16keyboard_layouts.rel
        dd cmm_L_str_66-_ZL16keyboard_layouts.rel
        dd cmm_L_str_67-_ZL16keyboard_layouts.rel
cmm_L_str_39:
        db 82,101,108,111,97,100,32,73,78,73,32,40,70,53,41,0
cmm_L_str_40:
        db 67,116,114,108,43,69,115,99,32,111,112,101,110,115,32,116,104,101,32,109,101,110,117,46,0
cmm_L_str_41:
        db 65,112,112,108,121,0
cmm_L_str_42:
        db 80,97,110,101,108,115,0
cmm_L_str_43:
        db 70,49,32,68,111,99,107,32,112,111,115,105,116,105,111,110,32,32,32,70,50,32,83,97,118,101,32,116,97,115,107,98,97,114,32,32,32,70,53,32,82,101,108,111,97,100,32,84,65,83,75,66,65,82,46,73,78,73,32,32,32,70,54,32,83,104,111,114,116,99,117,116,115,0
cmm_L_str_44:
        db 70,49,32,68,111,99,107,32,112,111,115,105,116,105,111,110,32,32,32,70,50,32,65,112,112,108,121,32,32,32,70,51,32,66,114,111,119,115,101,32,32,32,70,53,32,65,100,100,32,32,32,70,54,32,80,97,110,101,108,115,32,32,32,70,56,32,82,101,109,111,118,101,0
cmm_L_str_45:
        db 84,97,115,107,98,97,114,32,117,112,100,97,116,101,100,46,0
cmm_L_str_46:
        db 68,111,99,107,121,32,117,112,100,97,116,101,100,46,0
cmm_L_str_47:
        db 68,111,99,107,121,32,117,112,100,97,116,101,100,46,32,70,50,32,115,97,118,101,115,32,115,104,111,114,116,99,117,116,32,101,100,105,116,115,46,0
cmm_L_str_48:
        db 67,111,117,108,100,32,110,111,116,32,114,101,108,111,97,100,32,84,65,83,75,66,65,82,46,73,78,73,46,0
cmm_L_str_49:
        db 73,78,73,32,114,101,108,111,97,100,101,100,46,32,70,50,32,115,97,118,101,115,32,116,104,101,32,112,97,110,101,108,32,115,101,116,116,105,110,103,115,46,0
cmm_L_str_50:
        db 67,111,117,108,100,32,110,111,116,32,115,97,118,101,32,112,97,110,101,108,32,115,101,116,116,105,110,103,115,46,0
cmm_L_str_51:
        db 83,101,116,116,105,110,103,115,32,97,112,112,108,105,101,100,46,0
        align 4
cmm_L_str_52:
        db 83,104,111,114,116,99,117,116,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        align 16
_ZL15panels_img_data:
        db 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,1,3,3,3,3,1,4,5,5,5,5,4,5,5,5,5,4,5,5,5,5,4,4,4,4,4,4,4,3,3,4,6,6,6,7,0,0,1,3,3,3,3,1,4,5,5,5,5,4,5,5,5,5,4,5,5,5,5,4,4,4,4,4,4,4,8,8,4,6,6,6,7,0,0,1,1,1,1,1,1,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,2,2,2,2,2,2,2,2,2,0,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,10,0,0,2,2,2,2,2,2,2,2,2,7,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,2,2,2,2,2,2,2,2,2,7,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,2,7,7,7,7,7,7,7,5,5,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,2,2,2,2,2,2,2,2,2,7,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,2,2,2,2,2,2,2,2,2,7,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,2,7,7,7,7,7,7,7,5,5,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,2,2,2,2,2,2,2,2,2,7,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,2,2,2,2,2,2,2,2,2,7,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,7,7,7,7,7,7,7,7,7,7,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,0,0,0,0,0,0,0,0,0,0,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,9,9,9,9,9,9,9,9,9,9,9,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,9,9,9,9,9,9,9,9,9,9,9,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,0,0,0,0,0,0,0,0,0,0,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,2,2,2,2,2,2,2,2,2,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,2,2,2,2,2,2,2,2,2,7,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,2,2,2,2,2,2,2,2,2,7,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,2,7,7,7,7,7,7,7,5,5,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,2,2,2,2,2,2,2,2,2,7,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,2,2,2,2,2,2,2,2,2,7,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,2,7,7,7,7,7,7,7,5,5,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,2,2,2,2,2,2,2,2,2,7,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,2,2,2,2,2,2,2,2,2,7,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,7,7,7,7,7,7,7,7,7,7,0,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,0,1,3,3,3,3,1,4,5,5,5,5,4,5,5,5,5,4,5,5,5,5,4,4,4,4,4,4,4,3,3,4,6,6,6,7,0,0,1,3,3,3,3,1,4,5,5,5,5,4,5,5,5,5,4,5,5,5,5,4,4,4,4,4,4,4,8,8,4,6,6,6,7,0,0,1,1,1,1,1,1,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11,11,11,11,11,9,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,9,11,11,11,11,10,0,0,11,11,11,11,11,9,0,2,6,6,6,2,12,12,12,2,13,13,13,2,8,8,8,2,14,14,14,2,0,9,11,11,11,11,10,0,0,11,11,11,11,11,9,0,2,6,6,6,2,12,12,12,2,13,13,13,2,8,8,8,2,14,14,14,2,0,9,11,11,11,11,10,0,0,11,11,11,11,11,9,0,2,6,6,6,2,12,12,12,2,13,13,13,2,8,8,8,2,14,14,14,2,0,9,11,11,11,11,10,0,0,11,11,11,11,11,9,0,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,0,9,11,11,11,11,10,0,0,11,11,11,11,11,9,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,9,11,11,11,11,10,0,0,11,11,11,11,11,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,15,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,15,0,0,0,0,0,0,15,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,15,15,7,2,2,2,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,15,15,7,6,6,6,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,15,15,7,6,6,6,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,15,15,7,6,6,6,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,15,7,2,2,2,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,15,7,12,12,12,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,15,7,12,12,12,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,15,7,12,12,12,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,15,7,2,2,2,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,15,7,13,13,13,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,15,7,13,13,13,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,15,7,13,13,13,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,15,7,2,2,2,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,15,7,8,8,8,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,15,7,8,8,8,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,15,7,8,8,8,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,15,7,2,2,2,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,15,7,14,14,14,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,15,7,14,14,14,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,15,7,14,14,14,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,15,7,2,2,2,2,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,0,0,0,0,0,0,9,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,10,11,11,11,11,11,11,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,10,0,0,11,11,11,11,11,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,11,11,11,11,10,0,0,11,11,11,11,11,9,15,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,9,11,11,11,11,10,0,0,11,11,11,11,11,9,0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0,9,11,11,11,11,10,0,0,11,11,11,11,11,11,0,2,6,6,6,2,12,12,12,2,13,13,13,2,8,8,8,2,14,14,14,2,0,9,11,11,11,11,10,0,0,11,11,11,11,11,11,0,2,6,6,6,2,12,12,12,2,13,13,13,2,8,8,8,2,14,14,14,2,0,9,11,11,11,11,10,0,0,11,11,11,11,11,11,0,2,6,6,6,2,12,12,12,2,13,13,13,2,8,8,8,2,14,14,14,2,0,9,11,11,11,11,10,0,0,10,10,10,10,10,11,0,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,0,9,10,10,10,10,10,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,0,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,15,0,0,0,0,0,0,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,2,2,2,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,6,6,6,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,6,6,6,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,6,6,6,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,2,2,2,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,12,12,12,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,12,12,12,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,12,12,12,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,2,2,2,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,13,13,13,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,13,13,13,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,13,13,13,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,2,2,2,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,8,8,8,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,8,8,8,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,8,8,8,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,2,2,2,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,14,14,14,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,14,14,14,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,14,14,14,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,2,2,2,2,7,15,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,9,0,0,0,0,0,0,0,0,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,11,11,11,11,11,11,10
        db 38 dup 0
cmm_L_str_54:
        db 68,105,115,97,98,108,101,100,0
cmm_L_str_55:
        db 84,111,112,0
cmm_L_str_56:
        db 76,101,102,116,0
cmm_L_str_57:
        db 66,111,116,116,111,109,0
cmm_L_str_58:
        db 82,105,103,104,116,0
cmm_L_str_59:
        db 69,110,103,108,105,115,104,0
cmm_L_str_60:
        db 70,105,110,110,105,115,104,0
cmm_L_str_61:
        db 71,101,114,109,97,110,0
cmm_L_str_62:
        db 82,117,115,115,105,97,110,0
cmm_L_str_63:
        db 70,114,101,110,99,104,0
cmm_L_str_64:
        db 69,115,116,111,110,105,97,110,0
cmm_L_str_65:
        db 85,107,114,97,105,110,105,97,110,0
cmm_L_str_66:
        db 73,116,97,108,105,97,110,0
cmm_L_str_67:
        db 66,101,108,103,105,97,110,0
align 16
cmm_initial:
        panel_type = cmm_rw + ($ - cmm_initial)
        db 1
        align 16
        panels_img_pal = cmm_rw + ($ - cmm_initial)
        dd 4218228
        dd 8715396
        dd 16448250
        dd 46080
        dd 15000804
        dd 9214876
        dd 135933
        dd 14212831
        dd 5790813
        dd 8763360
        dd 10405607
        dd 9748709
        dd 13338624
        dd 13516190
        dd 13763588
        dd 4741478
        align 8
        taskbar_on = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str
        dd 101
        dd 0
        align 8
        tbAttach = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str_1
        dd 100
        dd 0
        align 8
        tbMenuButton = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str_2
        dd 102
        dd 0
        align 8
        tbClock = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str_3
        dd 103
        dd 0
        align 8
        tbMinLeftButton = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str_4
        dd 104
        dd 0
        align 8
        tbMinRightButton = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str_5
        dd 105
        dd 0
        align 8
        tbSoftenUp = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str_6
        dd 106
        dd 0
        align 8
        tbSoftenDown = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str_7
        dd 107
        dd 0
        align 8
        tbChangeLang = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str_8
        dd 108
        dd 0
        align 8
        tbCpuUsage = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str_9
        dd 109
        dd 0
        align 8
        dkFsize = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str_10
        dd 201
        dd 0
        align 8
        dkAshow = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str_11
        dd 202
        dd 0
        align 8
        tbPanelHeight = cmm_rw + ($ - cmm_initial)
        dd 0
        dd 20
        dd 99
        db 4 dup 0
        dq cmm_L_str_14
        dd 110
        db 4 dup 0
        align 8
        tbSoftenHeight = cmm_rw + ($ - cmm_initial)
        dd 0
        dd 0
        dd 16
        db 4 dup 0
        dq cmm_L_str_15
        dd 112
        db 4 dup 0
        align 8
        tbButtonOffset = cmm_rw + ($ - cmm_initial)
        dd 0
        dd 0
        dd 98
        db 4 dup 0
        dq cmm_L_str_16
        dd 114
        db 4 dup 0
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
dock_config:
        rb 131728
        align 4
live_dock:
        rb 131728
        align 4
preferred_edge:
        dd 0
        align 4
taskbar_config:
        rb 24
        align 4
selected:
        dd 0
        align 4
list_top:
        dd 0
        align 4
edit_field:
        dd 0
        align 4
browse_pin:
        dd 0
        align 4
status:
        dd 0
        align 4
_ZL9cmm_count:
        rb 4
        align 16
_ZL11cmm_buttons:
        rb 10240
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
