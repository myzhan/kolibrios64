; Generated native x86-64 assembly.
exif_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 200
        mov rbx, rdi
        call clear
        cmp byte[rbx], 0
        je exif_LBB0_2
        mov rdi, rbx
        call open_photo
exif_LBB0_2:
        lea r15, [frame]
        push 64
        pop r13
exif_LBB0_3:
        push 13
        pop rdi
        push 120
        pop rsi
        lea rdx, [rbp - 112]
        push 40
        pop rcx
        xor r8d, r8d
        call native_call
        cmp rax, 40
        jne exif_LBB0_40
        mov r8d, dword[rbp - 92]
        xor edi, edi
        xor esi, esi
        mov edx, 590
        mov ecx, 516
        call box
        mov r12d, dword[page]
        add r12, 3
        lea r13, [toolbar]
        xor r14d, r14d
exif_LBB0_5:
        cmp r14, 7
        je exif_LBB0_13
        lea rax, [button_x]
        movzx ebx, byte[r14 + rax]
        xor eax, eax
        cmp r14, r12
        sete al
        mov r8d, dword[rbp + 8*rax - 88]
        mov edi, ebx
        push 5
        pop rsi
        push 20
        pop rcx
        mov edx, ecx
        call box
        lea rax, [r15 + 4*rbx]
        add rax, 16528
        mov rcx, r13
        xor edx, edx
exif_LBB0_7:
        cmp rdx, 16
        je exif_LBB0_12
        xor esi, esi
exif_LBB0_9:
        cmp rsi, 16
        je exif_LBB0_11
        mov edi, dword[rcx + 4*rsi]
        mov dword[rax + 4*rsi], edi
        inc rsi
        jmp exif_LBB0_9
exif_LBB0_11:
        inc rdx
        add rcx, 64
        add rax, 2360
        jmp exif_LBB0_7
exif_LBB0_12:
        inc r14
        add r13, 1024
        jmp exif_LBB0_5
exif_LBB0_13:
        push 5
        pop rdi
        push 31
        pop rsi
        mov edx, 570
        mov ecx, 480
        mov r8d, 16777168
        call box
        mov edx, dword[rbp - 80]
        mov rcx, qword[status]
        test rcx, rcx
        lea rax, [exif_L_str_16]
        cmove rcx, rax
        mov edi, 188
        push 11
        pop rsi
        call text
        cmp qword[photo], 0
        je exif_LBB0_21
        cmp qword[data], 0
        lea r12, [data]
        je exif_LBB0_22
        cmp dword[page], 3
        jne exif_LBB0_24
        xor r14d, r14d
        push 34
        pop rbx
exif_LBB0_17:
        cmp r14, 12
        je exif_LBB0_28
        lea rax, [preview.ids]
        mov edx, dword[r14 + rax]
        lea rdi, [rbp - 72]
        mov rsi, r12
        call find
        cmp qword[rbp - 72], 0
        je exif_LBB0_20
        movups xmm0, dqword[rbp - 72]
        movups xmm1, dqword[rbp - 56]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea r13, [rbp - 200]
        mov rdi, r13
        xor esi, esi
        call describe
        push 8
        pop rdi
        mov esi, ebx
        mov edx, 176
        mov rcx, r13
        call text
exif_LBB0_20:
        add ebx, 10
        add r14, 4
        jmp exif_LBB0_17
exif_LBB0_21:
        push 8
        pop rdi
        push 34
        pop rsi
        mov edx, 45056
        lea rcx, [exif_L_str_17]
        jmp exif_LBB0_23
exif_LBB0_22:
        push 8
        pop rdi
        push 34
        pop rsi
        mov edx, 45056
        lea rcx, [exif_L_str_18]
exif_LBB0_23:
        call text
        push 64
        pop r13
        jmp exif_LBB0_39
exif_LBB0_24:
        xor eax, eax
        sub eax, dword[top]
        mov dword[rbp - 200], eax
        mov rdi, r12
        mov esi, 176
        lea rbx, [rbp - 200]
        mov rdx, rbx
        call draw_directory
        mov eax, dword[page]
        cmp eax, 2
        push 32
        pop r14
        mov rdi, r14
        mov ecx, 128
        cmove rdi, rcx
        cmp eax, 1
        push 64
        pop r13
        cmove rdi, r13
        add rdi, r12
        mov esi, 11534336
        mov rdx, rbx
        call draw_directory
        mov eax, dword[page]
        test eax, eax
        jne exif_LBB0_26
        lea rdi, [data+96]
        mov esi, 11534336
        lea rdx, [rbp - 200]
        call draw_directory
        mov eax, dword[page]
exif_LBB0_26:
        cmp eax, 2
        mov edx, 128
        cmove r14, rdx
        cmp eax, 1
        cmove r14, r13
        cmp dword[r14 + r12 + 20], 0
        sete cl
        mov eax, dword[rbp - 200]
        cmp eax, 47
        setb dl
        and dl, cl
        cmp dl, 1
        jne exif_LBB0_39
        imul esi, eax, 10
        add esi, 34
        push 8
        pop rdi
        mov edx, 45056
        lea rcx, [exif_L_str_19]
        jmp exif_LBB0_38
exif_LBB0_28:
        cmp qword[thumb+8], 0
        push 64
        pop r13
        push 8
        pop rdi
        push 74
        pop rsi
        mov edx, 45056
        je exif_LBB0_37
        lea rcx, [exif_L_str_21]
        call text
        mov edi, dword[thumb+16]
        xor r8d, r8d
        mov eax, 418
        mov ecx, 560
        mov r9d, dword[thumb+20]
        mov edx, edi
exif_LBB0_30:
        mov r10d, edx
        cmp edi, ecx
        seta dl
        cmp r9d, eax
        seta sil
        or sil, dl
        inc r8d
        add eax, 418
        add ecx, 560
        lea edx, [r10 + rdi]
        test sil, sil
        jne exif_LBB0_30
        xor r11d, r11d
        mov rbx, qword[thumb+8]
        xor ecx, ecx
exif_LBB0_32:
        cmp ecx, r9d
        jae exif_LBB0_39
        xor esi, esi
exif_LBB0_34:
        cmp esi, edi
        jae exif_LBB0_36
        lea eax, [r11 + rsi]
        mov r14d, dword[rbx + 4*rax]
        mov eax, ecx
        xor edx, edx
        div r8d
        imul r12d, eax, 590
        mov eax, esi
        xor edx, edx
        div r8d
        add eax, r12d
        add eax, 50748
        mov dword[r15 + 4*rax], r14d
        add esi, r8d
        jmp exif_LBB0_34
exif_LBB0_36:
        add ecx, r8d
        add r11d, r10d
        jmp exif_LBB0_32
exif_LBB0_37:
        lea rcx, [exif_L_str_20]
exif_LBB0_38:
        call text
exif_LBB0_39:
        mov edi, 590
        mov esi, 516
        call present
exif_LBB0_40:
        mov esi, 2059
        push 15
        pop rdi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js exif_LBB0_79
        mov r12, rax
        test r12b, 1
        jne exif_LBB0_51
exif_LBB0_42:
        test r12b, 2
        je exif_LBB0_49
        call click_event
        lea ecx, [rax - 327680]
        cmp ecx, 1310719
        ja exif_LBB0_49
        movzx r14d, ax
        xor ebx, ebx
exif_LBB0_45:
        cmp rbx, 7
        je exif_LBB0_49
        lea rax, [button_x]
        movzx eax, byte[rbx + rax]
        cmp r14d, eax
        setae cl
        add eax, 20
        cmp r14d, eax
        setb al
        and al, cl
        cmp al, 1
        jne exif_LBB0_48
        mov edi, ebx
        call action
exif_LBB0_48:
        inc rbx
        jmp exif_LBB0_45
exif_LBB0_49:
        test r12b, 8
        jne exif_LBB0_64
        mov eax, dword[top]
        jmp exif_LBB0_65
exif_LBB0_51:
        call key_event
        mov ebx, eax
        sar ebx, 8
        cmp ebx, 1
        je exif_LBB0_79
        lea eax, [rbx - 2]
        cmp eax, 3
        ja exif_LBB0_54
        lea edi, [rbx + 1]
        call action
exif_LBB0_54:
        cmp ebx, 24
        je exif_LBB0_73
        cmp ebx, 31
        je exif_LBB0_78
        cmp ebx, 337
        je exif_LBB0_77
        cmp ebx, 327
        je exif_LBB0_70
        cmp ebx, 328
        je exif_LBB0_72
        cmp ebx, 329
        je exif_LBB0_76
        cmp ebx, 335
        je exif_LBB0_75
        cmp ebx, 336
        je exif_LBB0_71
        cmp ebx, 49
        jne exif_LBB0_42
        and qword[status], 0
        call clear
        jmp exif_LBB0_42
exif_LBB0_64:
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        imul eax, eax, -3
        add eax, dword[top]
        mov dword[top], eax
exif_LBB0_65:
        lea rsi, [data]
        mov edi, 128
        push 32
        pop rdx
        mov ecx, dword[page]
        cmp ecx, 2
        cmove rdx, rdi
        cmp ecx, 1
        cmove rdx, r13
        mov edx, dword[rdx + rsi + 20]
        xor esi, esi
        test ecx, ecx
        jne exif_LBB0_67
        mov esi, dword[data+116]
exif_LBB0_67:
        mov ecx, dword[data+20]
        add ecx, edx
        cmp edx, 1
        adc ecx, esi
        add ecx, -47
        cmp eax, ecx
        cmovl ecx, eax
        jg exif_LBB0_69
        test ecx, ecx
        jns exif_LBB0_3
exif_LBB0_69:
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        mov dword[top], ecx
        jmp exif_LBB0_3
exif_LBB0_70:
        and dword[top], 0
        jmp exif_LBB0_42
exif_LBB0_71:
        inc dword[top]
        jmp exif_LBB0_42
exif_LBB0_72:
        dec dword[top]
        jmp exif_LBB0_42
exif_LBB0_73:
        push 1
        jmp exif_LBB0_74
exif_LBB0_75:
        mov dword[top], 65536
        jmp exif_LBB0_42
exif_LBB0_76:
        add dword[top], -47
        jmp exif_LBB0_42
exif_LBB0_77:
        add dword[top], 47
        jmp exif_LBB0_42
exif_LBB0_78:
        push 2
exif_LBB0_74:
        pop rdi
        call action
        jmp exif_LBB0_42
exif_LBB0_79:
        add rsp, 200
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
clear:
        push rbp
        mov rbp, rsp
        mov rdx, qword[photo]
        test rdx, rdx
        je exif_LBB1_2
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
exif_LBB1_2:
        cmp qword[thumb+8], 0
        je exif_LBB1_4
        xor edi, edi
        call k64_image_resize
exif_LBB1_4:
        xorps xmm0, xmm0
        movups dqword[thumb+16], xmm0
        movups dqword[thumb], xmm0
        and qword[thumb+32], 0
        movups dqword[photo], xmm0
        lea rdi, [data]
        mov ecx, 208
        xor eax, eax
        rep stosb
        and dword[page], 0
        and dword[top], 0
        and qword[status], 0
        lea rdi, [exif_L_str]
        pop rbp
        jmp caption
open_photo:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 312
        mov rbx, rdi
        lea rsi, [rbp - 136]
        and qword[rsi], 0
        call load_photo
        test rax, rax
        je exif_LBB2_20
        mov r14, rax
        mov r12, qword[rbp - 136]
        mov rax, r12
        shr rax, 32
        jne exif_LBB2_19
        mov r15d, r12d
        lea rdi, [rbp - 344]
        mov ecx, 208
        xor eax, eax
        rep stosb
        lea rdx, [exif_L_str_3]
        push 2
        pop r13
        mov rdi, r14
        mov rsi, r15
        mov ecx, r13d
        call starts
        test eax, eax
        je exif_LBB2_19
        mov qword[rbp - 128], rbx
        lea edi, [r12 - 9]
        lea r9d, [r12 - 3]
        lea esi, [r12 - 1]
        lea rdx, [exif_L_str_4]
        push 6
        pop rcx
exif_LBB2_4:
        cmp r13d, r12d
        jae exif_LBB2_46
        mov ebx, r13d
        cmp byte[r14 + rbx], -1
        jne exif_LBB2_46
exif_LBB2_6:
        cmp r15, rbx
        je exif_LBB2_46
        cmp byte[r14 + rbx], -1
        jne exif_LBB2_9
        inc rbx
        jmp exif_LBB2_6
exif_LBB2_9:
        mov eax, ebx
        mov al, byte[r14 + rax]
        lea r10d, [rax + 39]
        cmp r10b, 2
        jb exif_LBB2_46
        lea r13, [rbx + 1]
        cmp al, 1
        setne r11b
        mov r10d, eax
        and r10b, -8
        cmp r10b, -48
        setne r10b
        test r11b, r10b
        je exif_LBB2_4
        mov r11, rsi
        sub r11, rbx
        cmp r11d, 2
        jb exif_LBB2_46
        mov r10d, r13d
        movzx r13d, byte[r14 + r10]
        shl r13d, 8
        movzx r10d, byte[r14 + r10 + 1]
        lea r8d, [r10 + r13]
        cmp r8d, 2
        jb exif_LBB2_46
        cmp r8d, r11d
        ja exif_LBB2_46
        cmp al, -31
        jne exif_LBB2_18
        cmp r8d, 16
        jb exif_LBB2_18
        mov qword[rbp - 48], rdi
        lea edi, [rbx + 3]
        mov qword[rbp - 112], rsi
        lea esi, [r8 - 2]
        cmp edi, r12d
        seta al
        mov qword[rbp - 104], r10
        mov r10d, r9d
        sub r10d, ebx
        cmp esi, r10d
        seta r10b
        or r10b, al
        add rdi, r14
        test r10b, r10b
        mov eax, 0
        cmovne rdi, rax
        cmovne rsi, rax
        mov qword[rbp - 56], r9
        mov qword[rbp - 120], r8
        call starts
        mov r11, qword[rbp - 120]
        mov r10, qword[rbp - 104]
        push 6
        pop rcx
        lea rdx, [exif_L_str_4]
        mov rsi, qword[rbp - 112]
        mov r9, qword[rbp - 56]
        mov rdi, qword[rbp - 48]
        test eax, eax
        je exif_LBB2_18
        lea esi, [rbx + 9]
        add r11d, -8
        cmp esi, r12d
        seta al
        mov ecx, edi
        sub ecx, ebx
        cmp r11d, ecx
        seta cl
        or cl, al
        add rsi, r14
        test cl, cl
        mov eax, 0
        cmovne rsi, rax
        cmovne r11, rax
        lea rdi, [rbp - 344]
        mov rdx, r11
        xor ecx, ecx
        call tiff
        mov r10, qword[rbp - 104]
        push 6
        pop rcx
        lea rdx, [exif_L_str_4]
        mov rsi, qword[rbp - 112]
        mov r9, qword[rbp - 56]
        mov rdi, qword[rbp - 48]
        mov rax, qword[rbp - 344]
        test rax, rax
        jne exif_LBB2_23
exif_LBB2_18:
        add r13d, r10d
        add r13d, ebx
        inc r13d
        jmp exif_LBB2_4
exif_LBB2_19:
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rax, [exif_L_str_2]
        jmp exif_LBB2_21
exif_LBB2_20:
        lea rax, [exif_L_str_1]
exif_LBB2_21:
        mov qword[status], rax
exif_LBB2_22:
        add rsp, 312
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
exif_LBB2_23:
        mov qword[rbp - 56], rax
        lea rbx, [rbp - 312]
        lea r13, [rbp - 96]
        lea r12, [rbp - 344]
        push 1
        pop rcx
        mov rdi, r13
        mov rsi, r12
        mov edx, 34665
        call child
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[r12 + 48], xmm1
        movups dqword[r12 + 32], xmm0
        push 3
        pop rcx
        mov rdi, r13
        mov rsi, r12
        mov edx, 34853
        call child
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[r12 + 80], xmm1
        movups dqword[r12 + 64], xmm0
        push 2
        pop rcx
        mov rdi, r13
        mov rsi, rbx
        mov edx, 40965
        call child
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[r12 + 112], xmm1
        movups dqword[r12 + 96], xmm0
        lea rbx, [rbp - 216]
        mov rdi, r13
        mov rsi, r12
        mov edx, 271
        call find
        mov r12, qword[r13]
        mov rax, qword[r13 + 8]
        mov qword[rbp - 48], rax
        mov rdi, r13
        lea rsi, [rbp - 312]
        mov edx, 37500
        call find
        mov r13, qword[r13]
        test r13, r13
        je exif_LBB2_28
        mov rbx, qword[rbp - 88]
        lea rdx, [exif_L_str_7]
        push 3
        pop rcx
        mov rdi, r12
        mov rsi, qword[rbp - 48]
        call starts
        test eax, eax
        jne exif_LBB2_26
        lea rdx, [exif_L_str_8]
        push 3
        pop rcx
        mov rdi, r12
        mov rsi, qword[rbp - 48]
        call starts
        test eax, eax
        je exif_LBB2_32
exif_LBB2_26:
        lea rdx, [exif_L_str_9]
        push 7
        pop rcx
        mov rdi, r13
        mov rsi, rbx
        call starts
        cmp ebx, 10
        setae cl
        and cl, al
        cmp cl, 1
        jne exif_LBB2_29
        lea edx, [rbx - 10]
        mov rax, -4294967296
        and rax, rbx
        add r13, 10
        or rdx, rax
        lea rdi, [rbp - 96]
        push 4
        pop rcx
        mov rsi, r13
        call tiff
        jmp exif_LBB2_42
exif_LBB2_28:
        xorps xmm0, xmm0
        movaps dqword[rbp - 80], xmm0
        movaps dqword[rbp - 96], xmm0
        jmp exif_LBB2_43
exif_LBB2_29:
        lea rdx, [exif_L_str_10]
        push 6
        pop rcx
        mov rdi, r13
        mov rsi, rbx
        call starts
        lea rdi, [rbp - 96]
        test eax, eax
        je exif_LBB2_31
        push 8
        pop rcx
        push 4
        jmp exif_LBB2_34
exif_LBB2_31:
        push 4
        jmp exif_LBB2_39
exif_LBB2_32:
        lea rdx, [exif_L_str_11]
        push 4
        pop rcx
        mov rdi, r12
        mov rsi, qword[rbp - 48]
        call starts
        test eax, eax
        je exif_LBB2_36
        lea rdx, [exif_L_str_12]
        push 9
        pop rcx
        mov rdi, r13
        mov rsi, rbx
        call starts
        test eax, eax
        push 12
        pop rcx
        cmove ecx, eax
        lea rdi, [rbp - 96]
        push 5
exif_LBB2_34:
        pop r8
        mov rsi, r13
        mov rdx, rbx
        jmp exif_LBB2_41
exif_LBB2_36:
        lea rdx, [exif_L_str_13]
        push 4
        pop rcx
        mov rdi, r12
        mov rsi, qword[rbp - 48]
        call starts
        test eax, eax
        jne exif_LBB2_38
        lea rdx, [exif_L_str_14]
        push 4
        pop rcx
        mov rdi, r12
        mov rsi, qword[rbp - 48]
        call starts
        test eax, eax
        je exif_LBB2_49
exif_LBB2_38:
        lea rdi, [rbp - 96]
        push 7
exif_LBB2_39:
        pop r8
        mov rsi, r13
        mov rdx, rbx
        xor ecx, ecx
exif_LBB2_41:
        call directory
exif_LBB2_42:
        lea rbx, [rbp - 216]
exif_LBB2_43:
        lea r13, [rbp - 96]
        movaps xmm0, dqword[r13]
        movaps xmm1, dqword[r13 + 16]
        movups dqword[rbx + 16], xmm1
        movups dqword[rbx], xmm0
        lea r12, [rbp - 184]
        push 17
        pop rdx
        mov rdi, r13
        mov rsi, rbx
        xor ecx, ecx
        call child
        movups xmm0, dqword[r13]
        movups xmm1, dqword[r13 + 16]
        movups dqword[r12 + 16], xmm1
        movups dqword[r12], xmm0
        mov rdi, r12
        call thumbnail
        mov qword[r12 + 32], rax
        mov qword[r12 + 40], rdx
        test rax, rax
        jne exif_LBB2_46
        mov ecx, dword[rbp - 320]
        test ecx, ecx
        je exif_LBB2_46
        mov rsi, qword[rbp - 344]
        mov rdx, qword[rbp - 336]
        mov rdi, r12
        xor r8d, r8d
        call directory
        mov rdi, r12
        call thumbnail
        mov qword[rbp - 152], rax
        mov qword[rbp - 144], rdx
exif_LBB2_46:
        call clear
        mov qword[photo], r14
        mov qword[photo+8], r15
        lea rdi, [data]
        lea rsi, [rbp - 344]
        mov ecx, 208
        rep movsb
        mov rdi, qword[rbp - 128]
        call caption
        mov rdx, qword[data+192]
        test rdx, rdx
        je exif_LBB2_22
        mov esi, dword[data+200]
        lea rcx, [thumb]
        push -1
        pop rdi
        mov r8d, 4096
        mov r9d, 234080
        call k64_jpeg_preview
        test eax, eax
        je exif_LBB2_22
        xorps xmm0, xmm0
        movups dqword[thumb+16], xmm0
        movups dqword[thumb], xmm0
        and qword[thumb+32], 0
        xor edi, edi
        call k64_image_resize
        jmp exif_LBB2_22
exif_LBB2_49:
        lea rdx, [exif_L_str_15]
        push 4
        pop rcx
        mov rdi, r12
        mov rsi, qword[rbp - 48]
        call starts
        test eax, eax
        je exif_LBB2_51
        mov eax, dword[rbp - 332]
        shl rax, 32
        mov rsi, qword[rbp - 56]
        sub r13d, esi
        add ebx, r13d
        or rbx, rax
        lea rdi, [rbp - 96]
        push 6
        pop r8
        mov rdx, rbx
        mov ecx, r13d
        jmp exif_LBB2_41
exif_LBB2_51:
        xorps xmm0, xmm0
        movaps dqword[rbp - 80], xmm0
        movaps dqword[rbp - 96], xmm0
        jmp exif_LBB2_42
action:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        and qword[status], 0
        test edi, edi
        je exif_LBB3_11
        mov ebx, edi
        cmp edi, 2
        ja exif_LBB3_8
        jne exif_LBB3_5
        cmp qword[photo], 0
        jne exif_LBB3_5
        lea rax, [exif_L_str_30]
        mov qword[status], rax
        jmp exif_LBB3_10
exif_LBB3_11:
        add rsp, 8
        pop rbx
        pop rbp
        jmp clear
exif_LBB3_8:
        jle exif_LBB3_10
        and dword[top], 0
        add ebx, -3
        mov dword[page], ebx
        jmp exif_LBB3_10
exif_LBB3_5:
        xor edi, edi
        cmp ebx, 2
        sete dil
        call choose_photo
        test rax, rax
        je exif_LBB3_10
        cmp ebx, 1
        jne exif_LBB3_7
        mov rdi, rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp open_photo
exif_LBB3_7:
        mov rcx, qword[photo]
        mov r8d, dword[photo+8]
        push 11
        pop rdi
        xor esi, esi
        mov rdx, rax
        call native_call
        test rax, rax
        lea rax, [exif_L_str_32]
        lea rcx, [exif_L_str_31]
        cmove rcx, rax
        mov qword[status], rcx
exif_LBB3_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
caption:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        lea rax, [rdi + 1]
exif_LBB4_1:
        movzx ecx, byte[rax - 1]
        cmp ecx, 47
        je exif_LBB4_7
        test ecx, ecx
        je exif_LBB4_3
        jmp exif_LBB4_8
exif_LBB4_7:
        mov rdx, rax
exif_LBB4_8:
        inc rax
        jmp exif_LBB4_1
exif_LBB4_3:
        xor eax, eax
exif_LBB4_4:
        lea rcx, [rax + 1]
        cmp byte[rdx + rax], 0
        je exif_LBB4_6
        cmp rax, 40
        mov rax, rcx
        jb exif_LBB4_4
exif_LBB4_6:
        dec rcx
        push 13
        pop rdi
        push 35
        pop rsi
        xor r8d, r8d
        pop rbp
        jmp native_call
starts:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp ecx, esi
        ja exif_LBB5_5
        mov ecx, ecx
        xor eax, eax
exif_LBB5_2:
        mov rsi, rax
        cmp rcx, rax
        je exif_LBB5_4
        mov r8b, byte[rdi + rsi]
        lea rax, [rsi + 1]
        cmp r8b, byte[rdx + rsi]
        je exif_LBB5_2
exif_LBB5_4:
        xor eax, eax
        cmp rsi, rcx
        setae al
exif_LBB5_5:
        pop rbp
        ret
slice:
        push rbp
        mov rbp, rsp
        mov r8, -4294967296
        and r8, rsi
        test rdi, rdi
        sete al
        sub esi, edx
        setb r9b
        or r9b, al
        cmp ecx, esi
        seta sil
        or sil, r9b
        mov eax, edx
        add rax, rdi
        mov edx, ecx
        or rdx, r8
        xor ecx, ecx
        test sil, sil
        cmovne rax, rcx
        cmovne rdx, rcx
        pop rbp
        ret
tiff:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12, rdx
        mov rbx, rdi
        test r12d, -8
        je exif_LBB7_3
        mov r14d, ecx
        mov r15, rsi
        lea rdx, [exif_L_str_5]
        push 2
        pop rcx
        mov rdi, rsi
        mov rsi, r12
        call starts
        test eax, eax
        jne exif_LBB7_5
        lea rdx, [exif_L_str_6]
        push 2
        pop rcx
        mov rdi, r15
        mov rsi, r12
        call starts
        test eax, eax
        je exif_LBB7_3
exif_LBB7_5:
        mov r13b, byte[r15]
        xor esi, esi
        cmp r13b, 77
        sete sil
        lea rdi, [r15 + 4]
        call u32
        cmp r13b, 77
        jne exif_LBB7_7
        movzx ecx, word[r15 + 2]
        rol cx, 8
        movzx ecx, cx
        jmp exif_LBB7_8
exif_LBB7_7:
        movzx ecx, word[r15 + 2]
exif_LBB7_8:
        cmp ecx, 42
        setne cl
        cmp eax, 8
        setb dl
        or dl, cl
        cmp dl, 1
        jne exif_LBB7_9
exif_LBB7_3:
        xorps xmm0, xmm0
        movups dqword[rbx + 16], xmm0
        movups dqword[rbx], xmm0
        jmp exif_LBB7_4
exif_LBB7_9:
        mov ecx, r12d
        xor edx, edx
        cmp r13b, 77
        sete dl
        shl rdx, 32
        or rdx, rcx
        mov rdi, rbx
        mov rsi, r15
        mov ecx, eax
        mov r8d, r14d
        call directory
exif_LBB7_4:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
child:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, ecx
        mov r15, rsi
        mov rbx, rdi
        mov rdi, rsi
        mov esi, edx
        call number
        test eax, eax
        je exif_LBB8_2
        mov rsi, qword[r15]
        mov rdx, qword[r15 + 8]
        mov rdi, rbx
        mov ecx, eax
        mov r8d, r14d
        call directory
        jmp exif_LBB8_3
exif_LBB8_2:
        xorps xmm0, xmm0
        movups dqword[rbx + 16], xmm0
        movups dqword[rbx], xmm0
exif_LBB8_3:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
thumbnail:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        mov esi, 513
        call number
        mov r14d, eax
        mov rdi, rbx
        mov esi, 514
        call number
        mov rdi, qword[rbx]
        mov rsi, qword[rbx + 8]
        mov edx, r14d
        mov ecx, eax
        call slice
        mov rbx, rax
        mov r14, rdx
        lea rdx, [exif_L_str_3]
        push 2
        pop rcx
        mov rdi, rax
        mov rsi, r14
        call starts
        xor ecx, ecx
        test eax, eax
        cmove rbx, rcx
        cmove r14, rcx
        mov rax, rbx
        mov rdx, r14
        pop rbx
        pop r14
        pop rbp
        ret
directory:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r13d, r8d
        mov r14d, ecx
        mov r15, rdx
        mov r12, rsi
        mov rbx, rdi
        push 2
        pop rcx
        mov rdi, rsi
        mov rsi, rdx
        mov edx, r14d
        call slice
        test rax, rax
        je exif_LBB10_1
        mov rsi, r15
        shr rsi, 32
        jne exif_LBB10_4
        movzx edi, word[rax]
        jmp exif_LBB10_6
exif_LBB10_4:
        movzx eax, word[rax]
        rol ax, 8
        movzx edi, ax
exif_LBB10_6:
        mov eax, r15d
        sub eax, r14d
        add eax, -2
        push 12
        pop rcx
        xor edx, edx
        div ecx
        cmp edi, eax
        jbe exif_LBB10_7
exif_LBB10_1:
        xorps xmm0, xmm0
        movups dqword[rbx + 16], xmm0
        movups dqword[rbx], xmm0
        jmp exif_LBB10_2
exif_LBB10_7:
        mov qword[rbp - 56], rsi
        mov dword[rbp - 44], r13d
        imul eax, edi, 12
        mov r13d, r14d
        add r13d, 2
        lea edx, [rax + r14]
        add edx, 2
        push 4
        pop rcx
        mov r14d, edi
        mov rdi, r12
        mov rsi, r15
        call slice
        xor ecx, ecx
        mov qword[rbx], r12
        mov qword[rbx + 8], r15
        mov dword[rbx + 16], r13d
        mov dword[rbx + 20], r14d
        test rax, rax
        je exif_LBB10_9
        mov rdi, rax
        mov rsi, qword[rbp - 56]
        call u32
        mov ecx, eax
exif_LBB10_9:
        mov dword[rbx + 24], ecx
        mov eax, dword[rbp - 44]
        mov dword[rbx + 28], eax
exif_LBB10_2:
        mov rax, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
u32:
        push rbp
        mov rbp, rsp
        test esi, esi
        je exif_LBB11_2
        movzx eax, word[rdi]
        movzx edx, word[rdi + 2]
        rol ax, 8
        movzx ecx, ax
        rol dx, 8
        movzx eax, dx
        jmp exif_LBB11_3
exif_LBB11_2:
        movzx ecx, word[rdi]
        movzx eax, word[rdi + 2]
exif_LBB11_3:
        mov edx, ecx
        shl edx, 16
        or edx, eax
        shl eax, 16
        or eax, ecx
        test esi, esi
        cmovne eax, edx
        pop rbp
        ret
number:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        mov edx, esi
        mov rsi, rdi
        lea rbx, [rbp - 40]
        mov rdi, rbx
        call find
        mov rdi, qword[rbx]
        xor eax, eax
        test rdi, rdi
        je exif_LBB12_9
        cmp dword[rbp - 16], 1
        jne exif_LBB12_9
        mov ecx, dword[rbp - 20]
        cmp ecx, 13
        je exif_LBB12_7
        cmp ecx, 4
        je exif_LBB12_7
        cmp ecx, 3
        jne exif_LBB12_9
        cmp dword[rbp - 28], 0
        je exif_LBB12_8
        movzx eax, word[rdi]
        rol ax, 8
        movzx eax, ax
        jmp exif_LBB12_9
exif_LBB12_7:
        mov esi, dword[rbp - 28]
        add rsp, 40
        pop rbx
        pop rbp
        jmp u32
exif_LBB12_8:
        movzx eax, word[rdi]
exif_LBB12_9:
        add rsp, 40
        pop rbx
        pop rbp
        ret
find:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, edx
        mov r15, rsi
        mov rbx, rdi
        mov r13d, dword[rsi + 20]
        xor r12d, r12d
exif_LBB13_1:
        cmp r13d, r12d
        je exif_LBB13_3
        mov rdi, rbx
        mov rsi, r15
        mov edx, r12d
        call entry
        inc r12d
        cmp dword[rbx + 16], r14d
        jne exif_LBB13_1
        jmp exif_LBB13_4
exif_LBB13_3:
        xorps xmm0, xmm0
        movups dqword[rbx + 16], xmm0
        movups dqword[rbx], xmm0
exif_LBB13_4:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        cmp edx, dword[rsi + 20]
        jae exif_LBB14_1
        mov r14, rsi
        imul ecx, edx, 12
        add ecx, dword[rsi + 16]
        mov rax, qword[rsi]
        mov qword[rbp - 56], rax
        lea r15, [rcx + rax]
        mov r12d, dword[rsi + 12]
        test r12d, r12d
        mov qword[rbp - 48], rcx
        je exif_LBB14_4
        movzx eax, word[r15 + 2]
        rol ax, 8
        movzx r13d, ax
        jmp exif_LBB14_5
exif_LBB14_1:
        xorps xmm0, xmm0
        movups dqword[rbx + 16], xmm0
        movups dqword[rbx], xmm0
exif_LBB14_15:
        mov rax, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
exif_LBB14_4:
        movzx r13d, word[r15 + 2]
exif_LBB14_5:
        lea rdi, [r15 + 4]
        mov esi, r12d
        call u32
        mov esi, r12d
        mov r12d, eax
        xorps xmm0, xmm0
        movups dqword[rbx], xmm0
        test esi, esi
        je exif_LBB14_7
        movzx eax, word[r15]
        rol ax, 8
        movzx eax, ax
        jmp exif_LBB14_8
exif_LBB14_7:
        movzx eax, word[r15]
exif_LBB14_8:
        mov dword[rbx + 16], eax
        mov dword[rbx + 20], r13d
        mov dword[rbx + 24], r12d
        and dword[rbx + 28], 0
        lea eax, [r13 - 1]
        cmp eax, 12
        ja exif_LBB14_15
        test r12d, r12d
        je exif_LBB14_15
        mov ecx, r13d
        mov eax, dword[r14 + 8]
        lea rdx, [entry.size]
        movzx ecx, byte[rcx + rdx]
        xor edx, edx
        div ecx
        cmp r12d, eax
        ja exif_LBB14_15
        imul r12d, ecx
        cmp r12d, 5
        jb exif_LBB14_13
        add r15, 8
        mov rdi, r15
        call u32
        mov edx, eax
        jmp exif_LBB14_14
exif_LBB14_13:
        mov rdx, qword[rbp - 48]
        add edx, 8
exif_LBB14_14:
        mov rsi, qword[r14 + 8]
        mov rdi, qword[rbp - 56]
        mov ecx, r12d
        call slice
        mov qword[rbx], rax
        mov qword[rbx + 8], rdx
        jmp exif_LBB14_15
box:
        push rbp
        mov rbp, rsp
        mov esi, esi
        mov edi, edi
        mov eax, ecx
        mov ecx, edx
        imul rdx, rsi, 2360
        lea rsi, [rdx + 4*rdi]
        lea rdx, [frame]
        add rdx, rsi
        xor esi, esi
exif_LBB15_1:
        cmp rsi, rax
        je exif_LBB15_6
        xor edi, edi
exif_LBB15_3:
        cmp rcx, rdi
        je exif_LBB15_4
        mov dword[rdx + 4*rdi], r8d
        inc rdi
        jmp exif_LBB15_3
exif_LBB15_4:
        inc rsi
        add rdx, 2360
        jmp exif_LBB15_1
exif_LBB15_6:
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rcx
        mov r14d, edx
        mov r15d, esi
        mov r12d, edi
        call glyphs
        movsxd rdx, r15d
        mov ecx, r12d
        imul rdx, rdx, 2360
        lea rsi, [rdx + 4*rcx]
        lea rdx, [frame]
        add rdx, rsi
exif_LBB16_1:
        movzx esi, byte[rbx]
        test rsi, rsi
        je exif_LBB16_11
        cmp rcx, 584
        ja exif_LBB16_11
        lea rsi, [rsi + 8*rsi]
        add rsi, rax
        mov rdi, rdx
        xor r8d, r8d
exif_LBB16_4:
        cmp r8, 9
        je exif_LBB16_12
        xor r9d, r9d
exif_LBB16_6:
        cmp r9, 6
        je exif_LBB16_7
        movzx r10d, byte[rsi + r8]
        bt r10d, r9d
        jae exif_LBB16_10
        mov dword[rdi + 4*r9], r14d
exif_LBB16_10:
        inc r9
        jmp exif_LBB16_6
exif_LBB16_7:
        inc r8
        add rdi, 2360
        jmp exif_LBB16_4
exif_LBB16_12:
        inc rbx
        add rcx, 6
        add rdx, 24
        jmp exif_LBB16_1
exif_LBB16_11:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
draw_directory:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        mov rbx, rdx
        mov dword[rbp - 44], esi
        mov r15, rdi
        xor r12d, r12d
exif_LBB17_1:
        cmp r12d, dword[r15 + 20]
        jae exif_LBB17_6
        mov r14d, dword[rbx]
        cmp r14d, 47
        jge exif_LBB17_6
        test r14d, r14d
        js exif_LBB17_5
        mov r13d, dword[r15 + 28]
        lea rdi, [rbp - 80]
        mov rsi, r15
        mov edx, r12d
        call entry
        movups xmm0, dqword[rbp - 80]
        movups xmm1, dqword[rbp - 64]
        movups dqword[rsp + 16], xmm1
        movups dqword[rsp], xmm0
        lea rdi, [rbp - 168]
        mov esi, r13d
        call describe
        imul esi, r14d, 10
        add esi, 34
        push 8
        pop rdi
        mov edx, dword[rbp - 44]
        lea rcx, [rbp - 168]
        call text
        mov r14d, dword[rbx]
exif_LBB17_5:
        inc r12d
        inc r14d
        mov dword[rbx], r14d
        jmp exif_LBB17_1
exif_LBB17_6:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
describe:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rdi
        and dword[rdi + 84], 0
        mov eax, esi
        lea r13, [rbp + 16]
        lea rsi, [tags]
        mov r14d, dword[r13 + 16]
exif_LBB18_1:
        movzx ecx, byte[rsi]
        cmp ecx, 255
        je exif_LBB18_6
        cmp eax, ecx
        jne exif_LBB18_4
        movzx ecx, word[rsi + 1]
        rol cx, 8
        movzx ecx, cx
        cmp ecx, r14d
        je exif_LBB18_7
exif_LBB18_4:
        add rsi, 3
        mov rcx, rsi
exif_LBB18_5:
        lea rsi, [rcx + 1]
        cmp byte[rcx], 0
        mov rcx, rsi
        jne exif_LBB18_5
        jmp exif_LBB18_1
exif_LBB18_6:
        lea rsi, [exif_L_str_22]
        mov rdi, rbx
        call append
        push 4
        pop rdx
        mov rdi, rbx
        mov esi, r14d
        call hex
        jmp exif_LBB18_8
exif_LBB18_7:
        add rsi, 3
        mov rdi, rbx
        call append
exif_LBB18_8:
        lea rsi, [exif_L_str_23]
        mov rdi, rbx
        call append
        mov r14, qword[r13]
        test r14, r14
        je exif_LBB18_59
        mov r15d, dword[r13 + 20]
        cmp r15d, 7
        lea rax, [exif_L_str_25]
        lea rcx, [exif_L_str_26]
        cmove rcx, rax
        mov esi, dword[r13 + 12]
        xor eax, eax
        xor edx, edx
        mov dword[rbp - 44], esi
        test esi, esi
        setne al
        mov esi, dword[r13 + 24]
        mov dword[rbp - 48], esi
        mov r13, rcx
        sete dl
        shl edx, 2
        mov qword[rbp - 64], rdx
        shl eax, 2
        mov qword[rbp - 72], rax
        xor esi, esi
        mov qword[rbp - 56], rcx
exif_LBB18_10:
        cmp esi, dword[rbp - 48]
        je exif_LBB18_58
        cmp dword[rbx + 84], 79
        ja exif_LBB18_58
        cmp r15d, 2
        setne al
        test esi, esi
        setne cl
        and cl, al
        cmp cl, 1
        mov r12d, esi
        jne exif_LBB18_14
        mov rdi, rbx
        mov rsi, r13
        call append
        mov esi, r12d
exif_LBB18_14:
        cmp r15d, 1
        je exif_LBB18_47
        cmp r15d, 2
        je exif_LBB18_38
        cmp r15d, 3
        je exif_LBB18_36
        cmp r15d, 4
        je exif_LBB18_35
        cmp r15d, 5
        je exif_LBB18_27
        cmp r15d, 6
        je exif_LBB18_50
        cmp r15d, 7
        je exif_LBB18_44
        cmp r15d, 8
        je exif_LBB18_48
        cmp r15d, 9
        je exif_LBB18_45
        cmp r15d, 13
        je exif_LBB18_35
        cmp r15d, 11
        je exif_LBB18_43
        cmp r15d, 12
        je exif_LBB18_42
        cmp r15d, 10
        mov esi, r12d
        jne exif_LBB18_57
exif_LBB18_27:
        xor r13d, r13d
exif_LBB18_28:
        test r13d, r13d
        je exif_LBB18_33
        cmp r13d, 2
        je exif_LBB18_34
        mov eax, dword[rbx + 84]
        cmp rax, 79
        ja exif_LBB18_32
        lea ecx, [rax + 1]
        mov dword[rbx + 84], ecx
        mov byte[rbx + rax], 47
        mov eax, dword[rbx + 84]
exif_LBB18_32:
        mov eax, eax
        mov byte[rbx + rax], 0
exif_LBB18_33:
        mov rdi, r14
        mov esi, dword[rbp - 44]
        call u32
        cmp r15d, 10
        cdqe
        mov esi, eax
        cmove rsi, rax
        mov rdi, rbx
        call decimal
        mov esi, r12d
        add r14, 4
        inc r13d
        jmp exif_LBB18_28
exif_LBB18_34:
        mov r13, qword[rbp - 56]
        jmp exif_LBB18_57
exif_LBB18_35:
        mov rdi, r14
        mov esi, dword[rbp - 44]
        call u32
        mov esi, eax
        jmp exif_LBB18_46
exif_LBB18_36:
        cmp dword[rbp - 44], 0
        je exif_LBB18_52
        movzx eax, word[r14]
        rol ax, 8
        movzx esi, ax
        jmp exif_LBB18_55
exif_LBB18_38:
        mov cl, byte[r14]
        test cl, cl
        je exif_LBB18_58
        mov eax, dword[rbx + 84]
        cmp rax, 79
        ja exif_LBB18_41
        movzx edx, cl
        cmp cl, 33
        push 32
        pop rcx
        cmovb edx, ecx
        lea ecx, [rax + 1]
        mov dword[rbx + 84], ecx
        mov byte[rbx + rax], dl
        mov eax, dword[rbx + 84]
exif_LBB18_41:
        mov eax, eax
        mov byte[rbx + rax], 0
        inc r14
        jmp exif_LBB18_57
exif_LBB18_42:
        mov rax, qword[rbp - 64]
        lea rdi, [r14 + rax]
        mov r13d, dword[rbp - 44]
        mov esi, r13d
        call u32
        shl rax, 32
        mov qword[rbp - 80], rax
        mov rax, qword[rbp - 72]
        lea rdi, [r14 + rax]
        mov esi, r13d
        mov r13, qword[rbp - 56]
        call u32
        mov eax, eax
        add rax, qword[rbp - 80]
        movq xmm0, rax
        mov rdi, rbx
        call real
        add r14, 8
        jmp exif_LBB18_56
exif_LBB18_43:
        mov rdi, r14
        mov esi, dword[rbp - 44]
        call u32
        movd xmm0, eax
        cvtss2sd xmm0, xmm0
        mov rdi, rbx
        call real
        add r14, 4
        jmp exif_LBB18_56
exif_LBB18_44:
        movzx esi, byte[r14]
        inc r14
        mov rdi, rbx
        push 2
        pop rdx
        call hex
        jmp exif_LBB18_56
exif_LBB18_45:
        mov rdi, r14
        mov esi, dword[rbp - 44]
        call u32
        movsxd rsi, eax
exif_LBB18_46:
        mov rdi, rbx
        call decimal
        mov esi, r12d
        add r14, 4
        jmp exif_LBB18_57
exif_LBB18_47:
        movzx esi, byte[r14]
        jmp exif_LBB18_51
exif_LBB18_48:
        cmp dword[rbp - 44], 0
        je exif_LBB18_53
        movzx eax, word[r14]
        rol ax, 8
        movzx eax, ax
        jmp exif_LBB18_54
exif_LBB18_50:
        movsx rsi, byte[r14]
exif_LBB18_51:
        inc r14
        mov rdi, rbx
        call decimal
        jmp exif_LBB18_56
exif_LBB18_52:
        movzx esi, word[r14]
        jmp exif_LBB18_55
exif_LBB18_53:
        movzx eax, word[r14]
exif_LBB18_54:
        movsx rsi, ax
exif_LBB18_55:
        mov rdi, rbx
        call decimal
        add r14, 2
exif_LBB18_56:
        mov esi, r12d
exif_LBB18_57:
        inc esi
        jmp exif_LBB18_10
exif_LBB18_58:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
exif_LBB18_59:
        lea rsi, [exif_L_str_24]
        mov rdi, rbx
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp append
append:
        push rbp
        mov rbp, rsp
exif_LBB19_1:
        mov cl, byte[rsi]
        test cl, cl
        je exif_LBB19_5
        mov eax, dword[rdi + 84]
        cmp rax, 79
        ja exif_LBB19_4
        lea edx, [rax + 1]
        mov dword[rdi + 84], edx
        mov byte[rdi + rax], cl
        mov eax, dword[rdi + 84]
exif_LBB19_4:
        inc rsi
        mov eax, eax
        mov byte[rdi + rax], 0
        jmp exif_LBB19_1
exif_LBB19_5:
        pop rbp
        ret
hex:
        push rbp
        mov rbp, rsp
        lea ecx, [4*rdx - 4]
        lea rax, [exif_L_str_27]
exif_LBB20_1:
        cmp ecx, -4
        je exif_LBB20_5
        mov edx, dword[rdi + 84]
        cmp rdx, 79
        ja exif_LBB20_4
        mov r8d, esi
        shr r8d, cl
        and r8d, 15
        mov r8b, byte[r8 + rax]
        lea r9d, [rdx + 1]
        mov dword[rdi + 84], r9d
        mov byte[rdi + rdx], r8b
        mov edx, dword[rdi + 84]
exif_LBB20_4:
        mov edx, edx
        mov byte[rdi + rdx], 0
        add ecx, -4
        jmp exif_LBB20_1
exif_LBB20_5:
        pop rbp
        ret
decimal:
        test rsi, rsi
        jns exif_LBB21_4
        mov eax, dword[rdi + 84]
        cmp rax, 79
        ja exif_LBB21_3
        lea ecx, [rax + 1]
        mov dword[rdi + 84], ecx
        mov byte[rdi + rax], 45
        mov eax, dword[rdi + 84]
exif_LBB21_3:
        mov eax, eax
        mov byte[rdi + rax], 0
        neg rsi
exif_LBB21_4:
        push rbp
        mov rbp, rsp
        sub rsp, 32
        xor ecx, ecx
        push 10
        pop r8
exif_LBB21_5:
        mov rax, rsi
        xor edx, edx
        div r8
        or dl, 48
        mov byte[rbp + rcx - 32], dl
        inc rcx
        cmp rsi, 9
        mov rsi, rax
        ja exif_LBB21_5
        movsxd rcx, ecx
        mov rax, rcx
exif_LBB21_7:
        sub rax, 1
        jb exif_LBB21_11
        mov edx, dword[rdi + 84]
        cmp rdx, 79
        ja exif_LBB21_10
        mov cl, byte[rbp + rcx - 33]
        lea esi, [rdx + 1]
        mov dword[rdi + 84], esi
        mov byte[rdi + rdx], cl
        mov edx, dword[rdi + 84]
exif_LBB21_10:
        mov ecx, edx
        mov byte[rdi + rcx], 0
        mov rcx, rax
        jmp exif_LBB21_7
exif_LBB21_11:
        add rsp, 32
        pop rbp
        ret
        align 16
exif_LCPI22_0:
        dq 0x8000000000000000
        dq 0x8000000000000000
        align 8
exif_LCPI22_1:
        dq 0x412e848000000000
exif_LCPI22_2:
        dq 0x4024000000000000
exif_LCPI22_3:
        dq 0x3f50624dd2f1a9fc
exif_LCPI22_4:
        dq 0x3fe0000000000000
real:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        ucomisd xmm0, xmm0
        jp exif_LBB22_1
        xorpd xmm1, xmm1
        ucomisd xmm1, xmm0
        jbe exif_LBB22_7
        mov eax, dword[rbx + 84]
        cmp rax, 79
        ja exif_LBB22_6
        lea ecx, [rax + 1]
        mov dword[rbx + 84], ecx
        mov byte[rbx + rax], 45
        mov eax, dword[rbx + 84]
exif_LBB22_6:
        mov eax, eax
        mov byte[rbx + rax], 0
        xorpd xmm0, dqword[exif_LCPI22_0]
exif_LBB22_7:
        movq rax, xmm0
        btr rax, 63
        mov rcx, 9218868437227405312
        cmp rax, rcx
        jne exif_LBB22_9
        lea rsi, [exif_L_str_29]
exif_LBB22_2:
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp append
exif_LBB22_9:
        xor r15d, r15d
        ucomisd xmm0, xmm1
        jbe exif_LBB22_15
        xor r15d, r15d
        movsd xmm2, qword[exif_LCPI22_1]
        movsd xmm1, qword[exif_LCPI22_2]
exif_LBB22_11:
        ucomisd xmm0, xmm2
        jb exif_LBB22_12
        divsd xmm0, xmm1
        inc r15d
        jmp exif_LBB22_11
exif_LBB22_12:
        movsd xmm2, qword[exif_LCPI22_3]
exif_LBB22_13:
        ucomisd xmm2, xmm0
        jbe exif_LBB22_15
        mulsd xmm0, xmm1
        dec r15d
        jmp exif_LBB22_13
exif_LBB22_15:
        mulsd xmm0, qword[exif_LCPI22_1]
        addsd xmm0, qword[exif_LCPI22_4]
        cvttsd2si rax, xmm0
        mov ecx, 1000000
        cqo
        idiv rcx
        mov r14, rdx
        mov rdi, rbx
        mov rsi, rax
        call decimal
        test r14, r14
        je exif_LBB22_19
        mov eax, dword[rbx + 84]
        cmp rax, 79
        ja exif_LBB22_18
        lea ecx, [rax + 1]
        mov dword[rbx + 84], ecx
        mov byte[rbx + rax], 46
        mov eax, dword[rbx + 84]
exif_LBB22_18:
        mov eax, eax
        mov byte[rbx + rax], 0
exif_LBB22_19:
        mov ecx, 100000
        push 10
        pop rsi
exif_LBB22_20:
        test r14, r14
        je exif_LBB22_22
        test ecx, ecx
        je exif_LBB22_22
        movsxd rdi, ecx
        mov r8d, dword[rbx + 84]
        cmp r8, 79
        ja exif_LBB22_28
        mov rax, r14
        cqo
        idiv rdi
        add al, 48
        lea edx, [r8 + 1]
        mov dword[rbx + 84], edx
        mov byte[rbx + r8], al
        mov r8d, dword[rbx + 84]
exif_LBB22_28:
        mov eax, r8d
        mov byte[rbx + rax], 0
        mov rax, r14
        cqo
        idiv rdi
        mov r14, rdx
        mov eax, ecx
        cdq
        idiv esi
        mov ecx, eax
        jmp exif_LBB22_20
exif_LBB22_22:
        test r15d, r15d
        je exif_LBB22_29
        mov eax, dword[rbx + 84]
        cmp rax, 79
        ja exif_LBB22_25
        lea ecx, [rax + 1]
        mov dword[rbx + 84], ecx
        mov byte[rbx + rax], 101
        mov eax, dword[rbx + 84]
exif_LBB22_25:
        mov eax, eax
        mov byte[rbx + rax], 0
        movsxd rsi, r15d
        mov rdi, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp decimal
exif_LBB22_29:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
exif_LBB22_1:
        lea rsi, [exif_L_str_28]
        jmp exif_LBB22_2
button_x:
        db 5,30,55,85,110,135,160
exif_L_str:
        db 69,120,105,102,32,118,105,101,119,101,114,0
exif_L_str_1:
        db 67,97,110,110,111,116,32,114,101,97,100,32,116,104,105,115,32,102,105,108,101,46,0
exif_L_str_2:
        db 78,111,116,32,97,32,74,80,69,71,32,102,105,108,101,46,0
exif_L_str_3:
        db 255,216,0
exif_L_str_4:
        db 69,120,105,102,0,0,0
exif_L_str_5:
        db 73,73,0
exif_L_str_6:
        db 77,77,0
entry.size:
        db 0,1,1,2,4,8,1,1,2,4,8,4,8,4
exif_L_str_7:
        db 78,73,75,0
exif_L_str_8:
        db 78,105,107,0
exif_L_str_9:
        db 78,105,107,111,110,0,2,0
exif_L_str_10:
        db 78,105,107,111,110,0,0
exif_L_str_11:
        db 80,97,110,97,0
exif_L_str_12:
        db 80,97,110,97,115,111,110,105,99,0
exif_L_str_13:
        db 83,65,77,83,0
exif_L_str_14:
        db 115,97,109,115,0
exif_L_str_15:
        db 67,97,110,111,0
exif_L_str_16:
        db 78,101,119,32,32,79,112,101,110,32,32,83,97,118,101,32,97,115,32,32,32,32,32,49,32,69,88,73,70,32,32,32,50,32,71,80,83,32,32,32,51,32,77,97,107,101,114,78,111,116,101,115,32,32,32,52,32,80,114,101,118,105,101,119,0
exif_L_str_17:
        db 79,112,101,110,32,97,32,74,80,69,71,32,105,109,97,103,101,46,0
exif_L_str_18:
        db 84,104,105,115,32,74,80,69,71,32,104,97,115,32,110,111,32,118,97,108,105,100,32,69,120,105,102,32,100,105,114,101,99,116,111,114,121,46,0
exif_L_str_19:
        db 78,111,32,105,110,102,111,114,109,97,116,105,111,110,32,102,111,114,32,116,104,105,115,32,103,114,111,117,112,46,0
        align 4
preview.ids:
        dd 271
        dd 272
        dd 306
exif_L_str_20:
        db 78,111,32,117,115,97,98,108,101,32,101,109,98,101,100,100,101,100,32,116,104,117,109,98,110,97,105,108,46,0
exif_L_str_21:
        db 69,109,98,101,100,100,101,100,32,74,80,69,71,32,116,104,117,109,98,110,97,105,108,0
exif_L_str_22:
        db 84,97,103,32,48,120,0
exif_L_str_23:
        db 58,32,0
exif_L_str_24:
        db 91,105,110,118,97,108,105,100,93,0
exif_L_str_25:
        db 32,0
exif_L_str_26:
        db 44,32,0
exif_L_str_27:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
exif_L_str_28:
        db 78,97,78,0
exif_L_str_29:
        db 73,110,102,0
exif_L_str_30:
        db 79,112,101,110,32,97,32,74,80,69,71,32,105,109,97,103,101,32,98,101,102,111,114,101,32,115,97,118,105,110,103,46,0
exif_L_str_31:
        db 67,97,110,110,111,116,32,115,97,118,101,32,105,109,97,103,101,46,0
exif_L_str_32:
        db 73,109,97,103,101,32,115,97,118,101,100,46,0
virtual at exif_bss
        align 4
top:
        rb 4
        align 8
data:
        rb 208
        align 4
page:
        rb 4
        align 8
photo:
        rb 16
        align 8
thumb:
        rb 40
        align 8
status:
        rb 8
end virtual
