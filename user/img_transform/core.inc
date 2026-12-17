; Generated native x86-64 assembly.
raster_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 136
        mov rbx, rdi
        and qword[client_prefix], 0
        push 13
        pop rdi
        push 57
        pop rsi
        mov edx, 811800
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_155
        add rax, qword[client_prefix]
        mov qword[frame], rax
        mov dword[client_width], 410
        mov dword[client_height], 495
        push 13
        pop rdi
        push 99
        pop rsi
        push 7
        pop rdx
        mov r8d, 6226190
        xor ecx, ecx
        call native_call
        mov rdi, rbx
        call open_image
        push 1
        pop r13
demo_LBB0_2:
        test r13d, r13d
        je demo_LBB0_70
        push 13
        pop rdi
        push 120
        pop rsi
        lea rdx, [sc]
        push 40
        pop rcx
        xor r8d, r8d
        call native_call
        mov ecx, dword[client_width]
        mov r8d, dword[client_height]
        mov r9d, dword[sc+20]
        mov edi, ecx
        xor esi, esi
        xor edx, edx
        call rect
        call toolbar_pixels
        mov r12, rax
        mov ebx, dword[client_width]
        imul eax, ebx, 7
        add eax, 2
        mov dword[rbp - 56], eax
        xor ecx, ecx
demo_LBB0_4:
        cmp rcx, 5
        je demo_LBB0_12
        lea rax, [tools]
        mov qword[rbp - 48], rcx
        mov r15d, dword[rax + 4*rcx]
        mov r13d, dword[sc+24]
        mov edi, ebx
        mov esi, r15d
        push 5
        pop r14
        mov edx, r14d
        push 20
        pop rcx
        mov r8d, ecx
        mov r9d, 7829367
        call rect
        mov edi, ebx
        mov esi, r15d
        mov edx, r14d
        push 19
        pop rcx
        mov r8d, ecx
        mov r9d, 16777215
        call rect
        lea esi, [r15 + 1]
        mov edi, ebx
        push 6
        pop rdx
        push 18
        pop rcx
        mov r8d, ecx
        mov r9d, r13d
        call rect
        mov rax, qword[frame]
        add r15d, dword[rbp - 56]
        xor ecx, ecx
demo_LBB0_6:
        cmp ecx, 16
        je demo_LBB0_11
        xor edx, edx
demo_LBB0_8:
        cmp rdx, 16
        je demo_LBB0_10
        movzx esi, byte[r12]
        shl esi, 16
        movzx edi, byte[r12 + 1]
        shl edi, 8
        or edi, esi
        movzx esi, byte[r12 + 2]
        or esi, edi
        lea edi, [r15 + rdx]
        movsxd rdi, edi
        mov dword[rax + 4*rdi], esi
        inc rdx
        add r12, 3
        jmp demo_LBB0_8
demo_LBB0_10:
        inc ecx
        add r15, rbx
        jmp demo_LBB0_6
demo_LBB0_11:
        mov rcx, qword[rbp - 48]
        inc rcx
        jmp demo_LBB0_4
demo_LBB0_12:
        mov eax, dword[t]
        lea r15d, [rbx - 19]
        cmp eax, r15d
        jle demo_LBB0_17
        mov ecx, dword[t+4]
        mov r12d, dword[client_height]
        add r12d, -40
        cmp ecx, r12d
        jle demo_LBB0_17
        mov r14d, dword[zoom]
        cdq
        idiv r14d
        mov r8d, eax
        mov eax, ecx
        cdq
        idiv r14d
        mov edi, ebx
        mov esi, 145
        push 1
        pop rdx
        mov ecx, r8d
        mov r8d, eax
        xor r9d, r9d
        call rect
        mov eax, dword[sx]
        cdq
        idiv r14d
        lea esi, [rax + 145]
        mov eax, dword[sy]
        cdq
        idiv r14d
        lea ecx, [rax + 1]
        mov eax, r15d
        cdq
        idiv r14d
        mov r8d, eax
        mov eax, r12d
        cdq
        idiv r14d
        mov edi, ebx
        mov edx, ecx
        mov ecx, r8d
        mov r8d, eax
        mov r9d, 4210816
        call rect
        lea r9, [t]
        mov rdi, qword[frame]
        xor r8d, r8d
demo_LBB0_15:
        cmp r8, 4
        je demo_LBB0_17
        mov ecx, dword[r9 + 8*r8 + 24]
        mov eax, dword[r9 + 8*r8 + 28]
        cdq
        idiv r14d
        mov esi, eax
        inc esi
        imul esi, ebx
        mov eax, ecx
        cdq
        idiv r14d
        add eax, esi
        add eax, 145
        cdqe
        mov dword[rdi + 4*rax], 16776960
        inc r8
        jmp demo_LBB0_15
demo_LBB0_17:
        mov eax, dword[t+8]
        imul eax, dword[t+12]
        lea ebx, [rax + 2*rax]
        push 1
        pop r14
demo_LBB0_18:
        cmp ebx, 1024
        jl demo_LBB0_20
        shr ebx, 10
        dec r14d
        jmp demo_LBB0_18
demo_LBB0_20:
        mov ecx, dword[sc+32]
        mov edi, 275
        push 4
        pop r15
        mov esi, r15d
        lea rdx, [demo_L_str_3]
        call text
        mov ecx, dword[sc+32]
        mov edi, eax
        mov esi, r15d
        mov edx, ebx
        call draw_number
        test r14d, r14d
        lea rdx, [demo_L_str_6]
        lea rcx, [demo_L_str_5]
        cmove rdx, rcx
        cmp r14d, 1
        lea rcx, [demo_L_str_4]
        cmove rdx, rcx
        mov ecx, dword[sc+32]
        mov edi, eax
        mov esi, r15d
        call text
        mov ecx, dword[sc+32]
        mov edi, 275
        push 13
        pop rbx
        mov esi, ebx
        lea rdx, [demo_L_str_7]
        call text
        mov edx, dword[t]
        mov ecx, dword[sc+32]
        mov edi, eax
        mov esi, ebx
        call draw_number
        mov ecx, dword[sc+32]
        mov edi, 275
        push 22
        pop rbx
        mov esi, ebx
        lea rdx, [demo_L_str_8]
        call text
        mov edx, dword[t+4]
        mov ecx, dword[sc+32]
        mov edi, eax
        mov esi, ebx
        call draw_number
        mov ecx, dword[preview]
        test ecx, ecx
        mov dword[rbp - 64], ecx
        je demo_LBB0_22
        call update
        mov ecx, dword[rbp - 64]
demo_LBB0_22:
        mov edx, dword[client_height]
        mov esi, dword[client_width]
        lea eax, [rsi - 19]
        mov edi, dword[sx]
        mov dword[rbp - 84], edi
        xor edi, edi
        test eax, eax
        cmovle eax, edi
        mov qword[rbp - 112], rax
        mov r8d, dword[sy]
        cmp edx, 41
        push 40
        pop rax
        cmovl edx, eax
        add edx, -40
        mov dword[rbp - 88], edx
        mov rax, qword[t+64]
        mov qword[rbp - 48], rax
        mov ebx, dword[t]
        mov r10d, dword[t+4]
        mov qword[rbp - 120], rsi
        imul edx, esi, 35
        add edx, 5
        mov qword[rbp - 104], r8
        imul r8d, ebx
        mov dword[rbp - 80], r10d
demo_LBB0_23:
        cmp edi, dword[rbp - 88]
        je demo_LBB0_33
        mov qword[rbp - 128], rdi
        mov rax, qword[rbp - 104]
        lea r12d, [rdi + rax]
        mov rsi, qword[frame]
        mov r13, qword[rbp - 112]
        mov eax, dword[rbp - 84]
        mov r15d, eax
        mov dword[rbp - 92], edx
        mov r14d, edx
        mov qword[rbp - 56], r8
        mov qword[rbp - 72], rsi
demo_LBB0_25:
        sub r13, 1
        jb demo_LBB0_32
        mov eax, 8421504
        cmp r15d, ebx
        jae demo_LBB0_31
        cmp r12d, r10d
        jae demo_LBB0_31
        test ecx, ecx
        je demo_LBB0_30
        lea eax, [r8 + r15]
        cdqe
        mov rdx, qword[rbp - 48]
        mov eax, dword[rdx + 4*rax]
        jmp demo_LBB0_31
demo_LBB0_30:
        mov edi, r15d
        mov esi, r12d
        call sample
        mov rsi, qword[rbp - 72]
        mov r8, qword[rbp - 56]
        mov r10d, dword[rbp - 80]
        mov ecx, dword[rbp - 64]
demo_LBB0_31:
        movsxd r14, r14d
        mov dword[rsi + 4*r14], eax
        inc r14d
        inc r15d
        jmp demo_LBB0_25
demo_LBB0_32:
        mov rdi, qword[rbp - 128]
        inc edi
        mov edx, dword[rbp - 92]
        add edx, dword[rbp - 120]
        add r8d, ebx
        jmp demo_LBB0_23
demo_LBB0_33:
        cmp dword[t], 0
        je demo_LBB0_51
        test ecx, ecx
        je demo_LBB0_36
        mov edi, dword[full]
        lea rsi, [rbp - 176]
        call target
        jmp demo_LBB0_40
demo_LBB0_36:
        xor eax, eax
        lea rdx, [t]
demo_LBB0_37:
        cmp rax, 4
        je demo_LBB0_39
        mov rcx, qword[rdx + 8*rax + 24]
        mov qword[rbp + 8*rax - 176], rcx
        inc rax
        jmp demo_LBB0_37
demo_LBB0_39:
        call center
        mov qword[rbp - 144], rax
demo_LBB0_40:
        xor eax, eax
demo_LBB0_41:
        cmp rax, 4
        je demo_LBB0_47
        lea rcx, [rax + 1]
        mov qword[rbp - 64], rcx
        and ecx, 3
        mov rbx, qword[rbp + 8*rax - 176]
        mov r12, qword[rbp + 8*rcx - 176]
        mov r15, rbx
        shr r15, 32
        mov rcx, r12
        shr rcx, 32
        mov eax, ebx
        sub eax, r12d
        mov r14d, eax
        neg r14d
        cmovs r14d, eax
        mov eax, r15d
        mov qword[rbp - 48], rcx
        sub eax, ecx
        mov ecx, eax
        neg ecx
        cmovs ecx, eax
        mov eax, ecx
        neg eax
        mov dword[rbp - 72], eax
        mov r13d, r14d
        mov dword[rbp - 56], ecx
        sub r13d, ecx
demo_LBB0_43:
        mov edi, ebx
        mov esi, r15d
        mov edx, 8421376
        call dot
        cmp ebx, r12d
        jne demo_LBB0_45
        cmp r15d, dword[rbp - 48]
        je demo_LBB0_46
demo_LBB0_45:
        lea eax, [2*r13]
        xor ecx, ecx
        cmp ebx, r12d
        setl cl
        cmp eax, dword[rbp - 72]
        lea ecx, [rcx + rcx - 1]
        mov esi, 0
        cmovl ecx, esi
        mov edx, dword[rbp - 56]
        cmovl edx, esi
        add ebx, ecx
        sub r13d, edx
        xor ecx, ecx
        cmp r15d, dword[rbp - 48]
        setl cl
        cmp eax, r14d
        lea eax, [rcx + rcx - 1]
        mov ecx, r14d
        cmovg ecx, esi
        cmovg eax, esi
        add ecx, r13d
        add r15d, eax
        mov r13d, ecx
        jmp demo_LBB0_43
demo_LBB0_46:
        mov rax, qword[rbp - 64]
        jmp demo_LBB0_41
demo_LBB0_47:
        xor ebx, ebx
demo_LBB0_48:
        cmp ebx, 4
        jae demo_LBB0_50
        mov eax, ebx
        mov rdi, qword[rbp + 8*rax - 176]
        mov esi, ebx
        call marker
        cmp dword[preview], 1
        sbb ebx, 0
        add ebx, 2
        jmp demo_LBB0_48
demo_LBB0_50:
        mov rdi, qword[rbp - 144]
        push 4
        pop rsi
        call marker
demo_LBB0_51:
        mov ebx, dword[guide_x]
        test ebx, ebx
        js demo_LBB0_55
        mov r15d, dword[sy]
        mov eax, dword[client_height]
        lea r14d, [r15 + rax]
        add r14d, -40
        lea r12d, [rbx + 1]
demo_LBB0_53:
        cmp r15d, r14d
        jge demo_LBB0_55
        mov edi, ebx
        mov esi, r15d
        mov edx, 16777215
        call dot
        mov edi, r12d
        mov esi, r15d
        xor edx, edx
        call dot
        inc r15d
        jmp demo_LBB0_53
demo_LBB0_55:
        mov r15d, dword[guide_y]
        mov ebx, dword[client_width]
        test r15d, r15d
        js demo_LBB0_59
        mov r12d, dword[sx]
        lea r14d, [rbx + r12]
        add r14d, -19
        lea r13d, [r15 + 1]
demo_LBB0_57:
        cmp r12d, r14d
        jge demo_LBB0_59
        mov edi, r12d
        mov esi, r15d
        mov edx, 16777215
        call dot
        mov edi, r12d
        mov esi, r13d
        xor edx, edx
        call dot
        inc r12d
        jmp demo_LBB0_57
demo_LBB0_59:
        mov r15, qword[notice]
        test r15, r15
        je demo_LBB0_61
        mov r9d, dword[sc+20]
        mov edi, ebx
        push 5
        pop rsi
        push 35
        pop rdx
        mov ecx, 150
        push 14
        pop r8
        call rect
        mov ecx, dword[sc+32]
        push 9
        pop rdi
        push 38
        pop rsi
        mov rdx, r15
        call text
        mov ebx, dword[client_width]
demo_LBB0_61:
        mov r12d, dword[client_height]
        cmp byte[about], 1
        jne demo_LBB0_63
        mov r15d, ebx
        shr r15d, 1
        lea esi, [r15 - 125]
        shr r12d, 1
        lea edx, [r12 - 21]
        mov r9d, dword[sc+24]
        mov edi, ebx
        mov ecx, 250
        push 57
        pop r8
        call rect
        add r15d, -117
        add r12d, -14
        mov ecx, dword[sc+28]
        mov edi, r15d
        mov esi, r12d
        lea rdx, [demo_L_str_9]
        call text
        mov edi, dword[client_width]
        shr edi, 1
        add edi, -117
        mov esi, dword[client_height]
        shr esi, 1
        mov ecx, dword[sc+28]
        lea rdx, [demo_L_str_10]
        call text
        mov edi, dword[client_width]
        shr edi, 1
        add edi, -117
        mov esi, dword[client_height]
        shr esi, 1
        add esi, 14
        mov ecx, dword[sc+28]
        lea rdx, [demo_L_str_11]
        call text
        mov r12d, dword[client_height]
        mov ebx, dword[client_width]
demo_LBB0_63:
        lea eax, [r12 - 2]
        imul eax, ebx
        add eax, -4
        lea ecx, [rbx + 2*rbx]
        xor edx, edx
        push 3
        pop rsi
demo_LBB0_64:
        cmp edx, 3
        je demo_LBB0_69
        mov rdi, qword[frame]
        mov r8, rsi
        mov r9d, eax
demo_LBB0_66:
        sub r8, 1
        jb demo_LBB0_68
        lea r10d, [r9 + 1]
        movsxd r10, r10d
        mov dword[rdi + 4*r10], 7898768
        movsxd r9, r9d
        mov dword[rdi + 4*r9], 12634319
        add r9d, -3
        jmp demo_LBB0_66
demo_LBB0_68:
        inc edx
        dec rsi
        sub eax, ecx
        jmp demo_LBB0_64
demo_LBB0_69:
        mov edi, ebx
        mov esi, r12d
        call present
demo_LBB0_70:
        movzx edx, byte[retry_resize]
        mov eax, edx
        xor al, 1
        movzx esi, al
        shl esi, 12
        or rsi, 2051
        dec rdx
        or rdx, 25
        cmp dword[drag], 0
        push 1
        pop rax
        cmovne rdx, rax
        push 15
        pop rdi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_155
        mov rbx, rax
        mov r13d, ebx
        and r13d, 2049
        bt ebx, 12
        jb demo_LBB0_73
        test byte[retry_resize], 1
        je demo_LBB0_83
demo_LBB0_73:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov byte[retry_resize], 0
        test rax, rax
        jle demo_LBB0_83
        mov r15, rax
        mov dword[rbp - 72], r13d
        movzx edx, r15w
        mov r12d, r15d
        shr r12d, 16
        mov rcx, qword[client_prefix]
        mov eax, dword[client_width]
        mov r14d, dword[client_height]
        imul r14, rax
        lea rsi, [4*r14]
        mov qword[rbp - 64], rdx
        lea eax, [4*rdx]
        mov r13, r12
        imul r13, rax
        mov qword[rbp - 80], rcx
        add rcx, r13
        mov qword[rbp - 48], rsi
        cmp r13, rsi
        mov qword[rbp - 56], rcx
        jle demo_LBB0_76
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_82
demo_LBB0_76:
        push 13
        pop rdi
        push 99
        pop rsi
        push 8
        pop rdx
        xor ecx, ecx
        mov r8, r15
        call native_call
        cmp rax, r15
        jne demo_LBB0_80
        mov rax, qword[rbp - 64]
        mov dword[client_width], eax
        mov dword[client_height], r12d
        cmp r13, qword[rbp - 48]
        jge demo_LBB0_79
        push 13
        pop rdi
        push 57
        pop rsi
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        xor r8d, r8d
        call native_call
demo_LBB0_79:
        and dword[drag], 0
        mov edi, dword[sx]
        mov esi, dword[sy]
        call pan
        push 1
        pop r13
        jmp demo_LBB0_83
demo_LBB0_80:
        cmp r13, qword[rbp - 48]
        jle demo_LBB0_82
        mov rax, qword[rbp - 80]
        lea rdx, [rax + 4*r14]
        push 13
        pop rdi
        push 57
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
demo_LBB0_82:
        mov byte[retry_resize], 1
        mov r13d, dword[rbp - 72]
demo_LBB0_83:
        test bl, 1
        je demo_LBB0_95
        call key_event
        cmp byte[about], 1
        jne demo_LBB0_86
        mov byte[about], 0
        jmp demo_LBB0_95
demo_LBB0_86:
        mov r15d, eax
        mov r14d, eax
        shr r14d, 8
        movzx r12d, r14b
        and qword[notice], 0
        cmp r12d, 1
        je demo_LBB0_155
        call modifiers
        test al, 4
        jne demo_LBB0_90
        cmp r15b, 19
        je demo_LBB0_90
        movzx eax, r15b
        cmp eax, 15
        jne demo_LBB0_124
demo_LBB0_90:
        cmp r14b, 31
        je demo_LBB0_93
        movzx eax, r14b
        cmp eax, 24
        jne demo_LBB0_95
        xor edi, edi
        jmp demo_LBB0_94
demo_LBB0_93:
        push 1
        pop rdi
demo_LBB0_94:
        call tool
demo_LBB0_95:
        test bl, 2
        jne demo_LBB0_97
        cmp dword[drag], 0
        je demo_LBB0_2
demo_LBB0_97:
        call block_pointer
        mov rcx, rax
        movzx ebx, cx
        mov r15d, ecx
        shr r15d, 16
        mov r10, rax
        shr r10, 32
        bt r10d, 8
        jb demo_LBB0_106
        xor eax, eax
        cmp dword[drag], 0
        je demo_LBB0_133
        test r10b, 1
        jne demo_LBB0_101
        and dword[drag], 0
demo_LBB0_101:
        cmp ebx, dword[client_width]
        jge demo_LBB0_133
        cmp r15d, dword[client_height]
        jge demo_LBB0_133
        mov edi, dword[mx]
        mov ecx, edi
        xor ecx, ebx
        mov esi, dword[my]
        mov edx, esi
        xor edx, r15d
        or edx, ecx
        je demo_LBB0_133
        mov eax, dword[selected]
        test eax, eax
        js demo_LBB0_130
        mov ecx, dword[sx]
        lea esi, [rbx + rcx]
        add esi, -5
        mov ecx, dword[sy]
        lea edx, [r15 + rcx]
        add edx, -35
        mov edi, eax
        call set_point
        jmp demo_LBB0_131
demo_LBB0_106:
        and dword[drag], 0
        and qword[notice], 0
        cmp byte[about], 1
        jne demo_LBB0_108
        mov byte[about], 0
        jmp demo_LBB0_132
demo_LBB0_108:
        lea eax, [rcx - 327680]
        cmp eax, 1310719
        ja demo_LBB0_113
        lea eax, [rbx - 20]
        lea rdx, [tools]
        xor edi, edi
demo_LBB0_110:
        cmp rdi, 5
        je demo_LBB0_113
        mov esi, dword[rdx]
        cmp ebx, esi
        setge r8b
        cmp esi, eax
        setg sil
        and sil, r8b
        cmp sil, 1
        je demo_LBB0_129
        inc rdi
        add rdx, 4
        jmp demo_LBB0_110
demo_LBB0_113:
        mov r8d, dword[t]
        mov r11d, dword[client_width]
        lea edi, [r11 - 19]
        cmp r8d, edi
        jle demo_LBB0_119
        mov r9d, dword[t+4]
        mov esi, dword[client_height]
        add esi, -40
        cmp r9d, esi
        setg al
        cmp ebx, 145
        setae dl
        and dl, al
        cmp dl, 1
        jne demo_LBB0_119
        mov r14d, dword[zoom]
        mov eax, r8d
        cdq
        idiv r14d
        cmp ecx, 65536
        jb demo_LBB0_119
        add eax, 145
        cmp ebx, eax
        jge demo_LBB0_119
        mov eax, r9d
        cdq
        idiv r14d
        inc eax
        cmp r15d, eax
        jge demo_LBB0_119
        add ebx, -145
        imul ebx, r14d
        mov eax, edi
        cdq
        push -2
        pop rcx
        idiv ecx
        add ebx, eax
        dec r15d
        imul r15d, r14d
        mov eax, esi
        cdq
        idiv ecx
        add r15d, eax
        mov edi, ebx
        mov esi, r15d
        call pan
        jmp demo_LBB0_132
demo_LBB0_119:
        test r8d, r8d
        sete al
        cmp ebx, 5
        setb dl
        or dl, al
        push 1
        pop rax
        jne demo_LBB0_133
        add r11d, -14
        cmp ebx, r11d
        setge al
        cmp ecx, 2293760
        setb cl
        or cl, al
        push 1
        pop rax
        jne demo_LBB0_133
        mov ecx, dword[client_height]
        add ecx, -5
        cmp r15d, ecx
        jge demo_LBB0_133
        or dword[selected], -1
        cmp dword[preview], 0
        lea r8, [t]
        je demo_LBB0_144
demo_LBB0_123:
        mov dword[mx], ebx
        mov dword[my], r15d
        and r10d, 1
        mov dword[drag], r10d
        jmp demo_LBB0_132
demo_LBB0_124:
        cmp dword[t], 0
        je demo_LBB0_95
        xor esi, esi
        cmp r12d, 77
        sete dil
        xor eax, eax
        cmp r12d, 75
        sete r9b
        xor ecx, ecx
        cmp r12d, 80
        sete r8b
        xor edx, edx
        cmp r12d, 72
        sete r10b
        mov r11d, r9d
        xor r11b, dil
        mov r15d, r10d
        xor r15b, r8b
        or r15b, r11b
        cmp r15b, 1
        jne demo_LBB0_134
        mov sil, dil
        mov al, r9b
        sub esi, eax
        mov cl, r8b
        mov dl, r10b
        sub ecx, edx
        movsxd rdi, dword[selected]
        test rdi, rdi
        js demo_LBB0_143
        lea rax, [t]
        add esi, dword[rax + 8*rdi + 24]
        add ecx, dword[rax + 8*rdi + 28]
        mov edx, ecx
demo_LBB0_128:
        call set_point
        jmp demo_LBB0_95
demo_LBB0_129:
        call tool
        jmp demo_LBB0_132
demo_LBB0_130:
        sub edi, ebx
        add edi, dword[sx]
        sub esi, r15d
        add esi, dword[sy]
        call pan
demo_LBB0_131:
        mov dword[mx], ebx
        mov dword[my], r15d
demo_LBB0_132:
        push 1
        pop rax
demo_LBB0_133:
        or r13d, eax
        jmp demo_LBB0_2
demo_LBB0_134:
        cmp r14b, 47
        ja demo_LBB0_95
        movzx r15d, r14b
        mov rax, 140771848093758
        bt rax, r15
        jae demo_LBB0_95
        call block_pointer
        movzx esi, ax
        add esi, -5
        mov ecx, dword[client_width]
        add ecx, -19
        cmp esi, ecx
        jae demo_LBB0_95
        shr eax, 16
        add eax, -35
        mov ecx, dword[client_height]
        add ecx, -40
        cmp eax, ecx
        jae demo_LBB0_95
        add esi, dword[sx]
        cmp r14b, 47
        je demo_LBB0_150
        add eax, dword[sy]
        cmp r15d, 35
        jne demo_LBB0_153
        push -1
        pop rcx
        cmp dword[guide_y], eax
        je demo_LBB0_142
        mov ecx, dword[t+4]
        cmp eax, ecx
        cmovl ecx, eax
        test eax, eax
        mov eax, 0
        cmovs ecx, eax
demo_LBB0_142:
        mov dword[guide_y], ecx
        jmp demo_LBB0_95
demo_LBB0_143:
        mov eax, dword[client_width]
        add eax, -19
        imul eax, esi
        cdq
        push 2
        pop rsi
        idiv esi
        mov edi, eax
        add edi, dword[sx]
        mov eax, dword[client_height]
        add eax, -40
        imul eax, ecx
        cdq
        idiv esi
        add eax, dword[sy]
        mov esi, eax
        call pan
        jmp demo_LBB0_95
demo_LBB0_144:
        mov eax, dword[sx]
        add eax, ebx
        mov ecx, dword[sy]
        add ecx, r15d
        xor edx, edx
demo_LBB0_145:
        cmp rdx, 4
        je demo_LBB0_123
        mov esi, dword[r8 + 8*rdx + 24]
        sub esi, eax
        add esi, 5
        mov edi, esi
        neg edi
        cmovs edi, esi
        cmp edi, 5
        jg demo_LBB0_148
        mov esi, dword[r8 + 8*rdx + 28]
        sub esi, ecx
        add esi, 35
        mov edi, esi
        neg edi
        cmovs edi, esi
        cmp edi, 5
        jle demo_LBB0_149
demo_LBB0_148:
        inc rdx
        jmp demo_LBB0_145
demo_LBB0_149:
        mov dword[selected], edx
        jmp demo_LBB0_123
demo_LBB0_150:
        push -1
        pop rax
        cmp dword[guide_x], esi
        je demo_LBB0_152
        mov eax, dword[t]
        cmp esi, eax
        cmovl eax, esi
        test esi, esi
        mov ecx, 0
        cmovs eax, ecx
demo_LBB0_152:
        mov dword[guide_x], eax
        jmp demo_LBB0_95
demo_LBB0_153:
        cmp dword[preview], 0
        jne demo_LBB0_95
        add r12d, -2
        mov edi, r12d
        mov edx, eax
        jmp demo_LBB0_128
demo_LBB0_155:
        add rsp, 136
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
open_image:
        test rdi, rdi
        je demo_LBB1_10
        mov rsi, rdi
        cmp byte[rdi], 0
        je demo_LBB1_10
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 168
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r15, rax
        test r15d, r15d
        js demo_LBB1_7
        mov eax, dword[client_width]
        mov ebx, dword[client_height]
        imul rbx, rax
        shl rbx, 2
        add rbx, qword[client_prefix]
        mov r14d, r15d
        and r14d, 2147483647
        push 7
        pop rdi
        push 2
        pop rcx
        mov rsi, r14
        xor edx, edx
        xor r8d, r8d
        call native_call
        cmp rax, 8
        jl demo_LBB1_5
        mov r13, rax
        push 7
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je demo_LBB1_11
demo_LBB1_5:
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
demo_LBB1_6:
        mov rdi, rbx
        call k64_image_resize
        lea rax, [demo_L_str_1]
        jmp demo_LBB1_8
demo_LBB1_7:
        lea rax, [demo_L_str]
demo_LBB1_8:
        mov qword[notice], rax
demo_LBB1_9:
        add rsp, 168
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
demo_LBB1_10:
        ret
demo_LBB1_11:
        cmp r13, 54
        push 54
        pop rdx
        cmovb rdx, r13
        lea rsi, [rbp - 192]
        mov edi, r15d
        call read_exact
        test eax, eax
        je demo_LBB1_5
        mov eax, dword[rbp - 192]
        mov ecx, dword[rbp - 188]
        mov edx, eax
        xor edx, 1196314761
        mov esi, ecx
        xor esi, 169478669
        or esi, edx
        sete r9b
        jne demo_LBB1_15
        cmp r13, 54
        jb demo_LBB1_5
        mov edx, dword[rbp - 176]
        mov r12d, dword[rbp - 172]
        bswap edx
        bswap r12d
        jmp demo_LBB1_20
demo_LBB1_15:
        cmp ax, 19778
        je demo_LBB1_18
        movzx edx, ax
        cmp edx, 55551
        jne demo_LBB1_26
        lea rcx, [rbp - 136]
        mov edi, r15d
        mov rsi, r13
        mov rdx, rbx
        mov r8d, 4096
        mov r9d, 8388608
        call k64_jpeg_file
        jmp demo_LBB1_58
demo_LBB1_18:
        cmp r13, 54
        jb demo_LBB1_5
        mov edx, dword[rbp - 174]
        mov r12d, dword[rbp - 170]
demo_LBB1_20:
        mov r8d, r12d
        neg r8d
        cmovs r8d, r12d
        test r9b, r9b
        mov esi, r8d
        cmovne esi, r12d
        mov eax, -4097
        lea ecx, [rdx + rax]
        cmp ecx, -4096
        jb demo_LBB1_5
        add eax, esi
        cmp eax, -4096
        jb demo_LBB1_5
        mov edi, esi
        imul edi, edx
        cmp edi, 8388608
        ja demo_LBB1_5
        shl edi, 2
        add rdi, rbx
        mov qword[rbp - 96], rdx
        mov dword[rbp - 44], esi
        mov dword[rbp - 64], r8d
        mov byte[rbp - 80], r9b
        call k64_image_resize
        mov sil, byte[rbp - 80]
        mov r11d, dword[rbp - 64]
        mov edx, dword[rbp - 44]
        mov rcx, qword[rbp - 96]
        test rax, rax
        js demo_LBB1_5
        mov qword[rbp - 136], rax
        mov dword[rbp - 120], ecx
        mov dword[rbp - 116], edx
        add rax, rbx
        mov qword[rbp - 128], rax
        test sil, sil
        je demo_LBB1_30
        mov edi, r15d
        mov rsi, r13
        mov rdx, rax
        mov r8d, r12d
        call decode_png
        test eax, eax
        sete r15b
        jmp demo_LBB1_62
demo_LBB1_26:
        cmp eax, 2771273
        je demo_LBB1_29
        cmp eax, 1886218599
        je demo_LBB1_55
        cmp eax, 704662861
        jne demo_LBB1_57
demo_LBB1_29:
        lea rcx, [rbp - 136]
        mov edi, r15d
        mov rsi, r13
        mov rdx, rbx
        mov r8d, 4096
        mov r9d, 8388608
        call k64_tiff_file
        jmp demo_LBB1_58
demo_LBB1_30:
        mov edx, dword[rbp - 178]
        cmp rdx, 40
        jb demo_LBB1_5
        mov r10d, dword[rbp - 182]
        lea rdi, [rdx + 14]
        cmp rdi, r10
        ja demo_LBB1_5
        cmp word[rbp - 166], 1
        jne demo_LBB1_5
        cmp dword[rbp - 162], 0
        jne demo_LBB1_5
        movzx r8d, word[rbp - 164]
        movzx r9d, r8w
        mov r12d, dword[rbp - 170]
        mov esi, r9d
        and esi, -17
        mov dword[rbp - 48], r9d
        mov r9d, r9d
        mov qword[rbp - 80], r9
        cmp esi, 8
        je demo_LBB1_37
        cmp dword[rbp - 48], 32
        ja demo_LBB1_5
        mov rsi, 4294967314
        mov r9, qword[rbp - 80]
        bt rsi, r9
        jae demo_LBB1_5
demo_LBB1_37:
        mov esi, ecx
        imul esi, dword[rbp - 48]
        add esi, 31
        shr esi, 3
        and esi, 134217724
        mov ecx, r11d
        mov qword[rbp - 208], rsi
        imul rcx, rsi
        add rcx, r10
        cmp rcx, r13
        ja demo_LBB1_5
        mov qword[rbp - 64], 0
        cmp r8w, 8
        mov qword[rbp - 200], rax
        mov word[rbp - 50], r8w
        ja demo_LBB1_43
        mov r8d, dword[rbp - 146]
        push 1
        pop rsi
        mov ecx, dword[rbp - 48]
        shl esi, cl
        test r8d, r8d
        cmove r8d, esi
        mov qword[rbp - 64], r8
        cmp r8d, esi
        ja demo_LBB1_5
        mov rax, qword[rbp - 64]
        lea eax, [4*rax]
        add rdi, rax
        cmp rdi, r10
        ja demo_LBB1_5
        mov r13, rax
        add edx, 14
        push 7
        pop rdi
        mov rsi, r14
        xor ecx, ecx
        xor r8d, r8d
        mov qword[rbp - 88], r10
        call native_call
        test rax, rax
        js demo_LBB1_5
        lea rsi, [palette]
        mov edi, r15d
        mov edx, r13d
        call read_exact
        mov r10, qword[rbp - 88]
        test eax, eax
        je demo_LBB1_5
demo_LBB1_43:
        push 7
        pop rdi
        mov rsi, r14
        mov rdx, r10
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov r10d, dword[rbp - 44]
        mov rdx, qword[rbp - 96]
        test rax, rax
        js demo_LBB1_5
        mov dword[rbp - 100], r12d
        push -1
        pop rax
        mov ecx, dword[rbp - 48]
        shl eax, cl
        not eax
        mov dword[rbp - 88], eax
        mov r13d, ecx
        shr r13d, 3
        mov r12d, edx
        xor eax, eax
demo_LBB1_45:
        mov qword[rbp - 72], rax
        cmp eax, r10d
        je demo_LBB1_66
        mov edi, r15d
        lea rsi, [row_bytes]
        mov rdx, qword[rbp - 208]
        call read_exact
        test eax, eax
        je demo_LBB1_67
        mov rcx, qword[rbp - 72]
        mov eax, ecx
        not eax
        mov r10d, dword[rbp - 44]
        add eax, r10d
        cmp dword[rbp - 100], 0
        cmovle eax, ecx
        imul eax, dword[rbp - 96]
        mov rcx, qword[rbp - 200]
        lea rax, [rcx + 4*rax]
        xor edx, edx
        lea rsi, [row_bytes+2]
        xor edi, edi
        movzx r11d, word[rbp - 50]
demo_LBB1_48:
        cmp r12, rdi
        je demo_LBB1_54
        cmp r11w, 24
        jb demo_LBB1_51
        movzx r8d, word[rsi - 2]
        movzx ecx, byte[rsi]
        shl ecx, 16
        or ecx, r8d
        jmp demo_LBB1_53
demo_LBB1_51:
        mov r9d, edx
        and r9d, 7
        add r9d, dword[rbp - 48]
        mov ecx, edx
        shr ecx, 3
        lea r8, [row_bytes]
        movzx r8d, byte[rcx + r8]
        mov cl, 8
        sub cl, r9b
        shr r8d, cl
        and r8d, dword[rbp - 88]
        cmp r8d, dword[rbp - 64]
        jae demo_LBB1_67
        mov ecx, r8d
        lea r8, [palette]
        mov ecx, dword[r8 + 4*rcx]
        mov r8d, 16777215
        and ecx, r8d
demo_LBB1_53:
        mov dword[rax + 4*rdi], ecx
        inc rdi
        add rsi, r13
        add rdx, qword[rbp - 80]
        jmp demo_LBB1_48
demo_LBB1_54:
        mov rax, qword[rbp - 72]
        inc eax
        jmp demo_LBB1_45
demo_LBB1_55:
        cmp ecx, 1717794848
        jne demo_LBB1_57
        lea rcx, [rbp - 136]
        mov edi, r15d
        mov rsi, r13
        mov rdx, rbx
        mov r8d, 4096
        mov r9d, 8388608
        call k64_xcf_file
        jmp demo_LBB1_58
demo_LBB1_57:
        lea rcx, [rbp - 136]
        mov edi, r15d
        mov rsi, r13
        mov rdx, rbx
        call k64_xbm_file
demo_LBB1_58:
        test eax, eax
        jne demo_LBB1_5
        mov eax, dword[rbp - 120]
        test eax, eax
        je demo_LBB1_5
        mov ecx, dword[rbp - 116]
        cmp eax, 4097
        setae dl
        lea esi, [rcx - 1]
        cmp esi, 4096
        setae sil
        or sil, dl
        jne demo_LBB1_5
        imul ecx, eax
        cmp ecx, 8388609
        setb r15b
demo_LBB1_62:
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r15b, r15b
        je demo_LBB1_6
        lea r15, [rbp - 136]
        mov r14d, dword[r15 + 16]
        mov edi, r14d
        call pad
        mov r13d, eax
        mov r12d, dword[r15 + 20]
        mov edi, r12d
        call pad
        mov r15d, eax
        mov dword[rbp - 44], r13d
        imul eax, r13d
        imul r12d, r14d
        add r12d, eax
        mov eax, dword[client_width]
        mov ecx, dword[client_height]
        imul rcx, rax
        shl rcx, 2
        lea rsi, [rcx + 4*r12]
        lea rdi, [rbp - 136]
        mov rdx, rbx
        call k64_install_image
        test eax, eax
        je demo_LBB1_65
        lea rax, [demo_L_str_2]
        jmp demo_LBB1_8
demo_LBB1_65:
        shl r12, 2
        mov qword[client_prefix], r12
        mov rax, qword[rbp - 136]
        add r12, rax
        mov qword[frame], r12
        mov edx, dword[rbp - 120]
        mov r10d, dword[rbp - 44]
        mov edi, r10d
        sub edi, edx
        shr edi, 1
        mov r8d, dword[rbp - 116]
        mov esi, r15d
        sub esi, r8d
        shr esi, 1
        mov r9d, r10d
        sub r9d, edi
        mov ecx, r15d
        sub ecx, esi
        mov dword[t], r10d
        mov dword[t+4], r15d
        mov dword[t+8], edx
        mov dword[t+12], r8d
        imul r8d, edx
        lea rdx, [rax + 4*r8]
        mov dword[t+16], edi
        mov dword[t+20], esi
        mov dword[t+24], edi
        mov dword[t+28], esi
        mov dword[t+32], r9d
        mov dword[t+36], esi
        mov dword[t+40], r9d
        or dword[guide_y], -1
        mov dword[t+44], ecx
        or dword[guide_x], -1
        mov dword[t+48], edi
        or dword[selected], -1
        mov dword[t+52], ecx
        and dword[drag], 0
        mov qword[t+56], rax
        and dword[preview], 0
        mov qword[t+64], rdx
        and qword[notice], 0
        mov byte[dirty], 1
        mov eax, dword[client_width]
        add eax, -19
        push -2
        pop rcx
        cdq
        idiv ecx
        add edi, eax
        mov eax, dword[client_height]
        add eax, -40
        cdq
        idiv ecx
        add esi, eax
        call pan
        jmp demo_LBB1_9
demo_LBB1_66:
        mov eax, dword[rbp - 44]
        mov qword[rbp - 72], rax
demo_LBB1_67:
        mov rax, qword[rbp - 72]
        cmp eax, dword[rbp - 44]
        setae r15b
        jmp demo_LBB1_62
pan:
        push rbp
        mov rbp, rsp
        mov edx, dword[client_width]
        add edx, -19
        mov ecx, dword[t]
        mov eax, ecx
        sub eax, edx
        jge demo_LBB2_2
        push 2
        pop rdi
        cdq
        idiv edi
        mov edx, eax
        jmp demo_LBB2_3
demo_LBB2_2:
        cmp edi, eax
        cmovl eax, edi
        xor edx, edx
        test edi, edi
        cmovns edx, eax
demo_LBB2_3:
        mov dword[sx], edx
        mov edx, dword[client_height]
        add edx, -40
        mov edi, dword[t+4]
        mov eax, edi
        sub eax, edx
        jge demo_LBB2_5
        push 2
        pop rsi
        cdq
        idiv esi
        mov edx, eax
        jmp demo_LBB2_6
demo_LBB2_5:
        cmp esi, eax
        cmovl eax, esi
        xor edx, edx
        test esi, esi
        cmovns edx, eax
demo_LBB2_6:
        push 2
        pop rsi
        mov dword[sy], edx
demo_LBB2_7:
        mov eax, ecx
        cdq
        idiv esi
        cmp eax, 100
        jg demo_LBB2_9
        mov eax, edi
        cdq
        idiv esi
        cmp eax, 33
        jl demo_LBB2_10
demo_LBB2_9:
        add esi, esi
        jmp demo_LBB2_7
demo_LBB2_10:
        mov dword[zoom], esi
        pop rbp
        ret
pad:
        push rbp
        mov rbp, rsp
        push 8
        pop rcx
demo_LBB3_1:
        mov eax, ecx
        lea ecx, [rax + rax]
        cmp eax, edi
        jl demo_LBB3_1
        pop rbp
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
demo_LBB4_1:
        test ebx, ebx
        je demo_LBB4_2
        mov eax, 32768
        cmp ebx, eax
        mov ecx, 32768
        cmovb ecx, ebx
        xor r13d, r13d
        mov rdi, r12
        mov rsi, r15
        mov rdx, r14
        xor r8d, r8d
        call native_call
        sub ebx, eax
        add r14, rax
        test rax, rax
        jg demo_LBB4_1
        jmp demo_LBB4_4
demo_LBB4_2:
        push 1
        pop rax
        mov r13d, eax
demo_LBB4_4:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
rect:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        test r8d, r8d
        cmovle r8d, eax
        imul edx, edi
        add edx, esi
demo_LBB5_1:
        cmp eax, r8d
        je demo_LBB5_6
        mov rsi, qword[frame]
        mov r10d, edx
        mov r11, rcx
demo_LBB5_3:
        sub r11, 1
        jb demo_LBB5_4
        movsxd r10, r10d
        mov dword[rsi + 4*r10], r9d
        inc r10d
        jmp demo_LBB5_3
demo_LBB5_4:
        inc eax
        add edx, edi
        jmp demo_LBB5_1
demo_LBB5_6:
        pop rbp
        ret
text:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, ecx
        mov r14, rdx
        mov r15d, esi
        lea r13d, [r15 + 9]
demo_LBB6_1:
        mov r12d, edi
        cmp byte[r14], 0
        je demo_LBB6_15
        call glyphs
        lea edi, [r12 + 6]
        test r12d, r12d
        js demo_LBB6_14
        test r15d, r15d
        js demo_LBB6_14
        mov ecx, dword[client_width]
        cmp edi, ecx
        jg demo_LBB6_14
        cmp r13d, dword[client_height]
        jg demo_LBB6_14
        movzx edx, byte[r14]
        lea rdx, [rdx + 8*rdx]
        add rax, rdx
        mov edx, r15d
        imul edx, ecx
        add r12d, edx
        xor edx, edx
demo_LBB6_7:
        cmp rdx, 9
        je demo_LBB6_14
        mov rsi, qword[frame]
        xor r8d, r8d
demo_LBB6_9:
        cmp r8, 6
        je demo_LBB6_10
        movzx r9d, byte[rax + rdx]
        bt r9d, r8d
        jae demo_LBB6_13
        lea r9d, [r12 + r8]
        movsxd r9, r9d
        mov dword[rsi + 4*r9], ebx
demo_LBB6_13:
        inc r8
        jmp demo_LBB6_9
demo_LBB6_10:
        inc rdx
        add r12, rcx
        jmp demo_LBB6_7
demo_LBB6_14:
        inc r14
        jmp demo_LBB6_1
demo_LBB6_15:
        mov eax, r12d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
draw_number:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov r8d, edx
        mov byte[rbp - 1], 0
        push 10
        pop r9
        mov r10d, r9d
demo_LBB7_1:
        mov eax, r8d
        cdq
        idiv r9d
        add dl, 48
        movsxd r11, r10d
        mov byte[rbp + r11 - 12], dl
        add r8d, 9
        lea r10d, [r11 - 1]
        cmp r8d, 18
        mov r8d, eax
        ja demo_LBB7_1
        lea rdx, [r11 + rbp]
        add rdx, -12
        call text
        add rsp, 16
        pop rbp
        ret
update:
        cmp byte[dirty], 1
        jne demo_LBB8_19
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 216
        mov ebx, dword[full]
        call center
        mov r14, rax
        lea rsi, [rbp - 256]
        mov edi, ebx
        call target
        mov rax, qword[t+64]
        mov ecx, dword[t+4]
        imul ecx, dword[t]
        movsxd rcx, ecx
        xor edx, edx
demo_LBB8_2:
        cmp rdx, rcx
        jge demo_LBB8_3
        and dword[rax + 4*rdx], 0
        inc rdx
        jmp demo_LBB8_2
demo_LBB8_3:
        mov eax, dword[rbp - 256]
        mov ecx, dword[rbp - 240]
        mov dword[rbp - 72], eax
        mov dword[rbp - 68], ecx
        cmp eax, ecx
        jge demo_LBB8_18
        mov eax, dword[rbp - 252]
        mov ecx, dword[rbp - 236]
        mov dword[rbp - 64], eax
        mov dword[rbp - 60], ecx
        cmp eax, ecx
        jge demo_LBB8_18
        mov eax, dword[rbp - 224]
        mov ecx, dword[rbp - 220]
        lea edx, [rax + rax]
        mov dword[rbp - 80], edx
        lea edx, [rcx + rcx]
        mov dword[rbp - 76], edx
        mov qword[rbp - 120], rcx
        shl rcx, 32
        mov qword[rbp - 128], rax
        or rcx, rax
        mov qword[rbp - 192], rcx
        movsxd rax, r14d
        mov qword[rbp - 160], rax
        sar r14, 32
        mov qword[rbp - 168], r14
        mov rax, qword[t+64]
        mov qword[rbp - 152], rax
        mov eax, dword[t]
        mov dword[rbp - 44], eax
        mov qword[rbp - 104], 0
demo_LBB8_6:
        mov rbx, qword[rbp - 104]
        cmp rbx, 4
        je demo_LBB8_18
        lea rcx, [rbx + 1]
        mov qword[rbp - 104], rcx
        and ecx, 3
        mov rdi, qword[rbp + 8*rbx - 256]
        mov qword[rbp - 184], rcx
        mov eax, ecx
        mov rsi, qword[rbp + 8*rax - 256]
        mov qword[rbp - 208], rdi
        mov qword[rbp - 200], rsi
        mov edx, dword[rbp - 80]
        mov ecx, dword[rbp - 76]
        call edge
        test eax, eax
        je demo_LBB8_6
        cmp rbx, 1
        mov ecx, dword[rbp - 72]
        mov edx, ecx
        mov rcx, qword[rbp - 128]
        cmove edx, ecx
        cmp rbx, 3
        mov esi, dword[rbp - 68]
        cmove esi, ecx
        mov dword[rbp - 92], esi
        cmp rbx, 2
        mov ecx, dword[rbp - 64]
        mov esi, ecx
        mov rcx, qword[rbp - 120]
        cmove esi, ecx
        mov qword[rbp - 176], rbx
        test rbx, rbx
        mov edi, dword[rbp - 60]
        cmove edi, ecx
        mov dword[rbp - 88], edi
        cdqe
        mov qword[rbp - 112], rax
        mov eax, dword[rbp - 44]
        imul eax, esi
        mov qword[rbp - 56], rax
        mov qword[rbp - 136], rdx
        lea eax, [2*rdx + 1]
        mov dword[rbp - 84], eax
demo_LBB8_9:
        cmp esi, dword[rbp - 88]
        jge demo_LBB8_6
        mov qword[rbp - 144], rsi
        lea r15d, [2*rsi + 1]
        mov ebx, dword[rbp - 84]
        mov r12, qword[rbp - 136]
demo_LBB8_11:
        cmp r12d, dword[rbp - 92]
        jge demo_LBB8_12
        mov rdi, qword[rbp - 200]
        mov r14, qword[rbp - 192]
        mov rsi, r14
        mov edx, ebx
        mov ecx, r15d
        call edge
        mov r13d, eax
        mov rdi, r14
        mov rsi, qword[rbp - 208]
        mov edx, ebx
        mov ecx, r15d
        call edge
        test r13d, r13d
        js demo_LBB8_17
        test eax, eax
        js demo_LBB8_17
        movsxd r8, r13d
        movsxd rsi, eax
        lea rax, [r8 + rsi]
        mov rcx, qword[rbp - 112]
        sub rcx, rax
        js demo_LBB8_17
        lea r9, [t]
        mov r10, qword[rbp - 176]
        movsxd rdx, dword[r9 + 8*r10 + 24]
        imul rdx, r8
        mov r11, qword[rbp - 184]
        movsxd rdi, dword[r9 + 8*r11 + 24]
        imul rdi, rsi
        mov rax, rcx
        imul rax, qword[rbp - 160]
        add rax, rdx
        add rax, rdi
        cqo
        mov r14, qword[rbp - 112]
        idiv r14
        mov rdi, rax
        movsxd rax, dword[r9 + 8*r10 + 28]
        imul rax, r8
        movsxd rdx, dword[r9 + 8*r11 + 28]
        imul rdx, rsi
        imul rcx, qword[rbp - 168]
        add rcx, rax
        add rcx, rdx
        mov rax, rcx
        cqo
        idiv r14
        mov esi, eax
        call sample
        mov rcx, qword[rbp - 56]
        add ecx, r12d
        movsxd rcx, ecx
        mov rdx, qword[rbp - 152]
        mov dword[rdx + 4*rcx], eax
demo_LBB8_17:
        inc r12d
        add ebx, 2
        jmp demo_LBB8_11
demo_LBB8_12:
        mov rsi, qword[rbp - 144]
        inc esi
        mov rax, qword[rbp - 56]
        add eax, dword[rbp - 44]
        mov qword[rbp - 56], rax
        jmp demo_LBB8_9
demo_LBB8_18:
        mov byte[dirty], 0
        add rsp, 216
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
demo_LBB8_19:
        ret
sample:
        sub edi, dword[t+16]
        mov ecx, dword[t+8]
        xor eax, eax
        cmp edi, ecx
        jae demo_LBB9_3
        sub esi, dword[t+20]
        cmp esi, dword[t+12]
        jae demo_LBB9_3
        push rbp
        mov rbp, rsp
        mov rdx, qword[t+56]
        imul esi, ecx
        add esi, edi
        movsxd rcx, esi
        mov eax, 16777215
        and eax, dword[rdx + 4*rcx]
        pop rbp
demo_LBB9_3:
        ret
target:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        test edi, edi
        je demo_LBB10_2
        mov eax, dword[t+4]
        movd xmm0, dword[t]
        pshufd xmm0, xmm0, 81
        xor ecx, ecx
        jmp demo_LBB10_3
demo_LBB10_2:
        mov eax, dword[t+48]
        add eax, dword[t+24]
        push 2
        pop rsi
        cdq
        idiv esi
        mov ecx, eax
        movq xmm0, qword[t+28]
        movq xmm1, qword[t+36]
        paddd xmm1, xmm0
        movdqa xmm0, xmm1
        psrld xmm0, 31
        paddd xmm0, xmm1
        psrad xmm0, 1
        mov eax, dword[t+52]
        add eax, dword[t+44]
        cdq
        idiv esi
demo_LBB10_3:
        pshufd xmm0, xmm0, 68
        mov dword[rbx], ecx
        movdqu dqword[rbx + 4], xmm0
        mov dword[rbx + 20], eax
        mov dword[rbx + 24], ecx
        mov dword[rbx + 28], eax
        test edi, edi
        je demo_LBB10_5
        movq xmm1, qword[t]
        movdqa xmm0, xmm1
        psrld xmm0, 31
        paddd xmm0, xmm1
        psrad xmm0, 1
        jmp demo_LBB10_6
demo_LBB10_5:
        call center
        movq xmm0, rax
demo_LBB10_6:
        movq qword[rbx + 32], xmm0
        add rsp, 8
        pop rbx
        pop rbp
        ret
center:
        push rbp
        mov rbp, rsp
        mov eax, dword[t+32]
        add eax, dword[t+24]
        add eax, dword[t+40]
        add eax, dword[t+48]
        push 4
        pop rsi
        cdq
        idiv esi
        mov ecx, eax
        mov eax, dword[t+36]
        add eax, dword[t+28]
        add eax, dword[t+44]
        add eax, dword[t+52]
        cdq
        idiv esi
        shl rax, 32
        or rax, rcx
        pop rbp
        ret
marker:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r14, rdi
        mov rax, rdi
        shr rax, 32
        mov qword[rbp - 56], rax
        mov eax, dword[selected]
        xor eax, esi
        or eax, dword[preview]
        mov eax, 16711680
        mov ebx, 16776960
        cmove ebx, eax
        mov dword[rbp - 44], esi
        cmp esi, 4
        cmove ebx, eax
        push -3
        pop rax
        mov ecx, eax
demo_LBB12_1:
        cmp ecx, 4
        je demo_LBB12_13
        mov rax, qword[rbp - 56]
        lea r15d, [rcx + rax]
        mov r13d, ecx
        neg r13d
        mov qword[rbp - 64], rcx
        cmovs r13d, ecx
        push -3
        pop rax
        mov r12d, eax
demo_LBB12_3:
        cmp r12d, 4
        je demo_LBB12_4
        mov ecx, r12d
        neg ecx
        cmovs ecx, r12d
        mov eax, 8421376
        mov edx, 8421376
        cmp ecx, 3
        je demo_LBB12_7
        mov edx, ebx
demo_LBB12_7:
        lea edi, [r14 + r12]
        cmp r13d, 3
        cmove edx, eax
        mov esi, r15d
        call dot
        inc r12d
        jmp demo_LBB12_3
demo_LBB12_4:
        mov rcx, qword[rbp - 64]
        inc ecx
        jmp demo_LBB12_1
demo_LBB12_13:
        mov eax, r14d
        sub eax, dword[sx]
        mov rsi, rax
        lea ecx, [rax + 2]
        mov rax, qword[rbp - 56]
        sub eax, dword[sy]
        lea edx, [rax + 40]
        mov dword[rbp - 64], ecx
        cmp ecx, 6
        setl cl
        mov qword[rbp - 88], rdx
        cmp edx, 36
        setl dl
        or dl, cl
        jne demo_LBB12_14
        lea ecx, [rsi + 27]
        mov edx, dword[client_width]
        add edx, -14
        cmp ecx, edx
        jge demo_LBB12_14
        add eax, 67
        mov ecx, dword[client_height]
        add ecx, -5
        cmp eax, ecx
        jge demo_LBB12_14
        inc dword[rbp - 44]
        lea eax, [rsi + 1]
        mov dword[rbp - 68], eax
        add esi, 3
        mov qword[rbp - 80], rsi
        xor r15d, r15d
        mov r12d, dword[rbp - 64]
demo_LBB12_11:
        cmp r15d, 27
        je demo_LBB12_14
        cmp r15d, 9
        mov rax, qword[rbp - 56]
        mov ebx, eax
        cmove ebx, r14d
        mov rax, qword[rbp - 88]
        lea r13d, [rax + r15]
        test r15d, r15d
        cmove ebx, dword[rbp - 44]
        mov edi, dword[rbp - 68]
        mov esi, r13d
        mov edx, ebx
        mov ecx, 16777215
        call draw_number
        mov rdi, qword[rbp - 80]
        mov esi, r13d
        mov edx, ebx
        mov ecx, 16777215
        call draw_number
        lea esi, [r13 - 1]
        mov edi, r12d
        mov edx, ebx
        mov ecx, 16777215
        call draw_number
        lea esi, [r13 + 1]
        mov edi, r12d
        mov edx, ebx
        mov ecx, 16777215
        call draw_number
        mov edi, r12d
        mov esi, r13d
        mov edx, ebx
        xor ecx, ecx
        call draw_number
        add r15d, 9
        jmp demo_LBB12_11
demo_LBB12_14:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
dot:
        sub edi, dword[sx]
        mov eax, dword[client_width]
        lea ecx, [rax - 19]
        cmp edi, ecx
        jae demo_LBB13_3
        sub esi, dword[sy]
        mov ecx, dword[client_height]
        add ecx, -40
        cmp esi, ecx
        jae demo_LBB13_3
        push rbp
        mov rbp, rsp
        mov rcx, qword[frame]
        add esi, 35
        imul esi, eax
        lea eax, [rdi + rsi]
        add eax, 5
        cdqe
        mov dword[rcx + 4*rax], edx
        pop rbp
demo_LBB13_3:
        ret
edge:
        push rbp
        mov rbp, rsp
        mov r8, rsi
        sub esi, edi
        lea eax, [rdi + rdi]
        shr rdi, 32
        shr r8, 32
        sub ecx, edi
        sub ecx, edi
        imul esi, ecx
        sub r8d, edi
        sub eax, edx
        imul eax, r8d
        add eax, esi
        pop rbp
        ret
tool:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        and qword[notice], 0
        mov byte[about], 0
        and dword[drag], 0
        cmp edi, 4
        je demo_LBB15_3
        test edi, edi
        jne demo_LBB15_4
        xor edi, edi
        call choose_image
        mov rdi, rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp open_image
demo_LBB15_3:
        mov byte[about], 1
        jmp demo_LBB15_17
demo_LBB15_4:
        cmp dword[t], 0
        je demo_LBB15_13
        cmp edi, 3
        je demo_LBB15_16
        cmp edi, 2
        je demo_LBB15_15
        cmp edi, 1
        jne demo_LBB15_17
        push 1
        pop rdi
        call choose_image
        test rax, rax
        je demo_LBB15_17
        mov rbx, rax
        call update
        lea rax, [demo_L_str_13]
        mov qword[notice], rax
        push 11
        pop rdi
        push 6
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB15_17
        mov rdi, qword[t+64]
        mov esi, dword[t]
        mov edx, dword[t+4]
        call encode_png
        test eax, eax
        jne demo_LBB15_12
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je demo_LBB15_18
demo_LBB15_12:
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp native_call
demo_LBB15_13:
        lea rax, [demo_L_str_12]
demo_LBB15_14:
        mov qword[notice], rax
        jmp demo_LBB15_17
demo_LBB15_15:
        xor byte[preview], 1
        or dword[selected], -1
        jmp demo_LBB15_17
demo_LBB15_16:
        xor byte[full], 1
        mov byte[dirty], 1
demo_LBB15_17:
        add rsp, 8
        pop rbx
        pop rbp
        ret
demo_LBB15_18:
        lea rax, [demo_L_str_14]
        jmp demo_LBB15_14
set_point:
        push rbp
        mov rbp, rsp
        mov eax, dword[t]
        cmp esi, eax
        cmovl eax, esi
        xor ecx, ecx
        test esi, esi
        cmovs eax, ecx
        mov esi, dword[t+4]
        cmp edx, esi
        cmovl esi, edx
        movsxd rdi, edi
        test edx, edx
        cmovs esi, ecx
        lea rcx, [t]
        mov dword[rcx + 8*rdi + 24], eax
        mov dword[rcx + 8*rdi + 28], esi
        mov byte[dirty], 1
        pop rbp
        ret
demo_L_str:
        db 67,97,110,110,111,116,32,111,112,101,110,32,105,109,97,103,101,0
demo_L_str_1:
        db 67,97,110,110,111,116,32,100,101,99,111,100,101,32,105,109,97,103,101,0
demo_L_str_2:
        db 78,111,116,32,101,110,111,117,103,104,32,109,101,109,111,114,121,0
        align 16
tools:
        dd 5
        dd 30
        dd 60
        dd 85
        dd 110
demo_L_str_3:
        db 83,105,122,101,58,32,0
demo_L_str_4:
        db 32,98,0
demo_L_str_5:
        db 32,75,98,0
demo_L_str_6:
        db 32,77,98,0
demo_L_str_7:
        db 87,105,100,116,104,58,32,0
demo_L_str_8:
        db 72,101,105,103,104,116,58,32,0
demo_L_str_9:
        db 73,109,97,103,101,32,116,114,97,110,115,102,111,114,109,32,50,49,46,48,53,46,50,53,32,98,121,32,73,103,111,114,65,0
demo_L_str_10:
        db 80,108,97,99,101,32,99,111,114,110,101,114,115,32,49,45,52,44,32,116,104,101,110,32,115,119,105,116,99,104,32,118,105,101,119,46,0
demo_L_str_11:
        db 67,116,114,108,43,79,32,111,112,101,110,32,32,32,67,116,114,108,43,83,32,115,97,118,101,32,32,32,72,47,86,32,103,117,105,100,101,115,0
demo_L_str_12:
        db 79,112,101,110,32,97,110,32,105,109,97,103,101,32,102,105,114,115,116,0
demo_L_str_13:
        db 83,97,118,101,32,102,97,105,108,101,100,0
demo_L_str_14:
        db 80,78,71,32,115,97,118,101,100,0
align 16
demo_initial:
        align 4
        guide_y = demo_rw + ($ - demo_initial)
        dd 4294967295
        align 4
        guide_x = demo_rw + ($ - demo_initial)
        dd 4294967295
        align 4
        selected = demo_rw + ($ - demo_initial)
        dd 4294967295
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 4
retry_resize:
        rb 1
        align 4
drag:
        rb 4
        align 4
sx:
        rb 4
        align 4
sy:
        rb 4
        align 8
frame:
        dq 0
        align 8
client_prefix:
        rb 8
        align 4
client_width:
        rb 4
        align 4
client_height:
        rb 4
        align 8
notice:
        rb 8
        align 8
t:
        rb 72
        align 4
dirty:
        rb 1
        align 4
preview:
        rb 4
        align 16
palette:
        rb 1024
        align 16
row_bytes:
        rb 16384
        align 16
sc:
        rb 40
        align 4
zoom:
        rb 4
        align 4
full:
        rb 4
        align 4
about:
        rb 1
        align 4
mx:
        rb 4
        align 4
my:
        rb 4
align 16
demo_rw:
        rb demo_initial_end - demo_initial
assert $ <= 0x1007fc000
end virtual
