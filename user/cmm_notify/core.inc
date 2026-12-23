; Generated native x86-64 assembly.
_Z4Textv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        push -1
        pop rbx
        mov r14d, ebx
cmm_LBB0_1:
        cmp r14d, 2
        je cmm_LBB0_8
        mov r15d, ebx
cmm_LBB0_3:
        cmp r15d, 2
        je cmm_LBB0_4
        mov eax, r15d
        or eax, r14d
        je cmm_LBB0_7
        mov edi, dword[TEXT_X]
        add edi, r14d
        mov esi, dword[TEXT_Y]
        add esi, r15d
        xor edx, edx
        call _ZL9WriteTextiiijPKc
cmm_LBB0_7:
        inc r15d
        jmp cmm_LBB0_3
cmm_LBB0_4:
        inc r14d
        jmp cmm_LBB0_1
cmm_LBB0_8:
        mov edi, dword[TEXT_X]
        mov esi, dword[TEXT_Y]
        mov edx, 16777215
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijPKc
_ZL9WriteTextiiijPKc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 44], edx
        mov qword[rbp - 56], rsi
        cmp esi, dword[frame_h]
        setl cl
        mov eax, dword[frame_w]
        cmp edi, eax
        setl dl
        and dl, cl
        cmp dl, 1
        jne cmm_LBB1_12
        mov r15d, edi
        lea rdx, [_ZL5param]
        push 1
        pop r12
cmm_LBB1_2:
        movzx ecx, byte[rdx]
        test rcx, rcx
        je cmm_LBB1_12
        cmp r15d, eax
        jge cmm_LBB1_12
        lea rax, [rcx + 8*rcx]
        mov qword[rbp - 64], rax
        xor esi, esi
        mov qword[rbp - 72], rdx
cmm_LBB1_5:
        cmp rsi, 9
        je cmm_LBB1_13
        mov rax, qword[rbp - 64]
        add rax, rsi
        lea rcx, [cmm_font6]
        movzx r14d, byte[rcx + rax]
        mov rax, qword[rbp - 56]
        mov qword[rbp - 80], rsi
        lea r13d, [rax + rsi]
        xor ebx, ebx
cmm_LBB1_7:
        cmp ebx, 6
        je cmm_LBB1_8
        bt r14d, ebx
        jae cmm_LBB1_11
        lea edi, [r15 + rbx]
        mov esi, r13d
        mov edx, r12d
        mov ecx, r12d
        mov r8d, dword[rbp - 44]
        call _ZL7DrawBariiiij
cmm_LBB1_11:
        inc ebx
        jmp cmm_LBB1_7
cmm_LBB1_8:
        mov rsi, qword[rbp - 80]
        inc rsi
        mov rdx, qword[rbp - 72]
        jmp cmm_LBB1_5
cmm_LBB1_13:
        inc rdx
        add r15d, 6
        mov eax, dword[frame_w]
        jmp cmm_LBB1_2
cmm_LBB1_12:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
_Z14DrawBackgroundv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r13d, dword[WIN_X]
        mov r12d, dword[WIN_Y]
        mov ebx, dword[WIN_SIZE_X]
        call _ZL13GetSkinHeightv
        lea ecx, [rbx - 65536]
        cmp ecx, -65408
        jb cmm_LBB2_27
        sub r12d, eax
        jl cmm_LBB2_27
        mov ecx, dword[frame_w]
        mov edx, ecx
        xor edx, ebx
        mov edi, dword[frame_h]
        mov esi, edi
        xor esi, 28
        or esi, edx
        setne r14b
        lea edx, [rbx - 17143]
        cmp edx, -17142
        jb cmm_LBB2_27
        imul rdx, rbx, 28
        mov r15d, dword[cmm_frame_pixels]
        cmp rdx, r15
        ja cmm_LBB2_27
        mov qword[rbp - 48], rax
        cmp ecx, ebx
        jne cmm_LBB2_8
        cmp edi, 28
        jne cmm_LBB2_8
        cmp dword[_ZL8cmm_left], r13d
        jne cmm_LBB2_8
        cmp dword[_ZL7cmm_top], r12d
        je cmm_LBB2_10
cmm_LBB2_8:
        mov rdx, rbx
        or rdx, 1835008
        movzx eax, r13w
        mov ecx, r12d
        shl ecx, 16
        or ecx, eax
        movzx r8d, byte[_ZL9cmm_layer]
        push 13
        pop rdi
        push 31
        pop rsi
        call cmm_call
        test rax, rax
        js cmm_LBB2_27
        mov dword[_ZL8cmm_left], r13d
        mov dword[_ZL7cmm_top], r12d
        mov dword[frame_w], ebx
        mov dword[frame_h], 28
cmm_LBB2_10:
        lea rdx, [cmm_L_str_1]
        push 13
        pop rdi
        push 35
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        and dword[_ZL9cmm_count], 0
        push 28
        pop rcx
        xor edi, edi
        xor esi, esi
        mov edx, ebx
        xor r8d, r8d
        call _ZL7DrawBariiiij
        test r14b, r14b
        je cmm_LBB2_16
        mov rcx, qword[rbp - 48]
        lea eax, [rcx + 28]
        cdqe
        imul rax, rbx
        shl r15, 2
        cmp rax, r15
        jg cmm_LBB2_27
        movsxd rcx, ecx
        imul rcx, rbx
        xor edx, edx
        test rax, rax
        cmovle rax, rdx
        lea rsi, [frame]
cmm_LBB2_13:
        cmp rax, rdx
        je cmm_LBB2_14
        cmp rdx, rcx
        setge byte[rdx + rsi]
        inc rdx
        jmp cmm_LBB2_13
cmm_LBB2_14:
        lea rdx, [frame]
        push 13
        pop rdi
        push 100
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB2_27
        push 28
        pop rcx
        xor edi, edi
        xor esi, esi
        mov edx, ebx
        xor r8d, r8d
        call _ZL7DrawBariiiij
cmm_LBB2_16:
        mov esi, dword[WIN_SIZE_X]
        test esi, esi
        jle cmm_LBB2_26
        mov eax, dword[_ZL9cmm_count]
        lea rdx, [_ZL11cmm_buttons+16]
        xor ecx, ecx
cmm_LBB2_18:
        cmp rax, rcx
        je cmm_LBB2_21
        cmp dword[rdx], 1073741825
        je cmm_LBB2_22
        inc rcx
        add rdx, 20
        jmp cmm_LBB2_18
cmm_LBB2_21:
        mov ecx, eax
cmm_LBB2_22:
        cmp ecx, 512
        je cmm_LBB2_26
        cmp ecx, eax
        jne cmm_LBB2_25
        inc eax
        mov dword[_ZL9cmm_count], eax
cmm_LBB2_25:
        mov eax, ecx
        imul rax, rax, 20
        lea rcx, [_ZL11cmm_buttons]
        and qword[rax + rcx], 0
        mov dword[rax + rcx + 8], esi
        mov rdx, 4611686022722355228
        mov qword[rax + rcx + 12], rdx
cmm_LBB2_26:
        mov rdi, qword[shadow_buf_24]
        push 28
        pop rbx
        mov edx, ebx
        xor ecx, ecx
        call _ZL15PutPaletteImagemiiiiim
        lea rdi, [corners]
        push 1
        pop r14
        mov esi, r14d
        mov edx, r14d
        xor ecx, ecx
        call _ZL15PutPaletteImagemiiiiim
        lea rdi, [corners+3]
        push 27
        pop rcx
        mov esi, r14d
        mov edx, r14d
        call _ZL15PutPaletteImagemiiiiim
        mov edi, dword[WIN_SIZE_X]
        dec edi
        xor esi, esi
        mov edx, r14d
        mov ecx, ebx
        mov r8d, 3355443
        call _ZL7DrawBariiiij
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _Z4Textv
cmm_LBB2_27:
        call _ZL11ExitProcessv
_ZL15PutPaletteImagemiiiiim:
        test rdi, rdi
        sete al
        lea r8d, [rsi - 65536]
        cmp r8d, -65535
        setb r8b
        or r8b, al
        jne cmm_LBB3_5
        mov eax, dword[frame_w]
        test eax, eax
        setg r9b
        mov r8d, dword[frame_h]
        sub r8d, ecx
        setg r10b
        and r10b, r9b
        cmp r10b, 1
        jne cmm_LBB3_5
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        lea r9d, [rsi + 2*rsi]
        cmp esi, eax
        cmovae esi, eax
        cmp edx, r8d
        cmovl r8d, edx
        lea rdx, [rsi + 2*rsi]
        imul ecx, eax
        xor esi, esi
        lea r10, [frame]
cmm_LBB3_3:
        cmp rsi, r8
        je cmm_LBB3_4
        mov r11, rsi
        imul r11, r9
        add r11, rdi
        add r11, 2
        mov ebx, ecx
        xor r14d, r14d
cmm_LBB3_7:
        cmp rdx, r14
        je cmm_LBB3_8
        movzx r15d, word[r11 + r14 - 2]
        movzx r12d, byte[r11 + r14]
        shl r12d, 16
        or r12d, r15d
        mov r15d, ebx
        mov dword[r10 + 4*r15], r12d
        add r14, 3
        inc ebx
        jmp cmm_LBB3_7
cmm_LBB3_8:
        inc rsi
        add ecx, eax
        jmp cmm_LBB3_3
cmm_LBB3_4:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
cmm_LBB3_5:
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
cmm_LBB4_1:
        mov r11, rax
        cmp rsi, rcx
        jge cmm_LBB4_5
        jmp cmm_LBB4_2
cmm_LBB4_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB4_2:
        cmp r11, rdx
        jl cmm_LBB4_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB4_1
cmm_LBB4_5:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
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
        sub rsp, 4120
        test rdi, rdi
        je cmm_LBB5_5
        xor eax, eax
        lea rcx, [_ZL5param]
cmm_LBB5_2:
        cmp eax, 4095
        je cmm_LBB5_3
        mov dl, byte[rdi + rax]
        test dl, dl
        je cmm_LBB5_4
        mov byte[rax + rcx], dl
        inc rax
        jmp cmm_LBB5_2
cmm_LBB5_3:
        mov eax, 4095
cmm_LBB5_4:
        mov byte[rax + rcx], 0
cmm_LBB5_5:
        cmp byte[_ZL5param], 0
        jne cmm_LBB5_16
        lea rax, [cmm_L_str]
        lea rcx, [_ZL5param]
        cmp rcx, rax
        jbe cmm_LBB5_7
        push 47
        pop rdx
cmm_LBB5_13:
        cmp rdx, -1
        je cmm_LBB5_15
        mov sil, byte[rdx + rax]
        mov byte[rdx + rcx], sil
        dec rdx
        jmp cmm_LBB5_13
cmm_LBB5_7:
        xor edx, edx
cmm_LBB5_8:
        cmp rdx, 48
        je cmm_LBB5_15
        mov sil, byte[rdx + rax]
        mov byte[rdx + rcx], sil
        inc rdx
        jmp cmm_LBB5_8
cmm_LBB5_15:
        mov byte[_ZL5param+48], 0
cmm_LBB5_16:
        xor ecx, ecx
        push -10
        pop rax
        push -6
        pop r13
        lea rdx, [_ZL5param]
cmm_LBB5_17:
        mov esi, ecx
        inc ecx
        add eax, 10
        add r13d, 6
        cmp byte[rsi + rdx], 0
        jne cmm_LBB5_17
        mov ebx, dword[WIN_SIZE_X]
        cmp r13d, ebx
        jle cmm_LBB5_20
        lea ebx, [r13 + 15]
        mov dword[WIN_SIZE_X], ebx
        mov dword[delay], eax
cmm_LBB5_20:
        call _ZL14GetScreenWidthv
        inc eax
        cmp ebx, eax
        jle cmm_LBB5_22
        call _ZL14GetScreenWidthv
        inc eax
        mov dword[WIN_SIZE_X], eax
        jmp cmm_LBB5_23
cmm_LBB5_22:
        mov eax, dword[WIN_SIZE_X]
cmm_LBB5_23:
        cmp eax, 128
        jl cmm_LBB5_100
        call _ZL14GetScreenWidthv
        sub eax, dword[WIN_SIZE_X]
        inc eax
        mov dword[WIN_X], eax
        call cmm_workarea
        mov rbx, rax
        shr ebx, 16
        mov dword[WIN_Y], ebx
        call _ZL13GetSkinHeightv
        cmp ebx, eax
        jge cmm_LBB5_26
        call _ZL13GetSkinHeightv
        mov dword[WIN_Y], eax
cmm_LBB5_26:
        call cmm_workarea
        movzx eax, ax
        mov qword[rbp - 48], rax
        lea r12d, [rax - 27]
        mov r15d, dword[WIN_Y]
        push 13
        pop rbx
cmm_LBB5_27:
        cmp r15d, r12d
        jg cmm_LBB5_31
        call _ZL14GetScreenWidthv
        mov r15d, eax
        mov r14d, dword[WIN_Y]
        mov rdi, rbx
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        movzx ecx, ax
        cmp r15d, ecx
        jae cmm_LBB5_30
        mov ecx, eax
        shr ecx, 16
        cmp r14d, ecx
        jae cmm_LBB5_30
        movzx eax, ax
        imul rax, r14
        mov edx, r15d
        add rdx, rax
        mov esi, 167
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r15d, dword[WIN_Y]
        cmp eax, 3355443
        jne cmm_LBB5_31
        add r15d, 45
        mov dword[WIN_Y], r15d
        jmp cmm_LBB5_27
cmm_LBB5_30:
        mov r15d, dword[WIN_Y]
cmm_LBB5_31:
        lea eax, [r15 + 27]
        cmp eax, dword[rbp - 48]
        jg cmm_LBB5_100
        movsxd rsi, dword[WIN_SIZE_X]
        mov eax, esi
        sub eax, r13d
        push 2
        pop rcx
        cdq
        idiv ecx
        inc eax
        mov dword[TEXT_X], eax
        mov dword[TEXT_Y], 10
        imul rdx, rsi, 84
        xor r14d, r14d
        push 16
        pop rax
        lea rcx, [_ZL8cmm_bins]
cmm_LBB5_33:
        cmp rax, rdx
        jae cmm_LBB5_38
        cmp r14d, 22
        je cmm_LBB5_58
        inc r14d
        add rax, rax
        add rcx, 8
        jmp cmm_LBB5_33
cmm_LBB5_38:
        mov rbx, qword[rcx]
        test rbx, rbx
        je cmm_LBB5_52
        mov rax, qword[rbx]
        mov qword[rcx], rax
        jmp cmm_LBB5_40
cmm_LBB5_52:
        mov rcx, qword[_ZZL16cmm_try_allocatemE4used]
        lea r15, [rax + rcx]
        add r15, 16
        cmp r15, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB5_53
        lea rdx, [r15 + 65535]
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
        js cmm_LBB5_57
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rcx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB5_56
cmm_LBB5_53:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB5_56:
        lea rbx, [rax + rcx]
        add rbx, 16
        mov dword[rbx - 16], r14d
        mov qword[_ZZL16cmm_try_allocatemE4used], r15
        mov r15d, dword[WIN_Y]
        mov esi, dword[WIN_SIZE_X]
cmm_LBB5_40:
        mov qword[shadow_buf_24], rbx
        cmp r15d, 65507
        ja cmm_LBB5_100
        lea eax, [rsi - 65536]
        cmp eax, -65535
        jb cmm_LBB5_100
        mov r14d, dword[WIN_X]
        mov eax, 65535
        sub eax, esi
        cmp r14d, eax
        ja cmm_LBB5_100
        push 13
        pop rdi
        mov qword[rbp - 48], rsi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rcx, qword[rbp - 48]
        add ecx, r14d
        movzx edx, ax
        cmp ecx, edx
        ja cmm_LBB5_100
        lea ecx, [r15 + 28]
        shr eax, 16
        cmp ecx, eax
        ja cmm_LBB5_100
        xor r12d, r12d
        push 13
        pop rdi
        push 12
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rsi, qword[rbp - 48]
        test rax, rax
        jne cmm_LBB5_100
        mov qword[rbp - 64], r14
        push 1
        pop r14
cmm_LBB5_47:
        test r14d, r14d
        je cmm_LBB5_66
        cmp r12d, 27
        ja cmm_LBB5_66
        mov qword[rbp - 56], r12
        lea r14d, [r12 + r15]
        shl r14d, 16
        xor r13d, r13d
cmm_LBB5_50:
        mov r12d, esi
        sub r12d, r13d
        jbe cmm_LBB5_51
        mov eax, 1024
        cmp r12d, eax
        cmovae r12d, eax
        mov rax, qword[rbp - 64]
        lea ecx, [rax + r13]
        or ecx, r14d
        mov r8d, r12d
        or r8d, 65536
        push 13
        pop rdi
        mov rsi, rdi
        lea rdx, [rbp - 4160]
        call cmm_call
        lea ecx, [4*r12]
        cmp rax, rcx
        jne cmm_LBB5_60
        mov eax, r12d
        xor ecx, ecx
        mov rsi, qword[rbp - 48]
cmm_LBB5_63:
        cmp rax, rcx
        je cmm_LBB5_65
        mov edx, dword[rbp + 4*rcx - 4160]
        mov byte[rbx], dl
        mov byte[rbx + 1], dh
        shr edx, 16
        mov byte[rbx + 2], dl
        add rbx, 3
        inc rcx
        jmp cmm_LBB5_63
cmm_LBB5_65:
        add r12d, r13d
        mov r13d, r12d
        jmp cmm_LBB5_50
cmm_LBB5_51:
        push 1
        pop r14
        jmp cmm_LBB5_61
cmm_LBB5_60:
        xor r14d, r14d
        mov rsi, qword[rbp - 48]
cmm_LBB5_61:
        mov r12, qword[rbp - 56]
        inc r12d
        jmp cmm_LBB5_47
cmm_LBB5_57:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
cmm_LBB5_58:
        and qword[shadow_buf_24], 0
cmm_LBB5_100:
        add rsp, 4120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB5_66:
        push 13
        pop rdi
        push 14
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test r14d, r14d
        je cmm_LBB5_100
        mov rax, qword[shadow_buf_24]
        imul ecx, dword[WIN_SIZE_X], 81
        movsxd rcx, ecx
        add rcx, rax
        xor edx, edx
        lea rsi, [corners]
cmm_LBB5_68:
        cmp rdx, 3
        je cmm_LBB5_69
        mov dil, byte[rax + rdx]
        mov byte[rdx + rsi], dil
        mov dil, byte[rcx + rdx]
        mov byte[rdx + rsi + 3], dil
        inc rdx
        jmp cmm_LBB5_68
cmm_LBB5_69:
        cmp dword[frame_w], 0
        je cmm_LBB5_71
        push 13
        pop rdi
        push 99
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        mov r8, rdx
        call cmm_call
        test rax, rax
        jne cmm_LBB5_72
cmm_LBB5_71:
        mov byte[_ZL9cmm_layer], 1
cmm_LBB5_72:
        mov qword[rbp - 48], 0
        call cmm_ticks
        mov r15, rax
        lea r12, [_ZL11cmm_buttons]
        mov rbx, rax
cmm_LBB5_73:
        call cmm_ticks
        mov rcx, rax
        sub rcx, r15
        movsxd rdx, dword[delay]
        cmp rcx, rdx
        jae cmm_LBB5_98
        mov rcx, rbx
        sub rcx, rax
        mov r14d, 0
        cmovae r14, rcx
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB5_75
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB5_78
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB5_78:
        xor eax, eax
        cmp dword[_ZL9cmm_count], 0
        setne al
        lea rsi, [rax + rax + 2065]
        push 15
        pop rdi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB5_102
        mov r14, rax
        test r14b, 16
        jne cmm_LBB5_98
        mov r13b, 1
        bt r14d, 11
        jb cmm_LBB5_91
        test r14b, 2
        je cmm_LBB5_88
        push 3
        pop rdi
        call cmm_read_input
        bt rax, 40
        jb cmm_LBB5_83
cmm_LBB5_88:
        test r14b, 1
        je cmm_LBB5_90
        call cmm_box_event
        bt rax, 39
        jae cmm_LBB5_98
cmm_LBB5_90:
        xor r13d, r13d
        jmp cmm_LBB5_91
cmm_LBB5_75:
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
        mov r13b, 1
cmm_LBB5_91:
        call cmm_ticks
        cmp dword[rbp - 48], 5
        jg cmm_LBB5_96
        mov r14, rax
        cmp rax, rbx
        jae cmm_LBB5_93
cmm_LBB5_96:
        test r13b, r13b
        je cmm_LBB5_73
        jmp cmm_LBB5_97
cmm_LBB5_83:
        movsx ecx, ax
        sar eax, 16
        mov edx, dword[_ZL9cmm_count]
        imul rdx, rdx, 20
cmm_LBB5_84:
        test rdx, rdx
        je cmm_LBB5_88
        mov esi, ecx
        sub esi, dword[rdx + r12 - 20]
        cmp esi, dword[rdx + r12 - 12]
        jae cmm_LBB5_87
        mov esi, eax
        sub esi, dword[rdx + r12 - 16]
        cmp esi, dword[rdx + r12 - 8]
        jb cmm_LBB5_98
cmm_LBB5_87:
        add rdx, -20
        jmp cmm_LBB5_84
cmm_LBB5_93:
        mov rdi, qword[shadow_buf_24]
        mov esi, dword[WIN_SIZE_X]
        push 28
        pop rdx
        call _ZL11ShadowImagemiii
        test byte[rbp - 48], 1
        je cmm_LBB5_95
        lea rdi, [corners]
        push 2
        pop rsi
        push 1
        pop rdx
        call _ZL11ShadowImagemiii
cmm_LBB5_95:
        add r14, 5
        movsxd rbx, dword[delay]
        add rbx, r15
        mov rax, qword[rbp - 48]
        cmp eax, 5
        lea eax, [rax + 1]
        cmovne rbx, r14
        mov qword[rbp - 48], rax
cmm_LBB5_97:
        call _Z14DrawBackgroundv
        jmp cmm_LBB5_73
cmm_LBB5_98:
        mov rax, qword[shadow_buf_24]
        test rax, rax
        je cmm_LBB5_100
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
        jmp cmm_LBB5_100
cmm_LBB5_102:
        call _ZL11ExitProcessv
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
_ZL13GetSkinHeightv:
        push rbp
        mov rbp, rsp
        call cmm_workarea
        shr rax, 32
        pop rbp
        ret
_ZL11ShadowImagemiii:
        test rdi, rdi
        sete al
        lea ecx, [rsi - 65536]
        cmp ecx, -65535
        setb cl
        or cl, al
        jne cmm_LBB8_5
        push rbp
        mov rbp, rsp
        imul esi, edx
        lea ecx, [rsi + 2*rsi]
        mov si, 10
        xor r8d, r8d
cmm_LBB8_2:
        cmp rcx, r8
        je cmm_LBB8_4
        movzx eax, byte[rdi + r8]
        lea eax, [rax + 8*rax]
        xor edx, edx
        div si
        mov byte[rdi + r8], al
        inc r8
        jmp cmm_LBB8_2
cmm_LBB8_4:
        pop rbp
cmm_LBB8_5:
        ret
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_L_str:
        db 84,104,105,115,32,112,114,111,103,114,97,109,32,115,104,111,119,115,32,110,111,116,105,99,101,115,46,32,79,112,101,110,32,105,116,32,119,105,116,104,32,112,97,114,97,109,115,46,0
cmm_L_str_1:
        db 1 dup 0
align 16
cmm_initial:
        align 4
        WIN_SIZE_X = cmm_rw + ($ - cmm_initial)
        dd 256
        align 4
        delay = cmm_rw + ($ - cmm_initial)
        dd 400
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 4
WIN_X:
        dd 0
        align 4
WIN_Y:
        dd 0
        align 4
TEXT_X:
        dd 0
        align 4
TEXT_Y:
        dd 0
        align 8
shadow_buf_24:
        dq 0
corners:
        rb 6
        align 16
_ZL5param:
        rb 4096
        align 4
_ZL8cmm_left:
        rb 4
        align 4
_ZL7cmm_top:
        rb 4
        align 4
_ZL9cmm_layer:
        rb 1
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
_ZZL16WaitEventTimeoutlE7started:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
