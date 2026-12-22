; Generated native x86-64 assembly.
_Z10callOpcodePhjj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 16
        mov dword[rbp - 44], esi
        mov ecx, esi
        shr ecx, 2
        xor eax, eax
        cmp edx, ecx
        ja cmm_LBB0_64
        shl edx, 2
        lea r8, [reg]
        mov r10, rdi
        xor esi, esi
        mov qword[rbp - 56], rdx
cmm_LBB0_2:
        cmp rsi, rdx
        jae cmm_LBB0_63
        xor ecx, ecx
        mov rax, r10
        xor r14d, r14d
cmm_LBB0_4:
        cmp rcx, 32
        je cmm_LBB0_5
        movzx r9d, byte[rax]
        shl r9d, cl
        or r14d, r9d
        inc rax
        add rcx, 8
        jmp cmm_LBB0_4
cmm_LBB0_5:
        mov eax, r14d
        and eax, -268435456
        cmp eax, -536870912
        jne cmm_LBB0_63
        lea eax, [rsi + 8]
        mov dword[reg+60], eax
        mov eax, r14d
        shr eax, 26
        and eax, 3
        cmp eax, 1
        je cmm_LBB0_45
        test eax, eax
        jne cmm_LBB0_63
        bt r14d, 20
        jb cmm_LBB0_63
        mov r15d, r14d
        shr r15d, 12
        and r15d, 15
        cmp r15d, 15
        je cmm_LBB0_63
        bt r14d, 25
        jb cmm_LBB0_11
        mov eax, r14d
        and eax, 15
        mov r12d, dword[r8 + 4*rax]
        test r14b, 16
        jne cmm_LBB0_13
        mov ecx, r14d
        shr ecx, 7
        and ecx, 31
        jne cmm_LBB0_19
        mov ecx, r14d
        and ecx, 96
        je cmm_LBB0_19
        cmp ecx, 96
        je cmm_LBB0_63
        push 32
        pop rcx
        jmp cmm_LBB0_19
cmm_LBB0_45:
        xor eax, eax
        bt r14d, 22
        setae r9b
        bt r14d, 25
        jb cmm_LBB0_63
        mov ecx, r14d
        shr ecx, 12
        and ecx, 15
        cmp ecx, 15
        je cmm_LBB0_63
        mov r11d, r14d
        shr r11d, 16
        and r11d, 15
        mov r15d, r14d
        and r15d, 18874368
        cmp r15d, 16777216
        je cmm_LBB0_50
        cmp r11d, 15
        je cmm_LBB0_63
        cmp r11d, ecx
        je cmm_LBB0_63
cmm_LBB0_50:
        mov ebx, r14d
        and ebx, 4095
        mov al, r9b
        lea r9d, [rax + 2*rax]
        inc r9d
        mov r12d, r11d
        mov r11d, dword[r8 + 4*r12]
        mov r13d, ebx
        neg r13d
        bt r14d, 23
        cmovb r13d, ebx
        add r13d, r11d
        bt r14d, 24
        cmovb r11d, r13d
        mov eax, dword[rbp - 44]
        sub eax, r9d
        jb cmm_LBB0_63
        cmp r11d, eax
        ja cmm_LBB0_63
        mov rdx, rsi
        bt r14d, 20
        mov eax, ecx
        jae cmm_LBB0_54
        and dword[r8 + 4*rax], 0
cmm_LBB0_54:
        shl r9d, 3
        xor ecx, ecx
cmm_LBB0_55:
        cmp r9, rcx
        je cmm_LBB0_56
        bt r14d, 20
        mov ebx, r11d
        jb cmm_LBB0_60
        mov esi, dword[r8 + 4*rax]
        shr esi, cl
        mov byte[rdi + rbx], sil
        jmp cmm_LBB0_62
cmm_LBB0_60:
        movzx ebx, byte[rdi + rbx]
        shl ebx, cl
        or dword[r8 + 4*rax], ebx
cmm_LBB0_62:
        inc r11d
        add rcx, 8
        jmp cmm_LBB0_55
cmm_LBB0_56:
        cmp r15d, 16777216
        mov rsi, rdx
        je cmm_LBB0_58
        mov dword[r8 + 4*r12], r13d
        jmp cmm_LBB0_58
cmm_LBB0_11:
        movzx r12d, r14b
        mov ecx, r14d
        shr ecx, 7
        and cl, 30
        ror r12d, cl
        jmp cmm_LBB0_27
cmm_LBB0_13:
        test r14b, r14b
        js cmm_LBB0_63
        mov eax, r14d
        shr eax, 6
        and eax, 60
        movzx ecx, byte[rax + r8]
cmm_LBB0_19:
        mov eax, r14d
        shr eax, 5
        and eax, 3
        cmp eax, 3
        je cmm_LBB0_26
        cmp eax, 1
        je cmm_LBB0_24
        cmp eax, 2
        jne cmm_LBB0_22
        cmp ecx, 31
        push 31
        pop rax
        cmovae ecx, eax
        sar r12d, cl
        jmp cmm_LBB0_27
cmm_LBB0_24:
        shr r12d, cl
        jmp cmm_LBB0_23
cmm_LBB0_26:
        mov eax, r12d
        ror eax, cl
        test cl, 31
        cmovne r12d, eax
        jmp cmm_LBB0_27
cmm_LBB0_22:
        shl r12d, cl
cmm_LBB0_23:
        cmp ecx, 32
        mov eax, 0
        cmovae r12d, eax
cmm_LBB0_27:
        mov eax, r14d
        shr eax, 21
        and eax, 15
        mov ecx, r12d
        not ecx
        cmp eax, 15
        je cmm_LBB0_44
        shr r14d, 16
        and r14d, 15
        mov r9d, r14d
        cmp eax, 1
        je cmm_LBB0_38
        cmp eax, 2
        je cmm_LBB0_39
        cmp eax, 3
        je cmm_LBB0_40
        cmp eax, 4
        je cmm_LBB0_41
        cmp eax, 12
        je cmm_LBB0_42
        cmp eax, 13
        je cmm_LBB0_34
        cmp eax, 14
        je cmm_LBB0_43
        test eax, eax
        jne cmm_LBB0_63
        and r12d, dword[r8 + 4*r9]
        jmp cmm_LBB0_34
cmm_LBB0_41:
        add r12d, dword[r8 + 4*r9]
        jmp cmm_LBB0_34
cmm_LBB0_42:
        or r12d, dword[r8 + 4*r9]
        jmp cmm_LBB0_34
cmm_LBB0_38:
        xor r12d, dword[r8 + 4*r9]
        jmp cmm_LBB0_34
cmm_LBB0_43:
        and ecx, dword[r8 + 4*r9]
        jmp cmm_LBB0_44
cmm_LBB0_40:
        sub r12d, dword[r8 + 4*r9]
cmm_LBB0_34:
        mov ecx, r12d
cmm_LBB0_44:
        mov eax, r15d
        mov dword[r8 + 4*rax], ecx
cmm_LBB0_58:
        add rsi, 4
        add r10, 4
        mov rdx, qword[rbp - 56]
        jmp cmm_LBB0_2
cmm_LBB0_39:
        mov ecx, dword[r8 + 4*r9]
        sub ecx, r12d
        jmp cmm_LBB0_44
cmm_LBB0_63:
        xor eax, eax
        cmp rsi, qword[rbp - 56]
        setae al
cmm_LBB0_64:
        add rsp, 16
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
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
        sub rsp, 104
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rax, qword[_ZL9con_state]
        test rax, rax
        je cmm_LBB1_2
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB1_2:
        lea rdi, [_ZL9con_state]
        push 80
        pop rcx
        xor eax, eax
        rep stosb
        mov dword[_ZL9con_state+56], 7
        mov rax, -4294967294
        mov qword[_ZL9con_state+48], rax
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        cmp rax, 1
        sete byte[_ZL9con_state+72]
        je cmm_LBB1_32
        mov rax, 107374182480
        mov qword[_ZL9con_state+16], rax
        mov rax, 1288490188880
        mov qword[_ZL9con_state+8], rax
        mov rax, qword[_ZL8cmm_bins+96]
        test rax, rax
        je cmm_LBB1_5
        mov rcx, qword[rax]
        mov qword[_ZL8cmm_bins+96], rcx
        mov ebx, 640
        mov r14d, 400
        jmp cmm_LBB1_10
cmm_LBB1_5:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea rbx, [rdx + 65552]
        cmp rbx, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB1_6
        add rdx, 131087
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
        js cmm_LBB1_92
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB1_9
cmm_LBB1_6:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB1_9:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], 12
        mov qword[_ZZL16cmm_try_allocatemE4used], rbx
        mov ebx, dword[_ZL9con_state+16]
        mov r14d, dword[_ZL9con_state+20]
        shl ebx, 3
        shl r14d, 4
cmm_LBB1_10:
        mov qword[_ZL9con_state], rax
        mov eax, -65536
        lea ecx, [r14 + rax]
        cmp ecx, -65535
        jb cmm_LBB1_93
        add eax, ebx
        cmp eax, -65535
        jb cmm_LBB1_93
        mov eax, ebx
        mov edx, r14d
        mov rcx, rax
        imul rcx, rdx
        cmp rcx, 480000
        ja cmm_LBB1_93
        mov esi, dword[cmm_frame_pixels]
        cmp rcx, rsi
        ja cmm_LBB1_93
        cmp dword[frame_w], ebx
        jne cmm_LBB1_18
        cmp dword[frame_h], r14d
        jne cmm_LBB1_18
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB1_18
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB1_20
cmm_LBB1_18:
        shl rdx, 16
        or rdx, rax
        push 13
        pop rdi
        push 31
        pop rsi
        mov ecx, 3277000
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB1_93
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], ebx
        mov dword[frame_h], r14d
cmm_LBB1_20:
        lea rdx, [cmm_L_str]
        xor r15d, r15d
        push 13
        pop rdi
        push 35
        pop rsi
        push 20
        pop rcx
        xor r8d, r8d
        call cmm_call
        mov eax, dword[frame_h]
        cmp r14d, eax
        cmovl eax, r14d
        mov ecx, dword[frame_w]
        cmp ebx, ecx
        cmovge ebx, ecx
        test ebx, ebx
        cmovle ebx, r15d
        test eax, eax
        cmovle eax, r15d
        lea rdx, [frame]
        xor esi, esi
cmm_LBB1_21:
        cmp esi, eax
        je cmm_LBB1_26
        mov rdi, rbx
        mov r8d, r15d
cmm_LBB1_23:
        sub rdi, 1
        jb cmm_LBB1_24
        mov r9d, r8d
        and dword[rdx + 4*r9], 0
        inc r8d
        jmp cmm_LBB1_23
cmm_LBB1_24:
        inc esi
        add r15d, ecx
        jmp cmm_LBB1_21
cmm_LBB1_26:
        and qword[_ZL9con_state+32], 0
        and qword[_ZL9con_state+40], 0
        and qword[_ZL9con_state+24], 0
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB1_28
        lea rdi, [cmm_L_str_4]
        push 1
        pop rsi
        call _ZL8con_sendPKhj
        jmp cmm_LBB1_32
cmm_LBB1_28:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB1_32
        mov r14d, dword[_ZL9con_state+12]
        xor ebx, ebx
        test r14d, r14d
        cmovle r14d, ebx
cmm_LBB1_30:
        cmp r14d, ebx
        je cmm_LBB1_31
        mov edi, ebx
        call _ZL13con_clear_rowi
        inc ebx
        jmp cmm_LBB1_30
cmm_LBB1_31:
        mov byte[_ZL9con_state+73], 1
cmm_LBB1_32:
        lea rdi, [test_bytecode]
        push 8
        pop rsi
        push 1
        pop rdx
        call _Z10callOpcodePhjj
        test eax, eax
        je cmm_LBB1_34
        mov esi, dword[reg+4]
        lea rdi, [cmm_L_str_1]
        call _ZL10con_printfIJjEEvPKcDpT_
cmm_LBB1_34:
        mov rax, -2044546257487134719
        lea rdi, [rbp - 136]
        mov qword[rdi], rax
        mov dword[rdi + 8], -509598448
        push 12
        pop rsi
        push 3
        pop rdx
        call _Z10callOpcodePhjj
        test eax, eax
        je cmm_LBB1_36
        mov esi, dword[reg+8]
        lea rdi, [cmm_L_str_2]
        call _ZL10con_printfIJjEEvPKcDpT_
cmm_LBB1_36:
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB1_37
        lea rdi, [cmm_L_str_5]
        push 4
        pop rsi
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL8con_sendPKhj
cmm_LBB1_37:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB1_91
        and dword[_ZL9con_state+48], 0
        mov byte[_ZL9con_state+73], 1
        lea rbx, [cmm_font8]
        push 15
        pop r15
        push -1
        pop r12
cmm_LBB1_39:
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB1_89
        mov ecx, dword[_ZL9con_state+52]
        test ecx, ecx
        jns cmm_LBB1_87
        cmp byte[_ZL9con_state+72], 0
        je cmm_LBB1_60
        push 63
        pop r14
cmm_LBB1_43:
        push 14
        pop rdi
        xor esi, esi
        lea rdx, [rbp - 41]
        push 1
        pop rcx
        xor r8d, r8d
        call cmm_call
        cmp rax, 1
        jne cmm_LBB1_44
        mov ecx, dword[_ZL9con_state+64]
        movzx eax, byte[rbp - 41]
        test ecx, ecx
        je cmm_LBB1_56
        mov edx, eax
        and edx, -64
        cmp edx, 128
        jne cmm_LBB1_56
        mov edx, dword[_ZL9con_state+60]
        shl edx, 6
        and eax, 63
        or eax, edx
        mov dword[_ZL9con_state+60], eax
        dec ecx
        mov dword[_ZL9con_state+64], ecx
        jne cmm_LBB1_43
        jmp cmm_LBB1_49
cmm_LBB1_56:
        and dword[_ZL9con_state+64], 0
        test al, al
        jns cmm_LBB1_57
        lea ecx, [rax + 11]
        cmp cl, -51
        jb cmm_LBB1_53
        cmp al, -16
        push 4
        pop rcx
        sbb ecx, 0
        cmp al, -32
        push 2
        pop rdx
        cmovb ecx, edx
        mov dword[_ZL9con_state+68], ecx
        dec ecx
        mov edx, r14d
        shr edx, cl
        mov dword[_ZL9con_state+64], ecx
        and edx, eax
        mov dword[_ZL9con_state+60], edx
        jmp cmm_LBB1_43
cmm_LBB1_60:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB1_65
        cmp byte[_ZL9con_state+73], 0
        je cmm_LBB1_65
        mov ecx, dword[_ZL9con_state+20]
        mov eax, dword[_ZL9con_state+36]
        mov qword[rbp - 80], rax
        movsxd rax, dword[_ZL9con_state+32]
        mov qword[rbp - 72], rax
        mov edx, dword[_ZL9con_state+16]
        mov eax, dword[frame_w]
        mov dword[rbp - 60], eax
        mov eax, dword[_ZL9con_state+24]
        mov dword[rbp - 52], eax
        mov eax, dword[_ZL9con_state+28]
        mov dword[rbp - 48], eax
        movsxd rax, dword[_ZL9con_state+48]
        push 16
        pop r12
        sub r12, rax
        test edx, edx
        mov eax, 0
        cmovle edx, eax
        mov qword[rbp - 112], rdx
        test ecx, ecx
        cmovle ecx, eax
        mov qword[rbp - 88], rcx
        xor r14d, r14d
cmm_LBB1_63:
        cmp r14, qword[rbp - 88]
        je cmm_LBB1_64
        mov rax, qword[rbp - 80]
        lea r15d, [rax + r14]
        mov edi, r15d
        call _ZL8con_linei
        mov rcx, qword[rbp - 72]
        lea rax, [rax + 2*rcx]
        mov qword[rbp - 104], rax
        mov qword[rbp - 96], r14
        mov rcx, r14
        shl rcx, 4
        xor r15d, dword[rbp - 48]
        mov dword[rbp - 56], r15d
        lea rdx, [frame]
        xor r10d, r10d
cmm_LBB1_69:
        cmp r10, qword[rbp - 112]
        je cmm_LBB1_70
        mov rax, qword[rbp - 104]
        movzx eax, word[rax + 2*r10]
        movzx edi, al
        shl edi, 4
        mov esi, eax
        shr esi, 6
        and esi, 60
        lea r8, [_ZL11con_palette]
        mov r13d, dword[rsi + r8]
        shr eax, 12
        mov r9d, dword[r8 + 4*rax]
        mov rax, qword[rbp - 72]
        mov qword[rbp - 120], r10
        add eax, r10d
        xor eax, dword[rbp - 52]
        or eax, dword[rbp - 56]
        sete r10b
        xor r11d, r11d
cmm_LBB1_72:
        cmp r11, 16
        je cmm_LBB1_73
        mov eax, r11d
        or eax, ecx
        imul eax, dword[rbp - 60]
        cmp r11, r12
        setge r15b
        and r15b, r10b
        lea rax, [rdx + 4*rax]
        lea r14, [rdi + r11]
        xor esi, esi
cmm_LBB1_75:
        cmp rsi, 8
        je cmm_LBB1_76
        mov r8d, r13d
        test r15b, r15b
        jne cmm_LBB1_79
        movzx r8d, byte[rbx + r14]
        bt r8d, esi
        mov r8d, r13d
        cmovae r8d, r9d
cmm_LBB1_79:
        mov dword[rax + 4*rsi], r8d
        inc rsi
        jmp cmm_LBB1_75
cmm_LBB1_76:
        inc r11
        jmp cmm_LBB1_72
cmm_LBB1_73:
        mov r10, qword[rbp - 120]
        inc r10
        add rdx, 32
        jmp cmm_LBB1_69
cmm_LBB1_70:
        mov r14, qword[rbp - 96]
        inc r14
        jmp cmm_LBB1_63
cmm_LBB1_64:
        call cmm_present
        mov byte[_ZL9con_state+73], 0
        push 15
        pop r15
        push -1
        pop r12
cmm_LBB1_65:
        mov esi, 2073
        mov rdi, r15
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r14, rax
        mov rax, -9223372036854775792
        test r14, rax
        jne cmm_LBB1_45
        test r14, r14
        je cmm_LBB1_67
        bt r14d, 11
        jae cmm_LBB1_82
        mov byte[_ZL9con_state+73], 1
cmm_LBB1_82:
        test r14b, 8
        je cmm_LBB1_84
        push 13
        pop rdi
        push 50
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        lea eax, [rax + 2*rax]
        add eax, dword[_ZL9con_state+36]
        mov ecx, dword[_ZL9con_state+40]
        sub ecx, dword[_ZL9con_state+20]
        inc ecx
        cmp eax, ecx
        cmovl ecx, eax
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        mov dword[_ZL9con_state+36], ecx
        mov byte[_ZL9con_state+73], 1
cmm_LBB1_84:
        test r14b, 1
        je cmm_LBB1_60
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        movzx ecx, cl
        lea edx, [rcx - 128]
        cmp edx, -127
        jb cmm_LBB1_60
        movzx eax, al
        cmp ecx, 1
        push 27
        pop rdx
        cmove eax, edx
        cmp ecx, 28
        push 13
        pop rdx
        cmove eax, edx
        cmp ecx, 14
        push 8
        pop rdx
        cmove eax, edx
        shl ecx, 8
        or ecx, eax
        jmp cmm_LBB1_87
cmm_LBB1_44:
        push -1
        pop rcx
        cmp rax, -12
        je cmm_LBB1_87
cmm_LBB1_45:
        or byte[_ZL9con_state+57], 2
cmm_LBB1_67:
        push -1
        pop rax
        mov ecx, eax
cmm_LBB1_87:
        or dword[_ZL9con_state+52], -1
        test ecx, ecx
        mov eax, 0
        cmovle ecx, eax
        cmp cl, 27
        je cmm_LBB1_89
        movzx eax, cl
        cmp eax, 13
        jne cmm_LBB1_39
        jmp cmm_LBB1_89
cmm_LBB1_57:
        cmp eax, 10
        push 13
        pop rcx
        cmove eax, ecx
        mov ecx, eax
        jmp cmm_LBB1_87
cmm_LBB1_49:
        mov edi, dword[_ZL9con_state+68]
        cmp edi, 3
        sete sil
        cmp edx, 2048
        setb dl
        mov ecx, r14d
        cmp edi, 4
        je cmm_LBB1_87
        mov ecx, r14d
        and sil, dl
        jne cmm_LBB1_87
        mov ecx, 128
        xor edx, edx
cmm_LBB1_52:
        cmp rdx, 256
        je cmm_LBB1_53
        lea rsi, [_ZL11con_unicode]
        movzx esi, word[rdx + rsi]
        cmp eax, esi
        je cmm_LBB1_87
        inc ecx
        add rdx, 2
        jmp cmm_LBB1_52
cmm_LBB1_53:
        mov ecx, r14d
        jmp cmm_LBB1_87
cmm_LBB1_89:
        mov rax, qword[_ZL9con_state]
        test rax, rax
        je cmm_LBB1_91
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB1_91:
        and qword[_ZL9con_state], 0
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB1_92:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
cmm_LBB1_93:
        call _ZL11ExitProcessv
_ZL10con_printfIJjEEvPKcDpT_:
        test rdi, rdi
        je cmm_LBB2_16
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        mov rbx, rdi
        mov eax, esi
        mov qword[rbp - 128], rax
        xor r14d, r14d
        mov byte[rbp - 120], r14b
        and qword[rbp - 112], 0
        mov byte[rbp - 104], r14b
cmm_LBB2_2:
        lea r12, [cmm_L_str_6]
        mov r15, rbx
cmm_LBB2_3:
        mov al, byte[r15]
        test al, al
        je cmm_LBB2_15
        lea rbx, [r15 + 2]
        xor r13d, r13d
cmm_LBB2_5:
        test al, al
        je cmm_LBB2_8
        movzx ecx, al
        cmp ecx, 37
        je cmm_LBB2_8
        mov al, byte[r15 + r13 + 1]
        inc r13
        inc rbx
        jmp cmm_LBB2_5
cmm_LBB2_8:
        test r13, r13
        je cmm_LBB2_10
        mov rdi, r15
        mov esi, r13d
        call _ZL16con_write_stringPKcj
        mov al, byte[r15 + r13]
cmm_LBB2_10:
        test al, al
        je cmm_LBB2_15
        mov sil, byte[r15 + r13 + 1]
        cmp sil, 37
        jne cmm_LBB2_13
        mov rdi, r12
        call _ZL16con_write_asciizPKc
        add r15, r13
        add r15, 2
        jmp cmm_LBB2_3
cmm_LBB2_13:
        cmp r14d, 1
        je cmm_LBB2_14
        mov eax, r14d
        shl rax, 4
        mov rcx, qword[rbp + rax - 128]
        mov dl, byte[rbp + rax - 120]
        cmp sil, 48
        sete r9b
        shl r9b, 4
        or r9b, 32
        mov byte[rbp - 42], r9b
        xor r12d, r12d
        mov eax, esi
cmm_LBB2_18:
        lea edi, [rax - 48]
        cmp dil, 9
        ja cmm_LBB2_20
        imul eax, r12d, 10
        movzx edi, dil
        add edi, eax
        cmp r12d, 256
        cmovb r12d, edi
        mov al, byte[rbx]
        inc rbx
        jmp cmm_LBB2_18
cmm_LBB2_20:
        mov edi, 256
        cmp r12d, edi
        cmovae r12d, edi
        test al, al
        je cmm_LBB2_15
        cmp al, 99
        je cmm_LBB2_24
        movzx r8d, al
        cmp r8d, 115
        jne cmm_LBB2_25
        test dl, 1
        lea rax, [cmm_L_str_7]
        mov r13, rax
        cmovne r13, rcx
        test rcx, rcx
        cmove r13, rax
        mov rdi, r13
        call _ZL10cmm_lengthPKc
        mov r15d, eax
        mov byte[rbp - 42], 32
        mov byte[rbp - 41], 32
        jmp cmm_LBB2_37
cmm_LBB2_24:
        mov byte[rbp - 41], r9b
        mov byte[rbp - 63], cl
        lea r13, [rbp - 63]
cmm_LBB2_36:
        lea rax, [rbp - 62]
        mov r15d, eax
        sub r15d, r13d
cmm_LBB2_37:
        xor r11d, r11d
cmm_LBB2_38:
        inc r14d
        mov qword[rbp - 56], r14
        mov dword[rbp - 48], r11d
        movzx r14d, r11b
        add r14d, r15d
cmm_LBB2_39:
        cmp r12d, r14d
        jbe cmm_LBB2_41
        lea rdi, [rbp - 42]
        push 1
        pop rsi
        call _ZL16con_write_stringPKcj
        dec r12d
        jmp cmm_LBB2_39
cmm_LBB2_41:
        cmp byte[rbp - 41], 48
        sete al
        mov ecx, dword[rbp - 48]
        xor cl, 1
        or cl, al
        jne cmm_LBB2_43
        lea rdi, [cmm_L_str_8]
        call _ZL16con_write_asciizPKc
cmm_LBB2_43:
        mov rdi, r13
        mov esi, r15d
        call _ZL16con_write_stringPKcj
        mov r14, qword[rbp - 56]
        jmp cmm_LBB2_2
cmm_LBB2_25:
        lea edx, [r8 - 88]
        cmp edx, 32
        mov byte[rbp - 41], r9b
        ja cmm_LBB2_35
        mov rdi, 4831973377
        bt rdi, rdx
        jae cmm_LBB2_35
        lea edx, [rax - 88]
        test dl, -33
        push 10
        pop rdi
        push 16
        pop rdx
        cmove edi, edx
        cmp al, 105
        je cmm_LBB2_30
        cmp r8d, 100
        jne cmm_LBB2_29
cmm_LBB2_30:
        mov r11d, ecx
        shr r11d, 31
        mov edx, ecx
        neg edx
        cmovs edx, ecx
        mov ecx, edx
        jmp cmm_LBB2_31
cmm_LBB2_29:
        xor r11d, r11d
cmm_LBB2_31:
        xor r8d, r8d
        cmp al, 88
        setne r8b
        shl r8d, 5
        add r8d, 55
        xor r15d, r15d
        lea r13, [rbp - 62]
cmm_LBB2_32:
        mov eax, ecx
        xor edx, edx
        div edi
        lea r9d, [r8 + rdx]
        mov r10d, edx
        or r10b, 48
        cmp edx, 10
        movzx edx, r10b
        cmovae edx, r9d
        mov byte[r13 - 1], dl
        dec r13
        inc r15d
        cmp edi, ecx
        mov ecx, eax
        jbe cmm_LBB2_32
        cmp sil, 48
        setne al
        mov ecx, r11d
        xor cl, 1
        or cl, al
        jne cmm_LBB2_38
        lea rdi, [cmm_L_str_8]
        call _ZL16con_write_asciizPKc
        mov byte[rbp - 41], 48
        mov r11b, 1
        jmp cmm_LBB2_38
cmm_LBB2_35:
        mov byte[rbp - 63], al
        mov byte[rbp - 64], 37
        lea r13, [rbp - 64]
        jmp cmm_LBB2_36
cmm_LBB2_14:
        add r15, r13
        mov rdi, r15
        call _ZL16con_write_asciizPKc
cmm_LBB2_15:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB2_16:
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
_ZL8con_sendPKhj:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r14, rdi
        push 14
        pop r15
        push 1
        pop r12
cmm_LBB4_1:
        test ebx, ebx
        je cmm_LBB4_4
        mov ecx, ebx
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB4_3
        sub ebx, eax
        add r14, rax
        jmp cmm_LBB4_1
cmm_LBB4_3:
        or byte[_ZL9con_state+57], 2
cmm_LBB4_4:
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL13con_clear_rowi:
        push rbp
        mov rbp, rsp
        call _ZL8con_linei
        mov ecx, dword[_ZL9con_state+8]
        mov edx, dword[_ZL9con_state+56]
        shl edx, 8
        or edx, 32
        xor esi, esi
        test ecx, ecx
        cmovle ecx, esi
cmm_LBB5_1:
        cmp rcx, rsi
        je cmm_LBB5_2
        mov word[rax + 2*rsi], dx
        inc rsi
        jmp cmm_LBB5_1
cmm_LBB5_2:
        pop rbp
        ret
_ZL8con_linei:
        push rbp
        mov rbp, rsp
        mov eax, edi
        add eax, dword[_ZL9con_state+44]
        cdq
        idiv dword[_ZL9con_state+12]
        movsxd rcx, dword[_ZL9con_state+8]
        movsxd rax, edx
        imul rax, rcx
        add rax, rax
        add rax, qword[_ZL9con_state]
        pop rbp
        ret
_ZL16con_write_stringPKcj:
        test rdi, rdi
        je cmm_LBB7_6
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 264
        mov rbx, rdi
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB7_15
        mov r15d, esi
        xor r12d, r12d
        lea r14, [rbp - 304]
        lea r13, [_ZL11con_unicode]
        xor esi, esi
cmm_LBB7_3:
        cmp r15, r12
        je cmm_LBB7_4
        mov cl, byte[rbx + r12]
        test cl, cl
        js cmm_LBB7_9
        lea eax, [rsi + 1]
        jmp cmm_LBB7_12
cmm_LBB7_9:
        movzx eax, cl
        and eax, 127
        movzx ecx, word[r13 + 2*rax]
        mov ax, 192
        cmp cx, 2048
        jb cmm_LBB7_11
        movzx eax, cx
        shr eax, 12
        or al, -32
        mov edx, esi
        inc esi
        mov byte[rbp + rdx - 304], al
        mov ax, 128
cmm_LBB7_11:
        mov edx, ecx
        shr edx, 6
        and edx, 63
        movzx edi, ax
        or edi, edx
        mov edx, esi
        mov eax, esi
        inc esi
        mov byte[rbp + rdx - 304], dil
        and cl, 63
        or cl, -128
        add eax, 2
cmm_LBB7_12:
        mov edx, esi
        mov byte[rbp + rdx - 304], cl
        cmp eax, 254
        jb cmm_LBB7_14
        mov rdi, r14
        mov esi, eax
        call _ZL8con_sendPKhj
        xor eax, eax
cmm_LBB7_14:
        inc r12
        mov esi, eax
        jmp cmm_LBB7_3
cmm_LBB7_15:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB7_5
        mov eax, esi
        mov qword[rbp - 48], rax
        xor r13d, r13d
        lea r12, [cmm_L_str_9]
        push 1
        pop r15
cmm_LBB7_17:
        cmp r13, qword[rbp - 48]
        je cmm_LBB7_5
        movzx eax, byte[rbx + r13]
        mov r14d, dword[_ZL9con_state+56]
        bt r14d, 8
        jb cmm_LBB7_34
        cmp eax, 8
        je cmm_LBB7_25
        cmp eax, 9
        je cmm_LBB7_31
        cmp eax, 10
        je cmm_LBB7_24
        cmp eax, 13
        jne cmm_LBB7_34
        and dword[_ZL9con_state+24], 0
        jmp cmm_LBB7_36
cmm_LBB7_34:
        shl r14d, 8
        or r14d, eax
        mov r12d, dword[_ZL9con_state+28]
        mov edi, r12d
        call _ZL8con_linei
        movsxd rcx, dword[_ZL9con_state+24]
        mov word[rax + 2*rcx], r14w
        lea eax, [rcx + 1]
        mov dword[_ZL9con_state+24], eax
        cmp eax, dword[_ZL9con_state+8]
        jne cmm_LBB7_36
        and dword[_ZL9con_state+24], 0
        inc r12d
        mov dword[_ZL9con_state+28], r12d
        jmp cmm_LBB7_36
cmm_LBB7_31:
        mov r14d, dword[_ZL9con_state+24]
        or r14d, -8
cmm_LBB7_32:
        test r14d, r14d
        je cmm_LBB7_37
        mov rdi, r12
        mov esi, r15d
        call _ZL16con_write_stringPKcj
        inc r14d
        jmp cmm_LBB7_32
cmm_LBB7_24:
        and dword[_ZL9con_state+24], 0
        inc dword[_ZL9con_state+28]
        jmp cmm_LBB7_36
cmm_LBB7_25:
        mov r12d, dword[_ZL9con_state+24]
        test r12d, r12d
        je cmm_LBB7_27
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        mov edi, dword[_ZL9con_state+28]
        jmp cmm_LBB7_30
cmm_LBB7_27:
        mov edi, dword[_ZL9con_state+28]
        test edi, edi
        je cmm_LBB7_28
        mov r12d, dword[_ZL9con_state+8]
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        dec edi
        mov dword[_ZL9con_state+28], edi
        jmp cmm_LBB7_30
cmm_LBB7_28:
        xor r12d, r12d
        xor edi, edi
cmm_LBB7_30:
        shl r14d, 8
        or r14d, 32
        call _ZL8con_linei
        movsxd rcx, r12d
        mov word[rax + 2*rcx], r14w
cmm_LBB7_36:
        call _ZL10con_followv
        lea r12, [cmm_L_str_9]
cmm_LBB7_37:
        inc r13
        jmp cmm_LBB7_17
cmm_LBB7_4:
        lea rdi, [rbp - 304]
        call _ZL8con_sendPKhj
cmm_LBB7_5:
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB7_6:
        ret
_ZL16con_write_asciizPKc:
        test rdi, rdi
        je cmm_LBB8_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZL10cmm_lengthPKc
        mov rdi, rbx
        mov esi, eax
        add rsp, 8
        pop rbx
        pop rbp
        jmp _ZL16con_write_stringPKcj
cmm_LBB8_1:
        ret
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB9_1
        push -1
        pop rax
cmm_LBB9_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB9_3
        jmp cmm_LBB9_4
cmm_LBB9_1:
        xor eax, eax
cmm_LBB9_4:
        pop rbp
        ret
_ZL10con_followv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[_ZL9con_state+28]
        mov ebx, dword[_ZL9con_state+12]
        cmp eax, ebx
        jl cmm_LBB10_2
        mov eax, dword[_ZL9con_state+44]
        inc eax
        cdq
        idiv ebx
        mov dword[_ZL9con_state+44], edx
        dec ebx
        mov dword[_ZL9con_state+28], ebx
        mov edi, ebx
        call _ZL13con_clear_rowi
        mov eax, ebx
cmm_LBB10_2:
        cmp eax, dword[_ZL9con_state+40]
        jle cmm_LBB10_4
        mov dword[_ZL9con_state+40], eax
cmm_LBB10_4:
        mov ecx, dword[_ZL9con_state+36]
        cmp eax, ecx
        jge cmm_LBB10_6
        mov dword[_ZL9con_state+36], eax
        mov ecx, eax
cmm_LBB10_6:
        mov edx, dword[_ZL9con_state+20]
        add ecx, edx
        cmp eax, ecx
        jl cmm_LBB10_8
        sub eax, edx
        inc eax
        mov dword[_ZL9con_state+36], eax
cmm_LBB10_8:
        mov eax, dword[_ZL9con_state+24]
        mov ecx, dword[_ZL9con_state+32]
        cmp eax, ecx
        jge cmm_LBB10_10
        mov dword[_ZL9con_state+32], eax
        mov ecx, eax
cmm_LBB10_10:
        mov edx, dword[_ZL9con_state+16]
        add ecx, edx
        cmp eax, ecx
        jl cmm_LBB10_12
        sub eax, edx
        inc eax
        mov dword[_ZL9con_state+32], eax
cmm_LBB10_12:
        mov byte[_ZL9con_state+73], 1
        add rsp, 8
        pop rbx
        pop rbp
        ret
cmm_L_str:
        db 65,82,77,32,105,110,115,116,114,117,99,116,105,111,110,32,100,101,109,111,0
cmm_L_str_1:
        db 76,68,82,66,32,82,49,44,32,91,80,67,44,32,35,45,52,93,32,32,32,82,49,32,61,32,37,117,13,10,0
cmm_L__const_cmm_entry_shift:
        db 1,0,160,227,2,80,160,227,16,37,160,225
cmm_L_str_2:
        db 77,79,86,32,82,50,44,32,82,48,44,32,76,83,76,32,82,53,32,32,32,82,50,32,61,32,37,117,13,10,0
cmm_L_str_4:
        db 12,0
cmm_L_str_5:
        db 27,91,48,109,0
        align 16
_ZL11con_unicode:
        dw 1040
        dw 1041
        dw 1042
        dw 1043
        dw 1044
        dw 1045
        dw 1046
        dw 1047
        dw 1048
        dw 1049
        dw 1050
        dw 1051
        dw 1052
        dw 1053
        dw 1054
        dw 1055
        dw 1056
        dw 1057
        dw 1058
        dw 1059
        dw 1060
        dw 1061
        dw 1062
        dw 1063
        dw 1064
        dw 1065
        dw 1066
        dw 1067
        dw 1068
        dw 1069
        dw 1070
        dw 1071
        dw 1072
        dw 1073
        dw 1074
        dw 1075
        dw 1076
        dw 1077
        dw 1078
        dw 1079
        dw 1080
        dw 1081
        dw 1082
        dw 1083
        dw 1084
        dw 1085
        dw 1086
        dw 1087
        dw 9617
        dw 9618
        dw 9619
        dw 9474
        dw 9508
        dw 9569
        dw 9570
        dw 9558
        dw 9557
        dw 9571
        dw 9553
        dw 9559
        dw 9565
        dw 9564
        dw 9563
        dw 9488
        dw 9492
        dw 9524
        dw 9516
        dw 9500
        dw 9472
        dw 9532
        dw 9566
        dw 9567
        dw 9562
        dw 9556
        dw 9577
        dw 9574
        dw 9568
        dw 9552
        dw 9580
        dw 9575
        dw 9576
        dw 9572
        dw 9573
        dw 9561
        dw 9560
        dw 9554
        dw 9555
        dw 9579
        dw 9578
        dw 9496
        dw 9484
        dw 9608
        dw 9604
        dw 9612
        dw 9616
        dw 9600
        dw 1088
        dw 1089
        dw 1090
        dw 1091
        dw 1092
        dw 1093
        dw 1094
        dw 1095
        dw 1096
        dw 1097
        dw 1098
        dw 1099
        dw 1100
        dw 1101
        dw 1102
        dw 1103
        dw 1025
        dw 1105
        dw 1028
        dw 1108
        dw 1031
        dw 1111
        dw 1038
        dw 1118
        dw 176
        dw 8729
        dw 183
        dw 8730
        dw 8470
        dw 164
        dw 9632
        dw 160
        align 16
_ZL11con_palette:
        dd 0
        dd 128
        dd 32768
        dd 32896
        dd 8388608
        dd 8388736
        dd 8421376
        dd 12632256
        dd 8421504
        dd 255
        dd 65280
        dd 65535
        dd 16711680
        dd 16711935
        dd 16776960
        dd 16777215
cmm_L_str_6:
        db 37,0
cmm_L_str_7:
        db 40,110,117,108,108,41,0
cmm_L_str_8:
        db 45,0
cmm_L_str_9:
        db 32,0
align 16
cmm_initial:
        test_bytecode = cmm_rw + ($ - cmm_initial)
        db 4,16,95,229,123,0,0,0
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 16
reg:
        rb 64
        align 8
_ZL9con_state:
        rb 80
        align 16
_ZL8cmm_bins:
        rb 184
        align 8
_ZZL16cmm_try_allocatemE4used:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE6mapped:
        rb 8
        align 8
_ZZL16cmm_try_allocatemE4base:
        rb 8
        align 4
_ZL8cmm_left:
        rb 1
        align 4
_ZL7cmm_top:
        rb 1
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
