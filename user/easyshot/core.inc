; Generated native x86-64 assembly.
_Z10DrawWindowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 4152
        lea rdx, [_ZL2sc]
        push 13
        pop r14
        push 120
        pop rsi
        push 40
        pop rcx
        mov rdi, r14
        xor r8d, r8d
        call cmm_call
        push 9
        pop r15
        mov rdi, r14
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rbx, rax
        mov rdi, r14
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        shr eax, 16
        mov cx, 3
        xor edx, edx
        div cx
        mov ecx, dword[frame_w]
        test ecx, ecx
        je cmm_LBB0_1
        mov r12d, dword[_ZL8cmm_left]
        mov r13d, dword[_ZL7cmm_top]
        cmp ecx, 345
        sete al
        cmp byte[show_settings], al
        je cmm_LBB0_5
        call cmm_menu_geometry
        test rax, rax
        je cmm_LBB0_5
        mov rbx, rax
        movzx r12d, bx
        shr ebx, 16
        call cmm_workarea
        shr rax, 32
        sub ebx, eax
        mov r13d, ebx
        jmp cmm_LBB0_5
cmm_LBB0_1:
        movzx r12d, bx
        add r12d, -400
        movzx r13d, ax
cmm_LBB0_5:
        cmp byte[show_settings], 0
        mov eax, 345
        mov ebx, 280
        cmovne ebx, eax
        mov eax, 196
        push 86
        pop r14
        cmovne r14d, eax
        mov eax, r14d
        imul eax, ebx
        cmp eax, dword[cmm_frame_pixels]
        ja cmm_LBB0_28
        mov r15d, dword[_ZL2sc+20]
        cmp dword[frame_w], ebx
        jne cmm_LBB0_10
        cmp dword[frame_h], r14d
        jne cmm_LBB0_10
        cmp dword[_ZL8cmm_left], r12d
        jne cmm_LBB0_10
        cmp dword[_ZL7cmm_top], r13d
        je cmm_LBB0_12
cmm_LBB0_10:
        mov edx, r14d
        shl edx, 16
        or rdx, rbx
        movzx eax, r12w
        mov ecx, r13d
        shl ecx, 16
        or ecx, eax
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB0_28
        mov dword[_ZL8cmm_left], r12d
        mov dword[_ZL7cmm_top], r13d
        mov dword[frame_w], ebx
        mov dword[frame_h], r14d
cmm_LBB0_12:
        lea rdx, [cmm_L_str_1]
        push 13
        pop rdi
        push 35
        pop rsi
        push 8
        pop rcx
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        xor edi, edi
        xor esi, esi
        mov edx, ebx
        mov ecx, r14d
        mov r8d, r15d
        call _ZL7DrawBariiiij
        push 10
        pop rdi
        push 1
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov dword[Form], eax
        mov eax, dword[_ZL8cmm_left]
        mov dword[Form+4], eax
        mov eax, dword[_ZL7cmm_top]
        mov dword[Form+8], eax
        mov eax, dword[frame_w]
        mov dword[Form+12], eax
        mov eax, dword[frame_h]
        mov dword[Form+16], eax
        cmp byte[recording], 0
        je cmm_LBB0_13
        lea rax, [cmm_L_str_4]
        push 18
        pop rdi
        push 28
        pop rcx
        push 11
        pop r8
        mov esi, edi
        mov edx, 180
        mov r9d, 13065300
        push rax
        push 16777215
        jmp cmm_LBB0_15
cmm_LBB0_13:
        lea rax, [cmm_L_str_2]
        mov r15d, 16777215
        push 18
        pop rbx
        push 101
        pop rdx
        push 28
        pop r14
        push 10
        pop r8
        mov edi, ebx
        mov esi, ebx
        mov ecx, r14d
        mov r9d, 37048
        push rax
        push r15
        call _ZL14DrawCaptButtoniiiijjjPKc
        pop rax
        pop rcx
        lea rax, [cmm_L_str_3]
        push 123
        pop rdi
        push 75
        pop rdx
        push 11
        pop r8
        mov esi, ebx
        mov ecx, r14d
        mov r9d, 37048
        push rax
        push r15
cmm_LBB0_15:
        call _ZL14DrawCaptButtoniiiijjjPKc
        pop rax
        pop rcx
        mov r9d, dword[_ZL2sc+24]
        push 18
        pop rsi
        push 35
        pop rdx
        push 28
        pop rcx
        push 12
        pop r8
        mov edi, 218
        call _ZL12DefineButtoniiiijj
        push 27
        pop rbx
        push 15
        pop r14
        push 2
        pop r15
cmm_LBB0_16:
        cmp ebx, 42
        je cmm_LBB0_17
        mov r8d, dword[_ZL2sc+28]
        mov edi, 228
        mov esi, ebx
        mov edx, r14d
        mov ecx, r15d
        call _ZL7DrawBariiiij
        add ebx, 5
        jmp cmm_LBB0_16
cmm_LBB0_17:
        mov ecx, dword[frame_w]
        mov rax, qword[status]
        test rax, rax
        sete dl
        cmp ecx, 37
        setl sil
        or sil, dl
        jne cmm_LBB0_25
        mov edx, dword[_ZL2sc+12]
        mov esi, dword[_ZL2sc+32]
        mov rdi, 5066777214058497
        mov qword[rbp - 96], rdi
        mov word[rbp - 88], 8
        add ecx, -36
        mov word[rbp - 86], cx
        mov rcx, 4294967297
        mov qword[rbp - 84], rcx
        mov dword[rbp - 76], esi
        mov dword[rbp - 72], edx
        mov qword[rbp - 64], rax
        lea rax, [rbp - 4192]
        mov qword[rbp - 56], rax
        mov rax, 17592186044416
        mov qword[rbp - 48], rax
        call _ZL12cmm_load_boxi
        mov rax, qword[_ZZL16PathShow_preparemE7prepare]
        test rax, rax
        jne cmm_LBB0_21
        mov rdx, qword[_ZL7cmm_box]
        lea rcx, [cmm_L_str_20]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB0_28
        mov qword[_ZZL16PathShow_preparemE7prepare], rax
cmm_LBB0_21:
        lea rdi, [rbp - 96]
        call rax
        call _ZL10cmm_canvasv
        mov rax, qword[_ZZL13PathShow_drawmE4draw]
        test rax, rax
        jne cmm_LBB0_24
        mov rdx, qword[_ZL7cmm_box]
        lea rcx, [cmm_L_str_29]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB0_28
        mov qword[_ZZL13PathShow_drawmE4draw], rax
cmm_LBB0_24:
        lea rdi, [rbp - 96]
        cmp dword[rdi], 1
        lea rcx, [_ZZL13PathShow_drawmE7unicode]
        lea rsi, [_ZZL10cmm_canvasvE6canvas]
        cmove rsi, rcx
        call rax
cmm_LBB0_25:
        cmp byte[show_settings], 0
        je cmm_LBB0_27
        mov ecx, dword[_ZL2sc+32]
        lea r8, [cmm_L_str_5]
        push 18
        pop rdi
        push 106
        pop r14
        mov esi, r14d
        mov edx, 144
        call _ZL9WriteTextiiijPKc
        mov r9d, dword[_ZL2sc+24]
        mov eax, dword[_ZL2sc+28]
        lea r10, [cmm_L_str_6]
        push 100
        pop r15
        push 28
        pop r12
        push 24
        pop r13
        push 14
        pop r8
        mov edi, 192
        mov esi, r15d
        mov edx, r12d
        mov ecx, r13d
        push r10
        push rax
        call _ZL14DrawCaptButtoniiiijjjPKc
        pop rax
        pop rcx
        mov ebx, dword[_ZL2sc+32]
        mov edi, dword[delay]
        call _ZL4itoai
        mov edi, 232
        mov esi, r14d
        mov edx, 144
        mov ecx, ebx
        mov r8, rax
        call _ZL9WriteTextiiijPKc
        mov r9d, dword[_ZL2sc+24]
        mov eax, dword[_ZL2sc+28]
        lea r10, [cmm_L_str_7]
        push 15
        pop r8
        mov edi, 258
        mov esi, r15d
        mov edx, r12d
        mov ecx, r13d
        push r10
        push rax
        call _ZL14DrawCaptButtoniiiijjjPKc
        pop rax
        pop rcx
        mov ecx, dword[_ZL2sc+32]
        lea r8, [cmm_L_str_8]
        push 18
        pop rdi
        mov esi, 136
        mov edx, 144
        call _ZL9WriteTextiiijPKc
        call _ZL11edit_canvasm
        lea rdi, [edit_save]
        mov rsi, rax
        call qword[_ZL7cmm_box+8]
        mov r9d, dword[_ZL2sc+24]
        mov eax, dword[_ZL2sc+28]
        lea r10, [cmm_L_str_9]
        push 38
        pop rdx
        push 22
        pop rcx
        push 13
        pop r8
        mov edi, 286
        mov esi, 156
        push r10
        push rax
        call _ZL14DrawCaptButtoniiiijjjPKc
        pop rax
        pop rcx
cmm_LBB0_27:
        add rsp, 4152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB0_28:
        call _ZL11ExitProcessv
_ZL14DrawCaptButtoniiiijjjPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, r9d
        mov r15d, ecx
        mov r14d, edx
        mov r13d, edi
        mov r12, qword[rbp + 24]
        mov eax, dword[rbp + 16]
        mov dword[rbp - 44], eax
        mov qword[rbp - 56], rsi
        call _ZL12DefineButtoniiiijj
        mov qword[rbp - 64], r12
        mov rdi, r12
        call _ZL10cmm_lengthPKc
        mov esi, eax
        mov di, 255
        xor r8d, r8d
        xor ecx, ecx
cmm_LBB1_1:
        cmp ecx, 24
        jae cmm_LBB1_3
        mov eax, ebx
        shr eax, cl
        movzx eax, al
        imul eax, eax, 230
        xor edx, edx
        div di
        movzx eax, ax
        shl eax, cl
        or r8d, eax
        add ecx, 8
        jmp cmm_LBB1_1
cmm_LBB1_3:
        shr r15d, 1
        mov r9, qword[rbp - 56]
        lea ebx, [r9 + r15]
        add ebx, -6
        shl esi, 3
        sub r14d, esi
        push 2
        pop rcx
        mov eax, r14d
        cdq
        idiv ecx
        lea r14d, [rax + r13]
        inc r14d
        lea edi, [r13 + rax + 2]
        lea esi, [r9 + r15 - 5]
        mov edx, 144
        mov ecx, r8d
        mov r15, qword[rbp - 64]
        mov r8, r15
        call _ZL9WriteTextiiijPKc
        mov edi, r14d
        mov esi, ebx
        mov edx, 144
        mov ecx, dword[rbp - 44]
        mov r8, r15
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_ZL12DefineButtoniiiijj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, ecx
        mov r12d, edx
        mov r15d, esi
        mov r14d, edi
        mov eax, dword[_ZL9cmm_count]
        lea rdx, [_ZL11cmm_buttons+16]
        xor ecx, ecx
cmm_LBB2_1:
        cmp rax, rcx
        je cmm_LBB2_4
        cmp dword[rdx], r8d
        je cmm_LBB2_5
        inc rcx
        add rdx, 20
        jmp cmm_LBB2_1
cmm_LBB2_4:
        mov ecx, eax
cmm_LBB2_5:
        cmp ecx, 512
        jne cmm_LBB2_6
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB2_6:
        cmp ecx, eax
        jne cmm_LBB2_8
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB2_8:
        mov eax, ecx
        imul rax, rax, 20
        lea rcx, [_ZL11cmm_buttons]
        mov dword[rax + rcx], r14d
        mov dword[rax + rcx + 4], r15d
        mov dword[rax + rcx + 8], r12d
        mov dword[rax + rcx + 12], ebx
        mov dword[rax + rcx + 16], r8d
        mov edi, r14d
        mov esi, r15d
        mov edx, r12d
        mov ecx, ebx
        mov r8d, r9d
        call _ZL7DrawBariiiij
        lea eax, [r12 - 1]
        mov dword[rbp - 48], eax
        lea eax, [rbx - 1]
        mov dword[rbp - 44], eax
        push 1
        pop rcx
        mov edi, r14d
        mov esi, r15d
        mov edx, r12d
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea r13d, [r15 + 1]
        lea ecx, [rbx - 2]
        mov edi, r14d
        mov esi, r13d
        push 1
        pop rdx
        mov r8d, 16777215
        call _ZL7DrawBariiiij
        lea edi, [r12 + r14]
        dec edi
        mov esi, r13d
        push 1
        pop rdx
        mov r12d, edx
        mov ecx, dword[rbp - 44]
        mov r8d, 8421504
        call _ZL7DrawBariiiij
        lea esi, [rbx + r15]
        dec esi
        mov edi, r14d
        mov edx, dword[rbp - 48]
        mov ecx, r12d
        mov r8d, 8421504
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL7DrawBariiiij
_ZL7DrawBariiiij:
        test edx, edx
        setle al
        test ecx, ecx
        setle r9b
        or r9b, al
        jne cmm_LBB3_4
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
cmm_LBB3_2:
        mov r11, rax
        cmp rsi, rcx
        jl cmm_LBB3_6
        jmp cmm_LBB3_3
cmm_LBB3_5:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB3_6:
        cmp r11, rdx
        jl cmm_LBB3_5
        inc rsi
        add rdi, r9
        jmp cmm_LBB3_2
cmm_LBB3_3:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
cmm_LBB3_4:
        ret
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov dword[rbp - 56], ecx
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
        jne cmm_LBB4_12
        mov r13d, edx
        and r13d, 15
        inc r13d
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
        mov qword[rbp - 72], rdx
        lea rcx, [cmm_font6]
        lea rdx, [cmm_font8]
        cmove rdx, rcx
        mov qword[rbp - 80], rdx
        mov dword[rbp - 60], esi
        imul esi, r13d
        mov dword[rbp - 48], esi
cmm_LBB4_2:
        movzx edx, byte[r8]
        test rdx, rdx
        je cmm_LBB4_12
        cmp dword[rbp - 44], eax
        jge cmm_LBB4_12
        mov rcx, rdx
        imul rcx, qword[rbp - 72]
        add rcx, qword[rbp - 80]
        mov qword[rbp - 88], rcx
        xor ecx, ecx
        mov qword[rbp - 96], r8
cmm_LBB4_5:
        cmp rcx, qword[rbp - 72]
        je cmm_LBB4_13
        mov rax, qword[rbp - 88]
        movzx r14d, byte[rax + rcx]
        mov ebx, r13d
        mov qword[rbp - 104], rcx
        imul ebx, ecx
        add ebx, dword[rbp - 52]
        xor r15d, r15d
        mov r12d, dword[rbp - 44]
cmm_LBB4_7:
        cmp dword[rbp - 60], r15d
        je cmm_LBB4_8
        bt r14d, r15d
        jae cmm_LBB4_11
        mov edi, r12d
        mov esi, ebx
        mov edx, r13d
        mov ecx, r13d
        mov r8d, dword[rbp - 56]
        call _ZL7DrawBariiiij
cmm_LBB4_11:
        inc r15d
        add r12d, r13d
        jmp cmm_LBB4_7
cmm_LBB4_8:
        mov rcx, qword[rbp - 104]
        inc rcx
        mov r8, qword[rbp - 96]
        jmp cmm_LBB4_5
cmm_LBB4_13:
        inc r8
        mov eax, dword[rbp - 48]
        add dword[rbp - 44], eax
        mov eax, dword[frame_w]
        jmp cmm_LBB4_2
cmm_LBB4_12:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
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
cmm_LBB5_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rcx], dl
        dec rcx
        cmp esi, 9
        mov esi, eax
        ja cmm_LBB5_1
        test edi, edi
        js cmm_LBB5_4
        inc rcx
        jmp cmm_LBB5_5
cmm_LBB5_4:
        mov byte[rcx], 45
cmm_LBB5_5:
        mov rax, rcx
        pop rbp
        ret
_Z13GetSavingPathv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        lea rdi, [save_path]
        call _ZL10cmm_lengthPKc
        mov r15d, eax
        test eax, eax
        sete al
        cmp r15d, 4079
        setge cl
        or cl, al
        jne cmm_LBB6_2
        lea rsi, [save_path]
        push 41
        pop rdi
        lea rdx, [rbp - 80]
        xor ecx, ecx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        je cmm_LBB6_3
cmm_LBB6_2:
        lea rax, [cmm_L_str_10]
cmm_LBB6_16:
        mov qword[status], rax
        xor eax, eax
cmm_LBB6_17:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB6_3:
        lea rbx, [save_file_name]
        lea rdx, [save_path]
        mov esi, 4096
        mov rdi, rbx
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        movsxd rax, r15d
        cmp byte[rax + rbx - 1], 47
        je cmm_LBB6_5
        inc r15d
        mov byte[rax + rbx], 47
cmm_LBB6_5:
        mov r14d, dword[next_number]
        movsxd r13, r15d
        push 10
        pop r15
        push 1
        pop r12
cmm_LBB6_6:
        cmp r14d, 9999
        jg cmm_LBB6_15
        mov byte[r13 + rbx], 0
        mov esi, 4096
        mov rdi, rbx
        cmp r13d, 1
        jne cmm_LBB6_11
        lea rdx, [cmm_L_str_11]
        xor ecx, ecx
        call _ZL16cmm_string_write9CmmOutputmbm
        push 8
        pop rcx
        mov eax, r14d
cmm_LBB6_9:
        cmp rcx, 5
        jb cmm_LBB6_12
        cdq
        idiv r15d
        add dl, 48
        mov byte[rcx + rbx], dl
        dec rcx
        jmp cmm_LBB6_9
cmm_LBB6_11:
        lea rdx, [cmm_L_str_12]
        mov ecx, r12d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov edi, r14d
        call _ZL4itoai
        mov esi, 4096
        mov rdi, rbx
        mov rdx, rax
        mov ecx, r12d
        call _ZL16cmm_string_write9CmmOutputmbm
        mov esi, 4096
        mov rdi, rbx
        lea rdx, [cmm_L_str_13]
        mov ecx, r12d
        call _ZL16cmm_string_write9CmmOutputmbm
cmm_LBB6_12:
        push 34
        pop rdi
        mov rsi, rbx
        lea rdx, [rbp - 80]
        push 40
        pop rcx
        call _ZL11cmm_file_oplmmjm
        test eax, eax
        jne cmm_LBB6_13
        inc r14d
        jmp cmm_LBB6_6
cmm_LBB6_15:
        lea rax, [cmm_L_str_14]
        jmp cmm_LBB6_16
cmm_LBB6_13:
        mov dword[next_number], r14d
        mov al, 1
        jmp cmm_LBB6_17
_ZL16cmm_string_write9CmmOutputmbm:
        test rdx, rdx
        setne al
        test rsi, rsi
        setne r8b
        and r8b, al
        cmp r8b, 1
        jne cmm_LBB7_11
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor ebx, ebx
        test cl, cl
        je cmm_LBB7_2
cmm_LBB7_6:
        cmp rsi, rbx
        je cmm_LBB7_10
        cmp byte[rdi + rbx], 0
        je cmm_LBB7_2
        inc rbx
        jmp cmm_LBB7_6
cmm_LBB7_2:
        sub rsi, rbx
        xor r14d, r14d
cmm_LBB7_3:
        cmp rsi, r14
        je cmm_LBB7_10
        cmp byte[rdx + r14], 0
        je cmm_LBB7_9
        inc r14
        jmp cmm_LBB7_3
cmm_LBB7_9:
        add rbx, rdi
        mov rdi, rbx
        mov rsi, rdx
        mov edx, r14d
        call _ZL6memmovmmj
        mov byte[r14 + rbx], 0
cmm_LBB7_10:
        pop rbx
        pop r14
        pop rbp
cmm_LBB7_11:
        ret
_Z14MakeScreenshotv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call _Z13GetSavingPathv
        test al, al
        je cmm_LBB8_1
        lea rbx, [save_file_name]
        mov rdi, rbx
        call cmm_screen_png
        test eax, eax
        sete al
        je cmm_LBB8_4
        lea rbx, [cmm_L_str_15]
        jmp cmm_LBB8_5
cmm_LBB8_1:
        xor eax, eax
        jmp cmm_LBB8_6
cmm_LBB8_4:
        inc dword[next_number]
cmm_LBB8_5:
        mov qword[status], rbx
cmm_LBB8_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
_Z20EventScreenshotClickv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp byte[recording], 0
        jne cmm_LBB9_3
        push 13
        pop rdi
        push 15
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB9_4
        lea rax, [cmm_L_str_16]
        mov qword[status], rax
cmm_LBB9_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB9_4:
        movsxd rax, dword[delay]
        imul rdx, rax, 100
        inc rdx
        push 15
        pop rbx
        mov rdi, rbx
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        call _Z14MakeScreenshotv
        push 13
        pop rdi
        mov rsi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp cmm_call
_Z9NextFramev:
        push rbp
        mov rbp, rsp
        call cmm_ticks
        mov ecx, dword[delay]
        cmp ecx, 1
        adc ecx, 0
        imul ecx, ecx, 100
        movsxd rcx, ecx
        add rcx, rax
        mov qword[deadline], rcx
        pop rbp
        ret
_Z19EventRecordingClickv:
        push rbp
        mov rbp, rsp
        mov al, byte[recording]
        mov ecx, eax
        xor cl, 1
        mov byte[recording], cl
        lea rcx, [cmm_L_str]
        lea rdx, [cmm_L_str_17]
        test al, al
        cmovne rdx, rcx
        mov qword[status], rdx
        je cmm_LBB11_2
        pop rbp
        ret
cmm_LBB11_2:
        pop rbp
        jmp _Z9NextFramev
_Z24EventChooseSavePathClickv:
        push rbp
        mov rbp, rsp
        mov byte[selected], 0
        xor edi, edi
        call _ZL10cmm_dialogP10opendialogb
        push 1
        pop rdi
        call _ZL10cmm_dialogP10opendialogb
        cmp dword[open_folder_dialog+72], 0
        je cmm_LBB12_3
        lea rdi, [selected]
        call _ZL10cmm_lengthPKc
        cmp eax, dword[edit_save+32]
        jbe cmm_LBB12_4
        lea rax, [cmm_L_str_18]
        mov qword[status], rax
cmm_LBB12_3:
        pop rbp
        ret
cmm_LBB12_4:
        mov dword[next_number], 1
        call _ZL11edit_canvasm
        mov rcx, qword[_ZL7cmm_box+16]
        lea rdi, [edit_save]
        lea rdx, [selected]
        mov rsi, rax
        pop rbp
        jmp rcx
_Z11ChangeDelayi:
        push rbp
        mov rbp, rsp
        add edi, dword[delay]
        cmp edi, 10
        ja cmm_LBB13_2
        mov dword[delay], edi
cmm_LBB13_2:
        cmp byte[recording], 1
        jne cmm_LBB13_3
        pop rbp
        jmp _Z9NextFramev
cmm_LBB13_3:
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
        sub rsp, 40
        test rdi, rdi
        je cmm_LBB14_7
        xor eax, eax
        lea rcx, [_ZL5param]
cmm_LBB14_2:
        cmp eax, 4095
        je cmm_LBB14_5
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB14_6
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB14_2
cmm_LBB14_5:
        mov eax, 4095
cmm_LBB14_6:
        mov byte[rax + rcx], 0
cmm_LBB14_7:
        xor eax, eax
        lea rcx, [_ZL5param]
        lea rdx, [cmm_L_str_19]
cmm_LBB14_8:
        mov sil, byte[rax + rcx]
        mov dil, byte[rax + rdx]
        test sil, sil
        je cmm_LBB14_11
        cmp sil, dil
        jne cmm_LBB14_11
        inc rax
        jmp cmm_LBB14_8
cmm_LBB14_11:
        cmp sil, dil
        jne cmm_LBB14_83
        push 13
        pop rdi
        push 82
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        push 15
        pop rdi
        push 1
        pop rdx
        xor esi, esi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        call _Z14MakeScreenshotv
        xor al, 1
        movzx esi, al
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp cmm_call
cmm_LBB14_13:
        test al, 16
        jne cmm_LBB14_113
        bt eax, 11
        jb cmm_LBB14_98
        test al, 2
        jne cmm_LBB14_104
        test al, 1
        je cmm_LBB14_99
        call cmm_box_event
        mov r12, rax
        mov qword[_ZL7cmm_key], rax
        mov r15, rax
        shr r15, 32
        mov ebx, r15d
        mov eax, 255
        and ebx, eax
        mov edi, r12d
        and edi, eax
        mov esi, ebx
        call _ZL17cmm_key_characterhh
        shr r12, 56
        movzx eax, al
        shl eax, 8
        cmp ebx, 28
        mov ecx, eax
        mov edx, 3328
        cmove ecx, edx
        test r12b, 1
        cmove ecx, eax
        cmp ebx, 53
        mov eax, ecx
        mov edx, 12032
        cmove eax, edx
        test r12b, 1
        cmove eax, ecx
        mov r12d, ebx
        shl r12d, 16
        or r12d, eax
        mov dword[_ZL11key_editbox], r12d
        cmp r15b, 28
        je cmm_LBB14_36
        cmp ebx, 60
        je cmm_LBB14_35
        cmp ebx, 72
        je cmm_LBB14_39
        cmp ebx, 80
        je cmm_LBB14_39
        cmp ebx, 1
        je cmm_LBB14_113
        cmp byte[show_settings], 1
        jne cmm_LBB14_98
        mov r13d, r12d
        shr r13d, 8
        mov r14d, r13d
        and r14d, 255
        je cmm_LBB14_40
        movzx esi, r15b
        xor edi, edi
        call _ZL17cmm_key_characterhh
        cmp al, r13b
        mov eax, 0
        cmove r14d, eax
        jmp cmm_LBB14_41
cmm_LBB14_25:
        mov byte[recording], 0
cmm_LBB14_26:
        call _Z10DrawWindowv
        jmp cmm_LBB14_83
cmm_LBB14_27:
        movzx eax, word[rcx + rdi - 4]
        cmp eax, 10
        je cmm_LBB14_36
        cmp eax, 11
        je cmm_LBB14_35
        cmp eax, 12
        je cmm_LBB14_37
        cmp eax, 13
        je cmm_LBB14_38
        cmp eax, 1
        je cmm_LBB14_113
        mov ecx, eax
        and ecx, 65534
        cmp cx, 14
        jne cmm_LBB14_98
        xor ecx, ecx
        cmp ax, 15
        sete cl
        lea edi, [2*rcx - 1]
        jmp cmm_LBB14_34
cmm_LBB14_35:
        call _Z19EventRecordingClickv
        jmp cmm_LBB14_98
cmm_LBB14_36:
        call _Z20EventScreenshotClickv
        jmp cmm_LBB14_98
cmm_LBB14_37:
        xor byte[show_settings], 1
        jmp cmm_LBB14_98
cmm_LBB14_38:
        call _Z24EventChooseSavePathClickv
        jmp cmm_LBB14_98
cmm_LBB14_39:
        xor eax, eax
        cmp ebx, 72
        sete al
        lea edi, [2*rax - 1]
cmm_LBB14_34:
        call _Z11ChangeDelayi
        jmp cmm_LBB14_98
cmm_LBB14_40:
        xor r14d, r14d
cmm_LBB14_41:
        call _ZL11edit_canvasm
        mov r13, rax
        mov rax, qword[_ZL7cmm_key]
        mov rcx, rax
        shr rcx, 40
        mov esi, dword[edit_save+56]
        mov r8d, esi
        and r8d, 65536
        shr eax, 8
        and eax, 2097151
        cmove eax, r14d
        cmp r12d, dword[_ZL11key_editbox]
        cmovne eax, r14d
        test r8d, r8d
        cmove eax, r14d
        mov edi, ecx
        and edi, 12
        xor edi, 4
        mov rdx, qword[edit_save+40]
        test rdx, rdx
        setne r10b
        mov r9d, esi
        and r9d, 2050
        xor r9d, 2
        or r9d, edi
        sete dil
        and dil, r10b
        cmp dil, 1
        jne cmm_LBB14_63
        lea edi, [rbx - 45]
        cmp edi, 1
        ja cmm_LBB14_51
        test sil, 4
        je cmm_LBB14_64
        mov eax, dword[edit_save+64]
        movzx ecx, word[edit_save+76]
        cmp eax, ecx
        je cmm_LBB14_64
        mov esi, dword[edit_save+60]
        cmp esi, ecx
        jb cmm_LBB14_64
        cmp eax, esi
        ja cmm_LBB14_64
        cmp esi, dword[edit_save+32]
        ja cmm_LBB14_64
        mov esi, eax
        sub esi, ecx
        mov edi, ecx
        cmovb edi, eax
        add rdx, rdi
        sub ecx, eax
        cmovb ecx, esi
        shr r8d, 16
        xor r8, 1
        mov esi, 131
        push 13
        pop rdi
        call cmm_call
        cmp ebx, 45
        jne cmm_LBB14_64
        test rax, rax
        jne cmm_LBB14_64
        lea rdi, [edit_save]
        mov rsi, r13
        xor edx, edx
        xor ecx, ecx
        call qword[_ZL7cmm_box+24]
        jmp cmm_LBB14_64
cmm_LBB14_51:
        cmp ebx, 47
        jne cmm_LBB14_63
        mov r14, r8
        lea rdi, [rbp - 72]
        call cmm_clip_count
        test rax, rax
        jle cmm_LBB14_64
        mov r15, rax
        sub r15d, 1
        jb cmm_LBB14_64
        mov rcx, qword[rbp - 72]
        mov edi, r15d
        xor esi, esi
        xor edx, edx
        lea r8, [rbp - 64]
        call cmm_clip_read
        mov r12, rax
        add rax, -8388609
        cmp rax, -8388608
        jb cmm_LBB14_64
        cmp r12, 196605
        ja cmm_LBB14_64
        cmp dword[rbp - 64], 0
        jne cmm_LBB14_64
        lea rdi, [r12 + 13]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB14_64
        mov rbx, rax
        mov rsi, rax
        add rsi, 12
        mov rcx, qword[rbp - 72]
        mov edi, r15d
        mov qword[rbp - 56], rsi
        mov rdx, r12
        lea r8, [rbp - 64]
        call cmm_clip_read
        cmp rax, r12
        jne cmm_LBB14_82
        lea eax, [r12 + 12]
        mov dword[rbx], eax
        mov eax, dword[rbp - 64]
        xor ecx, ecx
        cmp eax, 1
        sete cl
        xor ecx, 3
        test eax, eax
        cmove ecx, eax
        mov dword[rbx + 4], ecx
        jne cmm_LBB14_61
        mov eax, dword[rbp - 60]
        mov dword[rbx + 8], eax
cmm_LBB14_61:
        mov byte[rbx + r12 + 12], 0
        mov eax, dword[rbx]
        mov r12d, eax
        add r12d, -12
        je cmm_LBB14_65
        add eax, -13
        mov rcx, qword[rbp - 56]
        cmp byte[rcx + rax], 0
        cmove r12d, eax
        jmp cmm_LBB14_66
cmm_LBB14_63:
        movzx r8d, cl
        lea rdi, [edit_save]
        mov rsi, r13
        mov edx, eax
        mov ecx, ebx
        call qword[_ZL7cmm_box+32]
cmm_LBB14_64:
        mov dword[next_number], 1
        jmp cmm_LBB14_98
cmm_LBB14_65:
        xor r12d, r12d
cmm_LBB14_66:
        mov r15d, dword[rbx + 8]
        mov eax, r12d
        mov qword[rbp - 48], rax
        test r14d, r14d
        je cmm_LBB14_73
        test r15d, r15d
        je cmm_LBB14_77
        lea eax, [r12 - 1]
        cmp eax, dword[edit_save+32]
        jae cmm_LBB14_82
        imul rdi, qword[rbp - 48], 6
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB14_82
        mov r15, rax
        xor eax, eax
cmm_LBB14_71:
        cmp qword[rbp - 48], rax
        je cmm_LBB14_79
        mov rcx, qword[rbp - 56]
        mov cl, byte[rcx + rax]
        mov byte[r15 + rax], cl
        inc rax
        jmp cmm_LBB14_71
cmm_LBB14_73:
        test r12d, r12d
        je cmm_LBB14_77
        cmp r15d, 1
        je cmm_LBB14_77
        mov rdi, qword[rbp - 48]
        call _ZL16cmm_try_allocatem
        test rax, rax
        je cmm_LBB14_82
        mov r14, rax
        mov rdi, qword[rbp - 56]
        mov rsi, rax
        mov edx, r12d
        mov ecx, r15d
        call cmm_clip_convert
        mov qword[rbp - 48], rax
        mov eax, dword[r14 - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rcx, qword[rdx + 8*rax]
        mov qword[r14], rcx
        mov qword[rdx + 8*rax], r14
cmm_LBB14_77:
        cmp qword[rbp - 48], 0
        jle cmm_LBB14_82
        lea rdi, [edit_save]
        mov rsi, r13
        mov rdx, qword[rbp - 56]
        mov rcx, qword[rbp - 48]
        call qword[_ZL7cmm_box+24]
        jmp cmm_LBB14_82
cmm_LBB14_79:
        lea eax, [r12 + 2*r12]
        mov rsi, r15
        add rsi, rax
        mov ecx, dword[rbx + 8]
        mov rdi, r15
        mov edx, r12d
        call cmm_clip_expand
        test rax, rax
        jle cmm_LBB14_81
        lea rdi, [edit_save]
        mov rsi, r13
        mov rdx, r15
        mov ecx, eax
        call qword[_ZL7cmm_box+24]
cmm_LBB14_81:
        mov eax, dword[r15 - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rcx, qword[rdx + 8*rax]
        mov qword[r15], rcx
        mov qword[rdx + 8*rax], r15
cmm_LBB14_82:
        mov eax, dword[rbx - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rcx, qword[rdx + 8*rax]
        mov qword[rbx], rcx
        mov qword[rdx + 8*rax], rbx
        jmp cmm_LBB14_64
cmm_LBB14_83:
        cmp byte[recording], 1
        push -1
        pop r12
        jne cmm_LBB14_85
        call cmm_ticks
        mov r12, qword[deadline]
        sub r12, rax
        mov eax, 0
        cmovb r12, rax
cmm_LBB14_85:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB14_97
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB14_88
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB14_88:
        mov byte[_ZL17cmm_pending_mouse], 0
        mov ebx, dword[_ZL5mouse.2]
        mov rax, r12
cmm_LBB14_89:
        add rax, -1
        mov qword[rbp - 48], rax
        mov rcx, r12
        push 1
        pop rax
        cmovb rcx, rax
        test bl, 7
        cmove rcx, r12
        mov qword[rbp - 56], rcx
cmm_LBB14_90:
        mov esi, 2067
        push 15
        pop rdi
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test bl, 7
        je cmm_LBB14_112
        test rax, rax
        jne cmm_LBB14_112
        mov r15d, dword[_ZL5mouse.0]
        mov r14d, dword[_ZL5mouse.1]
        mov r13d, dword[_ZL5mouse.2]
        mov byte[_ZL17cmm_pending_mouse], 0
        call _ZL13cmm_mouse_getv
        cmp r15d, dword[_ZL5mouse.0]
        jne cmm_LBB14_103
        cmp r14d, dword[_ZL5mouse.1]
        jne cmm_LBB14_103
        mov eax, dword[_ZL5mouse.2]
        xor r13d, eax
        and r13d, 7
        and eax, 1792
        or eax, r13d
        jne cmm_LBB14_103
        test r12, r12
        js cmm_LBB14_90
        cmp r12, 2
        mov rax, qword[rbp - 48]
        mov r12, rax
        jae cmm_LBB14_89
        jmp cmm_LBB14_99
cmm_LBB14_97:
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
cmm_LBB14_98:
        call _Z10DrawWindowv
cmm_LBB14_99:
        cmp byte[recording], 1
        jne cmm_LBB14_83
        call cmm_ticks
        cmp rax, qword[deadline]
        jb cmm_LBB14_83
        call _Z14MakeScreenshotv
        test al, al
        je cmm_LBB14_25
        call _Z9NextFramev
        jmp cmm_LBB14_26
cmm_LBB14_103:
        mov byte[_ZL17cmm_pending_mouse], 1
cmm_LBB14_104:
        call _ZL13cmm_mouse_getv
        test byte[_ZL5mouse.2+1], 1
        lea rdi, [_ZL11cmm_buttons]
        jne cmm_LBB14_107
cmm_LBB14_105:
        mov byte[_ZL17cmm_pending_mouse], 1
        cmp byte[show_settings], 1
        jne cmm_LBB14_99
        call _ZL11edit_canvasm
        mov edx, dword[_ZL5mouse.0]
        mov ecx, dword[_ZL5mouse.1]
        mov r8d, dword[_ZL5mouse.2]
        lea rdi, [edit_save]
        mov rsi, rax
        call qword[_ZL7cmm_box+40]
        jmp cmm_LBB14_99
cmm_LBB14_107:
        mov ecx, dword[_ZL9cmm_count]
        mov eax, dword[_ZL5mouse.0]
        mov edx, dword[_ZL5mouse.1]
        imul rcx, rcx, 20
cmm_LBB14_108:
        test rcx, rcx
        je cmm_LBB14_105
        mov esi, eax
        sub esi, dword[rcx + rdi - 20]
        cmp esi, dword[rcx + rdi - 12]
        jae cmm_LBB14_111
        mov esi, edx
        sub esi, dword[rcx + rdi - 16]
        cmp esi, dword[rcx + rdi - 8]
        jb cmm_LBB14_27
cmm_LBB14_111:
        add rcx, -20
        jmp cmm_LBB14_108
cmm_LBB14_112:
        test rax, rax
        jns cmm_LBB14_13
cmm_LBB14_113:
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
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB16_1
        push -1
        pop rax
cmm_LBB16_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB16_3
        jmp cmm_LBB16_4
cmm_LBB16_1:
        xor eax, eax
cmm_LBB16_4:
        pop rbp
        ret
_ZL12cmm_load_boxi:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        cmp qword[_ZL7cmm_box], 0
        jne cmm_LBB17_10
        lea rdx, [cmm_L_str_21]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB17_12
        mov rbx, rax
        lea rcx, [cmm_L_str_22]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB17_11
        mov qword[_ZL7cmm_box+8], rax
        lea rcx, [cmm_L_str_23]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB17_11
        mov qword[_ZL7cmm_box+16], rax
        lea rcx, [cmm_L_str_24]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB17_11
        mov qword[_ZL7cmm_box+24], rax
        lea rcx, [cmm_L_str_25]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB17_11
        mov qword[_ZL7cmm_box+32], rax
        lea rcx, [cmm_L_str_26]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB17_11
        mov qword[_ZL7cmm_box+40], rax
        lea rsi, [cmm_L_str_27]
        lea rdx, [_ZL7cmm_box+48]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB17_11
        lea rsi, [cmm_L_str_28]
        lea rdx, [_ZL7cmm_box+56]
        mov rdi, rbx
        call _ZL10cmm_importIPFvPN9NativeBox12progress_barEPKNS0_9BoxCanvasEEEblPKcRT_
        test al, al
        je cmm_LBB17_11
        mov qword[_ZL7cmm_box], rbx
cmm_LBB17_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_LBB17_11:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB17_12:
        call _ZL11ExitProcessv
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
        jle cmm_LBB18_2
        mov qword[rbx], rax
cmm_LBB18_2:
        test rax, rax
        setg al
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10cmm_canvasv:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp _ZL12cmm_load_boxi
_ZL13WriteTextUTF8iiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov dword[rbp - 68], ecx
        mov dword[rbp - 52], edx
        mov dword[rbp - 64], esi
        mov dword[rbp - 60], edi
        mov qword[rbp - 80], r8
        test r8, r8
        je cmm_LBB20_55
        mov r10d, dword[rbp - 52]
        mov eax, r10d
        and eax, 16
        and r10d, 15
        inc r10d
        mov ecx, eax
        shr ecx, 3
        add ecx, 6
        mov dword[rbp - 84], ecx
        xor ecx, ecx
        test eax, eax
        sete cl
        push 9
        pop rax
        push 16
        pop rdx
        cmove edx, eax
        mov dword[rbp - 92], edx
        inc ecx
        mov dword[rbp - 96], ecx
        mov dword[rbp - 48], r10d
cmm_LBB20_2:
        mov r14d, dword[rbp - 60]
        mov rax, qword[rbp - 80]
        movzx esi, byte[rax]
        test esi, esi
        je cmm_LBB20_55
        mov eax, dword[frame_w]
        cmp r14d, eax
        jge cmm_LBB20_55
        test sil, sil
        js cmm_LBB20_6
        mov edx, esi
        push 1
        pop rcx
cmm_LBB20_17:
        mov edi, ecx
        mov r12d, edx
        jmp cmm_LBB20_18
cmm_LBB20_6:
        lea ecx, [rsi + 11]
        push 63
        pop rdx
        mov r12d, edx
        push 1
        pop rdi
        cmp cl, -51
        jb cmm_LBB20_18
        cmp sil, -16
        push 4
        pop rcx
        sbb ecx, 0
        cmp sil, -32
        push 2
        pop rdx
        cmovb ecx, edx
        push 127
        pop rdx
        shr edx, cl
        and edx, esi
cmm_LBB20_8:
        cmp rdi, rcx
        jae cmm_LBB20_12
        mov r8, qword[rbp - 80]
        movzx r8d, byte[r8 + rdi]
        mov r9d, r8d
        and r9d, -64
        cmp r9d, 128
        jne cmm_LBB20_10
        shl edx, 6
        and r8d, 63
        or edx, r8d
        inc rdi
        jmp cmm_LBB20_8
cmm_LBB20_12:
        and sil, -16
        cmp sil, -32
        jne cmm_LBB20_14
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        cmp edx, 2048
        jb cmm_LBB20_18
cmm_LBB20_14:
        cmp ecx, 4
        jne cmm_LBB20_16
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        cmp edx, 65536
        jb cmm_LBB20_18
cmm_LBB20_16:
        mov esi, edx
        and esi, -2048
        cmp esi, 55296
        sete sil
        cmp edx, 1114112
        setae dil
        or dil, sil
        push 63
        pop rsi
        mov r12d, esi
        push 1
        pop rdi
        je cmm_LBB20_17
        jmp cmm_LBB20_18
cmm_LBB20_10:
        push 63
        pop rcx
        mov r12d, ecx
        push 1
        pop rdi
cmm_LBB20_18:
        lea r8d, [r12 - 12288]
        cmp r8d, 28672
        setb cl
        mov r9d, dword[rbp - 84]
        shl r9d, cl
        mov ecx, r9d
        imul ecx, r10d
        add ecx, r14d
        mov dword[rbp - 60], ecx
        cmp ecx, eax
        jg cmm_LBB20_55
        add qword[rbp - 80], rdi
        cmp r8d, 28671
        mov dword[rbp - 56], r8d
        ja cmm_LBB20_31
        cmp byte[_ZZL14cmm_wide_glyphjE5tried], 1
        jne cmm_LBB20_24
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        jmp cmm_LBB20_22
cmm_LBB20_31:
        cmp r12d, 128
        jb cmm_LBB20_30
        mov edi, r12d
        mov ebx, r9d
        call compact_unicode_glyph
        mov r9d, ebx
        mov r8d, dword[rbp - 56]
        mov r10d, dword[rbp - 48]
        mov r11, rax
        jmp cmm_LBB20_33
cmm_LBB20_24:
        mov byte[_ZZL14cmm_wide_glyphjE5tried], 1
        mov edi, 917504
        mov ebx, r9d
        call _ZL16cmm_try_allocatem
        mov qword[_ZZL14cmm_wide_glyphjE5tiles], rax
        test rax, rax
        je cmm_LBB20_30
        mov edx, 917504
        lea rdi, [cmm_L_str_30]
        mov rsi, rax
        call load_bounded
        mov rcx, qword[_ZZL14cmm_wide_glyphjE5tiles]
        cmp rax, 917504
        jne cmm_LBB20_27
        mov r10d, dword[rbp - 48]
        mov r8d, dword[rbp - 56]
        mov r9d, ebx
cmm_LBB20_22:
        test rcx, rcx
        je cmm_LBB20_30
        mov eax, r12d
        shl eax, 5
        lea r11, [rcx + rax]
        add r11, -393216
cmm_LBB20_33:
        test r11, r11
        je cmm_LBB20_30
        xor ebx, ebx
        mov dword[rbp - 88], r14d
        mov qword[rbp - 112], r11
cmm_LBB20_35:
        cmp ebx, dword[rbp - 92]
        je cmm_LBB20_2
        test byte[rbp - 52], 16
        jne cmm_LBB20_56
        cmp r8d, 28672
        jae cmm_LBB20_39
        mov esi, ebx
        shl esi, 4
        mov eax, esi
        xor edx, edx
        push 9
        pop rdi
        div edi
        mov ecx, eax
        add esi, 16
        mov eax, esi
        xor edx, edx
        div edi
        jmp cmm_LBB20_40
cmm_LBB20_56:
        lea eax, [rbx + 1]
        mov ecx, ebx
        jmp cmm_LBB20_40
cmm_LBB20_39:
        imul esi, ebx, 14
        mov eax, esi
        xor edx, edx
        push 9
        pop rdi
        div edi
        mov ecx, eax
        inc ecx
        add esi, 14
        mov eax, esi
        xor edx, edx
        div edi
        inc eax
cmm_LBB20_40:
        mov ecx, ecx
        cdqe
        xor r13d, r13d
cmm_LBB20_41:
        cmp rcx, rax
        jae cmm_LBB20_42
        cmp r8d, 28671
        ja cmm_LBB20_47
        movzx edx, word[r11 + 2*rcx]
        rol dx, 8
        movzx edx, dx
        jmp cmm_LBB20_48
cmm_LBB20_47:
        movzx edx, byte[r11 + rcx]
cmm_LBB20_48:
        or r13d, edx
        inc rcx
        jmp cmm_LBB20_41
cmm_LBB20_42:
        mov qword[rbp - 120], rbx
        mov eax, ebx
        imul eax, r10d
        add eax, dword[rbp - 64]
        mov dword[rbp - 100], eax
        xor ebx, ebx
        push 16
        pop rax
        mov r15d, eax
cmm_LBB20_43:
        cmp r9d, ebx
        je cmm_LBB20_44
        cmp r8d, 28671
        ja cmm_LBB20_51
        lea eax, [r15 - 16]
        xor edx, edx
        div r9d
        mov esi, 65535
        mov ecx, eax
        shr esi, cl
        mov eax, r15d
        xor edx, edx
        div r9d
        mov edx, 65535
        mov ecx, eax
        shr edx, cl
        xor edx, esi
        jmp cmm_LBB20_52
cmm_LBB20_51:
        mov edx, dword[rbp - 96]
        mov ecx, ebx
        shl edx, cl
cmm_LBB20_52:
        test edx, r13d
        je cmm_LBB20_54
        mov edi, r14d
        mov esi, dword[rbp - 100]
        mov edx, r10d
        mov ecx, r10d
        mov r8d, dword[rbp - 68]
        mov r12d, r9d
        call _ZL7DrawBariiiij
        mov r9d, r12d
        mov r8d, dword[rbp - 56]
        mov r10d, dword[rbp - 48]
cmm_LBB20_54:
        inc ebx
        add r15d, 16
        add r14d, r10d
        jmp cmm_LBB20_43
cmm_LBB20_44:
        mov rbx, qword[rbp - 120]
        inc ebx
        mov r14d, dword[rbp - 88]
        mov r11, qword[rbp - 112]
        jmp cmm_LBB20_35
cmm_LBB20_27:
        test rcx, rcx
        je cmm_LBB20_29
        mov eax, dword[rcx - 16]
        lea rsi, [_ZL8cmm_bins]
        mov rdx, qword[rsi + 8*rax]
        mov qword[rcx], rdx
        mov qword[rsi + 8*rax], rcx
cmm_LBB20_29:
        and qword[_ZZL14cmm_wide_glyphjE5tiles], 0
cmm_LBB20_30:
        cmp r12d, 128
        push 63
        pop rax
        cmovae r12d, eax
        mov byte[rbp - 42], r12b
        mov byte[rbp - 41], 0
        mov edi, r14d
        mov esi, dword[rbp - 64]
        mov edx, dword[rbp - 52]
        mov ecx, dword[rbp - 68]
        lea r8, [rbp - 42]
        call _ZL9WriteTextiiijPKc
        mov r10d, dword[rbp - 48]
        jmp cmm_LBB20_2
cmm_LBB20_55:
        add rsp, 88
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
cmm_LBB21_1:
        cmp rcx, rdi
        jae cmm_LBB21_4
        cmp ebx, 22
        je cmm_LBB21_11
        inc ebx
        add rcx, rcx
        add rdx, 8
        jmp cmm_LBB21_1
cmm_LBB21_4:
        mov rax, qword[rdx]
        test rax, rax
        je cmm_LBB21_6
        mov rcx, qword[rax]
        mov qword[rdx], rcx
        jmp cmm_LBB21_11
cmm_LBB21_6:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r14, [rcx + rdx]
        add r14, 16
        cmp r14, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB21_7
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
        js cmm_LBB21_12
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB21_10
cmm_LBB21_7:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB21_10:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], ebx
        mov qword[_ZZL16cmm_try_allocatemE4used], r14
cmm_LBB21_11:
        pop rbx
        pop r14
        pop rbp
        ret
cmm_LBB21_12:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
        xor eax, eax
        jmp cmm_LBB21_11
_ZL11edit_canvasm:
        push rbp
        mov rbp, rsp
        call _ZL10cmm_canvasv
        test byte[edit_save+58], 1
        lea rcx, [_ZZL10cmm_canvasvE6canvas]
        lea rax, [_ZZL11edit_canvasmE7unicode]
        cmove rax, rcx
        pop rbp
        ret
_ZL6memmovmmj:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov ecx, edx
        cmp rdi, rsi
        jbe cmm_LBB23_1
        mov rdx, rcx
cmm_LBB23_5:
        sub rdx, 1
        jb cmm_LBB23_7
        mov dil, byte[rsi + rcx - 1]
        mov byte[rax + rcx - 1], dil
        mov rcx, rdx
        jmp cmm_LBB23_5
cmm_LBB23_1:
        xor edx, edx
cmm_LBB23_2:
        cmp rcx, rdx
        je cmm_LBB23_7
        mov dil, byte[rsi + rdx]
        mov byte[rax + rdx], dil
        inc rdx
        jmp cmm_LBB23_2
cmm_LBB23_7:
        pop rbp
        ret
_ZL10cmm_dialogP10opendialogb:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        and dword[open_folder_dialog+72], 0
        mov rsi, qword[open_folder_dialog+80]
        test rsi, rsi
        je cmm_LBB24_34
        mov eax, dword[open_folder_dialog]
        cmp eax, 2
        ja cmm_LBB24_34
        cmp byte[_ZL8cmm_proc+9376], 0
        jne cmm_LBB24_34
        mov ebx, edi
        cmp qword[_ZL8cmm_proc], 0
        je cmm_LBB24_4
cmm_LBB24_8:
        mov dword[_ZL8cmm_proc+32], eax
        mov rax, qword[open_folder_dialog+48]
        mov qword[_ZL8cmm_proc+9256], rax
        and qword[_ZL8cmm_proc+9264], 0
        mov rdx, qword[open_folder_dialog+88]
        lea rdi, [_ZL8cmm_proc+40]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB24_34
        lea rdi, [_ZL8cmm_proc+32]
        call qword[_ZL8cmm_proc+8]
        cmp dword[_ZL8cmm_proc+36], 2
        je cmm_LBB24_34
        test bl, bl
        je cmm_LBB24_29
        mov rsi, qword[open_folder_dialog+32]
        test rsi, rsi
        je cmm_LBB24_13
        mov rdx, qword[open_folder_dialog+40]
        lea rdi, [_ZL8cmm_proc+4136]
        call _ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer
        test al, al
        je cmm_LBB24_34
cmm_LBB24_13:
        mov rax, qword[open_folder_dialog+96]
        test rax, rax
        je cmm_LBB24_18
        mov rdx, qword[open_folder_dialog+104]
        mov byte[_ZL8cmm_proc+8232], 0
        mov ecx, 1024
        cmp rdx, rcx
        cmovb rcx, rdx
        mov rdx, rcx
        neg rdx
        push -1
        pop rsi
        lea rdi, [_ZL8cmm_proc]
cmm_LBB24_15:
        lea r8, [rdx + rsi]
        cmp r8, -1
        je cmm_LBB24_34
        mov r8b, byte[rax + rsi + 1]
        mov byte[rsi + rdi + 8233], r8b
        inc rsi
        test r8b, r8b
        jne cmm_LBB24_15
        cmp rsi, rcx
        jae cmm_LBB24_34
cmm_LBB24_18:
        mov rax, qword[open_folder_dialog+112]
        cmp dword[_ZL8cmm_proc+32], 0
        sete cl
        test rax, rax
        setne dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB24_28
        mov ecx, dword[rax]
        test ecx, ecx
        je cmm_LBB24_28
        lea edx, [rcx - 95]
        cmp edx, -90
        jb cmm_LBB24_34
        lea edx, [rcx - 5]
        cmp byte[rax + rdx + 4], 0
        jne cmm_LBB24_34
        mov rsi, rax
        add rsi, 4
        add ecx, -4
        push 1
        pop rdx
cmm_LBB24_23:
        cmp rcx, 2
        jb cmm_LBB24_27
        cmp byte[rax + rcx + 2], 0
        jne cmm_LBB24_26
        dec rcx
        jmp cmm_LBB24_23
cmm_LBB24_4:
        lea rdx, [cmm_L_str_31]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB24_34
        mov r14, rax
        lea rcx, [cmm_L_str_32]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB24_35
        mov qword[_ZL8cmm_proc+8], rax
        lea rcx, [cmm_L_str_33]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB24_35
        mov qword[_ZL8cmm_proc+16], rax
        mov qword[_ZL8cmm_proc], r14
        mov eax, dword[open_folder_dialog]
        mov rsi, qword[open_folder_dialog+80]
        jmp cmm_LBB24_8
cmm_LBB24_35:
        push 10
        pop rdi
        push 25
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        pop rbx
        pop r14
        pop rbp
        jmp cmm_call
cmm_LBB24_26:
        mov edx, ecx
cmm_LBB24_27:
        mov dword[_ZL8cmm_proc+9280], edx
        lea r14, [_ZL8cmm_proc+9280]
        lea rdi, [_ZL8cmm_proc+9284]
        call _ZL6memmovmmj
        mov qword[_ZL8cmm_proc+9264], r14
cmm_LBB24_28:
        mov rax, qword[open_folder_dialog+64]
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
        jne cmm_LBB24_34
cmm_LBB24_29:
        mov rdi, qword[open_folder_dialog+80]
        mov rsi, qword[open_folder_dialog+88]
        lea rdx, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB24_34
        mov r14, qword[open_folder_dialog+32]
        mov rsi, qword[open_folder_dialog+40]
        lea rdx, [_ZL8cmm_proc+4136]
        mov rdi, r14
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB24_34
        mov rdi, qword[open_folder_dialog+96]
        mov rsi, qword[open_folder_dialog+104]
        lea rdx, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_fits15CmmDialogBufferPKc
        test al, al
        je cmm_LBB24_34
        lea rsi, [_ZL8cmm_proc+4136]
        mov rdi, r14
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov rdi, qword[open_folder_dialog+96]
        lea rsi, [_ZL8cmm_proc+8232]
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        mov rdi, qword[open_folder_dialog+80]
        lea rsi, [_ZL8cmm_proc+40]
        call _ZL15cmm_dialog_copy15CmmDialogBufferPKc
        test bl, bl
        je cmm_LBB24_34
        mov dword[open_folder_dialog+72], 1
cmm_LBB24_34:
        pop rbx
        pop r14
        pop rbp
        ret
_ZL16cmm_dialog_inputILm4096EEbRAT__c15CmmDialogBuffer:
        mov byte[rdi], 0
        test rsi, rsi
        je cmm_LBB25_1
        push rbp
        mov rbp, rsp
        mov ecx, 4096
        cmp rdx, rcx
        cmovb rcx, rdx
        xor edx, edx
cmm_LBB25_4:
        cmp rcx, rdx
        setne al
        je cmm_LBB25_6
        mov r8b, byte[rsi + rdx]
        mov byte[rdi + rdx], r8b
        inc rdx
        test r8b, r8b
        jne cmm_LBB25_4
cmm_LBB25_6:
        pop rbp
        ret
cmm_LBB25_1:
        mov al, 1
        ret
_ZL17cmm_dialog_redrawv:
        push rbp
        mov rbp, rsp
        call qword[_ZL8cmm_proc+24]
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB26_2
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB26_2:
        pop rbp
        ret
_ZL15cmm_dialog_fits15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB27_1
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
cmm_LBB27_1:
        mov al, 1
        ret
_ZL15cmm_dialog_copy15CmmDialogBufferPKc:
        test rdi, rdi
        je cmm_LBB28_1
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
cmm_LBB28_1:
        ret
_ZL13cmm_mouse_getv:
        cmp byte[_ZL17cmm_pending_mouse], 1
        jne cmm_LBB29_2
        mov byte[_ZL17cmm_pending_mouse], 0
        ret
cmm_LBB29_2:
        push rbp
        mov rbp, rsp
        push 3
        pop rdi
        call cmm_read_input
        movsx ecx, ax
        mov dword[_ZL5mouse.0], ecx
        mov ecx, eax
        sar ecx, 16
        mov dword[_ZL5mouse.1], ecx
        shr rax, 32
        mov dword[_ZL5mouse.2], eax
        pop rbp
        ret
_ZL17cmm_key_characterhh:
        push rbp
        mov rbp, rsp
        mov eax, edi
        test edi, edi
        je cmm_LBB30_1
cmm_LBB30_22:
        pop rbp
        ret
cmm_LBB30_1:
        cmp sil, 71
        je cmm_LBB30_15
        movzx eax, sil
        cmp eax, 72
        je cmm_LBB30_13
        cmp eax, 73
        je cmm_LBB30_17
        cmp eax, 75
        je cmm_LBB30_5
        cmp eax, 83
        je cmm_LBB30_19
        cmp eax, 79
        je cmm_LBB30_16
        cmp eax, 80
        je cmm_LBB30_14
        cmp eax, 81
        je cmm_LBB30_18
        cmp eax, 82
        je cmm_LBB30_20
        cmp eax, 77
        jne cmm_LBB30_21
        mov al, -77
        jmp cmm_LBB30_22
cmm_LBB30_14:
        mov al, -79
        jmp cmm_LBB30_22
cmm_LBB30_13:
        mov al, -78
        jmp cmm_LBB30_22
cmm_LBB30_20:
        mov al, -71
        jmp cmm_LBB30_22
cmm_LBB30_18:
        mov al, -73
        jmp cmm_LBB30_22
cmm_LBB30_5:
        mov al, -80
        jmp cmm_LBB30_22
cmm_LBB30_21:
        xor eax, eax
        jmp cmm_LBB30_22
cmm_LBB30_16:
        mov al, -75
        jmp cmm_LBB30_22
cmm_LBB30_19:
        mov al, -74
        jmp cmm_LBB30_22
cmm_LBB30_15:
        mov al, -76
        jmp cmm_LBB30_22
cmm_LBB30_17:
        mov al, -72
        jmp cmm_LBB30_22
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
cmm_L_str:
        db 82,101,97,100,121,46,0
cmm_L_str_1:
        db 69,97,115,121,83,104,111,116,0
cmm_L_str_2:
        db 83,99,114,101,101,110,115,104,111,116,0
cmm_L_str_3:
        db 82,101,99,111,114,100,0
cmm_L_str_4:
        db 83,116,111,112,32,114,101,99,111,114,100,105,110,103,0
cmm_L_str_5:
        db 68,101,108,97,121,32,105,110,32,115,101,99,111,110,100,115,0
cmm_L_str_6:
        db 45,0
cmm_L_str_7:
        db 43,0
cmm_L_str_8:
        db 83,97,118,101,32,112,97,116,104,0
cmm_L_str_9:
        db 46,46,46,0
cmm_L_str_10:
        db 83,97,118,105,110,103,32,100,105,114,101,99,116,111,114,121,32,110,111,116,32,102,111,117,110,100,0
cmm_L_str_11:
        db 47,69,65,83,89,48,48,48,48,46,80,78,71,0
cmm_L_str_12:
        db 115,99,114,95,0
cmm_L_str_13:
        db 46,112,110,103,0
cmm_L_str_14:
        db 78,111,32,102,114,101,101,32,115,99,114,101,101,110,115,104,111,116,32,110,117,109,98,101,114,0
cmm_L_str_15:
        db 67,111,117,108,100,32,110,111,116,32,115,97,118,101,32,116,104,101,32,115,99,114,101,101,110,115,104,111,116,0
cmm_L_str_16:
        db 67,111,117,108,100,32,110,111,116,32,104,105,100,101,32,119,105,110,100,111,119,0
cmm_L_str_17:
        db 82,101,99,111,114,100,105,110,103,32,100,101,115,107,116,111,112,32,102,114,97,109,101,115,0
cmm_L_str_18:
        db 83,97,118,101,32,112,97,116,104,32,116,111,111,32,108,111,110,103,0
cmm_L_str_19:
        db 68,73,82,69,67,84,0
cmm_L_str_20:
        db 80,97,116,104,83,104,111,119,95,112,114,101,112,97,114,101,0
cmm_L_str_21:
        db 47,76,73,66,47,66,79,88,76,73,66,46,75,54,52,0
cmm_L_str_22:
        db 101,100,105,116,95,98,111,120,0
cmm_L_str_23:
        db 101,100,105,116,95,98,111,120,95,115,101,116,95,116,101,120,116,0
cmm_L_str_24:
        db 101,100,105,116,95,98,111,120,95,114,101,112,108,97,99,101,0
cmm_L_str_25:
        db 101,100,105,116,95,98,111,120,95,107,101,121,0
cmm_L_str_26:
        db 101,100,105,116,95,98,111,120,95,109,111,117,115,101,0
cmm_L_str_27:
        db 112,114,111,103,114,101,115,115,98,97,114,95,100,114,97,119,0
cmm_L_str_28:
        db 112,114,111,103,114,101,115,115,98,97,114,95,112,114,111,103,114,101,115,115,0
cmm_L_str_29:
        db 80,97,116,104,83,104,111,119,95,100,114,97,119,0
        align 8
_ZZL13PathShow_drawmE7unicode:
        dq _ZL7DrawBariiiij
        dq _ZL13WriteTextUTF8iiijPKc
        align 8
_ZZL10cmm_canvasvE6canvas:
        dq _ZL7DrawBariiiij
        dq _ZL9WriteTextiiijPKc
cmm_L_str_30:
        db 47,70,79,78,84,83,47,67,74,75,49,54,46,82,65,87,0
        align 8
_ZZL11edit_canvasmE7unicode:
        dq _ZL7DrawBariiiij
        dq _ZL13WriteTextUTF8iiijPKc
cmm_L_str_31:
        db 47,76,73,66,47,80,82,79,67,95,76,73,66,46,75,54,52,0
cmm_L_str_32:
        db 79,112,101,110,68,105,97,108,111,103,95,105,110,105,116,0
cmm_L_str_33:
        db 79,112,101,110,68,105,97,108,111,103,95,115,116,97,114,116,0
align 16
cmm_initial:
        align 4
        delay = cmm_rw + ($ - cmm_initial)
        dd 1
        align 4
        next_number = cmm_rw + ($ - cmm_initial)
        dd 1
        align 16
        save_path = cmm_rw + ($ - cmm_initial)
        db 47,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
        align 8
        status = cmm_rw + ($ - cmm_initial)
        dq cmm_L_str
        align 8
        edit_save = cmm_rw + ($ - cmm_initial)
        dd 260
        dd 18
        dd 156
        dd 16777215
        dd 9744078
        dd 8421504
        dd 8421504
        dd 268435456
        dd 4078
        db 4 dup 0
        dq save_path
        dq 0
        dd 65536
        dd 1
        dd 1
        dd 0
        dw 0
        dw 0
        dw 0
        dw 0
        dd 0
        dd 0
        align 16
        _ZL23communication_area_name = cmm_rw + ($ - cmm_initial)
        db 70,70,70,70,70,70,70,70,95,111,112,101,110,95,100,105,97,108,111,103,0
        align 16
        _ZL16open_dialog_path = cmm_rw + ($ - cmm_initial)
        db 47,115,121,115,47,70,105,108,101,32,77,97,110,97,103,101,114,115,47,79,80,69,78,68,73,65,76,0
        align 8
        open_folder_dialog = cmm_rw + ($ - cmm_initial)
        dd 2
        db 4 dup 0
        dq Form
        dq _ZL23communication_area_name
        dq 0
        db 16 dup 0
        dq save_path
        dq _ZL16open_dialog_path
        dq _Z10DrawWindowv
        dd 0
        db 4 dup 0
        dq selected
        dq 4096
        db 16 dup 0
        dq 0
        dw 420
        dw 0
        dw 320
        dw 0
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
Form:
        rb 20
recording:
        db 0
show_settings:
        db 0
        align 8
deadline:
        dq 0
        align 16
save_file_name:
        rb 4096
        align 16
selected:
        rb 4096
        align 4
_ZL8cmm_left:
        rb 4
        align 4
_ZL7cmm_top:
        rb 4
        align 4
_ZL2sc:
        rb 40
        align 16
_ZL5param:
        rb 4096
        align 4
_ZL9cmm_count:
        rb 4
        align 16
_ZL11cmm_buttons:
        rb 10240
        align 4
_ZL9cmm_dirty:
        rb 1
        align 8
_ZZL16PathShow_preparemE7prepare:
        rb 8
        align 8
_ZL7cmm_box:
        rb 64
        align 8
_ZZL13PathShow_drawmE4draw:
        rb 8
        align 8
_ZZL14cmm_wide_glyphjE5tiles:
        rb 8
        align 1
_ZZL14cmm_wide_glyphjE5tried:
        rb 1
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
        align 8
_ZL8cmm_proc:
        rb 9384
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
        align 4
_ZL17cmm_pending_mouse:
        rb 1
        align 4
_ZL5mouse.0:
        rb 4
        align 4
_ZL5mouse.1:
        rb 4
        align 4
_ZL5mouse.2:
        rb 4
        align 8
_ZL7cmm_key:
        rb 8
        align 4
_ZL11key_editbox:
        rb 4
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
