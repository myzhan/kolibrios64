; Generated native x86-64 assembly.
vmode_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 22413882
        mov ecx, 7078068
        xor r8d, r8d
        call native_call
        test rax, rax
        js vmode_LBB0_85
        lea rdx, [vmode_L_str]
        push 13
        pop r15
        push 35
        pop rsi
        push 10
        pop rcx
        mov rdi, r15
        xor r8d, r8d
        call native_call
        push 72
        pop rsi
        push 1
        pop rdx
        mov rdi, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea r12, [display_info]
        mov rdi, r12
        call query_display
        mov r14, rax
        mov qword[scanout], rax
        shr eax, 16
        test r14, r14
        movzx ecx, r14w
        mov edx, 1024
        cmovg edx, ecx
        mov dword[dimensions], edx
        mov ecx, 768
        cmovg ecx, eax
        mov dword[dimensions+4], ecx
        mov byte[replace_field], 1
        push 16
        pop r13
vmode_LBB0_2:
        xor edi, edi
        xor esi, esi
        mov edx, 570
        mov ecx, 342
        mov r8d, 15790320
        call box
        movzx ebx, byte[display_info]
        test r14, r14
        jle vmode_LBB0_4
        cmp ebx, 1
        lea rcx, [vmode_L_str_3]
        lea rax, [vmode_L_str_2]
        cmove rcx, rax
        mov edi, r13d
        mov esi, r13d
        mov edx, 1184274
        call draw_text
        lea r14, [rbp - 96]
        mov rdi, r14
        lea rsi, [vmode_L_str_4]
        call append
        mov edx, dword[scanout]
        movzx esi, dx
        shr edx, 16
        mov rdi, rax
        call size_text
        mov edi, r13d
        push 44
        pop rsi
        mov edx, 1184274
        mov rcx, r14
        call draw_text
        jmp vmode_LBB0_5
vmode_LBB0_4:
        mov edi, r13d
        mov esi, r13d
        mov edx, 11942471
        lea rcx, [vmode_L_str_1]
        call draw_text
        lea r14, [rbp - 96]
vmode_LBB0_5:
        cmp ebx, 2
        sete cl
        mov rax, qword[scanout]
        test rax, rax
        setg dl
        and dl, cl
        cmp dl, 1
        jne vmode_LBB0_8
        mov edi, r13d
        push 78
        pop rsi
        mov edx, 1184274
        lea rcx, [vmode_L_str_5]
        call draw_text
        mov edi, r13d
        push 104
        pop rsi
        mov edx, 1184274
        lea rcx, [vmode_L_str_6]
vmode_LBB0_7:
        call draw_text
        jmp vmode_LBB0_18
vmode_LBB0_8:
        test rax, rax
        setg al
        cmp ebx, 1
        sete cl
        and cl, al
        cmp cl, 1
        jne vmode_LBB0_18
        bt dword[display_info], 8
        lea rcx, [vmode_L_str_7]
        lea rax, [vmode_L_str_8]
        cmovae rcx, rax
        mov edi, 296
        mov esi, r13d
        mov edx, 3303044
        call draw_text
        mov rbx, qword[display_info+8]
        test rbx, rbx
        je vmode_LBB0_11
        mov rdi, r14
        lea rsi, [vmode_L_str_9]
        call append
        movzx esi, bx
        shr rbx, 16
        mov rdi, rax
        mov edx, ebx
        call size_text
        mov edi, 296
        push 44
        pop rsi
        mov edx, 1184274
        mov rcx, r14
        call draw_text
vmode_LBB0_11:
        xor r14d, r14d
vmode_LBB0_12:
        mov eax, r14d
        xor edx, edx
        push 3
        pop rcx
        div ecx
        cmp r14, 9
        je vmode_LBB0_14
        imul eax, eax, 549
        mov ebx, r13d
        sub ebx, eax
        lea rax, [presets]
        mov r12d, dword[rax + 8*r14]
        mov r15d, dword[rax + 8*r14 + 4]
        lea rdi, [rbp - 96]
        mov esi, r12d
        mov edx, r15d
        call size_text
        movzx eax, r14b
        mov cl, 3
        div cl
        movzx eax, al
        imul esi, eax, 38
        add esi, 84
        xor r12d, dword[dimensions]
        xor r15d, dword[dimensions+4]
        or r15d, r12d
        mov ecx, 14869736
        mov eax, 14348026
        cmove ecx, eax
        mov edi, ebx
        mov edx, 171
        lea r8, [rbp - 96]
        call button
        inc r14
        add r13d, 183
        jmp vmode_LBB0_12
vmode_LBB0_14:
        push 16
        pop r13
        mov edi, r13d
        mov esi, 210
        mov edx, 1184274
        lea rcx, [vmode_L_str_10]
        call draw_text
        mov edi, 170
        mov esi, 210
        mov edx, 1184274
        lea rcx, [vmode_L_str_11]
        call draw_text
        mov esi, dword[dimensions]
        lea rbx, [rbp - 96]
        mov rdi, rbx
        call number
        cmp dword[focus_axis], 0
        mov ecx, 16777215
        mov r14d, 14348026
        cmove ecx, r14d
        push 70
        pop rdi
        mov esi, 206
        push 84
        pop r15
        mov edx, r15d
        mov r8, rbx
        call button
        mov esi, dword[dimensions+4]
        mov rdi, rbx
        call number
        cmp dword[focus_axis], 1
        mov ecx, 16777215
        cmove ecx, r14d
        mov edi, 232
        mov esi, 206
        mov edx, r15d
        mov r8, rbx
        call button
        mov rax, qword[display_info]
        bt eax, 10
        jb vmode_LBB0_17
        bt eax, 9
        push 13
        pop r15
        lea r12, [display_info]
        mov edi, r13d
        jb vmode_LBB0_35
        mov esi, 250
        mov edx, 128
        mov ecx, 14869736
        lea r8, [vmode_L_str_17]
        call button
        mov edi, 158
        mov esi, 250
        mov edx, 128
        mov ecx, 14869736
        lea r8, [vmode_L_str_8]
        call button
        mov rax, qword[outcome]
        test rax, rax
        lea rcx, [vmode_L_str_18]
        lea rdx, [vmode_L_str_20]
        cmovs rcx, rdx
        mov edx, 1184274
        mov esi, 11942471
        cmovs edx, esi
        cmp rax, -1
        lea rax, [vmode_L_str_19]
        cmove rcx, rax
        mov edi, r13d
        mov esi, 298
        jmp vmode_LBB0_7
vmode_LBB0_17:
        mov edi, r13d
        mov esi, 250
        mov edx, 128
        mov ecx, 14348026
        lea r8, [vmode_L_str_12]
        call button
        mov edi, 158
        mov esi, 250
        mov edx, 128
        mov ecx, 14869736
        lea r8, [vmode_L_str_13]
        call button
        mov rdi, rbx
        lea rsi, [vmode_L_str_14]
        call append
        mov rdi, rax
        mov rax, qword[display_info+16]
        add rax, 99
        xor edx, edx
        push 100
        pop rcx
        div rcx
        mov esi, eax
        call number
        mov rdi, rax
        lea rsi, [vmode_L_str_15]
        call append
        mov edi, r13d
        mov esi, 298
        mov edx, 3303044
        mov rcx, rbx
        call draw_text
        push 13
        pop r15
        lea r12, [display_info]
vmode_LBB0_18:
        cmp qword[scanout], 0
        jle vmode_LBB0_26
        mov rdi, r15
        push 94
        pop rsi
        push 4
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        test byte[display_info+1], 2
        jne vmode_LBB0_22
        mov rdi, r15
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        mov r13, r12
        mov r12, r15
        lea r15, [rbp - 96]
        mov rdi, r15
        lea rsi, [vmode_L_str_21]
        call append
        movzx esi, bx
        shr ebx, 16
        mov rdi, rax
        mov edx, ebx
        call size_text
        mov edi, 368
        mov esi, 294
        mov edx, 194
        mov ecx, 14869736
        mov r8, r15
        mov r15, r12
        mov r12, r13
        push 16
        pop r13
        call button
        bt dword[display_info], 11
        mov ecx, 14348026
        mov eax, 14869736
        cmovae ecx, eax
        lea r8, [vmode_L_str_22]
        lea rax, [vmode_L_str_23]
        cmovae r8, rax
        mov edi, r13d
        mov esi, 316
        mov edx, 320
        call button
        cmp qword[outcome], -2
        jne vmode_LBB0_22
        mov edi, 346
        mov esi, 320
        mov edx, 11942471
        lea rcx, [vmode_L_str_24]
        call draw_text
vmode_LBB0_22:
        test r14, r14
        jle vmode_LBB0_26
        cmp r14, qword[scanout]
        je vmode_LBB0_26
        lea rbx, [rbp - 96]
        mov rdi, rbx
        lea rsi, [vmode_L_str_25]
        call append
        movzx esi, r14w
        shr r14d, 16
        mov rdi, rax
        mov edx, r14d
        call size_text
        mov edi, 336
        mov esi, 210
        mov edx, 3303044
        mov rcx, rbx
        call draw_text
        test byte[display_info+1], 2
        jne vmode_LBB0_26
        mov edi, 336
        mov esi, 250
        mov edx, 216
        mov ecx, 14869736
        lea r8, [vmode_L_str_26]
        call button
vmode_LBB0_26:
        mov edi, 570
        mov esi, 342
        call present
        push 15
        pop rdi
        push 19
        pop rsi
        push 40
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        mov rdi, r12
        call query_display
        mov qword[scanout], rax
        mov rax, -9223372036854775792
        test r14, rax
        jne vmode_LBB0_83
        test r14b, 1
        je vmode_LBB0_59
        movzx ebx, byte[display_info]
        call key_event
        test ax, ax
        js vmode_LBB0_59
        mov ecx, eax
        shr ecx, 8
        cmp ecx, 64
        je vmode_LBB0_42
        cmp ecx, 62
        je vmode_LBB0_36
        cmp ecx, 63
        je vmode_LBB0_40
        cmp ecx, 1
        jne vmode_LBB0_44
        test byte[display_info+1], 4
        je vmode_LBB0_84
        push 3
        jmp vmode_LBB0_38
vmode_LBB0_35:
        mov esi, 254
        mov edx, 1184274
        lea rcx, [vmode_L_str_16]
        jmp vmode_LBB0_7
vmode_LBB0_36:
        test byte[display_info+1], 2
        jne vmode_LBB0_44
        push 5
vmode_LBB0_38:
        pop rdi
        xor esi, esi
        call change
        jmp vmode_LBB0_59
vmode_LBB0_40:
        test byte[display_info+1], 2
        jne vmode_LBB0_44
        call cycle_desktop
        jmp vmode_LBB0_59
vmode_LBB0_42:
        test byte[display_info+1], 2
        jne vmode_LBB0_44
        call match_output
        jmp vmode_LBB0_59
vmode_LBB0_44:
        cmp ebx, 1
        jne vmode_LBB0_59
        mov edx, eax
        and edx, -41216
        cmp edx, 7168
        jne vmode_LBB0_47
        call primary
        jmp vmode_LBB0_59
vmode_LBB0_47:
        cmp ecx, 61
        jne vmode_LBB0_49
        call secondary
        jmp vmode_LBB0_59
vmode_LBB0_49:
        test byte[display_info+1], 2
        jne vmode_LBB0_59
        cmp ecx, 14
        je vmode_LBB0_53
        cmp ecx, 15
        jne vmode_LBB0_54
        xor byte[focus_axis], 1
        mov byte[replace_field], 1
        jmp vmode_LBB0_59
vmode_LBB0_53:
        mov ecx, dword[focus_axis]
        lea rsi, [dimensions]
        mov eax, dword[rsi + 4*rcx]
        xor edx, edx
        push 10
        pop rdi
        div edi
        mov dword[rsi + 4*rcx], eax
        mov byte[replace_field], 0
        jmp vmode_LBB0_59
vmode_LBB0_54:
        movzx eax, al
        add eax, -48
        cmp eax, 9
        ja vmode_LBB0_59
        mov ecx, dword[focus_axis]
        xor edx, edx
        cmp byte[replace_field], 0
        jne vmode_LBB0_57
        lea rdx, [dimensions]
        mov edx, dword[rdx + 4*rcx]
        cmp edx, 999
        ja vmode_LBB0_58
vmode_LBB0_57:
        imul edx, edx, 10
        add edx, eax
        lea rax, [dimensions]
        mov dword[rax + 4*rcx], edx
vmode_LBB0_58:
        mov byte[replace_field], 0
        and qword[outcome], 0
vmode_LBB0_59:
        test r14b, 2
        je vmode_LBB0_64
        call click_event
        movzx edx, ax
        lea ecx, [rax - 20709376]
        cmp ecx, 1572864
        setb sil
        lea ecx, [rdx - 16]
        cmp ecx, 320
        setb dil
        and dil, sil
        mov rsi, qword[display_info]
        bt esi, 9
        setae r8b
        and r8b, dil
        cmp r8b, 1
        jne vmode_LBB0_62
        call match_output
        jmp vmode_LBB0_64
vmode_LBB0_62:
        bt esi, 9
        setae dil
        lea r8d, [rax - 19267584]
        cmp r8d, 1572864
        setb r8b
        lea r9d, [rdx - 368]
        cmp r9d, 194
        setb r9b
        and r9b, r8b
        and r9b, dil
        cmp r9b, 1
        jne vmode_LBB0_65
        call cycle_desktop
vmode_LBB0_64:
        mov r14, qword[scanout]
        jmp vmode_LBB0_2
vmode_LBB0_65:
        bt esi, 9
        setae r8b
        lea edi, [rax - 16384000]
        cmp edi, 1572864
        setb r9b
        lea r10d, [rdx - 336]
        cmp r10d, 216
        setb r10b
        and r10b, r9b
        and r10b, r8b
        cmp r10b, 1
        jne vmode_LBB0_69
        mov rdi, r15
        push 94
        pop rsi
        push 4
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle vmode_LBB0_64
        cmp rax, qword[scanout]
        je vmode_LBB0_64
        push 5
        pop rdi
        xor esi, esi
        call change
        jmp vmode_LBB0_64
vmode_LBB0_69:
        cmp sil, 1
        jne vmode_LBB0_64
        cmp edi, 1572863
        ja vmode_LBB0_73
        cmp ecx, 127
        ja vmode_LBB0_78
        call primary
        jmp vmode_LBB0_64
vmode_LBB0_73:
        shr esi, 9
        and esi, 1
        cmp edx, 16
        setb dil
        or dil, sil
        jne vmode_LBB0_64
        lea esi, [rax - 5505024]
        cmp esi, 6553600
        setb sil
        cmp edx, 553
        setb dil
        and dil, sil
        cmp dil, 1
        jne vmode_LBB0_80
        shr eax, 16
        add eax, -84
        xor edx, edx
        push 38
        pop rsi
        div esi
        mov edi, edx
        mov esi, eax
        mov eax, ecx
        xor edx, edx
        mov cx, 183
        div cx
        cmp edi, 23
        ja vmode_LBB0_64
        cmp dx, 170
        ja vmode_LBB0_64
        lea ecx, [rsi + 2*rsi]
        movzx eax, ax
        add eax, ecx
        lea rcx, [presets]
        mov rax, qword[rcx + 8*rax]
        mov qword[dimensions], rax
        and qword[outcome], 0
        jmp vmode_LBB0_64
vmode_LBB0_78:
        add edx, -158
        cmp edx, 127
        ja vmode_LBB0_64
        call secondary
        jmp vmode_LBB0_64
vmode_LBB0_80:
        add eax, -13500416
        cmp eax, 1572863
        ja vmode_LBB0_64
        lea eax, [rdx - 70]
        cmp eax, 84
        setb al
        lea ecx, [rdx - 232]
        cmp ecx, 84
        setb cl
        or cl, al
        cmp cl, 1
        jne vmode_LBB0_64
        xor eax, eax
        cmp edx, 232
        setae al
        mov dword[focus_axis], eax
        mov byte[replace_field], 1
        jmp vmode_LBB0_64
vmode_LBB0_83:
        test byte[display_info+1], 4
        jne vmode_LBB0_86
vmode_LBB0_84:
        xor ebx, ebx
        jmp vmode_LBB0_87
vmode_LBB0_85:
        push 1
        pop rbx
        jmp vmode_LBB0_87
vmode_LBB0_86:
        push 3
        pop rdi
        xor ebx, ebx
        xor esi, esi
        call change
vmode_LBB0_87:
        mov eax, ebx
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
change:
        push rbp
        mov rbp, rsp
        mov edx, edi
        mov ecx, esi
        push 13
        pop rdi
        push 94
        pop rsi
        xor r8d, r8d
        call native_call
        mov qword[outcome], rax
        lea rdi, [display_info]
        call query_display
        mov qword[scanout], rax
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        add ecx, esi
        add edx, edi
        mov eax, edi
        imul edi, esi, 570
        lea r9, [pixels]
vmode_LBB2_1:
        mov r10, rax
        cmp esi, ecx
        jae vmode_LBB2_5
        jmp vmode_LBB2_2
vmode_LBB2_4:
        lea r11d, [rdi + r10]
        mov dword[r9 + 4*r11], r8d
        inc r10
vmode_LBB2_2:
        cmp r10, rdx
        jb vmode_LBB2_4
        inc esi
        add rdi, 570
        jmp vmode_LBB2_1
vmode_LBB2_5:
        pop rbp
        ret
size_text:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edx
        call number
        lea rsi, [vmode_L_str_27]
        mov rdi, rax
        call append
        mov rdi, rax
        mov esi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp number
append:
        push rbp
        mov rbp, rsp
        mov rax, rdi
vmode_LBB4_1:
        mov cl, byte[rsi]
        test cl, cl
        je vmode_LBB4_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp vmode_LBB4_1
vmode_LBB4_3:
        mov byte[rax], 0
        pop rbp
        ret
button:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, r8
        mov r8d, ecx
        mov r14d, esi
        mov r15d, edi
        push 24
        pop rcx
        call box
        add r15d, 8
        add r14d, 4
        mov edi, r15d
        mov esi, r14d
        mov edx, 1184274
        mov rcx, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp draw_text
number:
        push rbp
        mov rbp, rsp
        sub rsp, 10
        xor ecx, ecx
        push 10
        pop r8
vmode_LBB6_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov r9d, ecx
        inc ecx
        mov byte[rbp + r9 - 10], dl
        cmp esi, 9
        mov esi, eax
        ja vmode_LBB6_1
        mov ecx, ecx
        mov rax, rcx
vmode_LBB6_3:
        sub rax, 1
        jb vmode_LBB6_5
        mov cl, byte[rbp + rcx - 11]
        mov byte[rdi], cl
        inc rdi
        mov rcx, rax
        jmp vmode_LBB6_3
vmode_LBB6_5:
        mov byte[rdi], 0
        mov rax, rdi
        add rsp, 10
        pop rbp
        ret
match_output:
        push rbp
        mov rbp, rsp
        bt dword[display_info], 11
        push 6
        pop rdi
        sbb edi, -1
        xor esi, esi
        pop rbp
        jmp change
cycle_desktop:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        xor ebx, ebx
        push 13
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, 39322400
        cmp eax, ecx
        mov esi, 31458080
        cmovne esi, ebx
        cmp eax, 50332672
        cmove esi, ecx
        push 6
        pop rdi
        add rsp, 8
        pop rbx
        pop rbp
        jmp change
primary:
        push rbp
        mov rbp, rsp
        mov rax, qword[display_info]
        bt eax, 10
        jb vmode_LBB9_5
        bt eax, 9
        jb vmode_LBB9_4
        mov eax, dword[dimensions]
        test eax, eax
        sete cl
        mov esi, dword[dimensions+4]
        test esi, esi
        sete dl
        or dl, cl
        cmp dl, 1
        jne vmode_LBB9_7
        or qword[outcome], -1
vmode_LBB9_4:
        pop rbp
        ret
vmode_LBB9_5:
        push 2
        pop rdi
        xor esi, esi
vmode_LBB9_6:
        pop rbp
        jmp change
vmode_LBB9_7:
        shl esi, 16
        or esi, eax
        push 1
        pop rdi
        jmp vmode_LBB9_6
secondary:
        push rbp
        mov rbp, rsp
        mov rax, qword[display_info]
        bt eax, 10
        jb vmode_LBB10_3
        bt eax, 9
        jb vmode_LBB10_6
        push 1
        jmp vmode_LBB10_4
vmode_LBB10_3:
        push 3
vmode_LBB10_4:
        pop rdi
        xor esi, esi
        pop rbp
        jmp change
vmode_LBB10_6:
        pop rbp
        ret
vmode_L_str:
        db 86,105,100,101,111,32,77,111,100,101,0
vmode_L_str_1:
        db 78,111,32,97,99,116,105,118,101,32,100,105,115,112,108,97,121,32,115,117,114,102,97,99,101,46,0
vmode_L_str_2:
        db 86,105,114,116,73,79,32,71,80,85,0
vmode_L_str_3:
        db 85,69,70,73,32,71,79,80,0
vmode_L_str_4:
        db 67,117,114,114,101,110,116,58,32,0
vmode_L_str_5:
        db 70,105,114,109,119,97,114,101,32,115,101,108,101,99,116,115,32,116,104,101,32,111,117,116,112,117,116,32,109,111,100,101,32,97,116,32,98,111,111,116,46,0
vmode_L_str_6:
        db 67,116,114,108,43,65,108,116,43,70,57,32,99,121,99,108,101,115,32,70,105,116,44,32,70,105,108,108,32,97,110,100,32,83,97,102,101,32,65,114,101,97,46,0
vmode_L_str_7:
        db 77,97,110,117,97,108,32,115,105,122,101,0
vmode_L_str_8:
        db 70,111,108,108,111,119,32,104,111,115,116,0
vmode_L_str_9:
        db 72,111,115,116,58,32,0
        align 16
presets:
        dd 800
        dd 600
        dd 1024
        dd 768
        dd 1280
        dd 800
        dd 1600
        dd 900
        dd 1920
        dd 1080
        dd 2048
        dd 1536
        dd 2560
        dd 1440
        dd 3840
        dd 2160
        dd 4096
        dd 3072
vmode_L_str_10:
        db 87,105,100,116,104,0
vmode_L_str_11:
        db 72,101,105,103,104,116,0
vmode_L_str_12:
        db 75,101,101,112,0
vmode_L_str_13:
        db 82,101,118,101,114,116,0
vmode_L_str_14:
        db 82,101,118,101,114,116,105,110,103,32,105,110,32,0
vmode_L_str_15:
        db 32,115,0
vmode_L_str_16:
        db 65,110,111,116,104,101,114,32,119,105,110,100,111,119,32,105,115,32,112,114,101,118,105,101,119,105,110,103,32,97,32,109,111,100,101,46,0
vmode_L_str_17:
        db 80,114,101,118,105,101,119,0
vmode_L_str_18:
        db 70,50,32,80,114,101,118,105,101,119,32,32,32,70,51,32,70,111,108,108,111,119,32,104,111,115,116,0
vmode_L_str_19:
        db 69,110,116,101,114,32,97,32,115,105,122,101,32,102,114,111,109,32,51,50,48,32,120,32,50,52,48,32,116,111,32,52,48,57,54,32,120,32,51,48,55,50,46,0
vmode_L_str_20:
        db 84,104,101,32,100,105,115,112,108,97,121,32,99,111,117,108,100,32,110,111,116,32,115,119,105,116,99,104,32,109,111,100,101,115,46,0
vmode_L_str_21:
        db 70,53,32,68,101,115,107,116,111,112,58,32,0
vmode_L_str_22:
        db 70,54,32,82,101,115,116,111,114,101,32,49,48,50,52,32,120,32,55,54,56,32,100,101,115,107,116,111,112,0
vmode_L_str_23:
        db 70,54,32,77,97,116,99,104,32,100,101,115,107,116,111,112,32,116,111,32,111,117,116,112,117,116,0
vmode_L_str_24:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
vmode_L_str_25:
        db 65,114,101,97,58,32,0
vmode_L_str_26:
        db 70,52,32,67,108,101,97,114,32,115,99,114,101,101,110,32,108,105,109,105,116,115,0
vmode_L_str_27:
        db 32,120,32,0
virtual at vmode_bss
        align 8
display_info:
        rb 24
        align 8
scanout:
        rb 8
        align 8
dimensions:
        rb 8
        align 4
replace_field:
        rb 1
        align 4
focus_axis:
        rb 4
        align 8
outcome:
        rb 8
end virtual
