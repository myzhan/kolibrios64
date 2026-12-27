; Generated native x86-64 assembly.
RangeEncoder_Init:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        and qword[low], 0
        or dword[range], -1
        mov dword[_cacheSize], 1
        mov byte[_cache], 0
        push 9
        pop rdx
        push 1
        pop rsi
        lea rdi, [PriceTable]
        mov r10d, edx
        mov r8d, edx
kp_encode_LBB0_1:
        sub r8d, 1
        jb kp_encode_LBB0_6
        mov eax, edx
        sub eax, r10d
        mov r9d, esi
        mov ecx, eax
        shl r9d, cl
        mov cl, 10
        sub cl, r10b
        mov r10d, esi
        shl r10d, cl
        mov r11d, r8d
        shl r11d, 6
        mov ebx, r10d
        shl ebx, 6
        mov ecx, r9d
        shl ecx, 6
        sub ebx, ecx
        lea r14, [rdi + 4*r9]
kp_encode_LBB0_3:
        cmp r9, r10
        jae kp_encode_LBB0_4
        mov r15d, ebx
        mov ecx, eax
        shr r15d, cl
        add r15d, r11d
        mov dword[r14], r15d
        inc r9
        add ebx, -64
        add r14, 4
        jmp kp_encode_LBB0_3
kp_encode_LBB0_4:
        mov r10d, r8d
        jmp kp_encode_LBB0_1
kp_encode_LBB0_6:
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
RangeEncoder_ShiftLow:
        mov rax, qword[low]
        mov rdx, rax
        shr rdx, 24
        mov ecx, dword[_cacheSize]
        cmp rdx, 255
        je kp_encode_LBB1_4
        push rbp
        mov rbp, rsp
        mov sil, byte[_cache]
        mov rdx, rax
        shr rdx, 32
kp_encode_LBB1_2:
        add sil, dl
        mov rdi, qword[curout]
        lea r8, [rdi + 1]
        mov qword[curout], r8
        mov byte[rdi], sil
        mov sil, -1
        dec ecx
        jne kp_encode_LBB1_2
        mov ecx, eax
        shr ecx, 24
        mov byte[_cache], cl
        xor ecx, ecx
        pop rbp
kp_encode_LBB1_4:
        inc ecx
        mov dword[_cacheSize], ecx
        shl eax, 8
        mov qword[low], rax
        ret
RangeEncoder_FlushData:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        push 5
        pop rbx
kp_encode_LBB2_1:
        sub ebx, 1
        jb kp_encode_LBB2_3
        call RangeEncoder_ShiftLow
        jmp kp_encode_LBB2_1
kp_encode_LBB2_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
RangeEncoder_EncodeDirectBits:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r14d, edi
        mov eax, dword[range]
        dec ebx
kp_encode_LBB3_1:
        cmp ebx, -1
        je kp_encode_LBB3_7
        mov r15d, eax
        shr r15d, 1
        mov dword[range], r15d
        bt r14d, ebx
        jae kp_encode_LBB3_4
        mov ecx, r15d
        add qword[low], rcx
kp_encode_LBB3_4:
        cmp eax, 33554431
        ja kp_encode_LBB3_6
        shl r15d, 8
        mov dword[range], r15d
        call RangeEncoder_ShiftLow
kp_encode_LBB3_6:
        dec ebx
        mov eax, r15d
        jmp kp_encode_LBB3_1
kp_encode_LBB3_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
CMyBitEncoder_Encode:
        push rbp
        mov rbp, rsp
        mov edx, dword[range]
        mov eax, edx
        shr eax, 11
        mov ecx, dword[rdi]
        imul eax, ecx
        test esi, esi
        je kp_encode_LBB4_1
        mov esi, eax
        add qword[low], rsi
        sub edx, eax
        mov eax, ecx
        shr eax, 5
        sub ecx, eax
        mov eax, edx
        mov edx, ecx
        jmp kp_encode_LBB4_3
kp_encode_LBB4_1:
        mov edx, 2048
        sub edx, ecx
        shr edx, 5
        add edx, ecx
kp_encode_LBB4_3:
        mov dword[range], eax
        mov dword[rdi], edx
        cmp eax, 16777215
        ja kp_encode_LBB4_4
        shl eax, 8
        mov dword[range], eax
        pop rbp
        jmp RangeEncoder_ShiftLow
kp_encode_LBB4_4:
        pop rbp
        ret
CMyBitEncoder_GetPrice:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        sub eax, esi
        neg esi
        xor esi, eax
        and esi, 2044
        lea rax, [PriceTable]
        mov eax, dword[rsi + rax]
        pop rbp
        ret
CMyBitEncoder_GetPrice0:
        push rbp
        mov rbp, rsp
        mov eax, dword[rdi]
        and eax, -4
        lea rcx, [PriceTable]
        mov eax, dword[rax + rcx]
        pop rbp
        ret
CMyBitEncoder_GetPrice1:
        push rbp
        mov rbp, rsp
        mov eax, 2048
        sub eax, dword[rdi]
        and eax, -4
        lea rcx, [PriceTable]
        mov eax, dword[rax + rcx]
        pop rbp
        ret
CBitTreeEncoder_Init:
        push rbp
        mov rbp, rsp
        mov ecx, esi
        mov dword[rdi + 1024], esi
        push 1
        pop rax
kp_encode_LBB8_1:
        mov edx, eax
        shr edx, cl
        test edx, edx
        jne kp_encode_LBB8_3
        mov edx, eax
        mov dword[rdi + 4*rdx], 1024
        inc eax
        jmp kp_encode_LBB8_1
kp_encode_LBB8_3:
        pop rbp
        ret
CBitTreeEncoder_Encode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        mov r12d, dword[rdi + 1024]
        dec r12d
        push 1
        pop r13
kp_encode_LBB9_1:
        cmp r12d, -1
        je kp_encode_LBB9_3
        xor r15d, r15d
        bt ebx, r12d
        setb r15b
        mov eax, r13d
        lea rdi, [r14 + 4*rax]
        mov esi, r15d
        call CMyBitEncoder_Encode
        lea r13d, [r15 + 2*r13]
        dec r12d
        jmp kp_encode_LBB9_1
kp_encode_LBB9_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
CBitTreeEncoder_ReverseEncode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        xor r12d, r12d
        push 1
        pop r13
kp_encode_LBB10_1:
        cmp r12d, dword[r14 + 1024]
        jge kp_encode_LBB10_3
        mov r15d, ebx
        and r15d, 1
        mov eax, r13d
        lea rdi, [r14 + 4*rax]
        mov esi, r15d
        call CMyBitEncoder_Encode
        lea r13d, [r15 + 2*r13]
        shr ebx, 1
        inc r12d
        jmp kp_encode_LBB10_1
kp_encode_LBB10_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
CBitTreeEncoder_GetPrice:
        push rbp
        mov rbp, rsp
        mov al, byte[rdi + 1024]
        bts esi, eax
        xor eax, eax
        lea rcx, [PriceTable]
kp_encode_LBB11_1:
        cmp esi, 1
        je kp_encode_LBB11_3
        mov edx, esi
        shr edx, 1
        and esi, 1
        mov r8d, dword[rdi + 4*rdx]
        sub r8d, esi
        neg esi
        xor esi, r8d
        and esi, 2044
        add eax, dword[rsi + rcx]
        mov esi, edx
        jmp kp_encode_LBB11_1
kp_encode_LBB11_3:
        pop rbp
        ret
CBitTreeEncoder_ReverseGetPrice:
        push rbp
        mov rbp, rsp
        mov ecx, dword[rdi + 1024]
        push 1
        pop rdx
        xor eax, eax
        lea r8, [PriceTable]
kp_encode_LBB12_1:
        sub ecx, 1
        jb kp_encode_LBB12_3
        mov r9d, esi
        and r9d, 1
        shr esi, 1
        mov r10d, edx
        mov r10d, dword[rdi + 4*r10]
        sub r10d, r9d
        lea edx, [r9 + 2*rdx]
        neg r9d
        xor r9d, r10d
        and r9d, 2044
        add eax, dword[r9 + r8]
        jmp kp_encode_LBB12_1
kp_encode_LBB12_3:
        pop rbp
        ret
ReverseBitTreeGetPrice:
        push rbp
        mov rbp, rsp
        push 1
        pop rcx
        xor eax, eax
        lea r8, [PriceTable]
kp_encode_LBB13_1:
        sub esi, 1
        jb kp_encode_LBB13_3
        mov r9d, edx
        and r9d, 1
        shr edx, 1
        mov r10d, ecx
        mov r10d, dword[rdi + 4*r10]
        sub r10d, r9d
        lea ecx, [r9 + 2*rcx]
        neg r9d
        xor r9d, r10d
        and r9d, 2044
        add eax, dword[r9 + r8]
        jmp kp_encode_LBB13_1
kp_encode_LBB13_3:
        pop rbp
        ret
ReverseBitTreeEncode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, edx
        mov r14, rdi
        xor r12d, r12d
        test esi, esi
        cmovg r12d, esi
        push 1
        pop r13
kp_encode_LBB14_1:
        sub r12d, 1
        jb kp_encode_LBB14_3
        mov r15d, ebx
        and r15d, 1
        mov eax, r13d
        lea rdi, [r14 + 4*rax]
        mov esi, r15d
        call CMyBitEncoder_Encode
        lea r13d, [r15 + 2*r13]
        shr ebx, 1
        jmp kp_encode_LBB14_1
kp_encode_LBB14_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
GetPointerToCurrentPos:
        push rbp
        mov rbp, rsp
        mov eax, dword[pack_pos]
        add rax, qword[curin]
        pop rbp
        ret
GetIndexByte:
        push rbp
        mov rbp, rsp
        mov rax, qword[curin]
        add edi, dword[pack_pos]
        mov al, byte[rax + rdi]
        pop rbp
        ret
GetMatchLen:
        push rbp
        mov rbp, rsp
        mov eax, dword[pack_length]
        mov r8d, dword[pack_pos]
        sub eax, r8d
        sub eax, edi
        cmp edx, eax
        cmovb eax, edx
        add r8, qword[curin]
        not esi
        movsxd rcx, edi
        add rcx, r8
        xor edx, edx
kp_encode_LBB17_1:
        cmp eax, edx
        je kp_encode_LBB17_4
        mov edi, edx
        mov dil, byte[rcx + rdi]
        lea r8d, [rsi + rdx]
        movsxd r8, r8d
        cmp dil, byte[rcx + r8]
        jne kp_encode_LBB17_3
        inc edx
        jmp kp_encode_LBB17_1
kp_encode_LBB17_3:
        mov eax, edx
kp_encode_LBB17_4:
        pop rbp
        ret
GetNumAvailableBytes:
        push rbp
        mov rbp, rsp
        mov eax, dword[pack_length]
        sub eax, dword[pack_pos]
        pop rbp
        ret
MatchFinder_Create:
        push rbp
        mov rbp, rsp
        mov dword[_matchMaxLen], edx
        lea eax, [rdi + 1]
        mov dword[_cyclicBufferSize], eax
        mov rax, qword[r8]
        mov qword[_hash], rax
        lea ecx, [rdi + rdi + 1114114]
        lea rax, [rax + 4*rcx]
        mov qword[r8], rax
        mov byte[_cutValue], 1
        pop rbp
        ret
MatchFinder_Init:
        push rbp
        mov rbp, rsp
        dec qword[curin]
        inc dword[pack_pos]
        inc dword[pack_length]
        mov rax, qword[_hash]
        xor ecx, ecx
kp_encode_LBB20_1:
        cmp rcx, 1114112
        je kp_encode_LBB20_3
        and dword[rax + 4*rcx], 0
        inc rcx
        jmp kp_encode_LBB20_1
kp_encode_LBB20_3:
        and dword[_cyclicBufferPos], 0
        xor eax, eax
        push 8
        pop rcx
        lea rdx, [crc_table]
kp_encode_LBB20_4:
        cmp rax, 256
        je kp_encode_LBB20_9
        mov esi, ecx
        mov edi, eax
kp_encode_LBB20_6:
        sub esi, 1
        jb kp_encode_LBB20_8
        mov r8d, edi
        shr r8d, 1
        mov r9d, r8d
        xor r9d, -306674912
        test dil, 1
        cmove r9d, r8d
        mov edi, r9d
        jmp kp_encode_LBB20_6
kp_encode_LBB20_8:
        mov dword[rdx + 4*rax], edi
        inc rax
        jmp kp_encode_LBB20_4
kp_encode_LBB20_9:
        pop rbp
        ret
GetLongestMatch:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov rbx, rdi
        mov edx, dword[pack_pos]
        mov r12d, dword[_matchMaxLen]
        lea eax, [r12 + rdx]
        mov ecx, dword[pack_length]
        cmp eax, ecx
        jbe kp_encode_LBB21_2
        sub ecx, edx
        xor eax, eax
        mov r12d, ecx
        cmp ecx, 3
        jb kp_encode_LBB21_22
kp_encode_LBB21_2:
        mov eax, dword[_cyclicBufferSize]
        xor r13d, r13d
        mov r15d, edx
        mov dword[rbp - 60], eax
        sub r15d, eax
        cmovb r15d, r13d
        mov rax, qword[curin]
        mov qword[rbp - 96], rax
        lea r14, [rax + rdx]
        lea rsi, [rbp - 64]
        mov rdi, r14
        mov qword[rbp - 56], rdx
        call Hash
        mov rcx, qword[_hash]
        mov esi, eax
        mov edx, dword[rcx + 4*rsi]
        mov eax, 1048576
        lea rdi, [rbp - 64]
        add eax, dword[rdi]
        mov r8d, dword[rcx + 4*rax]
        mov rdi, qword[rbp - 56]
        mov dword[rcx + 4*rax], edi
        or dword[rbx + 8], -1
        mov edi, dword[pack_pos]
        mov eax, 0
        mov dword[rbp - 56], r15d
        cmp r8d, r15d
        jbe kp_encode_LBB21_4
        not r8d
        add r8d, edi
        mov dword[rbx + 8], r8d
        push 2
        pop rax
kp_encode_LBB21_4:
        mov dword[rcx + 4*rsi], edi
        lea rsi, [rcx + 4456448]
        mov qword[rbp - 88], rsi
        mov esi, dword[_cyclicBufferPos]
        mov qword[rbp - 80], rsi
        add esi, esi
        lea r8, [rcx + 4*rsi]
        add r8, 4456448
        or dword[rbx + 12], -1
        lea rcx, [rcx + 4*rsi]
        add rcx, 4456452
        mov qword[rbp - 48], rcx
        cmp byte[_cutValue], 0
        mov r9d, 255
        cmove r9d, r13d
        mov ecx, r12d
        mov qword[rbp - 72], rcx
        xor r10d, r10d
kp_encode_LBB21_5:
        cmp edx, dword[rbp - 56]
        jbe kp_encode_LBB21_7
        sub r9d, 1
        jb kp_encode_LBB21_7
        mov esi, edx
        add rsi, qword[rbp - 96]
        cmp r13d, r10d
        mov r11d, r10d
        cmovb r11d, r13d
kp_encode_LBB21_9:
        mov ecx, r11d
        mov dil, byte[rsi + rcx]
        cmp dil, byte[r14 + rcx]
        jne kp_encode_LBB21_12
        inc r11d
        cmp r12d, r11d
        jne kp_encode_LBB21_9
        mov rcx, qword[rbp - 72]
        mov r11d, r12d
kp_encode_LBB21_12:
        mov r15d, dword[pack_pos]
        sub r15d, edx
        lea edi, [r15 - 1]
        mov eax, eax
kp_encode_LBB21_13:
        cmp rax, rcx
        jae kp_encode_LBB21_15
        mov dword[rbx + 4*rax + 4], edi
        inc rax
        jmp kp_encode_LBB21_13
kp_encode_LBB21_15:
        mov rdi, qword[rbp - 80]
        sub edi, r15d
        mov r15d, 0
        cmovb r15d, dword[rbp - 60]
        add edi, r15d
        add edi, edi
        mov r15, qword[rbp - 88]
        lea r15, [r15 + 4*rdi]
        cmp r11d, r12d
        je kp_encode_LBB21_20
        mov sil, byte[rsi + rcx]
        cmp sil, byte[r14 + rcx]
        jae kp_encode_LBB21_18
        mov dword[r8], edx
        add r15, 4
        mov r8, r15
        mov r10d, r11d
        jmp kp_encode_LBB21_19
kp_encode_LBB21_18:
        mov rcx, qword[rbp - 48]
        mov dword[rcx], edx
        mov qword[rbp - 48], r15
        mov r13d, r11d
kp_encode_LBB21_19:
        mov edx, dword[r15]
        jmp kp_encode_LBB21_5
kp_encode_LBB21_7:
        and dword[r8], 0
        xor ecx, ecx
        jmp kp_encode_LBB21_21
kp_encode_LBB21_20:
        mov ecx, dword[r15]
        mov dword[r8], ecx
        mov ecx, dword[r15 + 4]
kp_encode_LBB21_21:
        mov rdx, qword[rbp - 48]
        mov dword[rdx], ecx
kp_encode_LBB21_22:
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
Hash:
        push rbp
        mov rbp, rsp
        movzx eax, byte[rdi]
        lea rcx, [crc_table]
        movzx edx, byte[rdi + 1]
        movzx r8d, word[rdi]
        mov r9d, 1048575
        and r9d, dword[rcx + 4*rax]
        mov dword[rsi], r8d
        movzx eax, byte[rdi + 2]
        shl eax, 8
        xor eax, edx
        xor eax, r9d
        pop rbp
        ret
DummyLongestMatch:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov r12d, dword[pack_pos]
        mov r15d, dword[_matchMaxLen]
        lea ecx, [r15 + r12]
        mov eax, dword[pack_length]
        cmp ecx, eax
        jbe kp_encode_LBB23_2
        sub eax, r12d
        mov r15d, eax
        cmp eax, 3
        jb kp_encode_LBB23_17
kp_encode_LBB23_2:
        mov eax, dword[_cyclicBufferSize]
        xor r14d, r14d
        mov r13d, r12d
        mov dword[rbp - 44], eax
        sub r13d, eax
        cmovb r13d, r14d
        mov rax, qword[curin]
        mov qword[rbp - 64], rax
        lea rbx, [rax + r12]
        lea rsi, [rbp - 48]
        mov rdi, rbx
        call Hash
        mov rdi, qword[_hash]
        mov ecx, 1048576
        lea rdx, [rbp - 48]
        add ecx, dword[rdx]
        mov dword[rdi + 4*rcx], r12d
        mov eax, eax
        mov r8d, dword[rdi + 4*rax]
        mov ecx, dword[pack_pos]
        mov dword[rdi + 4*rax], ecx
        lea rax, [rdi + 4456448]
        mov qword[rbp - 56], rax
        mov edx, dword[_cyclicBufferPos]
        lea eax, [rdx + rdx]
        lea rsi, [rdi + 4*rax]
        add rsi, 4456448
        lea rax, [rdi + 4*rax]
        add rax, 4456452
        cmp byte[_cutValue], 0
        mov edi, 255
        cmove edi, r14d
        xor r9d, r9d
kp_encode_LBB23_3:
        cmp r8d, r13d
        jbe kp_encode_LBB23_15
        sub edi, 1
        jb kp_encode_LBB23_15
        mov r11d, r8d
        add r11, qword[rbp - 64]
        cmp r14d, r9d
        mov r10d, r9d
        cmovb r10d, r14d
kp_encode_LBB23_6:
        mov r12d, r10d
        mov cl, byte[r11 + r12]
        cmp cl, byte[rbx + r12]
        jne kp_encode_LBB23_9
        inc r10d
        cmp r15d, r10d
        jne kp_encode_LBB23_6
        mov r10d, r15d
kp_encode_LBB23_9:
        mov ecx, dword[pack_pos]
        sub ecx, r8d
        mov r12d, edx
        sub r12d, ecx
        mov ecx, 0
        cmovb ecx, dword[rbp - 44]
        add ecx, r12d
        add ecx, ecx
        mov r12, qword[rbp - 56]
        lea r12, [r12 + 4*rcx]
        cmp r10d, r15d
        je kp_encode_LBB23_12
        mov ecx, r10d
        mov r11b, byte[r11 + rcx]
        cmp r11b, byte[rbx + rcx]
        jae kp_encode_LBB23_13
        mov dword[rsi], r8d
        add r12, 4
        mov rsi, r12
        mov r9d, r10d
        jmp kp_encode_LBB23_14
kp_encode_LBB23_13:
        mov dword[rax], r8d
        mov r14d, r10d
        mov rax, r12
kp_encode_LBB23_14:
        mov r8d, dword[r12]
        jmp kp_encode_LBB23_3
kp_encode_LBB23_15:
        and dword[rsi], 0
        xor ecx, ecx
        jmp kp_encode_LBB23_16
kp_encode_LBB23_12:
        mov ecx, dword[r12]
        mov dword[rsi], ecx
        mov ecx, dword[r12 + 4]
kp_encode_LBB23_16:
        mov dword[rax], ecx
kp_encode_LBB23_17:
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
MatchFinder_MovePos:
        push rbp
        mov rbp, rsp
        mov eax, dword[_cyclicBufferPos]
        inc eax
        xor ecx, ecx
        cmp eax, dword[_cyclicBufferSize]
        cmovne ecx, eax
        mov dword[_cyclicBufferPos], ecx
        inc dword[pack_pos]
        pop rbp
        ret
lzma_set_dict_size:
        push rbp
        mov rbp, rsp
        mov ecx, edi
        push 1
        pop rax
        shl eax, cl
        mov dword[_dictionarySize], eax
        add ecx, edi
        mov dword[_distTableSize], ecx
        pop rbp
        ret
lzma_compress:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 312
        mov rax, rcx
        mov dword[rbp - 128], edx
        mov qword[rbp - 272], rsi
        mov qword[rbp - 80], rdi
        mov word[g_FastPos], 256
        push 2
        pop rdx
        push 2
        pop rsi
        lea rdi, [g_FastPos]
kp_encode_LBB26_1:
        cmp esi, 20
        je kp_encode_LBB26_6
        mov ecx, esi
        shr ecx, 1
        dec ecx
        movsxd rdx, edx
        xor r8d, r8d
kp_encode_LBB26_3:
        mov r9d, r8d
        shr r9d, cl
        test r9d, r9d
        jne kp_encode_LBB26_5
        lea r9, [rdx + r8]
        mov byte[rdi + r9], sil
        inc r8
        jmp kp_encode_LBB26_3
kp_encode_LBB26_5:
        inc esi
        add rdx, r8
        jmp kp_encode_LBB26_1
kp_encode_LBB26_6:
        mov dl, 1
        mov byte[_numFastBytes], dl
        xor ecx, ecx
        mov byte[_finished], cl
        mov esi, eax
        and esi, 3
        push 4
        pop rdi
        sub edi, esi
        test esi, esi
        cmove edi, esi
        lea rsi, [rax + rdi]
        mov qword[_literalEncoder.0], rsi
        lea rax, [rax + rdi + 24576]
        mov byte[_literalEncoder.1], dl
        mov esi, dword[_dictionarySize]
        mov dword[_matchMaxLen], 128
        inc esi
        mov dword[_cyclicBufferSize], esi
        mov qword[_hash], rax
        mov byte[_cutValue], dl
        mov byte[_state], cl
        mov byte[_previousByte], cl
        lea rax, [_repDistances]
kp_encode_LBB26_7:
        cmp rcx, 16
        je kp_encode_LBB26_9
        and dword[rcx + rax], 0
        add rcx, 4
        jmp kp_encode_LBB26_7
kp_encode_LBB26_9:
        call RangeEncoder_Init
        xor eax, eax
        mov ecx, 1024
        lea r8, [_isRepG0]
        lea r9, [_isRepG1]
        lea r10, [_isRepG2]
        lea r13, [_isMatch]
        lea r11, [_isRep0Long]
        xor edx, edx
kp_encode_LBB26_10:
        cmp rdx, 12
        je kp_encode_LBB26_15
        xor esi, esi
kp_encode_LBB26_12:
        cmp rsi, 16
        je kp_encode_LBB26_14
        lea rdi, [rax + rsi]
        mov dword[r13 + rdi], ecx
        mov dword[r11 + rdi], ecx
        add rsi, 4
        jmp kp_encode_LBB26_12
kp_encode_LBB26_14:
        lea rsi, [_isRep]
        mov dword[rsi + 4*rdx], ecx
        mov dword[r8 + 4*rdx], ecx
        mov dword[r9 + 4*rdx], ecx
        mov dword[r10 + 4*rdx], ecx
        inc rdx
        add rax, 64
        jmp kp_encode_LBB26_10
kp_encode_LBB26_15:
        xor eax, eax
        mov rcx, qword[_literalEncoder.0]
kp_encode_LBB26_16:
        cmp eax, 8
        jae kp_encode_LBB26_17
        xor edx, edx
kp_encode_LBB26_23:
        cmp rdx, 768
        je kp_encode_LBB26_25
        mov dword[rcx + 4*rdx], 1024
        inc rdx
        jmp kp_encode_LBB26_23
kp_encode_LBB26_25:
        inc eax
        add rcx, 3072
        jmp kp_encode_LBB26_16
kp_encode_LBB26_17:
        xor r15d, r15d
        lea r12, [_posSlotEncoder]
kp_encode_LBB26_18:
        cmp r15, 4112
        je kp_encode_LBB26_19
        lea rdi, [r12 + r15]
        push 6
        pop rsi
        call CBitTreeEncoder_Init
        add r15, 1028
        jmp kp_encode_LBB26_18
kp_encode_LBB26_19:
        xor eax, eax
        lea rcx, [_posEncoders]
kp_encode_LBB26_20:
        cmp rax, 456
        je kp_encode_LBB26_27
        mov dword[rax + rcx], 1024
        add rax, 4
        jmp kp_encode_LBB26_20
kp_encode_LBB26_27:
        lea rbx, [_lenEncoder]
        push 4
        pop r15
        mov rdi, rbx
        mov esi, r15d
        call NLength_CEncoder_Init
        lea r14, [_repMatchLenEncoder]
        mov rdi, r14
        mov esi, r15d
        call NLength_CEncoder_Init
        lea rdi, [_posAlignEncoder]
        mov esi, r15d
        call CBitTreeEncoder_Init
        and dword[_optimumEndIndex], 0
        and dword[_optimumCurrentIndex], 0
        mov byte[_longestMatchWasFound], 0
        and dword[_additionalOffset], 0
        call FillPosSlotPrices
        call FillDistancesPrices
        call FillAlignPrices
        push 127
        pop r12
        mov dword[_lenEncoder+51340], r12d
        mov rdi, rbx
        mov esi, r15d
        call CPriceTableEncoder_UpdateTables
        mov dword[_repMatchLenEncoder+51340], r12d
        mov rdi, r14
        mov esi, r15d
        call CPriceTableEncoder_UpdateTables
        and qword[lastPosSlotFillingPos], 0
        and qword[nowPos64], 0
        and dword[pack_pos], 0
        mov eax, dword[rbp - 128]
        mov dword[pack_length], eax
        mov rax, qword[rbp - 80]
        mov qword[curin], rax
        mov rax, qword[rbp - 272]
        mov qword[curout], rax
        call MatchFinder_Init
        xor eax, eax
        mov dword[rbp - 204], 0
        lea rbx, [_repDistances]
kp_encode_LBB26_28:
        test al, 1
        jne kp_encode_LBB26_234
        mov byte[_finished], 1
        mov r15, qword[nowPos64]
        mov eax, dword[pack_length]
        mov ecx, dword[pack_pos]
        test r15, r15
        je kp_encode_LBB26_31
        mov qword[rbp - 120], r15
        jmp kp_encode_LBB26_33
kp_encode_LBB26_31:
        cmp eax, ecx
        je kp_encode_LBB26_233
        call ReadMatchDistances
        movzx ebx, byte[_state]
        mov edi, ebx
        shl edi, 6
        add rdi, r13
        xor esi, esi
        call CMyBitEncoder_Encode
        lea rax, [kLiteralNextStates]
        mov al, byte[rbx + rax]
        mov byte[_state], al
        mov r14d, dword[_additionalOffset]
        mov rax, qword[curin]
        mov ecx, dword[pack_pos]
        sub ecx, r14d
        movzx ebx, byte[rax + rcx]
        movzx eax, byte[_previousByte]
        shr eax, 5
        imul rdi, rax, 3072
        add rdi, qword[_literalEncoder.0]
        mov esi, ebx
        call CLiteralEncoder2_Encode
        mov byte[_previousByte], bl
        dec r14d
        mov dword[_additionalOffset], r14d
        lea rbx, [_repDistances]
        mov qword[nowPos64], 1
        mov eax, dword[pack_length]
        mov ecx, dword[pack_pos]
        push 1
        pop rdx
        mov qword[rbp - 120], rdx
kp_encode_LBB26_33:
        cmp eax, ecx
        je kp_encode_LBB26_233
        mov eax, dword[_optimumEndIndex]
        mov qword[rbp - 72], rax
        mov esi, dword[_optimumCurrentIndex]
        mov qword[rbp - 352], r15
kp_encode_LBB26_35:
        mov rax, qword[rbp - 120]
        and eax, 3
        mov dword[rbp - 128], eax
        cmp dword[rbp - 72], esi
        jne kp_encode_LBB26_36
        and dword[_optimumEndIndex], 0
        and dword[_optimumCurrentIndex], 0
        cmp byte[_longestMatchWasFound], 0
        je kp_encode_LBB26_38
        mov eax, dword[_longestMatchLength]
        mov byte[_longestMatchWasFound], 0
        jmp kp_encode_LBB26_40
kp_encode_LBB26_36:
        mov eax, esi
        imul rax, rax, 40
        lea rdx, [_optimum]
        mov ecx, dword[rax + rdx + 16]
        mov r12d, dword[rax + rdx + 20]
        mov edx, ecx
        sub edx, esi
        mov dword[_optimumCurrentIndex], ecx
        jmp kp_encode_LBB26_192
kp_encode_LBB26_38:
        call ReadMatchDistances
kp_encode_LBB26_40:
        mov qword[rbp - 104], rax
        xor r14d, r14d
kp_encode_LBB26_41:
        movsxd r15, r12d
        cmp r14, 4
        je kp_encode_LBB26_46
        mov esi, dword[rbx]
        mov dword[rbp + 4*r14 - 224], esi
        push -1
        pop rdi
        mov edx, 273
        call GetMatchLen
        mov dword[rbp + 4*r14 - 304], eax
        test r14, r14
        je kp_encode_LBB26_44
        cmp eax, dword[rbp + 4*r15 - 304]
        jle kp_encode_LBB26_45
kp_encode_LBB26_44:
        mov r12d, r14d
kp_encode_LBB26_45:
        inc r14
        add rbx, 4
        jmp kp_encode_LBB26_41
kp_encode_LBB26_46:
        mov eax, dword[rbp + 4*r15 - 304]
        cmp eax, 128
        mov qword[rbp - 56], rax
        jae kp_encode_LBB26_47
        mov r15, qword[rbp - 104]
        cmp r15d, 128
        jae kp_encode_LBB26_49
        mov rax, qword[curin]
        mov ecx, dword[pack_pos]
        lea edx, [rcx - 1]
        mov r8b, byte[rax + rdx]
        movzx esi, byte[_state]
        xor edx, edx
        cmp esi, 7
        setae dl
        mov byte[_optimum], sil
        sub ecx, dword[_repDistances]
        add ecx, -2
        mov r12b, byte[rax + rcx]
        mov rdi, qword[rbp - 120]
        mov eax, edi
        and eax, 3
        mov rcx, rsi
        mov qword[rbp - 80], rsi
        shl ecx, 6
        add rcx, r13
        mov r14d, dword[rcx + 4*rax]
        mov eax, r14d
        and eax, -4
        lea rcx, [PriceTable]
        mov ebx, dword[rax + rcx]
        movzx esi, byte[_previousByte]
        mov byte[rbp - 72], r8b
        movzx r8d, r8b
        movzx ecx, r12b
        call CLiteralEncoder_GetPrice
        add eax, ebx
        mov dword[_optimum+52], eax
        mov byte[_optimum+41], 0
        mov rax, -4294967296
        mov qword[_optimum+56], rax
        xor eax, eax
        lea rdx, [_optimum]
kp_encode_LBB26_51:
        cmp rax, 4
        je kp_encode_LBB26_53
        mov ecx, dword[rbp + 4*rax - 224]
        mov dword[rdx + 4*rax + 24], ecx
        inc rax
        jmp kp_encode_LBB26_51
kp_encode_LBB26_47:
        lea edi, [rax - 1]
        call MovePos
        mov rdx, qword[rbp - 56]
        xor ecx, ecx
        mov qword[rbp - 72], 0
        jmp kp_encode_LBB26_192
kp_encode_LBB26_49:
        mov r12d, dword[_matchDistances+512]
        add r12d, 4
        lea edi, [r15 - 1]
        call MovePos
        xor ecx, ecx
        mov qword[rbp - 72], 0
        mov edx, r15d
        jmp kp_encode_LBB26_192
kp_encode_LBB26_53:
        mov eax, 2048
        sub eax, r14d
        and eax, -4
        lea rcx, [PriceTable]
        mov esi, dword[rax + rcx]
        lea rax, [_isRep]
        mov rdx, qword[rbp - 80]
        mov r14d, dword[rax + 4*rdx]
        mov eax, 2048
        sub eax, r14d
        and eax, -4
        mov eax, dword[rax + rcx]
        mov ebx, esi
        add eax, esi
        mov dword[rbp - 152], eax
        cmp r12b, byte[rbp - 72]
        jne kp_encode_LBB26_56
        mov rdi, qword[rbp - 80]
        mov esi, dword[rbp - 128]
        call GetRepLen1Price
        add eax, dword[rbp - 152]
        cmp eax, dword[_optimum+52]
        jae kp_encode_LBB26_56
        mov dword[_optimum+52], eax
        and dword[_optimum+60], 0
        mov byte[_optimum+41], 0
kp_encode_LBB26_56:
        cmp r15d, 1
        jg kp_encode_LBB26_58
        xor ecx, ecx
        mov r12d, dword[_optimum+60]
        mov qword[rbp - 72], 0
        push 1
        pop rax
        mov edx, eax
        jmp kp_encode_LBB26_192
kp_encode_LBB26_58:
        and r14d, -4
        lea rax, [PriceTable]
        add ebx, dword[r14 + rax]
        mov r9, qword[rbp - 56]
        cmp r15d, r9d
        mov eax, 0
        cmovle r15d, eax
        lea r14, [_optimum+92]
        lea r13, [_optimum+100]
        push 2
        pop r12
kp_encode_LBB26_59:
        cmp r12, r15
        ja kp_encode_LBB26_61
        and dword[r13 - 4], 0
        lea rax, [_matchDistances]
        mov edi, dword[rax + 4*r12]
        lea eax, [rdi + 4]
        mov dword[r13], eax
        mov esi, r12d
        mov edx, dword[rbp - 128]
        call GetPosLenPrice
        mov r9, qword[rbp - 56]
        add eax, ebx
        mov dword[r13 - 8], eax
        mov byte[r13 - 19], 0
        inc r12
        add r13, 40
        add r14, 40
        jmp kp_encode_LBB26_59
kp_encode_LBB26_61:
        cmp r15d, r9d
        cmovg r9d, r15d
kp_encode_LBB26_62:
        cmp r12, r9
        ja kp_encode_LBB26_63
        mov dword[r14], 268435455
        inc r12
        add r14, 40
        jmp kp_encode_LBB26_62
kp_encode_LBB26_63:
        xor r14d, r14d
kp_encode_LBB26_64:
        cmp r14, 4
        je kp_encode_LBB26_65
        movsxd r13, dword[rbp + 4*r14 - 304]
        lea rbx, [_optimum+100]
        push 2
        pop r12
kp_encode_LBB26_67:
        cmp r12, r13
        jg kp_encode_LBB26_71
        mov r15, r9
        mov edi, r14d
        mov esi, r12d
        mov rdx, qword[rbp - 80]
        mov ecx, dword[rbp - 128]
        call GetRepPrice
        add eax, dword[rbp - 152]
        cmp eax, dword[rbx - 8]
        jae kp_encode_LBB26_70
        mov dword[rbx - 8], eax
        and dword[rbx - 4], 0
        mov dword[rbx], r14d
        mov byte[rbx - 19], 0
kp_encode_LBB26_70:
        inc r12
        add rbx, 40
        mov r9, r15
        jmp kp_encode_LBB26_67
kp_encode_LBB26_71:
        inc r14
        jmp kp_encode_LBB26_64
kp_encode_LBB26_65:
        xor edi, edi
        mov rax, qword[rbp - 120]
        mov qword[rbp - 144], rax
        lea r13, [_isMatch]
kp_encode_LBB26_162:
        movsxd rdi, edi
        movsxd rax, r9d
        mov qword[rbp - 184], rax
        mov eax, 4094
        sub eax, edi
        lea ecx, [rdi + 2]
        imul rdx, rdi, 40
        lea rsi, [_optimum]
        lea r12, [rdx + rsi]
        add r12, 64
        mov r14, rdi
        mov qword[rbp - 56], r9
kp_encode_LBB26_72:
        mov rdx, qword[rbp - 144]
        mov r10, r14
        inc r14
        cmp r14, qword[rbp - 184]
        je kp_encode_LBB26_73
        mov r11d, edx
        mov edx, eax
        mov eax, ecx
        mov qword[rbp - 192], rdx
        mov qword[rbp - 240], rax
        imul rax, r14, 40
        lea rsi, [_optimum]
        lea r15, [rsi + rax]
        mov ecx, dword[rax + rsi + 16]
        movsxd rdx, ecx
        cmp byte[rax + rsi + 1], 0
        je kp_encode_LBB26_83
        dec rdx
        cmp byte[r15 + 2], 0
        lea r8, [kRepNextStates]
        je kp_encode_LBB26_78
        mov ecx, dword[r15 + 4]
        mov eax, dword[r15 + 8]
        mov rbx, rsi
        imul rsi, rcx, 40
        cmp eax, 4
        lea rdi, [kMatchNextStates]
        cmovb rdi, r8
        movzx esi, byte[rsi + rbx]
        movzx esi, byte[rdi + rsi]
        lea rdi, [kLiteralNextStates]
        mov sil, byte[rsi + rdi]
        cmp edx, r10d
        je kp_encode_LBB26_79
        movzx edx, sil
        jmp kp_encode_LBB26_85
kp_encode_LBB26_83:
        imul rax, rdx, 40
        mov sil, byte[rax + rsi]
        cmp edx, r10d
        lea r8, [kRepNextStates]
        jne kp_encode_LBB26_84
kp_encode_LBB26_79:
        cmp dword[r15 + 20], 0
        movzx eax, sil
        lea rcx, [kLiteralNextStates]
        lea rdx, [kShortRepNextStates]
        cmove rcx, rdx
        mov r13b, byte[rcx + rax]
kp_encode_LBB26_80:
        lea eax, [r11 + 1]
        mov qword[rbp - 144], rax
        mov byte[r15], r13b
        xor eax, eax
kp_encode_LBB26_81:
        cmp rax, 4
        je kp_encode_LBB26_96
        mov ecx, dword[rbp + 4*rax - 224]
        mov dword[r12 + 4*rax], ecx
        inc rax
        jmp kp_encode_LBB26_81
kp_encode_LBB26_96:
        mov qword[rbp - 136], r11
        mov qword[rbp - 176], r10
        call ReadMatchDistances
        cmp eax, 128
        jae kp_encode_LBB26_97
        mov dword[rbp - 260], eax
        mov qword[rbp - 72], r14
        mov r8d, dword[r15 + 12]
        mov r9, qword[curin]
        mov esi, dword[pack_pos]
        lea rcx, [r9 + rsi]
        mov r14b, byte[r9 + rsi - 1]
        movsxd rax, dword[rbp - 224]
        mov qword[rbp - 168], rax
        not rax
        mov qword[rbp - 112], rcx
        mov r10b, byte[rax + rcx - 1]
        mov rdi, qword[rbp - 144]
        mov edx, edi
        and edx, 3
        movzx eax, r13b
        mov qword[rbp - 80], rax
        shl eax, 6
        lea rcx, [_isMatch]
        add rax, rcx
        mov qword[rbp - 152], rdx
        mov r15d, dword[rax + 4*rdx]
        mov eax, r15d
        and eax, -4
        lea rcx, [PriceTable]
        mov ebx, dword[rax + rcx]
        mov dword[rbp - 200], r8d
        add ebx, r8d
        mov qword[rbp - 232], rsi
        mov qword[rbp - 88], r9
        movzx esi, byte[r9 + rsi - 2]
        xor edx, edx
        cmp r13b, 7
        setae dl
        movzx r8d, r14b
        mov byte[rbp - 96], r10b
        movzx ecx, r10b
        call CLiteralEncoder_GetPrice
        mov r11d, eax
        add r11d, ebx
        lea rbx, [_optimum]
        mov rax, qword[rbp - 176]
        lea r10, [rax + 2]
        imul rax, r10, 40
        lea r13, [rbx + rax]
        mov ebx, dword[rax + rbx + 12]
        mov edi, ebx
        cmp r11d, ebx
        jae kp_encode_LBB26_103
        mov dword[r13 + 12], r11d
        mov rax, qword[rbp - 72]
        mov dword[r13 + 16], eax
        or dword[r13 + 20], -1
        mov byte[r13 + 1], 0
        mov edi, r11d
kp_encode_LBB26_103:
        mov eax, 2048
        sub eax, r15d
        and eax, -4
        lea rcx, [PriceTable]
        mov esi, dword[rbp - 200]
        add esi, dword[rax + rcx]
        lea rax, [_isRep]
        mov rdx, qword[rbp - 80]
        mov edx, dword[rax + 4*rdx]
        mov eax, 2048
        mov qword[rbp - 344], rdx
        sub eax, edx
        and eax, -4
        mov eax, dword[rax + rcx]
        mov dword[rbp - 200], esi
        add eax, esi
        mov dword[rbp - 104], eax
        cmp byte[rbp - 96], r14b
        mov r14, qword[rbp - 72]
        mov r9, qword[rbp - 56]
        jne kp_encode_LBB26_108
        cmp dword[r13 + 16], r14d
        jae kp_encode_LBB26_106
        cmp dword[r13 + 20], 0
        je kp_encode_LBB26_108
kp_encode_LBB26_106:
        mov dword[rbp - 60], ebx
        mov ebx, edi
        mov rdi, qword[rbp - 80]
        mov rsi, qword[rbp - 152]
        mov r15, r10
        mov dword[rbp - 96], r11d
        call GetRepLen1Price
        mov r11d, dword[rbp - 96]
        mov r10, r15
        mov r9, qword[rbp - 56]
        add eax, dword[rbp - 104]
        cmp eax, ebx
        mov ebx, dword[rbp - 60]
        ja kp_encode_LBB26_108
        mov dword[r13 + 12], eax
        mov dword[r13 + 16], r14d
        and dword[r13 + 20], 0
        mov byte[r13 + 1], 0
kp_encode_LBB26_108:
        mov r8d, dword[pack_length]
        mov r15d, r8d
        mov rdi, qword[rbp - 232]
        sub r15d, edi
        inc r15d
        mov esi, 4094
        sub esi, dword[rbp - 176]
        cmp r15d, esi
        cmovl esi, r15d
        mov rdx, qword[rbp - 192]
        lea eax, [rdx - 1]
        mov rcx, qword[rbp - 240]
        inc ecx
        add r12, 40
        cmp esi, 2
        lea r13, [_isMatch]
        jl kp_encode_LBB26_72
        jmp kp_encode_LBB26_109
kp_encode_LBB26_78:
        imul rax, rdx, 40
        movzx eax, byte[rax + rsi]
        lea rcx, [kLiteralNextStates]
        mov sil, byte[rax + rcx]
        mov ecx, edx
        cmp edx, r10d
        je kp_encode_LBB26_79
kp_encode_LBB26_84:
        mov eax, dword[r15 + 20]
        movzx edx, sil
        cmp eax, 3
        jg kp_encode_LBB26_86
kp_encode_LBB26_85:
        add rdx, r8
        jmp kp_encode_LBB26_87
kp_encode_LBB26_86:
        lea rsi, [kMatchNextStates]
        add rdx, rsi
kp_encode_LBB26_87:
        lea rsi, [_optimum]
        mov r13b, byte[rdx]
        movsxd rcx, ecx
        imul rdx, rcx, 40
        lea rcx, [rsi + rdx]
        cmp eax, 3
        jg kp_encode_LBB26_93
        movsxd rsi, eax
        mov esi, dword[rcx + 4*rsi + 24]
        mov dword[rbp - 224], esi
        test eax, eax
        mov esi, 0
        cmovle eax, esi
        xor esi, esi
kp_encode_LBB26_89:
        cmp rax, rsi
        je kp_encode_LBB26_90
        mov edi, dword[rcx + 4*rsi + 24]
        mov dword[rbp + 4*rsi - 220], edi
        inc rsi
        jmp kp_encode_LBB26_89
kp_encode_LBB26_93:
        add eax, -4
        mov dword[rbp - 224], eax
        xor eax, eax
kp_encode_LBB26_94:
        cmp rax, 3
        je kp_encode_LBB26_80
        mov edx, dword[rcx + 4*rax + 24]
        mov dword[rbp + 4*rax - 220], edx
        inc rax
        jmp kp_encode_LBB26_94
kp_encode_LBB26_90:
        lea rcx, [_optimum]
        add rcx, rdx
        add rcx, 28
kp_encode_LBB26_91:
        cmp rax, 3
        je kp_encode_LBB26_80
        mov edx, dword[rcx + 4*rax]
        mov dword[rbp + 4*rax - 220], edx
        inc rax
        jmp kp_encode_LBB26_91
kp_encode_LBB26_109:
        mov rax, qword[rbp - 88]
        add rax, rdi
        dec rax
        mov qword[rbp - 88], rax
        mov eax, 128
        cmp esi, eax
        mov ecx, 128
        cmovb ecx, esi
        mov qword[rbp - 280], rcx
        cmp edx, r15d
        cmovl r15d, edx
        cmp r15d, eax
        mov eax, 128
        cmovb eax, r15d
        mov qword[rbp - 160], rax
        cmp r11d, ebx
        mov dword[rbp - 60], esi
        mov qword[rbp - 312], r8
        jb kp_encode_LBB26_110
        cmp esi, 2
        mov rdx, 4294967296
        mov r12, qword[rbp - 112]
        je kp_encode_LBB26_112
        mov r14, qword[rbp - 168]
        neg r14d
        mov eax, r8d
        sub eax, edi
        inc eax
        mov rcx, qword[rbp - 192]
        cmp ecx, eax
        cmovl eax, ecx
        mov ecx, 128
        cmp rax, rcx
        cmovae rax, rcx
        push 1
        pop rcx
        mov rsi, qword[rbp - 88]
kp_encode_LBB26_114:
        cmp rax, rcx
        je kp_encode_LBB26_115
        mov dl, byte[r12 + rcx - 1]
        lea esi, [r14 + rcx]
        dec esi
        movsxd rsi, esi
        mov rdi, qword[rbp - 88]
        cmp dl, byte[rdi + rsi]
        mov rsi, qword[rbp - 88]
        jne kp_encode_LBB26_118
        inc rcx
        mov rdx, 4294967296
        jmp kp_encode_LBB26_114
kp_encode_LBB26_115:
        mov r14, qword[rbp - 160]
        mov rcx, r14
        jmp kp_encode_LBB26_119
kp_encode_LBB26_112:
        mov r14d, r9d
        jmp kp_encode_LBB26_128
kp_encode_LBB26_110:
        mov r14d, r9d
        jmp kp_encode_LBB26_127
kp_encode_LBB26_118:
        mov r14d, ecx
        mov rdx, 4294967296
kp_encode_LBB26_119:
        cmp rcx, 3
        jb kp_encode_LBB26_120
        lea esi, [r14 - 1]
        lea rax, [kLiteralNextStates]
        mov rcx, qword[rbp - 80]
        movzx eax, byte[rcx + rax]
        mov r8, qword[rbp - 136]
        and r8d, 3
        xor r8d, 2
        mov edi, eax
        shl edi, 6
        add rdi, r13
        mov edx, 2048
        mov rcx, r8
        sub edx, dword[rdi + 4*r8]
        and edx, -4
        mov r8d, 2048
        lea rdi, [_isRep]
        sub r8d, dword[rdi + 4*rax]
        lea rdi, [PriceTable]
        mov r12d, dword[rdx + rdi]
        and r8d, -4
        mov r8d, dword[r8 + rdi]
        lea r13d, [rsi + r10]
        mov edx, r9d
        imul rdx, rdx, 40
        lea rdi, [_optimum]
        add rdx, rdi
        add rdx, 52
        mov edi, r9d
kp_encode_LBB26_122:
        cmp r13d, edi
        jle kp_encode_LBB26_124
        mov dword[rdx], 268435455
        add rdx, 40
        inc edi
        jmp kp_encode_LBB26_122
kp_encode_LBB26_120:
        mov r14d, r9d
        jmp kp_encode_LBB26_129
kp_encode_LBB26_124:
        mov qword[rbp - 96], r10
        add r14d, dword[rbp - 72]
        cmp r9d, r14d
        cmovg r14d, r9d
        add r12d, r11d
        add r12d, r8d
        movzx edx, al
        xor edi, edi
        call GetRepPrice
        add eax, r12d
        movsxd rcx, r13d
        imul rcx, rcx, 40
        lea rdx, [_optimum]
        cmp eax, dword[rcx + rdx + 12]
        jae kp_encode_LBB26_126
        add rcx, rdx
        mov dword[rcx + 12], eax
        mov rax, qword[rbp - 96]
        mov dword[rcx + 16], eax
        and dword[rcx + 20], 0
        mov word[rcx + 1], 1
kp_encode_LBB26_126:
        lea r13, [_isMatch]
kp_encode_LBB26_127:
        mov rdx, 4294967296
        mov r12, qword[rbp - 112]
kp_encode_LBB26_128:
        mov rsi, qword[rbp - 88]
kp_encode_LBB26_129:
        mov rax, qword[rbp - 176]
        add eax, 2
        mov qword[rbp - 176], rax
        movsxd rax, dword[rbp - 72]
        mov qword[rbp - 184], rax
        mov rcx, qword[rbp - 160]
        cmp rcx, 3
        push 2
        pop rax
        cmovae rax, rcx
        mov qword[rbp - 320], rax
        movsxd rax, r15d
        mov qword[rbp - 328], rax
        mov r8b, byte[rsi]
        xor edi, edi
        mov r9d, r14d
        mov r14d, dword[rbp - 60]
        mov byte[rbp - 41], r8b
kp_encode_LBB26_130:
        cmp rdi, 4
        je kp_encode_LBB26_159
        movsxd r10, dword[rbp + 4*rdi - 224]
        mov rax, r10
        not rax
        cmp r8b, byte[rsi + rax]
        jne kp_encode_LBB26_158
        mov cl, byte[r12]
        cmp cl, byte[rax + r12]
        jne kp_encode_LBB26_158
        inc r10d
        movsxd rcx, r10d
        mov rax, r12
        mov qword[rbp - 168], rcx
        sub rax, rcx
        push 3
        pop rbx
        mov rsi, qword[rbp - 280]
        mov qword[rbp - 336], r10
kp_encode_LBB26_134:
        lea r13, [rbx - 1]
        cmp r13, rsi
        jae kp_encode_LBB26_135
        mov cl, byte[r12 + rbx - 2]
        cmp cl, byte[rax + rbx - 2]
        jne kp_encode_LBB26_136
        inc rbx
        jmp kp_encode_LBB26_134
kp_encode_LBB26_135:
        mov r13, qword[rbp - 320]
kp_encode_LBB26_136:
        mov qword[rbp - 136], r13
        lea rsi, [_optimum]
        mov qword[rbp - 96], rdi
kp_encode_LBB26_137:
        mov rax, qword[rbp - 184]
        lea r12, [rax + r13]
        mov eax, r9d
        imul rcx, rax, 40
        lea r15, [rcx + rsi]
        add r15, 52
        mov r14d, r9d
        mov rsi, rax
        shl rax, 32
kp_encode_LBB26_138:
        mov rcx, rax
        sar rcx, 32
        cmp rcx, r12
        jge kp_encode_LBB26_142
        inc rsi
        mov dword[r15], 268435455
        add r15, 40
        add rax, rdx
        inc r14d
        jmp kp_encode_LBB26_138
kp_encode_LBB26_142:
        mov qword[rbp - 56], rsi
        mov esi, r13d
        mov rdx, qword[rbp - 80]
        mov rcx, qword[rbp - 152]
        call GetRepPrice
        mov rdi, qword[rbp - 96]
        add eax, dword[rbp - 104]
        imul rcx, r12, 40
        lea rsi, [_optimum]
        cmp eax, dword[rcx + rsi + 12]
        jae kp_encode_LBB26_144
        add rcx, rsi
        mov dword[rcx + 12], eax
        mov rax, qword[rbp - 72]
        mov dword[rcx + 16], eax
        mov dword[rcx + 20], edi
        mov byte[rcx + 1], 0
kp_encode_LBB26_144:
        cmp r13, 2
        lea r13, [r13 - 1]
        mov rdx, 4294967296
        mov r9, qword[rbp - 56]
        jg kp_encode_LBB26_137
        mov rax, qword[rbp - 136]
        mov r8d, eax
        not r8d
        lea r13d, [rax + 129]
        mov eax, dword[rbp - 60]
        cmp r13d, eax
        cmovl eax, r13d
        cdqe
        mov rcx, qword[rbp - 328]
        cmp rcx, r13
        cmovl r13, rcx
        cmp r13, rbx
        cmovle r13, rbx
        mov rsi, qword[rbp - 88]
        mov rcx, rsi
        sub rcx, qword[rbp - 168]
kp_encode_LBB26_146:
        cmp rbx, rax
        jge kp_encode_LBB26_149
        mov dl, byte[rsi + rbx]
        cmp dl, byte[rcx + rbx]
        jne kp_encode_LBB26_148
        inc rbx
        mov rdx, 4294967296
        jmp kp_encode_LBB26_146
kp_encode_LBB26_148:
        mov r13, rbx
        mov rdx, 4294967296
kp_encode_LBB26_149:
        add r8d, r13d
        cmp r8d, 1
        jle kp_encode_LBB26_150
        lea rax, [kRepNextStates]
        mov rdx, qword[rbp - 80]
        movzx eax, byte[rdx + rax]
        mov qword[rbp - 168], rax
        mov rax, qword[rbp - 144]
        mov r12, qword[rbp - 136]
        add eax, r12d
        mov dword[rbp - 244], eax
        mov ebx, eax
        and ebx, 3
        mov esi, r12d
        mov rcx, qword[rbp - 152]
        mov dword[rbp - 256], r8d
        call GetRepPrice
        mov dword[rbp - 252], eax
        mov rax, qword[rbp - 168]
        shl eax, 6
        lea rcx, [_isMatch]
        add rax, rcx
        mov eax, dword[rax + 4*rbx]
        and eax, -4
        lea rbx, [PriceTable]
        mov eax, dword[rax + rbx]
        mov dword[rbp - 248], eax
        mov eax, r12d
        mov rdx, qword[rbp - 88]
        movzx esi, byte[rdx + rax - 1]
        mov ecx, r12d
        sub ecx, dword[rbp - 336]
        movsxd rcx, ecx
        movzx ecx, byte[rdx + rcx]
        movzx r8d, byte[rdx + rax]
        mov edi, dword[rbp - 244]
        push 1
        pop rdx
        call CLiteralEncoder_GetPrice
        mov r9, qword[rbp - 56]
        lea rcx, [kLiteralNextStates]
        mov rdx, qword[rbp - 168]
        movzx edx, byte[rdx + rcx]
        mov rcx, qword[rbp - 144]
        add ecx, r12d
        inc ecx
        and ecx, 3
        mov esi, edx
        shl esi, 6
        lea rdi, [_isMatch]
        add rsi, rdi
        mov edi, 2048
        sub edi, dword[rsi + 4*rcx]
        and edi, -4
        mov r8d, 2048
        lea rsi, [_isRep]
        sub r8d, dword[rsi + 4*rdx]
        mov r10d, dword[rdi + rbx]
        and r8d, -4
        mov edi, dword[r8 + rbx]
        mov esi, dword[rbp - 256]
        add r13d, dword[rbp - 72]
kp_encode_LBB26_152:
        cmp r13d, r14d
        jle kp_encode_LBB26_154
        mov dword[r15], 268435455
        add r15, 40
        inc r14d
        jmp kp_encode_LBB26_152
kp_encode_LBB26_150:
        lea r13, [_isMatch]
        mov r12, qword[rbp - 112]
        mov r14d, dword[rbp - 60]
        jmp kp_encode_LBB26_157
kp_encode_LBB26_154:
        cmp r9d, r13d
        cmovle r9d, r13d
        mov r14, r9
        mov ebx, dword[rbp - 252]
        add ebx, dword[rbp - 104]
        add ebx, dword[rbp - 248]
        add ebx, eax
        add ebx, r10d
        add ebx, edi
        movzx edx, dl
        xor edi, edi
        call GetRepPrice
        add eax, ebx
        movsxd rcx, r13d
        imul rcx, rcx, 40
        lea rdx, [_optimum]
        cmp eax, dword[rcx + rdx + 12]
        jae kp_encode_LBB26_155
        add rcx, rdx
        mov dword[rcx + 12], eax
        mov rax, qword[rbp - 176]
        mov rdx, qword[rbp - 136]
        add eax, edx
        mov dword[rcx + 16], eax
        and dword[rcx + 20], 0
        mov word[rcx + 1], 257
        mov rax, qword[rbp - 72]
        mov dword[rcx + 4], eax
        mov rdi, qword[rbp - 96]
        mov dword[rcx + 8], edi
        lea r13, [_isMatch]
        mov rdx, 4294967296
        mov r9, r14
        mov r12, qword[rbp - 112]
        mov r14d, dword[rbp - 60]
        mov rsi, qword[rbp - 88]
kp_encode_LBB26_157:
        mov r8b, byte[rbp - 41]
        jmp kp_encode_LBB26_158
kp_encode_LBB26_155:
        lea r13, [_isMatch]
        mov rdx, 4294967296
        mov r9, r14
        mov r12, qword[rbp - 112]
        mov r14d, dword[rbp - 60]
        mov rsi, qword[rbp - 88]
        mov r8b, byte[rbp - 41]
        mov rdi, qword[rbp - 96]
kp_encode_LBB26_158:
        inc rdi
        jmp kp_encode_LBB26_130
kp_encode_LBB26_159:
        mov esi, dword[rbp - 260]
        mov rax, qword[rbp - 280]
        cmp esi, eax
        cmovl eax, esi
        cmp eax, 2
        mov rdi, qword[rbp - 72]
        mov r15, qword[rbp - 160]
        jl kp_encode_LBB26_162
        mov r8, rax
        jne kp_encode_LBB26_163
        cmp dword[_matchDistances+8], 128
        jae kp_encode_LBB26_162
kp_encode_LBB26_163:
        mov rcx, qword[rbp - 344]
        and ecx, -4
        lea rax, [PriceTable]
        mov eax, dword[rcx + rax]
        mov dword[rbp - 136], eax
        lea eax, [r8 + rdi]
        mov ecx, r9d
        imul rcx, rcx, 40
        lea rdx, [_optimum]
        add rcx, rdx
        add rcx, 52
        mov edx, r9d
kp_encode_LBB26_164:
        cmp eax, edx
        jle kp_encode_LBB26_165
        mov dword[rcx], 268435455
        add rcx, 40
        inc edx
        jmp kp_encode_LBB26_164
kp_encode_LBB26_165:
        cmp esi, r15d
        mov eax, r15d
        cmovl eax, esi
        add eax, dword[rbp - 72]
        cmp r9d, eax
        cmovg eax, r9d
        mov ecx, dword[rbp - 136]
        add ecx, dword[rbp - 200]
        mov dword[rbp - 136], ecx
        cmp r15d, esi
        cmovae r15d, esi
        mov rdi, qword[rbp - 312]
        sub edi, dword[rbp - 232]
        inc edi
        mov rcx, qword[rbp - 192]
        cmp ecx, edi
        cmovl edi, ecx
        cmp esi, edi
        mov ecx, edi
        cmovb ecx, esi
        mov rdx, qword[rbp - 240]
        add ecx, edx
        mov qword[rbp - 104], rcx
        mov ecx, esi
        cmp rcx, rdi
        cmovb rdi, rcx
        mov ecx, 128
        cmp rdi, rcx
        cmovae rdi, rcx
        lea ecx, [rdi + rdx]
        mov qword[rbp - 96], rcx
        add r12, rdi
        mov ecx, r8d
        mov qword[rbp - 200], rcx
        mov r9d, eax
kp_encode_LBB26_166:
        cmp r15, 2
        jl kp_encode_LBB26_167
        mov qword[rbp - 56], r9
        lea rax, [_matchDistances]
        mov r13d, dword[rax + 4*r15]
        mov edi, r13d
        mov esi, r15d
        mov rdx, qword[rbp - 152]
        call GetPosLenPrice
        mov r8d, eax
        add r8d, dword[rbp - 136]
        mov rax, qword[rbp - 184]
        add rax, r15
        imul rax, rax, 40
        lea rcx, [_optimum]
        cmp r8d, dword[rax + rcx + 12]
        jae kp_encode_LBB26_170
        add rax, rcx
        mov dword[rax + 12], r8d
        mov rcx, qword[rbp - 72]
        mov dword[rax + 16], ecx
        lea ecx, [r13 + 4]
        mov dword[rax + 20], ecx
        mov byte[rax + 1], 0
kp_encode_LBB26_170:
        cmp r15, qword[rbp - 200]
        mov rdi, qword[rbp - 56]
        je kp_encode_LBB26_173
        lea rax, [_matchDistances]
        cmp r13d, dword[rax + 4*r15 + 4]
        jne kp_encode_LBB26_173
        mov r13d, edi
        jmp kp_encode_LBB26_186
kp_encode_LBB26_173:
        lea rax, [r15 + 1]
        lea edx, [r13 + 1]
        sub eax, -128
        cmp eax, r14d
        cmovge eax, r14d
        movsxd rcx, eax
        movsxd rax, edx
        mov rdx, r12
        sub rdx, rax
        xor r14d, r14d
kp_encode_LBB26_174:
        lea rsi, [r15 + r14]
        inc rsi
        cmp rsi, rcx
        jge kp_encode_LBB26_177
        mov sil, byte[r12 + r14]
        cmp sil, byte[rdx + r14]
        jne kp_encode_LBB26_177
        inc r14
        jmp kp_encode_LBB26_174
kp_encode_LBB26_177:
        cmp r14d, 2
        jl kp_encode_LBB26_178
        mov dword[rbp - 192], r8d
        mov qword[rbp - 232], r13
        mov qword[rbp - 112], r12
        mov rcx, qword[rbp - 104]
        add rcx, r14
        mov qword[rbp - 240], rcx
        lea rcx, [kMatchNextStates]
        mov rdx, qword[rbp - 80]
        movzx ebx, byte[rdx + rcx]
        mov rcx, qword[rbp - 144]
        lea edi, [rcx + r15]
        mov ecx, edi
        and ecx, 3
        mov edx, ebx
        shl edx, 6
        mov r13, r15
        lea r15, [_isMatch]
        add rdx, r15
        mov ecx, dword[rdx + 4*rcx]
        and ecx, -4
        lea r15, [PriceTable]
        mov r12d, dword[rcx + r15]
        mov rdx, qword[rbp - 88]
        movzx esi, byte[rdx + r13 - 1]
        mov rcx, r13
        sub rcx, rax
        movzx ecx, byte[rdx + rcx]
        movzx r8d, byte[rdx + r13]
        push 1
        pop rdx
        call CLiteralEncoder_GetPrice
        mov r10, qword[rbp - 56]
        lea rcx, [kLiteralNextStates]
        movzx edx, byte[rbx + rcx]
        lea rbx, [_optimum]
        mov qword[rbp - 160], r13
        mov rcx, qword[rbp - 144]
        add ecx, r13d
        inc ecx
        and ecx, 3
        mov esi, edx
        shl esi, 6
        lea rdi, [_isMatch]
        add rsi, rdi
        mov edi, 2048
        sub edi, dword[rsi + 4*rcx]
        and edi, -4
        mov r8d, 2048
        lea rsi, [_isRep]
        sub r8d, dword[rsi + 4*rdx]
        mov esi, dword[rdi + r15]
        and r8d, -4
        mov edi, dword[r8 + r15]
        mov r8, qword[rbp - 96]
        lea r15, [r8 + r14]
        mov r8d, r10d
        imul r8, r8, 40
        add r8, rbx
        add r8, 52
        mov r9d, r10d
kp_encode_LBB26_180:
        cmp r15d, r9d
        jle kp_encode_LBB26_182
        mov dword[r8], 268435455
        add r8, 40
        inc r9d
        jmp kp_encode_LBB26_180
kp_encode_LBB26_178:
        mov r13d, edi
        jmp kp_encode_LBB26_185
kp_encode_LBB26_182:
        mov r13, qword[rbp - 240]
        cmp r10d, r13d
        cmovg r13d, r10d
        add r12d, dword[rbp - 192]
        add r12d, eax
        add r12d, esi
        add r12d, edi
        movzx edx, dl
        xor edi, edi
        mov esi, r14d
        call GetRepPrice
        add eax, r12d
        movsxd rcx, r15d
        imul rcx, rcx, 40
        lea rdx, [_optimum]
        cmp eax, dword[rcx + rdx + 12]
        jae kp_encode_LBB26_183
        add rcx, rdx
        mov dword[rcx + 12], eax
        mov rax, qword[rbp - 176]
        mov r15, qword[rbp - 160]
        add eax, r15d
        mov dword[rcx + 16], eax
        and dword[rcx + 20], 0
        mov word[rcx + 1], 257
        mov rax, qword[rbp - 72]
        mov dword[rcx + 4], eax
        mov rax, qword[rbp - 232]
        add eax, 4
        mov dword[rcx + 8], eax
        mov r12, qword[rbp - 112]
kp_encode_LBB26_185:
        mov r14d, dword[rbp - 60]
        jmp kp_encode_LBB26_186
kp_encode_LBB26_183:
        mov r12, qword[rbp - 112]
        mov r14d, dword[rbp - 60]
        mov r15, qword[rbp - 160]
kp_encode_LBB26_186:
        dec r15
        dec qword[rbp - 104]
        dec qword[rbp - 96]
        dec r12
        mov r9d, r13d
        jmp kp_encode_LBB26_166
kp_encode_LBB26_167:
        lea r13, [_isMatch]
        mov rdi, qword[rbp - 72]
        jmp kp_encode_LBB26_162
kp_encode_LBB26_73:
        mov r14d, r9d
        jmp kp_encode_LBB26_98
kp_encode_LBB26_97:
        mov dword[_longestMatchLength], eax
        mov byte[_longestMatchWasFound], 1
        lea r13, [_isMatch]
kp_encode_LBB26_98:
        lea rcx, [_optimum]
        mov dword[_optimumEndIndex], r14d
        mov eax, r14d
        imul rax, rax, 40
        mov esi, dword[rax + rcx + 16]
        mov eax, dword[rax + rcx + 20]
        mov ecx, r14d
kp_encode_LBB26_99:
        mov edx, ecx
        mov ecx, esi
        mov esi, edx
        imul r8, rsi, 40
        mov esi, ecx
        imul rdi, rsi, 40
        lea r11, [_optimum]
        add rdi, r11
        cmp byte[r8 + r11 + 1], 0
        je kp_encode_LBB26_100
        add r8, r11
        mov byte[rdi + 1], 0
        lea esi, [rcx - 1]
        cmp byte[r8 + 2], 0
        je kp_encode_LBB26_189
        mov r9d, esi
        imul r9, r9, 40
        mov byte[r9 + r11 + 1], 0
        mov r8, qword[r8 + 4]
        mov qword[r9 + r11 + 16], r8
kp_encode_LBB26_189:
        push -1
        pop r8
        jmp kp_encode_LBB26_190
kp_encode_LBB26_100:
        mov esi, dword[rdi + 16]
        mov r8d, dword[rdi + 20]
kp_encode_LBB26_190:
        mov dword[rdi + 20], eax
        mov dword[rdi + 16], edx
        mov eax, r8d
        test ecx, ecx
        jne kp_encode_LBB26_99
        mov qword[rbp - 72], r14
        mov r12d, dword[_optimum+20]
        mov ecx, dword[_optimum+16]
        mov dword[_optimumCurrentIndex], ecx
        mov edx, ecx
kp_encode_LBB26_192:
        mov dword[rbp - 96], ecx
        movzx eax, byte[_state]
        mov r14, qword[rbp - 120]
        and r14d, 3
        mov qword[rbp - 104], rax
        shl eax, 6
        add rax, r13
        mov ecx, r14d
        lea rdi, [rax + 4*rcx]
        mov qword[rbp - 56], rdx
        cmp edx, 1
        jne kp_encode_LBB26_203
        cmp r12d, -1
        jne kp_encode_LBB26_203
        xor esi, esi
        call CMyBitEncoder_Encode
        mov eax, dword[_additionalOffset]
        mov rbx, qword[curin]
        mov r14d, dword[pack_pos]
        mov dword[rbp - 184], eax
        sub r14d, eax
        mov al, byte[rbx + r14]
        mov byte[rbp - 144], al
        movzx r15d, al
        movzx esi, byte[_previousByte]
        mov rdi, qword[rbp - 120]
        call CLiteralEncoder_GetSubCoder
        mov rdi, rax
        cmp byte[rbp - 104], 7
        jae kp_encode_LBB26_195
        mov esi, r15d
        call CLiteralEncoder2_Encode
kp_encode_LBB26_202:
        lea rax, [kLiteralNextStates]
        mov rcx, qword[rbp - 104]
        mov al, byte[rcx + rax]
        mov byte[_state], al
        lea rbx, [_repDistances]
        lea r13, [_isMatch]
        mov rsi, qword[rbp - 56]
        mov r15d, dword[rbp - 184]
        mov al, byte[rbp - 144]
        jmp kp_encode_LBB26_226
kp_encode_LBB26_203:
        push 1
        pop rbx
        mov esi, ebx
        call CMyBitEncoder_Encode
        lea rax, [_isRep]
        mov r15, qword[rbp - 104]
        lea rdi, [rax + 4*r15]
        cmp r12d, 3
        ja kp_encode_LBB26_216
        mov esi, ebx
        call CMyBitEncoder_Encode
        lea rax, [_isRepG0]
        lea rdi, [rax + 4*r15]
        test r12d, r12d
        je kp_encode_LBB26_205
        mov esi, ebx
        call CMyBitEncoder_Encode
        lea rax, [_isRepG1]
        lea rdi, [rax + 4*r15]
        cmp r12d, 1
        jne kp_encode_LBB26_208
        xor esi, esi
        jmp kp_encode_LBB26_209
kp_encode_LBB26_216:
        xor esi, esi
        call CMyBitEncoder_Encode
        lea rax, [kMatchNextStates]
        mov al, byte[r15 + rax]
        mov byte[_state], al
        mov rbx, qword[rbp - 56]
        lea esi, [rbx - 2]
        lea rdi, [_lenEncoder]
        mov edx, dword[rbp - 128]
        call CPriceTableEncoder_Encode
        add r12d, -4
        mov edi, r12d
        call GetPosSlot
        cmp ebx, 5
        push 5
        pop rcx
        cmovb ecx, ebx
        mov r14d, eax
        add ecx, -2
        imul rdi, rcx, 1028
        lea rax, [_posSlotEncoder]
        add rdi, rax
        mov esi, r14d
        call CBitTreeEncoder_Encode
        cmp r14d, 4
        jb kp_encode_LBB26_221
        mov esi, r14d
        shr esi, 1
        lea ecx, [rsi - 1]
        mov eax, r14d
        and eax, 1
        or eax, 2
        shl eax, cl
        mov r15d, r12d
        sub r15d, eax
        cmp r14d, 13
        ja kp_encode_LBB26_219
        mov eax, eax
        lea rdx, [_posEncoders]
        lea rdi, [rdx + 4*rax]
        shl r14d, 2
        sub rdi, r14
        add rdi, -4
        mov esi, ecx
        mov edx, r15d
        call ReverseBitTreeEncode
        jmp kp_encode_LBB26_221
kp_encode_LBB26_195:
        mov dword[rbp - 80], r15d
        mov eax, dword[_repDistances]
        not eax
        add r14d, eax
        movzx eax, byte[rbx + r14]
        mov dword[rbp - 152], eax
        push 6
        pop rax
        push 8
        pop r14
        push 1
        pop rcx
        mov r13d, ecx
        mov qword[rbp - 128], rdi
kp_encode_LBB26_196:
        mov r12d, eax
        test r14d, r14d
        mov eax, dword[rbp - 80]
        je kp_encode_LBB26_202
        dec r14d
        xor r15d, r15d
        bt eax, r14d
        setb r15b
        xor ebx, ebx
        mov eax, dword[rbp - 152]
        bt eax, r14d
        setb bl
        mov eax, ebx
        shl eax, 8
        add eax, r13d
        add eax, 256
        mov rcx, qword[rbp - 128]
        lea rdi, [rcx + 4*rax]
        mov esi, r15d
        call CMyBitEncoder_Encode
        lea r13d, [r15 + 2*r13]
        lea eax, [r12 - 1]
        cmp ebx, r15d
        je kp_encode_LBB26_196
        mov ebx, dword[rbp - 80]
kp_encode_LBB26_199:
        cmp r12d, -1
        je kp_encode_LBB26_202
        xor r15d, r15d
        bt ebx, r12d
        setb r15b
        mov eax, r13d
        mov rcx, qword[rbp - 128]
        lea rdi, [rcx + 4*rax]
        mov esi, r15d
        call CMyBitEncoder_Encode
        lea r13d, [r15 + 2*r13]
        dec r12d
        jmp kp_encode_LBB26_199
kp_encode_LBB26_205:
        xor esi, esi
        call CMyBitEncoder_Encode
        mov eax, r15d
        shl eax, 6
        lea rcx, [_isRep0Long]
        add rax, rcx
        lea rdi, [rax + 4*r14]
        xor esi, esi
        mov r14, qword[rbp - 56]
        cmp r14d, 1
        setne sil
        call CMyBitEncoder_Encode
        lea rbx, [_repDistances]
        jmp kp_encode_LBB26_210
kp_encode_LBB26_208:
        mov esi, ebx
        call CMyBitEncoder_Encode
        lea rax, [_isRepG2]
        lea rdi, [rax + 4*r15]
        lea esi, [r12 - 2]
kp_encode_LBB26_209:
        call CMyBitEncoder_Encode
        lea rbx, [_repDistances]
        mov r14, qword[rbp - 56]
kp_encode_LBB26_210:
        lea rax, [kShortRepNextStates]
        cmp r14d, 1
        mov rsi, r14
        je kp_encode_LBB26_212
        add esi, -2
        lea rdi, [_repMatchLenEncoder]
        mov edx, dword[rbp - 128]
        call CPriceTableEncoder_Encode
        mov rsi, qword[rbp - 56]
        lea rax, [kRepNextStates]
kp_encode_LBB26_212:
        mov rcx, qword[rbp - 104]
        mov al, byte[rax + rcx]
        mov byte[_state], al
        test r12d, r12d
        je kp_encode_LBB26_225
        mov eax, r12d
        lea rcx, [rbx + 4*rax]
        mov r12d, dword[rcx]
kp_encode_LBB26_214:
        dec rax
        cmp rax, -1
        je kp_encode_LBB26_224
        mov edx, eax
        mov edx, dword[rbx + 4*rdx]
        mov dword[rcx], edx
        add rcx, -4
        jmp kp_encode_LBB26_214
kp_encode_LBB26_219:
        mov edi, r15d
        shr edi, 4
        add esi, -5
        call RangeEncoder_EncodeDirectBits
        and r15d, 15
        lea rdi, [_posAlignEncoder]
        mov esi, r15d
        call CBitTreeEncoder_ReverseEncode
        dec dword[_alignPriceCount]
        jne kp_encode_LBB26_221
        call FillAlignPrices
kp_encode_LBB26_221:
        push 2
        pop rax
        lea rbx, [_repDistances]
        mov rsi, qword[rbp - 56]
kp_encode_LBB26_222:
        cmp rax, -1
        je kp_encode_LBB26_224
        mov ecx, eax
        mov ecx, dword[rbx + 4*rcx]
        mov dword[rbx + 4*rax + 4], ecx
        dec rax
        jmp kp_encode_LBB26_222
kp_encode_LBB26_224:
        mov dword[_repDistances], r12d
kp_encode_LBB26_225:
        mov r15d, dword[_additionalOffset]
        mov eax, r15d
        not eax
        add eax, esi
        mov rcx, qword[curin]
        add eax, dword[pack_pos]
        mov al, byte[rcx + rax]
kp_encode_LBB26_226:
        mov byte[_previousByte], al
        mov eax, r15d
        sub eax, esi
        mov dword[_additionalOffset], eax
        mov eax, esi
        mov rcx, qword[rbp - 120]
        add rcx, rax
        mov qword[nowPos64], rcx
        mov qword[rbp - 120], rcx
        mov rax, rcx
        sub rax, qword[lastPosSlotFillingPos]
        cmp rax, 512
        mov r14, qword[rbp - 352]
        jb kp_encode_LBB26_228
        call FillPosSlotPrices
        call FillDistancesPrices
        mov rsi, qword[rbp - 56]
        mov rax, qword[rbp - 120]
        mov qword[lastPosSlotFillingPos], rax
kp_encode_LBB26_228:
        cmp r15d, esi
        mov esi, dword[rbp - 96]
        jne kp_encode_LBB26_35
        mov eax, dword[pack_length]
        cmp eax, dword[pack_pos]
        je kp_encode_LBB26_233
        mov rax, qword[rbp - 120]
        sub rax, r14
        cmp rax, 4096
        jb kp_encode_LBB26_35
        mov byte[_finished], 0
        mov ecx, dword[rbp - 204]
        inc ecx
        xor eax, eax
        mov dword[rbp - 204], ecx
        test cl, 15
        jne kp_encode_LBB26_28
        push 15
        pop rdi
        xor esi, esi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov al, byte[_finished]
        jmp kp_encode_LBB26_28
kp_encode_LBB26_233:
        call RangeEncoder_FlushData
kp_encode_LBB26_234:
        mov eax, dword[curout]
        sub eax, dword[rbp - 272]
        add rsp, 312
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
FillPosSlotPrices:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov eax, dword[_distTableSize]
        cmp eax, 14
        push 14
        pop r12
        cmovb r12d, eax
        sub eax, r12d
        mov dword[rbp - 48], eax
        mov eax, r12d
        shl eax, 5
        mov dword[rbp - 44], eax
        lea r13, [_posSlotPrices]
        lea rax, [4*r12]
        add rax, r13
        mov qword[rbp - 56], rax
        xor eax, eax
        mov qword[rbp - 64], r12
kp_encode_LBB27_1:
        cmp rax, 4
        je kp_encode_LBB27_8
        mov qword[rbp - 72], rax
        imul rbx, rax, 1028
        lea rax, [_posSlotEncoder]
        add rbx, rax
        mov r15d, dword[rbp - 48]
        xor r14d, r14d
kp_encode_LBB27_3:
        cmp r12, r14
        je kp_encode_LBB27_4
        mov rdi, rbx
        mov esi, r14d
        call CBitTreeEncoder_GetPrice
        mov dword[r13 + 4*r14], eax
        inc r14
        inc r15d
        jmp kp_encode_LBB27_3
kp_encode_LBB27_4:
        mov qword[rbp - 80], r13
        mov r13d, r15d
        mov r14, r12
        mov r12, qword[rbp - 56]
        mov r15d, dword[rbp - 44]
kp_encode_LBB27_5:
        cmp r13, r14
        je kp_encode_LBB27_7
        mov rdi, rbx
        mov esi, r14d
        call CBitTreeEncoder_GetPrice
        mov ecx, r15d
        and ecx, -64
        add eax, ecx
        add eax, -320
        mov dword[r12], eax
        inc r14
        add r15d, 32
        add r12, 4
        jmp kp_encode_LBB27_5
kp_encode_LBB27_7:
        mov rax, qword[rbp - 72]
        inc rax
        mov r13, qword[rbp - 80]
        mov ecx, 256
        add r13, rcx
        add qword[rbp - 56], rcx
        mov r12, qword[rbp - 64]
        jmp kp_encode_LBB27_1
kp_encode_LBB27_8:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
FillDistancesPrices:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea r13, [_posSlotPrices]
        lea r15, [_distancesPrices]
        xor r12d, r12d
kp_encode_LBB28_1:
        cmp r12, 4
        je kp_encode_LBB28_8
        xor eax, eax
kp_encode_LBB28_3:
        cmp rax, 4
        je kp_encode_LBB28_4
        mov ecx, dword[r13 + 4*rax]
        mov dword[r15 + 4*rax], ecx
        inc rax
        jmp kp_encode_LBB28_3
kp_encode_LBB28_4:
        mov qword[rbp - 48], r12
        shl r12, 8
        lea rax, [_posSlotPrices]
        add r12, rax
        push 4
        pop rbx
kp_encode_LBB28_5:
        cmp rbx, 128
        je kp_encode_LBB28_7
        mov edi, ebx
        call GetPosSlot
        mov ecx, eax
        shr ecx, 1
        dec ecx
        mov esi, eax
        and esi, 1
        or esi, 2
        shl esi, cl
        shl eax, 2
        mov r14d, dword[rax + r12]
        lea rdx, [_posEncoders]
        lea rdi, [rdx + 4*rsi]
        sub rdi, rax
        add rdi, -4
        mov edx, ebx
        sub edx, esi
        mov esi, ecx
        call ReverseBitTreeGetPrice
        add eax, r14d
        mov dword[r15 + 4*rbx], eax
        inc rbx
        jmp kp_encode_LBB28_5
kp_encode_LBB28_7:
        mov r12, qword[rbp - 48]
        inc r12
        add r13, 256
        add r15, 512
        jmp kp_encode_LBB28_1
kp_encode_LBB28_8:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
FillAlignPrices:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        lea r15, [_alignPrices]
        xor ebx, ebx
        lea r14, [_posAlignEncoder]
kp_encode_LBB29_1:
        cmp rbx, 16
        je kp_encode_LBB29_3
        mov rdi, r14
        mov esi, ebx
        call CBitTreeEncoder_ReverseGetPrice
        mov dword[r15], eax
        inc rbx
        add r15, 4
        jmp kp_encode_LBB29_1
kp_encode_LBB29_3:
        mov dword[_alignPriceCount], 16
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
CPriceTableEncoder_UpdateTables:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        xor r15d, r15d
kp_encode_LBB30_1:
        cmp ebx, r15d
        je kp_encode_LBB30_3
        mov rdi, r14
        mov esi, r15d
        call CPriceTableEncoder_UpdateTable
        inc r15d
        jmp kp_encode_LBB30_1
kp_encode_LBB30_3:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
NLength_CEncoder_Init:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov rbx, rdi
        mov rax, 4398046512128
        mov qword[rdi], rax
        lea r14, [rdi + 16456]
        mov r12d, esi
        push 3
        pop r15
kp_encode_LBB31_1:
        sub r12, 1
        jb kp_encode_LBB31_3
        lea rdi, [r14 - 16448]
        mov esi, r15d
        call CBitTreeEncoder_Init
        mov rdi, r14
        mov esi, r15d
        call CBitTreeEncoder_Init
        add r14, 1028
        jmp kp_encode_LBB31_1
kp_encode_LBB31_3:
        add rbx, 32904
        push 8
        pop rsi
        mov rdi, rbx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp CBitTreeEncoder_Init
GetPosSlot:
        push rbp
        mov rbp, rsp
        cmp edi, 1023
        ja kp_encode_LBB32_2
        mov eax, edi
        lea rcx, [g_FastPos]
        movzx eax, byte[rax + rcx]
        jmp kp_encode_LBB32_5
kp_encode_LBB32_2:
        cmp edi, 524287
        ja kp_encode_LBB32_4
        shr edi, 9
        lea rax, [g_FastPos]
        movzx eax, byte[rdi + rax]
        add eax, 18
        jmp kp_encode_LBB32_5
kp_encode_LBB32_4:
        shr edi, 18
        lea rax, [g_FastPos]
        movzx eax, byte[rdi + rax]
        add eax, 36
kp_encode_LBB32_5:
        pop rbp
        ret
CPriceTableEncoder_UpdateTable:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rdi
        lea rax, [rdi + 32904]
        mov qword[rbp - 64], rax
        mov ecx, esi
        imul rax, rcx, 1028
        lea rdx, [rdi + rax]
        add rdx, 16456
        mov qword[rbp - 56], rdx
        lea rax, [rdi + rax + 8]
        mov qword[rbp - 72], rax
        mov qword[rbp - 48], rcx
        lea r14, [rdi + 4*rcx]
        add r14, 33932
        xor r13d, r13d
        lea r15, [PriceTable]
kp_encode_LBB33_1:
        mov eax, dword[rbx + 51340]
        cmp r13, rax
        jae kp_encode_LBB33_8
        mov eax, dword[rbx]
        cmp r13, 7
        ja kp_encode_LBB33_4
        and eax, -4
        mov r12d, dword[rax + r15]
        mov rdi, qword[rbp - 72]
        mov esi, r13d
        jmp kp_encode_LBB33_7
kp_encode_LBB33_4:
        mov ecx, 2048
        sub ecx, eax
        and ecx, -4
        mov r12d, dword[rcx + r15]
        mov eax, dword[rbx + 4]
        cmp r13, 15
        ja kp_encode_LBB33_6
        and eax, -4
        add r12d, dword[rax + r15]
        lea esi, [r13 - 8]
        mov rdi, qword[rbp - 56]
        jmp kp_encode_LBB33_7
kp_encode_LBB33_6:
        mov ecx, 2048
        sub ecx, eax
        and ecx, -4
        add r12d, dword[rcx + r15]
        lea esi, [r13 - 16]
        mov rdi, qword[rbp - 64]
kp_encode_LBB33_7:
        call CBitTreeEncoder_GetPrice
        add eax, r12d
        mov dword[r14], eax
        inc r13
        add r14, 64
        jmp kp_encode_LBB33_1
kp_encode_LBB33_8:
        mov rcx, qword[rbp - 48]
        mov dword[rbx + 4*rcx + 51344], eax
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ReadMatchDistances:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        lea r14, [_matchDistances]
        mov rdi, r14
        call GetLongestMatch
        mov ebx, eax
        movzx eax, byte[_numFastBytes]
        shl eax, 7
        cmp ebx, eax
        jne kp_encode_LBB34_2
        mov eax, ebx
        mov esi, dword[r14 + 4*rax]
        mov edx, 273
        sub edx, ebx
        mov edi, ebx
        call GetMatchLen
        add ebx, eax
kp_encode_LBB34_2:
        inc dword[_additionalOffset]
        call MatchFinder_MovePos
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
CLiteralEncoder2_Encode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, esi
        mov r14, rdi
        push 1
        pop r12
        push 7
        pop r13
kp_encode_LBB35_1:
        cmp r13d, -1
        je kp_encode_LBB35_3
        xor r15d, r15d
        bt ebx, r13d
        setb r15b
        mov eax, r12d
        lea rdi, [r14 + 4*rax]
        mov esi, r15d
        call CMyBitEncoder_Encode
        lea r12d, [r15 + 2*r12]
        dec r13d
        jmp kp_encode_LBB35_1
kp_encode_LBB35_3:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
CLiteralEncoder_GetSubCoder:
        push rbp
        mov rbp, rsp
        xor eax, eax
        cmp byte[_literalEncoder.1], 0
        sete al
        lea ecx, [rax + 2*rax]
        add ecx, 5
        shr esi, cl
        imul rax, rsi, 3072
        add rax, qword[_literalEncoder.0]
        pop rbp
        ret
CPriceTableEncoder_Encode:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, edx
        mov r15d, esi
        mov r14, rdi
        cmp esi, 7
        ja kp_encode_LBB37_3
        mov rdi, r14
        xor esi, esi
        call CMyBitEncoder_Encode
        mov r12d, ebx
        imul rax, r12, 1028
        lea rdi, [r14 + rax]
        add rdi, 8
        jmp kp_encode_LBB37_2
kp_encode_LBB37_3:
        push 1
        pop rsi
        mov rdi, r14
        call CMyBitEncoder_Encode
        lea rdi, [r14 + 4]
        cmp r15d, 15
        ja kp_encode_LBB37_5
        xor esi, esi
        call CMyBitEncoder_Encode
        mov r12d, ebx
        imul rax, r12, 1028
        lea rdi, [r14 + rax]
        add rdi, 16456
        add r15d, -8
kp_encode_LBB37_2:
        mov esi, r15d
        call CBitTreeEncoder_Encode
        jmp kp_encode_LBB37_6
kp_encode_LBB37_5:
        push 1
        pop rsi
        call CMyBitEncoder_Encode
        lea rdi, [r14 + 32904]
        add r15d, -16
        mov esi, r15d
        call CBitTreeEncoder_Encode
        mov r12d, ebx
kp_encode_LBB37_6:
        dec dword[r14 + 4*r12 + 51344]
        je kp_encode_LBB37_8
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
kp_encode_LBB37_8:
        mov rdi, r14
        mov esi, ebx
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        jmp CPriceTableEncoder_UpdateTable
MovePos:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        mov r14d, dword[_additionalOffset]
kp_encode_LBB38_1:
        inc r14d
        sub ebx, 1
        jb kp_encode_LBB38_3
        call DummyLongestMatch
        call MatchFinder_MovePos
        mov dword[_additionalOffset], r14d
        jmp kp_encode_LBB38_1
kp_encode_LBB38_3:
        pop rbx
        pop r14
        pop rbp
        ret
CLiteralEncoder_GetPrice:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov eax, ecx
        xor ecx, ecx
        cmp byte[_literalEncoder.1], 0
        sete cl
        lea ecx, [rcx + 2*rcx]
        add ecx, 5
        shr esi, cl
        imul rcx, rsi, 3072
        add rcx, qword[_literalEncoder.0]
        test edx, edx
        je kp_encode_LBB39_1
        movzx r9d, al
        movzx edx, r8b
        xor eax, eax
        push 1
        pop rdi
        push 7
        pop rsi
        lea r8, [PriceTable]
kp_encode_LBB39_3:
        xor r10d, r10d
        bt r9d, esi
        setb r10b
        xor r11d, r11d
        bt edx, esi
        setb r11b
        mov ebx, r10d
        shl ebx, 8
        add ebx, edi
        add ebx, 256
        mov ebx, dword[rcx + 4*rbx]
        sub ebx, r11d
        mov r14d, r11d
        neg r14d
        xor r14d, ebx
        and r14d, 2044
        add eax, dword[r14 + r8]
        lea edi, [r11 + 2*rdi]
        add esi, -1
        jae kp_encode_LBB39_5
        cmp r10d, r11d
        je kp_encode_LBB39_3
kp_encode_LBB39_5:
        inc esi
        jmp kp_encode_LBB39_6
kp_encode_LBB39_1:
        movzx edx, r8b
        push 8
        pop rsi
        xor eax, eax
        push 1
        pop rdi
kp_encode_LBB39_6:
        dec esi
        lea r8, [PriceTable]
kp_encode_LBB39_7:
        cmp esi, -1
        je kp_encode_LBB39_9
        xor r9d, r9d
        bt edx, esi
        setb r9b
        mov r10d, edi
        mov r10d, dword[rcx + 4*r10]
        sub r10d, r9d
        lea edi, [r9 + 2*rdi]
        neg r9d
        xor r9d, r10d
        and r9d, 2044
        add eax, dword[r9 + r8]
        dec esi
        jmp kp_encode_LBB39_7
kp_encode_LBB39_9:
        pop rbx
        pop r14
        pop rbp
        ret
GetRepLen1Price:
        push rbp
        mov rbp, rsp
        mov eax, edi
        lea rcx, [_isRepG0]
        mov ecx, dword[rcx + 4*rax]
        and ecx, -4
        lea rdx, [PriceTable]
        mov eax, esi
        shl edi, 6
        lea rsi, [_isRep0Long]
        add rsi, rdi
        mov eax, dword[rsi + 4*rax]
        and eax, -4
        mov eax, dword[rax + rdx]
        add eax, dword[rcx + rdx]
        pop rbp
        ret
GetPosLenPrice:
        push rbp
        mov rbp, rsp
        cmp esi, 2
        sete cl
        cmp edi, 127
        seta r8b
        mov eax, 268435455
        test r8b, cl
        jne kp_encode_LBB41_5
        lea r8d, [rsi - 2]
        cmp esi, 6
        push 3
        pop rax
        cmovb eax, r8d
        cmp edi, 127
        ja kp_encode_LBB41_3
        mov ecx, edi
        shl rax, 9
        lea rsi, [_distancesPrices]
        add rsi, rax
        mov eax, dword[rsi + 4*rcx]
        jmp kp_encode_LBB41_4
kp_encode_LBB41_3:
        xor ecx, ecx
        cmp edi, 33554432
        setae cl
        push 30
        pop rsi
        push 48
        pop r9
        cmovb r9d, esi
        cmp edi, 65536
        lea esi, [rcx + 8*rcx + 15]
        push 6
        pop rcx
        cmovae ecx, esi
        mov esi, edi
        push 12
        pop r10
        cmovae r10d, r9d
        shr rsi, cl
        lea rcx, [g_FastPos]
        movzx ecx, byte[rsi + rcx]
        add ecx, r10d
        shl rax, 8
        lea rsi, [_posSlotPrices]
        add rsi, rax
        and edi, 15
        lea rax, [_alignPrices]
        mov eax, dword[rax + 4*rdi]
        add eax, dword[rsi + 4*rcx]
kp_encode_LBB41_4:
        mov ecx, r8d
        mov edx, edx
        shl rcx, 6
        lea rsi, [_lenEncoder]
        add rsi, rcx
        add eax, dword[rsi + 4*rdx + 33932]
kp_encode_LBB41_5:
        pop rbp
        ret
GetRepPrice:
        push rbp
        mov rbp, rsp
        add esi, -2
        mov r8d, ecx
        shl rsi, 6
        lea rax, [_repMatchLenEncoder]
        add rax, rsi
        mov eax, dword[rax + 4*r8 + 33932]
        mov ecx, edx
        lea rdx, [_isRepG0]
        mov edx, dword[rdx + 4*rcx]
        test edi, edi
        je kp_encode_LBB42_1
        mov esi, 2048
        sub esi, edx
        and esi, -4
        lea rdx, [PriceTable]
        add eax, dword[rsi + rdx]
        mov esi, 2048
        lea r8, [_isRepG1]
        mov r8d, dword[r8 + 4*rcx]
        cmp edi, 1
        jne kp_encode_LBB42_4
        and r8d, -4
        add eax, dword[r8 + rdx]
        jmp kp_encode_LBB42_5
kp_encode_LBB42_1:
        and edx, -4
        lea rsi, [PriceTable]
        add eax, dword[rdx + rsi]
        shl ecx, 6
        lea rdx, [_isRep0Long]
        add rdx, rcx
        mov ecx, 2048
        sub ecx, dword[rdx + 4*r8]
        and ecx, -4
        add eax, dword[rcx + rsi]
        jmp kp_encode_LBB42_5
kp_encode_LBB42_4:
        sub esi, r8d
        and esi, -4
        add eax, dword[rsi + rdx]
        lea rsi, [_isRepG2]
        mov ecx, dword[rsi + 4*rcx]
        sub ecx, edi
        add ecx, 2
        push 2
        pop rsi
        sub esi, edi
        xor esi, ecx
        and esi, 2044
        add eax, dword[rsi + rdx]
kp_encode_LBB42_5:
        pop rbp
        ret
kLiteralNextStates:
        db 0,0,0,0,1,2,3,4,5,6,4,5
kMatchNextStates:
        db 7,7,7,7,7,7,7,10,10,10,10,10
kRepNextStates:
        db 8,8,8,8,8,8,8,11,11,11,11,11
kShortRepNextStates:
        db 9,9,9,9,9,9,9,11,11,11,11,11
align 16
kp_encode_initial:
kp_encode_initial_end:
align 8
kp_encode_constructors:
kp_encode_constructors_end:
virtual at kp_bss
        align 8
low:
        rb 8
        align 4
range:
        rb 4
        align 4
_cacheSize:
        rb 4
        align 1
_cache:
        rb 1
        align 16
PriceTable:
        rb 2048
        align 8
curout:
        dq 0
        align 8
curin:
        dq 0
        align 4
pack_pos:
        dd 0
        align 4
pack_length:
        dd 0
        align 4
_matchMaxLen:
        rb 4
        align 4
_cyclicBufferSize:
        rb 4
        align 8
_hash:
        rb 8
        align 4
_cutValue:
        rb 1
        align 4
_cyclicBufferPos:
        rb 4
        align 16
crc_table:
        rb 1024
        align 4
_dictionarySize:
        rb 4
        align 4
_distTableSize:
        rb 4
        align 4
_numFastBytes:
        rb 1
        align 1
_finished:
        rb 1
        align 4
_lenEncoder:
        rb 51408
        align 4
_repMatchLenEncoder:
        rb 51408
        align 8
lastPosSlotFillingPos:
        rb 8
        align 8
nowPos64:
        rb 8
        align 16
g_FastPos:
        rb 1024
        align 8
_literalEncoder.0:
        rb 8
        align 8
_literalEncoder.1:
        rb 1
        align 16
_isMatch:
        rb 768
        align 16
_isRep0Long:
        rb 768
        align 16
_isRep:
        rb 48
        align 16
_isRepG0:
        rb 48
        align 16
_isRepG1:
        rb 48
        align 16
_isRepG2:
        rb 48
        align 16
_posSlotEncoder:
        rb 4112
        align 16
_posEncoders:
        rb 456
        align 4
_posAlignEncoder:
        rb 1028
        align 1
_longestMatchWasFound:
        rb 1
        align 4
_optimumEndIndex:
        rb 4
        align 4
_optimumCurrentIndex:
        rb 4
        align 4
_additionalOffset:
        rb 4
        align 1
_state:
        rb 1
        align 1
_previousByte:
        rb 1
        align 16
_repDistances:
        rb 16
        align 16
_posSlotPrices:
        rb 1024
        align 16
_distancesPrices:
        rb 2048
        align 16
_alignPrices:
        rb 64
        align 4
_alignPriceCount:
        rb 4
        align 16
_matchDistances:
        rb 1096
        align 16
_optimum:
        rb 163840
        align 4
_longestMatchLength:
        rb 4
align 16
kp_encode_rw:
        rb kp_encode_initial_end - kp_encode_initial
kp_encode_end = $
end virtual
