; Generated native x86-64 assembly.
START:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 40
        call client_size
        movzx esi, ax
        shr eax, 16
        cmp qword[screen+24], 0
        je px_library_LBB0_3
        cmp esi, dword[screen]
        jne px_library_LBB0_3
        cmp eax, dword[screen+4]
        jne px_library_LBB0_3
px_library_LBB0_6:
        push 1
        pop rbx
        jmp px_library_LBB0_7
px_library_LBB0_3:
        xor ebx, ebx
        cmp dword[locks], 0
        je px_library_LBB0_4
px_library_LBB0_7:
        mov eax, ebx
        add rsp, 40
        pop rbx
        pop rbp
        ret
px_library_LBB0_4:
        lea rdi, [rbp - 48]
        xor ebx, ebx
        mov edx, eax
        xor ecx, ecx
        call allocate
        test eax, eax
        je px_library_LBB0_7
        lea rdi, [screen]
        call release
        mov rax, qword[rbp - 16]
        mov qword[screen+32], rax
        movups xmm0, dqword[rbp - 48]
        movups xmm1, dqword[rbp - 32]
        movups dqword[screen+16], xmm1
        movups dqword[screen], xmm0
        jmp px_library_LBB0_6
allocate:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r8d, ecx
        mov eax, 2048
        mov ecx, 2048
        sub ecx, esi
        sub eax, edx
        or eax, ecx
        xor r13d, r13d
        cmp eax, 2047
        ja px_library_LBB1_3
        mov r15d, edx
        mov r12d, esi
        mov rbx, rdi
        lea r14d, [4*r12 + 28]
        and r14d, -32
        mov edx, r14d
        imul edx, r15d
        xor r13d, r13d
        push 10
        pop rdi
        push 48
        pop rsi
        xor ecx, ecx
        mov dword[rbp - 44], r8d
        xor r8d, r8d
        call native_call
        mov ecx, dword[rbp - 44]
        test rax, rax
        jle px_library_LBB1_3
        and ecx, -4
        mov dword[rbx], r12d
        mov dword[rbx + 4], r15d
        mov dword[rbx + 8], 537036936
        mov dword[rbx + 12], ecx
        mov dword[rbx + 16], r14d
        and dword[rbx + 20], 0
        mov qword[rbx + 24], rax
        and qword[rbx + 32], 0
        push 1
        pop r13
px_library_LBB1_3:
        mov eax, r13d
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
release:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        mov rdx, qword[rdi + 24]
        test rdx, rdx
        je px_library_LBB2_2
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
px_library_LBB2_2:
        and qword[rbx + 24], 0
        add rsp, 8
        pop rbx
        pop rbp
        ret
CreatePixmap:
        cmp edx, 537036936
        jne px_library_LBB3_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov r8d, esi
        mov esi, edi
        lea rdi, [maps-40]
        push 65
        pop rdx
        xor eax, eax
px_library_LBB3_4:
        dec rdx
        je px_library_LBB3_7
        lea rbx, [rdi + 40]
        cmp qword[rdi + 64], 0
        mov rdi, rbx
        jne px_library_LBB3_4
        mov rdi, rbx
        mov edx, r8d
        call allocate
        mov ecx, eax
        xor eax, eax
        test ecx, ecx
        cmovne rax, rbx
px_library_LBB3_7:
        add rsp, 8
        pop rbx
        pop rbp
        ret
px_library_LBB3_1:
        xor eax, eax
        ret
DestroyPixmap:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        push -1
        pop rbx
        cmp rdi, -1
        je px_library_LBB4_3
        mov r14, rdi
        call resolve
        test rax, rax
        je px_library_LBB4_3
        mov rdi, r14
        call release
        xor ebx, ebx
px_library_LBB4_3:
        mov eax, ebx
        pop rbx
        pop r14
        pop rbp
        ret
resolve:
        cmp rdi, -1
        je px_library_LBB5_1
        lea rax, [maps]
        mov rsi, rdi
        sub rsi, rax
        xor ecx, ecx
        mov r8w, 40
        mov eax, esi
        xor edx, edx
        div r8w
        cmp rsi, 2559
        ja px_library_LBB5_5
        test dx, dx
        je px_library_LBB5_4
        jmp px_library_LBB5_5
px_library_LBB5_1:
        lea rdi, [screen]
px_library_LBB5_4:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi + 24]
        test rax, rax
        cmove rdi, rax
        mov rcx, rdi
        pop rbp
px_library_LBB5_5:
        mov rax, rcx
        ret
LockPixmap:
        push rbp
        mov rbp, rsp
        call resolve
        test rax, rax
        je px_library_LBB6_1
        lea rcx, [screen]
        cmp rax, rcx
        jne px_library_LBB6_4
        inc dword[locks]
px_library_LBB6_4:
        mov rax, qword[rax + 24]
        jmp px_library_LBB6_5
px_library_LBB6_1:
        xor eax, eax
px_library_LBB6_5:
        pop rbp
        ret
UnlockPixmap:
        push rbp
        mov rbp, rsp
        call resolve
        test rax, rax
        je px_library_LBB7_4
        lea rcx, [screen]
        cmp rax, rcx
        sete dl
        mov ecx, dword[locks]
        test ecx, ecx
        setne sil
        and sil, dl
        cmp sil, 1
        jne px_library_LBB7_3
        dec ecx
        mov dword[locks], ecx
px_library_LBB7_3:
        mov rdi, rax
        pop rbp
        jmp present
px_library_LBB7_4:
        push -1
        pop rax
        pop rbp
        ret
present:
        lea rcx, [screen]
        xor eax, eax
        cmp rdi, rcx
        jne px_library_LBB8_3
        cmp dword[locks], 0
        jne px_library_LBB8_3
        push rbp
        mov rbp, rsp
        sub rsp, 48
        lea rcx, [rbp - 48]
        and qword[rcx], 0
        mov eax, dword[screen]
        mov dword[rcx + 8], eax
        mov edx, dword[screen+4]
        mov dword[rcx + 12], edx
        and qword[rcx + 16], 0
        mov dword[rcx + 24], eax
        mov dword[rcx + 28], edx
        mov rax, qword[screen+24]
        mov qword[rcx + 32], rax
        mov eax, dword[screen+16]
        mov dword[rcx + 40], eax
        and dword[rcx + 44], 0
        push 13
        pop rdi
        mov esi, 155
        mov edx, 536870912
        xor r8d, r8d
        call native_call
        add rsp, 48
        pop rbp
px_library_LBB8_3:
        ret
GetPixmapPitch:
        push rbp
        mov rbp, rsp
        call resolve
        test rax, rax
        je px_library_LBB9_1
        mov eax, dword[rax + 16]
        jmp px_library_LBB9_3
px_library_LBB9_1:
        push -1
        pop rax
px_library_LBB9_3:
        pop rbp
        ret
CreateMonoBrush:
        lea rax, [brushes-16]
        xor r9d, r9d
        lea r8, [used]
px_library_LBB10_1:
        cmp r9, 256
        je px_library_LBB10_2
        lea r10, [r9 + 1]
        add rax, 16
        cmp byte[r9 + r8], 0
        mov r9, r10
        jne px_library_LBB10_1
        push rbp
        mov rbp, rsp
        mov byte[r10 + r8 - 1], 1
        mov dword[rax], edi
        mov dword[rax + 4], esi
        mov dword[rax + 8], edx
        mov dword[rax + 12], ecx
        pop rbp
        ret
px_library_LBB10_2:
        xor eax, eax
        ret
CreateHatch:
        push rbp
        mov rbp, rsp
        cmp edi, 5
        jbe px_library_LBB11_2
        xor eax, eax
        pop rbp
        ret
px_library_LBB11_2:
        mov ecx, edi
        lea rdi, [patterns]
        mov eax, dword[rdi + 8*rcx]
        mov ecx, dword[rdi + 8*rcx + 4]
        mov edi, esi
        mov esi, edx
        mov edx, eax
        pop rbp
        jmp CreateMonoBrush
DestroyBrush:
        push rbp
        mov rbp, rsp
        lea rcx, [brushes]
        mov rax, rdi
        sub rax, rcx
        cmp rax, 4096
        setae cl
        test dil, 15
        setne dl
        or dl, cl
        jne px_library_LBB12_2
        shr rax, 4
        lea rcx, [used]
        mov byte[rax + rcx], 0
px_library_LBB12_2:
        pop rbp
        ret
Line:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov dword[rbp - 76], r9d
        mov ebx, r8d
        mov r14d, ecx
        mov r15d, edx
        mov r12d, esi
        call resolve
        mov qword[rbp - 48], rax
        test rax, rax
        je px_library_LBB13_1
        movsxd r13, r12d
        lea rax, [rbp - 72]
        mov qword[rax], r13
        movsxd r15, r15d
        lea rax, [rbp - 64]
        mov qword[rax], r15
        mov eax, ebx
        movsxd rbx, r14d
        cdqe
        mov qword[rbp - 56], rax
        mov r12, qword[rbp - 48]
px_library_LBB13_3:
        mov rdi, r13
        mov rsi, r15
        mov rdx, r12
        call region
        mov r14d, eax
        mov rdi, rbx
        mov rsi, qword[rbp - 56]
        mov rdx, r12
        call region
        mov ecx, eax
        or ecx, r14d
        je px_library_LBB13_19
        test eax, r14d
        jne px_library_LBB13_5
        test r14d, r14d
        je px_library_LBB13_8
        mov rcx, rbx
        mov rdx, qword[rbp - 56]
        jmp px_library_LBB13_9
px_library_LBB13_8:
        mov qword[rbp - 72], rbx
        mov rcx, qword[rbp - 56]
        mov qword[rbp - 64], rcx
        mov r14d, eax
        mov rdx, r15
        mov rcx, r13
px_library_LBB13_9:
        cmp r14d, 4
        mov qword[rbp - 56], rdx
        jae px_library_LBB13_10
        test r14b, 1
        jne px_library_LBB13_15
        mov rax, qword[rbp - 48]
        mov r8d, dword[rax]
        dec r8d
        jmp px_library_LBB13_17
px_library_LBB13_10:
        test r14b, 4
        jne px_library_LBB13_11
        mov rax, qword[rbp - 48]
        mov r8d, dword[rax + 4]
        dec r8d
        jmp px_library_LBB13_13
px_library_LBB13_15:
        xor r8d, r8d
px_library_LBB13_17:
        lea rdi, [rbp - 72]
        lea rsi, [rbp - 64]
        mov rbx, rcx
        mov rdx, rcx
        mov rcx, qword[rbp - 56]
        jmp px_library_LBB13_18
px_library_LBB13_11:
        xor r8d, r8d
px_library_LBB13_13:
        lea rdi, [rbp - 64]
        lea rsi, [rbp - 72]
        mov rbx, rcx
px_library_LBB13_18:
        call intersect
        mov r13, qword[rbp - 72]
        mov r15, qword[rbp - 64]
        jmp px_library_LBB13_3
px_library_LBB13_1:
        push -1
        pop rax
        jmp px_library_LBB13_24
px_library_LBB13_19:
        mov rcx, r13
        mov r12, rbx
        sub rcx, rbx
        mov rax, rbx
        sub rax, r13
        cmovl rax, rcx
        mov rdx, r15
        mov rbx, qword[rbp - 56]
        sub rdx, rbx
        mov rcx, rbx
        sub rcx, r15
        cmovl rcx, rdx
        mov rdx, rcx
        neg rdx
        mov rsi, rax
        sub rsi, rcx
        mov rdi, qword[rbp - 48]
        mov rdi, qword[rdi + 24]
        xor r8d, r8d
        mov r14d, dword[rbp - 76]
px_library_LBB13_20:
        mov r9, qword[rbp - 48]
        mov r9d, dword[r9 + 16]
        shr r9d, 2
        imul r9d, r15d
        lea r9, [rdi + 4*r9]
        mov dword[r9 + 4*r13], r14d
        cmp r15, rbx
        jne px_library_LBB13_22
        cmp r13, r12
        je px_library_LBB13_23
px_library_LBB13_22:
        lea r9, [rsi + rsi]
        xor r10d, r10d
        cmp r13, r12
        setl r10b
        cmp r9, rdx
        lea r10, [r10 + r10 - 1]
        cmovl r10, r8
        mov r11, rcx
        cmovl r11, r8
        add r13, r10
        sub rsi, r11
        xor r10d, r10d
        cmp r15, rbx
        setl r10b
        cmp r9, rax
        lea r9, [r10 + r10 - 1]
        cmovg r9, r8
        mov r10, rax
        cmovg r10, r8
        add r15, r9
        add rsi, r10
        jmp px_library_LBB13_20
px_library_LBB13_23:
        mov rdi, qword[rbp - 48]
        call present
        jmp px_library_LBB13_24
px_library_LBB13_5:
        xor eax, eax
px_library_LBB13_24:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
region:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        js px_library_LBB14_1
        mov eax, dword[rdx]
        xor ecx, ecx
        cmp rdi, rax
        setae cl
        add ecx, ecx
        jmp px_library_LBB14_3
px_library_LBB14_1:
        push 1
        pop rcx
px_library_LBB14_3:
        test rsi, rsi
        js px_library_LBB14_4
        mov edx, dword[rdx + 4]
        xor eax, eax
        cmp rsi, rdx
        setae al
        shl eax, 3
        jmp px_library_LBB14_6
px_library_LBB14_4:
        push 4
        pop rax
px_library_LBB14_6:
        or eax, ecx
        pop rbp
        ret
intersect:
        push rbp
        mov rbp, rsp
        push rbx
        mov r9, rdx
        mov rdx, qword[rdi]
        mov rax, rdx
        sub rax, r9
        sub r9, rdx
        cmovl r9, rax
        mov r10, qword[rsi]
        mov rax, r10
        sub rax, rcx
        mov r11, rcx
        sub r11, r10
        cmovl r11, rax
        mov rbx, rdx
        sub rbx, r8
        mov rax, r8
        sub rax, rdx
        cmovl rax, rbx
        imul rax, r11
        xor edx, edx
        div r9
        add rdx, rdx
        cmp rdx, r9
        sbb rax, -1
        mov rdx, rax
        neg rdx
        cmp r10, rcx
        cmovl rdx, rax
        add rdx, r10
        mov qword[rsi], rdx
        mov qword[rdi], r8
        pop rbx
        pop rbp
        ret
ClearPixmap:
        push rbp
        mov rbp, rsp
        push rbx
        sub rsp, 24
        mov ebx, esi
        call resolve
        test rax, rax
        je px_library_LBB16_2
        mov ecx, dword[rax]
        mov r8d, dword[rax + 4]
        and qword[rsp + 8], 0
        and dword[rsp], 0
        mov rdi, rax
        xor esi, esi
        xor edx, edx
        mov r9d, ebx
        call rect
        jmp px_library_LBB16_3
px_library_LBB16_2:
        push -1
        pop rax
px_library_LBB16_3:
        add rsp, 24
        pop rbx
        pop rbp
        ret
rect:
        test rdi, rdi
        sete al
        test ecx, ecx
        setle r11b
        test r8d, r8d
        setle r10b
        or r10b, r11b
        or r10b, al
        je px_library_LBB17_1
        push -1
        pop rax
        ret
px_library_LBB17_1:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 64
        mov rax, qword[rbp + 24]
        mov r14d, dword[rbp + 16]
        movsxd rbx, esi
        mov r13d, ecx
        add r13, rbx
        movsxd rdx, edx
        mov r11d, r8d
        lea rsi, [r11 + rdx]
        mov qword[rbp - 104], rsi
        xor esi, esi
        test rbx, rbx
        mov r8d, 0
        cmovg r8, rbx
        mov r10d, dword[rdi]
        cmp r13, r10
        cmovl r10, r13
        test rdx, rdx
        cmovg rsi, rdx
        add r11, rdx
        dec r11
        mov qword[rbp - 88], r11
        test rax, rax
        sete byte[rbp - 56]
        cmp r14d, 16777216
        mov r11d, r14d
        setae cl
        movsxd r14, r10d
        mov r15d, ebx
        mov r12d, edx
        mov edx, r9d
        mov dword[rbp - 60], r11d
        cmovae edx, r11d
        mov dword[rbp - 68], edx
        or cl, byte[rbp - 56]
        mov byte[rbp - 41], cl
        mov rcx, r8
        not rcx
        add rcx, r13
        mov qword[rbp - 56], rcx
        lea rcx, [4*r8]
        mov qword[rbp - 80], rcx
        sub r15, r8
        mov dword[rbp - 64], r9d
        mov qword[rbp - 96], rdi
px_library_LBB17_2:
        mov ecx, dword[rdi + 4]
        mov rdx, qword[rbp - 104]
        cmp rdx, rcx
        cmovl rcx, rdx
        cmp rcx, rsi
        jle px_library_LBB17_14
        test rax, rax
        sete r11b
        mov r13d, dword[rbp - 60]
        cmp r13d, 16777216
        setae cl
        mov ebx, dword[rdi + 16]
        shr ebx, 2
        cmp qword[rbp - 88], rsi
        sete dl
        and dl, cl
        mov r10d, esi
        and r10d, 7
        or r11b, dl
        test dl, dl
        mov edx, r9d
        cmovne edx, r13d
        mov rcx, qword[rdi + 24]
        add rcx, qword[rbp - 80]
        imul ebx, esi
        lea rbx, [rcx + 4*rbx]
        xor edi, edi
        mov r9b, byte[rbp - 41]
px_library_LBB17_4:
        lea rcx, [r8 + rdi]
        cmp rcx, r14
        jge px_library_LBB17_5
        cmp rsi, r12
        je px_library_LBB17_10
        cmp r15, rdi
        je px_library_LBB17_10
        cmp qword[rbp - 56], rdi
        je px_library_LBB17_10
        mov ecx, edx
        test r11b, r11b
        je px_library_LBB17_11
        jmp px_library_LBB17_12
px_library_LBB17_10:
        mov ecx, dword[rbp - 68]
        test r9b, r9b
        jne px_library_LBB17_12
px_library_LBB17_11:
        movzx r13d, byte[rax + r10 + 8]
        mov ecx, edi
        and cl, 7
        shl r13d, cl
        shr r13b, 7
        movzx ecx, r13b
        mov ecx, dword[rax + 4*rcx]
px_library_LBB17_12:
        mov dword[rbx + 4*rdi], ecx
        inc rdi
        jmp px_library_LBB17_4
px_library_LBB17_5:
        inc rsi
        mov r9d, dword[rbp - 64]
        mov rdi, qword[rbp - 96]
        jmp px_library_LBB17_2
px_library_LBB17_14:
        add rsp, 64
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
DrawRect:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, r9d
        mov r14d, r8d
        mov r15d, ecx
        mov r12d, edx
        mov r13d, esi
        call resolve
        mov rdi, rax
        mov esi, r13d
        mov edx, r12d
        mov ecx, r15d
        mov r8d, r14d
        mov r9d, ebx
        push 0
        mov eax, dword[rbp + 16]
        push rax
        call rect
        pop rcx
        pop rdx
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
FillRect:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov rbx, r9
        mov r15d, ecx
        mov r12d, edx
        lea rcx, [brushes]
        mov rax, r9
        sub rax, rcx
        cmp rax, 4096
        setae cl
        test bl, 15
        setne dl
        or dl, cl
        jne px_library_LBB19_3
        shr rax, 4
        lea rcx, [used]
        cmp byte[rax + rcx], 0
        je px_library_LBB19_3
        mov r14d, r8d
        mov r13d, esi
        call resolve
        mov rdi, rax
        mov esi, r13d
        mov edx, r12d
        mov ecx, r15d
        mov r8d, r14d
        xor r9d, r9d
        push rbx
        mov eax, dword[rbp + 16]
        push rax
        call rect
        pop rcx
        pop rdx
        jmp px_library_LBB19_4
px_library_LBB19_3:
        push -1
        pop rax
px_library_LBB19_4:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
Blit:
        push rbp
        mov rbp, rsp
        mov eax, dword[rbp + 16]
        mov r10d, dword[rbp + 24]
        movsxd rsi, esi
        movsxd rdx, edx
        movsxd r8, r8d
        movsxd r9, r9d
        push 0
        push 0
        push r10
        push rax
        call transfer
        add rsp, 32
        pop rbp
        ret
transfer:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov qword[rbp - 88], r9
        mov qword[rbp - 80], r8
        mov rbx, rcx
        mov qword[rbp - 72], rdx
        mov qword[rbp - 64], rsi
        mov r14d, dword[rbp + 40]
        mov r15d, dword[rbp + 32]
        mov r12d, dword[rbp + 24]
        mov r13d, dword[rbp + 16]
        call resolve
        mov qword[rbp - 56], rax
        mov rdi, rbx
        call resolve
        push -1
        pop rcx
        test r12d, r12d
        jle px_library_LBB21_21
        test r13d, r13d
        jle px_library_LBB21_21
        cmp qword[rbp - 56], 0
        je px_library_LBB21_21
        mov r9, rax
        test rax, rax
        je px_library_LBB21_21
        mov r8, qword[rbp - 80]
        mov rsi, qword[rbp - 64]
        cmp rsi, r8
        mov r10, r8
        cmovl r10, rsi
        neg r10
        xor ecx, ecx
        test r10, r10
        cmovle r10, rcx
        mov edx, r13d
        mov rax, qword[rbp - 56]
        mov edi, dword[rax]
        mov eax, dword[rax + 4]
        sub rdi, rsi
        mov esi, dword[r9]
        sub rsi, r8
        cmp rdi, rsi
        cmovl rsi, rdi
        mov r8d, dword[r9 + 4]
        cmp rdx, rsi
        cmovl rsi, rdx
        mov rdx, qword[rbp - 88]
        mov rdi, qword[rbp - 72]
        cmp rdi, rdx
        mov r11, rdx
        cmovl r11, rdi
        neg r11
        test r11, r11
        cmovle r11, rcx
        sub rax, rdi
        mov rdi, r8
        sub rdi, rdx
        cmp rax, rdi
        cmovl rdi, rax
        mov eax, r12d
        cmp rax, rdi
        cmovl rdi, rax
        mov qword[rbp - 120], r10
        sub rsi, r10
        jle px_library_LBB21_21
        cmp rdi, r11
        jle px_library_LBB21_21
        cmp qword[rbp - 56], r9
        sete al
        mov rcx, qword[rbp - 72]
        cmp rcx, qword[rbp - 88]
        setg dl
        sete cl
        and dl, al
        mov byte[rbp - 41], dl
        mov rdx, qword[rbp - 64]
        cmp rdx, qword[rbp - 80]
        mov rdx, r11
        setg r8b
        and r8b, cl
        and r8b, al
        lea rax, [r11 + rdi]
        dec rax
        mov qword[rbp - 96], rax
        mov ebx, 255
        mov r12d, 255
        sub r12d, r14d
        mov qword[rbp - 112], r9
        mov qword[rbp - 104], rdi
        mov qword[rbp - 136], rsi
        mov byte[rbp - 42], r8b
px_library_LBB21_7:
        cmp rdx, rdi
        je px_library_LBB21_22
        mov rax, qword[rbp - 96]
        sub eax, edx
        cmp byte[rbp - 41], 0
        mov qword[rbp - 128], rdx
        cmove eax, edx
        mov rcx, qword[rbp - 72]
        add ecx, eax
        mov rdi, qword[rbp - 56]
        mov edx, dword[rdi + 16]
        shr edx, 2
        imul edx, ecx
        shl rdx, 2
        add rdx, qword[rdi + 24]
        mov rcx, qword[rbp - 64]
        lea rcx, [rdx + 4*rcx]
        mov rdx, qword[rbp - 88]
        add eax, edx
        mov edx, dword[r9 + 16]
        shr edx, 2
        imul edx, eax
        shl rdx, 2
        add rdx, qword[r9 + 24]
        mov rdi, qword[rbp - 120]
        lea r9, [rcx + 4*rdi]
        mov rax, qword[rbp - 80]
        lea rax, [rdx + 4*rax]
        lea rcx, [rax + 4*rdi]
        xor edi, edi
px_library_LBB21_9:
        cmp rdi, rsi
        je px_library_LBB21_10
        mov eax, edi
        not eax
        add eax, esi
        test r8b, r8b
        cmove rax, rdi
        movsxd r13, eax
        cmp r15d, 1
        je px_library_LBB21_18
        cmp r15d, 2
        jne px_library_LBB21_13
        mov esi, r15d
        mov r15d, dword[r9 + 4*r13]
        mov r11, rcx
        mov r10d, dword[rcx + 4*r13]
        xor ecx, ecx
        xor edx, edx
px_library_LBB21_15:
        cmp ecx, 31
        ja px_library_LBB21_16
        mov r8d, r10d
        shr r8d, cl
        and r8d, ebx
        imul r8d, r14d
        mov eax, r15d
        shr eax, cl
        and eax, ebx
        imul eax, r12d
        add eax, r8d
        shr eax, 8
        shl eax, cl
        or edx, eax
        add ecx, 8
        jmp px_library_LBB21_15
px_library_LBB21_16:
        mov r15d, esi
        mov r8b, byte[rbp - 42]
        mov rsi, qword[rbp - 136]
        mov rcx, r11
        jmp px_library_LBB21_19
px_library_LBB21_18:
        mov edx, dword[rcx + 4*r13]
        cmp edx, r14d
        jne px_library_LBB21_19
        jmp px_library_LBB21_20
px_library_LBB21_13:
        mov edx, dword[rcx + 4*r13]
px_library_LBB21_19:
        mov dword[r9 + 4*r13], edx
px_library_LBB21_20:
        inc rdi
        jmp px_library_LBB21_9
px_library_LBB21_10:
        mov rdx, qword[rbp - 128]
        inc rdx
        mov r9, qword[rbp - 112]
        mov rdi, qword[rbp - 104]
        jmp px_library_LBB21_7
px_library_LBB21_21:
        mov eax, ecx
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
px_library_LBB21_22:
        mov rdi, qword[rbp - 56]
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp present
TransparentBlit:
        push rbp
        mov rbp, rsp
        mov eax, dword[rbp + 16]
        mov r10d, dword[rbp + 24]
        mov r11d, dword[rbp + 32]
        movsxd rsi, esi
        movsxd rdx, edx
        movsxd r8, r8d
        movsxd r9, r9d
        push r11
        push 1
        push r10
        push rax
        call transfer
        add rsp, 32
        pop rbp
        ret
BlitAlpha:
        push rbp
        mov rbp, rsp
        mov eax, dword[rbp + 32]
        cmp eax, 255
        jbe px_library_LBB23_1
        push -1
        pop rax
        pop rbp
        ret
px_library_LBB23_1:
        mov r10d, dword[rbp + 24]
        mov r11d, dword[rbp + 16]
        movsxd rsi, esi
        movsxd rdx, edx
        movsxd r8, r8d
        movsxd r9, r9d
        push rax
        push 2
        push r10
        push r11
        call transfer
        add rsp, 32
        pop rbp
        ret
        align 4
version:
        dd 65537
        align 16
patterns:
        dd 4278190080
        dd 4278190080
        db 8 dup 34
        dd 287458440
        dd 287458440
        dd 1143083400
        dd 1143083400
        dd 4279308561
        dd 4279308561
        dd 271074434
        dd 25314344
virtual at image_end
        align 8
screen:
        rb 40
        align 4
locks:
        rb 4
        align 16
maps:
        rb 2560
        align 16
used:
        rb 256
        align 16
brushes:
        rb 4096
assert $-image_end<=8192
end virtual
