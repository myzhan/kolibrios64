; Generated native x86-64 assembly.
editor_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rdi
        mov edi, 640
        mov esi, 400
        call blank
        test eax, eax
        je animage_LBB0_185
        lea r14, [cursor_files]
        xor r13d, r13d
        push 13
        pop r15
        push 1
        pop r12
animage_LBB0_2:
        cmp r13, 56
        je animage_LBB0_6
        mov esi, 177
        mov r8d, 766
        mov rdi, r15
        mov rdx, r14
        mov rcx, r12
        call native_call
        test rax, rax
        jle animage_LBB0_5
        lea rcx, [cursors]
        mov qword[r13 + rcx], rax
animage_LBB0_5:
        add r13, 8
        add r14, 766
        jmp animage_LBB0_2
animage_LBB0_6:
        mov dword[brush], 1
        mov al, byte[rbx]
        cmp al, 34
        jne animage_LBB0_10
        mov rdi, rbx
        call count
        mov r14d, eax
        lea eax, [r14 - 3]
        cmp eax, 4094
        ja animage_LBB0_11
        mov eax, r14d
        cmp byte[rbx + rax - 1], 34
        jne animage_LBB0_11
        inc rbx
        add r14d, -2
        lea r15, [edit]
        mov rdi, r15
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        mov byte[r14 + r15], 0
        mov al, byte[edit]
        mov rbx, r15
animage_LBB0_10:
        test al, al
        je animage_LBB0_14
animage_LBB0_11:
        mov rdi, rbx
        call count
        cmp eax, 4095
        ja animage_LBB0_13
        mov rdi, rbx
        call load_file
        test eax, eax
        jne animage_LBB0_14
animage_LBB0_13:
        lea rax, [animage_L_str]
        mov qword[status], rax
animage_LBB0_14:
        call draw
animage_LBB0_15:
        cmp byte[quit], 1
        je animage_LBB0_180
        call pick_pending
        test eax, eax
        je animage_LBB0_21
        call pick_result
        test rax, rax
        je animage_LBB0_21
        mov rdi, rax
        call load_file
        test eax, eax
        jne animage_LBB0_20
        lea rax, [animage_L_str]
        mov qword[status], rax
animage_LBB0_20:
        call draw
animage_LBB0_21:
        cmp dword[dragging], 0
        jne animage_LBB0_23
        call pick_pending
        push 5
        pop rdx
        test eax, eax
        je animage_LBB0_24
animage_LBB0_23:
        push 2
        pop rdx
animage_LBB0_24:
        push 15
        pop rdi
        push 7
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        test r15b, 1
        je animage_LBB0_88
        call editor_key
        mov ebx, eax
        test bx, bx
        js animage_LBB0_87
        mov eax, ebx
        shr eax, 8
        movzx r12d, ax
        mov r13d, dword[modal]
        cmp r12d, 1
        jne animage_LBB0_32
        test r13d, r13d
        jne animage_LBB0_35
        cmp dword[menu], 0
        jne animage_LBB0_35
        test byte[sel], 1
        jne animage_LBB0_35
        cmp dword[poly], 0
        jne animage_LBB0_35
        mov byte[quit], 1
        jmp animage_LBB0_87
animage_LBB0_32:
        movzx edi, bl
        test r13d, r13d
        je animage_LBB0_36
        cmp r12d, 28
        jne animage_LBB0_42
        call accept
        jmp animage_LBB0_87
animage_LBB0_35:
        and dword[dragging], 0
        and dword[poly], 0
        and dword[menu], 0
        mov byte[sel], 0
        and dword[modal], 0
        jmp animage_LBB0_87
animage_LBB0_36:
        cmp dword[dragging], 0
        jne animage_LBB0_87
        bt ebx, 26
        jb animage_LBB0_53
        xor ecx, ecx
        lea rsi, [zoom_key.keys]
animage_LBB0_39:
        cmp rcx, 6
        je animage_LBB0_71
        movsx edx, byte[rcx + rsi]
        cmp edi, edx
        je animage_LBB0_69
        inc rcx
        jmp animage_LBB0_39
animage_LBB0_42:
        cmp r12d, 15
        jne animage_LBB0_45
        cmp r13d, 2
        jne animage_LBB0_45
        xor byte[dimension_field], 1
        jmp animage_LBB0_87
animage_LBB0_45:
        mov qword[rbp - 48], rdi
        cmp dword[dimension_field], 0
        lea r14, [height_text]
        lea rax, [width_text]
        cmove r14, rax
        cmp r13d, 1
        lea rax, [edit]
        cmove r14, rax
        mov rdi, r14
        call count
        mov ecx, eax
        cmp r12d, 14
        jne animage_LBB0_51
        test eax, eax
        je animage_LBB0_51
        dec rcx
        mov esi, 4294967295
animage_LBB0_48:
        mov rax, rcx
        and rax, rsi
        je animage_LBB0_50
        mov dl, byte[r14 + rax]
        and dl, -64
        dec rcx
        cmp dl, -128
        je animage_LBB0_48
animage_LBB0_50:
        mov byte[r14 + rax], 0
        jmp animage_LBB0_87
animage_LBB0_51:
        cmp r12d, 339
        jne animage_LBB0_64
        mov byte[r14], 0
        jmp animage_LBB0_87
animage_LBB0_53:
        cmp ax, 21
        je animage_LBB0_85
        movzx eax, ax
        cmp eax, 24
        je animage_LBB0_162
        cmp eax, 49
        je animage_LBB0_168
        cmp eax, 31
        je animage_LBB0_166
        cmp eax, 37
        je animage_LBB0_167
        cmp eax, 44
        je animage_LBB0_83
        cmp eax, 45
        je animage_LBB0_161
        cmp eax, 46
        je animage_LBB0_165
        cmp eax, 47
        je animage_LBB0_164
        cmp eax, 30
        jne animage_LBB0_87
        push 1
        pop rdi
        push 6
        jmp animage_LBB0_163
animage_LBB0_64:
        mov r8, qword[rbp - 48]
        lea esi, [r8 - 32]
        cmp r13d, 1
        push 5
        pop rdx
        mov edi, 4095
        cmove edx, edi
        cmp esi, 94
        ja animage_LBB0_87
        cmp eax, edx
        jae animage_LBB0_87
        cmp r13d, 1
        je animage_LBB0_68
        add r8d, -48
        cmp r8d, 9
        ja animage_LBB0_87
animage_LBB0_68:
        mov byte[r14 + rcx], bl
        mov byte[r14 + rcx + 1], 0
        jmp animage_LBB0_87
animage_LBB0_69:
        test ecx, ecx
        js animage_LBB0_71
        and dword[pan_y], 0
        mov dword[zoom_index], ecx
        and dword[pan_x], 0
animage_LBB0_71:
        cmp ax, 60
        je animage_LBB0_80
        movzx eax, ax
        cmp eax, 328
        je animage_LBB0_77
        cmp eax, 336
        je animage_LBB0_79
        cmp eax, 333
        je animage_LBB0_78
        cmp eax, 331
        jne animage_LBB0_81
        add dword[pan_x], -20
        jmp animage_LBB0_81
animage_LBB0_77:
        add dword[pan_y], -20
        jmp animage_LBB0_81
animage_LBB0_78:
        add dword[pan_x], 20
        jmp animage_LBB0_81
animage_LBB0_79:
        add dword[pan_y], 20
        jmp animage_LBB0_81
animage_LBB0_80:
        xor edi, edi
        push 2
        pop rsi
        call action
animage_LBB0_81:
        cmp bl, 25
        je animage_LBB0_85
        movzx eax, bl
        cmp eax, 26
        jne animage_LBB0_87
animage_LBB0_83:
        push 1
        pop rdi
animage_LBB0_84:
        xor esi, esi
        jmp animage_LBB0_86
animage_LBB0_85:
        push 1
        pop rdi
        mov esi, edi
        jmp animage_LBB0_86
animage_LBB0_161:
        push 1
        pop rdi
        push 4
        jmp animage_LBB0_163
animage_LBB0_162:
        xor edi, edi
        push 1
        jmp animage_LBB0_163
animage_LBB0_164:
        push 1
        pop rdi
        push 3
        jmp animage_LBB0_163
animage_LBB0_165:
        push 1
        pop rdi
        push 2
        jmp animage_LBB0_163
animage_LBB0_166:
        and ebx, 50331648
        cmp ebx, 1
        push 3
        pop rsi
        sbb esi, 0
        xor edi, edi
        jmp animage_LBB0_86
animage_LBB0_167:
        push 1
        pop rdi
        push 7
animage_LBB0_163:
        pop rsi
animage_LBB0_86:
        call action
animage_LBB0_87:
        call draw
animage_LBB0_88:
        test r15, r15
        je animage_LBB0_91
        test r15b, 6
        jne animage_LBB0_91
        cmp dword[dragging], 0
        je animage_LBB0_15
animage_LBB0_91:
        call pointer_state
        mov r15, rax
        test r15d, r15d
        js animage_LBB0_110
        mov r13, r15
        shr r13, 32
        movzx ebx, r15w
        mov r14d, r15d
        shr r14d, 16
        mov edi, ebx
        mov esi, r14d
        call hover
        mov edi, dword[menu]
        mov esi, dword[modal]
        mov ecx, dword[tool]
        lea r12d, [rbx - 3]
        cmp r12d, 552
        mov dword[rbp - 48], eax
        ja animage_LBB0_111
        lea edx, [r15 - 4849664]
        cmp edx, 18546687
        ja animage_LBB0_111
        mov edx, r13d
        and edx, 512
        je animage_LBB0_111
        test edi, edi
        jne animage_LBB0_111
        test esi, esi
        jne animage_LBB0_111
        cmp ecx, 11
        jne animage_LBB0_111
        and dword[dragging], 0
        mov byte[sel], 0
animage_LBB0_99:
        call draw
animage_LBB0_100:
        mov eax, dword[dragging]
animage_LBB0_101:
        cmp eax, 2
        jne animage_LBB0_103
        imul r12d, dword[width]
        mov eax, r12d
        cdq
        mov ecx, 553
        idiv ecx
        mov ecx, eax
        mov eax, dword[zoom_index]
        lea rdx, [zooms]
        mov esi, dword[rdx + 4*rax]
        add esi, esi
        mov eax, 553
        xor edx, edx
        idiv esi
        sub ecx, eax
        mov dword[pan_x], ecx
        call draw
        mov eax, dword[dragging]
animage_LBB0_103:
        cmp eax, 3
        jne animage_LBB0_105
        add r14d, -74
        imul r14d, dword[height]
        mov eax, r14d
        cdq
        mov ecx, 283
        idiv ecx
        mov ecx, eax
        mov eax, dword[zoom_index]
        lea rdx, [zooms]
        mov esi, dword[rdx + 4*rax]
        add esi, esi
        mov eax, 283
        xor edx, edx
        idiv esi
        sub ecx, eax
        mov dword[pan_y], ecx
        call draw
        mov eax, dword[dragging]
animage_LBB0_105:
        cmp dword[rbp - 48], 0
        je animage_LBB0_108
        mov ecx, r13d
        and ecx, 256
        or eax, ecx
        jne animage_LBB0_108
        call draw
animage_LBB0_108:
        test r13b, 1
        jne animage_LBB0_15
        and dword[dragging], 0
        jmp animage_LBB0_15
animage_LBB0_110:
        and dword[dragging], 0
        push -1
        pop rdi
        mov esi, edi
        call hover
        jmp animage_LBB0_15
animage_LBB0_111:
        bt r13d, 8
        jb animage_LBB0_119
        mov eax, dword[dragging]
        cmp eax, 1
        jne animage_LBB0_101
        mov eax, dword[zoom_index]
        lea rdx, [zooms]
        mov esi, dword[rdx + 4*rax]
        mov eax, r12d
        cdq
        idiv esi
        add eax, dword[pan_x]
        mov edi, dword[width]
        dec edi
        cmp eax, edi
        cmovl edi, eax
        test eax, eax
        mov r8d, 0
        cmovs edi, r8d
        lea eax, [r14 - 74]
        cdq
        idiv esi
        add eax, dword[pan_y]
        mov esi, dword[height]
        dec esi
        cmp eax, esi
        cmovl esi, eax
        test eax, eax
        cmovs esi, r8d
        cmp edi, dword[last_x]
        jne animage_LBB0_117
        cmp esi, dword[last_y]
        jne animage_LBB0_117
        test r13b, 1
        je animage_LBB0_100
        cmp ecx, 2
        jne animage_LBB0_100
animage_LBB0_117:
        xor edx, edx
animage_LBB0_118:
        call stroke
        jmp animage_LBB0_99
animage_LBB0_119:
        test esi, esi
        lea r8, [menu_x]
        je animage_LBB0_123
        lea ecx, [rbx - 218]
        cmp ecx, 59
        ja animage_LBB0_135
        lea ecx, [r14 - 154]
        cmp ecx, 22
        ja animage_LBB0_135
        call accept
        jmp animage_LBB0_99
animage_LBB0_123:
        cmp r15d, 1179647
        ja animage_LBB0_129
        push 4
        pop rax
        mov ecx, eax
animage_LBB0_125:
        dec ecx
        js animage_LBB0_129
        mov edx, ecx
        mov edx, dword[r8 + 4*rdx]
        cmp edx, ebx
        jg animage_LBB0_128
        lea esi, [rdx + 49]
        add edx, 84
        cmp eax, 3
        cmovne edx, esi
        cmp edx, ebx
        jg animage_LBB0_144
animage_LBB0_128:
        mov eax, ecx
        jmp animage_LBB0_125
animage_LBB0_129:
        test edi, edi
        je animage_LBB0_139
        and dword[menu], 0
        dec edi
        mov eax, dword[r8 + 4*rdi]
        cmp eax, ebx
        jg animage_LBB0_99
        cmp r15d, 1245184
        jb animage_LBB0_99
        add eax, 104
        cmp eax, ebx
        jle animage_LBB0_99
        lea rax, [lengths]
        imul eax, dword[rax + 4*rdi], 18
        add eax, 19
        cmp eax, r14d
        jle animage_LBB0_99
        lea eax, [r14 - 19]
        xor edx, edx
        push 18
        pop rcx
        div ecx
        mov esi, eax
        call action
        jmp animage_LBB0_99
animage_LBB0_135:
        lea ecx, [r14 - 95]
        cmp ecx, 44
        ja animage_LBB0_99
        add ebx, -219
        cmp ebx, 102
        ja animage_LBB0_99
        cmp esi, 2
        jne animage_LBB0_99
        xor eax, eax
        cmp r15d, 7864320
        setae al
        mov dword[dimension_field], eax
        jmp animage_LBB0_99
animage_LBB0_139:
        and qword[status], 0
        cmp r12d, 415
        ja animage_LBB0_145
        lea eax, [r14 - 24]
        cmp eax, 19
        ja animage_LBB0_145
        mov eax, r12d
        xor edx, edx
        mov cx, 22
        div cx
        cmp dx, 18
        ja animage_LBB0_99
        cmp r12d, 263
        ja animage_LBB0_159
        movzx eax, ax
        mov dword[tool], eax
        and dword[poly], 0
        jmp animage_LBB0_99
animage_LBB0_144:
        cmp edi, eax
        mov ecx, 0
        cmove eax, ecx
        mov dword[menu], eax
        jmp animage_LBB0_99
animage_LBB0_145:
        lea eax, [r14 - 48]
        cmp eax, 21
        ja animage_LBB0_148
        cmp r12d, 94
        ja animage_LBB0_154
        movzx eax, r12b
        mov cl, 19
        div cl
        inc al
        movzx eax, al
        mov dword[brush], eax
        jmp animage_LBB0_99
animage_LBB0_148:
        cmp r12d, 552
        ja animage_LBB0_151
        lea eax, [r14 - 357]
        cmp eax, 18
        ja animage_LBB0_151
        mov dword[dragging], 2
        jmp animage_LBB0_99
animage_LBB0_151:
        lea ecx, [r14 - 74]
        add ebx, -556
        cmp ebx, 18
        ja animage_LBB0_169
        cmp ecx, 282
        ja animage_LBB0_169
        mov dword[dragging], 3
        jmp animage_LBB0_99
animage_LBB0_154:
        lea eax, [rbx - 107]
        cmp eax, 44
        ja animage_LBB0_174
        push 10
        pop r15
        mov rdi, r15
        push 1
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov rbx, rax
        mov rax, 4850179238772342784
        xor rbx, rax
        mov rdi, r15
        push 14
        pop rsi
        mov rdx, rbx
        push 1
        pop rcx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle animage_LBB0_179
        mov ecx, dword[ink]
        mov dword[rax], ecx
        mov byte[rbp - 80], 64
        push 60
        pop rcx
        lea rax, [rbp - 79]
        lea rsi, [pick_color.digits]
animage_LBB0_157:
        cmp rcx, -4
        je animage_LBB0_176
        mov rdx, rbx
        shr rdx, cl
        and edx, 15
        mov dl, byte[rdx + rsi]
        mov byte[rax], dl
        inc rax
        add rcx, -4
        jmp animage_LBB0_157
animage_LBB0_159:
        lea eax, [rbx - 289]
        cmp eax, 43
        ja animage_LBB0_99
        add ebx, -311
        xor edi, edi
        cmp ebx, 22
        setb dil
        call reflect
        jmp animage_LBB0_99
animage_LBB0_168:
        xor edi, edi
        jmp animage_LBB0_84
animage_LBB0_169:
        cmp r12d, 552
        ja animage_LBB0_99
        cmp ecx, 282
        ja animage_LBB0_99
        mov eax, dword[zoom_index]
        lea rdx, [zooms]
        mov esi, dword[rdx + 4*rax]
        mov eax, r12d
        cdq
        idiv esi
        mov edi, eax
        add edi, dword[pan_x]
        mov eax, ecx
        cdq
        idiv esi
        cmp edi, dword[width]
        jge animage_LBB0_99
        add eax, dword[pan_y]
        cmp eax, dword[height]
        jge animage_LBB0_99
        mov dword[dragging], 1
        mov esi, eax
        push 1
        pop rdx
        jmp animage_LBB0_118
animage_LBB0_174:
        add ebx, -177
        cmp ebx, 113
        ja animage_LBB0_99
        movzx eax, bl
        mov cl, 19
        div cl
        movzx eax, al
        and dword[pan_y], 0
        mov dword[zoom_index], eax
        and dword[pan_x], 0
        jmp animage_LBB0_99
animage_LBB0_176:
        mov byte[rbp - 63], 0
        push 10
        pop rdi
        push 26
        pop rsi
        lea rdx, [animage_L_str_48]
        lea rcx, [rbp - 80]
        xor r8d, r8d
        call native_call
        test rax, rax
        js animage_LBB0_179
        mov rdi, rax
        call color_dialog_wait
        mov rcx, rax
        and rcx, -16777216
        cmp rcx, 16777216
        jne animage_LBB0_99
        and eax, 16777215
        mov dword[ink], eax
        jmp animage_LBB0_99
animage_LBB0_179:
        lea rax, [animage_L_str_47]
        mov qword[status], rax
        jmp animage_LBB0_99
animage_LBB0_180:
        xor r14d, r14d
        push 13
        pop rbx
animage_LBB0_181:
        cmp r14, 56
        je animage_LBB0_185
        lea rax, [cursors]
        mov rdx, qword[r14 + rax]
        test rdx, rdx
        je animage_LBB0_184
        mov esi, 179
        mov rdi, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
animage_LBB0_184:
        add r14, 8
        jmp animage_LBB0_181
animage_LBB0_185:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
blank:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14d, esi
        mov r15d, edi
        lea eax, [r15 - 1]
        lea ecx, [r14 - 1]
        or ecx, eax
        xor ebx, ebx
        cmp ecx, 4095
        ja animage_LBB1_8
        mov edx, r14d
        imul edx, r15d
        cmp edx, 2097152
        ja animage_LBB1_8
        shl edx, 4
        add edx, 28
        xor ebx, ebx
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js animage_LBB1_3
        mov qword[arena], rax
        mov edi, r15d
        mov esi, r14d
        call install
        mov eax, dword[area]
        mov rcx, qword[canvas]
        xor edx, edx
animage_LBB1_5:
        cmp rax, rdx
        je animage_LBB1_6
        mov dword[rcx + 4*rdx], 16777215
        inc rdx
        jmp animage_LBB1_5
animage_LBB1_6:
        mov byte[filename], 0
        push 1
        pop rbx
        xor eax, eax
        jmp animage_LBB1_7
animage_LBB1_3:
        lea rax, [animage_L_str_1]
animage_LBB1_7:
        mov qword[status], rax
animage_LBB1_8:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
count:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
animage_LBB2_1:
        inc eax
        cmp byte[rdi + rax], 0
        jne animage_LBB2_1
        pop rbp
        ret
load_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        mov r14, rdi
        xor ebx, ebx
        push 4
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r12, rax
        test r12d, r12d
        js animage_LBB3_74
        mov qword[rbp - 248], r14
        mov r14d, dword[stride]
        shl r14, 4
        add r14, 28
        mov r15d, r12d
        xor r13d, r13d
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, r15
        xor edx, edx
        xor r8d, r8d
        call native_call
        cmp rax, 13
        jl animage_LBB3_70
        mov rbx, rax
        xor r13d, r13d
        push 7
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js animage_LBB3_70
        lea rsi, [rbp - 148]
        push 13
        pop rdx
        mov edi, r12d
        call read_exact
        test eax, eax
        je animage_LBB3_70
        cmp dword[rbp - 148], 944130375
        jne animage_LBB3_5
        movzx esi, word[rbp - 142]
        movzx edx, word[rbp - 140]
        lea eax, [rsi - 1]
        lea ecx, [rdx - 1]
        or ecx, eax
        cmp ecx, 4095
        ja animage_LBB3_70
        mov eax, edx
        imul eax, esi
        cmp eax, 2097152
        ja animage_LBB3_70
        mov qword[rbp - 88], rsi
        lea eax, [4*rsi]
        mov qword[rbp - 72], rdx
        mov edi, edx
        imul rdi, rax
        add rdi, r14
        call k64_image_resize
        test rax, rax
        js animage_LBB3_70
        mov qword[rbp - 120], rax
        add rax, r14
        mov qword[rbp - 112], rax
        mov rcx, qword[rbp - 88]
        mov dword[rbp - 104], ecx
        mov rcx, qword[rbp - 72]
        mov dword[rbp - 100], ecx
        lea rdx, [rbp - 148]
        mov edi, r12d
        mov rsi, rbx
        mov rcx, rax
        call decode_editor_gif
        mov r13d, eax
        jmp animage_LBB3_70
animage_LBB3_5:
        xor ebx, ebx
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, r15
        xor edx, edx
        xor r8d, r8d
        call native_call
        cmp rax, 8
        jl animage_LBB3_25
        mov r13, rax
        xor ebx, ebx
        push 7
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne animage_LBB3_25
        cmp r13, 54
        push 54
        pop rdx
        cmovl rdx, r13
        lea rsi, [rbp - 208]
        mov edi, r12d
        call read_exact
        test eax, eax
        je animage_LBB3_8
        mov eax, dword[rbp - 208]
        mov ecx, dword[rbp - 204]
        mov edx, eax
        xor edx, 1196314761
        mov esi, ecx
        xor esi, 169478669
        or esi, edx
        sete sil
        jne animage_LBB3_10
        cmp r13, 54
        jb animage_LBB3_8
        mov ecx, dword[rbp - 192]
        mov edi, dword[rbp - 188]
        bswap ecx
        bswap edi
        jmp animage_LBB3_30
animage_LBB3_10:
        cmp ax, 19778
        je animage_LBB3_28
        movzx edx, ax
        cmp edx, 55551
        jne animage_LBB3_13
        lea rcx, [rbp - 120]
        mov edi, r12d
        mov rsi, r13
        mov rdx, r14
        mov r8d, 4096
        mov r9d, 2097152
        call k64_jpeg_file
        jmp animage_LBB3_20
animage_LBB3_28:
        cmp r13, 54
        jb animage_LBB3_8
        mov ecx, dword[rbp - 190]
        mov edi, dword[rbp - 186]
animage_LBB3_30:
        mov edx, edi
        neg edx
        cmovs edx, edi
        test sil, sil
        cmovne edx, edi
        lea eax, [rcx - 4097]
        xor ebx, ebx
        cmp eax, -4096
        jb animage_LBB3_25
        test edx, edx
        je animage_LBB3_25
        cmp edx, 4096
        ja animage_LBB3_25
        mov eax, edx
        imul eax, ecx
        cmp eax, 2097152
        ja animage_LBB3_25
        mov dword[rbp - 44], edi
        mov byte[rbp - 88], sil
        mov eax, ecx
        mov esi, edx
        mov qword[rbp - 240], rax
        mov qword[rbp - 64], rsi
        imul rax, rsi
        mov dword[rbp - 72], edx
        lea rdi, [r14 + 4*rax]
        mov rbx, rcx
        call k64_image_resize
        test rax, rax
        js animage_LBB3_8
        mov qword[rbp - 120], rax
        mov dword[rbp - 104], ebx
        mov edi, dword[rbp - 72]
        mov dword[rbp - 100], edi
        add rax, r14
        mov qword[rbp - 112], rax
        cmp byte[rbp - 88], 0
        mov rcx, rbx
        je animage_LBB3_37
        mov edi, r12d
        mov rsi, r13
        mov rdx, rax
        mov r8d, dword[rbp - 44]
        call decode_png
        test eax, eax
        sete bl
        jmp animage_LBB3_25
animage_LBB3_13:
        cmp eax, 2771273
        je animage_LBB3_16
        cmp eax, 1886218599
        je animage_LBB3_17
        cmp eax, 704662861
        jne animage_LBB3_19
animage_LBB3_16:
        lea rcx, [rbp - 120]
        mov edi, r12d
        mov rsi, r13
        mov rdx, r14
        mov r8d, 4096
        mov r9d, 2097152
        call k64_tiff_file
        jmp animage_LBB3_20
animage_LBB3_37:
        mov edx, dword[rbp - 194]
        cmp rdx, 40
        jb animage_LBB3_8
        mov esi, dword[rbp - 198]
        lea r8, [rdx + 14]
        xor ebx, ebx
        mov qword[rbp - 128], rsi
        cmp r8, rsi
        ja animage_LBB3_25
        cmp word[rbp - 182], 1
        jne animage_LBB3_25
        cmp dword[rbp - 178], 0
        jne animage_LBB3_25
        movzx r9d, word[rbp - 180]
        movzx r10d, r9w
        mov esi, dword[rbp - 186]
        mov dword[rbp - 132], esi
        mov esi, r10d
        and esi, -17
        mov r11d, r10d
        mov qword[rbp - 88], r11
        cmp esi, 8
        je animage_LBB3_44
        xor ebx, ebx
        cmp r10d, 32
        ja animage_LBB3_25
        mov rsi, rcx
        mov r11d, r10d
        mov rcx, 4294967314
        mov r10, qword[rbp - 88]
        bt rcx, r10
        mov rcx, rsi
        mov r10d, r11d
        jae animage_LBB3_25
animage_LBB3_44:
        mov esi, ecx
        imul esi, r10d
        add esi, 31
        shr esi, 3
        and esi, -4
        mov qword[rbp - 232], rsi
        mov r11, qword[rbp - 64]
        imul r11, rsi
        add r11, qword[rbp - 128]
        xor ebx, ebx
        cmp r11, r13
        ja animage_LBB3_25
        mov dword[rbp - 44], r10d
        mov qword[rbp - 216], rax
        mov qword[rbp - 224], rcx
        mov qword[rbp - 56], r15
        mov word[rbp - 74], r9w
        cmp r9w, 8
        ja animage_LBB3_51
        mov ebx, dword[rbp - 162]
        push 1
        pop rsi
        mov ecx, dword[rbp - 44]
        shl esi, cl
        test ebx, ebx
        cmove ebx, esi
        cmp ebx, esi
        ja animage_LBB3_47
        lea r13d, [4*rbx]
        add r8, r13
        cmp r8, qword[rbp - 128]
        ja animage_LBB3_47
        add edx, 14
        push 7
        pop rdi
        mov rsi, qword[rbp - 56]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js animage_LBB3_47
        lea rsi, [palette]
        mov edi, r12d
        mov edx, r13d
        call read_exact
        test eax, eax
        je animage_LBB3_47
animage_LBB3_51:
        xor eax, eax
        mov qword[rbp - 64], rax
        push 7
        pop rdi
        mov rsi, qword[rbp - 56]
        mov rdx, qword[rbp - 128]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js animage_LBB3_47
        push -1
        pop r15
        mov ecx, dword[rbp - 44]
        shl r15d, cl
        not r15d
        mov r13d, ecx
        shr r13d, 3
animage_LBB3_53:
        mov rax, qword[rbp - 64]
        cmp eax, dword[rbp - 72]
        je animage_LBB3_54
        mov edi, r12d
        lea rsi, [row_bytes]
        mov rdx, qword[rbp - 232]
        call read_exact
        test eax, eax
        je animage_LBB3_55
        mov rcx, qword[rbp - 64]
        mov eax, ecx
        not eax
        add eax, dword[rbp - 72]
        cmp dword[rbp - 132], 0
        cmovle eax, ecx
        imul eax, dword[rbp - 224]
        mov rcx, qword[rbp - 216]
        lea rax, [rcx + 4*rax]
        xor edx, edx
        lea rsi, [row_bytes+2]
        xor edi, edi
        mov r10, qword[rbp - 240]
        movzx r11d, word[rbp - 74]
animage_LBB3_59:
        cmp r10, rdi
        je animage_LBB3_65
        cmp r11w, 24
        jb animage_LBB3_62
        movzx r8d, word[rsi - 2]
        movzx ecx, byte[rsi]
        shl ecx, 16
        or ecx, r8d
        jmp animage_LBB3_64
animage_LBB3_62:
        mov r9d, edx
        and r9d, 7
        add r9d, dword[rbp - 44]
        mov ecx, edx
        shr ecx, 3
        lea r8, [row_bytes]
        movzx r8d, byte[rcx + r8]
        mov cl, 8
        sub cl, r9b
        shr r8d, cl
        and r8d, r15d
        cmp r8d, ebx
        jae animage_LBB3_55
        mov ecx, r8d
        lea r8, [palette]
        mov ecx, dword[r8 + 4*rcx]
        mov r8d, 16777215
        and ecx, r8d
animage_LBB3_64:
        mov dword[rax + 4*rdi], ecx
        inc rdi
        add rsi, r13
        add rdx, qword[rbp - 88]
        jmp animage_LBB3_59
animage_LBB3_65:
        mov rax, qword[rbp - 64]
        inc eax
        mov qword[rbp - 64], rax
        jmp animage_LBB3_53
animage_LBB3_17:
        cmp ecx, 1717794848
        jne animage_LBB3_19
        lea rcx, [rbp - 120]
        mov edi, r12d
        mov rsi, r13
        mov rdx, r14
        mov r8d, 4096
        mov r9d, 2097152
        call k64_xcf_file
        jmp animage_LBB3_20
animage_LBB3_19:
        lea rcx, [rbp - 120]
        mov edi, r12d
        mov rsi, r13
        mov rdx, r14
        call k64_xbm_file
animage_LBB3_20:
        test eax, eax
        je animage_LBB3_21
animage_LBB3_8:
        xor ebx, ebx
animage_LBB3_25:
        movzx r13d, bl
animage_LBB3_70:
        xor ebx, ebx
        push 6
        pop rdi
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r13d, r13d
        je animage_LBB3_72
        lea rdi, [rbp - 120]
        mov eax, dword[rdi + 16]
        mov esi, dword[rdi + 20]
        imul rsi, rax
        shl rsi, 4
        add rsi, 28
        mov rdx, r14
        call k64_install_image
        test eax, eax
        je animage_LBB3_73
animage_LBB3_72:
        mov rdi, r14
        call k64_image_resize
        jmp animage_LBB3_74
animage_LBB3_73:
        mov rax, qword[rbp - 120]
        mov qword[arena], rax
        mov edi, dword[rbp - 104]
        mov esi, dword[rbp - 100]
        call install
        lea rdi, [filename]
        mov rsi, qword[rbp - 248]
        call copy_name
        and qword[status], 0
        push 1
        pop rax
        mov ebx, eax
animage_LBB3_74:
        mov eax, ebx
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
animage_LBB3_21:
        mov eax, dword[rbp - 104]
        test eax, eax
        je animage_LBB3_8
        xor ebx, ebx
        cmp eax, 4096
        ja animage_LBB3_25
        mov ecx, dword[rbp - 100]
        lea edx, [rcx - 1]
        cmp edx, 4095
        ja animage_LBB3_25
        imul ecx, eax
        cmp ecx, 2097153
        setb bl
        jmp animage_LBB3_25
animage_LBB3_47:
        xor ebx, ebx
        jmp animage_LBB3_56
animage_LBB3_54:
        mov eax, dword[rbp - 72]
        mov qword[rbp - 64], rax
animage_LBB3_55:
        mov rax, qword[rbp - 64]
        cmp eax, dword[rbp - 72]
        setae bl
animage_LBB3_56:
        mov r15, qword[rbp - 56]
        jmp animage_LBB3_25
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov eax, dword[zoom_index]
        lea rcx, [zooms]
        mov r13d, dword[rcx + 4*rax]
        mov ecx, dword[pan_x]
        mov esi, dword[width]
        lea eax, [r13 + 552]
        cdq
        idiv r13d
        sub esi, eax
        xor r14d, r14d
        test esi, esi
        cmovle esi, r14d
        cmp ecx, esi
        cmovl esi, ecx
        test ecx, ecx
        cmovs esi, r14d
        mov dword[pan_x], esi
        mov ecx, dword[pan_y]
        mov esi, dword[height]
        lea eax, [r13 + 282]
        cdq
        idiv r13d
        sub esi, eax
        test esi, esi
        cmovle esi, r14d
        cmp ecx, esi
        cmovl esi, ecx
        test ecx, ecx
        cmovs esi, r14d
        mov dword[pan_y], esi
        xor edi, edi
        xor esi, esi
        mov edx, 575
        mov ecx, 376
        mov r8d, 14011851
        call box
        push 20
        pop rcx
        xor edi, edi
        xor esi, esi
        mov edx, 575
        mov r8d, 15132390
        call box
        lea r12, [menu_x]
        lea r15, [reltable.draw]
        push 5
        pop rbx
animage_LBB4_1:
        cmp r14, 16
        je animage_LBB4_2
        mov edi, dword[r14 + r12]
        add edi, 5
        movsxd rdx, dword[r14 + r15]
        add rdx, r15
        mov esi, ebx
        xor ecx, ecx
        call draw_label
        add r14, 4
        jmp animage_LBB4_1
animage_LBB4_2:
        lea r8, [tools_atlas]
        push 2
        pop rdi
        push 23
        pop rsi
        push 46
        pop rcx
        mov dword[rbp - 44], esi
        mov edx, 417
        call pixmap
        mov eax, dword[zoom_index]
        imul edi, eax, 19
        add edi, 177
        imul rax, rax, 1512
        lea r8, [zoom_atlas]
        add r8, rax
        push 48
        pop r12
        push 18
        pop r14
        push 21
        pop r15
        mov esi, r12d
        mov edx, r14d
        mov ecx, r15d
        call pixmap
        mov r8d, dword[ink]
        mov edi, 130
        mov esi, r12d
        mov edx, r15d
        mov ecx, r15d
        call box
        push 26
        pop rsi
        push 53
        pop rbx
        mov edi, 500
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 8947848
        mov r9d, 16777215
        call border
        mov edi, 500
        mov esi, r12d
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 8947848
        mov r9d, 16777215
        call border
        lea rdx, [animage_L_str_2]
        push 31
        pop r15
        xor r14d, r14d
        mov edi, 505
        mov esi, r15d
        xor ecx, ecx
        call draw_label
        mov esi, dword[hover_x]
        lea r12, [rbp - 60]
        mov rdi, r12
        call digits
        mov edi, 519
        mov esi, r15d
        mov rdx, r12
        xor ecx, ecx
        call draw_label
        lea rdx, [animage_L_str_3]
        mov edi, 505
        mov esi, ebx
        xor ecx, ecx
        call draw_label
        mov esi, dword[hover_y]
        mov rdi, r12
        call digits
        mov edi, 519
        mov esi, ebx
        mov rdx, r12
        xor ecx, ecx
        call draw_label
        mov rdi, 4301428964
animage_LBB4_3:
        cmp r14, 283
        je animage_LBB4_20
        mov eax, r14d
        cdq
        idiv r13d
        mov ecx, eax
        add ecx, dword[pan_y]
        cmp ecx, dword[height]
        jge animage_LBB4_20
        mov r8, qword[canvas]
        xor esi, esi
animage_LBB4_6:
        cmp rsi, 553
        je animage_LBB4_19
        mov eax, esi
        cdq
        idiv r13d
        add eax, dword[pan_x]
        mov edx, dword[width]
        cmp eax, edx
        jge animage_LBB4_19
        imul edx, ecx
        add edx, eax
        movsxd rdx, edx
        mov edx, dword[r8 + 4*rdx]
        cmp byte[sel], 1
        jne animage_LBB4_18
        mov r9d, dword[x1]
        cmp eax, r9d
        jl animage_LBB4_18
        mov r10d, dword[x2]
        cmp eax, r10d
        jg animage_LBB4_18
        mov r11d, dword[y1]
        cmp ecx, r11d
        jl animage_LBB4_18
        mov ebx, dword[y2]
        cmp ecx, ebx
        jg animage_LBB4_18
        cmp eax, r9d
        je animage_LBB4_17
        cmp eax, r10d
        je animage_LBB4_17
        cmp ecx, r11d
        je animage_LBB4_17
        cmp ecx, ebx
        jne animage_LBB4_18
animage_LBB4_17:
        lea eax, [r14 + rsi]
        mov r9d, edx
        xor r9d, 16777215
        test al, 2
        cmove edx, r9d
animage_LBB4_18:
        mov dword[rdi + 4*rsi], edx
        inc rsi
        jmp animage_LBB4_6
animage_LBB4_19:
        inc r14
        add rdi, 2300
        jmp animage_LBB4_3
animage_LBB4_20:
        push 3
        pop rdi
        push 15
        pop r14
        mov esi, 359
        mov edx, 553
        mov ecx, r14d
        mov r8d, 8947848
        mov r9d, 13421772
        call border
        push 74
        pop rsi
        mov edi, 558
        mov edx, r14d
        mov ecx, 283
        mov r8d, 8947848
        mov r9d, 13421772
        call border
        mov esi, dword[width]
        imul esi, r13d
        mov eax, 305809
        xor edx, edx
        idiv esi
        mov ecx, 549
        cmp eax, ecx
        cmovl ecx, eax
        cmp ecx, 13
        push 12
        pop rdi
        cmovl ecx, edi
        mov r8d, dword[height]
        imul r8d, r13d
        mov eax, 80089
        xor edx, edx
        idiv r8d
        mov r14d, 279
        cmp eax, r14d
        cmovl r14d, eax
        cmp r14d, 13
        cmovl r14d, edi
        mov eax, dword[pan_x]
        imul eax, r13d
        imul eax, eax, 549
        cdq
        idiv esi
        lea edi, [rax + 5]
        push 11
        pop r15
        mov esi, 361
        mov edx, ecx
        mov ecx, r15d
        mov r8d, 11184810
        call box
        mov eax, dword[pan_y]
        imul eax, r13d
        imul eax, eax, 279
        imul r13d, dword[height]
        cdq
        idiv r13d
        lea esi, [rax + 76]
        mov edi, 560
        mov edx, r15d
        mov ecx, r14d
        mov r8d, 11184810
        call box
        mov rdx, qword[status]
        test rdx, rdx
        lea rbx, [menu_x]
        je animage_LBB4_22
        push 5
        pop rsi
        mov edi, 253
        mov ecx, 8921600
        call draw_label
animage_LBB4_22:
        mov ecx, dword[menu]
        test ecx, ecx
        je animage_LBB4_26
        mov r12, rcx
        dec r12d
        mov ebx, dword[rbx + 4*r12]
        lea rax, [lengths]
        mov r15d, dword[rax + 4*r12]
        imul ecx, r15d, 18
        add ecx, 2
        push 18
        pop rsi
        push 104
        pop rdx
        mov edi, ebx
        mov r8d, 8947848
        mov r9d, 15790320
        call border
        add ebx, 6
        mov dword[rbp - 48], ebx
        shl r12, 2
        xor r13d, r13d
        test r15d, r15d
        cmovle r15d, r13d
        shl r15, 3
        lea rbx, [reltable.draw.49]
animage_LBB4_24:
        cmp r15, r13
        je animage_LBB4_26
        movsxd rax, dword[r12 + rbx]
        add rax, r13
        mov rdx, qword[rbx + rax]
        mov edi, dword[rbp - 48]
        mov r14d, dword[rbp - 44]
        mov esi, r14d
        xor ecx, ecx
        call draw_label
        add r14d, 18
        mov dword[rbp - 44], r14d
        add r13, 8
        jmp animage_LBB4_24
animage_LBB4_26:
        mov eax, dword[modal]
        dec eax
        cmp eax, 1
        ja animage_LBB4_32
        push 96
        pop rdi
        push 83
        pop rsi
        push 108
        pop rcx
        mov edx, 365
        mov r8d, 7829367
        mov r9d, 15263460
        call border
        cmp dword[modal], 1
        jne animage_LBB4_29
        lea rdx, [animage_L_str_4]
        push 110
        pop rdi
        push 93
        pop rsi
        xor r14d, r14d
        xor ecx, ecx
        call draw_label
        push 109
        pop rdi
        push 111
        pop rsi
        push 20
        pop rcx
        mov edx, 338
        mov r8d, 7829367
        mov r9d, 16777215
        call border
        lea rbx, [edit]
        mov rdi, rbx
        call count
        sub eax, 53
        cmovb eax, r14d
        add rbx, rax
        push 113
        pop rdi
        push 117
        pop rsi
        mov rdx, rbx
        jmp animage_LBB4_30
animage_LBB4_29:
        lea rdx, [animage_L_str_5]
        push 110
        pop r15
        push 101
        pop rsi
        mov edi, r15d
        xor ecx, ecx
        call draw_label
        lea rdx, [animage_L_str_6]
        push 126
        pop r14
        mov edi, r15d
        mov esi, r14d
        xor ecx, ecx
        call draw_label
        cmp dword[dimension_field], 0
        mov ebx, 2258858
        mov r15d, 8947848
        mov r8d, 8947848
        cmove r8d, ebx
        push 95
        pop rsi
        push 102
        pop r12
        push 20
        pop r13
        mov edi, 219
        mov edx, r12d
        mov ecx, r13d
        mov r9d, 16777215
        call border
        cmp dword[dimension_field], 1
        cmove r15d, ebx
        push 120
        pop rsi
        mov edi, 219
        mov edx, r12d
        mov ecx, r13d
        mov r8d, r15d
        mov r9d, 16777215
        call border
        lea rdx, [width_text]
        mov edi, 225
        push 101
        pop rsi
        xor ecx, ecx
        call draw_label
        lea rdx, [height_text]
        mov edi, 225
        mov esi, r14d
animage_LBB4_30:
        xor ecx, ecx
        call draw_label
        push 60
        pop rdx
        push 23
        pop rcx
        mov edi, 218
        mov esi, 154
        mov r8d, 7829367
        mov r9d, 13421772
        call border
        lea rdx, [animage_L_str_7]
        mov edi, 241
        mov esi, 161
        xor ecx, ecx
        call draw_label
        mov rdx, qword[status]
        test rdx, rdx
        je animage_LBB4_32
        push 109
        pop rdi
        mov esi, 179
        mov ecx, 8921600
        call draw_label
animage_LBB4_32:
        mov edi, 575
        mov esi, 376
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
hover:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r14d, edi
        mov eax, dword[menu]
        or eax, dword[modal]
        sete al
        add r14d, -3
        cmp r14d, 553
        setb cl
        add ebx, -74
        cmp ebx, 283
        setb r12b
        and r12b, cl
        and r12b, al
        cmp r12b, 1
        jne animage_LBB5_1
        mov eax, dword[tool]
        cmp eax, 6
        push 6
        pop rcx
        cmovl ecx, eax
        movsxd rax, ecx
        lea rcx, [cursors]
        mov r15, qword[rcx + 8*rax]
        jmp animage_LBB5_3
animage_LBB5_1:
        xor r15d, r15d
animage_LBB5_3:
        cmp r15, qword[current_cursor]
        je animage_LBB5_6
        push 13
        pop rdi
        mov esi, 178
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js animage_LBB5_6
        mov qword[current_cursor], r15
animage_LBB5_6:
        xor ecx, ecx
        test r12b, r12b
        je animage_LBB5_10
        mov eax, dword[zoom_index]
        lea rdx, [zooms]
        mov edi, dword[rdx + 4*rax]
        mov eax, r14d
        cdq
        idiv edi
        mov esi, eax
        add esi, dword[pan_x]
        mov eax, ebx
        cdq
        idiv edi
        add eax, dword[pan_y]
        cmp dword[hover_x], esi
        jne animage_LBB5_9
        cmp dword[hover_y], eax
        je animage_LBB5_10
animage_LBB5_9:
        mov dword[hover_x], esi
        mov dword[hover_y], eax
        push 1
        pop rcx
animage_LBB5_10:
        mov eax, ecx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
        align 8
animage_LCPI6_0:
        dq 0x3fe0000000000000
stroke:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov ebx, edx
        mov r14d, esi
        mov r15d, edi
        mov eax, dword[tool]
        test edx, edx
        je animage_LBB6_13
        cmp eax, 10
        sete cl
        cmp dword[poly], 0
        setne dl
        test cl, dl
        mov ecx, dword[last_x]
        cmove ecx, r15d
        mov dword[first_x], ecx
        mov ecx, dword[last_y]
        cmove ecx, r14d
        mov dword[first_y], ecx
        cmp eax, 5
        je animage_LBB6_4
        cmp eax, 11
        je animage_LBB6_4
        call snapshot
        mov eax, dword[tool]
animage_LBB6_4:
        cmp eax, 11
        jne animage_LBB6_12
        cmp byte[sel], 1
        jne animage_LBB6_11
        mov ecx, dword[x1]
        cmp ecx, r15d
        jg animage_LBB6_11
        cmp dword[x2], r15d
        jl animage_LBB6_11
        mov edx, dword[y1]
        cmp edx, r14d
        jg animage_LBB6_11
        xor esi, esi
        cmp dword[y2], r14d
        setge sil
        mov dword[move_sel], esi
        jl animage_LBB6_12
        sub dword[first_x], ecx
        sub dword[first_y], edx
        jmp animage_LBB6_12
animage_LBB6_11:
        and dword[move_sel], 0
animage_LBB6_12:
        mov dword[last_x], r15d
        mov dword[last_y], r14d
animage_LBB6_13:
        lea ecx, [rax - 6]
        cmp ecx, 5
        mov dword[rbp - 48], r14d
        mov dword[rbp - 44], r15d
        jb animage_LBB6_23
        cmp eax, 2
        jb animage_LBB6_20
        je animage_LBB6_51
        cmp eax, 11
        mov r8d, dword[rbp - 48]
        mov esi, dword[rbp - 44]
        je animage_LBB6_37
        cmp eax, 4
        je animage_LBB6_39
        cmp eax, 5
        je animage_LBB6_50
        cmp eax, 3
        jne animage_LBB6_65
animage_LBB6_20:
        mov edi, dword[last_x]
        mov esi, dword[last_y]
        mov r8d, 16777215
        cmp eax, 3
        je animage_LBB6_22
        mov r8d, dword[ink]
animage_LBB6_22:
        mov edx, dword[rbp - 44]
        mov ecx, dword[rbp - 48]
        jmp animage_LBB6_64
animage_LBB6_23:
        mov rdi, qword[canvas]
        mov eax, dword[slot]
        add eax, 2
        push 3
        pop r12
        xor edx, edx
        div r12d
        imul edx, dword[stride]
        lea rsi, [4*rdx]
        add rsi, qword[arena]
        mov edx, dword[area]
        shl edx, 2
        call memcpy
        mov r14d, dword[tool]
        cmp r14d, 6
        je animage_LBB6_27
        cmp r14d, 10
        je animage_LBB6_27
        cmp r14d, 7
        jne animage_LBB6_29
        mov ebx, dword[first_x]
        mov r13d, dword[first_y]
        mov r15d, dword[ink]
        jmp animage_LBB6_28
animage_LBB6_27:
        mov ebx, dword[first_x]
        mov r13d, dword[first_y]
        mov r15d, dword[ink]
        mov edi, ebx
        mov esi, r13d
        mov edx, dword[rbp - 44]
        mov ecx, dword[rbp - 48]
        mov r8d, r15d
        call line
        xor eax, eax
        cmp r14d, 10
        sete al
        mov dword[poly], eax
        cmp r14d, 7
        jne animage_LBB6_29
animage_LBB6_28:
        mov edi, ebx
        mov esi, r13d
        mov r12d, dword[rbp - 44]
        mov edx, r12d
        mov ecx, r13d
        mov r8d, r15d
        call line
        mov edi, r12d
        mov esi, r13d
        mov edx, r12d
        mov r14d, dword[rbp - 48]
        mov ecx, r14d
        mov r8d, r15d
        call line
        mov edi, r12d
        mov esi, r14d
        mov edx, ebx
        mov ecx, r14d
        mov r8d, r15d
        call line
        mov edi, ebx
        mov esi, r14d
        mov edx, ebx
        mov ecx, r13d
        mov r8d, r15d
animage_LBB6_64:
        call line
animage_LBB6_65:
        mov eax, dword[rbp - 44]
        mov dword[last_x], eax
        mov eax, dword[rbp - 48]
        mov dword[last_y], eax
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
animage_LBB6_29:
        mov dword[rbp - 72], r12d
        mov eax, r14d
        and eax, -2
        cmp eax, 8
        jne animage_LBB6_65
        mov edi, dword[first_x]
        mov r15d, dword[rbp - 44]
        mov r8d, r15d
        sub r8d, edi
        mov esi, dword[first_y]
        mov ecx, dword[rbp - 48]
        mov r11d, ecx
        sub r11d, esi
        push 2
        pop r10
        mov eax, r8d
        cdq
        idiv r10d
        mov ebx, eax
        add ebx, edi
        mov eax, r11d
        cdq
        idiv r10d
        add eax, esi
        mov r9d, dword[width]
        mov r12d, dword[brush]
        sub r9d, ebx
        sub r9d, r12d
        cmp ebx, r9d
        mov qword[rbp - 80], rbx
        cmovl r9d, ebx
        xor ebx, ebx
        test r9d, r9d
        cmovle r9d, ebx
        mov r13d, dword[height]
        add r12d, eax
        sub r13d, r12d
        cmp eax, r13d
        mov dword[rbp - 52], eax
        cmovl r13d, eax
        test r13d, r13d
        cmovle r13d, ebx
        cmp r14d, 8
        jne animage_LBB6_52
        imul r8d, r8d
        imul r11d, r11d
        add r11d, r8d
        cvtsi2sd xmm0, r11d
        sqrtsd xmm0, xmm0
        addsd xmm0, qword[animage_LCPI6_0]
        cvttsd2si eax, xmm0
        cdq
        idiv r10d
        cmp r9d, r13d
        cmovl r13d, r9d
        cmp eax, r13d
        cmovl r13d, eax
        lea eax, [2*r13]
        sub dword[rbp - 72], eax
        push 6
        pop rdx
        mov r12, qword[rbp - 80]
        mov r14d, dword[rbp - 52]
animage_LBB6_32:
        mov r15d, ebx
        sub r15d, r13d
        jg animage_LBB6_65
        mov dword[rbp - 64], edx
        mov edi, r12d
        mov esi, r14d
        mov edx, ebx
        mov ecx, r13d
        call quadrant
        mov edi, r12d
        mov esi, r14d
        mov edx, r13d
        mov ecx, ebx
        call quadrant
        mov ecx, dword[rbp - 72]
        test ecx, ecx
        js animage_LBB6_35
        lea eax, [4*r15 + 10]
        dec r13d
        mov edx, dword[rbp - 64]
        jmp animage_LBB6_36
animage_LBB6_35:
        mov edx, dword[rbp - 64]
        mov eax, edx
animage_LBB6_36:
        add ecx, eax
        mov dword[rbp - 72], ecx
        inc ebx
        add edx, 4
        jmp animage_LBB6_32
animage_LBB6_37:
        cmp dword[move_sel], 0
        je animage_LBB6_61
        mov ecx, dword[x2]
        sub ecx, dword[x1]
        mov eax, dword[y2]
        sub eax, dword[y1]
        sub esi, dword[first_x]
        mov edx, ecx
        not edx
        add edx, dword[width]
        cmp esi, edx
        cmovl edx, esi
        xor edi, edi
        test esi, esi
        cmovs edx, edi
        mov esi, r8d
        sub esi, dword[first_y]
        mov r8d, eax
        not r8d
        add r8d, dword[height]
        cmp esi, r8d
        cmovl r8d, esi
        test esi, esi
        cmovs r8d, edi
        add ecx, edx
        add eax, r8d
        mov byte[sel], 1
        cmp edx, ecx
        mov esi, ecx
        cmovl esi, edx
        mov dword[x1], esi
        cmovg ecx, edx
        mov dword[x2], ecx
        cmp r8d, eax
        mov ecx, eax
        cmovl ecx, r8d
        mov dword[y1], ecx
        cmovg eax, r8d
        mov dword[y2], eax
        jmp animage_LBB6_65
animage_LBB6_39:
        test ebx, ebx
        je animage_LBB6_65
        mov rsi, qword[canvas]
        mov edi, dword[width]
        mov eax, edi
        imul eax, dword[rbp - 48]
        add eax, dword[rbp - 44]
        movsxd rcx, eax
        mov r8d, dword[rsi + 4*rcx]
        mov r9d, dword[ink]
        cmp r8d, r9d
        je animage_LBB6_65
        mov rcx, qword[arena]
        imul edx, dword[stride], 3
        lea r10, [rcx + 4*rdx]
        mov dword[r10], eax
        mov eax, eax
        mov dword[rsi + 4*rax], r9d
        push 1
        pop r11
        xor ebx, ebx
        mov r14d, dword[area]
        push -1
        pop r15
animage_LBB6_42:
        mov eax, r11d
        cmp rbx, rax
        jae animage_LBB6_65
        mov ecx, dword[r10 + 4*rbx]
        mov eax, ecx
        cdq
        idiv edi
        lea eax, [rcx - 1]
        cmp edx, 1
        mov r12d, 0
        sbb r12d, r12d
        or r12d, eax
        inc edx
        lea eax, [rcx + 1]
        cmp edx, edi
        cmovge eax, r15d
        mov dword[rbp - 112], r12d
        mov dword[rbp - 108], eax
        mov eax, ecx
        sub eax, edi
        mov dword[rbp - 104], eax
        add ecx, edi
        mov dword[rbp - 100], ecx
        xor eax, eax
animage_LBB6_44:
        cmp rax, 4
        je animage_LBB6_49
        mov ecx, dword[rbp + 4*rax - 112]
        cmp ecx, r14d
        jae animage_LBB6_48
        movsxd rdx, ecx
        cmp dword[rsi + 4*rdx], r8d
        jne animage_LBB6_48
        mov dword[rsi + 4*rdx], r9d
        mov edx, r11d
        inc r11d
        mov dword[r10 + 4*rdx], ecx
animage_LBB6_48:
        inc rax
        jmp animage_LBB6_44
animage_LBB6_49:
        inc rbx
        jmp animage_LBB6_42
animage_LBB6_50:
        mov rax, qword[canvas]
        mov ecx, dword[width]
        imul ecx, r8d
        add ecx, esi
        movsxd rcx, ecx
        mov edx, 16777215
        and edx, dword[rax + 4*rcx]
        mov dword[ink], edx
        jmp animage_LBB6_65
animage_LBB6_51:
        mov edx, dword[ink]
        mov edi, dword[rbp - 44]
        mov esi, dword[rbp - 48]
        call stamp
        jmp animage_LBB6_65
animage_LBB6_52:
        cmp r15d, edi
        je animage_LBB6_62
        cmp ecx, esi
        je animage_LBB6_62
        mov edx, r8d
        neg edx
        cmovs edx, r8d
        shr edx, 1
        cmp edx, r9d
        cmovge edx, r9d
        mov r15d, r11d
        neg r15d
        cmovs r15d, r11d
        shr r15d, 1
        cmp r15d, r13d
        cmovge r15d, r13d
        test edx, edx
        je animage_LBB6_63
        test r15d, r15d
        je animage_LBB6_63
        mov edi, edx
        imul rdi, rdi
        mov esi, r15d
        lea rdx, [rdi + rdi]
        lea eax, [r15 - 1]
        imul rax, rsi
        imul rsi, rsi
        mov qword[rbp - 96], rdx
        imul rax, rdx
        add rax, rdi
        lea r8, [rsi + rsi]
        push 1
        pop rdx
        mov r13, rdx
        sub r13, rdi
        mov qword[rbp - 128], r8
        imul r13, r8
        add r13, rax
        mov qword[rbp - 136], rdi
        lea rax, [4*rdi]
        mov qword[rbp - 120], rax
        imul r12, rsi, 6
        mov qword[rbp - 88], rsi
        lea rax, [4*rsi]
        mov qword[rbp - 64], rax
        xor esi, esi
        xor ebx, ebx
animage_LBB6_57:
        movsxd r14, r15d
        mov rax, qword[rbp - 136]
        imul rax, r14
        cmp rax, rsi
        jle animage_LBB6_66
        mov r14, rsi
        mov qword[rbp - 72], rdx
        dec rdx
        mov rdi, qword[rbp - 80]
        mov esi, dword[rbp - 52]
        mov ecx, r15d
        call quadrant
        test r13, r13
        js animage_LBB6_60
        dec r15d
        movsxd rax, r15d
        imul rax, qword[rbp - 120]
        sub r13, rax
animage_LBB6_60:
        mov rsi, r14
        add r13, r12
        add rbx, qword[rbp - 128]
        mov rdx, qword[rbp - 72]
        inc rdx
        add r12, qword[rbp - 64]
        add rsi, qword[rbp - 88]
        jmp animage_LBB6_57
animage_LBB6_61:
        mov eax, dword[first_x]
        mov ecx, dword[first_y]
        mov byte[sel], 1
        cmp eax, esi
        mov edx, esi
        cmovl edx, eax
        mov dword[x1], edx
        cmovle eax, esi
        mov dword[x2], eax
        cmp ecx, r8d
        mov eax, r8d
        cmovl eax, ecx
        mov dword[y1], eax
        cmovle ecx, r8d
        mov dword[y2], ecx
        jmp animage_LBB6_65
animage_LBB6_62:
        mov r8d, dword[ink]
        mov edx, r15d
        jmp animage_LBB6_64
animage_LBB6_63:
        mov rax, qword[rbp - 80]
        mov edi, eax
        sub edi, edx
        mov r8d, dword[rbp - 52]
        mov esi, r8d
        sub esi, r15d
        add edx, eax
        add r15d, r8d
        mov r8d, dword[ink]
        mov ecx, r15d
        jmp animage_LBB6_64
animage_LBB6_66:
        mov eax, edx
        imul rbx, rax
        lea eax, [r15 - 1]
        cdqe
        mov rdi, qword[rbp - 96]
        mov rsi, rdi
        imul rsi, rax
        imul rsi, rax
        push 1
        pop r13
        sub r13, rdi
        imul r13, qword[rbp - 88]
        add r13, rbx
        add r13, rsi
        add r15d, r15d
        push 5
        pop rbx
        sub ebx, r15d
        dec edx
animage_LBB6_67:
        test r14, r14
        js animage_LBB6_65
        mov rdi, qword[rbp - 80]
        mov esi, dword[rbp - 52]
        mov r12, rdx
        mov ecx, r14d
        call quadrant
        test r13, r13
        jns animage_LBB6_70
        inc r12d
        movsxd rax, r12d
        imul rax, qword[rbp - 64]
        add r13, rax
animage_LBB6_70:
        mov rdx, r12
        dec r14
        movsxd rbx, ebx
        mov rax, qword[rbp - 96]
        imul rax, rbx
        add r13, rax
        add ebx, 2
        jmp animage_LBB6_67
install:
        push rbp
        mov rbp, rsp
        and dword[forward], 0
        mov dword[width], edi
        and dword[back], 0
        mov dword[height], esi
        and dword[slot], 0
        and dword[zoom_index], 0
        mov dword[slot_height], esi
        and dword[pan_y], 0
        imul esi, edi
        and dword[pan_x], 0
        mov dword[area], esi
        and dword[dragging], 0
        mov rax, qword[arena]
        and dword[poly], 0
        mov qword[canvas], rax
        mov byte[sel], 0
        mov dword[stride], esi
        mov dword[slot_width], edi
        pop rbp
        ret
copy_name:
        cmp rdi, rsi
        je animage_LBB8_1
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rsi
        mov r14, rdi
        mov rdi, rsi
        call count
        lea edx, [rax + 1]
        mov rdi, r14
        mov rsi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp memcpy
animage_LBB8_1:
        ret
read_exact:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14, rsi
        mov r15d, edi
        push 5
        pop r12
animage_LBB9_1:
        test ebx, ebx
        je animage_LBB9_2
        mov eax, 32768
        cmp ebx, eax
        mov ecx, 32768
        cmovl ecx, ebx
        xor r13d, r13d
        mov rdi, r12
        mov rsi, r15
        mov rdx, r14
        xor r8d, r8d
        call native_call
        sub ebx, eax
        add r14, rax
        test rax, rax
        jg animage_LBB9_1
        jmp animage_LBB9_4
animage_LBB9_2:
        push 1
        pop rax
        mov r13d, eax
animage_LBB9_4:
        mov eax, r13d
        add rsp, 8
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
        add edx, edi
        mov eax, 575
        cmp edx, eax
        cmovge edx, eax
        add ecx, esi
        mov eax, 376
        cmp ecx, eax
        cmovge ecx, eax
        xor eax, eax
        test esi, esi
        cmovle esi, eax
        test edi, edi
        cmovg eax, edi
        movsxd rdx, edx
        movsxd rcx, ecx
        imul edi, esi, 575
        mov r9, 4301258752
animage_LBB10_1:
        cmp rsi, rcx
        jge animage_LBB10_6
        mov r10d, edi
        lea r10, [r9 + 4*r10]
        mov r11, rax
animage_LBB10_3:
        cmp r11, rdx
        jge animage_LBB10_4
        mov dword[r10 + 4*r11], r8d
        inc r11
        jmp animage_LBB10_3
animage_LBB10_4:
        inc rsi
        add edi, 575
        jmp animage_LBB10_1
animage_LBB10_6:
        pop rbp
        ret
draw_label:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, ecx
        mov r14, rdx
        mov r15d, esi
        mov r12d, edi
        call glyphs
        movsxd rdx, r15d
        movsxd rcx, r12d
        imul rdx, rdx, 2300
        lea rsi, [rdx + 4*rcx]
        mov rdx, 4301258752
        add rdx, rsi
animage_LBB11_1:
        cmp byte[r14], 0
        je animage_LBB11_11
        cmp rcx, 569
        jg animage_LBB11_11
        mov rsi, rdx
        xor edi, edi
animage_LBB11_4:
        cmp rdi, 9
        je animage_LBB11_12
        xor r8d, r8d
animage_LBB11_6:
        cmp r8, 5
        je animage_LBB11_7
        movzx r9d, byte[r14]
        lea r9d, [r9 + 8*r9]
        add r9d, edi
        movzx r9d, byte[rax + r9]
        bt r9d, r8d
        jae animage_LBB11_10
        mov dword[rsi + 4*r8], ebx
animage_LBB11_10:
        inc r8
        jmp animage_LBB11_6
animage_LBB11_7:
        inc rdi
        add rsi, 2300
        jmp animage_LBB11_4
animage_LBB11_12:
        inc r14
        add rcx, 6
        add rdx, 24
        jmp animage_LBB11_1
animage_LBB11_11:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
pixmap:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, r8
        movsxd rax, edi
        lea r14d, [4*rdx]
        movsxd r12, edx
        movsxd rdx, esi
        xor r13d, r13d
        test ecx, ecx
        cmovg r13d, ecx
        imul rcx, rdx, 2300
        lea rax, [rcx + 4*rax]
        mov r15, 4301258752
        add r15, rax
        shl r12, 2
animage_LBB12_1:
        sub r13, 1
        jb animage_LBB12_2
        mov rdi, r15
        mov rsi, rbx
        mov rdx, r14
        call memcpy
        add r15, 2300
        add rbx, r12
        jmp animage_LBB12_1
animage_LBB12_2:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
border:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r9d
        mov r14d, ecx
        mov r15d, edx
        mov r12d, esi
        mov r13d, edi
        call box
        inc r13d
        inc r12d
        add r15d, -2
        add r14d, -2
        mov edi, r13d
        mov esi, r12d
        mov edx, r15d
        mov ecx, r14d
        mov r8d, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp box
digits:
        xor ecx, ecx
        push 10
        pop r8
animage_LBB14_1:
        mov eax, esi
        xor edx, edx
        div r8d
        or dl, 48
        mov byte[rdi + rcx], dl
        inc rcx
        cmp esi, 9
        mov esi, eax
        ja animage_LBB14_1
        push rbp
        mov rbp, rsp
        mov rax, rcx
        shr rax, 1
        neg rax
        lea edx, [rcx - 1]
        movsxd rdx, edx
        add rdx, rdi
        xor esi, esi
        mov r8, rdi
animage_LBB14_3:
        cmp rax, rsi
        je animage_LBB14_4
        mov r9b, byte[r8]
        mov r10b, byte[rdx + rsi]
        mov byte[r8], r10b
        mov byte[rdx + rsi], r9b
        dec rsi
        inc r8
        jmp animage_LBB14_3
animage_LBB14_4:
        mov byte[rdi + rcx], 0
        pop rbp
        ret
accept:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[modal]
        cmp eax, 2
        je animage_LBB15_4
        cmp eax, 1
        jne animage_LBB15_6
        lea rdi, [edit]
        call save_file
        test eax, eax
        jne animage_LBB15_3
        jmp animage_LBB15_6
animage_LBB15_4:
        lea rdi, [width_text]
        call parse
        mov ebx, eax
        lea rdi, [height_text]
        call parse
        mov edi, ebx
        mov esi, eax
        call blank
        test eax, eax
        je animage_LBB15_5
animage_LBB15_3:
        and dword[modal], 0
        jmp animage_LBB15_6
animage_LBB15_5:
        lea rax, [animage_L_str_37]
        mov qword[status], rax
animage_LBB15_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
action:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 120
        mov r13d, esi
        and dword[menu], 0
        and qword[status], 0
        and dword[poly], 0
        cmp edi, 2
        je animage_LBB16_11
        cmp edi, 1
        je animage_LBB16_7
        test edi, edi
        jne animage_LBB16_12
        cmp r13d, 2
        je animage_LBB16_36
        cmp r13d, 1
        je animage_LBB16_35
        test r13d, r13d
        jne animage_LBB16_39
        mov dword[modal], 2
        and dword[dimension_field], 0
        mov esi, dword[width]
        lea rdi, [width_text]
        call digits
        mov esi, dword[height]
        lea rdi, [height_text]
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp digits
animage_LBB16_7:
        cmp r13d, 1
        jg animage_LBB16_22
        mov ecx, dword[forward]
        push 3
        pop rsi
        test r13d, r13d
        je animage_LBB16_13
        test ecx, ecx
        je animage_LBB16_13
        mov eax, dword[slot]
        inc eax
        xor edx, edx
        div esi
        mov dword[slot], edx
        dec ecx
        mov dword[forward], ecx
        lea rax, [back]
        mov ecx, dword[back]
        jmp animage_LBB16_16
animage_LBB16_11:
        mov dword[tool], r13d
        jmp animage_LBB16_118
animage_LBB16_12:
        mov edi, r13d
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp reflect
animage_LBB16_13:
        mov edx, dword[slot]
        test r13d, r13d
        jne animage_LBB16_17
        mov edi, dword[back]
        test edi, edi
        je animage_LBB16_17
        add edx, 2
        mov eax, edx
        xor edx, edx
        div esi
        mov dword[slot], edx
        dec edi
        mov dword[back], edi
        lea rax, [forward]
animage_LBB16_16:
        inc ecx
        mov dword[rax], ecx
animage_LBB16_17:
        mov eax, edx
        lea rcx, [slot_width]
        mov ecx, dword[rcx + 4*rax]
        cmp dword[width], ecx
        jne animage_LBB16_19
        lea rdx, [slot_height]
        mov edx, dword[rdx + 4*rax]
        cmp dword[height], edx
        jne animage_LBB16_20
        jmp animage_LBB16_21
animage_LBB16_19:
        lea rdx, [slot_height]
        mov edx, dword[rdx + 4*rax]
animage_LBB16_20:
        mov dword[width], ecx
        mov dword[height], edx
        imul edx, ecx
        mov dword[area], edx
        and dword[pan_y], 0
        and dword[pan_x], 0
        mov byte[sel], 0
animage_LBB16_21:
        imul eax, dword[stride]
        shl rax, 2
        add rax, qword[arena]
        mov qword[canvas], rax
        and dword[poly], 0
animage_LBB16_22:
        cmp r13d, 2
        je animage_LBB16_28
        cmp r13d, 3
        je animage_LBB16_50
        cmp r13d, 7
        je animage_LBB16_108
        cmp r13d, 5
        je animage_LBB16_105
        cmp r13d, 6
        je animage_LBB16_117
        cmp r13d, 4
        jne animage_LBB16_118
animage_LBB16_28:
        cmp byte[sel], 1
        jne animage_LBB16_66
        mov rax, qword[arena]
        mov qword[rbp - 72], rax
        imul r14d, dword[stride], 3
        lea rdi, [rax + 4*r14]
        mov qword[rbp - 64], rdi
        mov ebx, dword[x2]
        sub ebx, dword[x1]
        inc ebx
        mov r12d, dword[y2]
        sub r12d, dword[y1]
        inc r12d
        mov eax, ebx
        imul eax, r12d
        lea r15d, [rax + 2*rax]
        add r15d, 28
        push 28
        pop rdx
        xor esi, esi
        call memset
        mov rdi, qword[rbp - 64]
        mov dword[rbp - 56], r15d
        mov esi, r15d
        call put32
        mov r15, qword[rbp - 72]
        lea rdi, [r15 + 4*r14]
        add rdi, 4
        push 1
        pop rsi
        call put32
        lea rdi, [r15 + 4*r14]
        add rdi, 8
        mov esi, ebx
        call put32
        lea rdi, [r15 + 4*r14]
        add rdi, 12
        mov esi, r12d
        call put32
        lea rdi, [r15 + 4*r14]
        add rdi, 16
        push 24
        pop rsi
        call put32
        lea rax, [r15 + 4*r14]
        add rax, 28
        movsxd rcx, dword[y1]
        movsxd rdx, dword[y2]
        movsxd rsi, dword[x1]
        movsxd rdi, dword[x2]
        movsxd r8, dword[width]
        mov r9, rcx
        imul r9, r8
        shl r9, 2
        add r9, qword[canvas]
        shl r8, 2
animage_LBB16_30:
        cmp rcx, rdx
        jg animage_LBB16_44
        mov r10, rsi
animage_LBB16_32:
        cmp r10, rdi
        jg animage_LBB16_34
        mov ebx, dword[r9 + 4*r10]
        mov byte[rax], bl
        mov byte[rax + 1], bh
        shr ebx, 16
        mov byte[rax + 2], bl
        add rax, 3
        inc r10
        jmp animage_LBB16_32
animage_LBB16_34:
        inc rcx
        add r9, r8
        jmp animage_LBB16_30
animage_LBB16_35:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp open_file_dialog
animage_LBB16_36:
        lea rdi, [filename]
        lea rsi, [animage_L_str_38]
        call suffix
        test eax, eax
        jne animage_LBB16_38
        lea rdi, [filename]
        lea rsi, [animage_L_str_39]
        call suffix
        test eax, eax
        je animage_LBB16_40
animage_LBB16_38:
        lea rdi, [filename]
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp save_file
animage_LBB16_39:
        mov eax, r13d
        and eax, -2
        cmp eax, 2
        jne animage_LBB16_74
animage_LBB16_40:
        mov dword[modal], 1
        lea rdi, [filename]
        call count
        mov eax, eax
        lea rdx, [filename-1]
        xor ecx, ecx
animage_LBB16_41:
        cmp rax, rcx
        je animage_LBB16_68
        mov sil, byte[rdx + rax]
        mov edi, esi
        and dil, -2
        inc rcx
        dec rdx
        cmp dil, 46
        jne animage_LBB16_41
        mov edx, eax
        sub edx, ecx
        cmp sil, 46
        cmovne edx, eax
        jmp animage_LBB16_69
animage_LBB16_44:
        mov ecx, dword[rbp - 56]
        push 13
        pop rdi
        push 6
        pop rsi
        push 1
        pop r8
        mov rdx, qword[rbp - 64]
        call native_call
        test rax, rax
        js animage_LBB16_66
        cmp r13d, 7
        je animage_LBB16_108
        cmp r13d, 4
        je animage_LBB16_96
        cmp r13d, 5
        je animage_LBB16_105
        cmp r13d, 6
        je animage_LBB16_117
        cmp r13d, 3
        jne animage_LBB16_118
animage_LBB16_50:
        lea rdi, [rbp - 88]
        call image_count
        mov r14, rax
        push -1
        pop r15
animage_LBB16_51:
        test r14, r14
        jle animage_LBB16_91
        dec r14
        mov rcx, qword[rbp - 88]
        mov rdi, r14
        xor esi, esi
        xor edx, edx
        mov r8, r15
        call image_read
        test rax, rax
        js animage_LBB16_91
        mov r12, rax
        add rax, -67108865
        cmp rax, -67108834
        jb animage_LBB16_51
        mov rcx, qword[rbp - 88]
        mov rdi, r14
        lea rsi, [rbp - 160]
        push 28
        pop rdx
        xor r8d, r8d
        call image_read
        cmp rax, 28
        jne animage_LBB16_91
        mov eax, dword[rbp - 160]
        cmp r12, rax
        jne animage_LBB16_51
        cmp dword[rbp - 156], 1
        jne animage_LBB16_51
        mov eax, dword[rbp - 152]
        test eax, eax
        je animage_LBB16_51
        mov ecx, dword[rbp - 148]
        test ecx, ecx
        je animage_LBB16_51
        cmp eax, 65535
        ja animage_LBB16_51
        cmp ecx, 65535
        ja animage_LBB16_51
        mov ebx, dword[rbp - 144]
        cmp rbx, 32
        je animage_LBB16_63
        cmp ebx, 24
        jne animage_LBB16_51
animage_LBB16_63:
        mov r8d, ebx
        shr r8d, 3
        mov rdx, rcx
        imul rdx, rax
        imul rdx, r8
        add rdx, 28
        cmp rdx, r12
        jne animage_LBB16_51
        mov dl, byte[sel]
        mov esi, dword[y1]
        test dl, dl
        mov qword[rbp - 120], rsi
        mov byte[rbp - 41], dl
        jne animage_LBB16_76
        xor r15d, r15d
        mov edx, dword[width]
        mov r9d, dword[height]
        jmp animage_LBB16_77
animage_LBB16_66:
        lea rax, [animage_L_str_44]
        jmp animage_LBB16_67
animage_LBB16_68:
        mov edx, eax
animage_LBB16_69:
        test edx, edx
        je animage_LBB16_72
        lea eax, [rdx - 4092]
        cmp eax, -4098
        jbe animage_LBB16_72
        mov r14d, edx
        lea r15, [edit]
        lea rsi, [filename]
        mov rdi, r15
        mov rdx, r14
        call memcpy
        add r15, r14
        lea rsi, [animage_L_str_39]
        mov rdi, r15
        jmp animage_LBB16_73
animage_LBB16_72:
        lea rdi, [edit]
        lea rsi, [animage_L_str_43]
animage_LBB16_73:
        call copy_name
animage_LBB16_74:
        cmp r13d, 4
        jne animage_LBB16_118
        mov byte[quit], 1
        jmp animage_LBB16_118
animage_LBB16_76:
        mov r15d, dword[x1]
        mov edx, dword[x2]
        sub edx, r15d
        inc edx
        mov r9d, dword[y2]
        sub r9d, esi
        inc r9d
animage_LBB16_77:
        cmp eax, edx
        mov edi, edx
        cmovl edi, eax
        cmp ecx, r9d
        cmovl r9d, ecx
        mov qword[rbp - 128], rdi
        imul r8d, edi
        imul esi, dword[stride], 3
        shl rsi, 2
        add rsi, qword[arena]
        cmp eax, edx
        mov qword[rbp - 64], r8
        mov qword[rbp - 112], rsi
        mov dword[rbp - 76], r9d
        jle animage_LBB16_81
        mov dword[rbp - 92], r15d
        mov ecx, r8d
        mov qword[rbp - 72], rcx
        xor ecx, ecx
        test r9d, r9d
        mov r15d, 0
        cmovg r15d, r9d
        mov edx, ebx
        shr edx, 3
        imul edx, eax
        mov dword[rbp - 96], edx
        push -1
        pop rdx
        mov qword[rbp - 56], r15
        xor r12d, r12d
animage_LBB16_79:
        sub r15, 1
        jb animage_LBB16_83
        mov esi, ecx
        add rsi, qword[rbp - 112]
        mov dword[rbp - 104], ecx
        mov rcx, qword[rbp - 88]
        mov r8d, r12d
        add r8, 28
        mov rdi, r14
        mov rax, qword[rbp - 72]
        mov dword[rbp - 100], edx
        mov rdx, rax
        call image_read
        mov edx, dword[rbp - 100]
        mov ecx, dword[rbp - 104]
        inc edx
        add r12d, dword[rbp - 96]
        add ecx, dword[rbp - 64]
        cmp rax, qword[rbp - 72]
        je animage_LBB16_79
        jmp animage_LBB16_84
animage_LBB16_81:
        mov r12d, r9d
        imul r12d, r8d
        mov rcx, qword[rbp - 88]
        push 28
        pop r8
        mov rdi, r14
        mov rdx, r12
        call image_read
        cmp rax, r12
        jne animage_LBB16_91
        xor eax, eax
        mov ecx, dword[rbp - 76]
        test ecx, ecx
        cmovg eax, ecx
        mov qword[rbp - 56], rax
        jmp animage_LBB16_85
animage_LBB16_83:
        mov rax, qword[rbp - 56]
        mov edx, eax
animage_LBB16_84:
        cmp edx, dword[rbp - 76]
        mov r15d, dword[rbp - 92]
        jne animage_LBB16_91
animage_LBB16_85:
        call snapshot
        xor eax, eax
        mov r14, qword[rbp - 128]
        test r14d, r14d
        cmovle r14d, eax
        mov rcx, qword[canvas]
        cmp byte[rbp - 41], 0
        mov rsi, qword[rbp - 120]
        cmove esi, eax
        mov edx, dword[width]
        imul esi, edx
        add r15d, esi
        shr ebx, 3
        mov r12, qword[rbp - 112]
animage_LBB16_86:
        cmp rax, qword[rbp - 56]
        mov rsi, qword[rbp - 64]
        je animage_LBB16_92
        imul esi, eax
        add rsi, r12
        xor edi, edi
        mov r8, r14
        mov r9d, r15d
animage_LBB16_88:
        sub r8, 1
        jb animage_LBB16_90
        mov r10d, edi
        movzx r11d, word[rsi + r10]
        movzx r10d, byte[rsi + r10 + 2]
        shl r10d, 16
        or r10d, r11d
        movsxd r9, r9d
        mov dword[rcx + 4*r9], r10d
        inc r9d
        add edi, ebx
        jmp animage_LBB16_88
animage_LBB16_90:
        inc rax
        add r15d, edx
        jmp animage_LBB16_86
animage_LBB16_91:
        lea rax, [animage_L_str_45]
        mov qword[status], rax
animage_LBB16_92:
        cmp r13d, 7
        je animage_LBB16_108
        cmp r13d, 5
        je animage_LBB16_105
        cmp r13d, 6
        je animage_LBB16_117
        cmp r13d, 4
        jne animage_LBB16_118
animage_LBB16_96:
        call snapshot
        mov r14d, dword[y1]
animage_LBB16_97:
        cmp r14d, dword[y2]
        jg animage_LBB16_102
        mov r15d, dword[x1]
animage_LBB16_99:
        cmp r15d, dword[x2]
        jg animage_LBB16_101
        mov edi, r15d
        mov esi, r14d
        mov edx, 16777215
        call dot
        inc r15d
        jmp animage_LBB16_99
animage_LBB16_101:
        inc r14d
        jmp animage_LBB16_97
animage_LBB16_102:
        cmp r13d, 7
        je animage_LBB16_108
        cmp r13d, 6
        je animage_LBB16_117
        cmp r13d, 5
        jne animage_LBB16_118
animage_LBB16_105:
        call snapshot
        mov eax, dword[area]
        mov rcx, qword[canvas]
        xor edx, edx
animage_LBB16_106:
        cmp rax, rdx
        je animage_LBB16_114
        mov dword[rcx + 4*rdx], 16777215
        inc rdx
        jmp animage_LBB16_106
animage_LBB16_108:
        cmp byte[sel], 0
        je animage_LBB16_116
        movsxd r14, dword[x2]
        movsxd rax, dword[x1]
        sub r14, rax
        inc r14
        movsxd r12, dword[y2]
        movsxd rax, dword[y1]
        sub r12, rax
        lea eax, [r12 + 1]
        cmp r14d, dword[width]
        jne animage_LBB16_111
        cmp eax, dword[height]
        je animage_LBB16_118
animage_LBB16_111:
        mov dword[rbp - 72], eax
        mov rax, qword[canvas]
        mov qword[rbp - 64], rax
        call snapshot
        mov rbx, r14
        shl rbx, 2
        mov qword[rbp - 56], r14
        movsxd r15, r14d
        shl r15, 2
        xor r14d, r14d
        xor r13d, r13d
animage_LBB16_112:
        cmp r13, r12
        jg animage_LBB16_119
        mov rdi, qword[canvas]
        add rdi, r14
        mov eax, dword[y1]
        add eax, r13d
        movsxd rcx, dword[width]
        cdqe
        imul rax, rcx
        mov rcx, qword[rbp - 64]
        lea rax, [rcx + 4*rax]
        movsxd rcx, dword[x1]
        lea rsi, [rax + 4*rcx]
        mov rdx, rbx
        call memcpy
        inc r13
        add r14, r15
        jmp animage_LBB16_112
animage_LBB16_114:
        mov byte[sel], 0
        cmp r13d, 6
        je animage_LBB16_117
        cmp r13d, 7
        jne animage_LBB16_118
animage_LBB16_116:
        lea rax, [animage_L_str_46]
animage_LBB16_67:
        mov qword[status], rax
        jmp animage_LBB16_118
animage_LBB16_117:
        mov eax, dword[width]
        dec eax
        mov ecx, dword[height]
        dec ecx
        mov byte[sel], 1
        mov edx, eax
        sar edx, 31
        and edx, eax
        xor esi, esi
        test eax, eax
        mov dword[x1], edx
        cmovle eax, esi
        mov dword[x2], eax
        mov eax, ecx
        sar eax, 31
        and eax, ecx
        test ecx, ecx
        mov dword[y1], eax
        cmovle ecx, esi
        mov dword[y2], ecx
animage_LBB16_118:
        add rsp, 120
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
animage_LBB16_119:
        mov eax, dword[slot]
        lea rcx, [slot_width]
        mov rdx, qword[rbp - 56]
        mov dword[rcx + 4*rax], edx
        mov dword[width], edx
        lea rcx, [slot_height]
        mov esi, dword[rbp - 72]
        mov dword[rcx + 4*rax], esi
        mov dword[height], esi
        imul esi, edx
        mov dword[area], esi
        and dword[pan_y], 0
        and dword[pan_x], 0
        mov byte[sel], 0
        jmp animage_LBB16_118
save_file:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 1128
        mov r14, rdi
        lea rsi, [animage_L_str_38]
        call suffix
        test eax, eax
        jne animage_LBB17_3
        lea rsi, [animage_L_str_39]
        mov rdi, r14
        call suffix
        test eax, eax
        je animage_LBB17_2
animage_LBB17_3:
        xor ebx, ebx
        push 11
        pop rdi
        push 6
        pop rsi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea r15, [animage_L_str_42]
        test rax, rax
        js animage_LBB17_37
        lea rsi, [animage_L_str_39]
        mov rdi, r14
        call suffix
        test eax, eax
        je animage_LBB17_6
        mov rdi, qword[canvas]
        mov esi, dword[width]
        mov edx, dword[height]
        call encode_png
        xor r12d, r12d
        test eax, eax
        sete r12b
        jmp animage_LBB17_33
animage_LBB17_6:
        mov qword[rbp - 136], r14
        lea rdi, [rbp - 1168]
        xor r15d, r15d
        mov edx, 1024
        xor esi, esi
        call memset
        mov rax, qword[arena]
        imul ecx, dword[stride], 3
        lea rbx, [rax + 4*rcx]
        lea r14, [palette]
        mov edx, 1024
        mov rdi, r14
        xor esi, esi
        call memset
        mov ecx, dword[area]
        mov r13, qword[canvas]
        mov edx, 16777215
        xor eax, eax
animage_LBB17_7:
        cmp r15, rcx
        je animage_LBB17_24
        mov esi, dword[r13 + 4*r15]
        and esi, edx
        imul edi, esi, -1640531535
        shr edi, 23
animage_LBB17_9:
        mov edi, edi
        movzx r8d, word[rbp + 2*rdi - 1168]
        test r8, r8
        je animage_LBB17_12
        lea r9d, [r8 - 1]
        cmp dword[r14 + 4*r9], esi
        je animage_LBB17_23
        inc edi
        and edi, 511
        jmp animage_LBB17_9
animage_LBB17_12:
        cmp eax, 256
        je animage_LBB17_13
        mov r8d, eax
        inc eax
        mov dword[r14 + 4*r8], esi
        mov word[rbp + 2*rdi - 1168], ax
        mov r8d, eax
animage_LBB17_23:
        dec r8b
        mov byte[rbx + r15], r8b
        inc r15
        jmp animage_LBB17_7
animage_LBB17_2:
        xor ebx, ebx
        lea r15, [animage_L_str_40]
        jmp animage_LBB17_37
animage_LBB17_24:
        mov qword[rbp - 64], rbx
        xor ecx, ecx
        cmp eax, 17
        setae cl
        push 3
        pop r14
        sbb r14d, 0
        xor r12d, r12d
        cmp eax, 3
        lea r15d, [4*rcx + 4]
        push 1
        pop rax
        cmovb r15d, eax
        mov eax, dword[width]
        mov dword[rbp - 48], eax
        cmovb r14d, r12d
        mov ecx, r14d
        shl eax, cl
        add eax, 31
        shr eax, 3
        push 4
        pop rbx
        mov ecx, r15d
        shl ebx, cl
        and eax, -4
        mov r13d, ebx
        or r13d, 54
        xorps xmm0, xmm0
        lea rdi, [rbp - 126]
        movaps dqword[rdi - 2], xmm0
        movaps dqword[rdi + 30], xmm0
        movaps dqword[rdi + 14], xmm0
        and qword[rdi + 44], 0
        mov word[rdi - 2], 19778
        mov ecx, dword[height]
        mov dword[rbp - 72], ecx
        mov dword[rbp - 68], eax
        imul ecx, eax
        mov qword[rbp - 56], rcx
        lea esi, [rcx + rbx]
        add esi, 54
        call put32
        lea rdi, [rbp - 118]
        mov esi, r13d
        call put32
        lea rdi, [rbp - 114]
        push 40
        pop rsi
        call put32
        lea rdi, [rbp - 110]
        mov esi, dword[rbp - 48]
        call put32
        lea r13, [rbp - 106]
        mov rdi, r13
        mov esi, dword[rbp - 72]
        call put32
        mov byte[r13 + 4], 1
        mov byte[r13 + 6], r15b
        lea rdi, [rbp - 94]
        mov rsi, qword[rbp - 56]
        call put32
        push 11
        pop rdi
        push 7
        pop rsi
        lea rdx, [rbp - 128]
        push 54
        pop rcx
        xor r8d, r8d
        call native_call
        test rax, rax
        js animage_LBB17_32
        mov ecx, ebx
        lea rdx, [palette]
        xor r12d, r12d
        push 11
        pop rdi
        push 7
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        js animage_LBB17_32
        mov eax, dword[height]
        mov ecx, dword[rbp - 68]
        mov qword[rbp - 48], rcx
        lea ebx, [rax - 1]
        lea r13, [row_bytes]
animage_LBB17_27:
        test eax, eax
        jle animage_LBB17_28
        dec eax
        mov qword[rbp - 56], rax
        mov rdi, r13
        xor esi, esi
        mov rdx, qword[rbp - 48]
        call memset
        mov ecx, dword[width]
        test ecx, ecx
        mov eax, 0
        cmovg eax, ecx
        imul ecx, ebx
        movsxd rdx, ecx
        add rdx, qword[rbp - 64]
        xor esi, esi
animage_LBB17_30:
        cmp rax, rsi
        je animage_LBB17_31
        mov edi, esi
        mov ecx, r14d
        shl edi, cl
        movzx r8d, byte[rdx + rsi]
        mov r9d, edi
        and r9d, 7
        add r9d, r15d
        mov cl, 8
        sub cl, r9b
        shl r8d, cl
        shr edi, 3
        or byte[rdi + r13], r8b
        inc rsi
        jmp animage_LBB17_30
animage_LBB17_31:
        xor r12d, r12d
        push 11
        pop rdi
        push 7
        pop rsi
        mov rdx, r13
        mov rcx, qword[rbp - 48]
        xor r8d, r8d
        call native_call
        dec ebx
        test rax, rax
        mov rax, qword[rbp - 56]
        jns animage_LBB17_27
        jmp animage_LBB17_32
animage_LBB17_13:
        mov r12d, dword[width]
        mov r15d, dword[height]
        xorps xmm0, xmm0
        lea rdi, [rbp - 126]
        movaps dqword[rdi + 30], xmm0
        and qword[rdi + 44], 0
        movaps dqword[rdi - 2], xmm0
        movaps dqword[rdi + 14], xmm0
        lea r14d, [r12 + 2*r12]
        add r14d, 3
        and r14d, -4
        mov word[rdi - 2], 19778
        mov ebx, r14d
        imul ebx, r15d
        lea esi, [rbx + 54]
        call put32
        lea rdi, [rbp - 118]
        push 54
        pop rsi
        call put32
        lea rdi, [rbp - 114]
        push 40
        pop rsi
        call put32
        lea rdi, [rbp - 110]
        mov qword[rbp - 56], r12
        mov esi, r12d
        call put32
        lea r12, [rbp - 106]
        mov rdi, r12
        mov qword[rbp - 48], r15
        mov esi, r15d
        call put32
        mov byte[r12 + 4], 1
        mov byte[r12 + 6], 24
        lea rdi, [rbp - 94]
        mov esi, ebx
        call put32
        xor r12d, r12d
        push 11
        pop rdi
        push 7
        pop rsi
        lea rdx, [rbp - 128]
        push 54
        pop rcx
        xor r8d, r8d
        call native_call
        test rax, rax
        js animage_LBB17_32
        mov rcx, qword[rbp - 56]
        lea eax, [rcx + 2*rcx]
        mov r12d, r14d
        mov eax, eax
        mov qword[rbp - 64], rax
        mov rax, rcx
        mov rcx, qword[rbp - 48]
        lea r15d, [rcx - 1]
        imul r15d, eax
        lea r14, [rax + 2*rax]
        lea rbx, [row_bytes]
        mov rax, rcx
animage_LBB17_15:
        dec eax
        js animage_LBB17_21
        mov qword[rbp - 48], rax
        mov eax, r15d
        xor ecx, ecx
animage_LBB17_17:
        cmp r14, rcx
        je animage_LBB17_18
        mov edx, eax
        mov edx, dword[r13 + 4*rdx]
        mov esi, ecx
        mov byte[rsi + rbx], dl
        mov byte[rsi + rbx + 1], dh
        shr edx, 16
        mov byte[rsi + rbx + 2], dl
        add rcx, 3
        inc eax
        jmp animage_LBB17_17
animage_LBB17_18:
        mov rax, qword[rbp - 64]
animage_LBB17_19:
        cmp rax, r12
        jae animage_LBB17_20
        mov byte[rax + rbx], 0
        inc rax
        jmp animage_LBB17_19
animage_LBB17_20:
        push 11
        pop rdi
        push 7
        pop rsi
        mov rdx, rbx
        mov rcx, r12
        xor r8d, r8d
        call native_call
        sub r15d, dword[rbp - 56]
        test rax, rax
        mov rax, qword[rbp - 48]
        jns animage_LBB17_15
animage_LBB17_21:
        shr eax, 31
        mov r12d, eax
        jmp animage_LBB17_32
animage_LBB17_28:
        push 1
        pop rax
        mov r12d, eax
animage_LBB17_32:
        mov r14, qword[rbp - 136]
        lea r15, [animage_L_str_42]
animage_LBB17_33:
        test r12d, r12d
        je animage_LBB17_35
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je animage_LBB17_36
animage_LBB17_35:
        xor ebx, ebx
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp animage_LBB17_37
animage_LBB17_36:
        push 1
        pop rbx
        lea rdi, [filename]
        mov rsi, r14
        call copy_name
        lea r15, [animage_L_str_41]
animage_LBB17_37:
        mov qword[status], r15
        mov eax, ebx
        add rsp, 1128
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
parse:
        push rbp
        mov rbp, rsp
        xor ecx, ecx
animage_LBB18_1:
        movsx edx, byte[rdi]
        test edx, edx
        je animage_LBB18_2
        xor eax, eax
        cmp dl, 48
        jl animage_LBB18_3
        cmp dl, 57
        ja animage_LBB18_3
        cmp ecx, 4096
        ja animage_LBB18_3
        imul eax, ecx, 10
        inc rdi
        lea ecx, [rax + rdx]
        add ecx, -48
        jmp animage_LBB18_1
animage_LBB18_2:
        mov eax, ecx
animage_LBB18_3:
        pop rbp
        ret
suffix:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        call count
        mov r15d, eax
        mov rdi, rbx
        call count
        xor ecx, ecx
        sub r15d, eax
        jl animage_LBB19_5
        movsxd rdx, eax
        movsxd rsi, r15d
        xor ecx, ecx
        test eax, eax
        cmovle eax, ecx
        add r14, rsi
animage_LBB19_2:
        mov rsi, rcx
        cmp rax, rcx
        je animage_LBB19_4
        mov dil, byte[rbx + rsi]
        xor dil, byte[r14 + rsi]
        lea rcx, [rsi + 1]
        test dil, -33
        je animage_LBB19_2
animage_LBB19_4:
        xor ecx, ecx
        cmp rsi, rdx
        setge cl
animage_LBB19_5:
        mov eax, ecx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
put32:
        push rbp
        mov rbp, rsp
        xor eax, eax
animage_LBB20_1:
        cmp rax, 4
        je animage_LBB20_2
        mov byte[rdi + rax], sil
        shr esi, 8
        inc rax
        jmp animage_LBB20_1
animage_LBB20_2:
        pop rbp
        ret
snapshot:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[slot]
        inc eax
        push 3
        pop rcx
        xor edx, edx
        div ecx
        mov ebx, edx
        mov dword[slot], edx
        mov eax, dword[width]
        lea rcx, [slot_width]
        mov dword[rcx + 4*rbx], eax
        mov eax, dword[height]
        lea rcx, [slot_height]
        mov dword[rcx + 4*rbx], eax
        imul ebx, dword[stride]
        shl rbx, 2
        add rbx, qword[arena]
        mov rsi, qword[canvas]
        mov edx, dword[area]
        shl edx, 2
        mov rdi, rbx
        call memcpy
        mov qword[canvas], rbx
        mov eax, dword[back]
        cmp eax, 1
        jg animage_LBB21_2
        inc eax
        mov dword[back], eax
animage_LBB21_2:
        and dword[forward], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
dot:
        mov eax, dword[width]
        cmp eax, edi
        jbe animage_LBB22_3
        cmp dword[height], esi
        jbe animage_LBB22_3
        push rbp
        mov rbp, rsp
        mov rcx, qword[canvas]
        imul eax, esi
        add eax, edi
        cdqe
        mov dword[rcx + 4*rax], edx
        pop rbp
animage_LBB22_3:
        ret
reflect:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, edi
        call snapshot
        mov ecx, dword[width]
        cmp byte[sel], 0
        je animage_LBB23_1
        mov r13d, dword[x1]
        mov edi, dword[x2]
        mov r9d, dword[y1]
        mov r11d, dword[y2]
        jmp animage_LBB23_3
animage_LBB23_1:
        lea edi, [rcx - 1]
        mov r11d, dword[height]
        dec r11d
        xor r13d, r13d
        xor r9d, r9d
animage_LBB23_3:
        lea eax, [r11 + r9]
        mov dword[rbp - 44], eax
        lea eax, [r11 + r9]
        dec eax
        push 2
        pop r8
        cdq
        idiv r8d
        mov esi, eax
        lea eax, [rdi + r13]
        dec eax
        cdq
        idiv r8d
        test ebx, ebx
        mov rdx, qword[canvas]
        cmove esi, r11d
        mov dword[rbp - 48], esi
        mov r11d, r9d
        imul r11d, ecx
        lea r8d, [rdi + r11]
        mov qword[rbp - 64], rcx
        mov qword[rbp - 56], r13
animage_LBB23_4:
        cmp r9d, dword[rbp - 48]
        jg animage_LBB23_12
        mov esi, dword[rbp - 44]
        mov r15d, esi
        sub r15d, r9d
        imul r15d, ecx
        mov r14d, r8d
animage_LBB23_6:
        test ebx, ebx
        je animage_LBB23_7
        cmp r13d, edi
        jg animage_LBB23_9
        lea r12d, [r15 + r13]
        jmp animage_LBB23_11
animage_LBB23_7:
        mov r12d, r14d
        cmp r13d, eax
        jg animage_LBB23_9
animage_LBB23_11:
        lea r10d, [r11 + r13]
        mov ecx, dword[rdx + 4*r10]
        mov r12d, r12d
        mov esi, dword[rdx + 4*r12]
        mov dword[rdx + 4*r10], esi
        mov dword[rdx + 4*r12], ecx
        inc r13d
        dec r14d
        jmp animage_LBB23_6
animage_LBB23_9:
        inc r9d
        mov rcx, qword[rbp - 64]
        add r8d, ecx
        add r11d, ecx
        mov r13, qword[rbp - 56]
        jmp animage_LBB23_4
animage_LBB23_12:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 68], r8d
        mov r12d, edi
        xor eax, eax
        mov dword[rbp - 44], edx
        sub edx, edi
        setg al
        mov r15d, edx
        neg r15d
        cmovs r15d, edx
        mov r13d, esi
        lea eax, [2*rax - 1]
        mov dword[rbp - 60], eax
        xor eax, eax
        mov dword[rbp - 64], ecx
        sub ecx, esi
        setg al
        mov edx, ecx
        neg edx
        cmovs edx, ecx
        mov ecx, edx
        neg ecx
        mov dword[rbp - 52], ecx
        lea eax, [2*rax - 1]
        mov dword[rbp - 48], eax
        mov r14d, r15d
        mov dword[rbp - 56], edx
        sub r14d, edx
        xor ebx, ebx
animage_LBB24_1:
        mov edi, r12d
        mov esi, r13d
        mov edx, dword[rbp - 68]
        call stamp
        cmp r13d, dword[rbp - 64]
        jne animage_LBB24_3
        cmp r12d, dword[rbp - 44]
        je animage_LBB24_4
animage_LBB24_3:
        lea eax, [r14 + r14]
        cmp eax, dword[rbp - 52]
        mov ecx, dword[rbp - 56]
        cmovl ecx, ebx
        mov edx, dword[rbp - 60]
        cmovl edx, ebx
        sub r14d, ecx
        add r12d, edx
        cmp eax, r15d
        mov eax, dword[rbp - 48]
        cmovg eax, ebx
        mov ecx, r15d
        cmovg ecx, ebx
        add r13d, eax
        add ecx, r14d
        mov r14d, ecx
        jmp animage_LBB24_1
animage_LBB24_4:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
stamp:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov ebx, edx
        mov eax, dword[tool]
        test eax, eax
        je animage_LBB25_19
        cmp eax, 3
        ja animage_LBB25_10
        movsxd rcx, dword[brush]
        lea rdx, [rcx - 1]
        imul rdx, rdx, 400
        lea r8, [brush_masks]
        add r8, rdx
        cmp eax, 2
        lea r15, [spray_mask]
        cmovne r15, r8
        mov r12d, dword[width]
        lea rax, [stamp.bx]
        sub r12d, dword[rax + 4*rcx - 4]
        xor edx, edx
        test r12d, r12d
        cmovle r12d, edx
        cmp edi, r12d
        cmovl r12d, edi
        test edi, edi
        cmovs r12d, edx
        mov edi, dword[height]
        lea rax, [stamp.by]
        sub edi, dword[rax + 4*rcx - 4]
        test edi, edi
        cmovle edi, edx
        cmp esi, edi
        cmovl edi, esi
        test esi, esi
        cmovs edi, edx
        mov qword[rbp - 48], rdi
animage_LBB25_3:
        cmp rdx, 20
        je animage_LBB25_18
        mov qword[rbp - 56], rdx
        mov rax, qword[rbp - 48]
        lea r14d, [rax + rdx]
        xor r13d, r13d
animage_LBB25_5:
        cmp r13, 20
        je animage_LBB25_6
        cmp byte[r15 + r13], 0
        je animage_LBB25_9
        lea edi, [r12 + r13]
        mov esi, r14d
        mov edx, ebx
        call dot
animage_LBB25_9:
        inc r13
        jmp animage_LBB25_5
animage_LBB25_6:
        mov rdx, qword[rbp - 56]
        inc rdx
        add r15, 20
        jmp animage_LBB25_3
animage_LBB25_19:
        mov edx, ebx
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp dot
animage_LBB25_10:
        xor ecx, ecx
        cmp eax, 7
        sete cl
        mov eax, dword[brush]
        dec eax
        cdqe
        imul rcx, rcx, 125
        lea rdx, [width_masks]
        imul r12, rax, 25
        add r12, rdx
        add r12, rcx
        mov r13d, edi
        xor eax, eax
        mov qword[rbp - 48], rsi
animage_LBB25_11:
        cmp rax, 5
        je animage_LBB25_18
        mov qword[rbp - 56], rax
        lea r15d, [rax + rsi]
        xor r14d, r14d
animage_LBB25_13:
        cmp r14, 5
        je animage_LBB25_14
        cmp byte[r12 + r14], 0
        je animage_LBB25_17
        lea edi, [r14 + r13]
        mov esi, r15d
        mov edx, ebx
        call dot
animage_LBB25_17:
        inc r14
        jmp animage_LBB25_13
animage_LBB25_14:
        mov rax, qword[rbp - 56]
        inc rax
        add r12, 5
        mov rsi, qword[rbp - 48]
        jmp animage_LBB25_11
animage_LBB25_18:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
quadrant:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, ecx
        mov qword[rbp - 48], rdx
        mov ebx, esi
        mov r14d, edi
        lea r13d, [rdx + r14]
        lea r12d, [r15 + rbx]
        mov edx, dword[ink]
        mov edi, r13d
        mov esi, r12d
        call stamp
        sub ebx, r15d
        mov edx, dword[ink]
        mov edi, r13d
        mov esi, ebx
        call stamp
        sub r14d, dword[rbp - 48]
        mov edx, dword[ink]
        mov edi, r14d
        mov esi, r12d
        call stamp
        mov edx, dword[ink]
        mov edi, r14d
        mov esi, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp stamp
animage_L_str:
        db 67,97,110,110,111,116,32,111,112,101,110,32,105,109,97,103,101,0
        align 16
zooms:
        dd 1
        dd 2
        dd 3
        dd 4
        dd 8
        dd 16
animage_L_str_1:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
        align 16
menu_x:
        dd 0
        dd 38
        dd 77
        dd 165
        align 4
reltable.draw:
        dd animage_L_str_8-reltable.draw
        dd animage_L_str_9-reltable.draw
        dd animage_L_str_10-reltable.draw
        dd animage_L_str_11-reltable.draw
animage_L_str_2:
        db 88,61,0
animage_L_str_3:
        db 89,61,0
        align 16
lengths:
        dd 5
        dd 8
        dd 11
        dd 2
        align 4
reltable.draw.49:
        dd file_menu-reltable.draw.49
        dd edit_menu-reltable.draw.49
        dd instruments-reltable.draw.49
        dd filters-reltable.draw.49
animage_L_str_4:
        db 83,97,118,101,32,97,115,0
animage_L_str_5:
        db 80,73,67,84,85,82,69,32,83,73,90,69,32,88,0
animage_L_str_6:
        db 80,73,67,84,85,82,69,32,83,73,90,69,32,89,0
animage_L_str_7:
        db 79,75,0
animage_L_str_8:
        db 70,105,108,101,0
animage_L_str_9:
        db 69,100,105,116,0
animage_L_str_10:
        db 73,110,115,116,114,117,109,101,110,116,115,0
animage_L_str_11:
        db 70,105,108,116,101,114,115,0
        align 16
file_menu:
        dq animage_L_str_12
        dq animage_L_str_13
        dq animage_L_str_14
        dq animage_L_str_4
        dq animage_L_str_15
        align 16
edit_menu:
        dq animage_L_str_16
        dq animage_L_str_17
        dq animage_L_str_18
        dq animage_L_str_19
        dq animage_L_str_20
        dq animage_L_str_21
        dq animage_L_str_22
        dq animage_L_str_23
        align 16
instruments:
        dq animage_L_str_24
        dq animage_L_str_25
        dq animage_L_str_26
        dq animage_L_str_27
        dq animage_L_str_28
        dq animage_L_str_29
        dq animage_L_str_30
        dq animage_L_str_31
        dq animage_L_str_32
        dq animage_L_str_33
        dq animage_L_str_34
        align 16
filters:
        dq animage_L_str_35
        dq animage_L_str_36
animage_L_str_12:
        db 78,101,119,0
animage_L_str_13:
        db 79,112,101,110,0
animage_L_str_14:
        db 83,97,118,101,0
animage_L_str_15:
        db 69,120,105,116,0
animage_L_str_16:
        db 85,110,100,111,0
animage_L_str_17:
        db 82,101,100,111,0
animage_L_str_18:
        db 67,111,112,121,0
animage_L_str_19:
        db 80,97,115,116,101,0
animage_L_str_20:
        db 67,117,116,0
animage_L_str_21:
        db 67,108,101,97,114,32,115,99,114,101,101,110,0
animage_L_str_22:
        db 83,101,108,101,99,116,32,97,108,108,0
animage_L_str_23:
        db 67,114,111,112,32,32,67,116,114,108,43,75,0
animage_L_str_24:
        db 80,101,110,99,105,108,0
animage_L_str_25:
        db 66,114,117,115,104,0
animage_L_str_26:
        db 83,112,114,97,121,0
animage_L_str_27:
        db 76,97,115,116,105,107,0
animage_L_str_28:
        db 70,108,111,111,100,32,102,105,108,108,0
animage_L_str_29:
        db 80,105,112,101,116,107,97,0
animage_L_str_30:
        db 76,105,110,101,0
animage_L_str_31:
        db 82,101,99,116,97,110,103,108,101,0
animage_L_str_32:
        db 67,105,114,99,108,101,0
animage_L_str_33:
        db 69,108,108,105,112,115,0
animage_L_str_34:
        db 72,97,114,100,32,99,111,110,116,111,117,114,0
animage_L_str_35:
        db 82,101,102,108,101,99,116,105,111,110,32,124,0
animage_L_str_36:
        db 82,101,102,108,101,99,116,105,111,110,32,45,0
animage_L_str_37:
        db 73,110,118,97,108,105,100,32,112,105,99,116,117,114,101,32,115,105,122,101,0
animage_L_str_38:
        db 46,98,109,112,0
animage_L_str_39:
        db 46,112,110,103,0
animage_L_str_40:
        db 67,104,111,111,115,101,32,97,32,46,98,109,112,32,111,114,32,46,112,110,103,32,102,105,108,101,110,97,109,101,0
animage_L_str_41:
        db 83,97,118,101,100,0
animage_L_str_42:
        db 67,97,110,110,111,116,32,115,97,118,101,32,102,105,108,101,0
animage_L_str_43:
        db 47,85,78,84,73,84,76,69,68,46,80,78,71,0
animage_L_str_44:
        db 83,101,108,101,99,116,32,97,110,32,97,114,101,97,32,116,111,32,99,111,112,121,0
animage_L_str_45:
        db 78,111,32,99,108,105,112,98,111,97,114,100,32,105,109,97,103,101,0
animage_L_str_46:
        db 83,101,108,101,99,116,32,97,110,32,97,114,101,97,32,116,111,32,99,114,111,112,0
zoom_key.keys:
        db 49,50,51,52,56,48,0
        align 16
pick_color.digits:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
animage_L_str_47:
        db 67,97,110,110,111,116,32,111,112,101,110,32,67,111,108,111,114,68,105,97,108,111,103,0
animage_L_str_48:
        db 47,83,89,83,47,67,79,76,82,68,73,65,76,0
        align 16
stamp.bx:
        dd 4
        dd 6
        dd 8
        dd 14
        dd 6
        align 16
stamp.by:
        dd 4
        dd 4
        dd 7
        dd 14
        dd 6
virtual at editor_bss
        align 4
brush:
        rb 4
        align 16
edit:
        rb 4096
        align 8
status:
        rb 8
        align 4
quit:
        rb 1
        align 4
dragging:
        rb 4
        align 4
menu:
        rb 4
        align 4
modal:
        rb 4
        align 4
tool:
        rb 4
        align 4
sel:
        rb 1
        align 4
zoom_index:
        rb 4
        align 4
pan_x:
        rb 4
        align 4
width:
        rb 4
        align 4
pan_y:
        rb 4
        align 4
height:
        rb 4
        align 4
last_x:
        rb 4
        align 4
last_y:
        rb 4
        align 16
cursors:
        rb 56
        align 4
area:
        rb 4
        align 8
canvas:
        rb 8
        align 16
filename:
        rb 4096
        align 8
arena:
        rb 8
        align 4
forward:
        rb 4
        align 4
back:
        rb 4
        align 4
slot:
        rb 4
        align 4
poly:
        rb 4
        align 4
stride:
        rb 4
        align 4
slot_width:
        rb 12
        align 4
slot_height:
        rb 12
        align 16
palette:
        rb 1024
        align 16
row_bytes:
        rb 16384
        align 4
ink:
        rb 4
        align 4
hover_x:
        rb 4
        align 4
hover_y:
        rb 4
        align 4
x1:
        rb 4
        align 4
x2:
        rb 4
        align 4
y1:
        rb 4
        align 4
y2:
        rb 4
        align 4
dimension_field:
        rb 4
        align 1
width_text:
        rb 8
        align 1
height_text:
        rb 8
        align 8
current_cursor:
        rb 8
        align 4
first_x:
        rb 4
        align 4
first_y:
        rb 4
        align 4
move_sel:
        rb 4
end virtual
