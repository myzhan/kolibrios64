; Generated native x86-64 assembly.
raster_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov qword[rbp - 80], rdi
        mov eax, dword[slot]
        imul rdi, rax, 12
        add rdi, 12673860
        call k64_image_resize
        test rax, rax
        js demo_LBB0_119
        mov qword[mem], rax
        mov qword[tree], rax
        add rax, 6291500
        mov qword[frame], rax
        lea r10, [brushes]
        lea rcx, [brushes+2688]
        mov qword[rbp - 64], rcx
        xor r8d, r8d
demo_LBB0_2:
        cmp r8, 2
        je demo_LBB0_26
        xor eax, eax
        test r8, r8
        sete al
        lea eax, [rax + 2*rax]
        add eax, 4
        mov dword[rbp - 96], eax
        imul esi, eax, 6
        lea rdi, [side_depth]
        lea r9, [front_depth]
        mov qword[rbp - 112], r10
        xor ecx, ecx
demo_LBB0_4:
        mov rax, rcx
        xor edx, edx
        push 6
        pop r11
        div r11
        sub rsi, 1
        jb demo_LBB0_6
        imul rax, rax, -6
        add rax, rdi
        test r8, r8
        cmove rax, r9
        mov al, byte[rax]
        mov byte[r10], al
        inc rcx
        inc r10
        inc r9
        inc rdi
        jmp demo_LBB0_4
demo_LBB0_6:
        imul rcx, r8, 10752
        lea rax, [brushes]
        add rcx, rax
        mov qword[rbp - 88], rcx
        mov rax, qword[rbp - 64]
        mov qword[rbp - 104], rax
        push 1
        pop rdx
        mov qword[rbp - 128], r8
demo_LBB0_7:
        cmp rdx, 4
        je demo_LBB0_25
        lea rsi, [rdx - 1]
        push 3
        pop rax
        mov r12d, eax
        mov ecx, edx
        shl r12d, cl
        mov ecx, esi
        shl eax, cl
        mov dword[rbp - 56], eax
        imul r14, rsi, 2688
        add r14, qword[rbp - 88]
        mov eax, dword[rbp - 96]
        mov r11d, eax
        mov qword[rbp - 72], rsi
        shl r11d, cl
        push 6
        pop r15
        mov qword[rbp - 120], rdx
        mov ecx, edx
        shl r15d, cl
        xor r10d, r10d
        test r11d, r11d
        cmovle r11d, r10d
demo_LBB0_9:
        mov r9d, r10d
        and r9d, 1
        bt r10d, 1
        mov eax, r9d
        adc eax, 0
        cmp r10d, 8
        je demo_LBB0_24
        mov ecx, r10d
        shr ecx, 1
        and ecx, 1
        test r8, r8
        je demo_LBB0_12
        mov ebx, r10d
        not ebx
        and ebx, 4
        sub r9d, ecx
        inc r9d
        push 3
        jmp demo_LBB0_13
demo_LBB0_12:
        mov esi, r10d
        shr esi, 2
        push 1
        pop rdx
        mov edi, edx
        sub edi, esi
        lea esi, [rdi + 2*rdi]
        sub r9d, ecx
        lea ebx, [rsi + 2*r9]
        add ebx, 2
        mov ecx, r9d
        inc ecx
        mov r9d, ecx
        push 2
demo_LBB0_13:
        pop rsi
        imul eax, dword[rbp - 56]
        cdqe
        mov rcx, qword[rbp - 72]
        shl ebx, cl
        shl esi, cl
        imul esi, r9d
        add rax, qword[rbp - 104]
        imul ebx, r15d
        xor ecx, ecx
        xor r9d, r9d
demo_LBB0_15:
        cmp r9, r11
        je demo_LBB0_23
        movsxd r8, ebx
        add r8, rax
        xor edi, edi
demo_LBB0_17:
        cmp r12, rdi
        je demo_LBB0_22
        lea r13d, [rcx + rdi]
        movsxd r13, r13d
        movzx r13d, byte[r14 + r13]
        test r13d, r13d
        je demo_LBB0_21
        add r13d, esi
        movzx edx, byte[r8 + rdi]
        cmp r13d, edx
        jbe demo_LBB0_21
        mov byte[r8 + rdi], r13b
demo_LBB0_21:
        inc rdi
        jmp demo_LBB0_17
demo_LBB0_22:
        inc r9
        add ebx, r15d
        add rcx, r12
        jmp demo_LBB0_15
demo_LBB0_23:
        inc r10d
        mov r8, qword[rbp - 128]
        jmp demo_LBB0_9
demo_LBB0_24:
        mov rdx, qword[rbp - 120]
        inc rdx
        add qword[rbp - 104], 2688
        jmp demo_LBB0_7
demo_LBB0_25:
        inc r8
        mov eax, 10752
        mov r10, qword[rbp - 112]
        add r10, rax
        add qword[rbp - 64], rax
        jmp demo_LBB0_2
demo_LBB0_26:
        call blank
        mov rdi, qword[rbp - 80]
        call open_vox
        push 5
        pop r15
        mov r12d, 9814015
demo_LBB0_27:
        mov rax, qword[frame]
        xor ecx, ecx
demo_LBB0_28:
        cmp rcx, 202950
        je demo_LBB0_30
        mov dword[rax + 4*rcx], 13158600
        inc rcx
        jmp demo_LBB0_28
demo_LBB0_30:
        call toolbar_pixels
        mov cl, byte[running]
        mov rdx, qword[frame]
        lea rsi, [rdx + 8200]
        add rdx, 11488
        xor edi, edi
        mov r8d, r15d
demo_LBB0_31:
        cmp edi, 10
        je demo_LBB0_45
        xor r10d, r10d
        cmp edi, 3
        setae r10b
        cmp edi, 8
        mov r9d, 15198183
        cmove r9d, r12d
        test cl, 1
        mov r11d, 15198183
        cmove r9d, r11d
        lea r10d, [r10 + 4*r10]
        add r10d, r8d
        lea r11, [rsi + 4*r10]
        xor ebx, ebx
demo_LBB0_33:
        cmp rbx, 21
        je demo_LBB0_38
        xor r14d, r14d
demo_LBB0_35:
        cmp r14, 21
        je demo_LBB0_37
        mov dword[r11 + 4*r14], r9d
        inc r14
        jmp demo_LBB0_35
demo_LBB0_37:
        inc rbx
        add r11, 1640
        jmp demo_LBB0_33
demo_LBB0_38:
        lea r9, [rdx + 4*r10]
        xor r10d, r10d
demo_LBB0_39:
        cmp r10, 16
        je demo_LBB0_44
        xor r11d, r11d
demo_LBB0_41:
        cmp r11, 16
        je demo_LBB0_43
        movzx ebx, byte[rax]
        shl ebx, 16
        movzx r14d, byte[rax + 1]
        shl r14d, 8
        or r14d, ebx
        movzx ebx, byte[rax + 2]
        or ebx, r14d
        mov dword[r9 + 4*r11], ebx
        inc r11
        add rax, 3
        jmp demo_LBB0_41
demo_LBB0_43:
        inc r10
        add r9, 1640
        jmp demo_LBB0_39
demo_LBB0_44:
        inc edi
        add r8d, 25
        jmp demo_LBB0_31
demo_LBB0_45:
        mov edi, 275
        push 9
        pop rbx
        mov esi, ebx
        lea rdx, [demo_L_str_5]
        call text_at
        mov rax, qword[tree]
        mov eax, dword[rax + 6291476]
        lea edx, [4*rax + 12]
        mov edi, 307
        mov esi, ebx
        call creator_number
        mov rax, qword[mem]
        lea rbx, [rax + 7103300]
        mov rcx, -172032
demo_LBB0_46:
        test rcx, rcx
        je demo_LBB0_48
        mov dword[rax + 4*rcx + 7791428], 16777215
        and dword[rax + 4*rcx + 8479556], 0
        inc rcx
        jmp demo_LBB0_46
demo_LBB0_48:
        mov r14b, byte[show_inputs]
        or r14b, byte[running]
        test r14b, 1
        jne demo_LBB0_50
        push 1
        pop rdi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        push 64
        pop r8
        call render_nodes
demo_LBB0_50:
        mov rax, qword[frame]
        mov ecx, 57420
        add rax, rcx
        xor ecx, ecx
demo_LBB0_51:
        cmp rcx, 448
        je demo_LBB0_56
        xor edx, edx
demo_LBB0_53:
        cmp rdx, 384
        je demo_LBB0_55
        mov esi, dword[rbx + 4*rdx]
        mov dword[rax + 4*rdx], esi
        inc rdx
        jmp demo_LBB0_53
demo_LBB0_55:
        inc rcx
        add rax, 1640
        add rbx, 1536
        jmp demo_LBB0_51
demo_LBB0_56:
        test r14b, 1
        je demo_LBB0_64
        lea rbx, [input+48]
        lea r12, [input]
        push -128
        pop r14
demo_LBB0_58:
        cmp r14, 256
        je demo_LBB0_62
        mov r15d, dword[rbx]
        test r14, r14
        lea rdx, [demo_L_str_8]
        lea rax, [demo_L_str_7]
        cmove rdx, rax
        mov r13, r14
        sub r13, -128
        lea rax, [demo_L_str_6]
        cmove rdx, rax
        lea edi, [r14 + 136]
        mov esi, 166
        call text_at
        test r15d, r15d
        je demo_LBB0_61
        mov rdi, qword[r12]
        cmp r15d, 126
        push 126
        pop r8
        cmovb r8d, r15d
        lea edx, [r14 + 133]
        mov esi, r15d
        push 35
        pop rcx
        call thumbnail
        add r14d, 181
        mov edi, r14d
        mov esi, 166
        mov edx, r15d
        call creator_number
demo_LBB0_61:
        add r12, 8
        add rbx, 4
        mov r14, r13
        jmp demo_LBB0_58
demo_LBB0_62:
        mov eax, dword[input+64]
        test eax, eax
        setne cl
        test byte[running], cl
        push 5
        pop r15
        mov r12d, 9814015
        je demo_LBB0_64
        dec eax
        cdq
        push 3
        pop rcx
        idiv ecx
        movsxd rax, edx
        lea rcx, [input]
        mov rdi, qword[rcx + 8*rax + 24]
        mov esi, dword[input+60]
        mov eax, 288
        cmp esi, eax
        mov r8d, 288
        cmovb r8d, esi
        mov edx, r15d
        mov ecx, 182
        call thumbnail
        mov edx, dword[input+64]
        mov edi, 305
        mov esi, 200
        call creator_number
demo_LBB0_64:
        mov rdx, qword[notice]
        mov edi, r15d
        mov esi, 485
        call text_at
        mov edi, 410
        mov esi, 495
        call present
        movzx edx, byte[running]
        dec rdx
        or rdx, 1
        push 15
        pop rdi
        push 3
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js demo_LBB0_119
        mov r14, rax
        test r14b, 1
        je demo_LBB0_73
        call key_event
        movzx ebx, ah
        cmp ebx, 1
        jne demo_LBB0_69
        cmp byte[running], 1
        jne demo_LBB0_119
        push 8
        pop rdi
        mov r13d, eax
        call action
        mov eax, r13d
demo_LBB0_69:
        and eax, 65024
        cmp eax, 15360
        jne demo_LBB0_71
        xor edi, edi
        cmp ebx, 60
        sete dil
        inc edi
        call action
demo_LBB0_71:
        cmp ebx, 28
        jne demo_LBB0_73
        push 6
        pop rdi
        call action
demo_LBB0_73:
        test r14b, 2
        je demo_LBB0_80
        call click_event
        lea ecx, [rax - 327680]
        cmp ecx, 1376255
        ja demo_LBB0_80
        movzx eax, ax
        xor edi, edi
        push 26
        pop rcx
demo_LBB0_76:
        cmp edi, 10
        je demo_LBB0_80
        xor edx, edx
        cmp edi, 3
        setae dl
        lea edx, [rdx + 4*rdx]
        lea esi, [rcx + rdx]
        add esi, -21
        add edx, ecx
        cmp eax, esi
        setae sil
        cmp eax, edx
        setb dl
        and dl, sil
        cmp dl, 1
        je demo_LBB0_79
        inc edi
        add ecx, 25
        jmp demo_LBB0_76
demo_LBB0_79:
        call action
demo_LBB0_80:
        cmp byte[running], 1
        jne demo_LBB0_27
        mov ebx, dword[input+60]
        mov r8d, dword[input+64]
        lea rdi, [demo_L_str_1]
        cmp r8d, ebx
        jge demo_LBB0_117
        mov r12, qword[tree]
        lea r14d, [r8 + 1]
        cmp r14d, ebx
        mov qword[rbp - 72], r8
        jge demo_LBB0_84
        mov edi, r14d
        call creator_section
        mov r8, qword[rbp - 72]
demo_LBB0_84:
        movsxd r9, ebx
        cmp r14d, ebx
        setl cl
        lea eax, [r8 + 2]
        cdq
        push 3
        pop rdi
        idiv edi
        movsxd rax, edx
        lea rsi, [input]
        mov rax, qword[rsi + 8*rax + 24]
        mov qword[rbp - 144], rax
        mov eax, r8d
        cdq
        idiv edi
        movsxd rax, edx
        mov rax, qword[rsi + 8*rax + 24]
        mov qword[rbp - 56], rax
        mov eax, r14d
        cdq
        idiv edi
        movsxd rax, edx
        mov rax, qword[rsi + 8*rax + 24]
        mov qword[rbp - 136], rax
        test r8d, r8d
        setne al
        xor r10d, r10d
        test ebx, ebx
        mov esi, 0
        cmovg esi, ebx
        dec r9
        mov qword[rbp - 112], r9
        and al, cl
        mov qword[rbp - 88], rbx
        mov byte[rbp - 41], al
        mov dword[rbp - 64], esi
demo_LBB0_85:
        cmp r10d, esi
        je demo_LBB0_118
        mov edi, r10d
        imul edi, ebx
        test r10d, r10d
        setne cl
        and cl, al
        mov byte[rbp - 128], cl
        lea eax, [r10 + 1]
        mov dword[rbp - 80], eax
        not r10d
        add r10d, ebx
        mov eax, r10d
        or eax, r8d
        mov dword[rbp - 120], eax
        xor r15d, r15d
        mov qword[rbp - 96], rdi
demo_LBB0_87:
        cmp r15, rbx
        je demo_LBB0_115
        lea eax, [rdi + r15]
        movsxd rcx, eax
        mov rdx, qword[rbp - 56]
        mov r13d, dword[rdx + 4*rcx]
        test r13d, r13d
        je demo_LBB0_114
        cmp byte[rbp - 128], 0
        je demo_LBB0_99
        cmp r15, qword[rbp - 112]
        jge demo_LBB0_99
        cmp dword[rbp - 80], ebx
        jge demo_LBB0_99
        test r15, r15
        je demo_LBB0_99
        mov rdx, qword[rbp - 144]
        cmp dword[rdx + 4*rcx], 0
        je demo_LBB0_99
        mov rdx, qword[rbp - 136]
        cmp dword[rdx + 4*rcx], 0
        je demo_LBB0_99
        lea ecx, [rax - 1]
        movsxd rcx, ecx
        mov rdx, qword[rbp - 56]
        cmp dword[rdx + 4*rcx], 0
        je demo_LBB0_99
        lea ecx, [rax + 1]
        movsxd rcx, ecx
        mov rdx, qword[rbp - 56]
        cmp dword[rdx + 4*rcx], 0
        je demo_LBB0_99
        mov ecx, eax
        sub ecx, ebx
        movsxd rcx, ecx
        mov rdx, qword[rbp - 56]
        cmp dword[rdx + 4*rcx], 0
        je demo_LBB0_99
        add eax, ebx
        cdqe
        mov rcx, qword[rbp - 56]
        cmp dword[rcx + 4*rax], 0
        jne demo_LBB0_114
demo_LBB0_99:
        movzx edx, byte[r12 + 6291480]
        mov eax, dword[rbp - 120]
        or eax, r15d
        mov ecx, edx
        shr eax, cl
        test eax, eax
        jne demo_LBB0_116
        push 1
        pop rax
        mov qword[rbp - 104], r15
demo_LBB0_101:
        mov r14d, edx
        mov eax, eax
        sub r14d, 1
        jb demo_LBB0_112
        xor esi, esi
        bt r15d, r14d
        setb sil
        mov edi, r8d
        mov ecx, r14d
        shr edi, cl
        and edi, 1
        lea esi, [rsi + 2*rdi]
        mov edi, r10d
        shr edi, cl
        and edi, 1
        lea ecx, [rsi + 4*rdi]
        movzx esi, byte[r12 + rcx + 6291492]
        imul rax, rax, 12
        lea rcx, [r12 + rax]
        add rcx, 4
demo_LBB0_103:
        mov rbx, rcx
        mov eax, dword[rcx]
        test rax, rax
        je demo_LBB0_106
        imul rcx, rax, 12
        add rcx, r12
        add rcx, 8
        mov edi, dword[rcx - 8]
        shr edi, 24
        cmp edi, esi
        jb demo_LBB0_103
        je demo_LBB0_109
demo_LBB0_106:
        mov eax, r13d
        neg eax
        jo demo_LBB0_116
        add edx, dword[r12 + 6291476]
        cmp edx, 524288
        ja demo_LBB0_116
        shl esi, 24
        or esi, r13d
        mov rdi, r12
        mov r15, r10
        call alloc_node
        mov r10, r15
        mov r15, qword[rbp - 104]
        mov r8, qword[rbp - 72]
        mov ecx, dword[rbx]
        mov edx, eax
        imul rdx, rdx, 12
        mov dword[r12 + rdx + 8], ecx
        mov dword[rbx], eax
demo_LBB0_109:
        mov ecx, r13d
        neg ecx
        mov edx, r14d
        jno demo_LBB0_101
        mov edx, r14d
        test r14d, r14d
        jne demo_LBB0_101
        mov ecx, eax
        imul rcx, rcx, 12
        mov ecx, dword[r12 + rcx + 8]
        mov dword[rbx], ecx
        mov rdi, r12
        mov esi, eax
        mov rbx, r10
        call release_node
        mov r10, rbx
        mov r8, qword[rbp - 72]
        mov rbx, qword[rbp - 88]
        mov esi, dword[rbp - 64]
        mov rdi, qword[rbp - 96]
        jmp demo_LBB0_114
demo_LBB0_112:
        mov ecx, r13d
        neg ecx
        mov rbx, qword[rbp - 88]
        mov esi, dword[rbp - 64]
        mov rdi, qword[rbp - 96]
        jo demo_LBB0_114
        imul rax, rax, 12
        movzx ecx, byte[r12 + rax + 3]
        shl ecx, 24
        or ecx, r13d
        mov dword[r12 + rax], ecx
demo_LBB0_114:
        inc r15
        jmp demo_LBB0_87
demo_LBB0_115:
        mov eax, dword[rbp - 80]
        mov r10d, eax
        mov al, byte[rbp - 41]
        jmp demo_LBB0_85
demo_LBB0_116:
        lea rdi, [demo_L_str]
        push 5
        pop r15
        mov r12d, 9814015
demo_LBB0_117:
        call finish
        jmp demo_LBB0_27
demo_LBB0_118:
        mov eax, dword[input+64]
        inc eax
        mov dword[input+64], eax
        lea rdi, [demo_L_str_1]
        cmp eax, ebx
        push 5
        pop r15
        mov r12d, 9814015
        jl demo_LBB0_27
        jmp demo_LBB0_117
demo_LBB0_119:
        add rsp, 104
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
        mov rdi, qword[tree]
        lea rsi, [blank.empty]
        push 16
        pop rdx
        call decode_tree
        mov byte[show_inputs], 1
        pop rbp
        ret
open_vox:
        test rdi, rdi
        je demo_LBB2_6
        cmp byte[rdi], 0
        je demo_LBB2_6
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, 8479556
        mov rsi, qword[mem]
        add rsi, rbx
        mov edx, 2097164
        call load_bounded
        lea r14, [demo_L_str_2]
        test rax, rax
        js demo_LBB2_5
        mov rdi, qword[tree]
        add rbx, qword[mem]
        mov rsi, rbx
        mov edx, eax
        call decode_tree
        test eax, eax
        je demo_LBB2_5
        mov byte[show_inputs], 0
        lea r14, [demo_L_str_3]
demo_LBB2_5:
        mov qword[notice], r14
        pop rbx
        pop r14
        pop rbp
demo_LBB2_6:
        ret
action:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 184
        mov ebx, edi
        cmp byte[running], 1
        jne demo_LBB3_3
        cmp ebx, 8
        jne demo_LBB3_114
        lea rdi, [demo_L_str_9]
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp finish
demo_LBB3_3:
        cmp ebx, 2
        je demo_LBB3_8
        cmp ebx, 1
        je demo_LBB3_7
        test ebx, ebx
        jne demo_LBB3_13
        call blank
        lea rax, [demo_L_str_10]
        jmp demo_LBB3_113
demo_LBB3_7:
        xor edi, edi
        call choose_image
        mov rdi, rax
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp open_vox
demo_LBB3_8:
        push 1
        pop rdi
        call choose_image
        test rax, rax
        je demo_LBB3_114
        mov r14, rax
        mov rdi, qword[tree]
        mov rsi, qword[mem]
        lea r15, [rsi + 8479556]
        xor eax, eax
demo_LBB3_10:
        cmp rax, 12
        je demo_LBB3_12
        mov cl, byte[rdi + rax + 6291480]
        mov byte[r15 + rax], cl
        inc rax
        jmp demo_LBB3_10
demo_LBB3_12:
        add rsi, 8479568
        push 1
        pop rdx
        call encode_node
        lea r8d, [rax + 12]
        push 11
        pop rdi
        xor esi, esi
        mov rdx, r14
        mov rcx, r15
        call native_call
        test rax, rax
        lea rax, [demo_L_str_12]
        lea rcx, [demo_L_str_11]
        cmove rcx, rax
        mov qword[notice], rcx
demo_LBB3_13:
        lea r14d, [rbx - 3]
        push 1
        pop rcx
        cmp r14d, 2
        ja demo_LBB3_83
        xor edi, edi
        call choose_image
        push 1
        pop rcx
        test rax, rax
        je demo_LBB3_83
        push 4
        pop rdi
        mov rsi, rax
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test eax, eax
        js demo_LBB3_75
        mov r15d, dword[slot]
        mov ecx, 8479556
        add rcx, qword[mem]
        mov qword[rbp - 152], rcx
        mov qword[rbp - 48], rax
        mov esi, eax
        and esi, 2147483647
        xor r12d, r12d
        push 7
        pop rdi
        push 2
        pop rcx
        mov qword[rbp - 64], rsi
        xor edx, edx
        xor r8d, r8d
        call native_call
        cmp rax, 8
        jl demo_LBB3_74
        mov r13, rax
        push 7
        pop rdi
        mov rsi, qword[rbp - 64]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je demo_LBB3_18
demo_LBB3_74:
        mov eax, dword[slot]
        imul rdi, rax, 12
        add rdi, 12673860
        call k64_image_resize
        push 6
        pop rdi
        mov rsi, qword[rbp - 64]
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp r12d, 2
        jg demo_LBB3_77
demo_LBB3_75:
        lea rax, [demo_L_str_17]
demo_LBB3_76:
        mov qword[notice], rax
        jmp demo_LBB3_82
demo_LBB3_77:
        mov r15d, r12d
        imul r15d, r15d
        cmp r15d, dword[slot]
        jbe demo_LBB3_78
        mov eax, r15d
        imul rdi, rax, 12
        add rdi, 12673860
        call k64_image_resize
        test rax, rax
        js demo_LBB3_94
        mov qword[rbp - 64], r12
        mov rax, qword[mem]
        lea rcx, [rax + 12673860]
        lea rdx, [rax + 12673856]
        lea esi, [r15 + r15]
        push 2
        pop rdi
        lea r8, [input]
demo_LBB3_88:
        test edi, edi
        js demo_LBB3_89
        mov r9d, esi
        lea r9, [rdx + 4*r9]
        mov r10d, edi
        imul r10d, r15d
        lea r10, [rcx + 4*r10]
        mov r11d, edi
        mov r12d, dword[r8 + 4*r11 + 48]
        imul r12d, r12d
demo_LBB3_91:
        test r12d, r12d
        jle demo_LBB3_92
        mov r13, qword[r8 + 8*r11]
        mov r13d, dword[r13 + 4*r12 - 4]
        mov dword[r9 + 4*r12], r13d
        dec r12
        jmp demo_LBB3_91
demo_LBB3_92:
        mov qword[r8 + 8*r11], r10
        dec edi
        sub esi, r15d
        jmp demo_LBB3_88
demo_LBB3_78:
        mov rax, qword[mem]
        jmp demo_LBB3_79
demo_LBB3_18:
        cmp r13, 54
        push 54
        pop rdx
        cmovb rdx, r13
        lea rsi, [rbp - 208]
        mov rdi, qword[rbp - 48]
        call read_exact
        test eax, eax
        je demo_LBB3_74
        mov eax, dword[rbp - 208]
        mov esi, dword[rbp - 204]
        mov ecx, eax
        xor ecx, 1196314761
        mov edx, esi
        xor edx, 169478669
        or edx, ecx
        sete cl
        jne demo_LBB3_20
        cmp r13, 54
        jb demo_LBB3_74
        mov r15d, dword[rbp - 192]
        mov r8d, dword[rbp - 188]
        bswap r15d
        bswap r8d
        jmp demo_LBB3_42
demo_LBB3_89:
        mov dword[slot], r15d
        mov r12, qword[rbp - 64]
demo_LBB3_79:
        mov ecx, r14d
        lea rdx, [input]
        mov dword[rdx + 4*rcx + 48], r12d
        xor esi, esi
        test r15d, r15d
        cmovle r15d, esi
        mov edi, 16777215
demo_LBB3_80:
        cmp r15, rsi
        je demo_LBB3_81
        mov r8d, dword[rax + 4*rsi + 8479556]
        and r8d, edi
        mov r9, qword[rdx + 8*rcx]
        mov dword[r9 + 4*rsi], r8d
        inc rsi
        jmp demo_LBB3_80
demo_LBB3_81:
        lea rax, [demo_L_str_18]
        mov qword[notice], rax
        mov byte[show_inputs], 1
demo_LBB3_82:
        push 1
        pop rcx
demo_LBB3_83:
        mov eax, ebx
        and eax, -2
        cmp eax, 6
        jne demo_LBB3_108
        mov r14d, ecx
        movsxd rax, dword[input+48]
        mov ecx, dword[slot]
        imul rax, rax
        add rax, rcx
        imul rdi, rax, 12
        add rdi, 12673860
        call k64_image_resize
        test rax, rax
        js demo_LBB3_85
        mov r13d, dword[input+48]
        lea eax, [r13 - 3]
        cmp eax, 1021
        ja demo_LBB3_106
        cmp dword[input+52], r13d
        jne demo_LBB3_106
        cmp dword[input+56], r13d
        jne demo_LBB3_106
        mov edx, r14d
        mov r14, qword[tree]
        mov rax, qword[mem]
        imul ecx, dword[slot], 3
        lea r12, [rax + 4*rcx]
        add r12, 12673860
        xor r15d, r15d
demo_LBB3_100:
        mov eax, edx
        mov ecx, r15d
        shl eax, cl
        inc r15d
        cmp eax, r13d
        jl demo_LBB3_100
        cmp ebx, 7
        je demo_LBB3_103
        lea rsi, [prepare_sections.empty]
        push 16
        pop rdx
        mov rdi, r14
        call decode_tree
demo_LBB3_103:
        dec r15b
        mov byte[r14 + 6291480], r15b
        mov dword[input+60], r13d
        and dword[input+64], 0
        imul r13d, r13d
        shl r13, 2
        xor eax, eax
        lea rcx, [input]
demo_LBB3_104:
        cmp rax, 3
        je demo_LBB3_107
        mov qword[rcx + 8*rax + 24], r12
        inc rax
        add r12, r13
        jmp demo_LBB3_104
demo_LBB3_108:
        cmp ebx, 9
        jne demo_LBB3_114
        mov eax, 6291484
        mov rdi, qword[tree]
demo_LBB3_110:
        cmp rax, 6291492
        je demo_LBB3_112
        mov cl, byte[rdi + rax]
        mov edx, ecx
        and dl, 4
        lea esi, [rcx + rcx]
        and sil, 2
        or sil, dl
        shr cl, 1
        and cl, 1
        or cl, sil
        xor cl, 1
        mov byte[rdi + rax], cl
        inc rax
        jmp demo_LBB3_110
demo_LBB3_112:
        call orient
        mov byte[show_inputs], 0
        lea rax, [demo_L_str_16]
        jmp demo_LBB3_113
demo_LBB3_85:
        lea rax, [demo_L_str_13]
        jmp demo_LBB3_113
demo_LBB3_106:
        lea rdi, [demo_L_str_14]
        call finish
        mov byte[show_inputs], 1
        jmp demo_LBB3_114
demo_LBB3_107:
        xor edi, edi
        call creator_section
        mov byte[running], 1
        lea rax, [demo_L_str_15]
demo_LBB3_113:
        mov qword[notice], rax
demo_LBB3_114:
        add rsp, 184
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB3_94:
        lea rax, [demo_L_str_13]
        jmp demo_LBB3_76
demo_LBB3_20:
        cmp ax, 19778
        je demo_LBB3_40
        imul rdx, r15, 12
        add rdx, 12673860
        movzx ecx, ax
        cmp ecx, 55551
        jne demo_LBB3_23
        lea rcx, [rbp - 136]
        mov rdi, qword[rbp - 48]
        mov rsi, r13
        mov r8d, 1024
        mov r9d, 1048576
        call k64_jpeg_file
        jmp demo_LBB3_30
demo_LBB3_40:
        cmp r13, 54
        jb demo_LBB3_74
        mov r15d, dword[rbp - 190]
        mov r8d, dword[rbp - 186]
demo_LBB3_42:
        mov eax, r8d
        neg eax
        cmovs eax, r8d
        test cl, cl
        mov edi, eax
        cmovne edi, r8d
        mov edx, -1025
        lea esi, [r15 + rdx]
        cmp esi, -1024
        jb demo_LBB3_74
        add edx, edi
        cmp edx, -1024
        jb demo_LBB3_74
        and qword[rbp - 136], 0
        mov dword[rbp - 120], r15d
        mov dword[rbp - 116], edi
        mov rdx, qword[rbp - 152]
        mov qword[rbp - 128], rdx
        test cl, cl
        je demo_LBB3_47
        mov rdi, qword[rbp - 48]
        mov rsi, r13
        mov ecx, r15d
        call decode_png
        test eax, eax
        je demo_LBB3_34
        jmp demo_LBB3_46
demo_LBB3_23:
        cmp eax, 2771273
        je demo_LBB3_26
        cmp eax, 1886218599
        je demo_LBB3_27
        cmp eax, 704662861
        jne demo_LBB3_29
demo_LBB3_26:
        lea rcx, [rbp - 136]
        mov rdi, qword[rbp - 48]
        mov rsi, r13
        mov r8d, 1024
        mov r9d, 1048576
        call k64_tiff_file
        jmp demo_LBB3_30
demo_LBB3_47:
        mov edx, dword[rbp - 194]
        cmp rdx, 40
        jb demo_LBB3_74
        mov r11d, dword[rbp - 198]
        lea rsi, [rdx + 14]
        cmp rsi, r11
        ja demo_LBB3_74
        cmp word[rbp - 182], 1
        jne demo_LBB3_74
        cmp dword[rbp - 178], 0
        jne demo_LBB3_74
        movzx r8d, word[rbp - 180]
        movzx ecx, r8w
        mov r9d, dword[rbp - 186]
        mov dword[rbp - 100], r9d
        mov r9d, ecx
        and r9d, -17
        mov r10d, ecx
        mov qword[rbp - 144], r10
        cmp r9d, 8
        je demo_LBB3_54
        cmp ecx, 32
        ja demo_LBB3_74
        mov r9, 4294967314
        mov r10, qword[rbp - 144]
        bt r9, r10
        jae demo_LBB3_74
demo_LBB3_54:
        mov r9d, r15d
        imul r9d, ecx
        add r9d, 31
        shr r9d, 3
        and r9d, 33554428
        mov eax, eax
        mov qword[rbp - 216], r9
        imul rax, r9
        add rax, r11
        cmp rax, r13
        ja demo_LBB3_74
        mov qword[rbp - 88], 0
        cmp r8w, 8
        mov dword[rbp - 72], edi
        mov word[rbp - 50], r8w
        mov dword[rbp - 68], ecx
        ja demo_LBB3_60
        mov edi, dword[rbp - 162]
        push 1
        pop rax
        shl eax, cl
        test edi, edi
        cmove edi, eax
        mov qword[rbp - 88], rdi
        cmp edi, eax
        ja demo_LBB3_74
        mov rax, qword[rbp - 88]
        lea eax, [4*rax]
        add rsi, rax
        cmp rsi, r11
        ja demo_LBB3_74
        mov r13, rax
        add edx, 14
        push 7
        pop rdi
        mov rsi, qword[rbp - 64]
        xor ecx, ecx
        xor r8d, r8d
        mov qword[rbp - 96], r11
        call native_call
        test rax, rax
        js demo_LBB3_74
        lea rsi, [palette]
        mov rdi, qword[rbp - 48]
        mov edx, r13d
        call read_exact
        mov r11, qword[rbp - 96]
        test eax, eax
        je demo_LBB3_74
demo_LBB3_60:
        mov qword[rbp - 80], 0
        push 7
        pop rdi
        mov rsi, qword[rbp - 64]
        mov rdx, r11
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, dword[rbp - 68]
        test rax, rax
        js demo_LBB3_74
        push -1
        pop rax
        shl eax, cl
        not eax
        mov dword[rbp - 104], eax
        mov eax, ecx
        shr eax, 3
        mov qword[rbp - 96], rax
        mov r13d, r15d
demo_LBB3_62:
        mov rax, qword[rbp - 80]
        cmp eax, dword[rbp - 72]
        je demo_LBB3_34
        mov rdi, qword[rbp - 48]
        lea rsi, [row_bytes]
        mov rdx, qword[rbp - 216]
        call read_exact
        test eax, eax
        mov r12d, 0
        mov ecx, dword[rbp - 72]
        movzx r10d, word[rbp - 50]
        mov r11d, dword[rbp - 68]
        je demo_LBB3_74
        mov rdx, qword[rbp - 80]
        mov eax, edx
        not eax
        add eax, ecx
        cmp dword[rbp - 100], 0
        cmovle eax, edx
        imul eax, r15d
        mov rcx, qword[rbp - 152]
        lea rax, [rcx + 4*rax]
        xor edx, edx
        lea rsi, [row_bytes+2]
        xor edi, edi
demo_LBB3_65:
        cmp r13, rdi
        je demo_LBB3_71
        cmp r10w, 24
        jb demo_LBB3_68
        movzx r8d, word[rsi - 2]
        movzx ecx, byte[rsi]
        shl ecx, 16
        or ecx, r8d
        jmp demo_LBB3_70
demo_LBB3_68:
        mov r9d, edx
        and r9d, 7
        add r9d, r11d
        mov ecx, edx
        shr ecx, 3
        lea r8, [row_bytes]
        movzx r8d, byte[rcx + r8]
        mov cl, 8
        sub cl, r9b
        shr r8d, cl
        and r8d, dword[rbp - 104]
        cmp r8d, dword[rbp - 88]
        jae demo_LBB3_74
        mov ecx, r8d
        lea r8, [palette]
        mov ecx, dword[r8 + 4*rcx]
        mov r8d, 16777215
        and ecx, r8d
demo_LBB3_70:
        mov dword[rax + 4*rdi], ecx
        inc rdi
        add rsi, qword[rbp - 96]
        add rdx, qword[rbp - 144]
        jmp demo_LBB3_65
demo_LBB3_71:
        mov rax, qword[rbp - 80]
        inc eax
        mov qword[rbp - 80], rax
        jmp demo_LBB3_62
demo_LBB3_27:
        cmp esi, 1717794848
        jne demo_LBB3_29
        lea rcx, [rbp - 136]
        mov rdi, qword[rbp - 48]
        mov rsi, r13
        mov r8d, 1024
        mov r9d, 1048576
        call k64_xcf_file
        jmp demo_LBB3_30
demo_LBB3_29:
        lea rcx, [rbp - 136]
        mov rdi, qword[rbp - 48]
        mov rsi, r13
        call k64_xbm_file
demo_LBB3_30:
        test eax, eax
        jne demo_LBB3_74
        mov eax, dword[rbp - 120]
        test eax, eax
        je demo_LBB3_74
        xor r12d, r12d
        cmp eax, 1024
        ja demo_LBB3_74
        mov eax, dword[rbp - 116]
        dec eax
        cmp eax, 1024
        jae demo_LBB3_74
demo_LBB3_34:
        mov r12d, dword[rbp - 120]
        cmp r12d, dword[rbp - 116]
        jne demo_LBB3_46
        mov eax, 8479556
        add rax, qword[mem]
        mov rcx, qword[rbp - 128]
        cmp rax, rcx
        je demo_LBB3_74
        mov r8, r12
        mov edx, r12d
        imul edx, edx
        xor esi, esi
        test edx, edx
        cmovle edx, esi
demo_LBB3_37:
        cmp rdx, rsi
        je demo_LBB3_38
        mov edi, dword[rcx + 4*rsi]
        mov dword[rax + 4*rsi], edi
        inc rsi
        jmp demo_LBB3_37
demo_LBB3_46:
        xor r12d, r12d
        jmp demo_LBB3_74
demo_LBB3_38:
        mov r12, r8
        jmp demo_LBB3_74
finish:
        push rbp
        mov rbp, rsp
        xor eax, eax
        mov byte[show_inputs], al
        mov byte[running], al
        mov qword[notice], rdi
        mov eax, dword[slot]
        imul rdi, rax, 12
        add rdi, 12673860
        pop rbp
        jmp k64_image_resize
decode_tree:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 16
        mov r15d, edx
        lea eax, [r15 - 16]
        cmp eax, 2097149
        setae al
        test r15b, 3
        setne cl
        xor r12d, r12d
        or cl, al
        jne demo_LBB5_13
        mov rbx, rsi
        cmp byte[rsi], 11
        ja demo_LBB5_13
        mov r14, rdi
        mov dword[rbp - 36], 12
        xor eax, eax
        push 4
        pop rcx
demo_LBB5_3:
        cmp rcx, 12
        je demo_LBB5_7
        movzx edx, byte[rbx + rcx]
        cmp edx, 7
        ja demo_LBB5_5
        bts eax, edx
        inc rcx
        jmp demo_LBB5_3
demo_LBB5_7:
        cmp eax, 255
        jne demo_LBB5_5
        lea rdx, [rbp - 36]
        xor r12d, r12d
        mov rdi, rbx
        mov esi, r15d
        xor ecx, ecx
        call validate_node
        test eax, eax
        je demo_LBB5_13
        cmp dword[rbp - 36], r15d
        jne demo_LBB5_13
        push -12
        pop rax
demo_LBB5_11:
        test rax, rax
        je demo_LBB5_12
        mov cl, byte[rbx + rax + 12]
        mov byte[r14 + rax + 6291492], cl
        inc rax
        jmp demo_LBB5_11
demo_LBB5_5:
        xor r12d, r12d
demo_LBB5_13:
        mov eax, r12d
        add rsp, 16
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
demo_LBB5_12:
        mov rdi, r14
        call orient
        and dword[r14 + 6291476], 0
        and qword[r14 + 6291468], 0
        lea rdx, [rbp - 36]
        mov dword[rdx], 12
        mov rdi, r14
        mov rsi, rbx
        call decode_node
        push 1
        pop r12
        jmp demo_LBB5_13
validate_node:
        xor eax, eax
        cmp ecx, 11
        ja demo_LBB6_6
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r14d, ecx
        mov r15, rdx
        mov r12d, esi
        mov ecx, dword[rdx]
        cmp ecx, esi
        jae demo_LBB6_5
        mov r13, rdi
        movzx ebx, byte[rdi + rcx + 3]
        lea eax, [rcx + 4]
        mov dword[r15], eax
        inc r14d
demo_LBB6_3:
        test ebx, ebx
        je demo_LBB6_4
        mov rdi, r13
        mov esi, r12d
        mov rdx, r15
        mov ecx, r14d
        call validate_node
        test eax, eax
        je demo_LBB6_8
        lea eax, [rbx - 1]
        and eax, ebx
        mov ebx, eax
        jmp demo_LBB6_3
demo_LBB6_4:
        push 1
        pop rax
        jmp demo_LBB6_5
demo_LBB6_8:
        xor eax, eax
demo_LBB6_5:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
demo_LBB6_6:
        ret
orient:
        push rbp
        mov rbp, rsp
        xor eax, eax
demo_LBB7_1:
        cmp rax, 8
        je demo_LBB7_2
        movzx ecx, byte[rdi + rax + 6291484]
        mov byte[rdi + rcx + 6291492], al
        inc rax
        jmp demo_LBB7_1
demo_LBB7_2:
        pop rbp
        ret
decode_node:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r14, rsi
        mov r15, rdi
        mov ecx, dword[rdx]
        lea eax, [rcx + 4]
        mov qword[rbp - 56], rdx
        mov dword[rdx], eax
        movzx eax, word[rsi + rcx]
        mov qword[rbp - 64], rcx
        movzx esi, byte[rsi + rcx + 2]
        shl esi, 16
        or esi, eax
        call alloc_node
        mov dword[rbp - 44], eax
        mov eax, eax
        imul rax, rax, 12
        lea r13, [r15 + rax]
        add r13, 4
        xor r12d, r12d
        xor ebx, ebx
demo_LBB8_1:
        cmp ebx, 8
        je demo_LBB8_5
        mov rax, qword[rbp - 64]
        movzx eax, byte[r14 + rax + 3]
        bt eax, ebx
        jae demo_LBB8_4
        mov rdi, r15
        mov rsi, r14
        mov rdx, qword[rbp - 56]
        call decode_node
        mov dword[r13], eax
        mov eax, eax
        imul rax, rax, 12
        lea r13, [r15 + rax]
        add r13, 8
        or dword[r13 - 8], r12d
demo_LBB8_4:
        inc ebx
        add r12d, 16777216
        jmp demo_LBB8_1
demo_LBB8_5:
        mov eax, dword[rbp - 44]
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
alloc_node:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi + 6291472]
        test rax, rax
        je demo_LBB9_2
        imul rcx, rax, 12
        mov ecx, dword[rdi + rcx + 8]
        mov dword[rdi + 6291472], ecx
        jmp demo_LBB9_3
demo_LBB9_2:
        mov eax, dword[rdi + 6291468]
        inc eax
        mov dword[rdi + 6291468], eax
demo_LBB9_3:
        imul rcx, rax, 12
        mov dword[rdi + rcx], esi
        and qword[rdi + rcx + 4], 0
        inc dword[rdi + 6291476]
        pop rbp
        ret
text_at:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rdx
        mov r14d, edi
        imul r15d, esi, 410
        add r15d, edi
demo_LBB10_1:
        cmp byte[rbx], 0
        je demo_LBB10_11
        add r14d, 6
        cmp r14d, 409
        jg demo_LBB10_11
        call glyphs
        movzx ecx, byte[rbx]
        lea rcx, [rcx + 8*rcx]
        add rcx, rax
        mov rax, r15
        xor edx, edx
demo_LBB10_4:
        cmp rdx, 9
        je demo_LBB10_12
        mov rsi, qword[frame]
        xor edi, edi
demo_LBB10_6:
        cmp rdi, 6
        je demo_LBB10_7
        movzx r8d, byte[rcx + rdx]
        bt r8d, edi
        jae demo_LBB10_10
        lea r8d, [rax + rdi]
        movsxd r8, r8d
        mov dword[rsi + 4*r8], 1579032
demo_LBB10_10:
        inc rdi
        jmp demo_LBB10_6
demo_LBB10_7:
        inc rdx
        add rax, 410
        jmp demo_LBB10_4
demo_LBB10_12:
        inc rbx
        add r15, 6
        jmp demo_LBB10_1
demo_LBB10_11:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
creator_number:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        mov ecx, edx
        mov byte[rbp - 1], 0
        push 10
        pop r8
        mov r9d, r8d
demo_LBB11_1:
        mov eax, ecx
        xor edx, edx
        div r8d
        or dl, 48
        movsxd r10, r9d
        mov byte[rbp + r10 - 12], dl
        lea r9d, [r10 - 1]
        cmp ecx, 9
        mov ecx, eax
        ja demo_LBB11_1
        lea rdx, [r10 + rbp]
        add rdx, -12
        call text_at
        add rsp, 16
        pop rbp
        ret
render_nodes:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov dword[rbp - 44], esi
        cmp ecx, 63
        jg demo_LBB12_13
        mov ebx, r8d
        mov r14d, ecx
        lea ecx, [rbx + r14]
        test ecx, ecx
        jle demo_LBB12_13
        mov r15d, edx
        cmp edx, 63
        jg demo_LBB12_13
        cmp dword[rbp - 44], 63
        ja demo_LBB12_13
        lea ecx, [rbx + r15]
        test ecx, ecx
        jle demo_LBB12_13
        mov eax, edi
        mov r13, qword[tree]
        mov ecx, edi
        imul rcx, rcx, 12
        add rcx, r13
        cmp ebx, 1
        je demo_LBB12_7
        mov edi, dword[rcx + 4]
        test edi, edi
        je demo_LBB12_7
        shr ebx, 1
demo_LBB12_11:
        test edi, edi
        je demo_LBB12_13
        mov eax, edi
        imul r12, rax, 12
        movzx eax, byte[r13 + r12 + 3]
        movzx ecx, byte[r13 + rax + 6291484]
        mov esi, ecx
        and esi, 1
        neg esi
        and esi, ebx
        add esi, dword[rbp - 44]
        mov edx, ecx
        shl edx, 30
        sar edx, 31
        and edx, ebx
        add edx, r15d
        shl ecx, 29
        sar ecx, 31
        and ecx, ebx
        add ecx, r14d
        mov r8d, ebx
        call render_nodes
        mov edi, dword[r13 + r12 + 8]
        jmp demo_LBB12_11
demo_LBB12_7:
        xor eax, 1
        mov r8d, dword[rcx]
        or eax, r8d
        jne demo_LBB12_9
        cmp dword[rcx + 4], 0
        je demo_LBB12_13
demo_LBB12_9:
        and r8d, 16777215
        mov edi, dword[rbp - 44]
        mov esi, r15d
        mov edx, r14d
        mov ecx, ebx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp cube
demo_LBB12_13:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
thumbnail:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        xor r11d, r11d
        test r8d, r8d
        mov ebx, 0
        cmovg ebx, r8d
        mov r14d, r8d
        imul r15d, ecx, 410
        add r15d, edx
demo_LBB13_1:
        cmp r11d, ebx
        je demo_LBB13_6
        mov ecx, r11d
        imul ecx, esi
        xor r9d, r9d
        mov r12, qword[frame]
        xor r13d, r13d
demo_LBB13_3:
        cmp r14, r13
        je demo_LBB13_4
        mov eax, ecx
        cdq
        idiv r14d
        mov r10d, eax
        imul r10d, esi
        mov eax, r9d
        cdq
        idiv r8d
        add eax, r10d
        cdqe
        mov eax, dword[rdi + 4*rax]
        lea edx, [r15 + r13]
        movsxd rdx, edx
        mov dword[r12 + 4*rdx], eax
        inc r13
        add r9d, esi
        jmp demo_LBB13_3
demo_LBB13_4:
        inc r11d
        add r15, 410
        jmp demo_LBB13_1
demo_LBB13_6:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cube:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r8d
        mov r14d, ecx
        mov dword[rbp - 44], edx
        mov r12d, esi
        mov r13d, edi
        push -1
        pop rcx
        push 1
        pop rax
demo_LBB14_1:
        inc ecx
        mov edx, eax
        shl edx, cl
        cmp edx, r14d
        jl demo_LBB14_1
        cmp ecx, 4
        jl demo_LBB14_6
        shr r14d, 1
        xor r15d, r15d
demo_LBB14_4:
        cmp r15d, 8
        je demo_LBB14_15
        test r15b, 1
        mov edi, 0
        cmovne edi, r14d
        add edi, r13d
        mov esi, r15d
        shl esi, 30
        sar esi, 31
        and esi, r14d
        add esi, r12d
        mov edx, r15d
        shr edx, 2
        imul edx, r14d
        add edx, dword[rbp - 44]
        mov ecx, r14d
        mov r8d, ebx
        call cube
        inc r15d
        jmp demo_LBB14_4
demo_LBB14_6:
        imul eax, r13d, 771
        sub r13d, r12d
        sub r13d, r14d
        lea edx, [2*r13 + 128]
        movsxd rcx, ecx
        imul rsi, rcx, 2688
        lea rcx, [brushes]
        add rcx, rsi
        imul esi, r14d, 7
        imul edi, r14d, 6
        mov r8, qword[mem]
        imul r9d, r12d, 765
        sub eax, r9d
        imul r9d, dword[rbp - 44], 1152
        sub eax, r9d
        imul r9d, r14d, 1920
        sub eax, r9d
        add eax, 122880
        xor r9d, r9d
demo_LBB14_7:
        cmp r9d, esi
        je demo_LBB14_15
        mov r10d, eax
        mov r11, rdi
demo_LBB14_9:
        sub r11, 1
        jb demo_LBB14_10
        movzx r14d, byte[rcx]
        test r14d, r14d
        je demo_LBB14_14
        add r14d, edx
        mov r15d, r10d
        cmp dword[r8 + 4*r15 + 7791428], r14d
        jae demo_LBB14_14
        mov dword[r8 + 4*r15 + 7791428], r14d
        mov dword[r8 + 4*r15 + 7103300], ebx
demo_LBB14_14:
        inc rcx
        inc r10d
        jmp demo_LBB14_9
demo_LBB14_10:
        inc r9d
        add eax, 384
        jmp demo_LBB14_7
demo_LBB14_15:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
encode_node:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        mov eax, edx
        imul r12, rax, 12
        add r12, rdi
        xor ecx, ecx
        mov rax, rsi
demo_LBB15_1:
        cmp rcx, 24
        je demo_LBB15_2
        mov edx, dword[r12]
        shr edx, cl
        mov byte[rax], dl
        add rcx, 8
        inc rax
        jmp demo_LBB15_1
demo_LBB15_2:
        mov byte[rbx + 3], 0
        add r12, 4
        push 4
        pop r15
        push 1
        pop r13
demo_LBB15_3:
        mov edx, dword[r12]
        test rdx, rdx
        je demo_LBB15_6
        imul rax, rdx, 12
        lea r12, [r14 + rax]
        add r12, 8
        mov cl, byte[r12 - 5]
        mov eax, r13d
        shl eax, cl
        or byte[rbx + 3], al
        mov esi, r15d
        add rsi, rbx
        mov rdi, r14
        call encode_node
        add r15d, eax
        jmp demo_LBB15_3
demo_LBB15_6:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
demo_LBB16_1:
        test ebx, ebx
        je demo_LBB16_2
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
        jg demo_LBB16_1
        jmp demo_LBB16_4
demo_LBB16_2:
        push 1
        pop rax
        mov r13d, eax
demo_LBB16_4:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
creator_section:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        mov ecx, dword[input+60]
        lea rsi, [input]
        push 3
        pop r8
        mov eax, edi
        cdq
        idiv r8d
        movsxd r10, edx
        lea eax, [rcx - 1]
        mov edx, eax
        sub edx, edi
        imul edx, ecx
        movsxd r8, edx
        shl r8, 2
        add r8, qword[input]
        xor r9d, r9d
        test ecx, ecx
        mov edx, 0
        cmovg edx, ecx
        mov rsi, qword[rsi + 8*r10 + 24]
        mov r10, qword[input+16]
        xor ebx, ebx
demo_LBB17_1:
        cmp rbx, rdx
        je demo_LBB17_9
        mov r14, rcx
        mov r15d, ebx
        push 1
        pop r12
demo_LBB17_3:
        sub r14, 1
        jb demo_LBB17_4
        mov r13d, dword[r8 + 4*rbx]
        movsxd r15, r15d
        test r13d, r13d
        je demo_LBB17_6
        mov r11d, dword[r10 + 4*r15]
        test r12d, r12d
        cmove r13d, r11d
        test r11d, r11d
        cmovne r12d, r9d
        cmove r13d, r11d
        jmp demo_LBB17_8
demo_LBB17_6:
        xor r13d, r13d
demo_LBB17_8:
        mov dword[rsi + 4*r15], r13d
        add r15d, ecx
        jmp demo_LBB17_3
demo_LBB17_4:
        inc rbx
        jmp demo_LBB17_1
demo_LBB17_9:
        mov r8, qword[input+8]
        xor r9d, r9d
demo_LBB17_10:
        cmp r9, rdx
        je demo_LBB17_19
        mov r11d, r9d
        imul r11d, ecx
        lea r10d, [r11 + rdi]
        movsxd r10, r10d
        mov r10d, dword[r8 + 4*r10]
        movsxd r11, r11d
        lea r11, [rsi + 4*r11]
        mov ebx, eax
demo_LBB17_12:
        test ebx, ebx
        js demo_LBB17_18
        mov r14d, ebx
        test r10d, r10d
        je demo_LBB17_14
        cmp dword[r11 + 4*r14], 0
        jne demo_LBB17_17
        jmp demo_LBB17_15
demo_LBB17_14:
        and dword[r11 + 4*r14], 0
demo_LBB17_15:
        dec ebx
        jmp demo_LBB17_12
demo_LBB17_17:
        mov dword[r11 + 4*r14], r10d
demo_LBB17_18:
        inc r9
        jmp demo_LBB17_10
demo_LBB17_19:
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
release_node:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov r14d, esi
        mov rbx, rdi
        mov eax, esi
        imul rax, rax, 12
        lea r15, [rdi + rax]
        mov esi, dword[rdi + rax + 4]
demo_LBB18_1:
        test esi, esi
        je demo_LBB18_2
        mov eax, esi
        imul rax, rax, 12
        mov r12d, dword[rbx + rax + 8]
        mov rdi, rbx
        call release_node
        mov esi, r12d
        jmp demo_LBB18_1
demo_LBB18_2:
        mov eax, dword[rbx + 6291472]
        mov dword[r15 + 8], eax
        mov dword[rbx + 6291472], r14d
        dec dword[rbx + 6291476]
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
demo_L_str:
        db 77,111,100,101,108,32,102,117,108,108,44,32,112,97,114,116,105,97,108,32,114,101,115,117,108,116,0
demo_L_str_1:
        db 67,111,109,112,108,101,116,101,0
side_depth:
        db 1,2,3,3,2,1
        align 16
front_depth:
        db 0,0,1,1,0,0,0,2,2,2,2,0,2,2,2,2,2,2,2,3,2,2,3,2,2,3,3,3,3,2,0,3,3,3,3,0,0,0,3,3,0,0
        align 16
blank.empty:
        db 2,0,0,0,0,1,2,3,4,5,6,7,0,0,0,0
demo_L_str_2:
        db 73,110,118,97,108,105,100,32,86,79,88,32,102,105,108,101,0
demo_L_str_3:
        db 79,112,101,110,101,100,0
demo_L_str_4:
        db 76,111,97,100,32,116,111,112,44,32,115,105,100,101,32,97,110,100,32,102,114,111,110,116,32,116,101,120,116,117,114,101,115,0
demo_L_str_5:
        db 83,105,122,101,0
demo_L_str_6:
        db 84,111,112,0
demo_L_str_7:
        db 83,105,100,101,0
demo_L_str_8:
        db 70,114,111,110,116,0
demo_L_str_9:
        db 83,116,111,112,112,101,100,0
demo_L_str_10:
        db 78,101,119,32,109,111,100,101,108,0
demo_L_str_11:
        db 83,97,118,101,32,102,97,105,108,101,100,0
demo_L_str_12:
        db 83,97,118,101,100,0
demo_L_str_13:
        db 79,117,116,32,111,102,32,109,101,109,111,114,121,0
demo_L_str_14:
        db 84,104,114,101,101,32,115,113,117,97,114,101,32,116,101,120,116,117,114,101,115,32,111,102,32,101,113,117,97,108,32,115,105,122,101,32,114,101,113,117,105,114,101,100,0
demo_L_str_15:
        db 66,117,105,108,100,105,110,103,0
demo_L_str_16:
        db 82,111,116,97,116,101,100,32,97,114,111,117,110,100,32,90,0
demo_L_str_17:
        db 85,115,101,32,97,32,115,113,117,97,114,101,32,116,101,120,116,117,114,101,44,32,51,32,116,111,32,49,48,50,52,32,112,105,120,101,108,115,0
demo_L_str_18:
        db 66,117,105,108,100,32,111,114,32,97,100,100,32,116,111,32,116,104,101,32,99,117,114,114,101,110,116,32,109,111,100,101,108,0
        align 16
prepare_sections.empty:
        db 2,0,0,0,0,1,2,3,4,5,6,7,0,0,0,0
align 16
demo_initial:
        align 8
        notice = demo_rw + ($ - demo_initial)
        dq demo_L_str_4
demo_initial_end:
align 8
demo_constructors:
demo_constructors_end:
virtual at demo_bss
        align 8
mem:
        rb 8
        align 8
tree:
        rb 8
        align 8
frame:
        dq 0
        align 4
running:
        rb 1
        align 8
input:
        rb 72
        align 4
slot:
        rb 4
        align 16
brushes:
        rb 21504
        align 4
show_inputs:
        rb 1
        align 16
palette:
        rb 1024
        align 16
row_bytes:
        rb 4096
align 16
demo_rw:
        rb demo_initial_end - demo_initial
assert $ <= 0x1007fc000
end virtual
