; Generated native x86-64 assembly.
od_sorted:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rsi
        cmp dword[od_marked], 0
        je demo_LBB0_1
        mov rdi, r14
        mov rsi, rdx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp copy_page
demo_LBB0_1:
        mov qword[rbp - 56], rdx
        mov rsi, r14
        call read_catalog
        mov dword[rbp - 44], eax
        test eax, eax
        jne demo_LBB0_7
        cmp byte[od_focus], 0
        je demo_LBB0_7
        mov r13d, dword[total]
        mov r15, qword[snapshot]
        mov rbx, qword[positions]
        xor r12d, r12d
demo_LBB0_4:
        cmp r13, r12
        je demo_LBB0_7
        mov edi, dword[rbx + 4*r12]
        shl rdi, 10
        add rdi, r15
        call matches_directory
        test eax, eax
        jne demo_LBB0_6
        inc r12
        jmp demo_LBB0_4
demo_LBB0_6:
        push 11
        pop rcx
        mov eax, r12d
        xor edx, edx
        div ecx
        mov rdx, qword[rbp - 56]
        mov dword[rdx], eax
        mov eax, r12d
        xor edx, edx
        div ecx
        imul eax, eax, -11
        add eax, r12d
        mov dword[od_focus_row], eax
demo_LBB0_7:
        cmp dword[rbp - 44], 0
        je demo_LBB0_9
        push -1
        pop rbx
        jmp demo_LBB0_10
demo_LBB0_9:
        mov rdi, r14
        mov rsi, qword[rbp - 56]
        call copy_page
        mov ebx, eax
demo_LBB0_10:
        xor edi, edi
        call od_heap
        mov eax, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
copy_page:
        mov r8d, dword[total]
        test r8d, r8d
        je demo_LBB1_1
        lea eax, [r8 - 1]
        push 11
        pop rcx
        xor edx, edx
        div ecx
        jmp demo_LBB1_3
demo_LBB1_1:
        xor eax, eax
demo_LBB1_3:
        mov ecx, dword[rsi]
        cmp ecx, eax
        jbe demo_LBB1_5
        mov dword[rsi], eax
        mov ecx, eax
demo_LBB1_5:
        push rbp
        mov rbp, rsp
        imul ecx, ecx, 11
        sub r8d, ecx
        cmp r8d, 12
        push 12
        pop rax
        cmovb eax, r8d
        mov rdx, qword[snapshot]
        mov rsi, qword[positions]
        xor r8d, r8d
demo_LBB1_6:
        cmp r8, rax
        je demo_LBB1_11
        lea r9d, [rcx + r8]
        mov r9d, dword[rsi + 4*r9]
        shl r9, 10
        add r9, rdx
        xor r10d, r10d
demo_LBB1_8:
        cmp r10, 1024
        je demo_LBB1_9
        mov r11b, byte[r9 + r10]
        mov byte[rdi + r10], r11b
        inc r10
        jmp demo_LBB1_8
demo_LBB1_9:
        inc r8
        add rdi, 1024
        jmp demo_LBB1_6
demo_LBB1_11:
        pop rbp
        ret
read_catalog:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov qword[rbp - 64], rsi
        mov r12d, edi
        xor eax, eax
        push 32
        pop r15
        xor r14d, r14d
        xor ecx, ecx
demo_LBB2_1:
        mov ebx, ecx
        cmp ecx, r14d
        jne demo_LBB2_7
        cmp r14d, 65027
        je demo_LBB2_3
        lea r13d, [r14 + r14]
        mov eax, 65027
        cmp r13d, eax
        cmovae r13d, eax
        test r14d, r14d
        push 64
        pop rax
        cmove r13d, eax
        imul edi, r13d, 1032
        call od_heap
        mov r14d, r13d
        test rax, rax
        js demo_LBB2_6
demo_LBB2_7:
        mov edx, r14d
        sub edx, ebx
        cmp edx, 32
        cmovae edx, r15d
        mov esi, ebx
        shl rsi, 10
        mov r13, rax
        add rsi, rax
        mov edi, r12d
        call od_read
        test rax, rax
        js demo_LBB2_6
        je demo_LBB2_9
        shr rax, 10
        mov ecx, ebx
        add ecx, eax
        mov rax, r13
        jmp demo_LBB2_1
demo_LBB2_6:
        push -1
        pop rax
        jmp demo_LBB2_33
demo_LBB2_9:
        mov rdx, r13
        mov eax, ebx
demo_LBB2_10:
        mov dword[rbp - 44], eax
        mov ebx, eax
        mov qword[rbp - 56], rbx
        shl rbx, 10
        add rbx, rdx
        xor r15d, r15d
        mov r14, rdx
        mov qword[rbp - 96], rdx
demo_LBB2_11:
        cmp qword[rbp - 56], r15
        je demo_LBB2_12
        cmp byte[r14 + 32], 0
        jne demo_LBB2_20
        mov rdi, r14
        call alias_name
        mov rdx, qword[rbp - 96]
demo_LBB2_20:
        mov dword[rbx + 4*r15], r15d
        inc r15
        add r14, 1024
        jmp demo_LBB2_11
demo_LBB2_12:
        mov rax, qword[rbp - 56]
        lea rsi, [rbx + 4*rax]
        push 1
        pop rcx
        mov eax, dword[rbp - 44]
demo_LBB2_13:
        mov r8, rbx
        cmp dword[od_order], 0
        je demo_LBB2_32
        cmp ecx, eax
        jae demo_LBB2_32
        lea edi, [rcx + rcx]
        mov qword[rbp - 88], rdi
        xor r12d, r12d
        mov qword[rbp - 120], rsi
        mov qword[rbp - 104], rcx
        mov qword[rbp - 112], r8
demo_LBB2_16:
        cmp r12d, dword[rbp - 56]
        jae demo_LBB2_17
        mov r13d, r12d
        lea r9d, [r12 + rcx]
        mov rcx, qword[rbp - 88]
        add ecx, r12d
        cmp ecx, eax
        mov r10d, eax
        mov dword[rbp - 68], ecx
        cmovb r10d, ecx
        mov r15d, r9d
        mov dword[rbp - 72], r9d
        mov qword[rbp - 128], r10
demo_LBB2_22:
        cmp r13, r10
        jae demo_LBB2_23
        mov ebx, r12d
        cmp r15d, r10d
        jae demo_LBB2_30
        mov r11d, r15d
        cmp r12d, r9d
        jae demo_LBB2_28
        mov edi, dword[r8 + 4*rbx]
        shl rdi, 10
        mov r14d, dword[r8 + 4*r11]
        shl r14, 10
        mov eax, dword[rdx + rdi]
        mov ecx, dword[rdx + r14]
        xor ecx, eax
        test cl, 16
        jne demo_LBB2_27
        add rdi, rdx
        add r14, rdx
        mov eax, dword[od_order]
        lea ecx, [rax + rax]
        xor edx, edx
        cmp eax, 5
        setae dl
        add ecx, dword[reverse_order]
        lea eax, [rcx + 2*rdx]
        add eax, -2
        mov dword[rbp - 76], eax
        mov rcx, qword[od_compare]
        test rcx, rcx
        lea rax, [sort_utf8]
        cmove rcx, rax
        mov qword[rbp - 160], rcx
        lea rax, [rdi + 32]
        mov qword[rbp - 152], rax
        lea rax, [r14 + 32]
        mov qword[rbp - 144], rax
        mov qword[rbp - 64], r11
        call sort_key
        mov qword[rbp - 136], rax
        mov rdi, r14
        call sort_key
        mov rdi, qword[rbp - 152]
        mov rsi, qword[rbp - 144]
        mov rdx, qword[rbp - 136]
        mov rcx, rax
        mov r8d, dword[rbp - 76]
        call qword[rbp - 160]
        mov r11, qword[rbp - 64]
        mov r10, qword[rbp - 128]
        mov r9d, dword[rbp - 72]
        mov r8, qword[rbp - 112]
        mov rsi, qword[rbp - 120]
        mov rdx, qword[rbp - 96]
        test eax, eax
        jle demo_LBB2_30
demo_LBB2_28:
        inc r15d
        mov rbx, r11
        jmp demo_LBB2_31
demo_LBB2_27:
        test al, 16
        je demo_LBB2_28
demo_LBB2_30:
        inc r12d
demo_LBB2_31:
        mov eax, dword[r8 + 4*rbx]
        mov dword[rsi + 4*r13], eax
        inc r13
        jmp demo_LBB2_22
demo_LBB2_23:
        mov eax, dword[rbp - 68]
        mov r12d, eax
        mov eax, dword[rbp - 44]
        mov rcx, qword[rbp - 104]
        jmp demo_LBB2_16
demo_LBB2_17:
        mov rbx, rsi
        mov rsi, r8
        mov rcx, qword[rbp - 88]
        jmp demo_LBB2_13
demo_LBB2_32:
        mov qword[snapshot], rdx
        mov qword[positions], r8
        mov qword[spare_rows], rsi
        mov dword[total], eax
        xor eax, eax
        jmp demo_LBB2_33
demo_LBB2_3:
        mov rbx, rax
        push 1
        pop rdx
        mov edi, r12d
        mov rsi, qword[rbp - 64]
        call od_read
        test rax, rax
        push -1
        pop rax
        je demo_LBB2_4
demo_LBB2_33:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB2_4:
        mov eax, 65027
        mov rdx, rbx
        jmp demo_LBB2_10
matches_directory:
        xor eax, eax
        test byte[rdi], 16
        je demo_LBB3_9
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        cmp byte[rdi + 32], 0
        jne demo_LBB3_3
        mov rdi, rbx
        call alias_name
demo_LBB3_3:
        xor eax, eax
        lea rdx, [od_focus]
        push 1
        pop rcx
        xor esi, esi
demo_LBB3_4:
        cmp rsi, 984
        je demo_LBB3_8
        mov dil, byte[rbx + rsi + 32]
        cmp dil, byte[rsi + rdx]
        jne demo_LBB3_8
        inc rsi
        test dil, dil
        jne demo_LBB3_4
        mov eax, ecx
demo_LBB3_8:
        add rsp, 8
        pop rbx
        pop rbp
demo_LBB3_9:
        ret
od_open:
        push rbp
        mov rbp, rsp
        mov dword[folders_only], r8d
        xor r9d, r9d
        lea rax, [volumes]
        xor r8d, r8d
demo_LBB4_1:
        cmp r9d, 32
        je demo_LBB4_2
        bt esi, r9d
        jae demo_LBB4_11
        mov r10d, r8d
        inc r8d
        imul r10, r10, 10
        lea r11d, [r9 + 48]
        mov byte[r10 + rax], r11b
        mov word[r10 + rax + 1], 12090
        mov byte[r10 + rax + 3], 0
demo_LBB4_11:
        inc r9d
        jmp demo_LBB4_1
demo_LBB4_2:
        xor esi, esi
demo_LBB4_3:
        cmp esi, 10
        je demo_LBB4_4
        bt edx, esi
        jae demo_LBB4_14
        mov r9d, r8d
        inc r8d
        imul r9, r9, 10
        mov dword[r9 + rax], 1886221359
        lea r10d, [rsi + 48]
        mov byte[r9 + rax + 4], r10b
        mov word[r9 + rax + 5], 47
demo_LBB4_14:
        inc esi
        jmp demo_LBB4_3
demo_LBB4_4:
        xor edx, edx
demo_LBB4_5:
        mov esi, r8d
        cmp edx, 32
        je demo_LBB4_6
        bt ecx, edx
        jae demo_LBB4_17
        inc r8d
        imul rsi, rsi, 10
        mov word[rsi + rax], 30255
        mov byte[rsi + rax + 2], 100
        mov r9d, edx
        shr r9d, 2
        or r9b, 48
        mov byte[rsi + rax + 3], r9b
        mov byte[rsi + rax + 4], 47
        mov r9d, edx
        and r9b, 3
        add r9b, 49
        mov byte[rsi + rax + 5], r9b
        mov word[rsi + rax + 6], 47
demo_LBB4_17:
        inc edx
        jmp demo_LBB4_5
demo_LBB4_6:
        cmp r8d, 74
        jae demo_LBB4_8
        imul rcx, rsi, 10
        mov byte[rcx + rax], 0
demo_LBB4_8:
        pop rbp
        jmp choose_menu
choose_menu:
        mov dword[od_menu], edi
        cmp edi, 2
        je demo_LBB5_8
        cmp edi, 1
        jne demo_LBB5_9
        push rbp
        mov rbp, rsp
        lea rdx, [volumes]
        xor ecx, ecx
        push 74
        pop rax
demo_LBB5_3:
        cmp rcx, 74
        je demo_LBB5_7
        cmp byte[rdx], 0
        je demo_LBB5_6
        inc rcx
        add rdx, 10
        jmp demo_LBB5_3
demo_LBB5_8:
        mov ecx, dword[od_order]
        xor edx, edx
        mov eax, ecx
        sub eax, 1
        cmovb eax, edx
        mov dword[items], 8
        cmp ecx, 5
        cmovae eax, ecx
        jmp demo_LBB5_10
demo_LBB5_9:
        mov ecx, dword[folders_only]
        xor eax, eax
        cmp ecx, 1
        adc eax, 1
        mov dword[items], eax
        xor eax, eax
        or ecx, dword[od_show_all]
        sete al
        jmp demo_LBB5_10
demo_LBB5_6:
        mov eax, ecx
demo_LBB5_7:
        mov dword[items], eax
        xor eax, eax
        pop rbp
demo_LBB5_10:
        mov dword[cursor], eax
        ret
od_input:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rcx, rdx
        test esi, esi
        je demo_LBB6_7
        cmp esi, 2621440
        jb demo_LBB6_18
        mov eax, esi
        and eax, 65532
        add eax, -452
        cmp eax, -264
        jb demo_LBB6_18
        cmp esi, 17563647
        ja demo_LBB6_18
        mov eax, esi
        shr eax, 16
        mov edi, dword[items]
        imul edx, edi, 20
        add edx, 68
        cmp eax, edx
        jae demo_LBB6_18
        cmp esi, 4456447
        ja demo_LBB6_21
        add esi, -188
        xor ebx, ebx
        mov cx, 88
        mov eax, esi
        xor edx, edx
        div cx
        inc eax
        movzx edi, ax
        jmp demo_LBB6_32
demo_LBB6_7:
        xor ebx, ebx
        cmp edi, 336
        je demo_LBB6_35
        cmp edi, 28
        je demo_LBB6_23
        cmp edi, 72
        je demo_LBB6_33
        cmp edi, 75
        je demo_LBB6_29
        cmp edi, 77
        je demo_LBB6_28
        cmp edi, 80
        je demo_LBB6_35
        cmp edi, 284
        je demo_LBB6_23
        cmp edi, 328
        je demo_LBB6_33
        cmp edi, 331
        je demo_LBB6_29
        cmp edi, 333
        je demo_LBB6_28
        cmp edi, 1
        jne demo_LBB6_20
demo_LBB6_18:
        and dword[od_menu], 0
demo_LBB6_19:
        xor ebx, ebx
        jmp demo_LBB6_20
demo_LBB6_21:
        mov esi, dword[cursor]
        xor ebx, ebx
        sub esi, 9
        cmovb esi, ebx
        add eax, -68
        push 20
        pop r8
        xor edx, edx
        div r8d
        add eax, esi
        cmp eax, edi
        jae demo_LBB6_20
        mov dword[cursor], eax
demo_LBB6_23:
        cmp dword[items], 0
        je demo_LBB6_19
        mov eax, dword[od_menu]
        cmp eax, 2
        je demo_LBB6_37
        cmp eax, 1
        jne demo_LBB6_42
        mov eax, dword[cursor]
        imul rdx, rax, 10
        lea rax, [volumes]
        add rax, rdx
        xor edx, edx
demo_LBB6_27:
        mov sil, byte[rax + rdx]
        mov byte[rcx + rdx], sil
        inc rdx
        test sil, sil
        jne demo_LBB6_27
        jmp demo_LBB6_47
demo_LBB6_28:
        mov eax, dword[od_menu]
        lea ecx, [rax + 1]
        cmp eax, 3
        push 1
        jmp demo_LBB6_30
demo_LBB6_29:
        mov eax, dword[od_menu]
        lea ecx, [rax - 1]
        cmp eax, 1
        push 3
demo_LBB6_30:
        pop rdi
        cmovne edi, ecx
demo_LBB6_32:
        call choose_menu
        jmp demo_LBB6_20
demo_LBB6_33:
        mov eax, dword[cursor]
        test eax, eax
        je demo_LBB6_20
        dec eax
        jmp demo_LBB6_36
demo_LBB6_35:
        mov eax, dword[cursor]
        inc eax
        cmp eax, dword[items]
        jae demo_LBB6_20
demo_LBB6_36:
        mov dword[cursor], eax
        jmp demo_LBB6_20
demo_LBB6_37:
        mov eax, dword[cursor]
        cmp eax, 4
        je demo_LBB6_44
        cmp eax, 7
        jne demo_LBB6_45
        cmp dword[od_order], 0
        jne demo_LBB6_41
        mov dword[od_order], 1
demo_LBB6_41:
        xor byte[reverse_order], 1
        jmp demo_LBB6_47
demo_LBB6_42:
        cmp dword[folders_only], 0
        jne demo_LBB6_47
        xor eax, eax
        cmp dword[cursor], 0
        sete al
        mov dword[od_show_all], eax
        jmp demo_LBB6_47
demo_LBB6_44:
        xor eax, eax
        jmp demo_LBB6_46
demo_LBB6_45:
        cmp eax, 5
        adc eax, 0
demo_LBB6_46:
        mov dword[od_order], eax
        and dword[reverse_order], 0
demo_LBB6_47:
        and dword[od_menu], 0
        push 1
        pop rbx
demo_LBB6_20:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
od_paint:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov rbx, rdi
        mov r12d, dword[cursor]
        xor r13d, r13d
        sub r12d, 9
        cmovb r12d, r13d
        mov eax, dword[items]
        sub eax, r12d
        cmp eax, 10
        push 10
        pop rcx
        cmovb ecx, eax
        mov dword[rbp - 44], ecx
        imul r14d, ecx, 20
        lea r8d, [r14 + 32]
        push 38
        pop rdx
        mov esi, 186
        mov ecx, 268
        mov r9d, 11397364
        call fill_box
        add r14d, 28
        push 40
        pop r15
        mov rdi, rbx
        mov esi, 188
        mov edx, r15d
        mov ecx, 264
        mov r8d, r14d
        mov r9d, 2505548
        call fill_box
        imul esi, dword[od_menu], 88
        add esi, 100
        push 88
        pop rcx
        push 26
        pop r8
        mov qword[rbp - 56], rbx
        mov rdi, rbx
        mov edx, r15d
        mov r9d, 3561074
        call fill_box
        mov r14d, 200
        lea rbx, [od_paint.tabs.rel]
        push 45
        pop r15
demo_LBB7_1:
        cmp r13, 12
        je demo_LBB7_2
        movsxd rcx, dword[r13 + rbx]
        add rcx, rbx
        mov edi, r14d
        mov esi, r15d
        mov edx, 11397364
        call draw_text
        add r13, 4
        add r14d, 88
        jmp demo_LBB7_1
demo_LBB7_2:
        mov r13d, dword[rbp - 44]
        mov r15d, r12d
        push 70
        pop r14
        xor r12d, r12d
demo_LBB7_3:
        cmp r13, r12
        je demo_LBB7_18
        lea rbx, [r15 + r12]
        cmp ebx, dword[cursor]
        jne demo_LBB7_6
        lea edx, [r14 - 2]
        mov rdi, qword[rbp - 56]
        mov esi, 188
        mov ecx, 264
        push 20
        pop r8
        mov r9d, 3165029
        call fill_box
demo_LBB7_6:
        mov eax, dword[od_menu]
        cmp eax, 2
        je demo_LBB7_9
        cmp eax, 1
        jne demo_LBB7_10
        mov eax, ebx
        imul rcx, rax, 10
        lea rax, [volumes]
        add rcx, rax
        jmp demo_LBB7_12
demo_LBB7_9:
        mov eax, ebx
        lea rdx, [od_paint.sort_items.rel]
        movsxd rcx, dword[rdx + 4*rax]
        add rcx, rdx
        jmp demo_LBB7_12
demo_LBB7_10:
        cmp dword[folders_only], 0
        lea rcx, [demo_L_str_11]
        jne demo_LBB7_12
        test ebx, ebx
        lea rcx, [demo_L_str_12]
        lea rax, [demo_L_str_13]
        cmove rcx, rax
demo_LBB7_12:
        lea rbx, [r15 + r12]
        add rbx, -7
        mov edi, 200
        mov esi, r14d
        mov edx, 15330802
        call draw_text
        test ebx, ebx
        jne demo_LBB7_16
        cmp dword[od_menu], 2
        jne demo_LBB7_16
        cmp dword[reverse_order], 0
        je demo_LBB7_16
        mov edi, 412
        mov esi, r14d
        mov edx, 11397364
        lea rcx, [demo_L_str_14]
        call draw_text
demo_LBB7_16:
        inc r12
        add r14d, 20
        jmp demo_LBB7_3
demo_LBB7_18:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fill_box:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        movsxd rdx, edx
        test r8d, r8d
        cmovle r8d, eax
        movsxd rsi, esi
        imul rdx, rdx, 2560
        lea rdx, [rdx + 4*rsi]
        add rdx, rdi
demo_LBB8_1:
        cmp rax, r8
        je demo_LBB8_6
        xor esi, esi
demo_LBB8_3:
        cmp rcx, rsi
        je demo_LBB8_4
        mov dword[rdx + 4*rsi], r9d
        inc rsi
        jmp demo_LBB8_3
demo_LBB8_4:
        inc rax
        add rdx, 2560
        jmp demo_LBB8_1
demo_LBB8_6:
        pop rbp
        ret
od_reset:
        push rbp
        mov rbp, rsp
        cmp dword[od_marked], 0
        je demo_LBB9_1
        and dword[od_marked], 0
        xor edi, edi
        pop rbp
        jmp od_heap
demo_LBB9_1:
        pop rbp
        ret
od_mark:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1048
        cmp r9d, r8d
        jae demo_LBB10_1
        mov r14d, r9d
        mov ebx, edi
        imul eax, ecx, 11
        mov qword[rbp - 48], rax
        cmp dword[od_marked], 0
        je demo_LBB10_4
demo_LBB10_31:
        test ebx, ebx
        je demo_LBB10_32
        and dword[od_marked], 0
        mov ecx, dword[total]
        xor edx, edx
        lea rsi, [od_marks]
        xor eax, eax
demo_LBB10_35:
        cmp rcx, rdx
        je demo_LBB10_33
        mov dil, 1
        cmp ebx, 1
        je demo_LBB10_38
        cmp byte[rdx + rsi], 0
        sete dil
demo_LBB10_38:
        mov byte[rdx + rsi], dil
        movzx edi, dil
        add eax, edi
        mov dword[od_marked], eax
        inc rdx
        jmp demo_LBB10_35
demo_LBB10_1:
        lea rbx, [demo_L_str_15]
        jmp demo_LBB10_2
demo_LBB10_4:
        mov r12d, r8d
        mov r15, rdx
        mov rdi, rsi
        call od_open_dir
        test rax, rax
        js demo_LBB10_5
        mov r13, rax
        lea rsi, [rbp - 1080]
        mov edi, r13d
        call read_catalog
        mov dword[rbp - 52], eax
        mov edi, r13d
        call od_close_dir
        cmp dword[rbp - 52], 0
        je demo_LBB10_9
        lea rbx, [demo_L_str_17]
        jmp demo_LBB10_8
demo_LBB10_32:
        add r14d, dword[rbp - 48]
        lea rax, [od_marks]
        mov cl, byte[r14 + rax]
        xor edx, edx
        xor cl, 1
        mov byte[r14 + rax], cl
        setne dl
        mov eax, dword[od_marked]
        lea eax, [rax + 2*rdx]
        dec eax
        mov dword[od_marked], eax
demo_LBB10_33:
        xor ebx, ebx
        test eax, eax
        jne demo_LBB10_2
demo_LBB10_8:
        xor edi, edi
        call od_heap
        jmp demo_LBB10_2
demo_LBB10_5:
        lea rbx, [demo_L_str_16]
demo_LBB10_2:
        mov rax, rbx
        add rsp, 1048
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB10_9:
        mov rax, qword[rbp - 48]
        lea ecx, [rax + r12]
        mov eax, dword[total]
        xor r11d, r11d
        cmp ecx, eax
        setbe r11b
        mov rcx, qword[snapshot]
        mov rdx, qword[positions]
        mov esi, r12d
        xor edi, edi
        push 32
        pop r8
        mov r10, r15
demo_LBB10_10:
        test r11d, r11d
        je demo_LBB10_12
        cmp rdi, rsi
        jae demo_LBB10_12
        mov r9, qword[rbp - 48]
        add r9d, edi
        mov r12d, dword[rdx + 4*r9]
        shl r12, 10
        mov r13, rdi
        shl r13, 10
        mov r9d, dword[rcx + r12]
        xor r11d, r11d
        cmp r9d, dword[r15 + r13]
        jne demo_LBB10_27
        add r12, rcx
        add r13, r15
        mov r9, qword[r12 + 8]
        cmp r9, qword[r13 + 8]
        jne demo_LBB10_27
        mov r9d, dword[r12 + 28]
        cmp r9d, dword[r13 + 28]
        jne demo_LBB10_27
        cmp byte[r13 + 32], 0
        je demo_LBB10_23
        mov r13, r8
demo_LBB10_19:
        cmp r13, 1016
        je demo_LBB10_27
        mov r9b, byte[r12 + r13]
        cmp r9b, byte[r10 + r13]
        jne demo_LBB10_27
        inc r13
        test r9b, r9b
        jne demo_LBB10_19
        push 1
        pop r11
        jmp demo_LBB10_27
demo_LBB10_23:
        xor r11d, r11d
demo_LBB10_24:
        mov r13, r11
        cmp r11, 11
        je demo_LBB10_26
        mov r9b, byte[r12 + r13 + 16]
        lea r11, [r13 + 1]
        cmp r9b, byte[r10 + r13 + 16]
        je demo_LBB10_24
demo_LBB10_26:
        xor r11d, r11d
        cmp r13, 11
        setae r11b
demo_LBB10_27:
        inc rdi
        add r10, 1024
        jmp demo_LBB10_10
demo_LBB10_12:
        test r11d, r11d
        je demo_LBB10_13
        xor ecx, ecx
        lea rdx, [od_marks]
demo_LBB10_29:
        cmp rax, rcx
        je demo_LBB10_31
        mov byte[rcx + rdx], 0
        inc rcx
        jmp demo_LBB10_29
demo_LBB10_13:
        lea rbx, [demo_L_str_18]
        jmp demo_LBB10_8
od_prompt:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        cmp edi, 4
        lea rax, [demo_L_str_20]
        lea rcx, [demo_L_str_21]
        cmove rcx, rax
        cmp edi, 3
        lea rsi, [demo_L_str_19]
        cmovne rsi, rcx
        lea r14, [batch_title]
        mov rdi, r14
        call append_words
        mov esi, dword[od_marked]
        mov rdi, rax
        call append_count
        cmp ebx, 5
        lea rcx, [demo_L_str_22]
        lea rsi, [demo_L_str_23]
        cmove rsi, rcx
        mov rdi, rax
        call append_words
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
append_words:
        push rbp
        mov rbp, rsp
        mov rax, rdi
demo_LBB12_1:
        mov cl, byte[rsi]
        test cl, cl
        je demo_LBB12_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp demo_LBB12_1
demo_LBB12_3:
        mov byte[rax], 0
        pop rbp
        ret
append_count:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        push 10
        pop r14
        cmp esi, 10
        jb demo_LBB13_2
        mov eax, ebx
        xor edx, edx
        div r14d
        mov esi, eax
        call append_count
        mov rdi, rax
demo_LBB13_2:
        mov eax, ebx
        xor edx, edx
        div r14d
        or dl, 48
        lea rax, [rdi + 1]
        mov byte[rdi], dl
        mov byte[rdi + 1], 0
        pop rbx
        pop r14
        pop rbp
        ret
od_preview:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        xor r14d, r14d
        mov eax, dword[total]
        lea r15, [od_marks]
        push 12
        pop rbx
        xor r12d, r12d
demo_LBB14_1:
        mov ecx, eax
        cmp r14, rcx
        jae demo_LBB14_3
        cmp r12d, 9
        jae demo_LBB14_3
        cmp byte[r14 + r15], 0
        je demo_LBB14_7
        imul esi, r12d, 20
        add esi, 96
        mov rax, qword[snapshot]
        mov rcx, qword[positions]
        mov ecx, dword[rcx + 4*r14]
        shl rcx, 10
        add rcx, rax
        add rcx, 32
        mov edi, ebx
        mov edx, 15330802
        call draw_text
        inc r12d
        mov eax, dword[total]
demo_LBB14_7:
        inc r14
        jmp demo_LBB14_1
demo_LBB14_3:
        cmp r12d, dword[od_marked]
        jae demo_LBB14_8
        lea rcx, [demo_L_str_24]
        push 12
        pop rdi
        mov esi, 276
        mov edx, 11320525
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp draw_text
demo_LBB14_8:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
od_batch:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 72
        mov r14, rdx
        mov r15, rsi
        mov ebx, edi
        cmp edi, 5
        jne demo_LBB15_1
demo_LBB15_3:
        mov qword[job_dir], r15
        mov qword[job_dest], r14
        and qword[single_entry], 0
        mov rax, qword[spare_rows]
        mov qword[batch+16], rax
        and dword[batch+4], 0
        mov ecx, dword[total]
        xor edi, edi
        lea rdx, [od_marks]
        xor esi, esi
demo_LBB15_4:
        cmp rsi, rcx
        jae demo_LBB15_5
        cmp byte[rsi + rdx], 0
        je demo_LBB15_9
        mov r8d, edi
        inc edi
        mov dword[batch+4], edi
        mov dword[rax + 4*r8], esi
demo_LBB15_9:
        inc rsi
        jmp demo_LBB15_4
demo_LBB15_5:
        cmp dword[batch+4], 0
        je demo_LBB15_6
        mov edi, ebx
        call start_local
        xor eax, eax
        jmp demo_LBB15_11
demo_LBB15_1:
        lea rsi, [rbp - 96]
        mov rdi, r14
        call od_stat
        mov rcx, rax
        lea rax, [demo_L_str_25]
        test rcx, rcx
        jne demo_LBB15_11
        test byte[rbp - 88], 16
        jne demo_LBB15_3
        jmp demo_LBB15_11
demo_LBB15_6:
        lea rax, [demo_L_str_26]
demo_LBB15_11:
        add rsp, 72
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
start_local:
        push rbp
        mov rbp, rsp
        mov dword[batch], edi
        and dword[batch+4152], 0
        and dword[batch+4160], 0
        and qword[batch+4128], 0
        and qword[batch+8], 0
        mov rax, qword[media_generation]
        mov qword[batch+4176], rax
        call clock_ticks
        mov qword[batch+4184], rax
        push 1
        pop rax
        mov dword[dialog], eax
        and dword[od_completed], 0
        mov dword[od_running], eax
        pop rbp
        ret
od_single:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rcx
        mov r15, rdx
        mov ebx, edi
        mov qword[single_entry], rsi
        cmp byte[rsi + 32], 0
        jne demo_LBB17_2
        mov rdi, rsi
        call alias_name
demo_LBB17_2:
        lea rdi, [source_path]
        mov rsi, r15
        call ft_append
        cmp ebx, 5
        je demo_LBB17_4
        lea rdi, [dest_path]
        mov rsi, r14
        call ft_append
demo_LBB17_4:
        lea rax, [single_row]
        mov qword[batch+16], rax
        mov dword[batch+4], 1
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp start_local
alias_name:
        push rbp
        mov rbp, rsp
        lea rax, [rdi + 32]
        xor ecx, ecx
demo_LBB18_1:
        cmp rcx, 11
        je demo_LBB18_7
        mov dl, byte[rdi + rcx + 16]
        cmp dl, 32
        je demo_LBB18_6
        cmp rcx, 8
        jne demo_LBB18_5
        mov byte[rax], 46
        inc rax
        mov dl, byte[rdi + rcx + 16]
demo_LBB18_5:
        mov byte[rax], dl
        inc rax
demo_LBB18_6:
        inc rcx
        jmp demo_LBB18_1
demo_LBB18_7:
        mov byte[rax], 0
        pop rbp
        ret
ft_append:
        push rbp
        mov rbp, rsp
        mov rax, rdi
demo_LBB19_1:
        mov cl, byte[rsi]
        test cl, cl
        je demo_LBB19_3
        inc rsi
        mov byte[rax], cl
        inc rax
        jmp demo_LBB19_1
demo_LBB19_3:
        mov byte[rax], 0
        pop rbp
        ret
od_publish_files:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r13, r9
        mov r12d, r8d
        mov r15d, ecx
        mov qword[rbp - 56], rdx
        mov r14, rsi
        mov ebx, edi
        mov rdi, rsi
        mov esi, 4096
        call ft_length
        mov esi, eax
        lea ecx, [rsi - 4096]
        lea rax, [demo_L_str_27]
        cmp ecx, -4095
        jb demo_LBB20_36
        mov dword[rbp - 48], r12d
        mov rdi, r14
        mov r12, rsi
        call ft_directory
        test eax, eax
        je demo_LBB20_2
        call ft_allocate
        test eax, eax
        lea rax, [demo_L_str_27]
        je demo_LBB20_36
        mov rdi, qword[transfer]
        mov dword[rdi], 826690635
        mov qword[rdi + 8], r13
        mov dword[rdi + 4], ebx
        and dword[rdi + 16], 0
        mov rsi, r12
        mov eax, esi
        and esi, 4088
        lea ecx, [rsi + 8]
        add esi, 32
        mov dword[ft_used], esi
        mov dword[rdi + 20], esi
        lea rdx, [rdi + 24]
        mov qword[rbp - 104], rdx
        xor edx, edx
        mov r9d, dword[rbp - 48]
demo_LBB20_5:
        cmp rcx, rdx
        je demo_LBB20_10
        cmp rdx, rax
        jae demo_LBB20_7
        mov r8b, byte[r14 + rdx]
        jmp demo_LBB20_9
demo_LBB20_7:
        xor r8d, r8d
demo_LBB20_9:
        mov byte[rdi + rdx + 24], r8b
        inc rdx
        jmp demo_LBB20_5
demo_LBB20_10:
        cmp dword[od_marked], 0
        cmovne r15d, dword[total]
        mov rax, qword[snapshot]
        mov qword[rbp - 80], rax
        mov rax, qword[positions]
        mov qword[rbp - 72], rax
        mov eax, r9d
        mov qword[rbp - 64], rax
        shl rax, 10
        add qword[rbp - 56], rax
        xor eax, eax
        xor edx, edx
        mov qword[rbp - 96], r15
        mov qword[rbp - 88], rdi
demo_LBB20_11:
        cmp rdx, r15
        je demo_LBB20_31
        cmp dword[od_marked], 0
        je demo_LBB20_15
        lea rcx, [od_marks]
        cmp byte[rdx + rcx], 0
        je demo_LBB20_30
        mov rax, qword[rbp - 72]
        mov ebx, dword[rax + 4*rdx]
        shl rbx, 10
        add rbx, qword[rbp - 80]
        jmp demo_LBB20_16
demo_LBB20_15:
        mov rbx, qword[rbp - 56]
        cmp rdx, qword[rbp - 64]
        jne demo_LBB20_30
demo_LBB20_16:
        mov qword[rbp - 112], rdx
        mov qword[rbp - 48], rsi
        cmp byte[rbx + 32], 0
        jne demo_LBB20_18
        mov rdi, rbx
        call alias_name
demo_LBB20_18:
        lea r14, [rbx + 32]
        mov r15, qword[rbx + 8]
        mov r13d, dword[rbx + 28]
        mov r12d, dword[rbx]
        mov rdi, r14
        mov esi, 4096
        call ft_name
        test eax, eax
        je demo_LBB20_19
        mov ebx, eax
        lea rdi, [ft_source]
        mov rsi, qword[rbp - 104]
        mov rdx, r14
        mov ecx, eax
        call ft_join
        test eax, eax
        je demo_LBB20_19
        mov eax, ebx
        and eax, -8
        lea ecx, [rax + 24]
        mov edx, 1048576
        mov rsi, qword[rbp - 48]
        sub edx, esi
        cmp ecx, edx
        ja demo_LBB20_22
        add eax, 8
        mov r8d, esi
        mov rdi, qword[rbp - 88]
        lea rdx, [rdi + r8]
        mov qword[rdi + r8], r15
        mov dword[rdi + r8 + 8], r13d
        mov dword[rdi + r8 + 12], r12d
        mov r9d, ebx
        xor r10d, r10d
        mov r15, qword[rbp - 96]
demo_LBB20_24:
        cmp rax, r10
        je demo_LBB20_29
        cmp r10, r9
        jae demo_LBB20_26
        mov r8b, byte[r14 + r10]
        jmp demo_LBB20_28
demo_LBB20_26:
        xor r8d, r8d
demo_LBB20_28:
        mov byte[rdx + r10 + 16], r8b
        inc r10
        jmp demo_LBB20_24
demo_LBB20_29:
        add esi, ecx
        mov dword[ft_used], esi
        mov eax, dword[rdi + 16]
        inc eax
        mov dword[rdi + 16], eax
        mov rdx, qword[rbp - 112]
demo_LBB20_30:
        inc rdx
        jmp demo_LBB20_11
demo_LBB20_2:
        lea rax, [demo_L_str_27]
        jmp demo_LBB20_36
demo_LBB20_19:
        lea rax, [demo_L_str_49]
        jmp demo_LBB20_36
demo_LBB20_31:
        test eax, eax
        je demo_LBB20_32
        call ft_push
        test rax, rax
        je demo_LBB20_35
        lea rax, [demo_L_str_52]
        jmp demo_LBB20_36
demo_LBB20_22:
        lea rax, [demo_L_str_50]
        jmp demo_LBB20_36
demo_LBB20_32:
        lea rax, [demo_L_str_51]
        jmp demo_LBB20_36
demo_LBB20_35:
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        lea rcx, [demo_L_str_53]
        lea rax, [demo_L_str_54]
        cmove rax, rcx
demo_LBB20_36:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
od_prepare_paste:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[job_dir], rdi
        and qword[single_entry], 0
        and dword[od_completed], 0
        mov r15, qword[media_generation]
        call ft_allocate
        test eax, eax
        je demo_LBB21_1
        mov rdi, qword[transfer]
        lea rdx, [ft_seen]
        mov esi, 1048576
        call ft_read
        mov r14, rax
        add rax, -1048577
        lea rbx, [demo_L_str_56]
        cmp rax, -1048552
        jb demo_LBB21_14
        mov r12, qword[transfer]
        cmp dword[r12], 826690635
        jne demo_LBB21_14
        mov r13d, dword[r12 + 4]
        lea eax, [r13 - 3]
        cmp eax, 1
        ja demo_LBB21_14
        mov eax, dword[r12 + 16]
        test eax, eax
        je demo_LBB21_14
        cmp qword[r12 + 8], r15
        jne demo_LBB21_7
        mov dword[rbp - 44], eax
        mov dword[ft_used], r14d
        lea esi, [r14 - 24]
        lea rdi, [r12 + 24]
        mov qword[rbp - 56], rdi
        mov dword[rbp - 48], esi
        call ft_length
        lea rbx, [demo_L_str_58]
        test eax, eax
        je demo_LBB21_14
        mov r15d, eax
        cmp eax, dword[rbp - 48]
        sete al
        cmp r15d, 4096
        setae cl
        or cl, al
        jne demo_LBB21_14
        mov rdi, qword[rbp - 56]
        mov esi, r15d
        call ft_directory
        test eax, eax
        je demo_LBB21_14
        and r15d, 4088
        add r15d, 32
        cmp r15d, dword[r12 + 20]
        mov esi, dword[rbp - 44]
        jne demo_LBB21_14
        lea rbx, [demo_L_str_59]
        sub r14d, r15d
        jb demo_LBB21_14
        push 24
        pop rcx
        mov eax, r14d
        xor edx, edx
        div ecx
        cmp esi, eax
        ja demo_LBB21_14
        cmp r13d, 3
        lea rax, [demo_L_str_19]
        lea rsi, [demo_L_str_20]
        cmove rsi, rax
        lea rdi, [ft_message]
        call ft_append
        mov esi, dword[r12 + 16]
        mov rdi, rax
        call ft_number
        cmp dword[r12 + 16], 1
        lea rcx, [demo_L_str_60]
        lea rsi, [demo_L_str_61]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        and qword[status], 0
        push 1
        pop rdi
        call paste_pass
        mov rbx, qword[status]
        jmp demo_LBB21_16
demo_LBB21_1:
        lea rbx, [demo_L_str_55]
demo_LBB21_14:
        mov qword[status], rbx
demo_LBB21_16:
        xor eax, eax
        cmp dword[dialog], 1
        sete al
        mov dword[od_running], eax
        mov rax, rbx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB21_7:
        lea rbx, [demo_L_str_57]
        jmp demo_LBB21_14
od_execute_paste:
        push rbp
        mov rbp, rsp
        mov dword[od_running], 1
        xor edi, edi
        pop rbp
        jmp paste_pass
paste_pass:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov byte[batch+32], 0
        push 1
        pop rbx
        mov dword[batch+4128], ebx
        mov dword[batch+4132], edi
        mov rax, qword[transfer]
        mov ecx, dword[rax + 16]
        mov dword[batch+4], ecx
        mov ecx, dword[rax + 20]
        mov dword[batch+4136], ecx
        and qword[batch+8], 0
        xor ecx, ecx
        cmp dword[rax + 4], 3
        setne cl
        add ecx, 3
        mov dword[batch], ecx
        and dword[batch+4160], 0
        and dword[batch+4152], 0
        mov rax, qword[rax + 8]
        mov qword[batch+4176], rax
        call clock_ticks
        mov qword[batch+4184], rax
        mov dword[dialog], ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
od_abort_job:
        cmp dword[od_running], 0
        je demo_LBB24_2
        push rbp
        mov rbp, rsp
        push 1
        pop rdi
        call close_stream
        pop rbp
demo_LBB24_2:
        and dword[od_running], 0
        and dword[dialog], 0
        ret
close_stream:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp dword[batch+4156], 0
        je demo_LBB25_2
        push 11
        pop rdi
        push 28
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and dword[batch+4156], 0
        and qword[batch+4144], 0
demo_LBB25_2:
        mov rsi, qword[batch+4168]
        test rsi, rsi
        je demo_LBB25_6
        test ebx, ebx
        je demo_LBB25_5
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rsi, qword[batch+4168]
demo_LBB25_5:
        dec rsi
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        and qword[batch+4168], 0
        and qword[batch+4144], 0
demo_LBB25_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
od_step:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        test edi, edi
        je demo_LBB26_8
        lea rdi, [demo_L_str_28]
demo_LBB26_2:
        call end_batch
demo_LBB26_3:
        mov eax, dword[dialog]
        cmp eax, 1
        jne demo_LBB26_5
        push 1
        jmp demo_LBB26_7
demo_LBB26_5:
        and dword[od_running], 0
        cmp eax, 2
        jne demo_LBB26_17
demo_LBB26_6:
        push 2
        jmp demo_LBB26_7
demo_LBB26_8:
        cmp dword[batch+4160], 0
        je demo_LBB26_10
        push 15
        pop rdi
        push 3
        pop rsi
        push 5
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
demo_LBB26_10:
        cmp dword[batch+4128], 0
        je demo_LBB26_18
        call ft_revision
        cmp rax, qword[ft_seen]
        jne demo_LBB26_30
        mov rax, qword[batch+4176]
        cmp rax, qword[media_generation]
        jne demo_LBB26_31
        cmp qword[batch+4168], 0
        jne demo_LBB26_74
        cmp dword[batch+4156], 0
        jne demo_LBB26_74
        mov r13d, dword[batch+4136]
        mov dword[batch+4140], r13d
        mov r14d, dword[ft_used]
        mov esi, r14d
        sub esi, r13d
        setb al
        cmp esi, 17
        setb cl
        or cl, al
        je demo_LBB26_41
        lea rbx, [demo_L_str_59]
        jmp demo_LBB26_70
demo_LBB26_17:
        push 3
demo_LBB26_7:
        pop rax
demo_LBB26_145:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB26_18:
        mov rax, qword[batch+16]
        mov ecx, dword[batch+8]
        mov r14d, dword[rax + 4*rcx]
        lea rdi, [rbp - 152]
        mov esi, r14d
        call batch_entry
        xor ebx, ebx
        cmp qword[batch+4168], 0
        jne demo_LBB26_44
        cmp dword[batch+4156], 0
        jne demo_LBB26_44
        mov r15, qword[single_entry]
        test r15, r15
        je demo_LBB26_33
        lea rdi, [source_path]
        lea rsi, [rbp - 128]
        call od_stat
        lea rbx, [demo_L_str_80]
        test rax, rax
        jne demo_LBB26_44
        mov eax, dword[r15]
        cmp qword[rbp - 120], rax
        jne demo_LBB26_44
        mov rcx, qword[rbp - 128]
        cmp rcx, qword[r15 + 8]
        jne demo_LBB26_44
        mov ecx, dword[r15 + 28]
        cmp ecx, dword[rbp - 112]
        jne demo_LBB26_44
        mov ecx, dword[batch]
        cmp ecx, 4
        setne dl
        test al, dl
        jne demo_LBB26_55
        cmp ecx, 5
        je demo_LBB26_40
        cmp ecx, 3
        jne demo_LBB26_29
        call cross_volume
        test eax, eax
        je demo_LBB26_40
demo_LBB26_29:
        lea rdi, [dest_path]
        lea rsi, [rbp - 128]
        call od_stat
        xor ecx, ecx
        cmp rax, -3
        lea rdx, [demo_L_str_79]
        cmovne rcx, rdx
        test rax, rax
        lea rbx, [demo_L_str_78]
        cmovne rbx, rcx
        jmp demo_LBB26_44
demo_LBB26_30:
        lea rbx, [demo_L_str_67]
        jmp demo_LBB26_32
demo_LBB26_31:
        lea rbx, [demo_L_str_57]
demo_LBB26_32:
        xor r13d, r13d
        xor r12d, r12d
        xor esi, esi
        jmp demo_LBB26_75
demo_LBB26_33:
        mov r13, qword[snapshot]
        mov rax, qword[positions]
        mov r14d, dword[rax + 4*r14]
        shl r14, 10
        mov r12d, dword[batch]
        mov rsi, qword[job_dir]
        mov rbx, qword[job_dest]
        lea r15, [r14 + r13]
        add r15, 32
        lea rdi, [source_path]
        mov rdx, r15
        call join_path
        test eax, eax
        je demo_LBB26_43
        mov qword[rbp - 48], rbx
        lea rdi, [source_path]
        lea rsi, [rbp - 128]
        call od_stat
        lea rbx, [demo_L_str_80]
        test rax, rax
        jne demo_LBB26_44
        add r13, r14
        mov rax, qword[rbp - 120]
        mov ecx, dword[r13]
        cmp rax, rcx
        jne demo_LBB26_44
        mov rcx, qword[rbp - 128]
        cmp rcx, qword[r13 + 8]
        jne demo_LBB26_44
        mov ecx, dword[r13 + 28]
        cmp ecx, dword[rbp - 112]
        jne demo_LBB26_44
        cmp r12d, 4
        setne cl
        test cl, al
        jne demo_LBB26_56
        cmp r12d, 5
        jne demo_LBB26_57
demo_LBB26_40:
        xor ebx, ebx
        jmp demo_LBB26_44
demo_LBB26_41:
        mov rax, qword[job_dir]
        mov qword[rbp - 48], rax
        mov rbx, qword[transfer]
        lea r15, [rbx + r13]
        add r15, 16
        add esi, -16
        mov rdi, r15
        call ft_name
        mov r12d, eax
        lea eax, [r12 - 4096]
        cmp eax, -4095
        jae demo_LBB26_45
        lea rbx, [demo_L_str_74]
        jmp demo_LBB26_70
demo_LBB26_43:
        lea rbx, [demo_L_str_49]
demo_LBB26_44:
        mov rsi, qword[rbp - 152]
        mov r12d, dword[rbp - 144]
        mov r13d, dword[rbp - 140]
        jmp demo_LBB26_75
demo_LBB26_45:
        mov qword[rbp - 56], rbx
        mov eax, r12d
        and eax, 4088
        add eax, r13d
        add eax, 24
        lea rbx, [demo_L_str_75]
        cmp eax, r14d
        ja demo_LBB26_70
        mov r14d, eax
        mov rax, qword[rbp - 56]
        lea rsi, [rax + 24]
        lea rdi, [ft_source]
        mov rdx, r15
        mov ecx, r12d
        call ft_join
        test eax, eax
        je demo_LBB26_70
        lea rdi, [ft_target]
        mov rsi, qword[rbp - 48]
        mov rdx, r15
        mov ecx, r12d
        call ft_join
        test eax, eax
        je demo_LBB26_70
        lea rdi, [ft_source]
        lea rsi, [rbp - 128]
        call ft_stat
        lea rbx, [demo_L_str_76]
        test rax, rax
        jne demo_LBB26_70
        mov rdx, qword[rbp - 56]
        add rdx, r13
        mov rax, qword[rbp - 128]
        cmp rax, qword[rdx]
        jne demo_LBB26_70
        mov rax, qword[rbp - 120]
        mov ecx, dword[rdx + 12]
        cmp rax, rcx
        jne demo_LBB26_70
        mov ecx, dword[rdx + 8]
        cmp ecx, dword[rbp - 112]
        jne demo_LBB26_70
        test al, 1
        je demo_LBB26_63
        mov rax, qword[transfer]
        cmp dword[rax + 4], 3
        jne demo_LBB26_63
        lea rbx, [demo_L_str_77]
        jmp demo_LBB26_70
demo_LBB26_55:
        lea rbx, [demo_L_str_81]
        jmp demo_LBB26_44
demo_LBB26_56:
        lea rbx, [demo_L_str_82]
        jmp demo_LBB26_44
demo_LBB26_57:
        lea rdi, [dest_path]
        mov rsi, qword[rbp - 48]
        mov rdx, r15
        call join_path
        test eax, eax
        je demo_LBB26_61
        lea rdi, [dest_path]
        lea rsi, [rbp - 128]
        call od_stat
        cmp rax, -3
        je demo_LBB26_40
        test rax, rax
        jne demo_LBB26_62
        lea rbx, [demo_L_str_78]
        jmp demo_LBB26_44
demo_LBB26_61:
        lea rbx, [demo_L_str_83]
        jmp demo_LBB26_44
demo_LBB26_62:
        lea rbx, [demo_L_str_79]
        jmp demo_LBB26_44
demo_LBB26_63:
        lea rdi, [ft_target]
        lea rsi, [rbp - 128]
        call ft_stat
        cmp rax, -3
        je demo_LBB26_66
        test rax, rax
        jne demo_LBB26_68
        lea rbx, [demo_L_str_78]
        jmp demo_LBB26_70
demo_LBB26_66:
        mov dword[batch+4140], r14d
        mov eax, dword[batch+8]
        inc eax
        cmp eax, dword[batch+4]
        jne demo_LBB26_69
        xor ebx, ebx
        cmp r14d, dword[ft_used]
        lea rax, [demo_L_str_59]
        cmovne rbx, rax
        jmp demo_LBB26_70
demo_LBB26_68:
        lea rbx, [demo_L_str_79]
        jmp demo_LBB26_70
demo_LBB26_69:
        xor ebx, ebx
demo_LBB26_70:
        test rbx, rbx
        jne demo_LBB26_73
        cmp dword[batch+12], 0
        je demo_LBB26_73
        lea rdi, [source_path]
        lea rsi, [ft_source]
        call ft_append
        lea rdi, [dest_path]
        lea rsi, [ft_target]
        call ft_append
        jmp demo_LBB26_74
demo_LBB26_73:
        test rbx, rbx
        jne demo_LBB26_32
demo_LBB26_74:
        mov eax, dword[batch+4136]
        mov rcx, qword[transfer]
        mov rsi, qword[rcx + rax]
        mov r12d, dword[rcx + rax + 8]
        mov r13d, dword[rcx + rax + 12]
        xor ebx, ebx
demo_LBB26_75:
        mov eax, dword[batch+12]
        mov r14d, r13d
        and r14d, 16
        test rbx, rbx
        jne demo_LBB26_90
        test eax, eax
        je demo_LBB26_90
        test r14d, r14d
        je demo_LBB26_90
        mov eax, dword[batch+4156]
        mov r15d, dword[batch]
        mov ecx, r15d
        xor ecx, 3
        or ecx, eax
        jne demo_LBB26_81
        mov r15, rsi
        call cross_volume
        test eax, eax
        je demo_LBB26_89
        mov r15d, dword[batch]
        mov eax, dword[batch+4156]
demo_LBB26_81:
        xor ecx, ecx
        cmp r15d, 3
        setne cl
        add ecx, 29
        cmp r15d, 4
        push 26
        pop rdi
        cmovne edi, ecx
        xor ebx, ebx
        cmp edi, 30
        lea rcx, [dest_path]
        cmovne rbx, rcx
        mov rcx, qword[batch+4176]
        test eax, eax
        je demo_LBB26_83
        push 27
        pop rdi
        xor esi, esi
        xor edx, edx
        jmp demo_LBB26_84
demo_LBB26_83:
        lea rsi, [source_path]
        mov rdx, rbx
demo_LBB26_84:
        call kfm_mutate
        mov ecx, dword[batch+4156]
        test ecx, ecx
        jne demo_LBB26_87
        cmp rax, -16
        jne demo_LBB26_87
        xor eax, eax
        cmp dword[batch+4160], 0
        sete al
        mov dword[batch+4160], 1
        jmp demo_LBB26_143
demo_LBB26_87:
        test rax, rax
        jle demo_LBB26_103
        dec rax
        cmp dword[batch+4160], 0
        mov qword[batch+4156], 1
        mov qword[batch+4144], rax
        jne demo_LBB26_3
        jmp demo_LBB26_142
demo_LBB26_89:
        mov eax, dword[batch+12]
        mov rsi, r15
demo_LBB26_90:
        test rbx, rbx
        jne demo_LBB26_122
        test eax, eax
        je demo_LBB26_122
        test r14d, r14d
        jne demo_LBB26_122
        cmp rsi, 16385
        jb demo_LBB26_122
        mov r15, qword[batch+4168]
        test r15, r15
        setne cl
        mov eax, dword[batch]
        cmp eax, 4
        sete dl
        or dl, cl
        jne demo_LBB26_98
        cmp eax, 3
        jne demo_LBB26_111
        mov qword[rbp - 48], rsi
        call cross_volume
        test eax, eax
        je demo_LBB26_121
        mov r15, qword[batch+4168]
        mov rsi, qword[rbp - 48]
demo_LBB26_98:
        test r15, r15
        je demo_LBB26_112
demo_LBB26_99:
        mov dword[rbp - 56], r12d
        mov qword[rbp - 48], rsi
        mov r12, rsi
        sub r12, qword[batch+4144]
        mov eax, 16384
        cmp r12, rax
        cmovae r12, rax
        dec r15
        lea rdx, [read_buffer]
        push 5
        pop rdi
        mov rsi, r15
        mov rcx, r12
        xor r8d, r8d
        call native_call
        lea rbx, [demo_L_str_87]
        test rax, rax
        jle demo_LBB26_140
        mov r14, rax
        cmp rax, r12
        ja demo_LBB26_140
        mov rcx, qword[batch+4176]
        lea rsi, [read_buffer]
        push 7
        pop rdi
        mov rdx, r14
        call kfm_stream
        test rax, rax
        je demo_LBB26_132
        lea rbx, [demo_L_str_88]
        jmp demo_LBB26_140
demo_LBB26_103:
        test ecx, ecx
        jne demo_LBB26_106
        cmp rax, -6
        jne demo_LBB26_106
        cmp r15d, 3
        push 10
        pop rdi
        cmove edi, r15d
        cmp r15d, 4
        cmove edi, r15d
        mov rcx, qword[batch+4176]
        lea rsi, [source_path]
        mov rdx, rbx
        call kfm_mutate
demo_LBB26_106:
        lea rcx, [rax + 15]
        cmp rcx, 1
        ja demo_LBB26_114
        cmp rax, -14
        mov dword[batch+4152], 1
        lea rcx, [demo_L_str_68]
        lea rbx, [demo_L_str_69]
        cmove rbx, rcx
demo_LBB26_108:
        and dword[batch+4160], 0
        test rax, rax
        je demo_LBB26_110
        cmp dword[batch+4152], 0
        je demo_LBB26_146
demo_LBB26_110:
        and dword[batch+4156], 0
        and qword[batch+4144], 0
        jmp demo_LBB26_146
demo_LBB26_111:
        push 1
        pop rax
        jmp demo_LBB26_122
demo_LBB26_112:
        mov rax, rsi
        shr rax, 32
        je demo_LBB26_118
        lea rbx, [demo_L_str_84]
        jmp demo_LBB26_140
demo_LBB26_114:
        cmp rax, -12
        je demo_LBB26_149
        test rax, rax
        je demo_LBB26_148
        cmp rax, -4
        jne demo_LBB26_150
        lea rbx, [demo_L_str_71]
        jmp demo_LBB26_108
demo_LBB26_118:
        mov rbx, rsi
        lea rsi, [source_path]
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB26_137
        mov r15, rax
        mov rcx, qword[batch+4176]
        lea rsi, [dest_path]
        push 6
        pop rdi
        push 1
        pop rdx
        call kfm_stream
        test rax, rax
        je demo_LBB26_151
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rbx, [demo_L_str_86]
        jmp demo_LBB26_140
demo_LBB26_121:
        mov eax, dword[batch+12]
demo_LBB26_122:
        test rbx, rbx
        jne demo_LBB26_146
        test eax, eax
        je demo_LBB26_146
        mov eax, dword[batch]
        lea ecx, [rax - 3]
        shr r14d, 1
        or r14d, 2
        cmp ecx, 2
        cmovb r14d, eax
        xor edx, edx
        cmp eax, 5
        lea rax, [dest_path]
        cmovne rdx, rax
        mov rcx, qword[batch+4176]
        lea rsi, [source_path]
        mov edi, r14d
        call kfm_mutate
        cmp rax, -4
        lea rcx, [demo_L_str_71]
        lea rbx, [demo_L_str_73]
        cmove rbx, rcx
        test rax, rax
        jne demo_LBB26_147
demo_LBB26_125:
        mov eax, dword[batch+4128]
        test eax, eax
        je demo_LBB26_127
        mov ecx, dword[batch+4140]
        mov dword[batch+4136], ecx
demo_LBB26_127:
        mov ecx, dword[batch+8]
        inc ecx
        mov dword[batch+8], ecx
        cmp ecx, dword[batch+4]
        jne demo_LBB26_142
        cmp dword[batch+4132], 0
        je demo_LBB26_130
        mov dword[dialog], 2
        and dword[od_running], 0
        jmp demo_LBB26_6
demo_LBB26_130:
        cmp dword[batch+12], 0
        je demo_LBB26_134
        xor edi, edi
        jmp demo_LBB26_2
demo_LBB26_132:
        add r14, qword[batch+4144]
        mov qword[batch+4144], r14
        cmp r14, qword[rbp - 48]
        jae demo_LBB26_138
        xor ebx, ebx
        jmp demo_LBB26_140
demo_LBB26_134:
        test eax, eax
        je demo_LBB26_136
        mov rax, qword[transfer]
        mov eax, dword[rax + 20]
        mov dword[batch+4136], eax
demo_LBB26_136:
        mov rax, 4294967296
        mov qword[batch+8], rax
        call clock_ticks
        mov qword[batch+4184], rax
        jmp demo_LBB26_3
demo_LBB26_137:
        lea rbx, [demo_L_str_85]
        jmp demo_LBB26_140
demo_LBB26_138:
        mov rsi, qword[batch+4168]
        dec rsi
        lea rdx, [read_buffer]
        push 5
        pop rdi
        push 1
        pop rcx
        xor r8d, r8d
        call native_call
        test rax, rax
        je demo_LBB26_152
        lea rbx, [demo_L_str_89]
demo_LBB26_140:
        test rbx, rbx
        jne demo_LBB26_146
        cmp qword[batch+4168], 0
        je demo_LBB26_146
demo_LBB26_142:
        call repaint_due
demo_LBB26_143:
        test eax, eax
        jne demo_LBB26_3
        xor eax, eax
        jmp demo_LBB26_145
demo_LBB26_146:
        test rbx, rbx
        je demo_LBB26_125
demo_LBB26_147:
        mov rdi, rbx
        jmp demo_LBB26_2
demo_LBB26_148:
        xor ebx, ebx
        jmp demo_LBB26_108
demo_LBB26_149:
        lea rbx, [demo_L_str_70]
        jmp demo_LBB26_108
demo_LBB26_150:
        lea rbx, [demo_L_str_72]
        jmp demo_LBB26_108
demo_LBB26_151:
        inc r15
        mov qword[batch+4168], r15
        mov rsi, rbx
        jmp demo_LBB26_99
demo_LBB26_152:
        mov eax, dword[rbp - 56]
        shl rax, 8
        mov edx, r13d
        or rdx, rax
        cmp dword[batch], 3
        jne demo_LBB26_156
        mov rax, qword[batch+4168]
        dec rax
        mov rcx, qword[batch+4176]
        lea rdi, [source_path]
        mov rsi, rdx
        mov rdx, rax
        call kfm_move_stream
        cmp rax, -4
        je demo_LBB26_160
        cmp rax, -12
        jne demo_LBB26_161
        lea rbx, [demo_L_str_90]
        jmp demo_LBB26_140
demo_LBB26_156:
        mov rcx, qword[batch+4176]
        lea rsi, [source_path]
        push 24
        pop rdi
        call kfm_stream
        test rax, rax
        je demo_LBB26_159
        cmp rax, -4
        lea rax, [demo_L_str_71]
        lea rbx, [demo_L_str_92]
        jmp demo_LBB26_158
demo_LBB26_159:
        xor ebx, ebx
        xor edi, edi
        call close_stream
        jmp demo_LBB26_140
demo_LBB26_160:
        lea rbx, [demo_L_str_71]
        jmp demo_LBB26_140
demo_LBB26_161:
        test rax, rax
        js demo_LBB26_163
        and qword[batch+4168], 0
        and qword[batch+4144], 0
        xor ecx, ecx
        test rax, rax
        setne cl
        mov dword[batch+4152], ecx
        lea rbx, [demo_L_str_68]
demo_LBB26_158:
        cmove rbx, rax
        jmp demo_LBB26_140
demo_LBB26_163:
        lea rbx, [demo_L_str_91]
        jmp demo_LBB26_140
end_batch:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14, rdi
        mov qword[batch+24], rdi
        and dword[batch+4160], 0
        push 1
        pop rdi
        call close_stream
        mov ebx, dword[batch+12]
        test ebx, ebx
        je demo_LBB27_2
        mov ebx, dword[batch+8]
demo_LBB27_2:
        test r14, r14
        setne r12b
        lea rsi, [demo_L_str_62]
        cmovne rsi, r14
        lea r15, [batch_message]
        mov rdi, r15
        call ft_append
        lea rsi, [demo_L_str_63]
        mov rdi, rax
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        lea rsi, [demo_L_str_30]
        mov rdi, rax
        call ft_append
        mov esi, dword[batch+4]
        mov rdi, rax
        call ft_number
        lea rsi, [demo_L_str_64]
        mov rdi, rax
        call ft_append
        and dword[dialog], 0
        mov qword[status], r15
        mov eax, dword[batch+4128]
        test eax, eax
        sete cl
        or cl, r12b
        je demo_LBB27_3
        test eax, eax
        sete cl
        mov eax, dword[batch+4152]
        mov edx, eax
        or edx, ebx
        setne dl
        or dl, cl
        jne demo_LBB27_9
        mov qword[status], r14
        xor eax, eax
        jmp demo_LBB27_9
demo_LBB27_3:
        cmp dword[batch], 3
        jne demo_LBB27_4
        mov rdi, qword[ft_seen]
        call ft_pop_at
        cmp dword[batch], 3
        lea rax, [demo_L_str_32]
        lea rsi, [demo_L_str_33]
        cmove rsi, rax
        jmp demo_LBB27_6
demo_LBB27_4:
        lea rsi, [demo_L_str_33]
demo_LBB27_6:
        lea rdi, [batch_message]
        call ft_append
        mov rdi, rax
        mov esi, ebx
        call ft_number
        cmp ebx, 1
        lea rcx, [demo_L_str_65]
        lea rsi, [demo_L_str_66]
        cmove rsi, rcx
        mov rdi, rax
        call ft_append
        mov eax, dword[batch+4152]
demo_LBB27_9:
        or ebx, eax
        je demo_LBB27_11
        mov ecx, dword[batch+8]
        cmp eax, 1
        sbb ecx, -1
        mov dword[od_completed], ecx
demo_LBB27_11:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
od_result:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp dword[batch+4128], 0
        je demo_LBB28_2
        mov rbx, qword[status]
demo_LBB28_16:
        mov rax, rbx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB28_2:
        mov rbx, qword[batch+24]
        test rbx, rbx
        je demo_LBB28_13
        cmp dword[batch+12], 0
        je demo_LBB28_16
        cmp qword[single_entry], 0
        jne demo_LBB28_16
        cmp dword[batch+4152], 0
        jne demo_LBB28_16
        lea rbx, [batch_text]
        lea rsi, [demo_L_str_29]
        mov rdi, rbx
        call append_words
        mov esi, dword[batch+8]
        mov rdi, rax
        call append_count
        lea rsi, [demo_L_str_30]
        mov rdi, rax
        call append_words
        mov esi, dword[batch+4]
        mov rdi, rax
        call append_count
        lea rsi, [demo_L_str_31]
        mov rdi, rax
        call append_words
        mov r14, rax
        call progress_name
        mov r15, rax
        push 42
        pop rsi
        mov rdi, rax
        call ft_length
demo_LBB28_7:
        mov ecx, eax
        sub eax, 1
        jb demo_LBB28_9
        cmp byte[r15 + rcx], -64
        jl demo_LBB28_7
demo_LBB28_9:
        xor eax, eax
demo_LBB28_10:
        cmp rcx, rax
        je demo_LBB28_11
        mov dl, byte[r15 + rax]
        mov byte[r14 + rax], dl
        inc rax
        jmp demo_LBB28_10
demo_LBB28_13:
        cmp qword[single_entry], 0
        je demo_LBB28_15
        xor ebx, ebx
        jmp demo_LBB28_16
demo_LBB28_11:
        mov byte[r14 + rax], 0
        jmp demo_LBB28_16
demo_LBB28_15:
        mov eax, dword[batch]
        cmp eax, 4
        lea rcx, [demo_L_str_33]
        lea rdx, [demo_L_str_34]
        cmove rdx, rcx
        cmp eax, 3
        lea rsi, [demo_L_str_32]
        cmovne rsi, rdx
        lea rbx, [batch_text]
        mov rdi, rbx
        call append_words
        mov esi, dword[batch+8]
        mov rdi, rax
        call append_count
        lea rsi, [demo_L_str_35]
        mov rdi, rax
        call append_words
        jmp demo_LBB28_16
progress_name:
        cmp dword[batch+4132], 0
        je demo_LBB29_2
        lea rax, [demo_L_str_93]
        ret
demo_LBB29_2:
        cmp dword[batch+4128], 0
        je demo_LBB29_4
        mov eax, dword[batch+4136]
        mov rcx, qword[transfer]
        add rax, rcx
        add rax, 16
        ret
demo_LBB29_4:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov rax, qword[batch+16]
        mov ecx, dword[batch+8]
        mov esi, dword[rax + 4*rcx]
        lea rbx, [rbp - 32]
        mov rdi, rbx
        call batch_entry
        mov rax, qword[rbx + 16]
        add rsp, 24
        pop rbx
        pop rbp
        ret
ft_length:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        xor eax, eax
demo_LBB30_1:
        cmp rcx, rax
        je demo_LBB30_4
        cmp byte[rdi + rax], 0
        je demo_LBB30_5
        inc rax
        jmp demo_LBB30_1
demo_LBB30_4:
        mov eax, ecx
demo_LBB30_5:
        pop rbp
        ret
od_paint_job:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 104
        cmp dword[batch+4160], 0
        mov r15d, dword[batch+12]
        je demo_LBB31_2
        lea r14, [demo_L_str_36]
demo_LBB31_7:
        lea rsi, [demo_L_str_41]
        lea rbx, [rbp - 128]
        mov rdi, rbx
        call append_words
        test r15d, r15d
        je demo_LBB31_9
        mov r15d, dword[batch+8]
demo_LBB31_9:
        mov rdi, rax
        mov esi, r15d
        call append_count
        lea rsi, [demo_L_str_30]
        mov rdi, rax
        call append_words
        mov esi, dword[batch+4]
        mov rdi, rax
        call append_count
        push 12
        pop r15
        push 44
        pop rsi
        mov edi, r15d
        mov edx, 11397364
        mov rcx, r14
        call draw_text
        call progress_name
        push 74
        pop rsi
        mov edi, r15d
        mov edx, 15330802
        mov rcx, rax
        call draw_text
        push 110
        pop rsi
        mov edi, r15d
        mov edx, 11320525
        mov rcx, rbx
        call draw_text
        cmp dword[batch+12], 0
        je demo_LBB31_10
        cmp dword[batch+4156], 0
        jne demo_LBB31_13
        cmp qword[batch+4168], 0
        je demo_LBB31_15
demo_LBB31_13:
        mov rsi, qword[batch+4144]
        shr rsi, 10
        lea rdi, [rbp - 128]
        call append_count
        lea rsi, [demo_L_str_43]
        mov rdi, rax
        call append_words
        jmp demo_LBB31_14
demo_LBB31_2:
        test r15d, r15d
        je demo_LBB31_3
        mov eax, dword[batch]
        cmp eax, 4
        jne demo_LBB31_6
        lea r14, [demo_L_str_38]
        jmp demo_LBB31_7
demo_LBB31_10:
        lea rsi, [demo_L_str_42]
        lea rdi, [rbp - 128]
        call append_words
        mov esi, dword[batch+8]
        mov rdi, rax
        call append_count
demo_LBB31_14:
        push 12
        pop rdi
        lea rcx, [rbp - 128]
        mov esi, 134
        mov edx, 11320525
        call draw_text
demo_LBB31_15:
        lea rcx, [demo_L_str_44]
        push 12
        pop rdi
        mov esi, 276
        mov edx, 16766604
        call draw_text
        add rsp, 104
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB31_3:
        lea r14, [demo_L_str_37]
        jmp demo_LBB31_7
demo_LBB31_6:
        cmp eax, 3
        lea rax, [demo_L_str_39]
        lea r14, [demo_L_str_40]
        cmove r14, rax
        jmp demo_LBB31_7
od_paint_paste:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rcx, [ft_message]
        push 12
        pop rbx
        push 44
        pop rsi
        mov edi, ebx
        mov edx, 11397364
        call draw_text
        mov rcx, qword[transfer]
        add rcx, 24
        push 68
        pop rsi
        mov edi, ebx
        mov edx, 11320525
        call draw_text
        mov rax, qword[transfer]
        mov r12d, dword[rax + 20]
        xor r13d, r13d
        push 96
        pop r14
demo_LBB32_1:
        mov ecx, dword[rax + 16]
        cmp r13d, ecx
        jae demo_LBB32_3
        cmp r13d, 9
        jae demo_LBB32_3
        mov ecx, r12d
        lea r15, [rax + rcx]
        add r15, 16
        mov edi, ebx
        mov esi, r14d
        mov edx, 15330802
        mov rcx, r15
        call draw_text
        mov rdi, r15
        mov esi, 4096
        call ft_length
        and eax, -8
        add r12d, eax
        add r12d, 24
        inc r13d
        mov rax, qword[transfer]
        add r14d, 20
        jmp demo_LBB32_1
demo_LBB32_3:
        cmp ecx, 9
        jbe demo_LBB32_5
        lea rcx, [demo_L_str_24]
        push 12
        pop rdi
        mov esi, 276
        mov edx, 11320525
        call draw_text
demo_LBB32_5:
        lea rcx, [demo_L_str_45]
        push 12
        pop rdi
        mov esi, 298
        mov edx, 11320525
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp draw_text
od_edit_begin:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        test rdi, rdi
        je demo_LBB33_1
        mov r14, rdi
        lea rax, [rdi + 1]
demo_LBB33_6:
        movzx ecx, byte[rax - 1]
        cmp ecx, 47
        je demo_LBB33_8
        test ecx, ecx
        je demo_LBB33_2
        jmp demo_LBB33_9
demo_LBB33_8:
        mov r14, rax
demo_LBB33_9:
        inc rax
        jmp demo_LBB33_6
demo_LBB33_1:
        lea r14, [demo_L_str_46]
demo_LBB33_2:
        mov rdi, r14
        mov esi, 4096
        call ft_length
        xor edx, edx
        cmp eax, 4096
        cmove eax, edx
        lea rcx, [prompt]
demo_LBB33_3:
        cmp rax, rdx
        je demo_LBB33_10
        mov sil, byte[r14 + rdx]
        mov byte[rdx + rcx], sil
        inc rdx
        jmp demo_LBB33_3
demo_LBB33_10:
        xor edx, edx
        test ebx, ebx
        setne dl
        mov byte[rax + rcx], 0
        mov dword[caret], eax
        and dword[view_start], 0
        and dword[anchor], 0
        mov dword[single_component], edx
        and qword[edit_error], 0
        pop rbx
        pop r14
        pop rbp
        ret
od_edit_key:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r14d, edi
        test dl, 1
        jne demo_LBB34_9
demo_LBB34_1:
        test dl, 2
        je demo_LBB34_3
        push 1
        pop rsi
        mov edi, r14d
        call move_editor
        test eax, eax
        jne demo_LBB34_32
demo_LBB34_3:
        and qword[edit_error], 0
        mov edi, r14d
        xor esi, esi
        call move_editor
        test eax, eax
        jne demo_LBB34_32
        cmp r14d, 339
        je demo_LBB34_6
        cmp r14d, 14
        jne demo_LBB34_23
demo_LBB34_6:
        mov edi, dword[caret]
        cmp edi, dword[anchor]
        jne demo_LBB34_29
        cmp r14d, 14
        jne demo_LBB34_27
        call prev_char
        jmp demo_LBB34_28
demo_LBB34_9:
        cmp r14d, 30
        jne demo_LBB34_12
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov dword[caret], eax
        and dword[anchor], 0
demo_LBB34_11:
        and qword[edit_error], 0
        jmp demo_LBB34_32
demo_LBB34_12:
        lea eax, [r14 - 45]
        cmp eax, 1
        ja demo_LBB34_15
        mov eax, dword[caret]
        mov ebx, dword[anchor]
        cmp eax, ebx
        jne demo_LBB34_18
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov ebx, eax
        xor r15d, r15d
        jmp demo_LBB34_19
demo_LBB34_15:
        cmp r14d, 47
        jne demo_LBB34_1
        lea rdi, [name_shortcut.edit_scratch]
        mov esi, 4096
        call text_clip_read
        test rax, rax
        jle demo_LBB34_33
        lea rdi, [name_shortcut.edit_scratch]
        push 1
        pop rdx
        mov esi, eax
        jmp demo_LBB34_31
demo_LBB34_18:
        mov r15d, ebx
        cmovb r15d, eax
        cmova ebx, eax
demo_LBB34_19:
        mov esi, ebx
        sub esi, r15d
        jbe demo_LBB34_21
        mov eax, r15d
        lea rdi, [prompt]
        add rdi, rax
        call text_clip_push
        test rax, rax
        js demo_LBB34_34
demo_LBB34_21:
        cmp r14d, 45
        jne demo_LBB34_11
        mov dword[anchor], r15d
        mov dword[caret], ebx
        lea rdi, [demo_L_str_46]
        xor esi, esi
        xor edx, edx
        call replace_text
        jmp demo_LBB34_11
demo_LBB34_23:
        lea eax, [rbx - 32]
        cmp eax, 1114080
        setb al
        lea ecx, [rbx - 57344]
        cmp ecx, -2048
        setb cl
        and cl, al
        cmp cl, 1
        jne demo_LBB34_32
        cmp ebx, 128
        jae demo_LBB34_36
        push 1
        jmp demo_LBB34_26
demo_LBB34_27:
        call next_char
demo_LBB34_28:
        mov dword[anchor], eax
demo_LBB34_29:
        lea rdi, [demo_L_str_46]
        xor esi, esi
demo_LBB34_30:
        xor edx, edx
demo_LBB34_31:
        call replace_text
        jmp demo_LBB34_32
demo_LBB34_33:
        lea rax, [demo_L_str_95]
        jmp demo_LBB34_35
demo_LBB34_34:
        lea rax, [demo_L_str_94]
demo_LBB34_35:
        mov qword[edit_error], rax
demo_LBB34_32:
        lea rdi, [prompt]
        mov esi, 4096
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp ft_length
demo_LBB34_36:
        cmp ebx, 2048
        jae demo_LBB34_38
        push 2
demo_LBB34_26:
        pop rax
        jmp demo_LBB34_39
demo_LBB34_38:
        cmp ebx, 65536
        push 4
        pop rax
        sbb eax, 0
demo_LBB34_39:
        mov esi, eax
        mov rax, rsi
demo_LBB34_40:
        cmp rax, 1
        jbe demo_LBB34_42
        mov ecx, ebx
        and cl, 63
        or cl, -128
        mov byte[rbp + rax - 29], cl
        dec rax
        shr ebx, 6
        jmp demo_LBB34_40
demo_LBB34_42:
        cmp rsi, 1
        je demo_LBB34_45
        cmp esi, 2
        jne demo_LBB34_46
        mov eax, 192
        jmp demo_LBB34_47
demo_LBB34_45:
        xor eax, eax
        jmp demo_LBB34_47
demo_LBB34_46:
        xor eax, eax
        cmp esi, 3
        setne al
        or eax, 14
        shl eax, 4
demo_LBB34_47:
        or eax, ebx
        lea rdi, [rbp - 28]
        mov byte[rdi], al
        jmp demo_LBB34_30
move_editor:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, esi
        xor eax, eax
        cmp edi, 327
        je demo_LBB35_13
        cmp edi, 331
        je demo_LBB35_5
        cmp edi, 333
        je demo_LBB35_9
        cmp edi, 335
        jne demo_LBB35_16
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        jmp demo_LBB35_13
demo_LBB35_5:
        mov edi, dword[caret]
        test ebx, ebx
        jne demo_LBB35_8
        mov eax, dword[anchor]
        cmp eax, edi
        jne demo_LBB35_7
demo_LBB35_8:
        call prev_char
        jmp demo_LBB35_13
demo_LBB35_9:
        mov edi, dword[caret]
        test ebx, ebx
        jne demo_LBB35_12
        mov eax, dword[anchor]
        cmp eax, edi
        jne demo_LBB35_11
demo_LBB35_12:
        call next_char
demo_LBB35_13:
        mov dword[caret], eax
        test ebx, ebx
        jne demo_LBB35_15
        mov dword[anchor], eax
demo_LBB35_15:
        and qword[edit_error], 0
        push 1
        pop rax
demo_LBB35_16:
        add rsp, 8
        pop rbx
        pop rbp
        ret
demo_LBB35_7:
        cmova eax, edi
        jmp demo_LBB35_13
demo_LBB35_11:
        cmovb eax, edi
        jmp demo_LBB35_13
od_edit_click:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        movzx r14d, di
        lea eax, [r14 - 12]
        cmp eax, 616
        setae al
        add edi, -4325376
        cmp edi, 1310720
        setae cl
        or cl, al
        jne demo_LBB36_7
        add r14d, -8
        shr r14d, 3
        mov ebx, dword[view_start]
        lea r15, [prompt]
demo_LBB36_2:
        mov dword[caret], ebx
        test r14d, r14d
        je demo_LBB36_6
        mov edi, ebx
        cmp byte[rdi + r15], 0
        je demo_LBB36_6
        add rdi, r15
        call name_cells
        sub r14d, eax
        jb demo_LBB36_6
        mov edi, ebx
        call next_char
        mov ebx, eax
        jmp demo_LBB36_2
demo_LBB36_6:
        mov dword[anchor], ebx
demo_LBB36_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
od_paint_edit:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 344
        mov qword[rbp - 64], rdi
        test esi, esi
        mov dword[rbp - 48], esi
        je demo_LBB37_2
        lea rdi, [prompt]
        mov esi, 4096
        call ft_length
        mov r12d, eax
        mov dword[caret], eax
        and dword[view_start], 0
        mov dword[anchor], eax
        and qword[edit_error], 0
        jmp demo_LBB37_4
demo_LBB37_2:
        mov r15d, dword[view_start]
        mov r12d, dword[caret]
        cmp r15d, r12d
        jbe demo_LBB37_5
        and dword[view_start], 0
demo_LBB37_4:
        xor r15d, r15d
demo_LBB37_5:
        xor ebx, ebx
        lea r14, [prompt]
        mov r13d, r15d
demo_LBB37_6:
        cmp r13d, r12d
        jae demo_LBB37_9
        mov edi, r13d
        add rdi, r14
        call name_cells
        add ebx, eax
        mov edi, r13d
        call next_char
        mov r13d, eax
        jmp demo_LBB37_6
demo_LBB37_8:
        mov rdi, r13
        call name_cells
        sub ebx, eax
        mov edi, r15d
        call next_char
        mov r15d, eax
        mov dword[view_start], eax
demo_LBB37_9:
        mov r13d, r15d
        add r13, r14
        cmp ebx, 76
        ja demo_LBB37_8
        mov dword[rbp - 44], r12d
        mov qword[rbp - 72], rbx
        xor edi, edi
        push 76
        pop r12
        mov dword[rbp - 52], r15d
demo_LBB37_12:
        mov r14b, byte[r13]
        mov ebx, edi
        test r14b, r14b
        je demo_LBB37_19
        test r12d, r12d
        je demo_LBB37_19
        mov r15, rdi
        mov rdi, r13
        call name_cells
        mov rdi, r15
        mov r15d, dword[rbp - 52]
        sub r12d, eax
        jb demo_LBB37_19
        mov byte[rbp + rbx - 384], r14b
        lea ecx, [rdi + 1]
        xor eax, eax
demo_LBB37_16:
        cmp eax, 3
        je demo_LBB37_11
        mov dl, byte[r13 + rax + 1]
        cmp dl, -65
        jg demo_LBB37_11
        lea rsi, [rcx + rax]
        mov esi, esi
        mov byte[rbp + rsi - 384], dl
        inc rax
        jmp demo_LBB37_16
demo_LBB37_11:
        add edi, eax
        inc edi
        add r13, rax
        inc r13
        jmp demo_LBB37_12
demo_LBB37_19:
        mov ecx, dword[anchor]
        mov eax, dword[rbp - 44]
        cmp eax, ecx
        mov edx, ecx
        cmova edx, eax
        mov dword[rbp - 56], edx
        cmovb ecx, eax
        mov dword[rbp - 44], ecx
        mov byte[rbp + rbx - 384], 0
        xor ebx, ebx
        xor r14d, r14d
        xor r12d, r12d
demo_LBB37_20:
        cmp r15d, dword[rbp - 56]
        jae demo_LBB37_23
        mov edi, r15d
        lea rax, [prompt]
        add rdi, rax
        call name_cells
        mov r13d, eax
        add r13d, r12d
        cmp r13d, 76
        ja demo_LBB37_23
        mov edi, r15d
        call next_char
        mov r15d, eax
        cmp eax, dword[rbp - 44]
        cmovbe ebx, r13d
        cmovbe r14d, r13d
        mov r12d, r13d
        jmp demo_LBB37_20
demo_LBB37_23:
        sub r12d, r14d
        je demo_LBB37_25
        lea esi, [8*rbx + 12]
        shl r12d, 3
        push 66
        pop rdx
        push 20
        pop r8
        mov rdi, qword[rbp - 64]
        mov ecx, r12d
        mov r9d, 3165029
        call fill_box
demo_LBB37_25:
        push 12
        pop rdi
        push 68
        pop rsi
        lea rcx, [rbp - 384]
        mov edx, 15330802
        call draw_text
        cmp dword[rbp - 48], 0
        je demo_LBB37_26
        lea rcx, [demo_L_str_48]
        push 12
        pop rdi
        mov esi, 298
        mov edx, 11320525
        jmp demo_LBB37_30
demo_LBB37_26:
        mov eax, dword[caret]
        cmp eax, dword[anchor]
        jne demo_LBB37_28
        mov rax, qword[rbp - 72]
        lea esi, [8*rax + 12]
        push 68
        pop rdx
        push 1
        pop rcx
        push 16
        pop r8
        mov rdi, qword[rbp - 64]
        mov r9d, 11397364
        call fill_box
demo_LBB37_28:
        mov rax, qword[edit_error]
        test rax, rax
        mov ecx, 11320525
        mov edx, 16766604
        cmove edx, ecx
        lea rcx, [demo_L_str_47]
        cmovne rcx, rax
        push 12
        pop rdi
        mov esi, 298
demo_LBB37_30:
        call draw_text
        add rsp, 344
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
od_find_page:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdi
        mov r14d, esi
        xor r15d, r15d
demo_LBB38_1:
        cmp r14, r15
        je demo_LBB38_4
        mov rdi, rbx
        call matches_directory
        test eax, eax
        jne demo_LBB38_3
        inc r15
        add rbx, 1024
        jmp demo_LBB38_1
demo_LBB38_3:
        mov dword[od_focus_row], r15d
demo_LBB38_4:
        xor eax, eax
        cmp r15, r14
        setb al
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sort_utf8:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, r8d
        mov r14, rsi
        mov r15, rdi
        mov eax, r8d
        and eax, -2
        cmp r8d, 14
        setae dil
        cmp eax, 8
        sete r8b
        xor esi, esi
        or r8b, dil
        jne demo_LBB39_8
        cmp eax, 2
        jne demo_LBB39_3
        mov rdi, r15
        call sort_suffix
        mov r12, rax
        mov rdi, r14
        call sort_suffix
        mov rdi, r12
        mov rsi, rax
        call sort_text
        jmp demo_LBB39_5
demo_LBB39_3:
        cmp ebx, 4
        jb demo_LBB39_6
        cmp rcx, rdx
        seta al
        sbb al, 0
        movsx eax, al
demo_LBB39_5:
        test eax, eax
        jne demo_LBB39_7
demo_LBB39_6:
        mov rdi, r15
        mov rsi, r14
        call sort_text
demo_LBB39_7:
        mov esi, eax
        neg esi
        test bl, 1
        cmove esi, eax
demo_LBB39_8:
        mov eax, esi
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
sort_key:
        push rbp
        mov rbp, rsp
        mov eax, dword[od_order]
        cmp eax, 6
        je demo_LBB40_8
        cmp eax, 4
        je demo_LBB40_6
        cmp eax, 5
        je demo_LBB40_7
        cmp eax, 3
        jne demo_LBB40_4
        mov eax, dword[rdi + 28]
        jmp demo_LBB40_9
demo_LBB40_6:
        mov rax, qword[rdi + 8]
        jmp demo_LBB40_9
demo_LBB40_7:
        mov eax, dword[rdi + 1016]
        jmp demo_LBB40_9
demo_LBB40_8:
        movzx eax, word[rdi + 1020]
        jmp demo_LBB40_9
demo_LBB40_4:
        xor eax, eax
demo_LBB40_9:
        pop rbp
        ret
sort_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        lea rbx, [rbp - 40]
        mov qword[rbx], rdi
        lea r14, [rbp - 32]
        mov qword[r14], rsi
demo_LBB41_1:
        mov rdi, rbx
        call sort_letter
        mov r15d, eax
        mov rdi, r14
        call sort_letter
        test r15d, r15d
        je demo_LBB41_3
        cmp r15d, eax
        je demo_LBB41_1
demo_LBB41_3:
        sub r15d, eax
        mov eax, r15d
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
sort_suffix:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
demo_LBB42_1:
        movzx edx, byte[rax]
        cmp edx, 46
        je demo_LBB42_4
        test edx, edx
        je demo_LBB42_3
        jmp demo_LBB42_5
demo_LBB42_4:
        lea rcx, [rax + 1]
demo_LBB42_5:
        inc rax
        jmp demo_LBB42_1
demo_LBB42_3:
        test rcx, rcx
        cmovne rax, rcx
        pop rbp
        ret
sort_letter:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        lea rdx, [rax + 1]
        mov qword[rdi], rdx
        movzx ecx, byte[rax]
        lea esi, [rcx - 65]
        cmp sil, 25
        ja demo_LBB43_2
        or ecx, 32
        mov eax, ecx
        jmp demo_LBB43_6
demo_LBB43_2:
        mov esi, ecx
        and sil, -2
        cmp sil, -48
        jne demo_LBB43_5
        movzx edx, byte[rdx]
        mov esi, edx
        and esi, -64
        cmp esi, 128
        jne demo_LBB43_5
        shl ecx, 6
        and edx, 63
        add rax, 2
        mov qword[rdi], rax
        lea eax, [rcx + rdx]
        add eax, -13328
        cmp eax, 32
        lea eax, [rcx + rdx - 13280]
        lea ecx, [rcx + rdx - 13312]
        cmovb ecx, eax
        lea edx, [rcx + 53248]
        cmp ecx, 1
        mov eax, 53329
        cmovne eax, edx
        jmp demo_LBB43_6
demo_LBB43_5:
        mov eax, ecx
        shl eax, 8
        cmp cl, -48
        cmovb eax, ecx
demo_LBB43_6:
        pop rbp
        ret
ft_directory:
        xor eax, eax
        mov ecx, 0
        cmp esi, 3
        jb demo_LBB44_3
        mov dl, byte[rdi]
        add dl, -48
        mov ecx, 0
        cmp dl, 9
        ja demo_LBB44_3
        xor ecx, ecx
        cmp byte[rdi + 1], 58
        sete cl
        add ecx, ecx
demo_LBB44_3:
        cmp ecx, esi
        jae demo_LBB44_22
        mov edx, ecx
        cmp byte[rdi + rdx], 47
        jne demo_LBB44_22
        push rbp
        mov rbp, rsp
        push rbx
        mov edx, esi
        push 1
        pop r8
demo_LBB44_6:
        mov r9d, ecx
        lea r10d, [r9 + 1]
        cmp r10d, esi
        jae demo_LBB44_7
        mov r11d, r10d
        mov rcx, r11
demo_LBB44_9:
        cmp rdx, rcx
        je demo_LBB44_15
        movzx ebx, byte[rdi + rcx]
        cmp ebx, 47
        je demo_LBB44_16
        cmp ebx, 58
        je demo_LBB44_21
        cmp ebx, 92
        je demo_LBB44_21
        cmp bl, 32
        jb demo_LBB44_21
        inc rcx
        jmp demo_LBB44_9
demo_LBB44_15:
        mov ecx, edx
demo_LBB44_16:
        mov ebx, ecx
        sub ebx, r10d
        je demo_LBB44_21
        cmp byte[rdi + r11], 46
        jne demo_LBB44_6
        cmp ebx, 2
        je demo_LBB44_20
        cmp ebx, 1
        jne demo_LBB44_6
        jmp demo_LBB44_21
demo_LBB44_20:
        add r9d, 2
        cmp byte[rdi + r9], 46
        jne demo_LBB44_6
        jmp demo_LBB44_21
demo_LBB44_7:
        mov eax, r8d
demo_LBB44_21:
        pop rbx
        pop rbp
demo_LBB44_22:
        ret
ft_allocate:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 1
        pop rbx
        cmp qword[transfer], 0
        jne demo_LBB45_4
        mov edi, 1048576
        call ft_workspace
        test rax, rax
        jle demo_LBB45_2
        mov qword[transfer], rax
        jmp demo_LBB45_4
demo_LBB45_2:
        xor ebx, ebx
demo_LBB45_4:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop rbp
        ret
ft_name:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov rbx, rdi
        call ft_length
        test eax, eax
        sete dl
        cmp eax, r14d
        sete sil
        xor ecx, ecx
        or sil, dl
        je demo_LBB46_1
demo_LBB46_11:
        mov eax, ecx
        pop rbx
        pop r14
        pop rbp
        ret
demo_LBB46_1:
        cmp byte[rbx], 46
        jne demo_LBB46_5
        cmp eax, 1
        je demo_LBB46_11
        cmp eax, 2
        jne demo_LBB46_5
        cmp byte[rbx + 1], 46
        je demo_LBB46_11
demo_LBB46_5:
        mov edx, eax
        xor esi, esi
        mov rdi, 35184372090881
demo_LBB46_6:
        cmp rdx, rsi
        je demo_LBB46_7
        movzx r8d, byte[rbx + rsi]
        xor ecx, ecx
        lea r9d, [r8 - 47]
        cmp r9d, 45
        ja demo_LBB46_10
        bt rdi, r9
        jb demo_LBB46_11
demo_LBB46_10:
        inc rsi
        cmp r8b, 31
        ja demo_LBB46_6
        jmp demo_LBB46_11
demo_LBB46_7:
        mov ecx, eax
        jmp demo_LBB46_11
ft_join:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14, rdx
        mov r12, rsi
        mov r15, rdi
        mov rdi, rsi
        mov esi, 4096
        call ft_length
        lea ecx, [rax - 4096]
        cmp ecx, -4095
        jb demo_LBB47_1
        mov ecx, eax
        xor edx, edx
demo_LBB47_4:
        cmp rcx, rdx
        je demo_LBB47_5
        mov sil, byte[r12 + rdx]
        mov byte[r15 + rdx], sil
        inc rdx
        jmp demo_LBB47_4
demo_LBB47_5:
        cmp byte[r15 + rcx - 1], 47
        je demo_LBB47_7
        inc eax
        mov byte[r15 + rcx], 47
demo_LBB47_7:
        lea ecx, [rax + rbx]
        cmp ecx, 4095
        jbe demo_LBB47_8
demo_LBB47_1:
        xor eax, eax
demo_LBB47_2:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB47_8:
        inc ebx
        mov ecx, eax
        xor edx, edx
        push 1
        pop rax
demo_LBB47_9:
        cmp rbx, rdx
        je demo_LBB47_2
        mov sil, byte[r14 + rdx]
        lea edi, [rcx + rdx]
        mov byte[r15 + rdi], sil
        inc rdx
        jmp demo_LBB47_9
ft_number:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        push 10
        pop r14
        cmp esi, 10
        jb demo_LBB48_2
        mov eax, ebx
        xor edx, edx
        div r14d
        mov esi, eax
        call ft_number
        mov rdi, rax
demo_LBB48_2:
        mov eax, ebx
        xor edx, edx
        div r14d
        or dl, 48
        lea rax, [rdi + 1]
        mov byte[rdi], dl
        mov byte[rdi + 1], 0
        pop rbx
        pop r14
        pop rbp
        ret
batch_entry:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        mov rcx, qword[single_entry]
        test rcx, rcx
        jne demo_LBB49_2
        mov rcx, qword[positions]
        mov edx, esi
        mov ecx, dword[rcx + 4*rdx]
        shl rcx, 10
        add rcx, qword[snapshot]
demo_LBB49_2:
        mov rdx, qword[rcx + 8]
        mov qword[rax], rdx
        mov edx, dword[rcx + 28]
        mov dword[rax + 8], edx
        mov edx, dword[rcx]
        mov dword[rax + 12], edx
        add rcx, 32
        mov qword[rax + 16], rcx
        pop rbp
        ret
cross_volume:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea rdx, [source_path]
        push 12
        pop rbx
        mov esi, 844123478
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r14, rax
        lea rdx, [dest_path]
        mov esi, 844123478
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rcx, r14
        or rcx, rax
        setns cl
        cmp r14, rax
        setne al
        and al, cl
        movzx eax, al
        pop rbx
        pop r14
        pop rbp
        ret
repaint_due:
        push rbp
        mov rbp, rsp
        call clock_ticks
        mov rdx, rax
        sub rdx, qword[batch+4184]
        xor ecx, ecx
        cmp rdx, 5
        jb demo_LBB51_2
        mov qword[batch+4184], rax
        push 1
        pop rcx
demo_LBB51_2:
        mov eax, ecx
        pop rbp
        ret
join_path:
        mov r9d, -4095
demo_LBB52_1:
        lea r8d, [r9 + 4095]
        mov al, byte[rsi + r8]
        test al, al
        je demo_LBB52_3
        mov byte[rdi + r8], al
        inc r9d
        jmp demo_LBB52_1
demo_LBB52_3:
        xor eax, eax
        cmp r9d, -4094
        jb demo_LBB52_10
        mov cl, byte[rdx]
        test cl, cl
        je demo_LBB52_10
        cmp byte[rdi + r8 - 1], 47
        je demo_LBB52_7
        add r9d, 4096
        mov byte[rdi + r8], 47
        mov cl, byte[rdx]
        mov r8d, r9d
demo_LBB52_7:
        cmp cl, 46
        jne demo_LBB52_13
        movzx esi, byte[rdx + 1]
        test esi, esi
        je demo_LBB52_9
        cmp esi, 46
        jne demo_LBB52_13
        cmp byte[rdx + 2], 0
        je demo_LBB52_10
demo_LBB52_13:
        push rbp
        mov rbp, rsp
        mov esi, r8d
demo_LBB52_14:
        inc rdx
        test cl, cl
        je demo_LBB52_20
        movzx r8d, cl
        cmp r8d, 47
        je demo_LBB52_21
        cmp r8d, 92
        je demo_LBB52_21
        cmp cl, 58
        je demo_LBB52_21
        cmp rsi, 4094
        ja demo_LBB52_21
        mov byte[rdi + rsi], cl
        inc rsi
        mov cl, byte[rdx]
        jmp demo_LBB52_14
demo_LBB52_20:
        mov byte[rdi + rsi], 0
        push 1
        pop rax
demo_LBB52_21:
        pop rbp
        ret
demo_LBB52_9:
        mov eax, esi
demo_LBB52_10:
        ret
replace_text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r12d, edx
        mov r15d, esi
        mov rbx, rdi
        lea r14, [prompt]
        mov rdi, r14
        mov esi, 4096
        call ft_length
        mov ecx, dword[caret]
        mov edi, dword[anchor]
        cmp ecx, edi
        mov edx, edi
        cmovb edx, ecx
        mov r8d, edi
        cmova r8d, ecx
        mov esi, r15d
        mov r9d, eax
        sub r9d, r8d
        add r9d, edx
        mov r10d, 4096
        sub r10, r9
        cmp r10, rsi
        jbe demo_LBB53_1
        test r12d, r12d
        setne r11b
        mov r9d, dword[single_component]
        test r9d, r9d
        setne r10b
        and r10b, r11b
        xor r11d, r11d
        mov r12, 35184372090881
demo_LBB53_3:
        cmp rsi, r11
        je demo_LBB53_12
        movzx r13d, byte[rbx + r11]
        cmp r13d, 32
        jb demo_LBB53_9
        cmp r13b, 127
        je demo_LBB53_9
        test r10b, r10b
        je demo_LBB53_11
        add r13d, -47
        cmp r13d, 45
        ja demo_LBB53_11
        bt r12, r13
        jb demo_LBB53_9
demo_LBB53_11:
        inc r11
        jmp demo_LBB53_3
demo_LBB53_1:
        lea rax, [demo_L_str_96]
        jmp demo_LBB53_10
demo_LBB53_9:
        test r9d, r9d
        lea rcx, [demo_L_str_98]
        lea rax, [demo_L_str_97]
        cmove rax, rcx
        jmp demo_LBB53_10
demo_LBB53_12:
        lea r9d, [rdx + r15]
        cmp r9d, r8d
        jbe demo_LBB53_16
        lea r10d, [rax + 1]
        mov r11d, r8d
        add r15d, eax
        add r15d, edx
        sub r15d, r8d
demo_LBB53_14:
        cmp r10, r11
        jbe demo_LBB53_17
        mov al, byte[r10 + r14 - 1]
        dec r10
        mov r8d, r15d
        mov byte[r8 + r14], al
        dec r15d
        jmp demo_LBB53_14
demo_LBB53_16:
        jae demo_LBB53_17
        mov r10d, r9d
demo_LBB53_23:
        cmp r8d, eax
        ja demo_LBB53_17
        mov r11d, r8d
        mov r11b, byte[r11 + r14]
        mov r15d, r10d
        mov byte[r15 + r14], r11b
        inc r8d
        inc r10d
        jmp demo_LBB53_23
demo_LBB53_17:
        cmp rdi, rcx
        cmovb rcx, rdi
        xor eax, eax
demo_LBB53_18:
        cmp rsi, rax
        je demo_LBB53_19
        mov dil, byte[rbx + rax]
        lea r8d, [rcx + rax]
        mov byte[r8 + r14], dil
        inc rax
        jmp demo_LBB53_18
demo_LBB53_19:
        cmp dword[view_start], edx
        jbe demo_LBB53_21
        mov dword[view_start], edx
demo_LBB53_21:
        mov dword[anchor], r9d
        mov dword[caret], r9d
        xor eax, eax
demo_LBB53_10:
        mov qword[edit_error], rax
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
prev_char:
        push rbp
        mov rbp, rsp
        test edi, edi
        je demo_LBB54_1
        mov eax, edi
        mov ecx, edi
        dec rcx
        lea rdx, [prompt]
demo_LBB54_3:
        test ecx, ecx
        je demo_LBB54_1
        mov esi, ecx
        dec rcx
        dec eax
        cmp byte[rsi + rdx], -64
        jl demo_LBB54_3
        jmp demo_LBB54_5
demo_LBB54_1:
        xor eax, eax
demo_LBB54_5:
        pop rbp
        ret
next_char:
        push rbp
        mov rbp, rsp
        mov eax, edi
        mov edx, edi
        lea rcx, [prompt]
        cmp byte[rdx + rcx], 0
        je demo_LBB55_2
demo_LBB55_1:
        inc eax
        cmp byte[rax + rcx], -64
        jl demo_LBB55_1
demo_LBB55_2:
        pop rbp
        ret
name_cells:
        push rbp
        mov rbp, rsp
        mov cl, byte[rdi]
        add cl, 29
        push 1
        pop rax
        cmp cl, 6
        ja demo_LBB56_3
        cmp byte[rdi + 1], -65
        jg demo_LBB56_3
        xor eax, eax
        cmp byte[rdi + 2], -64
        setl al
        inc eax
demo_LBB56_3:
        pop rbp
        ret
        align 4
od_paint.tabs.rel:
        dd demo_L_str-od_paint.tabs.rel
        dd demo_L_str_1-od_paint.tabs.rel
        dd demo_L_str_2-od_paint.tabs.rel
demo_L_str:
        db 68,105,115,107,115,0
demo_L_str_1:
        db 83,111,114,116,0
demo_L_str_2:
        db 70,105,108,116,101,114,0
        align 4
od_paint.sort_items.rel:
        dd demo_L_str_3-od_paint.sort_items.rel
        dd demo_L_str_4-od_paint.sort_items.rel
        dd demo_L_str_5-od_paint.sort_items.rel
        dd demo_L_str_6-od_paint.sort_items.rel
        dd demo_L_str_7-od_paint.sort_items.rel
        dd demo_L_str_8-od_paint.sort_items.rel
        dd demo_L_str_9-od_paint.sort_items.rel
        dd demo_L_str_10-od_paint.sort_items.rel
demo_L_str_3:
        db 78,97,109,101,0
demo_L_str_4:
        db 84,121,112,101,0
demo_L_str_5:
        db 68,97,116,101,0
demo_L_str_6:
        db 83,105,122,101,0
demo_L_str_7:
        db 79,114,105,103,105,110,97,108,32,111,114,100,101,114,0
demo_L_str_8:
        db 67,114,101,97,116,101,100,0
demo_L_str_9:
        db 65,99,99,101,115,115,101,100,0
demo_L_str_10:
        db 82,101,118,101,114,115,101,32,111,114,100,101,114,0
demo_L_str_11:
        db 70,111,108,100,101,114,115,32,111,110,108,121,0
demo_L_str_12:
        db 79,110,108,121,32,115,117,112,112,111,114,116,101,100,0
demo_L_str_13:
        db 42,46,42,32,45,32,115,104,111,119,32,97,108,108,0
demo_L_str_14:
        db 91,120,93,0
demo_L_str_15:
        db 78,111,32,101,110,116,114,105,101,115,32,116,111,32,109,97,114,107,46,0
demo_L_str_16:
        db 67,97,110,110,111,116,32,114,101,97,100,32,102,111,108,100,101,114,46,32,82,101,102,114,101,115,104,32,119,105,116,104,32,67,116,114,108,43,82,46,0
demo_L_str_17:
        db 67,97,110,110,111,116,32,108,111,97,100,32,115,101,108,101,99,116,105,111,110,46,32,67,104,101,99,107,32,102,111,108,100,101,114,32,115,105,122,101,32,97,110,100,32,97,118,97,105,108,97,98,108,101,32,109,101,109,111,114,121,46,0
demo_L_str_18:
        db 70,111,108,100,101,114,32,99,104,97,110,103,101,100,46,32,82,101,102,114,101,115,104,32,119,105,116,104,32,67,116,114,108,43,82,46,0
demo_L_str_19:
        db 77,111,118,101,32,0
demo_L_str_20:
        db 67,111,112,121,32,0
demo_L_str_21:
        db 68,101,108,101,116,101,32,0
demo_L_str_22:
        db 32,109,97,114,107,101,100,32,105,116,101,109,115,32,105,110,99,108,117,100,105,110,103,32,102,111,108,100,101,114,32,99,111,110,116,101,110,116,115,63,0
demo_L_str_23:
        db 32,109,97,114,107,101,100,32,105,116,101,109,115,32,116,111,32,97,110,32,101,120,105,115,116,105,110,103,32,102,111,108,100,101,114,0
demo_L_str_24:
        db 46,46,46,0
demo_L_str_25:
        db 67,104,111,111,115,101,32,97,110,32,101,120,105,115,116,105,110,103,32,100,101,115,116,105,110,97,116,105,111,110,32,102,111,108,100,101,114,46,0
demo_L_str_26:
        db 78,111,32,101,110,116,114,105,101,115,32,116,111,32,112,114,111,99,101,115,115,46,0
demo_L_str_27:
        db 67,97,110,110,111,116,32,97,108,108,111,99,97,116,101,32,99,108,105,112,98,111,97,114,100,32,108,105,115,116,46,0
demo_L_str_28:
        db 67,97,110,99,101,108,108,101,100,46,0
demo_L_str_29:
        db 83,116,111,112,112,101,100,32,97,102,116,101,114,32,0
demo_L_str_30:
        db 32,111,102,32,0
demo_L_str_31:
        db 32,97,116,32,0
demo_L_str_32:
        db 77,111,118,101,100,32,0
demo_L_str_33:
        db 67,111,112,105,101,100,32,0
demo_L_str_34:
        db 68,101,108,101,116,101,100,32,0
demo_L_str_35:
        db 32,109,97,114,107,101,100,32,105,116,101,109,115,46,0
demo_L_str_36:
        db 87,97,105,116,105,110,103,32,102,111,114,32,100,105,115,107,0
demo_L_str_37:
        db 67,104,101,99,107,105,110,103,0
demo_L_str_38:
        db 67,111,112,121,105,110,103,0
demo_L_str_39:
        db 77,111,118,105,110,103,0
demo_L_str_40:
        db 68,101,108,101,116,105,110,103,0
demo_L_str_41:
        db 67,111,109,112,108,101,116,101,100,32,0
demo_L_str_42:
        db 67,104,101,99,107,101,100,32,0
demo_L_str_43:
        db 32,75,105,66,32,112,114,111,99,101,115,115,101,100,0
demo_L_str_44:
        db 69,115,99,32,32,67,97,110,99,101,108,0
demo_L_str_45:
        db 69,110,116,101,114,32,99,111,110,102,105,114,109,115,46,32,69,115,99,32,99,97,110,99,101,108,115,46,0
demo_L_str_46:
        db 1 dup 0
demo_L_str_47:
        db 69,78,84,69,82,32,67,111,110,102,105,114,109,32,32,32,69,83,67,32,67,97,110,99,101,108,32,32,32,67,116,114,108,43,65,32,65,108,108,32,32,32,67,116,114,108,43,67,32,67,111,112,121,32,32,32,67,116,114,108,43,88,32,67,117,116,32,32,32,67,116,114,108,43,86,0
demo_L_str_48:
        db 69,78,84,69,82,32,67,111,110,102,105,114,109,32,32,32,69,83,67,32,67,97,110,99,101,108,0
demo_L_str_49:
        db 73,110,118,97,108,105,100,32,115,111,117,114,99,101,32,112,97,116,104,46,0
demo_L_str_50:
        db 70,105,108,101,32,108,105,115,116,32,116,111,111,32,108,97,114,103,101,46,32,83,101,108,101,99,116,32,102,101,119,101,114,32,101,110,116,114,105,101,115,46,0
demo_L_str_51:
        db 83,101,108,101,99,116,32,102,105,108,101,115,32,111,114,32,102,111,108,100,101,114,115,32,102,105,114,115,116,46,0
demo_L_str_52:
        db 67,97,110,110,111,116,32,112,117,116,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
demo_L_str_53:
        db 67,117,116,32,115,101,108,101,99,116,101,100,32,105,116,101,109,115,46,32,67,116,114,108,43,86,32,116,111,32,109,111,118,101,46,0
demo_L_str_54:
        db 67,111,112,105,101,100,32,102,105,108,101,32,108,105,115,116,46,32,67,116,114,108,43,86,32,116,111,32,112,97,115,116,101,46,0
demo_L_str_55:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,32,102,111,114,32,99,108,105,112,98,111,97,114,100,46,0
demo_L_str_56:
        db 78,111,32,117,115,97,98,108,101,32,102,105,108,101,32,108,105,115,116,32,111,110,32,99,108,105,112,98,111,97,114,100,46,0
demo_L_str_57:
        db 77,101,100,105,97,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
demo_L_str_58:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,111,108,100,101,114,46,0
demo_L_str_59:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,108,105,115,116,46,0
demo_L_str_60:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,104,101,114,101,63,0
demo_L_str_61:
        db 32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,115,32,104,101,114,101,63,0
demo_L_str_62:
        db 68,111,110,101,46,0
demo_L_str_63:
        db 32,0
demo_L_str_64:
        db 32,99,111,109,112,108,101,116,101,100,46,0
demo_L_str_65:
        db 32,105,116,101,109,46,0
demo_L_str_66:
        db 32,105,116,101,109,115,46,0
demo_L_str_67:
        db 67,108,105,112,98,111,97,114,100,32,99,104,97,110,103,101,100,46,32,80,97,115,116,101,32,97,103,97,105,110,46,0
demo_L_str_68:
        db 84,97,114,103,101,116,32,115,97,118,101,100,46,32,67,104,101,99,107,32,115,111,117,114,99,101,46,0
demo_L_str_69:
        db 70,111,108,100,101,114,32,114,101,109,111,118,101,100,46,32,67,104,101,99,107,32,100,105,115,107,32,115,112,97,99,101,46,0
demo_L_str_70:
        db 70,111,108,100,101,114,32,111,114,32,116,114,97,110,115,102,101,114,32,105,115,32,105,110,32,117,115,101,46,0
demo_L_str_71:
        db 68,101,115,116,105,110,97,116,105,111,110,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,0
demo_L_str_72:
        db 70,111,108,100,101,114,32,111,112,101,114,97,116,105,111,110,32,115,116,111,112,112,101,100,46,0
demo_L_str_73:
        db 79,112,101,114,97,116,105,111,110,32,102,97,105,108,101,100,46,0
demo_L_str_74:
        db 73,110,118,97,108,105,100,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,110,97,109,101,46,0
demo_L_str_75:
        db 73,110,118,97,108,105,100,32,102,105,108,101,32,112,97,116,104,46,0
demo_L_str_76:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,67,111,112,121,32,116,104,101,32,115,101,108,101,99,116,105,111,110,32,97,103,97,105,110,46,0
demo_L_str_77:
        db 67,97,110,110,111,116,32,109,111,118,101,32,97,32,114,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
demo_L_str_78:
        db 68,101,115,116,105,110,97,116,105,111,110,32,97,108,114,101,97,100,121,32,101,120,105,115,116,115,46,32,78,111,32,102,105,108,101,115,32,111,118,101,114,119,114,105,116,116,101,110,46,0
demo_L_str_79:
        db 67,97,110,110,111,116,32,99,104,101,99,107,32,100,101,115,116,105,110,97,116,105,111,110,46,0
demo_L_str_80:
        db 83,111,117,114,99,101,32,99,104,97,110,103,101,100,46,32,82,101,102,114,101,115,104,32,119,105,116,104,32,67,116,114,108,43,82,46,0
demo_L_str_81:
        db 82,101,97,100,45,111,110,108,121,32,105,116,101,109,46,0
demo_L_str_82:
        db 83,101,108,101,99,116,105,111,110,32,105,110,99,108,117,100,101,115,32,97,32,114,101,97,100,45,111,110,108,121,32,101,110,116,114,121,46,0
demo_L_str_83:
        db 73,110,118,97,108,105,100,32,100,101,115,116,105,110,97,116,105,111,110,32,112,97,116,104,46,0
demo_L_str_84:
        db 70,105,108,101,32,101,120,99,101,101,100,115,32,70,65,84,51,50,32,115,105,122,101,32,108,105,109,105,116,46,0
demo_L_str_85:
        db 67,97,110,110,111,116,32,111,112,101,110,32,115,111,117,114,99,101,46,0
demo_L_str_86:
        db 67,97,110,110,111,116,32,115,116,97,103,101,32,99,111,112,121,46,0
demo_L_str_87:
        db 83,111,117,114,99,101,32,114,101,97,100,32,102,97,105,108,101,100,46,0
demo_L_str_88:
        db 67,111,112,121,32,119,114,105,116,101,32,102,97,105,108,101,100,46,0
demo_L_str_89:
        db 83,111,117,114,99,101,32,108,101,110,103,116,104,32,99,104,97,110,103,101,100,46,0
demo_L_str_90:
        db 83,111,117,114,99,101,32,105,115,32,105,110,32,117,115,101,46,0
demo_L_str_91:
        db 67,97,110,110,111,116,32,99,111,109,109,105,116,32,109,111,118,101,46,0
demo_L_str_92:
        db 67,97,110,110,111,116,32,112,117,98,108,105,115,104,32,99,111,112,121,46,0
demo_L_str_93:
        db 67,104,101,99,107,105,110,103,32,99,108,105,112,98,111,97,114,100,32,102,105,108,101,32,108,105,115,116,46,46,46,0
demo_L_str_94:
        db 67,111,117,108,100,32,110,111,116,32,99,111,112,121,32,116,104,101,32,116,101,120,116,46,0
demo_L_str_95:
        db 67,97,110,110,111,116,32,112,97,115,116,101,32,116,104,105,115,32,99,108,105,112,98,111,97,114,100,32,105,116,101,109,32,97,115,32,116,101,120,116,46,0
demo_L_str_96:
        db 84,101,120,116,32,116,111,111,32,108,111,110,103,46,0
demo_L_str_97:
        db 69,110,116,101,114,32,97,32,115,105,110,103,108,101,32,110,97,109,101,32,119,105,116,104,111,117,116,32,115,101,112,97,114,97,116,111,114,115,46,0
demo_L_str_98:
        db 79,110,108,121,32,115,105,110,103,108,101,45,108,105,110,101,32,116,101,120,116,32,105,115,32,97,108,108,111,119,101,100,46,0
align 16
demo_initial:
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 4
od_marked:
        dd 0
        align 16
od_focus:
        rb 4096
        align 4
total:
        rb 4
        align 4
od_focus_row:
        dd 0
        align 4
folders_only:
        rb 4
        align 16
volumes:
        rb 740
        align 4
items:
        rb 4
        align 4
cursor:
        rb 4
        align 4
od_menu:
        dd 0
        align 4
od_order:
        dd 0
        align 4
reverse_order:
        rb 4
        align 4
od_show_all:
        dd 0
        align 16
od_marks:
        rb 65027
        align 16
batch_title:
        rb 96
        align 8
job_dir:
        rb 8
        align 8
job_dest:
        rb 8
        align 8
single_entry:
        rb 8
        align 8
spare_rows:
        rb 8
        align 8
batch:
        rb 4192
        align 16
source_path:
        rb 4096
        align 16
dest_path:
        rb 4096
        align 4
single_row:
        rb 4
        align 4
od_completed:
        dd 0
        align 4
dialog:
        rb 4
        align 4
od_running:
        dd 0
        align 8
status:
        rb 8
        align 16
batch_text:
        rb 160
        align 16
ft_message:
        rb 96
        align 8
transfer:
        rb 8
        align 4
caret:
        rb 4
        align 16
prompt:
        rb 4096
        align 4
view_start:
        rb 4
        align 4
anchor:
        rb 4
        align 8
edit_error:
        rb 8
        align 8
od_compare:
        dq 0
        align 8
media_generation:
        dq 0
        align 8
snapshot:
        rb 8
        align 8
positions:
        rb 8
        align 4
ft_used:
        rb 4
        align 16
ft_source:
        rb 4096
        align 8
ft_seen:
        rb 8
        align 16
batch_message:
        rb 128
        align 16
ft_target:
        rb 4096
        align 16
read_buffer:
        rb 16384
        align 4
single_component:
        rb 4
        align 16
name_shortcut.edit_scratch:
        rb 8192
align 16
demo_rw:
        rb demo_initial_end - demo_initial
assert $ <= 0x1007fc000
end virtual
