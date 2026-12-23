; Generated native x86-64 assembly.
LibGUIversion:
        push rbp
        mov rbp, rsp
        mov eax, 91025
        pop rbp
        ret
InitLibGUI:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        push 72
        pop rsi
        push 1
        pop rdx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        shr rax, 63
        pop rbp
        ret
        align 16
gui_LCPI2_0:
        dd 0
        dd 0
        dd 320
        dd 200
CreateWindow:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        movaps xmm0, dqword[gui_LCPI2_0]
        lea rsi, [rbp - 16]
        movaps dqword[rsi], xmm0
        xor edi, edi
        xor edx, edx
        call make
        add rsp, 16
        pop rbp
        ret
make:
        test rsi, rsi
        je gui_LBB3_1
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rsi
        mov r15d, edi
        mov edi, dword[rsi + 8]
        lea eax, [rdi - 4097]
        cmp eax, -4096
        jb gui_LBB3_4
        mov eax, dword[r14 + 12]
        lea ecx, [rax - 4097]
        cmp ecx, -4096
        jb gui_LBB3_4
        mov ebx, edx
        imul edi, edx
        imul edi, eax
        add edi, 168
        call alloc
        test rax, rax
        je gui_LBB3_4
        mov dword[rax + 64], r15d
        movups xmm0, dqword[r14]
        movups dqword[rax + 48], xmm0
        mov dword[rax + 148], ebx
        mov rcx, 6518145447624705
        mov qword[rax + 76], rcx
        jmp gui_LBB3_8
gui_LBB3_4:
        xor eax, eax
gui_LBB3_8:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
gui_LBB3_1:
        xor eax, eax
        ret
CreateButtonWithText:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rsi
        mov rsi, rdi
        push 1
        pop rdi
        xor edx, edx
        call make
        test rax, rax
        je gui_LBB4_2
        mov qword[rax + 88], rbx
gui_LBB4_2:
        add rsp, 8
        pop rbx
        pop rbp
        ret
CreateButton:
        push rbp
        mov rbp, rsp
        xor esi, esi
        pop rbp
        jmp CreateButtonWithText
CreateText:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        sub rsp, 16
        test rdi, rdi
        je gui_LBB6_1
        mov rbx, rdi
        mov rdi, qword[rdi + 32]
        test rdi, rdi
        je gui_LBB6_1
        call length
        lea ecx, [8*rax]
        mov rdx, qword[rbx]
        lea rsi, [rbp - 32]
        mov qword[rsi], rdx
        test eax, eax
        push 1
        pop rax
        cmovne eax, ecx
        mov dword[rsi + 8], eax
        mov dword[rsi + 12], 16
        push 2
        pop rdi
        xor r14d, r14d
        xor edx, edx
        call make
        test rax, rax
        je gui_LBB6_5
        mov rcx, qword[rbx + 32]
        mov qword[rax + 88], rcx
        mov rcx, qword[rbx + 8]
        mov qword[rax + 96], rcx
        mov ecx, dword[rbx + 16]
        mov dword[rax + 80], ecx
        mov ecx, dword[rbx + 20]
        mov dword[rax + 84], ecx
        movsx ecx, byte[rbx + 24]
        mov dword[rax + 68], ecx
        mov r14, rax
        jmp gui_LBB6_5
gui_LBB6_1:
        xor r14d, r14d
gui_LBB6_5:
        mov rax, r14
        add rsp, 16
        pop rbx
        pop r14
        pop rbp
        ret
length:
        push rbp
        mov rbp, rsp
        xor eax, eax
        test rdi, rdi
        je gui_LBB7_4
gui_LBB7_1:
        cmp byte[rdi + rax], 0
        je gui_LBB7_4
        inc rax
        cmp rax, 512
        jne gui_LBB7_1
        mov eax, 512
gui_LBB7_4:
        pop rbp
        ret
TextBackgroundOn:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je gui_LBB8_2
        mov dword[rdi + 68], 1
gui_LBB8_2:
        pop rbp
        ret
TextBackgroundOff:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je gui_LBB9_2
        and dword[rdi + 68], 0
gui_LBB9_2:
        pop rbp
        ret
CreateImage:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je gui_LBB10_3
        mov rsi, rdi
        movzx edx, byte[rdi + 16]
        cmp edx, 32
        je gui_LBB10_4
        cmp edx, 24
        jne gui_LBB10_3
gui_LBB10_4:
        shr edx, 3
        push 7
        pop rdi
        pop rbp
        jmp make
gui_LBB10_3:
        xor eax, eax
        pop rbp
        ret
        align 4
gui_LCPI11_0:
        dd 0x3f800000
CreateProgressBar:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        test rdi, rdi
        je gui_LBB11_1
        mov r14, rdi
        push 3
        pop rdi
        xor ebx, ebx
        mov rsi, r14
        xor edx, edx
        call make
        test rax, rax
        je gui_LBB11_4
        movss xmm0, dword[r14 + 16]
        movaps xmm1, xmm0
        minss xmm1, dword[gui_LCPI11_0]
        xorps xmm2, xmm2
        cmpltss xmm2, xmm0
        andps xmm2, xmm1
        movss dword[rax + 128], xmm2
        mov rbx, rax
        jmp gui_LBB11_4
gui_LBB11_1:
        xor ebx, ebx
gui_LBB11_4:
        mov rax, rbx
        pop rbx
        pop r14
        pop rbp
        ret
SetProgressBarPulse:
        test rdi, rdi
        je gui_LBB12_2
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        xor eax, eax
        test esi, esi
        cmovg eax, esi
        mov dword[rdi + 140], eax
        call ticks
        movsxd rcx, dword[rbx + 140]
        add rcx, rax
        mov qword[rbx + 152], rcx
        add rsp, 8
        pop rbx
        pop rbp
gui_LBB12_2:
        ret
ticks:
        push rbp
        mov rbp, rsp
        push 13
        pop rdi
        mov esi, 164
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, 10000000
        cqo
        idiv rcx
        pop rbp
        ret
ProgressBarSetText:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je gui_LBB14_2
        mov qword[rdi + 88], rsi
gui_LBB14_2:
        pop rbp
        ret
ProgressBarGetText:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je gui_LBB15_1
        mov rax, qword[rdi + 88]
        jmp gui_LBB15_3
gui_LBB15_1:
        xor eax, eax
gui_LBB15_3:
        pop rbp
        ret
CreateHorizontalScrollBar:
        push rbp
        mov rbp, rsp
        push 4
        pop rsi
        pop rbp
        jmp scroll
        align 4
gui_LCPI17_0:
        dd 0x3f800000
scroll:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        test rdi, rdi
        je gui_LBB17_1
        mov rbx, rdi
        xor r14d, r14d
        mov edi, esi
        mov rsi, rbx
        xor edx, edx
        call make
        test rax, rax
        je gui_LBB17_4
        movss xmm0, dword[rbx + 20]
        movss xmm1, dword[gui_LCPI17_0]
        xorps xmm2, xmm2
        xorps xmm3, xmm3
        cmpltss xmm3, xmm0
        minss xmm0, xmm1
        andps xmm0, xmm3
        movss dword[rax + 128], xmm0
        movss xmm0, dword[rbx + 16]
        xorps xmm3, xmm3
        cmpltss xmm3, xmm0
        minss xmm0, xmm1
        andps xmm0, xmm3
        movss dword[rax + 132], xmm0
        movss xmm0, dword[rbx + 24]
        cmpltss xmm2, xmm0
        minss xmm0, xmm1
        andps xmm0, xmm2
        movss dword[rax + 136], xmm0
        mov r14, rax
        jmp gui_LBB17_4
gui_LBB17_1:
        xor r14d, r14d
gui_LBB17_4:
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
CreateVerticalScrollBar:
        push rbp
        mov rbp, rsp
        push 5
        pop rsi
        pop rbp
        jmp scroll
CreateScrolledWindow:
        push rbp
        mov rbp, rsp
        mov rsi, rdi
        push 6
        pop rdi
        xor edx, edx
        pop rbp
        jmp make
PackControls:
        test rdi, rdi
        sete al
        test rsi, rsi
        sete cl
        or cl, al
        jne gui_LBB20_8
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14, rsi
        cmp qword[rsi], 0
        je gui_LBB20_2
gui_LBB20_7:
        pop rbx
        pop r14
        pop rbp
gui_LBB20_8:
        ret
gui_LBB20_2:
        cmp dword[r14 + 64], 0
        je gui_LBB20_7
        mov rbx, rdi
        call root
        cmp rax, r14
        je gui_LBB20_7
        lea rcx, [rbx + 16]
gui_LBB20_5:
        mov rax, rcx
        mov rdx, qword[rcx]
        lea rcx, [rdx + 8]
        test rdx, rdx
        jne gui_LBB20_5
        mov qword[rax], r14
        mov qword[r14], rbx
        mov rdi, rbx
        call root
        mov dword[rax + 76], 1
        jmp gui_LBB20_7
root:
        push rbp
        mov rbp, rsp
gui_LBB21_1:
        mov rax, rdi
        test rdi, rdi
        je gui_LBB21_3
        mov rdi, qword[rax]
        test rdi, rdi
        jne gui_LBB21_1
gui_LBB21_3:
        pop rbp
        ret
ScrolledWindowPackControls:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je gui_LBB22_2
        cmp dword[rdi + 64], 6
        jne gui_LBB22_2
        pop rbp
        jmp PackControls
gui_LBB22_2:
        pop rbp
        ret
SetControlSizeRequest:
        test rdi, rdi
        je gui_LBB23_5
        mov eax, 4096
        mov ecx, 4096
        sub ecx, edx
        sub eax, esi
        or eax, ecx
        cmp eax, 4095
        ja gui_LBB23_5
        cmp dword[rdi + 64], 7
        je gui_LBB23_5
        cmp qword[rdi + 160], 0
        je gui_LBB23_4
gui_LBB23_5:
        ret
gui_LBB23_4:
        push rbp
        mov rbp, rsp
        mov dword[rdi + 56], esi
        mov dword[rdi + 60], edx
        call root
        mov dword[rax + 76], 1
        pop rbp
        ret
SetWindowSizeRequest:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp SetControlSizeRequest
GetControlSizeX:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je gui_LBB25_1
        mov eax, dword[rdi + 56]
        jmp gui_LBB25_3
gui_LBB25_1:
        xor eax, eax
gui_LBB25_3:
        pop rbp
        ret
GetControlSizeY:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je gui_LBB26_1
        mov eax, dword[rdi + 60]
        jmp gui_LBB26_3
gui_LBB26_1:
        xor eax, eax
gui_LBB26_3:
        pop rbp
        ret
GetControlPositionX:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je gui_LBB27_1
        mov eax, dword[rdi + 48]
        jmp gui_LBB27_3
gui_LBB27_1:
        xor eax, eax
gui_LBB27_3:
        pop rbp
        ret
GetControlPositionY:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je gui_LBB28_1
        mov eax, dword[rdi + 52]
        jmp gui_LBB28_3
gui_LBB28_1:
        xor eax, eax
gui_LBB28_3:
        pop rbp
        ret
SetControlNewPosition:
        test rdi, rdi
        je gui_LBB29_2
        push rbp
        mov rbp, rsp
        mov dword[rdi + 48], esi
        mov dword[rdi + 52], edx
        call root
        mov dword[rax + 76], 1
        pop rbp
gui_LBB29_2:
        ret
SetFocuse:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
        call root
        test rax, rax
        je gui_LBB30_1
        mov rcx, rax
        mov rax, qword[rax + 24]
        mov qword[rcx + 24], rbx
        mov dword[rcx + 76], 1
        jmp gui_LBB30_3
gui_LBB30_1:
        xor eax, eax
gui_LBB30_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
DestroyControl:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        test rdi, rdi
        je gui_LBB31_4
        mov rbx, rdi
        cmp qword[rdi + 160], 0
        je gui_LBB31_5
        cmp qword[rbx], 0
        jne gui_LBB31_5
        mov dword[rbx + 72], 1
gui_LBB31_4:
        pop rbx
        pop r14
        pop rbp
        ret
gui_LBB31_6:
        call DestroyControl
gui_LBB31_5:
        mov rdi, qword[rbx + 16]
        test rdi, rdi
        jne gui_LBB31_6
        mov r14, qword[rbx]
        test r14, r14
        je gui_LBB31_17
        mov rdi, rbx
        call root
        cmp qword[rax + 24], rbx
        jne gui_LBB31_10
        and qword[rax + 24], 0
gui_LBB31_10:
        cmp qword[rax + 32], rbx
        jne gui_LBB31_12
        and qword[rax + 32], 0
gui_LBB31_12:
        cmp qword[rax + 40], rbx
        jne gui_LBB31_14
        and qword[rax + 40], 0
gui_LBB31_14:
        add r14, 16
gui_LBB31_15:
        mov rcx, r14
        mov rdx, qword[r14]
        lea r14, [rdx + 8]
        cmp rdx, rbx
        jne gui_LBB31_15
        mov rdx, qword[rbx + 8]
        mov qword[rcx], rdx
        mov dword[rax + 76], 1
        jmp gui_LBB31_17
gui_LBB31_18:
        mov rax, qword[rdi]
        mov qword[rbx + 104], rax
        call release
gui_LBB31_17:
        mov rdi, qword[rbx + 104]
        test rdi, rdi
        jne gui_LBB31_18
        mov rdi, rbx
        pop rbx
        pop r14
        pop rbp
        jmp release
release:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je gui_LBB32_1
        mov rdx, rdi
        push 10
        pop rdi
        push 49
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        pop rbp
        jmp native_call
gui_LBB32_1:
        pop rbp
        ret
QuitLibGUI:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je gui_LBB33_2
        mov dword[rdi + 72], 1
gui_LBB33_2:
        pop rbp
        ret
SetCallbackFunction:
        test rdx, rdx
        je gui_LBB34_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdx
        mov rdx, rcx
        call hook_add
        test rax, rax
        je gui_LBB34_4
        mov qword[rax + 32], rbx
        jmp gui_LBB34_6
gui_LBB34_1:
        xor eax, eax
        ret
gui_LBB34_4:
        xor eax, eax
gui_LBB34_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
hook_add:
        test rdi, rdi
        je gui_LBB35_1
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r14, rdx
        mov r15d, esi
        mov rbx, rdi
        push 64
        pop rdi
        call alloc
        test rax, rax
        je gui_LBB35_4
        mov dword[rax + 8], r15d
        mov qword[rax + 56], r14
        mov rcx, qword[rbx + 104]
        mov qword[rax], rcx
        mov qword[rbx + 104], rax
        jmp gui_LBB35_6
gui_LBB35_1:
        xor eax, eax
        ret
gui_LBB35_4:
        xor eax, eax
gui_LBB35_6:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
BlockCallbackFunction:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        sete al
        test rsi, rsi
        sete cl
        or cl, al
        jne gui_LBB36_2
        mov dword[rsi + 12], 1
gui_LBB36_2:
        pop rbp
        ret
UnblockCallbackFunction:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        sete al
        test rsi, rsi
        sete cl
        or cl, al
        jne gui_LBB37_2
        and dword[rsi + 12], 0
gui_LBB37_2:
        pop rbp
        ret
SetIDL_Function:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je gui_LBB38_2
        mov qword[rdi + 112], rsi
        mov qword[rdi + 120], rdx
gui_LBB38_2:
        pop rbp
        ret
DestroyIDL_Function:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je gui_LBB39_2
        xorps xmm0, xmm0
        movups dqword[rdi + 112], xmm0
gui_LBB39_2:
        pop rbp
        ret
SetTimerCallbackForFunction:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov r15, rdx
        test rdx, rdx
        sete al
        test esi, esi
        setle dl
        or dl, al
        jne gui_LBB40_1
        mov ebx, esi
        push 9
        pop rsi
        mov rdx, rcx
        call hook_add
        test rax, rax
        je gui_LBB40_1
        mov r14, rax
        mov qword[rax + 40], r15
        mov dword[rax + 16], ebx
        call ticks
        mov ecx, ebx
        add rcx, rax
        mov qword[r14 + 24], rcx
        jmp gui_LBB40_4
gui_LBB40_1:
        xor r14d, r14d
gui_LBB40_4:
        mov rax, r14
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
DestroyTimerCallbackForFunction:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je gui_LBB41_2
        and qword[rdi + 40], 0
gui_LBB41_2:
        pop rbp
        ret
SetCallbackFunctionForEvent:
        test rdx, rdx
        je gui_LBB42_1
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdx
        mov rdx, rcx
        call hook_add
        test rax, rax
        je gui_LBB42_4
        mov qword[rax + 48], rbx
        jmp gui_LBB42_6
gui_LBB42_1:
        xor eax, eax
        ret
gui_LBB42_4:
        xor eax, eax
gui_LBB42_6:
        add rsp, 8
        pop rbx
        pop rbp
        ret
DestroyCallbackFunctionForEvent:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je gui_LBB43_2
        and qword[rdi + 48], 0
gui_LBB43_2:
        pop rbp
        ret
LoadFont:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 24
        test rdi, rdi
        je gui_LBB44_1
        mov rsi, rdi
        cmp byte[rdi], 67
        jne gui_LBB44_10
        cmp byte[rsi + 1], 72
        jne gui_LBB44_10
        cmp byte[rsi + 2], 65
        jne gui_LBB44_10
        cmp byte[rsi + 3], 82
        jne gui_LBB44_10
        cmp byte[rsi + 4], 46
        jne gui_LBB44_10
        cmp byte[rsi + 5], 77
        jne gui_LBB44_10
        cmp byte[rsi + 6], 84
        jne gui_LBB44_10
        cmp byte[rsi + 7], 0
        lea rax, [gui_L_str]
        cmove rsi, rax
gui_LBB44_10:
        xor ebx, ebx
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js gui_LBB44_18
        mov r14, rax
        xor ebx, ebx
        push 5
        pop rdi
        lea r15, [rbp - 48]
        push 16
        pop rcx
        mov rsi, rax
        mov rdx, r15
        xor r8d, r8d
        call native_call
        cmp rax, 16
        sete al
        cmp dword[r15], 825255531
        sete cl
        and cl, al
        cmp dword[r15 + 4], 524304
        sete dl
        mov eax, dword[r15 + 8]
        cmp eax, 16
        setae sil
        and sil, dl
        and sil, cl
        cmp sil, 1
        jne gui_LBB44_17
        mov edx, eax
        xor ebx, ebx
        push 7
        pop rdi
        mov rsi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov ecx, dword[rbp - 40]
        cmp rax, rcx
        jne gui_LBB44_17
        mov edi, 4096
        call alloc
        test rax, rax
        je gui_LBB44_16
        mov rbx, rax
        push 5
        pop rdi
        mov ecx, 4096
        mov rsi, r14
        mov rdx, rax
        xor r8d, r8d
        call native_call
        cmp rax, 4096
        je gui_LBB44_17
        mov rdi, rbx
        call release
gui_LBB44_16:
        xor ebx, ebx
gui_LBB44_17:
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        jmp gui_LBB44_18
gui_LBB44_1:
        xor ebx, ebx
gui_LBB44_18:
        mov rax, rbx
        add rsp, 24
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
alloc:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor r14d, r14d
        push 10
        pop rdi
        push 48
        pop rsi
        mov rdx, rbx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jle gui_LBB45_4
        xor ecx, ecx
        test rbx, rbx
        cmovle rbx, rcx
gui_LBB45_2:
        cmp rbx, rcx
        je gui_LBB45_3
        mov byte[rax + rcx], 0
        inc rcx
        jmp gui_LBB45_2
gui_LBB45_3:
        mov r14, rax
gui_LBB45_4:
        mov rax, r14
        pop rbx
        pop r14
        pop rbp
        ret
FreeFont:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp release
RedrawControl:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        call root
        test rax, rax
        je gui_LBB47_5
        mov rbx, rax
        mov dword[rax + 76], 1
        mov r14, qword[rax + 160]
        test r14, r14
        je gui_LBB47_5
        mov ecx, dword[r14]
        mov r8d, dword[r14 + 4]
        mov rdi, r14
        xor esi, esi
        xor edx, edx
        mov r9d, 15397108
        call box
        mov r15, rbx
        add r15, 16
gui_LBB47_3:
        mov r15, qword[r15]
        test r15, r15
        je gui_LBB47_4
        mov rdi, rbx
        mov rsi, r15
        xor edx, edx
        xor ecx, ecx
        call draw
        add r15, 8
        jmp gui_LBB47_3
gui_LBB47_4:
        lea rdi, [r14 + 8]
        mov esi, dword[r14]
        mov edx, dword[r14 + 4]
        call blit
        and dword[rbx + 76], 0
gui_LBB47_5:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
box:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        xor eax, eax
        test ecx, ecx
        cmovle ecx, eax
        test r8d, r8d
        cmovle r8d, eax
        mov r10d, edx
gui_LBB48_1:
        cmp eax, r8d
        je gui_LBB48_11
        lea r11d, [rax + rdx]
        cmp r11d, dword[rdi + 4]
        jge gui_LBB48_11
        test r11d, r11d
        js gui_LBB48_10
        mov r11d, esi
        mov ebx, ecx
gui_LBB48_5:
        sub ebx, 1
        jb gui_LBB48_10
        mov r14d, dword[rdi]
        cmp r11d, r14d
        jge gui_LBB48_10
        test r11d, r11d
        js gui_LBB48_9
        imul r14d, r10d
        add r14d, r11d
        movsxd r14, r14d
        mov dword[rdi + 4*r14 + 8], r9d
gui_LBB48_9:
        inc r11d
        jmp gui_LBB48_5
gui_LBB48_10:
        inc eax
        inc r10d
        jmp gui_LBB48_1
gui_LBB48_11:
        pop rbx
        pop r14
        pop rbp
        ret
        align 4
gui_LCPI49_0:
        dd 0x3f800000
draw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 72
        mov r12d, edx
        mov qword[rbp - 104], rdi
        mov rdi, qword[rdi + 160]
        add r12d, dword[rsi + 48]
        cmp r12d, dword[rdi]
        jge gui_LBB49_46
        mov ebx, ecx
        mov r15, rsi
        add ebx, dword[rsi + 52]
        mov r14d, dword[rsi + 56]
        mov r13d, dword[rsi + 60]
        cmp ebx, dword[rdi + 4]
        setl al
        mov ecx, r14d
        neg ecx
        cmp r12d, ecx
        setg cl
        mov edx, r13d
        neg edx
        cmp ebx, edx
        setg dl
        and dl, cl
        and dl, al
        cmp dl, 1
        jne gui_LBB49_46
        mov eax, dword[r15 + 64]
        lea ecx, [rax - 3]
        cmp ecx, 3
        mov qword[rbp - 80], rbx
        mov qword[rbp - 96], r12
        mov qword[rbp - 56], rdi
        jae gui_LBB49_3
        mov esi, r12d
        mov edx, ebx
        mov ecx, r14d
        mov r8d, r13d
        mov r9d, 13227227
        call box
        mov eax, dword[r15 + 64]
        cmp eax, 4
        je gui_LBB49_24
        cmp eax, 3
        jne gui_LBB49_26
        cvtsi2ss xmm0, r14d
        mulss xmm0, dword[r15 + 128]
        cvttss2si ecx, xmm0
        mov rdi, qword[rbp - 56]
        mov esi, r12d
        mov edx, ebx
        mov r8d, r13d
        mov r9d, 4631753
        jmp gui_LBB49_12
gui_LBB49_3:
        cmp eax, 6
        je gui_LBB49_28
        cmp eax, 1
        mov qword[rbp - 72], r14
        jne gui_LBB49_27
        mov r14, qword[rbp - 104]
        cmp qword[r14 + 24], r15
        mov eax, 21930
        mov r9d, 7899546
        cmove r9d, eax
        mov esi, r12d
        mov edx, ebx
        mov rcx, qword[rbp - 72]
        mov r8d, r13d
        call box
        lea esi, [r12 + 1]
        lea edx, [rbx + 1]
        mov rax, r14
        mov r14, qword[rbp - 72]
        lea ecx, [r14 - 2]
        lea r8d, [r13 - 2]
        cmp qword[rax + 40], r15
        je gui_LBB49_6
        cmp qword[rax + 32], r15
        mov eax, 13757951
        mov r9d, 16777215
        cmove r9d, eax
        jmp gui_LBB49_8
gui_LBB49_24:
        cvtsi2ss xmm0, r12d
        cvtsi2ss xmm1, r14d
        movss xmm2, dword[r15 + 132]
        movss xmm3, dword[gui_LCPI49_0]
        subss xmm3, xmm2
        mulss xmm3, xmm1
        mulss xmm3, dword[r15 + 128]
        addss xmm3, xmm0
        cvttss2si esi, xmm3
        mulss xmm2, xmm1
        cvttss2si ecx, xmm2
        mov rdi, qword[rbp - 56]
        mov edx, ebx
        mov r8d, r13d
        jmp gui_LBB49_25
gui_LBB49_27:
        cmp dword[r15 + 68], 0
        je gui_LBB49_29
gui_LBB49_28:
        mov r9d, dword[r15 + 84]
        mov esi, r12d
        mov edx, ebx
        mov ecx, r14d
        mov r8d, r13d
        jmp gui_LBB49_12
gui_LBB49_26:
        cvtsi2ss xmm0, ebx
        cvtsi2ss xmm1, r13d
        movss xmm2, dword[r15 + 132]
        movss xmm3, dword[gui_LCPI49_0]
        subss xmm3, xmm2
        mulss xmm3, xmm1
        mulss xmm3, dword[r15 + 128]
        addss xmm3, xmm0
        cvttss2si edx, xmm3
        mulss xmm2, xmm1
        cvttss2si r8d, xmm2
        mov rdi, qword[rbp - 56]
        mov esi, r12d
        mov ecx, r14d
gui_LBB49_25:
        mov r9d, 5864857
        jmp gui_LBB49_12
gui_LBB49_6:
        mov r9d, 8960731
gui_LBB49_8:
        mov rdi, qword[rbp - 56]
gui_LBB49_12:
        call box
gui_LBB49_13:
        mov rcx, qword[r15 + 88]
        test rcx, rcx
        je gui_LBB49_43
        cmp dword[r15 + 64], 2
        mov eax, r12d
        mov qword[rbp - 48], rax
        mov rbx, qword[rbp - 80]
        mov eax, ebx
        mov qword[rbp - 64], rax
        je gui_LBB49_16
        mov rdi, rcx
        mov qword[rbp - 72], rcx
        call length
        shl eax, 3
        sub r14d, eax
        push 2
        pop rcx
        mov eax, r14d
        cdq
        idiv ecx
        add eax, r12d
        mov qword[rbp - 48], rax
        add r13d, -16
        mov eax, r13d
        cdq
        idiv ecx
        mov rcx, qword[rbp - 72]
        add eax, ebx
        mov qword[rbp - 64], rax
gui_LBB49_16:
        cmp qword[r15 + 96], 0
        je gui_LBB49_40
        xor r14d, r14d
gui_LBB49_18:
        mov rdi, rcx
        call length
        cdqe
        cmp r14, rax
        jge gui_LBB49_43
        xor r12d, r12d
gui_LBB49_20:
        cmp r12d, 16
        je gui_LBB49_36
        mov rax, qword[rbp - 64]
        lea ebx, [r12 + rax]
        xor r13d, r13d
gui_LBB49_22:
        cmp r13d, 8
        je gui_LBB49_23
        mov rax, qword[r15 + 88]
        mov rcx, qword[r15 + 96]
        movzx eax, byte[rax + r14]
        shl eax, 4
        or eax, r12d
        movzx eax, byte[rcx + rax]
        mov ecx, r13d
        shl eax, cl
        test al, al
        jns gui_LBB49_39
        mov rax, qword[rbp - 48]
        lea esi, [rax + r13]
        mov r9d, dword[r15 + 80]
        mov rdi, qword[rbp - 56]
        mov edx, ebx
        push 1
        pop rcx
        mov r8d, ecx
        call box
gui_LBB49_39:
        inc r13d
        jmp gui_LBB49_22
gui_LBB49_23:
        inc r12d
        jmp gui_LBB49_20
gui_LBB49_36:
        inc r14
        mov rcx, qword[r15 + 88]
        mov rax, qword[rbp - 48]
        add eax, 8
        mov qword[rbp - 48], rax
        mov r12, qword[rbp - 96]
        jmp gui_LBB49_18
gui_LBB49_40:
        cmp dword[rbp - 48], 0
        js gui_LBB49_43
        cmp dword[rbp - 64], 0
        js gui_LBB49_43
        mov rsi, qword[rbp - 48]
        shl esi, 16
        or esi, dword[rbp - 64]
        mov edx, -2013265920
        or edx, dword[r15 + 80]
        mov rdi, qword[rbp - 56]
        call text_to
gui_LBB49_43:
        lea rbx, [r15 + 16]
        mov r14, qword[rbp - 80]
gui_LBB49_44:
        mov rbx, qword[rbx]
        test rbx, rbx
        je gui_LBB49_46
        mov ecx, r14d
        sub ecx, dword[r15 + 144]
        mov rdi, qword[rbp - 104]
        mov rsi, rbx
        mov edx, r12d
        call draw
        add rbx, 8
        jmp gui_LBB49_44
gui_LBB49_46:
        add rsp, 72
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gui_LBB49_29:
        cmp eax, 7
        jne gui_LBB49_13
        mov dword[rbp - 48], 0
        test r14d, r14d
        mov eax, 0
        cmovg eax, r14d
        mov dword[rbp - 84], eax
        test r13d, r13d
        mov eax, 0
        cmovg eax, r13d
        mov dword[rbp - 88], eax
        xor eax, eax
        mov qword[rbp - 112], r13
gui_LBB49_31:
        cmp eax, dword[rbp - 88]
        je gui_LBB49_13
        mov qword[rbp - 64], rax
        lea r14d, [rax + rbx]
        mov eax, dword[rbp - 48]
        mov r13d, eax
        mov ebx, dword[rbp - 84]
gui_LBB49_33:
        sub ebx, 1
        jb gui_LBB49_34
        movsxd rax, dword[r15 + 148]
        movsxd r13, r13d
        imul rax, r13
        movzx ecx, word[r15 + rax + 168]
        movzx r9d, byte[r15 + rax + 170]
        shl r9d, 16
        or r9d, ecx
        mov rdi, qword[rbp - 56]
        mov esi, r12d
        mov edx, r14d
        push 1
        pop rcx
        mov r8d, ecx
        call box
        inc r13d
        inc r12d
        jmp gui_LBB49_33
gui_LBB49_34:
        mov rax, qword[rbp - 64]
        inc eax
        mov r14, qword[rbp - 72]
        add dword[rbp - 48], r14d
        mov rbx, qword[rbp - 80]
        mov r12, qword[rbp - 96]
        mov r13, qword[rbp - 112]
        jmp gui_LBB49_31
SpecialRedrawControl:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp RedrawControl
        align 4
gui_LCPI51_0:
        dd 0x3f800000
LibGUImain:
        test rdi, rdi
        je gui_LBB51_4
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov rbx, rdi
        cmp dword[rdi + 64], 0
        jne gui_LBB51_3
        cmp qword[rbx + 160], 0
        je gui_LBB51_5
gui_LBB51_3:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
gui_LBB51_4:
        ret
gui_LBB51_5:
        mov ecx, dword[rbx + 52]
        mov r14d, dword[rbx + 56]
        mov r15d, dword[rbx + 60]
        mov eax, r15d
        shl eax, 16
        or eax, r14d
        movsxd rdx, eax
        movzx eax, word[rbx + 48]
        shl ecx, 16
        or ecx, eax
        push 13
        pop rdi
        push 31
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        js gui_LBB51_3
        mov eax, r14d
        imul eax, r15d
        shl eax, 2
        movsxd rdi, eax
        add rdi, 8
        call alloc
        test rax, rax
        je gui_LBB51_3
        mov qword[rbx + 160], rax
        mov dword[rax], r14d
        mov qword[rbp - 80], rax
        mov dword[rax + 4], r15d
        lea rdx, [gui_L_str_1]
        push 13
        pop rdi
        push 35
        pop rsi
        push 6
        pop rcx
        xor r8d, r8d
        call native_call
        mov rdi, rbx
        call RedrawControl
        lea rax, [rbx + 104]
        mov qword[rbp - 72], rax
        lea r13, [rbp - 64]
gui_LBB51_8:
        cmp dword[rbx + 72], 0
        jne gui_LBB51_53
        call ticks
        mov r12, rax
        mov rdi, rbx
        mov rsi, rax
        call pulse
        push 1
        pop r15
        test eax, eax
        jne gui_LBB51_12
        cmp qword[rbx + 112], 0
        jne gui_LBB51_12
        xor eax, eax
        cmp qword[rbx + 40], 1
        setae al
        lea r15, [2*rax - 1]
gui_LBB51_12:
        mov r14, qword[rbp - 72]
gui_LBB51_13:
        mov r14, qword[r14]
        test r14, r14
        je gui_LBB51_17
        mov rax, qword[r14 + 40]
        test rax, rax
        je gui_LBB51_13
        push 1
        pop r15
        cmp r12, qword[r14 + 24]
        jl gui_LBB51_13
        movsxd rcx, dword[r14 + 16]
        add rcx, r12
        mov qword[r14 + 24], rcx
        mov rdi, qword[r14 + 56]
        call rax
        jmp gui_LBB51_13
gui_LBB51_17:
        mov rax, qword[rbx + 112]
        test rax, rax
        je gui_LBB51_19
        mov rdi, qword[rbx + 120]
        call rax
gui_LBB51_19:
        cmp dword[rbx + 76], 0
        je gui_LBB51_21
        mov rdi, rbx
        call RedrawControl
gui_LBB51_21:
        cmp dword[rbx + 72], 0
        jne gui_LBB51_53
        mov esi, 67110935
        push 15
        pop rdi
        mov rdx, r15
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        js gui_LBB51_53
        mov r15, rax
        xorps xmm0, xmm0
        movaps dqword[rbp - 64], xmm0
        and dword[rbp - 48], 0
        bt r15d, 11
        jae gui_LBB51_25
        push 1
        pop rax
        mov dword[rbp - 64], eax
        mov dword[rbx + 76], eax
gui_LBB51_25:
        test r15b, 1
        je gui_LBB51_31
        mov dword[rbp - 64], 2
        mov esi, 204
        push 13
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov dword[rbp - 52], eax
        cmp eax, 13
        je gui_LBB51_30
        cmp eax, 32
        je gui_LBB51_30
        cmp eax, 27
        jne gui_LBB51_31
        or r15, 16
        jmp gui_LBB51_31
gui_LBB51_30:
        mov rdi, qword[rbx + 24]
        push 31
        pop rsi
        call gui_emit
        mov rdi, qword[rbx + 24]
        push 32
        pop rsi
        call gui_emit
gui_LBB51_31:
        test r15d, 67108870
        jne gui_LBB51_33
        cmp qword[rbx + 40], 0
        je gui_LBB51_45
gui_LBB51_33:
        call pointer_event
        mov dword[rbp - 64], 6
        movsx esi, ax
        mov dword[rbp - 60], esi
        mov edx, eax
        sar edx, 16
        mov dword[rbp - 56], edx
        shr rax, 32
        mov dword[rbp - 48], eax
        and dword[rbp - 44], 0
        mov rdi, rbx
        lea rcx, [rbp - 44]
        call hit
        mov r12, qword[rbx + 32]
        cmp rax, r12
        je gui_LBB51_35
        mov qword[rbx + 32], rax
        mov dword[rbx + 76], 1
        mov rdi, r12
        push 30
        pop rsi
        call gui_emit
        mov rdi, qword[rbx + 32]
        push 29
        pop rsi
        call gui_emit
        mov r12, qword[rbx + 32]
gui_LBB51_35:
        test r12, r12
        setne al
        and al, byte[rbp - 47]
        cmp al, 1
        jne gui_LBB51_41
        mov rdi, r12
        call SetFocuse
        mov eax, dword[r12 + 64]
        cmp eax, 1
        jne gui_LBB51_38
        mov qword[rbx + 40], r12
        push 31
        jmp gui_LBB51_39
gui_LBB51_38:
        cvtsi2ss xmm0, dword[rbp - 44]
        xor ecx, ecx
        cmp eax, 5
        sete cl
        cvtsi2ss xmm1, dword[r12 + 4*rcx + 56]
        divss xmm0, xmm1
        xorps xmm1, xmm1
        cmpltss xmm1, xmm0
        minss xmm0, dword[gui_LCPI51_0]
        andps xmm0, xmm1
        movss dword[r12 + 128], xmm0
        push 33
gui_LBB51_39:
        pop rsi
        mov rdi, r12
        call gui_emit
gui_LBB51_41:
        mov rdi, qword[rbx + 40]
        test rdi, rdi
        je gui_LBB51_45
        test byte[rbp - 48], 1
        jne gui_LBB51_45
        and qword[rbx + 40], 0
        mov dword[rbx + 76], 1
        cmp rdi, qword[rbx + 32]
        jne gui_LBB51_45
        push 32
        pop rsi
        call gui_emit
gui_LBB51_45:
        test r15b, 16
        jne gui_LBB51_52
        cmp dword[rbp - 64], 0
        je gui_LBB51_8
        mov r14, qword[rbp - 72]
gui_LBB51_48:
        mov r14, qword[r14]
        test r14, r14
        je gui_LBB51_8
        mov rax, qword[r14 + 48]
        test rax, rax
        je gui_LBB51_48
        mov ecx, dword[r14 + 8]
        cmp ecx, dword[rbp - 64]
        jne gui_LBB51_48
        mov rsi, qword[r14 + 56]
        mov rdi, r13
        call rax
        jmp gui_LBB51_48
gui_LBB51_52:
        push 36
        pop rsi
        mov rdi, rbx
        call gui_emit
gui_LBB51_53:
        and qword[rbx + 160], 0
        mov rdi, qword[rbp - 80]
        call release
        jmp gui_LBB51_3
        align 4
gui_LCPI52_0:
        dd 0x3d4ccccd
gui_LCPI52_1:
        dd 0x3f800000
pulse:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, rsi
        mov r14, rdi
        movsxd rax, dword[rdi + 140]
        test rax, rax
        je gui_LBB52_1
        push 1
        pop r15
        cmp rbx, qword[r14 + 152]
        jl gui_LBB52_4
        add rax, rbx
        mov qword[r14 + 152], rax
        movss xmm0, dword[r14 + 128]
        addss xmm0, dword[gui_LCPI52_0]
        movss xmm1, dword[gui_LCPI52_1]
        cmpltss xmm1, xmm0
        andnps xmm1, xmm0
        movss dword[r14 + 128], xmm1
        mov rdi, r14
        call root
        mov dword[rax + 76], 1
        jmp gui_LBB52_4
gui_LBB52_1:
        xor r15d, r15d
gui_LBB52_4:
        add r14, 16
gui_LBB52_5:
        mov r14, qword[r14]
        test r14, r14
        je gui_LBB52_6
        mov rdi, r14
        mov rsi, rbx
        call pulse
        or r15d, eax
        add r14, 8
        jmp gui_LBB52_5
gui_LBB52_6:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
gui_emit:
        push rbp
        mov rbp, rsp
        test rdi, rdi
        je gui_LBB53_7
        lea rax, [rdi + 104]
gui_LBB53_2:
        mov rax, qword[rax]
        test rax, rax
        je gui_LBB53_7
        mov rcx, qword[rax + 32]
        test rcx, rcx
        je gui_LBB53_2
        cmp dword[rax + 12], 0
        jne gui_LBB53_2
        cmp dword[rax + 8], esi
        jne gui_LBB53_2
        mov rsi, qword[rax + 56]
        pop rbp
        jmp rcx
gui_LBB53_7:
        pop rbp
        ret
hit:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 24
        mov qword[rbp - 56], rcx
        mov ebx, esi
        mov r12, rdi
        add r12, 16
        xor r13d, r13d
        mov dword[rbp - 44], edx
gui_LBB54_1:
        mov r12, qword[r12]
        test r12, r12
        je gui_LBB54_10
        mov r15d, ebx
        sub r15d, dword[r12 + 48]
        cmp r15d, dword[r12 + 56]
        jae gui_LBB54_3
        mov r14d, edx
        sub r14d, dword[r12 + 52]
        cmp r14d, dword[r12 + 60]
        jae gui_LBB54_3
        mov edx, dword[r12 + 144]
        add edx, r14d
        mov rdi, r12
        mov esi, r15d
        mov rcx, qword[rbp - 56]
        call hit
        mov edx, dword[rbp - 44]
        test rax, rax
        jne gui_LBB54_9
        mov ecx, dword[r12 + 64]
        cmp ecx, 5
        ja gui_LBB54_3
        push 50
        pop rax
        bt eax, ecx
        mov rax, r13
        jae gui_LBB54_9
        cmp ecx, 5
        cmove r15d, r14d
        mov rax, qword[rbp - 56]
        mov dword[rax], r15d
        mov rax, r12
        jmp gui_LBB54_9
gui_LBB54_3:
        mov rax, r13
gui_LBB54_9:
        add r12, 8
        mov r13, rax
        jmp gui_LBB54_1
gui_LBB54_10:
        mov rax, r13
        add rsp, 24
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
gui_L_str:
        db 47,83,89,83,47,70,79,78,84,83,47,70,79,78,84,48,49,46,75,83,70,0
gui_L_str_1:
        db 108,105,98,71,85,73,0
virtual at image_end

end virtual
