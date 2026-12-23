; Generated native x86-64 assembly.
exif_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdi
        call clear
        lea rdx, [exif_L_str_2]
        push 10
        pop rdi
        push 23
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[library], rax
        test rax, rax
        js exif_LBB0_49
        lea rcx, [exif_L_str_3]
        push 10
        pop rdi
        push 29
        pop rsi
        mov rdx, rax
        xor r8d, r8d
        call native_call
        test rax, rax
        jle exif_LBB0_49
        mov qword[exif_get_app1], rax
        mov rdx, qword[library]
        lea rcx, [exif_L_str_4]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle exif_LBB0_49
        mov qword[exif_get_app2], rax
        mov rdx, qword[library]
        lea rcx, [exif_L_str_5]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle exif_LBB0_49
        mov qword[exif_get_child], rax
        mov rdx, qword[library]
        lea rcx, [exif_L_str_6]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle exif_LBB0_49
        mov qword[exif_get_tag], rax
        mov rdx, qword[library]
        lea rcx, [exif_L_str_7]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle exif_LBB0_49
        mov qword[exif_get_tag_id], rax
        mov rdx, qword[library]
        lea rcx, [exif_L_str_8]
        push 10
        pop rdi
        push 29
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        jle exif_LBB0_49
        mov qword[exif_get_thumbnail], rax
        cmp byte[rbx], 0
        je exif_LBB0_9
        mov rdi, rbx
        call open_photo
exif_LBB0_9:
        push -1
        pop r14
        lea r12, [button_x]
exif_LBB0_10:
        call draw
        mov esi, 2059
        push 15
        pop rdi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js exif_LBB0_50
        mov r13, rax
        test r13b, 1
        jne exif_LBB0_21
exif_LBB0_12:
        test r13b, 2
        je exif_LBB0_19
        call click_event
        lea ecx, [rax - 327680]
        cmp ecx, 1310719
        ja exif_LBB0_19
        movzx ebx, ax
        xor r15d, r15d
exif_LBB0_15:
        cmp r15, 7
        je exif_LBB0_19
        movzx eax, byte[r15 + r12]
        cmp ebx, eax
        setae cl
        add eax, 20
        cmp ebx, eax
        setb al
        and al, cl
        cmp al, 1
        jne exif_LBB0_18
        mov edi, r15d
        call action
exif_LBB0_18:
        inc r15
        jmp exif_LBB0_15
exif_LBB0_19:
        test r13b, 8
        jne exif_LBB0_34
        mov eax, dword[top]
        jmp exif_LBB0_35
exif_LBB0_21:
        call key_event
        mov r15d, eax
        sar r15d, 8
        cmp r15d, 1
        je exif_LBB0_50
        lea eax, [r15 - 2]
        cmp eax, 3
        ja exif_LBB0_24
        lea edi, [r15 + 1]
        call action
exif_LBB0_24:
        cmp r15d, 24
        je exif_LBB0_43
        cmp r15d, 31
        je exif_LBB0_48
        cmp r15d, 337
        je exif_LBB0_47
        cmp r15d, 327
        je exif_LBB0_40
        cmp r15d, 328
        je exif_LBB0_42
        cmp r15d, 329
        je exif_LBB0_46
        cmp r15d, 335
        je exif_LBB0_45
        cmp r15d, 336
        je exif_LBB0_41
        cmp r15d, 49
        jne exif_LBB0_12
        and qword[status], 0
        call clear
        jmp exif_LBB0_12
exif_LBB0_34:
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
exif_LBB0_35:
        mov ecx, dword[page]
        cmp ecx, 2
        push 32
        pop rdx
        mov esi, 128
        cmove rdx, rsi
        cmp ecx, 1
        push 64
        pop rsi
        cmove rdx, rsi
        lea rsi, [data]
        mov edx, dword[rdx + rsi + 20]
        xor esi, esi
        test ecx, ecx
        jne exif_LBB0_37
        mov esi, dword[data+116]
exif_LBB0_37:
        mov ecx, dword[data+20]
        add ecx, edx
        cmp edx, 1
        adc ecx, esi
        add ecx, -47
        cmp eax, ecx
        cmovl ecx, eax
        jg exif_LBB0_39
        test ecx, ecx
        jns exif_LBB0_10
exif_LBB0_39:
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        mov dword[top], ecx
        jmp exif_LBB0_10
exif_LBB0_40:
        and dword[top], 0
        jmp exif_LBB0_12
exif_LBB0_41:
        inc dword[top]
        jmp exif_LBB0_12
exif_LBB0_42:
        dec dword[top]
        jmp exif_LBB0_12
exif_LBB0_43:
        push 1
        jmp exif_LBB0_44
exif_LBB0_45:
        mov dword[top], 65536
        jmp exif_LBB0_12
exif_LBB0_46:
        add dword[top], -47
        jmp exif_LBB0_12
exif_LBB0_47:
        add dword[top], 47
        jmp exif_LBB0_12
exif_LBB0_48:
        push 2
exif_LBB0_44:
        pop rdi
        call action
        jmp exif_LBB0_12
exif_LBB0_49:
        lea rax, [exif_L_str]
        mov qword[status], rax
        call draw
        push 15
        pop rdi
        push 17
        pop rsi
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
exif_LBB0_50:
        mov rdx, qword[library]
        test rdx, rdx
        js exif_LBB0_52
        push 10
        pop rdi
        push 25
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp native_call
exif_LBB0_52:
        add rsp, 8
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
        mov rdx, qword[photo.0]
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
        and qword[thumb+32], 0
        movups dqword[thumb+16], xmm0
        and qword[photo.0], 0
        movups dqword[thumb], xmm0
        and dword[photo.1], 0
        lea rdi, [data]
        mov ecx, 176
        xor eax, eax
        rep stosb
        and dword[page], 0
        and dword[top], 0
        and qword[status], 0
        lea rdi, [exif_L_str_1]
        pop rbp
        jmp caption
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 152
        push 13
        pop rdi
        push 120
        pop rsi
        lea rdx, [rbp - 96]
        push 40
        pop rcx
        xor r8d, r8d
        call native_call
        cmp rax, 40
        jne exif_LBB2_24
        mov r8d, dword[rbp - 76]
        xor r12d, r12d
        xor edi, edi
        xor esi, esi
        mov edx, 590
        mov ecx, 516
        call box
        mov eax, dword[page]
        add rax, 3
        mov qword[rbp - 48], rax
        lea r13, [toolbar]
        push 20
        pop r14
        lea rbx, [frame]
exif_LBB2_2:
        cmp r12, 7
        je exif_LBB2_10
        lea rax, [button_x]
        movzx r15d, byte[r12 + rax]
        xor eax, eax
        cmp r12, qword[rbp - 48]
        sete al
        mov r8d, dword[rbp + 8*rax - 72]
        mov edi, r15d
        push 5
        pop rsi
        mov edx, r14d
        mov ecx, r14d
        call box
        lea rax, [rbx + 4*r15]
        add rax, 16528
        mov rcx, r13
        xor edx, edx
exif_LBB2_4:
        cmp rdx, 16
        je exif_LBB2_9
        xor esi, esi
exif_LBB2_6:
        cmp rsi, 16
        je exif_LBB2_8
        mov edi, dword[rcx + 4*rsi]
        mov dword[rax + 4*rsi], edi
        inc rsi
        jmp exif_LBB2_6
exif_LBB2_8:
        inc rdx
        add rcx, 64
        add rax, 2360
        jmp exif_LBB2_4
exif_LBB2_9:
        inc r12
        add r13, 1024
        jmp exif_LBB2_2
exif_LBB2_10:
        push 5
        pop rdi
        push 31
        pop rsi
        mov edx, 570
        mov ecx, 480
        mov r8d, 16777168
        call box
        mov edx, dword[rbp - 64]
        mov rax, qword[status]
        test rax, rax
        lea rcx, [exif_L_str_14]
        cmovne rcx, rax
        push 11
        pop rsi
        mov edi, 188
        call text
        cmp qword[photo.0], 0
        je exif_LBB2_18
        cmp qword[data], 0
        je exif_LBB2_19
        cmp dword[page], 3
        jne exif_LBB2_25
        push 34
        pop rbx
        xor r13d, r13d
        lea r14, [data]
        lea r15, [rbp - 192]
        push 81
        pop r12
exif_LBB2_14:
        cmp r13, 12
        je exif_LBB2_29
        lea rax, [preview.ids]
        mov esi, dword[r13 + rax]
        mov rdi, r14
        mov rdx, r15
        mov ecx, r12d
        call qword[exif_get_tag_id]
        test eax, eax
        je exif_LBB2_17
        push 8
        pop rdi
        mov esi, ebx
        mov edx, 176
        mov rcx, r15
        call text
exif_LBB2_17:
        add ebx, 10
        add r13, 4
        jmp exif_LBB2_14
exif_LBB2_18:
        lea rcx, [exif_L_str_15]
        jmp exif_LBB2_20
exif_LBB2_19:
        lea rcx, [exif_L_str_16]
exif_LBB2_20:
        push 8
        pop rdi
        push 34
exif_LBB2_21:
        pop rsi
exif_LBB2_22:
        mov edx, 45056
        call text
exif_LBB2_23:
        mov edi, 590
        mov esi, 516
        call present
exif_LBB2_24:
        add rsp, 152
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
exif_LBB2_25:
        xor eax, eax
        sub eax, dword[top]
        lea r14, [rbp - 192]
        mov dword[r14], eax
        lea rbx, [data]
        mov rdi, rbx
        mov esi, 176
        mov rdx, r14
        call draw_directory
        mov eax, dword[page]
        cmp eax, 2
        mov r12d, 128
        push 32
        pop r15
        mov rdi, r15
        cmove rdi, r12
        cmp eax, 1
        push 64
        pop r13
        cmove rdi, r13
        add rdi, rbx
        mov esi, 11534336
        mov rdx, r14
        call draw_directory
        mov eax, dword[page]
        test eax, eax
        jne exif_LBB2_27
        lea rdi, [data+96]
        lea rdx, [rbp - 192]
        mov esi, 11534336
        call draw_directory
        mov eax, dword[page]
exif_LBB2_27:
        cmp eax, 2
        cmove r15, r12
        cmp eax, 1
        cmove r15, r13
        cmp dword[r15 + rbx + 20], 0
        sete cl
        mov eax, dword[rbp - 192]
        cmp eax, 47
        setb dl
        and dl, cl
        cmp dl, 1
        jne exif_LBB2_23
        imul esi, eax, 10
        add esi, 34
        lea rcx, [exif_L_str_17]
        push 8
        pop rdi
        jmp exif_LBB2_22
exif_LBB2_29:
        cmp qword[thumb+8], 0
        je exif_LBB2_38
        lea rcx, [exif_L_str_19]
        push 8
        pop rdi
        push 74
        pop rsi
        mov edx, 45056
        call text
        mov edi, dword[thumb+16]
        xor r8d, r8d
        mov eax, 418
        mov ecx, 560
        mov r9d, dword[thumb+20]
exif_LBB2_31:
        cmp edi, ecx
        seta dl
        cmp r9d, eax
        seta sil
        or sil, dl
        inc r8d
        add eax, 418
        add ecx, 560
        test sil, sil
        jne exif_LBB2_31
        xor ecx, ecx
        mov r10, qword[thumb+8]
        lea r15, [frame]
exif_LBB2_33:
        cmp ecx, r9d
        jae exif_LBB2_23
        mov r11d, ecx
        imul r11d, edi
        xor esi, esi
exif_LBB2_35:
        cmp esi, edi
        jae exif_LBB2_37
        lea eax, [rsi + r11]
        mov ebx, dword[r10 + 4*rax]
        mov eax, ecx
        xor edx, edx
        div r8d
        imul r14d, eax, 590
        mov eax, esi
        xor edx, edx
        div r8d
        add eax, r14d
        add eax, 50748
        mov dword[r15 + 4*rax], ebx
        add esi, r8d
        jmp exif_LBB2_35
exif_LBB2_37:
        add ecx, r8d
        jmp exif_LBB2_33
exif_LBB2_38:
        lea rcx, [exif_L_str_18]
        push 8
        pop rdi
        push 74
        jmp exif_LBB2_21
caption:
        push rbp
        mov rbp, rsp
        mov rdx, rdi
        lea rax, [rdi + 1]
exif_LBB3_1:
        movzx ecx, byte[rax - 1]
        cmp ecx, 47
        je exif_LBB3_7
        test ecx, ecx
        je exif_LBB3_3
        jmp exif_LBB3_8
exif_LBB3_7:
        mov rdx, rax
exif_LBB3_8:
        inc rax
        jmp exif_LBB3_1
exif_LBB3_3:
        xor eax, eax
exif_LBB3_4:
        lea rcx, [rax + 1]
        cmp byte[rdx + rax], 0
        je exif_LBB3_6
        cmp rax, 40
        mov rax, rcx
        jb exif_LBB3_4
exif_LBB3_6:
        dec rcx
        push 13
        pop rdi
        push 35
        pop rsi
        xor r8d, r8d
        pop rbp
        jmp native_call
open_photo:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        mov rbx, rdi
        lea rsi, [rbp - 48]
        and qword[rsi], 0
        call load_photo
        test rax, rax
        je exif_LBB4_5
        mov r14, rax
        mov r15, qword[rbp - 48]
        lea rsi, [rbp - 224]
        mov rdi, rax
        mov rdx, r15
        call qword[exif_get_app1]
        test eax, eax
        js exif_LBB4_6
        lea r13, [rbp - 192]
        lea r12, [rbp - 224]
        mov rdi, r12
        mov rsi, r13
        mov edx, 34665
        call qword[exif_get_child]
        lea rsi, [rbp - 160]
        mov rdi, r12
        mov edx, 34853
        call qword[exif_get_child]
        lea rsi, [rbp - 128]
        mov rdi, r13
        mov edx, 40965
        call qword[exif_get_child]
        lea rsi, [rbp - 96]
        mov rdi, r12
        call qword[exif_get_app2]
        lea rsi, [rbp - 64]
        mov rdi, r12
        call qword[exif_get_thumbnail]
        call clear
        mov qword[photo.0], r14
        mov dword[photo.1], r15d
        lea rdi, [data]
        mov ecx, 176
        mov rsi, r12
        rep movsb
        mov rdi, rbx
        call caption
        mov rdx, qword[data+160]
        test rdx, rdx
        je exif_LBB4_8
        mov esi, dword[data+168]
        lea rcx, [thumb]
        push -1
        pop rdi
        mov r8d, 4096
        mov r9d, 234080
        call k64_jpeg_preview
        test eax, eax
        je exif_LBB4_8
        xorps xmm0, xmm0
        movups dqword[thumb+16], xmm0
        movups dqword[thumb], xmm0
        and qword[thumb+32], 0
        xor edi, edi
        call k64_image_resize
        jmp exif_LBB4_8
exif_LBB4_5:
        lea rax, [exif_L_str_9]
        jmp exif_LBB4_7
exif_LBB4_6:
        push 10
        pop rdi
        push 49
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rax, [exif_L_str_10]
exif_LBB4_7:
        mov qword[status], rax
exif_LBB4_8:
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
action:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        and qword[status], 0
        test edi, edi
        je exif_LBB5_11
        mov ebx, edi
        cmp edi, 2
        ja exif_LBB5_8
        jne exif_LBB5_5
        cmp qword[photo.0], 0
        jne exif_LBB5_5
        lea rax, [exif_L_str_11]
        mov qword[status], rax
        jmp exif_LBB5_10
exif_LBB5_11:
        add rsp, 8
        pop rbx
        pop rbp
        jmp clear
exif_LBB5_8:
        jle exif_LBB5_10
        and dword[top], 0
        add ebx, -3
        mov dword[page], ebx
        jmp exif_LBB5_10
exif_LBB5_5:
        xor edi, edi
        cmp ebx, 2
        sete dil
        call choose_photo
        test rax, rax
        je exif_LBB5_10
        cmp ebx, 1
        jne exif_LBB5_7
        mov rdi, rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp open_photo
exif_LBB5_7:
        mov rcx, qword[photo.0]
        mov r8d, dword[photo.1]
        push 11
        pop rdi
        xor esi, esi
        mov rdx, rax
        call native_call
        test rax, rax
        lea rax, [exif_L_str_13]
        lea rcx, [exif_L_str_12]
        cmove rcx, rax
        mov qword[status], rcx
exif_LBB5_10:
        add rsp, 8
        pop rbx
        pop rbp
        ret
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
exif_LBB6_1:
        cmp rsi, rax
        je exif_LBB6_6
        xor edi, edi
exif_LBB6_3:
        cmp rcx, rdi
        je exif_LBB6_4
        mov dword[rdx + 4*rdi], r8d
        inc rdi
        jmp exif_LBB6_3
exif_LBB6_4:
        inc rsi
        add rdx, 2360
        jmp exif_LBB6_1
exif_LBB6_6:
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
exif_LBB7_1:
        movzx esi, byte[rbx]
        test rsi, rsi
        je exif_LBB7_11
        cmp rcx, 584
        ja exif_LBB7_11
        lea rsi, [rsi + 8*rsi]
        add rsi, rax
        mov rdi, rdx
        xor r8d, r8d
exif_LBB7_4:
        cmp r8, 9
        je exif_LBB7_12
        xor r9d, r9d
exif_LBB7_6:
        cmp r9, 6
        je exif_LBB7_7
        movzx r10d, byte[rsi + r8]
        bt r10d, r9d
        jae exif_LBB7_10
        mov dword[rdi + 4*r9], r14d
exif_LBB7_10:
        inc r9
        jmp exif_LBB7_6
exif_LBB7_7:
        inc r8
        add rdi, 2360
        jmp exif_LBB7_4
exif_LBB7_12:
        inc rbx
        add rcx, 6
        add rdx, 24
        jmp exif_LBB7_1
exif_LBB7_11:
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
        sub rsp, 88
        mov rbx, rdx
        mov dword[rbp - 44], esi
        mov r15, rdi
        xor r13d, r13d
        push 1
        pop r12
exif_LBB8_1:
        lea eax, [r12 - 1]
        cmp eax, dword[r15 + 20]
        jae exif_LBB8_6
        mov eax, dword[rbx]
        cmp eax, 47
        jge exif_LBB8_6
        inc r13d
        test eax, eax
        js exif_LBB8_5
        mov rdi, r15
        mov esi, r12d
        lea r14, [rbp - 128]
        mov rdx, r14
        push 81
        pop rcx
        call qword[exif_get_tag]
        imul esi, dword[rbx], 10
        add esi, 34
        push 8
        pop rdi
        mov edx, dword[rbp - 44]
        mov rcx, r14
        call text
        mov eax, dword[rbx]
exif_LBB8_5:
        inc eax
        mov dword[rbx], eax
        inc r12d
        jmp exif_LBB8_1
exif_LBB8_6:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
exif_L_str:
        db 67,97,110,110,111,116,32,108,111,97,100,32,47,76,73,66,47,69,88,73,70,46,75,54,52,0
exif_L_str_1:
        db 69,120,105,102,32,118,105,101,119,101,114,0
exif_L_str_2:
        db 47,76,73,66,47,69,88,73,70,46,75,54,52,0
exif_L_str_3:
        db 101,120,105,102,95,103,101,116,95,97,112,112,49,0
exif_L_str_4:
        db 101,120,105,102,95,103,101,116,95,97,112,112,50,0
exif_L_str_5:
        db 101,120,105,102,95,103,101,116,95,99,104,105,108,100,0
exif_L_str_6:
        db 101,120,105,102,95,103,101,116,95,116,97,103,0
exif_L_str_7:
        db 101,120,105,102,95,103,101,116,95,116,97,103,95,105,100,0
exif_L_str_8:
        db 101,120,105,102,95,103,101,116,95,116,104,117,109,98,110,97,105,108,0
button_x:
        db 5,30,55,85,110,135,160
exif_L_str_9:
        db 67,97,110,110,111,116,32,114,101,97,100,32,116,104,105,115,32,102,105,108,101,46,0
exif_L_str_10:
        db 78,111,116,32,97,32,74,80,69,71,32,102,105,108,101,46,0
exif_L_str_11:
        db 79,112,101,110,32,97,32,74,80,69,71,32,105,109,97,103,101,32,98,101,102,111,114,101,32,115,97,118,105,110,103,46,0
exif_L_str_12:
        db 67,97,110,110,111,116,32,115,97,118,101,32,105,109,97,103,101,46,0
exif_L_str_13:
        db 73,109,97,103,101,32,115,97,118,101,100,46,0
exif_L_str_14:
        db 78,101,119,32,32,79,112,101,110,32,32,83,97,118,101,32,97,115,32,32,32,32,32,49,32,69,88,73,70,32,32,32,50,32,71,80,83,32,32,32,51,32,77,97,107,101,114,78,111,116,101,115,32,32,32,52,32,80,114,101,118,105,101,119,0
exif_L_str_15:
        db 79,112,101,110,32,97,32,74,80,69,71,32,105,109,97,103,101,46,0
exif_L_str_16:
        db 84,104,105,115,32,74,80,69,71,32,104,97,115,32,110,111,32,118,97,108,105,100,32,69,120,105,102,32,100,105,114,101,99,116,111,114,121,46,0
exif_L_str_17:
        db 78,111,32,105,110,102,111,114,109,97,116,105,111,110,32,102,111,114,32,116,104,105,115,32,103,114,111,117,112,46,0
        align 4
preview.ids:
        dd 271
        dd 272
        dd 306
exif_L_str_18:
        db 78,111,32,117,115,97,98,108,101,32,101,109,98,101,100,100,101,100,32,116,104,117,109,98,110,97,105,108,46,0
exif_L_str_19:
        db 69,109,98,101,100,100,101,100,32,74,80,69,71,32,116,104,117,109,98,110,97,105,108,0
virtual at exif_bss
        align 8
status:
        rb 8
        align 8
library:
        rb 8
        align 8
photo.0:
        rb 8
        align 8
photo.1:
        rb 4
        align 8
thumb:
        rb 40
        align 8
data:
        rb 176
        align 4
page:
        rb 4
        align 4
top:
        rb 4
        align 8
exif_get_app1:
        rb 8
        align 8
exif_get_app2:
        rb 8
        align 8
exif_get_child:
        rb 8
        align 8
exif_get_tag:
        rb 8
        align 8
exif_get_tag_id:
        rb 8
        align 8
exif_get_thumbnail:
        rb 8
end virtual
