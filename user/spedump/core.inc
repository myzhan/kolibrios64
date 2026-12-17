; Generated native x86-64 assembly.
spe_show_path:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        lea rdi, [spe_L_str]
        call text
        mov rdi, rbx
        call string_length
        mov rdi, rbx
        mov rsi, rax
        call display_name
        lea rdi, [spe_L_str_1]
        add rsp, 8
        pop rbx
        pop rbp
        jmp text
text:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call string_length
        mov rdi, rbx
        mov rsi, rax
        add rsp, 8
        pop rbx
        pop rbp
        jmp spe_write
display_name:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov rbx, rsi
        mov r14, rdi
        lea r15, [rbp - 112]
        push 63
        pop r13
spe_LBB2_1:
        test rbx, rbx
        je spe_LBB2_8
        cmp rbx, 64
        push 64
        pop r12
        cmovb r12, rbx
        xor eax, eax
spe_LBB2_3:
        cmp r12, rax
        je spe_LBB2_4
        movzx ecx, byte[r14 + rax]
        lea edx, [rcx - 32]
        cmp dl, 95
        jb spe_LBB2_7
        mov ecx, r13d
spe_LBB2_7:
        mov byte[rbp + rax - 112], cl
        inc rax
        jmp spe_LBB2_3
spe_LBB2_4:
        mov rdi, r15
        mov rsi, r12
        call spe_write
        add r14, r12
        sub rbx, r12
        jmp spe_LBB2_1
spe_LBB2_8:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
string_length:
        push rbp
        mov rbp, rsp
        push -1
        pop rax
spe_LBB3_1:
        cmp byte[rdi + rax + 1], 0
        lea rax, [rax + 1]
        jne spe_LBB3_1
        pop rbp
        ret
spe_dump:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        push 1
        pop rax
        mov dword[rbp - 56], eax
        cmp rsi, 36
        jb spe_LBB4_46
        mov r15, rsi
        mov r14, rdi
        call spe_word
        cmp eax, 17667
        jne spe_LBB4_46
        movzx r12d, byte[r14 + 33]
        lea rdi, [r14 + 34]
        call spe_word
        mov ebx, eax
        lea rdi, [r14 + 28]
        call spe_dword
        mov ecx, eax
        cmp r15, rcx
        jb spe_LBB4_46
        mov edx, ebx
        mov qword[rbp - 48], rdx
        imul rdx, rdx, 28
        lea rdx, [rdx + 8*r12]
        add rdx, 36
        cmp rdx, rcx
        ja spe_LBB4_46
        lea r13, [8*r12 + 36]
        mov qword[rbp - 96], r14
        mov qword[rbp - 64], r14
        add r13, r14
        mov qword[rbp - 88], r13
        mov dword[rbp - 80], eax
        mov dword[rbp - 76], ebx
        mov qword[rbp - 104], r12
        mov dword[rbp - 72], r12d
        xor r12d, r12d
spe_LBB4_5:
        cmp r12, qword[rbp - 48]
        je spe_LBB4_11
        imul r14d, r12d, 28
        lea rdi, [r14 + r13]
        add rdi, 16
        call spe_dword
        mov ebx, eax
        lea rdi, [r14 + r13]
        add rdi, 20
        call spe_dword
        test ebx, ebx
        je spe_LBB4_9
        mov ecx, eax
        mov rax, r15
        sub rax, rcx
        jb spe_LBB4_10
        mov ecx, ebx
        cmp rax, rcx
        jb spe_LBB4_10
spe_LBB4_9:
        inc r12
        jmp spe_LBB4_5
spe_LBB4_10:
        cmp r12, qword[rbp - 48]
        jb spe_LBB4_46
spe_LBB4_11:
        lea rdi, [spe_L_str_2]
        call text
        lea rsi, [header_fields]
        push 15
        pop rdx
        mov rdi, qword[rbp - 64]
        call fields
        xor ebx, ebx
        xor r14d, r14d
spe_LBB4_12:
        cmp r14, qword[rbp - 48]
        je spe_LBB4_13
        lea eax, [4*rbx]
        add rax, r13
        imul r15d, r14d, 28
        add r15, r13
        xor r12d, r12d
spe_LBB4_28:
        cmp r12, 8
        je spe_LBB4_31
        cmp byte[rax + r12], 0
        je spe_LBB4_31
        inc r12
        jmp spe_LBB4_28
spe_LBB4_31:
        lea rdi, [spe_L_str_3]
        call text
        inc r14
        mov edi, r14d
        call hex
        lea rdi, [spe_L_str_4]
        call text
        mov rdi, r15
        mov rsi, r12
        call display_name
        lea rdi, [spe_L_str_5]
        call text
        mov rdi, r15
        lea rsi, [section_fields]
        push 5
        pop rdx
        call fields
        add ebx, 7
        jmp spe_LBB4_12
spe_LBB4_13:
        mov rcx, qword[rbp - 104]
        cmp ecx, 2
        push 2
        pop rax
        cmovb eax, ecx
        mov qword[rbp - 56], rax
        add qword[rbp - 64], 36
        xor eax, eax
spe_LBB4_14:
        mov qword[rbp - 48], rax
        cmp rax, qword[rbp - 56]
        je spe_LBB4_45
        mov rax, qword[rbp - 64]
        mov rcx, qword[rbp - 48]
        lea rbx, [rax + 8*rcx]
        mov rdi, rbx
        call spe_dword
        test eax, eax
        je spe_LBB4_26
        lea rdi, [rbp - 96]
        mov esi, eax
        call rva_span
        mov r12, rax
        mov r15, rdx
        add rbx, 4
        mov rdi, rbx
        call spe_dword
        mov r14d, eax
        cmp r15, r14
        cmovb r14, r15
        test eax, eax
        cmove r14, r15
        cmp qword[rbp - 48], 0
        je spe_LBB4_32
        cmp r14, 40
        jb spe_LBB4_45
        lea rdi, [spe_L_str_30]
        call text
        lea rdi, [spe_L_str_31]
        call text
        lea rdi, [r12 + 12]
        call spe_dword
        lea rdi, [rbp - 96]
        mov esi, eax
        xor edx, edx
        call image_name
        test eax, eax
        je spe_LBB4_45
        mov rdi, r12
        lea rsi, [export_fields]
        push 10
        pop rdx
        call fields
        lea rdi, [r12 + 24]
        call spe_dword
        test eax, eax
        je spe_LBB4_26
        mov r15d, eax
        add r12, 32
        mov rdi, r12
        call spe_dword
        mov r12d, eax
        lea rdi, [rbp - 96]
        mov esi, eax
        call rva_span
        test r12d, r12d
        je spe_LBB4_45
        shr rdx, 2
        mov r14d, r15d
        cmp rdx, r14
        jb spe_LBB4_45
        mov rbx, rax
        push 1
        pop r15
spe_LBB4_23:
        lea rax, [r14 + r15]
        cmp rax, 1
        je spe_LBB4_26
        lea rdi, [spe_L_str_32]
        call text
        mov rdi, rbx
        call spe_dword
        lea rdi, [rbp - 96]
        mov esi, eax
        xor edx, edx
        call image_name
        dec r15
        add rbx, 4
        test eax, eax
        jne spe_LBB4_23
        neg r15
        cmp r15, r14
        jb spe_LBB4_45
spe_LBB4_26:
        mov rax, qword[rbp - 48]
        inc rax
        jmp spe_LBB4_14
spe_LBB4_32:
        lea rdi, [spe_L_str_43]
        call text
spe_LBB4_33:
        cmp r14, 20
        jb spe_LBB4_45
        lea rdi, [r12 + 12]
        call spe_dword
        test eax, eax
        je spe_LBB4_26
        mov r13d, eax
        mov rdi, r12
        call spe_dword
        mov ebx, eax
        lea rdi, [r12 + 16]
        call spe_dword
        mov r15d, eax
        lea rdi, [spe_L_str_44]
        mov esi, ebx
        call field
        lea rdi, [r12 + 4]
        call spe_dword
        lea rdi, [spe_L_str_33]
        mov esi, eax
        call field
        lea rdi, [r12 + 8]
        call spe_dword
        lea rdi, [spe_L_str_45]
        mov esi, eax
        call field
        lea rdi, [spe_L_str_31]
        call text
        lea rdi, [rbp - 96]
        mov esi, r13d
        xor edx, edx
        call image_name
        test eax, eax
        je spe_LBB4_45
        lea rdi, [spe_L_str_46]
        mov esi, r15d
        call field
        test ebx, ebx
        cmove ebx, r15d
        test ebx, ebx
        je spe_LBB4_45
        lea rdi, [rbp - 96]
        mov esi, ebx
        call rva_span
        mov rbx, rax
        mov r15, rdx
spe_LBB4_38:
        cmp r15, 4
        jb spe_LBB4_45
        mov rdi, rbx
        call spe_dword
        test eax, eax
        je spe_LBB4_44
        mov r13d, eax
        lea rdi, [spe_L_str_32]
        call text
        test r13d, r13d
        js spe_LBB4_41
        lea rdi, [rbp - 96]
        mov esi, r13d
        push 2
        pop rdx
        call image_name
        test eax, eax
        je spe_LBB4_45
        jmp spe_LBB4_43
spe_LBB4_41:
        lea rdi, [spe_L_str_47]
        call text
        movzx edi, r13w
        call hex
        lea rdi, [spe_L_str_5]
        call text
spe_LBB4_43:
        add rbx, 4
        add r15, -4
        jmp spe_LBB4_38
spe_LBB4_44:
        add r12, 20
        add r14, -20
        jmp spe_LBB4_33
spe_LBB4_45:
        xor ecx, ecx
        mov rax, qword[rbp - 48]
        cmp rax, qword[rbp - 56]
        setb cl
        mov dword[rbp - 56], ecx
spe_LBB4_46:
        mov eax, dword[rbp - 56]
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
fields:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, rdx
        mov r14, rsi
        mov r15, rdi
        shl rbx, 4
        xor r13d, r13d
spe_LBB5_1:
        cmp rbx, r13
        je spe_LBB5_2
        mov r12, qword[r14 + r13]
        movzx edi, byte[r14 + r13 + 8]
        add rdi, r15
        movzx esi, byte[r14 + r13 + 9]
        call little_endian
        mov rdi, r12
        mov esi, eax
        call field
        add r13, 16
        jmp spe_LBB5_1
spe_LBB5_2:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
hex:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        xor esi, esi
        lea rax, [hex.digits]
        mov ecx, edi
spe_LBB6_1:
        mov edx, edi
        and edx, 15
        mov dl, byte[rdx + rax]
        mov byte[rbp + rsi - 1], dl
        shr ecx, 4
        dec rsi
        cmp edi, 15
        mov edi, ecx
        ja spe_LBB6_1
        lea rdi, [rsi + rbp]
        neg rsi
        call spe_write
        add rsp, 16
        pop rbp
        ret
spe_dword:
        push rbp
        mov rbp, rsp
        push 4
        pop rsi
        pop rbp
        jmp little_endian
rva_span:
        mov ecx, dword[rdi + 16]
        sub ecx, esi
        jbe spe_LBB8_1
        mov eax, esi
        add rax, qword[rdi]
        jmp spe_LBB8_8
spe_LBB8_1:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 56], rdi
        mov eax, dword[rdi + 20]
        imul rax, rax, 28
        add rax, 28
        mov qword[rbp - 64], rax
        xor eax, eax
spe_LBB8_2:
        lea r14, [rax + 28]
        cmp qword[rbp - 64], r14
        je spe_LBB8_3
        mov rcx, qword[rbp - 56]
        mov r15, qword[rcx + 8]
        mov ebx, eax
        and ebx, -4
        lea rdi, [r15 + rbx]
        add rdi, 12
        mov r12d, esi
        call spe_dword
        mov dword[rbp - 44], eax
        lea rdi, [r15 + rbx]
        add rdi, 16
        call spe_dword
        mov esi, r12d
        mov r12d, eax
        mov r13d, esi
        sub r13d, dword[rbp - 44]
        setae al
        sub r12d, r13d
        seta cl
        and cl, al
        mov rax, r14
        cmp cl, 1
        jne spe_LBB8_2
        add r15, rbx
        add r15, 20
        mov rdi, r15
        call spe_dword
        mov eax, eax
        mov ecx, r13d
        mov rdx, qword[rbp - 56]
        add rax, qword[rdx]
        add rax, rcx
        mov ecx, r12d
        jmp spe_LBB8_6
spe_LBB8_3:
        xor eax, eax
        xor ecx, ecx
spe_LBB8_6:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
spe_LBB8_8:
        mov edx, ecx
        ret
spe_word:
        push rbp
        mov rbp, rsp
        push 2
        pop rsi
        pop rbp
        jmp little_endian
little_endian:
        push rbp
        mov rbp, rsp
        shl rsi, 3
        xor ecx, ecx
        xor eax, eax
spe_LBB10_1:
        cmp rsi, rcx
        je spe_LBB10_2
        movzx edx, byte[rdi]
        shl edx, cl
        or eax, edx
        add rcx, 8
        inc rdi
        jmp spe_LBB10_1
spe_LBB10_2:
        pop rbp
        ret
field:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, esi
        mov r14, rdi
        lea rdi, [spe_L_str_6]
        call text
        mov rdi, r14
        call text
        lea rdi, [spe_L_str_7]
        call text
        mov edi, ebx
        call hex
        lea rdi, [spe_L_str_5]
        pop rbx
        pop r14
        pop rbp
        jmp text
image_name:
        test esi, esi
        je spe_LBB12_1
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdx
        call rva_span
        mov rbx, rdx
        add rax, r14
        xor esi, esi
spe_LBB12_4:
        lea r15, [r14 + rsi]
        cmp r15, rbx
        jae spe_LBB12_7
        cmp byte[rax + rsi], 0
        je spe_LBB12_6
        inc rsi
        jmp spe_LBB12_4
spe_LBB12_1:
        xor eax, eax
        ret
spe_LBB12_6:
        mov rdi, rax
        call display_name
        lea rdi, [spe_L_str_5]
        call text
spe_LBB12_7:
        xor eax, eax
        cmp r15, rbx
        setb al
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
spe_L_str:
        db 10,68,117,109,112,32,111,102,32,34,0
spe_L_str_1:
        db 34,10,0
spe_L_str_2:
        db 10,70,105,108,101,32,104,101,97,100,101,114,10,45,45,45,45,45,45,45,45,45,45,45,10,0
spe_L_str_3:
        db 10,83,101,99,116,105,111,110,32,35,0
spe_L_str_4:
        db 10,45,45,45,45,45,45,45,45,45,45,45,10,32,32,78,97,109,101,32,61,32,0
spe_L_str_5:
        db 10,0
spe_L_str_6:
        db 32,32,0
spe_L_str_7:
        db 32,61,32,0
spe_L_str_8:
        db 83,105,103,110,97,116,117,114,101,0
spe_L_str_9:
        db 67,104,97,114,97,99,116,101,114,105,115,116,105,99,115,0
spe_L_str_10:
        db 65,100,100,114,101,115,115,79,102,69,110,116,114,121,80,111,105,110,116,0
spe_L_str_11:
        db 73,109,97,103,101,66,97,115,101,0
spe_L_str_12:
        db 83,101,99,116,105,111,110,65,108,105,103,110,109,101,110,116,76,111,103,0
spe_L_str_13:
        db 70,105,108,101,65,108,105,103,110,109,101,110,116,76,111,103,0
spe_L_str_14:
        db 77,97,106,111,114,79,83,86,101,114,115,105,111,110,0
spe_L_str_15:
        db 77,105,110,111,114,79,83,86,101,114,115,105,111,110,0
spe_L_str_16:
        db 83,105,122,101,79,102,73,109,97,103,101,0
spe_L_str_17:
        db 83,105,122,101,79,102,83,116,97,99,107,82,101,115,101,114,118,101,0
spe_L_str_18:
        db 83,105,122,101,79,102,72,101,97,112,82,101,115,101,114,118,101,0
spe_L_str_19:
        db 83,105,122,101,79,102,72,101,97,100,101,114,115,0
spe_L_str_20:
        db 83,117,98,115,121,115,116,101,109,0
spe_L_str_21:
        db 78,117,109,98,101,114,79,102,82,118,97,65,110,100,83,105,122,101,115,0
spe_L_str_22:
        db 78,117,109,98,101,114,79,102,83,101,99,116,105,111,110,115,0
        align 16
header_fields:
        dq spe_L_str_8
        db 0
        db 2
        db 6 dup 0
        dq spe_L_str_9
        db 2
        db 2
        db 6 dup 0
        dq spe_L_str_10
        db 4
        db 4
        db 6 dup 0
        dq spe_L_str_11
        db 8
        db 4
        db 6 dup 0
        dq spe_L_str_12
        db 12
        db 1
        db 6 dup 0
        dq spe_L_str_13
        db 13
        db 1
        db 6 dup 0
        dq spe_L_str_14
        db 14
        db 1
        db 6 dup 0
        dq spe_L_str_15
        db 15
        db 1
        db 6 dup 0
        dq spe_L_str_16
        db 16
        db 4
        db 6 dup 0
        dq spe_L_str_17
        db 20
        db 4
        db 6 dup 0
        dq spe_L_str_18
        db 24
        db 4
        db 6 dup 0
        dq spe_L_str_19
        db 28
        db 4
        db 6 dup 0
        dq spe_L_str_20
        db 32
        db 1
        db 6 dup 0
        dq spe_L_str_21
        db 33
        db 1
        db 6 dup 0
        dq spe_L_str_22
        db 34
        db 2
        db 6 dup 0
        align 16
hex.digits:
        db 48,49,50,51,52,53,54,55,56,57,65,66,67,68,69,70,0
spe_L_str_24:
        db 86,105,114,116,117,97,108,83,105,122,101,0
spe_L_str_25:
        db 86,105,114,116,117,97,108,65,100,100,114,101,115,115,0
spe_L_str_26:
        db 83,105,122,101,79,102,82,97,119,68,97,116,97,0
spe_L_str_27:
        db 80,111,105,110,116,101,114,84,111,82,97,119,68,97,116,97,0
spe_L_str_28:
        db 70,108,97,103,115,0
        align 16
section_fields:
        dq spe_L_str_24
        db 8
        db 4
        db 6 dup 0
        dq spe_L_str_25
        db 12
        db 4
        db 6 dup 0
        dq spe_L_str_26
        db 16
        db 4
        db 6 dup 0
        dq spe_L_str_27
        db 20
        db 4
        db 6 dup 0
        dq spe_L_str_28
        db 24
        db 4
        db 6 dup 0
spe_L_str_30:
        db 10,69,120,112,111,114,116,115,10,45,45,45,45,45,45,45,10,0
spe_L_str_31:
        db 32,32,78,97,109,101,32,61,32,0
spe_L_str_32:
        db 32,32,32,32,0
spe_L_str_33:
        db 84,105,109,101,68,97,116,101,83,116,97,109,112,0
spe_L_str_34:
        db 77,97,106,111,114,86,101,114,115,105,111,110,0
spe_L_str_35:
        db 77,105,110,111,114,86,101,114,115,105,111,110,0
spe_L_str_36:
        db 66,97,115,101,0
spe_L_str_37:
        db 78,117,109,98,101,114,79,102,70,117,110,99,116,105,111,110,115,0
spe_L_str_38:
        db 78,117,109,98,101,114,79,102,78,97,109,101,115,0
spe_L_str_39:
        db 65,100,100,114,101,115,115,79,102,70,117,110,99,116,105,111,110,115,0
spe_L_str_40:
        db 65,100,100,114,101,115,115,79,102,78,97,109,101,115,0
spe_L_str_41:
        db 65,100,100,114,101,115,115,79,102,78,97,109,101,79,114,100,105,110,97,108,115,0
        align 16
export_fields:
        dq spe_L_str_9
        db 0
        db 4
        db 6 dup 0
        dq spe_L_str_33
        db 4
        db 4
        db 6 dup 0
        dq spe_L_str_34
        db 8
        db 2
        db 6 dup 0
        dq spe_L_str_35
        db 10
        db 2
        db 6 dup 0
        dq spe_L_str_36
        db 16
        db 4
        db 6 dup 0
        dq spe_L_str_37
        db 20
        db 4
        db 6 dup 0
        dq spe_L_str_38
        db 24
        db 4
        db 6 dup 0
        dq spe_L_str_39
        db 28
        db 4
        db 6 dup 0
        dq spe_L_str_40
        db 32
        db 4
        db 6 dup 0
        dq spe_L_str_41
        db 36
        db 4
        db 6 dup 0
spe_L_str_43:
        db 10,73,109,112,111,114,116,115,10,45,45,45,45,45,45,45,10,0
spe_L_str_44:
        db 79,114,105,103,105,110,97,108,70,105,114,115,116,84,104,117,110,107,0
spe_L_str_45:
        db 70,111,114,119,97,114,100,101,114,67,104,97,105,110,0
spe_L_str_46:
        db 70,105,114,115,116,84,104,117,110,107,0
spe_L_str_47:
        db 79,114,100,105,110,97,108,32,0
virtual at spe_bss

end virtual
