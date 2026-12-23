; Generated native x86-64 assembly.
sdk_load:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        cmp qword[_ZL9con_state], 0
        jne cmm_LBB0_33
        cmp byte[_ZL9con_state+72], 0
        jne cmm_LBB0_33
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov rax, qword[_ZL9con_state]
        test rax, rax
        je cmm_LBB0_4
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB0_4:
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
        je cmm_LBB0_33
        mov rax, 107374182480
        mov qword[_ZL9con_state+16], rax
        mov rax, 1288490188880
        mov qword[_ZL9con_state+8], rax
        mov rax, qword[_ZL8cmm_bins+96]
        test rax, rax
        je cmm_LBB0_7
        mov rcx, qword[rax]
        mov qword[_ZL8cmm_bins+96], rcx
        mov ebx, 640
        mov r14d, 400
        jmp cmm_LBB0_12
cmm_LBB0_7:
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        lea rbx, [rdx + 65552]
        cmp rbx, qword[_ZZL16cmm_try_allocatemE6mapped]
        jbe cmm_LBB0_8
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
        js cmm_LBB0_34
        mov qword[_ZZL16cmm_try_allocatemE4base], rax
        mov rdx, qword[_ZZL16cmm_try_allocatemE4used]
        jmp cmm_LBB0_11
cmm_LBB0_8:
        mov rax, qword[_ZZL16cmm_try_allocatemE4base]
cmm_LBB0_11:
        add rax, rdx
        add rax, 16
        mov dword[rax - 16], 12
        mov qword[_ZZL16cmm_try_allocatemE4used], rbx
        mov ebx, dword[_ZL9con_state+16]
        mov r14d, dword[_ZL9con_state+20]
        shl ebx, 3
        shl r14d, 4
cmm_LBB0_12:
        mov qword[_ZL9con_state], rax
        mov eax, -65536
        lea ecx, [r14 + rax]
        cmp ecx, -65535
        jb cmm_LBB0_35
        add eax, ebx
        cmp eax, -65535
        jb cmm_LBB0_35
        mov eax, ebx
        mov edx, r14d
        mov rcx, rax
        imul rcx, rdx
        cmp rcx, 480000
        ja cmm_LBB0_35
        mov esi, dword[cmm_frame_pixels]
        cmp rcx, rsi
        ja cmm_LBB0_35
        cmp dword[frame_w], ebx
        jne cmm_LBB0_20
        cmp dword[frame_h], r14d
        jne cmm_LBB0_20
        cmp byte[_ZL8cmm_left], 1
        jne cmm_LBB0_20
        cmp byte[_ZL7cmm_top], 0
        jne cmm_LBB0_22
cmm_LBB0_20:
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
        js cmm_LBB0_35
        mov al, 1
        mov byte[_ZL8cmm_left], al
        mov byte[_ZL7cmm_top], al
        mov dword[frame_w], ebx
        mov dword[frame_h], r14d
cmm_LBB0_22:
        lea rdx, [cmm_L_str]
        xor r15d, r15d
        push 13
        pop rdi
        push 35
        pop rsi
        push 5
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
cmm_LBB0_23:
        cmp esi, eax
        je cmm_LBB0_28
        mov rdi, rbx
        mov r8d, r15d
cmm_LBB0_25:
        sub rdi, 1
        jb cmm_LBB0_26
        mov r9d, r8d
        and dword[rdx + 4*r9], 0
        inc r8d
        jmp cmm_LBB0_25
cmm_LBB0_26:
        inc esi
        add r15d, ecx
        jmp cmm_LBB0_23
cmm_LBB0_28:
        and qword[_ZL9con_state+32], 0
        and qword[_ZL9con_state+40], 0
        and qword[_ZL9con_state+24], 0
        cmp byte[_ZL9con_state+72], 1
        jne cmm_LBB0_29
        lea rdi, [cmm_L_str_2]
        push 1
        pop rsi
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        jmp _ZL8con_sendPKhj
cmm_LBB0_29:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB0_33
        mov r14d, dword[_ZL9con_state+12]
        xor ebx, ebx
        test r14d, r14d
        cmovle r14d, ebx
cmm_LBB0_31:
        cmp r14d, ebx
        je cmm_LBB0_32
        mov edi, ebx
        call _ZL13con_clear_rowi
        inc ebx
        jmp cmm_LBB0_31
cmm_LBB0_32:
        mov byte[_ZL9con_state+73], 1
cmm_LBB0_33:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB0_34:
        mov rax, qword[_ZZL16cmm_try_allocatemE4used]
        mov qword[_ZZL16cmm_try_allocatemE6mapped], rax
cmm_LBB0_35:
        call _ZL11ExitProcessv
sdk_write:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        call sdk_load
        mov rdi, rbx
        call _ZL10cmm_lengthPKc
        mov r14d, eax
        mov rdi, rbx
        mov esi, eax
        call _ZL16con_write_stringPKcj
        mov cl, byte[_ZL9con_state+57]
        and cl, 2
        xor eax, eax
        neg cl
        sbb eax, eax
        or eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
_ZL10cmm_lengthPKc:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je cmm_LBB2_1
        push -1
        pop rax
cmm_LBB2_3:
        inc eax
        cmp byte[rdi + rax], 0
        jne cmm_LBB2_3
        jmp cmm_LBB2_4
cmm_LBB2_1:
        xor eax, eax
cmm_LBB2_4:
        pop rbp
        ret
_ZL16con_write_stringPKcj:
        test rdi, rdi
        je cmm_LBB3_6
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
        jne cmm_LBB3_15
        mov r15d, esi
        xor r12d, r12d
        lea r14, [rbp - 304]
        lea r13, [_ZL11con_unicode]
        xor esi, esi
cmm_LBB3_3:
        cmp r15, r12
        je cmm_LBB3_4
        mov cl, byte[rbx + r12]
        test cl, cl
        js cmm_LBB3_9
        lea eax, [rsi + 1]
        jmp cmm_LBB3_12
cmm_LBB3_9:
        movzx eax, cl
        and eax, 127
        movzx ecx, word[r13 + 2*rax]
        mov ax, 192
        cmp cx, 2048
        jb cmm_LBB3_11
        movzx eax, cx
        shr eax, 12
        or al, -32
        mov edx, esi
        inc esi
        mov byte[rbp + rdx - 304], al
        mov ax, 128
cmm_LBB3_11:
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
cmm_LBB3_12:
        mov edx, esi
        mov byte[rbp + rdx - 304], cl
        cmp eax, 254
        jb cmm_LBB3_14
        mov rdi, r14
        mov esi, eax
        call _ZL8con_sendPKhj
        xor eax, eax
cmm_LBB3_14:
        inc r12
        mov esi, eax
        jmp cmm_LBB3_3
cmm_LBB3_15:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB3_5
        mov eax, esi
        mov qword[rbp - 48], rax
        xor r13d, r13d
        lea r12, [cmm_L_str_3]
        push 1
        pop r15
cmm_LBB3_17:
        cmp r13, qword[rbp - 48]
        je cmm_LBB3_5
        movzx eax, byte[rbx + r13]
        mov r14d, dword[_ZL9con_state+56]
        bt r14d, 8
        jb cmm_LBB3_34
        cmp eax, 8
        je cmm_LBB3_25
        cmp eax, 9
        je cmm_LBB3_31
        cmp eax, 10
        je cmm_LBB3_24
        cmp eax, 13
        jne cmm_LBB3_34
        and dword[_ZL9con_state+24], 0
        jmp cmm_LBB3_36
cmm_LBB3_34:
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
        jne cmm_LBB3_36
        and dword[_ZL9con_state+24], 0
        inc r12d
        mov dword[_ZL9con_state+28], r12d
        jmp cmm_LBB3_36
cmm_LBB3_31:
        mov r14d, dword[_ZL9con_state+24]
        or r14d, -8
cmm_LBB3_32:
        test r14d, r14d
        je cmm_LBB3_37
        mov rdi, r12
        mov esi, r15d
        call _ZL16con_write_stringPKcj
        inc r14d
        jmp cmm_LBB3_32
cmm_LBB3_24:
        and dword[_ZL9con_state+24], 0
        inc dword[_ZL9con_state+28]
        jmp cmm_LBB3_36
cmm_LBB3_25:
        mov r12d, dword[_ZL9con_state+24]
        test r12d, r12d
        je cmm_LBB3_27
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        mov edi, dword[_ZL9con_state+28]
        jmp cmm_LBB3_30
cmm_LBB3_27:
        mov edi, dword[_ZL9con_state+28]
        test edi, edi
        je cmm_LBB3_28
        mov r12d, dword[_ZL9con_state+8]
        dec r12d
        mov dword[_ZL9con_state+24], r12d
        dec edi
        mov dword[_ZL9con_state+28], edi
        jmp cmm_LBB3_30
cmm_LBB3_28:
        xor r12d, r12d
        xor edi, edi
cmm_LBB3_30:
        shl r14d, 8
        or r14d, 32
        call _ZL8con_linei
        movsxd rcx, r12d
        mov word[rax + 2*rcx], r14w
cmm_LBB3_36:
        call _ZL10con_followv
        lea r12, [cmm_L_str_3]
cmm_LBB3_37:
        inc r13
        jmp cmm_LBB3_17
cmm_LBB3_4:
        lea rdi, [rbp - 304]
        call _ZL8con_sendPKhj
cmm_LBB3_5:
        add rsp, 264
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB3_6:
        ret
sdk_key:
        push rbp
        mov rbp, rsp
        call _ZL10con_getch2v
        test eax, eax
        sete dl
        mov ecx, eax
        and ecx, 255
        setne sil
        or sil, dl
        jne cmm_LBB4_2
        shr eax, 8
        mov dword[_ZL9con_state+52], eax
cmm_LBB4_2:
        mov eax, ecx
        pop rbp
        ret
sdk_title:
        test rdi, rdi
        je cmm_LBB5_2
        cmp byte[_ZL9con_state+72], 0
        jne cmm_LBB5_2
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call _ZL10cmm_lengthPKc
        mov ecx, eax
        push 13
        pop rdi
        push 35
        pop rsi
        mov rdx, rbx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp cmm_call
cmm_LBB5_2:
        ret
cmm_entry:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call sdk_main
        mov ebx, eax
        cmp byte[_ZL9con_state+72], 0
        jne cmm_LBB6_9
        cmp qword[_ZL9con_state], 0
        je cmm_LBB6_8
        and dword[_ZL9con_state+48], 0
        mov byte[_ZL9con_state+73], 1
cmm_LBB6_3:
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB6_6
        call _ZL10con_getch2v
        cmp al, 27
        je cmm_LBB6_6
        movzx eax, al
        cmp eax, 13
        jne cmm_LBB6_3
cmm_LBB6_6:
        mov rax, qword[_ZL9con_state]
        test rax, rax
        je cmm_LBB6_8
        mov ecx, dword[rax - 16]
        lea rdx, [_ZL8cmm_bins]
        mov rsi, qword[rdx + 8*rcx]
        mov qword[rax], rsi
        mov qword[rdx + 8*rcx], rax
cmm_LBB6_8:
        and qword[_ZL9con_state], 0
cmm_LBB6_9:
        movsxd rsi, ebx
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        add rsp, 8
        pop rbx
        pop rbp
        jmp cmm_call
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
cmm_LBB8_1:
        test ebx, ebx
        je cmm_LBB8_4
        mov ecx, ebx
        mov rdi, r15
        mov rsi, r12
        mov rdx, r14
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jle cmm_LBB8_3
        sub ebx, eax
        add r14, rax
        jmp cmm_LBB8_1
cmm_LBB8_3:
        or byte[_ZL9con_state+57], 2
cmm_LBB8_4:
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
cmm_LBB9_1:
        cmp rcx, rsi
        je cmm_LBB9_2
        mov word[rax + 2*rsi], dx
        inc rsi
        jmp cmm_LBB9_1
cmm_LBB9_2:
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
_ZL10con_followv:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov eax, dword[_ZL9con_state+28]
        mov ebx, dword[_ZL9con_state+12]
        cmp eax, ebx
        jl cmm_LBB11_2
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
cmm_LBB11_2:
        cmp eax, dword[_ZL9con_state+40]
        jle cmm_LBB11_4
        mov dword[_ZL9con_state+40], eax
cmm_LBB11_4:
        mov ecx, dword[_ZL9con_state+36]
        cmp eax, ecx
        jge cmm_LBB11_6
        mov dword[_ZL9con_state+36], eax
        mov ecx, eax
cmm_LBB11_6:
        mov edx, dword[_ZL9con_state+20]
        add ecx, edx
        cmp eax, ecx
        jl cmm_LBB11_8
        sub eax, edx
        inc eax
        mov dword[_ZL9con_state+36], eax
cmm_LBB11_8:
        mov eax, dword[_ZL9con_state+24]
        mov ecx, dword[_ZL9con_state+32]
        cmp eax, ecx
        jge cmm_LBB11_10
        mov dword[_ZL9con_state+32], eax
        mov ecx, eax
cmm_LBB11_10:
        mov edx, dword[_ZL9con_state+16]
        add ecx, edx
        cmp eax, ecx
        jl cmm_LBB11_12
        sub eax, edx
        inc eax
        mov dword[_ZL9con_state+32], eax
cmm_LBB11_12:
        mov byte[_ZL9con_state+73], 1
        add rsp, 8
        pop rbx
        pop rbp
        ret
_ZL10con_getch2v:
        mov edi, dword[_ZL9con_state+52]
        test edi, edi
        jns cmm_LBB12_43
        push -1
        pop rdi
        test byte[_ZL9con_state+57], 2
        jne cmm_LBB12_43
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 88
        cmp byte[_ZL9con_state+72], 0
        je cmm_LBB12_11
        push 14
        pop rbx
        lea r14, [rbp - 41]
        push 1
        pop r15
        push 4
        pop r13
        push 2
        pop r12
cmm_LBB12_4:
        mov rdi, rbx
        xor esi, esi
        mov rdx, r14
        mov rcx, r15
        xor r8d, r8d
        call cmm_call
        cmp rax, 1
        jne cmm_LBB12_38
        mov ecx, dword[_ZL9con_state+64]
        movzx eax, byte[rbp - 41]
        test ecx, ecx
        je cmm_LBB12_8
        mov edx, eax
        and edx, -64
        cmp edx, 128
        jne cmm_LBB12_8
        mov edx, dword[_ZL9con_state+60]
        shl edx, 6
        and eax, 63
        or eax, edx
        mov dword[_ZL9con_state+60], eax
        dec ecx
        mov dword[_ZL9con_state+64], ecx
        jne cmm_LBB12_4
        jmp cmm_LBB12_45
cmm_LBB12_8:
        and dword[_ZL9con_state+64], 0
        test al, al
        jns cmm_LBB12_44
        lea ecx, [rax + 11]
        cmp cl, -51
        jb cmm_LBB12_51
        cmp al, -16
        mov ecx, r13d
        sbb ecx, 0
        cmp al, -32
        cmovb ecx, r12d
        mov dword[_ZL9con_state+68], ecx
        dec ecx
        push 63
        pop rdx
        shr edx, cl
        mov dword[_ZL9con_state+64], ecx
        and edx, eax
        mov dword[_ZL9con_state+60], edx
        jmp cmm_LBB12_4
cmm_LBB12_11:
        lea r15, [cmm_font8]
        push 15
        pop rbx
cmm_LBB12_12:
        cmp qword[_ZL9con_state], 0
        je cmm_LBB12_29
        cmp byte[_ZL9con_state+73], 0
        je cmm_LBB12_29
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
        pop rbx
        sub rbx, rax
        test edx, edx
        mov eax, 0
        cmovle edx, eax
        mov qword[rbp - 112], rdx
        test ecx, ecx
        cmovle ecx, eax
        mov qword[rbp - 88], rcx
        xor r14d, r14d
cmm_LBB12_15:
        cmp r14, qword[rbp - 88]
        je cmm_LBB12_28
        mov rax, qword[rbp - 80]
        lea r12d, [rax + r14]
        mov edi, r12d
        call _ZL8con_linei
        mov rcx, qword[rbp - 72]
        lea rax, [rax + 2*rcx]
        mov qword[rbp - 104], rax
        mov qword[rbp - 96], r14
        mov rcx, r14
        shl rcx, 4
        xor r12d, dword[rbp - 48]
        mov dword[rbp - 56], r12d
        lea rdx, [frame]
        xor r10d, r10d
cmm_LBB12_17:
        cmp r10, qword[rbp - 112]
        je cmm_LBB12_27
        mov rax, qword[rbp - 104]
        movzx eax, word[rax + 2*r10]
        movzx edi, al
        shl edi, 4
        mov esi, eax
        shr esi, 6
        and esi, 60
        lea r8, [_ZL11con_palette]
        mov r14d, dword[rsi + r8]
        shr eax, 12
        mov r9d, dword[r8 + 4*rax]
        mov rax, qword[rbp - 72]
        mov qword[rbp - 120], r10
        add eax, r10d
        xor eax, dword[rbp - 52]
        or eax, dword[rbp - 56]
        sete r10b
        xor r11d, r11d
cmm_LBB12_19:
        cmp r11, 16
        je cmm_LBB12_26
        mov eax, r11d
        or eax, ecx
        imul eax, dword[rbp - 60]
        cmp r11, rbx
        setge r12b
        and r12b, r10b
        lea rax, [rdx + 4*rax]
        lea r13, [rdi + r11]
        xor esi, esi
cmm_LBB12_21:
        cmp rsi, 8
        je cmm_LBB12_25
        mov r8d, r14d
        test r12b, r12b
        jne cmm_LBB12_24
        movzx r8d, byte[r15 + r13]
        bt r8d, esi
        mov r8d, r14d
        cmovae r8d, r9d
cmm_LBB12_24:
        mov dword[rax + 4*rsi], r8d
        inc rsi
        jmp cmm_LBB12_21
cmm_LBB12_25:
        inc r11
        jmp cmm_LBB12_19
cmm_LBB12_26:
        mov r10, qword[rbp - 120]
        inc r10
        add rdx, 32
        jmp cmm_LBB12_17
cmm_LBB12_27:
        mov r14, qword[rbp - 96]
        inc r14
        jmp cmm_LBB12_15
cmm_LBB12_28:
        call cmm_present
        mov byte[_ZL9con_state+73], 0
        push 15
        pop rbx
cmm_LBB12_29:
        mov esi, 2073
        mov rdi, rbx
        push -1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r13, rax
        mov rax, -9223372036854775792
        test r13, rax
        jne cmm_LBB12_39
        test r13, r13
        je cmm_LBB12_40
        bt r13d, 11
        jae cmm_LBB12_33
        mov byte[_ZL9con_state+73], 1
cmm_LBB12_33:
        test r13b, 8
        je cmm_LBB12_35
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
cmm_LBB12_35:
        test r13b, 1
        je cmm_LBB12_12
        call cmm_box_event
        mov rcx, rax
        shr rcx, 32
        movzx ecx, cl
        lea edx, [rcx - 128]
        cmp edx, -127
        jb cmm_LBB12_12
        movzx eax, al
        cmp ecx, 1
        push 27
        pop rdx
        cmovne edx, eax
        cmp ecx, 28
        push 13
        pop rax
        cmovne eax, edx
        cmp ecx, 14
        push 8
        pop rdx
        cmovne edx, eax
        shl ecx, 8
        or ecx, edx
        mov edi, ecx
        jmp cmm_LBB12_42
cmm_LBB12_38:
        cmp rax, -12
        je cmm_LBB12_40
cmm_LBB12_39:
        or byte[_ZL9con_state+57], 2
cmm_LBB12_40:
        push -1
cmm_LBB12_41:
        pop rdi
cmm_LBB12_42:
        add rsp, 88
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
cmm_LBB12_43:
        or dword[_ZL9con_state+52], -1
        xor eax, eax
        test edi, edi
        cmovg eax, edi
        ret
cmm_LBB12_44:
        cmp eax, 10
        push 13
        pop rdi
        cmovne edi, eax
        jmp cmm_LBB12_42
cmm_LBB12_45:
        mov esi, dword[_ZL9con_state+68]
        cmp esi, 3
        sete cl
        cmp edx, 2048
        setb dl
        cmp esi, 4
        je cmm_LBB12_51
        and cl, dl
        jne cmm_LBB12_51
        mov edi, 128
        xor ecx, ecx
        lea rdx, [_ZL11con_unicode]
cmm_LBB12_48:
        cmp rcx, 256
        je cmm_LBB12_51
        movzx esi, word[rcx + rdx]
        cmp eax, esi
        je cmm_LBB12_42
        inc edi
        add rcx, 2
        jmp cmm_LBB12_48
cmm_LBB12_51:
        push 63
        jmp cmm_LBB12_41
cmm_L_str:
        db 72,101,108,108,111,0
cmm_L_str_2:
        db 12,0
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
cmm_L_str_3:
        db 32,0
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
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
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
