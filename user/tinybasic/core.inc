; Generated native x86-64 assembly.
Poke2:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov r14d, esi
        mov ebx, edi
        call core_cell
        mov ecx, r14d
        mov byte[rax], ch
        inc ebx
        mov edi, ebx
        call core_cell
        mov byte[rax], r14b
        pop rbx
        pop r14
        pop rbp
        ret
core_cell:
        cmp edi, 65536
        jae tinybasic_LBB1_2
        mov ecx, edi
        lea rax, [Core]
        add rax, rcx
        ret
tinybasic_LBB1_2:
        push rbp
        mov rbp, rsp
        lea rdi, [tinybasic_L_str_95]
        call console_text
        push 1
        pop rdi
        call tiny_exit
Peek2:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        call core_cell
        movzx r14d, byte[rax]
        shl r14d, 8
        inc ebx
        mov edi, ebx
        call core_cell
        movzx eax, byte[rax]
        or eax, r14d
        pop rbx
        pop r14
        pop rbp
        ret
Ouch:
        cmp dil, 13
        jne tinybasic_LBB3_2
        mov dil, 10
        xor eax, eax
        jmp tinybasic_LBB3_4
tinybasic_LBB3_2:
        lea eax, [rdi - 127]
        cmp al, -95
        jae tinybasic_LBB3_3
        ret
tinybasic_LBB3_3:
        mov al, byte[Core+191]
        inc al
tinybasic_LBB3_4:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov byte[Core+191], al
        movsx ebx, dil
        mov edi, ebx
        call console_byte
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp transcript_byte
console_byte:
        push rbp
        mov rbp, rsp
        sub rsp, 16
        lea rdx, [rbp - 1]
        mov byte[rdx], dil
        push 14
        pop rdi
        push 1
        pop rcx
        mov rsi, rcx
        xor r8d, r8d
        call native_call
        add rsp, 16
        pop rbp
        ret
transcript_byte:
        push rbp
        mov rbp, rsp
        cmp dword[recording], 0
        je tinybasic_LBB5_3
        test byte[record_failed], 1
        jne tinybasic_LBB5_3
        mov eax, dword[transcript_count]
        lea ecx, [rax + 1]
        mov dword[transcript_count], ecx
        lea rdx, [transcript]
        mov byte[rax + rdx], dil
        cmp ecx, 512
        jne tinybasic_LBB5_3
        pop rbp
        jmp flush_transcript
tinybasic_LBB5_3:
        pop rbp
        ret
Inch:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rsi, qword[inFile]
        lea r14, [script_buffer]
        push 5
        pop r15
tinybasic_LBB6_1:
        test rsi, rsi
        js tinybasic_LBB6_15
        mov eax, dword[script_offset]
        cmp eax, dword[script_count]
        jne tinybasic_LBB6_6
        mov ecx, 512
        mov rdi, r15
        mov rdx, r14
        xor r8d, r8d
        call native_call
        test rax, rax
        js tinybasic_LBB6_24
        mov rsi, qword[inFile]
        je tinybasic_LBB6_9
        mov dword[script_count], eax
        xor eax, eax
tinybasic_LBB6_6:
        lea ecx, [rax + 1]
        mov dword[script_offset], ecx
        mov eax, eax
        movzx ebx, byte[rax + r14]
        cmp ebx, 10
        je tinybasic_LBB6_12
        cmp ebx, 13
        jne tinybasic_LBB6_8
tinybasic_LBB6_12:
        mov al, byte[Inch.previous]
        mov byte[Inch.previous], bl
        cmp bl, 10
        jne tinybasic_LBB6_11
        cmp al, 13
        je tinybasic_LBB6_1
        jmp tinybasic_LBB6_11
tinybasic_LBB6_8:
        test ebx, ebx
        jne tinybasic_LBB6_14
tinybasic_LBB6_9:
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        or qword[inFile], -1
        movzx eax, byte[Inch.previous]
        cmp eax, 13
        ja tinybasic_LBB6_11
        mov ecx, 9217
        bt ecx, eax
        jae tinybasic_LBB6_11
tinybasic_LBB6_15:
        push 14
        pop rdi
        lea rdx, [rbp - 25]
        push 1
        pop rcx
        xor esi, esi
        xor r8d, r8d
        call native_call
        cmp rax, 1
        jne tinybasic_LBB6_25
        mov bl, byte[rbp - 25]
        cmp bl, 4
        je tinybasic_LBB6_25
        movzx eax, bl
        movsx r14d, bl
        cmp eax, 8
        je tinybasic_LBB6_26
        cmp eax, 13
        je tinybasic_LBB6_11
        cmp eax, 10
        jne tinybasic_LBB6_20
tinybasic_LBB6_11:
        push 13
        pop rdi
        call Ouch
        mov bl, 13
        jmp tinybasic_LBB6_23
tinybasic_LBB6_14:
        mov byte[Inch.previous], bl
        movsx edi, bl
        call Ouch
        jmp tinybasic_LBB6_23
tinybasic_LBB6_26:
        lea rdi, [tinybasic_L_str]
        call console_text
        jmp tinybasic_LBB6_22
tinybasic_LBB6_20:
        lea eax, [rbx - 32]
        cmp al, 94
        ja tinybasic_LBB6_22
        mov edi, r14d
        call console_byte
tinybasic_LBB6_22:
        mov edi, r14d
        call transcript_byte
tinybasic_LBB6_23:
        mov eax, ebx
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
tinybasic_LBB6_24:
        lea rdi, [tinybasic_L_str_97]
        call console_text
        push 1
        pop rdi
        call tiny_exit
tinybasic_LBB6_25:
        xor edi, edi
        call tiny_exit
console_text:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
tinybasic_LBB7_1:
        mov al, byte[rbx]
        test al, al
        je tinybasic_LBB7_3
        inc rbx
        movsx edi, al
        call console_byte
        jmp tinybasic_LBB7_1
tinybasic_LBB7_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
StopIt:
        push rbp
        mov rbp, rsp
        mov eax, dword[Broken]
        pop rbp
        ret
OutStr:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov rbx, rdi
tinybasic_LBB9_1:
        mov al, byte[rbx]
        test al, al
        je tinybasic_LBB9_3
        inc rbx
        movsx edi, al
        call Ouch
        jmp tinybasic_LBB9_1
tinybasic_LBB9_3:
        add rsp, 8
        pop rbx
        pop rbp
        ret
OutLn:
        push rbp
        mov rbp, rsp
        lea rdi, [tinybasic_L_str_1]
        pop rbp
        jmp OutStr
OutInt:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov ebx, edi
        test edi, edi
        jns tinybasic_LBB11_2
        push 45
        pop rdi
        call Ouch
        neg ebx
tinybasic_LBB11_2:
        push 10
        pop r14
        cmp ebx, 10
        jb tinybasic_LBB11_4
        mov eax, ebx
        xor edx, edx
        div r14d
        mov edi, eax
        call OutInt
tinybasic_LBB11_4:
        mov eax, ebx
        xor edx, edx
        div r14d
        or dl, 48
        movzx edi, dl
        pop rbx
        pop r14
        pop rbp
        jmp Ouch
OutHex:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        cmp esi, 2
        jl tinybasic_LBB12_2
        mov edi, ebx
        sar edi, 4
        dec esi
        call OutHex
tinybasic_LBB12_2:
        and ebx, 15
        lea eax, [rbx + 48]
        lea ecx, [rbx + 55]
        cmp ebx, 10
        movzx ecx, cl
        movzx eax, al
        cmovae eax, ecx
        movzx edi, al
        add rsp, 8
        pop rbx
        pop rbp
        jmp Ouch
ShowSubs:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call OutLn
        lea rdi, [tinybasic_L_str_2]
        call OutStr
        mov edi, dword[SubStk]
        push 5
        pop rsi
        call OutHex
        mov ebx, dword[SubStk]
        lea r14, [tinybasic_L_str_3]
tinybasic_LBB13_1:
        cmp ebx, dword[UserEnd]
        jge tinybasic_LBB13_3
        mov rdi, r14
        call OutStr
        mov edi, ebx
        call Peek2
        mov edi, eax
        call OutInt
        add ebx, 2
        jmp tinybasic_LBB13_1
tinybasic_LBB13_3:
        lea rdi, [tinybasic_L_str_4]
        pop rbx
        pop r14
        pop rbp
        jmp OutStr
ShowExSt:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call OutLn
        lea rdi, [tinybasic_L_str_5]
        call OutStr
        mov edi, dword[ExpnTop]
        push 3
        pop rsi
        call OutHex
        mov ebx, dword[ExpnTop]
        test bl, 1
        jne tinybasic_LBB14_1
        lea r14, [tinybasic_L_str_3]
tinybasic_LBB14_5:
        cmp ebx, 127
        jg tinybasic_LBB14_7
        mov rdi, r14
        call OutStr
        mov edi, ebx
        call Peek2
        movsx edi, ax
        call OutInt
        add ebx, 2
        jmp tinybasic_LBB14_5
tinybasic_LBB14_1:
        lea r14, [tinybasic_L_str_6]
tinybasic_LBB14_2:
        cmp ebx, 127
        jg tinybasic_LBB14_7
        mov rdi, r14
        call OutStr
        mov edi, ebx
        call core_cell
        movzx edi, byte[rax]
        call OutInt
        inc ebx
        jmp tinybasic_LBB14_2
tinybasic_LBB14_7:
        lea rdi, [tinybasic_L_str_4]
        pop rbx
        pop r14
        pop rbp
        jmp OutStr
ShowVars:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r13d, edi
        shr r13d, 1
        and r13d, 31
        test edi, edi
        push 26
        pop r14
        cmovne r14d, r13d
        push 1
        pop r12
        cmove r13d, r12d
        call OutLn
        lea rdi, [tinybasic_L_str_7]
        call OutStr
        lea ebx, [2*r13 + 128]
tinybasic_LBB15_1:
        cmp r13d, r14d
        ja tinybasic_LBB15_5
        mov edi, ebx
        call Peek2
        xor r15d, r15d
        or r12d, eax
        je tinybasic_LBB15_4
        movsx r15d, ax
        lea rdi, [tinybasic_L_str_3]
        call OutStr
        lea eax, [r13 + 64]
        movsx edi, al
        call Ouch
        lea rdi, [tinybasic_L_str_8]
        call OutStr
        mov edi, r15d
        call OutInt
tinybasic_LBB15_4:
        inc r13d
        add ebx, 2
        mov r12d, r15d
        jmp tinybasic_LBB15_1
tinybasic_LBB15_5:
        lea rdi, [tinybasic_L_str_4]
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp OutStr
ShoMemDump:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov r15d, esi
        mov ebx, edi
        mov r14d, edi
        and r14d, -16
tinybasic_LBB16_1:
        call OutLn
        test r15d, r15d
        jle tinybasic_LBB16_20
        mov edi, ebx
        push 4
        pop rsi
        call OutHex
        lea rdi, [tinybasic_L_str_9]
        call OutStr
        cmp r14d, ebx
        mov r12d, ebx
        cmovg r12d, r14d
        mov r13d, r12d
        sub r13d, r14d
        mov r14d, r13d
tinybasic_LBB16_3:
        sub r14d, 1
        jb tinybasic_LBB16_5
        lea rdi, [tinybasic_L_str_10]
        call OutStr
        jmp tinybasic_LBB16_3
tinybasic_LBB16_5:
        mov r14d, r15d
        lea rdi, [tinybasic_L_str_3]
        call OutStr
        test r15d, r15d
        jle tinybasic_LBB16_7
        mov edi, ebx
        call core_cell
        movzx edi, byte[rax]
        push 2
        pop rsi
        call OutHex
        jmp tinybasic_LBB16_8
tinybasic_LBB16_7:
        lea rdi, [tinybasic_L_str_11]
        call OutStr
tinybasic_LBB16_8:
        inc ebx
        lea r15d, [r14 - 1]
        test bl, 15
        jne tinybasic_LBB16_5
        lea rdi, [tinybasic_L_str_11]
        call OutStr
        lea eax, [rbx - 1]
        mov dword[rbp - 44], eax
tinybasic_LBB16_10:
        sub r13d, 1
        jb tinybasic_LBB16_11
        lea rdi, [tinybasic_L_str_3]
        call OutStr
        jmp tinybasic_LBB16_10
tinybasic_LBB16_11:
        lea r13d, [r15 + 16]
tinybasic_LBB16_12:
        cmp r12d, dword[rbp - 44]
        jg tinybasic_LBB16_13
        test r14d, r14d
        jg tinybasic_LBB16_16
        mov eax, r12d
        and eax, 15
        cmp eax, r13d
        jge tinybasic_LBB16_13
tinybasic_LBB16_16:
        mov edi, r12d
        call core_cell
        mov cl, byte[rax]
        mov al, 92
        cmp cl, 13
        je tinybasic_LBB16_19
        mov al, 96
        cmp cl, 32
        jb tinybasic_LBB16_19
        movzx eax, cl
        cmp cl, 126
        push 126
        pop rcx
        cmovae eax, ecx
tinybasic_LBB16_19:
        movsx edi, al
        call Ouch
        inc r12d
        jmp tinybasic_LBB16_12
tinybasic_LBB16_13:
        mov r14d, r12d
        jmp tinybasic_LBB16_1
tinybasic_LBB16_20:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ShoLogVal:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        movsxd rax, edi
        lea rcx, [DebugLog]
        mov ebx, dword[rcx + 4*rax]
        call OutLn
        cmp ebx, -65537
        jg tinybasic_LBB17_2
        mov eax, ebx
        shr eax, 17
        and al, 31
        or al, 64
        movzx edi, al
        call Ouch
        lea rdi, [tinybasic_L_str_8]
        call OutStr
        mov edi, ebx
        and edi, 32767
        and ebx, 32768
        jmp tinybasic_LBB17_4
tinybasic_LBB17_2:
        cmp ebx, -32769
        jg tinybasic_LBB17_6
        lea rdi, [tinybasic_L_str_12]
        call OutStr
        mov edi, -32768
tinybasic_LBB17_4:
        sub edi, ebx
tinybasic_LBB17_5:
        add rsp, 8
        pop rbx
        pop rbp
        jmp OutInt
tinybasic_LBB17_6:
        test ebx, ebx
        js tinybasic_LBB17_11
        cmp ebx, 65535
        ja tinybasic_LBB17_10
        lea rdi, [tinybasic_L_str_14]
        call OutStr
        jmp tinybasic_LBB17_9
tinybasic_LBB17_11:
        lea rdi, [tinybasic_L_str_13]
        call OutStr
        mov edi, 286
        call Peek2
        add ebx, eax
        neg ebx
        push 3
        pop rsi
        mov edi, ebx
        add rsp, 8
        pop rbx
        pop rbp
        jmp OutHex
tinybasic_LBB17_10:
        lea rdi, [tinybasic_L_str_15]
        call OutStr
        push 4
        pop rsi
        mov edi, ebx
        call OutHex
        lea rdi, [tinybasic_L_str_8]
        call OutStr
        shr ebx, 16
tinybasic_LBB17_9:
        mov edi, ebx
        jmp tinybasic_LBB17_5
ShowLog:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        call OutLn
        lea rdi, [tinybasic_L_str_16]
        call OutStr
        mov edi, dword[LogHere]
        call OutInt
        lea rdi, [tinybasic_L_str_17]
        call OutStr
        mov ebx, dword[LogHere]
        cmp ebx, 4095
        jle tinybasic_LBB18_1
        and ebx, 4095
tinybasic_LBB18_5:
        cmp ebx, 4096
        je tinybasic_LBB18_1
        mov edi, ebx
        call ShoLogVal
        inc ebx
        jmp tinybasic_LBB18_5
tinybasic_LBB18_1:
        xor ebx, ebx
        mov r14d, 4095
tinybasic_LBB18_2:
        mov eax, dword[LogHere]
        and eax, r14d
        cmp ebx, eax
        jae tinybasic_LBB18_7
        mov edi, ebx
        call ShoLogVal
        inc ebx
        jmp tinybasic_LBB18_2
tinybasic_LBB18_7:
        call OutLn
        lea rdi, [tinybasic_L_str_18]
        call OutStr
        pop rbx
        pop r14
        pop rbp
        jmp OutLn
LogIt:
        push rbp
        mov rbp, rsp
        mov eax, dword[LogHere]
        lea ecx, [rax + 1]
        mov dword[LogHere], ecx
        and eax, 4095
        lea rcx, [DebugLog]
        mov dword[rcx + 4*rax], edi
        pop rbp
        ret
WarmStart:
        push rbp
        mov rbp, rsp
        push 34
        pop rdi
        call Peek2
        mov dword[UserEnd], eax
        mov dword[SubStk], eax
        push 38
        pop rdi
        mov esi, eax
        call Poke2
        and dword[Lino], 0
        and dword[ILPC], 0
        mov dword[ExpnTop], 128
        push 48
        pop rax
        mov dword[SvPt], eax
        mov dword[BP], eax
        xor ecx, ecx
        mov byte[Core+48], cl
        mov byte[Core+191], cl
        mov dword[InLend], eax
        pop rbp
        ret
ColdStart:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov edi, 286
        call Peek2
        cmp eax, 288
        jne tinybasic_LBB21_2
        mov esi, dword[ILend]
        jmp tinybasic_LBB21_3
tinybasic_LBB21_2:
        mov edi, 286
        call Peek2
        mov esi, eax
        add esi, 2048
        mov dword[ILend], esi
tinybasic_LBB21_3:
        add esi, 255
        and esi, -256
        push 32
        pop rbx
        mov edi, ebx
        call Poke2
        push 34
        pop rdi
        mov esi, 65534
        call Poke2
        mov edi, 65534
        mov esi, 57005
        call Poke2
        call WarmStart
        mov edi, ebx
        call Peek2
        lea ecx, [rax + 1]
        mov dword[SrcEnd], ecx
        mov edi, eax
        xor esi, esi
        call Poke2
        mov esi, dword[SrcEnd]
        inc esi
        mov dword[SrcEnd], esi
        push 36
        pop rdi
        add rsp, 8
        pop rbx
        pop rbp
        jmp Poke2
TBerror:
        cmp dword[ILPC], 0
        je tinybasic_LBB22_6
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        call OutLn
        mov eax, -32768
        sub eax, dword[ILPC]
        mov ecx, dword[LogHere]
        lea edx, [rcx + 1]
        mov dword[LogHere], edx
        and ecx, 4095
        lea rdx, [DebugLog]
        mov dword[rdx + 4*rcx], eax
        lea rdi, [tinybasic_L_str_19]
        call OutStr
        mov ebx, dword[ILPC]
        mov edi, 286
        call Peek2
        sub ebx, eax
        mov edi, ebx
        call OutInt
        lea rdi, [tinybasic_L_str_20]
        call OutStr
        mov ebx, dword[ILPC]
        mov edi, 286
        call Peek2
        sub ebx, eax
        mov edi, ebx
        call ExplainErr
        mov rdi, rax
        call OutStr
        cmp dword[Lino], 0
        jle tinybasic_LBB22_3
        lea rdi, [tinybasic_L_str_21]
        call OutStr
        mov edi, dword[Lino]
        call OutInt
tinybasic_LBB22_3:
        call OutLn
        cmp dword[Debugging], 0
        jle tinybasic_LBB22_5
        call ShowSubs
        call ShowExSt
        xor edi, edi
        call ShowVars
        lea rdi, [tinybasic_L_str_22]
        call OutStr
        mov edi, dword[BP]
        push 4
        pop rbx
        mov esi, ebx
        call OutHex
        lea rdi, [tinybasic_L_str_23]
        call OutStr
        push 32
        pop rdi
        call Peek2
        mov edi, eax
        mov esi, ebx
        call OutHex
        lea rdi, [tinybasic_L_str_24]
        call OutStr
        mov edi, 286
        call Peek2
        mov edi, eax
        mov esi, ebx
        call OutHex
        lea rdi, [tinybasic_L_str_4]
        call OutStr
        mov edi, dword[BP]
        add edi, -30
        and edi, -16
        push 64
        pop rsi
        call ShoMemDump
tinybasic_LBB22_5:
        and dword[Lino], 0
        mov dword[ExpnTop], 128
        and dword[ILPC], 0
        mov dword[BP], 48
        add rsp, 8
        pop rbx
        pop rbp
tinybasic_LBB22_6:
        ret
ExplainErr:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 40]
        cmp eax, 2
        jb tinybasic_LBB23_64
        test edi, edi
        je tinybasic_LBB23_2
        cmp edi, 330
        je tinybasic_LBB23_102
        cmp edi, 9
        je tinybasic_LBB23_55
        cmp edi, 13
        je tinybasic_LBB23_56
        cmp edi, 18
        je tinybasic_LBB23_57
        cmp edi, 20
        je tinybasic_LBB23_58
        cmp edi, 23
        je tinybasic_LBB23_59
        cmp edi, 25
        je tinybasic_LBB23_60
        cmp edi, 34
        je tinybasic_LBB23_61
        cmp edi, 37
        je tinybasic_LBB23_62
        cmp edi, 39
        je tinybasic_LBB23_63
        cmp edi, 46
        je tinybasic_LBB23_65
        cmp edi, 59
        je tinybasic_LBB23_66
        cmp edi, 62
        je tinybasic_LBB23_67
        cmp edi, 73
        je tinybasic_LBB23_68
        cmp edi, 75
        je tinybasic_LBB23_66
        cmp edi, 95
        je tinybasic_LBB23_69
        cmp edi, 104
        je tinybasic_LBB23_70
        cmp edi, 123
        je tinybasic_LBB23_71
        cmp edi, 124
        je tinybasic_LBB23_72
        cmp edi, 132
        je tinybasic_LBB23_73
        cmp edi, 133
        je tinybasic_LBB23_74
        cmp edi, 134
        je tinybasic_LBB23_75
        cmp edi, 139
        je tinybasic_LBB23_76
        cmp edi, 154
        je tinybasic_LBB23_77
        cmp edi, 164
        je tinybasic_LBB23_78
        cmp edi, 183
        je tinybasic_LBB23_79
        cmp edi, 184
        je tinybasic_LBB23_80
        cmp edi, 186
        je tinybasic_LBB23_81
        cmp edi, 188
        je tinybasic_LBB23_82
        cmp edi, 211
        je tinybasic_LBB23_83
        cmp edi, 224
        je tinybasic_LBB23_84
        cmp edi, 226
        je tinybasic_LBB23_85
        cmp edi, 232
        je tinybasic_LBB23_86
        cmp edi, 233
        je tinybasic_LBB23_87
        cmp edi, 234
        je tinybasic_LBB23_88
        cmp edi, 253
        je tinybasic_LBB23_89
        cmp edi, 259
        je tinybasic_LBB23_90
        cmp edi, 266
        je tinybasic_LBB23_86
        cmp edi, 267
        je tinybasic_LBB23_91
        cmp edi, 275
        je tinybasic_LBB23_92
        cmp edi, 284
        je tinybasic_LBB23_93
        cmp edi, 287
        je tinybasic_LBB23_86
        cmp edi, 288
        je tinybasic_LBB23_94
        cmp edi, 290
        je tinybasic_LBB23_95
        cmp edi, 293
        je tinybasic_LBB23_96
        cmp edi, 296
        je tinybasic_LBB23_97
        cmp edi, 298
        je tinybasic_LBB23_98
        cmp edi, 303
        je tinybasic_LBB23_99
        cmp edi, 304
        je tinybasic_LBB23_100
        cmp edi, 306
        je tinybasic_LBB23_101
        cmp edi, 8
        jne tinybasic_LBB23_103
        lea rax, [tinybasic_L_str_35]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_86:
        lea rax, [tinybasic_L_str_67]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_66:
        lea rax, [tinybasic_L_str_47]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_64:
        lea rax, [tinybasic_L_str_45]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_55:
        lea rax, [tinybasic_L_str_36]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_62:
        lea rax, [tinybasic_L_str_43]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_58:
        lea rax, [tinybasic_L_str_39]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_70:
        lea rax, [tinybasic_L_str_51]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_69:
        lea rax, [tinybasic_L_str_50]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_78:
        lea rax, [tinybasic_L_str_59]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_71:
        lea rax, [tinybasic_L_str_52]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_89:
        lea rax, [tinybasic_L_str_70]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_61:
        lea rax, [tinybasic_L_str_42]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_72:
        lea rax, [tinybasic_L_str_53]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_57:
        lea rax, [tinybasic_L_str_38]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_93:
        lea rax, [tinybasic_L_str_74]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_56:
        lea rax, [tinybasic_L_str_37]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_99:
        lea rax, [tinybasic_L_str_80]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_92:
        lea rax, [tinybasic_L_str_73]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_94:
        lea rax, [tinybasic_L_str_75]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_80:
        lea rax, [tinybasic_L_str_61]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_81:
        lea rax, [tinybasic_L_str_62]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_101:
        lea rax, [tinybasic_L_str_82]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_90:
        lea rax, [tinybasic_L_str_71]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_100:
        lea rax, [tinybasic_L_str_81]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_96:
        lea rax, [tinybasic_L_str_77]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_103:
        lea rax, [tinybasic_L_str_84]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_74:
        lea rax, [tinybasic_L_str_55]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_88:
        lea rax, [tinybasic_L_str_69]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_65:
        lea rax, [tinybasic_L_str_46]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_85:
        lea rax, [tinybasic_L_str_66]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_98:
        lea rax, [tinybasic_L_str_79]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_84:
        lea rax, [tinybasic_L_str_65]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_91:
        lea rax, [tinybasic_L_str_72]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_97:
        lea rax, [tinybasic_L_str_78]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_87:
        lea rax, [tinybasic_L_str_68]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_95:
        lea rax, [tinybasic_L_str_76]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_75:
        lea rax, [tinybasic_L_str_56]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_73:
        lea rax, [tinybasic_L_str_54]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_60:
        lea rax, [tinybasic_L_str_41]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_83:
        lea rax, [tinybasic_L_str_64]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_67:
        lea rax, [tinybasic_L_str_48]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_63:
        lea rax, [tinybasic_L_str_44]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_82:
        lea rax, [tinybasic_L_str_63]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_77:
        lea rax, [tinybasic_L_str_58]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_76:
        lea rax, [tinybasic_L_str_57]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_68:
        lea rax, [tinybasic_L_str_49]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_79:
        lea rax, [tinybasic_L_str_60]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_2:
        lea rax, [tinybasic_L_str_34]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_59:
        lea rax, [tinybasic_L_str_40]
        jmp tinybasic_LBB23_104
tinybasic_LBB23_102:
        lea rax, [tinybasic_L_str_83]
tinybasic_LBB23_104:
        pop rbp
        ret
PushSub:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov esi, dword[SubStk]
        cmp esi, dword[SrcEnd]
        jle tinybasic_LBB24_1
        mov ebx, edi
        add esi, -2
        mov dword[SubStk], esi
        push 38
        pop rdi
        call Poke2
        mov edi, dword[SubStk]
        mov esi, ebx
        call Poke2
        jmp tinybasic_LBB24_3
tinybasic_LBB24_1:
        call TBerror
tinybasic_LBB24_3:
        cmp dword[Debugging], 0
        jle tinybasic_LBB24_4
        add rsp, 8
        pop rbx
        pop rbp
        jmp ShowSubs
tinybasic_LBB24_4:
        add rsp, 8
        pop rbx
        pop rbp
        ret
PopSub:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, dword[SubStk]
        push 34
        pop rdi
        call Peek2
        dec eax
        cmp ebx, eax
        jge tinybasic_LBB25_1
        mov esi, dword[SubStk]
        add esi, 2
        mov dword[SubStk], esi
        push 38
        pop rdi
        call Poke2
        mov edi, dword[SubStk]
        add edi, -2
        add rsp, 8
        pop rbx
        pop rbp
        jmp Peek2
tinybasic_LBB25_1:
        call TBerror
        push -1
        pop rax
        add rsp, 8
        pop rbx
        pop rbp
        ret
PushExBy:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        mov edi, dword[ExpnTop]
        cmp edi, dword[InLend]
        jle tinybasic_LBB26_1
        dec edi
        mov dword[ExpnTop], edi
        call core_cell
        mov byte[rax], bl
        jmp tinybasic_LBB26_3
tinybasic_LBB26_1:
        call TBerror
tinybasic_LBB26_3:
        cmp dword[Debugging], 0
        jle tinybasic_LBB26_4
        add rsp, 8
        pop rbx
        pop rbp
        jmp ShowExSt
tinybasic_LBB26_4:
        add rsp, 8
        pop rbx
        pop rbp
        ret
PopExBy:
        push rbp
        mov rbp, rsp
        mov edi, dword[ExpnTop]
        cmp edi, 127
        jg tinybasic_LBB27_2
        lea eax, [rdi + 1]
        mov dword[ExpnTop], eax
        call core_cell
        movzx eax, byte[rax]
        jmp tinybasic_LBB27_3
tinybasic_LBB27_2:
        call TBerror
        push -1
        pop rax
tinybasic_LBB27_3:
        pop rbp
        ret
PushExInt:
        push rbp
        mov rbp, rsp
        mov esi, edi
        mov edi, dword[ExpnTop]
        add edi, -2
        mov dword[ExpnTop], edi
        cmp edi, dword[InLend]
        jge tinybasic_LBB28_2
        call TBerror
        jmp tinybasic_LBB28_3
tinybasic_LBB28_2:
        call Poke2
tinybasic_LBB28_3:
        cmp dword[Debugging], 0
        jle tinybasic_LBB28_4
        pop rbp
        jmp ShowExSt
tinybasic_LBB28_4:
        pop rbp
        ret
PopExInt:
        push rbp
        mov rbp, rsp
        mov edi, dword[ExpnTop]
        lea eax, [rdi + 1]
        mov dword[ExpnTop], eax
        cmp edi, 126
        jg tinybasic_LBB29_2
        lea eax, [rdi + 2]
        mov dword[ExpnTop], eax
        call Peek2
        cwde
        jmp tinybasic_LBB29_3
tinybasic_LBB29_2:
        call TBerror
        push -1
        pop rax
tinybasic_LBB29_3:
        pop rbp
        ret
DeHex:
        push rbp
        mov rbp, rsp
        mov dl, 32
        push -1
        pop rax
        lea rcx, [DeCaps]
tinybasic_LBB30_1:
        cmp dl, 47
        jg tinybasic_LBB30_4
        test dl, dl
        je tinybasic_LBB30_11
        movzx edx, byte[rdi]
        inc rdi
        and edx, 127
        mov dl, byte[rdx + rcx]
        jmp tinybasic_LBB30_1
tinybasic_LBB30_4:
        cmp dl, 71
        setae r8b
        lea r9d, [rdx - 58]
        cmp r9b, 7
        setb r9b
        or r9b, r8b
        je tinybasic_LBB30_5
tinybasic_LBB30_11:
        pop rbp
        ret
tinybasic_LBB30_5:
        xor eax, eax
        push -55
        pop r8
        push -48
        pop r9
tinybasic_LBB30_6:
        test esi, esi
        jle tinybasic_LBB30_11
        lea r10d, [rdx - 71]
        cmp r10b, -23
        jb tinybasic_LBB30_11
        mov r10d, r8d
        cmp dl, 64
        ja tinybasic_LBB30_10
        mov r10d, r9d
        cmp dl, 57
        ja tinybasic_LBB30_11
tinybasic_LBB30_10:
        movsx edx, dl
        shl eax, 4
        add eax, r10d
        add eax, edx
        movzx edx, byte[rdi]
        inc rdi
        and edx, 127
        mov dl, byte[rdx + rcx]
        dec esi
        jmp tinybasic_LBB30_6
SkipTo:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        mov ebx, esi
        mov r15d, edi
tinybasic_LBB31_1:
        lea r12d, [r15 + 1]
        mov edi, r15d
        call core_cell
        mov al, byte[rax]
        mov ecx, r12d
        test al, al
        jne tinybasic_LBB31_3
        mov ecx, r15d
        mov r14d, r15d
tinybasic_LBB31_3:
        cmp al, bl
        mov r15d, ecx
        cmove r15d, r12d
        cmove r14d, r12d
        je tinybasic_LBB31_5
        test al, al
        jne tinybasic_LBB31_1
tinybasic_LBB31_5:
        mov eax, r14d
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
FindLine:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov ebx, edi
        push 32
        pop rdi
        call Peek2
        mov r15d, eax
        push 13
        pop r14
tinybasic_LBB32_1:
        mov edi, r15d
        call Peek2
        cmp ebx, eax
        jle tinybasic_LBB32_3
        test eax, eax
        je tinybasic_LBB32_3
        add r15d, 2
        mov edi, r15d
        mov esi, r14d
        call SkipTo
        mov r15d, eax
        jmp tinybasic_LBB32_1
tinybasic_LBB32_3:
        mov eax, r15d
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
GoToLino:
        mov edi, dword[Lino]
        test edi, edi
        jle tinybasic_LBB33_1
        push rbp
        mov rbp, rsp
        mov eax, dword[LogHere]
        lea ecx, [rax + 1]
        mov dword[LogHere], ecx
        and eax, 4095
        lea rcx, [DebugLog]
        mov dword[rcx + 4*rax], edi
        cmp dword[Debugging], 0
        jle tinybasic_LBB33_4
        lea rdi, [tinybasic_L_str_25]
        call OutStr
        mov edi, dword[Lino]
        call OutInt
        lea rdi, [tinybasic_L_str_4]
        call OutStr
        mov edi, dword[Lino]
tinybasic_LBB33_4:
        call FindLine
        lea ecx, [rax + 1]
        mov dword[BP], ecx
        mov edi, eax
        call Peek2
        test eax, eax
        pop rbp
        je TBerror
        cmp dword[Lino], eax
        jne TBerror
        inc dword[BP]
        ret
tinybasic_LBB33_1:
        mov dword[BP], 48
        mov eax, dword[LogHere]
        lea ecx, [rax + 1]
        mov dword[LogHere], ecx
        and eax, 4095
        lea rcx, [DebugLog]
        and dword[rcx + 4*rax], 0
        ret
ListIt:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        mov ebx, esi
        mov r14d, edi
        test esi, esi
        cmove ebx, edi
        cmp edi, 1
        adc edi, 0
        call FindLine
        mov r12d, eax
        push 32
        pop r15
tinybasic_LBB34_1:
        cmp dword[Broken], 0
        jne tinybasic_LBB34_6
        test r14d, r14d
        setne r13b
        mov edi, r12d
        call Peek2
        cmp ebx, eax
        setl cl
        test eax, eax
        je tinybasic_LBB34_6
        and r13b, cl
        jne tinybasic_LBB34_6
        add r12d, 2
        mov edi, eax
        call OutInt
        mov edi, r15d
        call Ouch
        mov edi, r12d
tinybasic_LBB34_5:
        lea r12d, [rdi + 1]
        call core_cell
        movsx r13d, byte[rax]
        mov edi, r13d
        call Ouch
        mov edi, r12d
        cmp r13d, 13
        jg tinybasic_LBB34_5
        jmp tinybasic_LBB34_1
tinybasic_LBB34_6:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ConvtIL:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 56
        mov r13, rdi
        mov dword[ILend], 288
        mov edi, 286
        mov esi, 288
        call Poke2
        mov esi, dword[ILend]
        mov edi, 257
        call Poke2
        movsxd rax, dword[ILend]
        mov ecx, 32768
        sub ecx, eax
        mov dword[rbp - 48], ecx
        mov qword[rbp - 56], rax
        add eax, -32768
        mov qword[rbp - 72], rax
        xor r15d, r15d
        push -5
        pop rcx
        mov edx, 9217
tinybasic_LBB35_1:
        mov sil, byte[r13]
        test sil, sil
        je tinybasic_LBB35_2
        mov r12, rcx
        mov r14d, esi
        mov rbx, r13
tinybasic_LBB35_6:
        cmp r14b, 13
        ja tinybasic_LBB35_8
        movzx eax, r14b
        bt edx, eax
        jb tinybasic_LBB35_9
tinybasic_LBB35_8:
        mov r14b, byte[rbx + 1]
        inc rbx
        inc r12
        jmp tinybasic_LBB35_6
tinybasic_LBB35_9:
        mov rax, rbx
        sub rax, r13
        cmp rax, 5
        jl tinybasic_LBB35_30
        movzx eax, byte[r13 + 4]
        cmp eax, 32
        je tinybasic_LBB35_12
        cmp eax, 9
        jne tinybasic_LBB35_30
tinybasic_LBB35_12:
        mov byte[rbp - 41], sil
        movzx edi, sil
        call hex_digit
        test eax, eax
        js tinybasic_LBB35_13
        movzx edi, byte[r13 + 1]
        call hex_digit
        test eax, eax
        js tinybasic_LBB35_13
        movzx edi, byte[r13 + 2]
        call hex_digit
        test eax, eax
        js tinybasic_LBB35_13
        movzx edi, byte[r13 + 3]
        call hex_digit
        test eax, eax
        js tinybasic_LBB35_13
        add r13, 5
        mov edx, 9217
tinybasic_LBB35_18:
        cmp r13, rbx
        jae tinybasic_LBB35_19
        movzx eax, byte[r13]
        cmp eax, 32
        je tinybasic_LBB35_27
        cmp eax, 9
        jne tinybasic_LBB35_19
tinybasic_LBB35_27:
        inc r13
        dec r12
        jmp tinybasic_LBB35_18
tinybasic_LBB35_13:
        push -5
        pop rcx
        mov edx, 9217
tinybasic_LBB35_30:
        cmp r14b, 1
        sbb rbx, -1
        mov r13, rbx
        jmp tinybasic_LBB35_1
tinybasic_LBB35_19:
        mov qword[rbp - 64], r15
        mov ecx, r15d
        mov rax, qword[rbp - 72]
        mov qword[rbp - 80], rcx
        add rax, rcx
        mov qword[rbp - 88], rax
        xor r15d, r15d
tinybasic_LBB35_20:
        cmp r12, 2
        jl tinybasic_LBB35_29
        movzx edi, byte[r13 + 2*r15]
        call hex_digit
        mov r14d, eax
        movzx edi, byte[r13 + 2*r15 + 1]
        call hex_digit
        mov edx, 9217
        test r14d, r14d
        js tinybasic_LBB35_29
        test eax, eax
        js tinybasic_LBB35_29
        mov rcx, qword[rbp - 88]
        add rcx, r15
        test ecx, ecx
        je tinybasic_LBB35_24
        mov rcx, qword[rbp - 80]
        add rcx, r15
        shl r14d, 4
        add eax, r14d
        mov ecx, ecx
        add rcx, qword[rbp - 56]
        lea rsi, [Core]
        mov byte[rsi + rcx], al
        inc r15
        add r12, -2
        jmp tinybasic_LBB35_20
tinybasic_LBB35_29:
        mov r14b, byte[rbx]
        mov rax, qword[rbp - 64]
        add eax, r15d
        mov r15, rax
        push -5
        pop rcx
        jmp tinybasic_LBB35_30
tinybasic_LBB35_2:
        mov byte[rbp - 41], sil
        jmp tinybasic_LBB35_3
tinybasic_LBB35_24:
        mov eax, dword[rbp - 48]
        mov r15d, eax
tinybasic_LBB35_3:
        xor edi, edi
        cmp r15d, 1
        mov eax, 0
        sbb eax, eax
        or eax, r15d
        neg byte[rbp - 41]
        sbb edi, edi
        or edi, eax
        js tinybasic_LBB35_4
        add edi, dword[rbp - 56]
        mov dword[ILend], edi
        and dword[XQhere], 0
        call core_cell
        mov byte[rax], 0
        add rsp, 56
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tinybasic_LBB35_4:
        lea rdi, [tinybasic_L_str_26]
        call console_text
        push 1
        pop rdi
        call tiny_exit
tiny_exit:
        push rbp
        mov rbp, rsp
        push rbx
        push rax
        mov ebx, edi
        call close_transcript
        cmp byte[record_failed], 0
        mov eax, ebx
        push 1
        pop rsi
        cmove rsi, rax
        test ebx, ebx
        cmovne rsi, rax
        xor edi, edi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
LineSwap:
        push rbp
        mov rbp, rsp
        cmp edi, 48
        jl tinybasic_LBB37_2
        cmp edi, dword[InLend]
        jge tinybasic_LBB37_2
        mov eax, dword[BP]
        jmp tinybasic_LBB37_4
tinybasic_LBB37_2:
        mov ecx, dword[SvPt]
        mov eax, dword[BP]
        mov dword[BP], ecx
tinybasic_LBB37_4:
        mov dword[SvPt], eax
        pop rbp
        ret
Interp:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        and dword[Broken], 0
        lea r15, [DebugLog]
        lea r12, [tinybasic_L_str_28]
        xor eax, eax
tinybasic_LBB38_1:
        test eax, eax
        je tinybasic_LBB38_3
        and dword[Broken], 0
        call OutLn
        lea rdi, [tinybasic_L_str_27]
        call OutStr
        call TBerror
tinybasic_LBB38_3:
        cmp dword[ILPC], 0
        jne tinybasic_LBB38_6
        mov edi, 286
        call Peek2
        mov dword[ILPC], eax
        neg eax
        mov ecx, dword[LogHere]
        lea edx, [rcx + 1]
        mov dword[LogHere], edx
        and ecx, 4095
        mov dword[r15 + 4*rcx], eax
        cmp dword[Debugging], 0
        jle tinybasic_LBB38_6
        call OutLn
        mov rdi, r12
        call OutStr
        mov edi, dword[ILPC]
        push 4
        pop rsi
        call OutHex
        lea rdi, [tinybasic_L_str_4]
        call OutStr
tinybasic_LBB38_6:
        mov edi, dword[Watcher]
        test edi, edi
        jle tinybasic_LBB38_9
        mov ebx, dword[Watchee]
        test ebx, ebx
        js tinybasic_LBB38_19
tinybasic_LBB38_8:
        call core_cell
        movzx eax, byte[rax]
        cmp ebx, eax
        je tinybasic_LBB38_22
tinybasic_LBB38_9:
        mov edi, dword[ILPC]
        lea eax, [rdi + 1]
        mov dword[ILPC], eax
        call core_cell
        movzx ebx, byte[rax]
        cmp dword[Debugging], 0
        jle tinybasic_LBB38_11
        call OutLn
        lea rdi, [tinybasic_L_str_32]
        call OutStr
        mov r14d, dword[ILPC]
        mov edi, 286
        call Peek2
        not eax
        add r14d, eax
        mov edi, r14d
        push 3
        pop rsi
        call OutHex
        lea rdi, [tinybasic_L_str_8]
        call OutStr
        mov edi, ebx
        push 2
        pop rsi
        call OutHex
        lea rdi, [tinybasic_L_str_4]
        call OutStr
tinybasic_LBB38_11:
        mov eax, ebx
        shr eax, 5
        lea ecx, [rax - 2]
        cmp ecx, 2
        jb tinybasic_LBB38_24
        cmp eax, 4
        je tinybasic_LBB38_25
        cmp eax, 5
        je tinybasic_LBB38_41
        cmp eax, 6
        je tinybasic_LBB38_33
        cmp eax, 7
        jne tinybasic_LBB38_46
        mov edi, dword[BP]
tinybasic_LBB38_17:
        call core_cell
        cmp byte[rax], 32
        mov edi, dword[BP]
        jne tinybasic_LBB38_81
        inc edi
        mov dword[BP], edi
        jmp tinybasic_LBB38_17
tinybasic_LBB38_19:
        add ebx, 256
        call core_cell
        movzx eax, byte[rax]
        add eax, ebx
        jne tinybasic_LBB38_22
        mov ebx, dword[Watchee]
        test ebx, ebx
        js tinybasic_LBB38_9
        mov edi, dword[Watcher]
        jmp tinybasic_LBB38_8
tinybasic_LBB38_22:
        call OutLn
        lea rdi, [tinybasic_L_str_29]
        call OutStr
        mov edi, dword[Watcher]
        push 4
        pop rsi
        call OutHex
        lea rdi, [tinybasic_L_str_30]
        call OutStr
        mov edi, dword[Watcher]
        call core_cell
        movzx edi, byte[rax]
        call OutInt
        lea rdi, [tinybasic_L_str_31]
        call OutStr
        and dword[Watcher], 0
tinybasic_LBB38_23:
        call TBerror
        jmp tinybasic_LBB38_103
tinybasic_LBB38_24:
        mov eax, dword[ILPC]
        push 96
        pop rdx
        sub edx, eax
        sub edx, ebx
        add eax, ebx
        add eax, -96
        mov dword[ILPC], eax
        mov eax, dword[LogHere]
        lea ecx, [rax + 1]
        mov dword[LogHere], ecx
        and eax, 4095
        mov dword[r15 + 4*rax], edx
        jmp tinybasic_LBB38_103
tinybasic_LBB38_25:
        xor r13d, r13d
        cmp ebx, 128
        mov eax, dword[ILPC]
        lea ebx, [rbx + rax - 128]
        mov r14d, ebx
        cmove r14d, r13d
        mov r12d, dword[BP]
tinybasic_LBB38_26:
        cmp r13d, 127
        ja tinybasic_LBB38_100
        mov edi, dword[BP]
tinybasic_LBB38_28:
        call core_cell
        cmp byte[rax], 32
        jne tinybasic_LBB38_30
        mov edi, dword[BP]
        inc edi
        mov dword[BP], edi
        jmp tinybasic_LBB38_28
tinybasic_LBB38_30:
        mov edi, dword[ILPC]
        lea eax, [rdi + 1]
        mov dword[ILPC], eax
        call core_cell
        movzx r13d, byte[rax]
        mov r15d, r13d
        and r15b, 127
        mov edi, dword[BP]
        lea eax, [rdi + 1]
        mov dword[BP], eax
        call core_cell
        movzx eax, byte[rax]
        and eax, 127
        lea rcx, [DeCaps]
        cmp r15b, byte[rax + rcx]
        je tinybasic_LBB38_26
        mov dword[BP], r12d
        test r14d, r14d
        je tinybasic_LBB38_99
        mov dword[ILPC], r14d
        jmp tinybasic_LBB38_101
tinybasic_LBB38_33:
        mov edi, dword[BP]
tinybasic_LBB38_34:
        call core_cell
        cmp byte[rax], 32
        mov edi, dword[BP]
        jne tinybasic_LBB38_36
        inc edi
        mov dword[BP], edi
        jmp tinybasic_LBB38_34
tinybasic_LBB38_36:
        call core_cell
        mov al, byte[rax]
        add al, -48
        cmp al, 9
        ja tinybasic_LBB38_86
        xor ebx, ebx
tinybasic_LBB38_38:
        mov edi, dword[BP]
        lea eax, [rdi + 1]
        mov dword[BP], eax
        call core_cell
        movzx eax, byte[rax]
        cmp eax, 32
        je tinybasic_LBB38_38
        lea ecx, [rax - 58]
        cmp cl, -10
        jb tinybasic_LBB38_89
        imul ecx, ebx, 10
        lea ebx, [rcx + rax]
        add ebx, -48
        jmp tinybasic_LBB38_38
tinybasic_LBB38_41:
        mov edi, dword[BP]
tinybasic_LBB38_42:
        call core_cell
        cmp byte[rax], 32
        mov edi, dword[BP]
        jne tinybasic_LBB38_44
        inc edi
        mov dword[BP], edi
        jmp tinybasic_LBB38_42
tinybasic_LBB38_44:
        call core_cell
        mov al, byte[rax]
        and al, -33
        add al, -65
        cmp al, 25
        ja tinybasic_LBB38_90
        mov edi, dword[BP]
        lea eax, [rdi + 1]
        mov dword[BP], eax
        call core_cell
        movzx edi, byte[rax]
        and edi, 95
        add edi, edi
        call PushExBy
        jmp tinybasic_LBB38_92
tinybasic_LBB38_46:
        lea eax, [rbx - 48]
        cmp eax, 8
        jb tinybasic_LBB38_105
        lea eax, [rbx - 56]
        cmp eax, 8
        jb tinybasic_LBB38_104
        lea eax, [rbx - 1]
        cmp eax, 7
        jb tinybasic_LBB38_107
        cmp ebx, 9
        je tinybasic_LBB38_165
        cmp ebx, 10
        je tinybasic_LBB38_155
        cmp ebx, 11
        je tinybasic_LBB38_185
        cmp ebx, 12
        je tinybasic_LBB38_184
        cmp ebx, 16
        je tinybasic_LBB38_128
        cmp ebx, 17
        je tinybasic_LBB38_180
        cmp ebx, 18
        je tinybasic_LBB38_160
        cmp ebx, 19
        je tinybasic_LBB38_121
        cmp ebx, 20
        je tinybasic_LBB38_127
        cmp ebx, 21
        je tinybasic_LBB38_111
        cmp ebx, 22
        je tinybasic_LBB38_181
        cmp ebx, 23
        je tinybasic_LBB38_125
        cmp ebx, 24
        je tinybasic_LBB38_166
        cmp ebx, 25
        je tinybasic_LBB38_112
        cmp ebx, 26
        je tinybasic_LBB38_130
        cmp ebx, 27
        je tinybasic_LBB38_177
        cmp ebx, 28
        je tinybasic_LBB38_171
        cmp ebx, 29
        je tinybasic_LBB38_174
        cmp ebx, 31
        je tinybasic_LBB38_114
        cmp ebx, 32
        je tinybasic_LBB38_163
        cmp ebx, 33
        je tinybasic_LBB38_96
        cmp ebx, 34
        je tinybasic_LBB38_84
        cmp ebx, 35
        je tinybasic_LBB38_120
        cmp ebx, 36
        je tinybasic_LBB38_85
        cmp ebx, 39
        je tinybasic_LBB38_132
        cmp ebx, 42
        je tinybasic_LBB38_156
        cmp ebx, 43
        je tinybasic_LBB38_153
        cmp ebx, 44
        je tinybasic_LBB38_168
        cmp ebx, 45
        je tinybasic_LBB38_169
        cmp ebx, 46
        je tinybasic_LBB38_145
        cmp ebx, 47
        je tinybasic_LBB38_149
        cmp ebx, 15
        jne tinybasic_LBB38_103
        jmp tinybasic_LBB38_249
tinybasic_LBB38_81:
        call core_cell
        cmp byte[rax], 13
        je tinybasic_LBB38_92
        cmp ebx, 224
        je tinybasic_LBB38_91
        mov eax, dword[ILPC]
        add eax, ebx
        add eax, -224
        jmp tinybasic_LBB38_88
tinybasic_LBB38_84:
        push 32
        pop rdi
        call Ouch
        test byte[Core+191], 7
        jne tinybasic_LBB38_84
        jmp tinybasic_LBB38_103
tinybasic_LBB38_85:
        mov edi, dword[ILPC]
        lea eax, [rdi + 1]
        mov dword[ILPC], eax
        call core_cell
        movsx ebx, byte[rax]
        mov edi, ebx
        and edi, 127
        call Ouch
        test ebx, ebx
        jns tinybasic_LBB38_85
        jmp tinybasic_LBB38_103
tinybasic_LBB38_86:
        cmp ebx, 192
        je tinybasic_LBB38_91
        mov eax, dword[ILPC]
        add eax, ebx
        add eax, -192
        jmp tinybasic_LBB38_88
tinybasic_LBB38_89:
        dec dword[BP]
        mov edi, ebx
        call PushExInt
        jmp tinybasic_LBB38_92
tinybasic_LBB38_90:
        cmp ebx, 160
        jne tinybasic_LBB38_98
tinybasic_LBB38_91:
        call TBerror
tinybasic_LBB38_92:
        mov eax, dword[ILPC]
        jmp tinybasic_LBB38_93
tinybasic_LBB38_95:
        movsx edi, al
        call Ouch
tinybasic_LBB38_96:
        mov edi, dword[BP]
        lea eax, [rdi + 1]
        mov dword[BP], eax
        call core_cell
        mov al, byte[rax]
        cmp al, 34
        je tinybasic_LBB38_103
        cmp al, 31
        jle tinybasic_LBB38_23
        jmp tinybasic_LBB38_95
tinybasic_LBB38_98:
        mov eax, dword[ILPC]
        add eax, ebx
        add eax, -160
tinybasic_LBB38_88:
        mov dword[ILPC], eax
tinybasic_LBB38_93:
        test eax, eax
        jle tinybasic_LBB38_103
tinybasic_LBB38_94:
        neg eax
        mov ecx, dword[LogHere]
        lea edx, [rcx + 1]
        mov dword[LogHere], edx
        and ecx, 4095
        mov dword[r15 + 4*rcx], eax
        jmp tinybasic_LBB38_103
tinybasic_LBB38_99:
        call TBerror
tinybasic_LBB38_100:
        mov ebx, dword[ILPC]
tinybasic_LBB38_101:
        test ebx, ebx
        lea r15, [DebugLog]
        lea r12, [tinybasic_L_str_28]
        jle tinybasic_LBB38_103
tinybasic_LBB38_102:
        neg ebx
        mov eax, dword[LogHere]
        lea ecx, [rax + 1]
        mov dword[LogHere], ecx
        and eax, 4095
        mov dword[r15 + 4*rax], ebx
tinybasic_LBB38_103:
        mov eax, dword[Broken]
        jmp tinybasic_LBB38_1
tinybasic_LBB38_104:
        mov edi, dword[ILPC]
        jmp tinybasic_LBB38_106
tinybasic_LBB38_105:
        mov edi, dword[ILPC]
        inc edi
        call PushSub
        mov edi, dword[ILPC]
        test edi, edi
        je tinybasic_LBB38_103
tinybasic_LBB38_106:
        dec edi
        call Peek2
        mov ebx, eax
        and ebx, 2047
        mov edi, 286
        call Peek2
        add eax, ebx
        mov dword[ILPC], eax
        jmp tinybasic_LBB38_94
tinybasic_LBB38_107:
        mov edi, dword[ExpnTop]
        lea eax, [rdi + rbx]
        cmp eax, 127
        jg tinybasic_LBB38_249
        call core_cell
        mov r14b, byte[rax]
        mov edi, dword[ExpnTop]
        add edi, ebx
        call core_cell
        mov r12b, byte[rax]
        mov edi, dword[ExpnTop]
        call core_cell
        mov byte[rax], r12b
        lea r12, [tinybasic_L_str_28]
        lea r15, [DebugLog]
        add ebx, dword[ExpnTop]
        mov edi, ebx
        call core_cell
        mov byte[rax], r14b
tinybasic_LBB38_109:
        cmp dword[Debugging], 0
        jle tinybasic_LBB38_103
        call ShowExSt
        jmp tinybasic_LBB38_103
tinybasic_LBB38_111:
        call PopSub
        jmp tinybasic_LBB38_182
tinybasic_LBB38_112:
        call PopExInt
        mov ebx, eax
        call PopExInt
        cmp dword[ILPC], 0
        je tinybasic_LBB38_103
        sub eax, ebx
        jmp tinybasic_LBB38_187
tinybasic_LBB38_114:
        xor esi, esi
        xor ebx, ebx
tinybasic_LBB38_115:
        cmp dword[ExpnTop], 127
        jg tinybasic_LBB38_117
        call PopExInt
        mov esi, ebx
        mov ebx, eax
        jmp tinybasic_LBB38_115
tinybasic_LBB38_117:
        mov eax, esi
        or eax, ebx
        js tinybasic_LBB38_23
        mov edi, ebx
tinybasic_LBB38_119:
        call ListIt
        jmp tinybasic_LBB38_103
tinybasic_LBB38_120:
        push 13
        pop rdi
        call Ouch
        jmp tinybasic_LBB38_103
tinybasic_LBB38_121:
        call PopExInt
        mov r14d, eax
        call PopExBy
        cmp dword[ILPC], 0
        je tinybasic_LBB38_103
        mov ebx, eax
        mov edi, eax
        mov esi, r14d
        call Poke2
        movzx eax, r14w
        mov ecx, ebx
        shl ecx, 16
        add eax, ecx
        add eax, -16777216
        mov ecx, dword[LogHere]
        lea edx, [rcx + 1]
        mov dword[LogHere], edx
        and ecx, 4095
        mov dword[r15 + 4*rcx], eax
        cmp dword[Debugging], 0
        jle tinybasic_LBB38_103
        mov edi, ebx
        jmp tinybasic_LBB38_124
tinybasic_LBB38_125:
        call PopExInt
        cmp dword[ILPC], 0
        je tinybasic_LBB38_103
        neg eax
        jmp tinybasic_LBB38_187
tinybasic_LBB38_127:
        mov edi, dword[Lino]
        call PushSub
        jmp tinybasic_LBB38_103
tinybasic_LBB38_128:
        mov edi, dword[BP]
        jmp tinybasic_LBB38_129
tinybasic_LBB38_130:
        call PopExInt
        mov ebx, eax
        call PopExInt
        cmp dword[ILPC], 0
        je tinybasic_LBB38_103
        imul eax, ebx
        jmp tinybasic_LBB38_187
tinybasic_LBB38_132:
        mov dword[InLend], 48
tinybasic_LBB38_133:
        call Inch
        mov ebx, eax
        movzx eax, al
        test al, al
        je tinybasic_LBB38_133
        cmp eax, 9
        je tinybasic_LBB38_139
        cmp eax, 13
        je tinybasic_LBB38_221
        mov al, byte[Core+271]
        cmp bl, al
        jne tinybasic_LBB38_143
        mov eax, dword[InLend]
        cmp eax, 49
        jl tinybasic_LBB38_220
        dec eax
        mov dword[InLend], eax
        mov eax, ebx
        jmp tinybasic_LBB38_140
tinybasic_LBB38_139:
        mov eax, dword[Debugging]
        not eax
        and eax, 1
        mov dword[Debugging], eax
        mov bl, 32
        mov al, byte[Core+271]
tinybasic_LBB38_140:
        mov edi, dword[InLend]
        mov ecx, dword[ExpnTop]
        add ecx, -2
        cmp edi, ecx
        jg tinybasic_LBB38_133
        cmp bl, al
        je tinybasic_LBB38_133
        lea eax, [rdi + 1]
        mov dword[InLend], eax
        call core_cell
        mov byte[rax], bl
        jmp tinybasic_LBB38_133
tinybasic_LBB38_143:
        cmp bl, byte[Core+272]
        je tinybasic_LBB38_219
        mov ecx, ebx
        add cl, -127
        cmp cl, -95
        jb tinybasic_LBB38_133
        jmp tinybasic_LBB38_140
tinybasic_LBB38_145:
        mov esi, dword[Lino]
        push 40
        pop rdi
        call Poke2
        mov esi, dword[ILPC]
        push 42
        pop rdi
        call Poke2
        mov esi, dword[BP]
        push 44
        pop rdi
        call Poke2
        mov esi, dword[SvPt]
        push 46
        pop rdi
        call Poke2
        call PopExInt
        mov ebx, eax
        call PopExInt
        mov r13d, eax
        call PopExInt
        cmp dword[ILPC], 0
        je tinybasic_LBB38_103
        mov r14d, eax
        mov dword[rbp - 44], ebx
        mov eax, 65535
        and ebx, eax
        and r13d, eax
        mov r12d, r14d
        and r12d, eax
        mov edi, 286
        call Peek2
        cmp r12d, eax
        jb tinybasic_LBB38_198
        cmp r12d, dword[ILend]
        jge tinybasic_LBB38_198
        mov edi, r13d
        call PushExInt
        mov edi, ebx
        call PushExInt
        mov edi, dword[ILPC]
        call PushSub
        mov dword[ILPC], r12d
        neg r12d
        mov eax, dword[LogHere]
        lea ecx, [rax + 1]
        mov dword[LogHere], ecx
        and eax, 4095
        lea r15, [DebugLog]
        mov dword[r15 + 4*rax], r12d
        jmp tinybasic_LBB38_228
tinybasic_LBB38_149:
        call PopSub
        mov ebx, eax
        mov edi, 286
        call Peek2
        cmp ebx, eax
        jl tinybasic_LBB38_23
        cmp ebx, dword[ILend]
        jge tinybasic_LBB38_23
        cmp dword[ILPC], 0
        je tinybasic_LBB38_103
        mov dword[ILPC], ebx
        jmp tinybasic_LBB38_102
tinybasic_LBB38_153:
        call ColdStart
        cmp dword[Debugging], 0
        jle tinybasic_LBB38_103
        call ShowSubs
        call ShowExSt
        xor edi, edi
tinybasic_LBB38_124:
        call ShowVars
        jmp tinybasic_LBB38_103
tinybasic_LBB38_155:
        mov edi, dword[ILPC]
        lea eax, [rdi + 1]
        mov dword[ILPC], eax
        call Peek2
        mov edi, eax
        call PushExInt
        inc dword[ILPC]
        jmp tinybasic_LBB38_103
tinybasic_LBB38_156:
        call PopExInt
        mov dword[Lino], eax
        test eax, eax
        jle tinybasic_LBB38_193
        mov edi, dword[BP]
tinybasic_LBB38_158:
        call core_cell
        cmp byte[rax], 32
        mov edi, dword[BP]
        jne tinybasic_LBB38_189
        inc edi
        mov dword[BP], edi
        jmp tinybasic_LBB38_158
tinybasic_LBB38_160:
        call PopExBy
        cmp dword[ILPC], 0
        je tinybasic_LBB38_103
        mov edi, eax
tinybasic_LBB38_162:
        call Peek2
        jmp tinybasic_LBB38_187
tinybasic_LBB38_163:
        call PopExInt
        cmp dword[ILPC], 0
        je tinybasic_LBB38_103
        mov edi, eax
        call OutInt
        jmp tinybasic_LBB38_103
tinybasic_LBB38_165:
        mov edi, dword[ILPC]
        lea eax, [rdi + 1]
        mov dword[ILPC], eax
        call core_cell
        movzx edi, byte[rax]
        call PushExBy
        jmp tinybasic_LBB38_103
tinybasic_LBB38_166:
        call PopExInt
        mov ebx, eax
        call PopExInt
        cmp dword[ILPC], 0
        je tinybasic_LBB38_103
        add eax, ebx
        jmp tinybasic_LBB38_187
tinybasic_LBB38_168:
        mov eax, dword[ILPC]
        mov dword[XQhere], eax
        push 32
        pop rdi
        call Peek2
        lea ecx, [rax + 1]
        mov dword[BP], ecx
        mov edi, eax
        call Peek2
        mov dword[Lino], eax
        inc dword[BP]
        test eax, eax
        je tinybasic_LBB38_23
        jmp tinybasic_LBB38_196
tinybasic_LBB38_169:
        call WarmStart
        cmp dword[Debugging], 0
        jle tinybasic_LBB38_103
        call ShowSubs
        jmp tinybasic_LBB38_103
tinybasic_LBB38_171:
        call PopExInt
        mov r14d, eax
        call PopExBy
        mov ebx, eax
        call PopExInt
        mov ecx, dword[ILPC]
        test ecx, ecx
        je tinybasic_LBB38_250
        xor edx, edx
        cmp eax, r14d
        setne dl
        lea eax, [rdx + rdx + 2]
        push 1
        pop rdx
        cmovl eax, edx
        test eax, ebx
        je tinybasic_LBB38_109
        inc ecx
        mov dword[ILPC], ecx
        jmp tinybasic_LBB38_109
tinybasic_LBB38_174:
        cmp dword[Lino], 0
        je tinybasic_LBB38_194
        mov edi, dword[BP]
        push 13
        pop rsi
        call SkipTo
        lea ecx, [rax + 1]
        mov dword[BP], ecx
        mov edi, eax
        call Peek2
        mov dword[Lino], eax
        test eax, eax
        je tinybasic_LBB38_23
        inc dword[BP]
        mov edx, dword[XQhere]
        mov dword[ILPC], edx
        neg edx
        mov esi, dword[LogHere]
        lea ecx, [rsi + 1]
        and esi, 4095
        mov dword[r15 + 4*rsi], edx
        jmp tinybasic_LBB38_195
tinybasic_LBB38_177:
        call PopExInt
        mov ebx, eax
        call PopExInt
        test ebx, ebx
        je tinybasic_LBB38_23
        cmp dword[ILPC], 0
        je tinybasic_LBB38_103
        cdq
        idiv ebx
        jmp tinybasic_LBB38_187
tinybasic_LBB38_180:
        mov edi, dword[SvPt]
tinybasic_LBB38_129:
        call LineSwap
        jmp tinybasic_LBB38_103
tinybasic_LBB38_181:
        mov eax, dword[XQhere]
        mov dword[ILPC], eax
        neg eax
        mov ecx, dword[LogHere]
        lea edx, [rcx + 1]
        mov dword[LogHere], edx
        and ecx, 4095
        mov dword[r15 + 4*rcx], eax
        call PopExInt
tinybasic_LBB38_182:
        mov dword[Lino], eax
        cmp dword[ILPC], 0
        je tinybasic_LBB38_103
        call GoToLino
        jmp tinybasic_LBB38_103
tinybasic_LBB38_184:
        call PopExInt
        jmp tinybasic_LBB38_109
tinybasic_LBB38_185:
        mov ebx, dword[ExpnTop]
        call PopExInt
        cmp dword[ILPC], 0
        je tinybasic_LBB38_103
        mov dword[ExpnTop], ebx
tinybasic_LBB38_187:
        mov edi, eax
tinybasic_LBB38_188:
        call PushExInt
        jmp tinybasic_LBB38_103
tinybasic_LBB38_189:
        call core_cell
        mov ebx, dword[InLend]
        sub ebx, dword[BP]
        add ebx, 2
        xor r14d, r14d
        cmp byte[rax], 13
        cmove ebx, r14d
        mov edi, dword[Lino]
        call FindLine
        mov r13d, eax
        mov edi, eax
        call Peek2
        cmp eax, dword[Lino]
        jne tinybasic_LBB38_191
        lea edi, [r13 + 2]
        push 13
        pop rsi
        call SkipTo
        mov r14d, eax
        sub r14d, r13d
tinybasic_LBB38_191:
        mov eax, ebx
        or eax, r14d
        jne tinybasic_LBB38_214
        and dword[Lino], 0
        jmp tinybasic_LBB38_103
tinybasic_LBB38_193:
        cmp dword[ILPC], 0
        jne tinybasic_LBB38_23
        jmp tinybasic_LBB38_250
tinybasic_LBB38_194:
        and dword[ILPC], 0
        xor eax, eax
        mov ecx, dword[LogHere]
tinybasic_LBB38_195:
        lea edx, [rcx + 1]
        mov dword[LogHere], edx
        and ecx, 4095
        mov dword[r15 + 4*rcx], eax
tinybasic_LBB38_196:
        cmp dword[Debugging], 0
        jle tinybasic_LBB38_103
        lea rdi, [tinybasic_L_str_25]
        call OutStr
        mov edi, dword[Lino]
        call OutInt
        lea rdi, [tinybasic_L_str_4]
        call OutStr
        jmp tinybasic_LBB38_103
tinybasic_LBB38_198:
        cmp r14w, 283
        je tinybasic_LBB38_241
        movzx eax, r14w
        cmp eax, 256
        lea r15, [DebugLog]
        lea r12, [tinybasic_L_str_28]
        je tinybasic_LBB38_237
        cmp eax, 259
        je tinybasic_LBB38_245
        cmp eax, 262
        je tinybasic_LBB38_240
        cmp eax, 265
        je tinybasic_LBB38_239
        cmp eax, 268
        je tinybasic_LBB38_244
        cmp eax, 273
        je tinybasic_LBB38_238
        cmp eax, 276
        je tinybasic_LBB38_213
        cmp eax, 277
        je tinybasic_LBB38_242
        cmp eax, 280
        je tinybasic_LBB38_243
        cmp eax, 255
        jne tinybasic_LBB38_23
        mov dword[Watcher], r13d
        cmp ebx, 32768
        jb tinybasic_LBB38_211
        mov edi, r13d
        call core_cell
        movzx eax, byte[rax]
        mov ebx, -256
        sub ebx, eax
tinybasic_LBB38_211:
        mov dword[Watchee], ebx
        cmp dword[Debugging], 0
        jle tinybasic_LBB38_213
        call OutLn
        lea rdi, [tinybasic_L_str_33]
        call OutStr
        mov edi, r13d
        push 4
        pop rsi
        call OutHex
        lea rdi, [tinybasic_L_str_4]
        call OutStr
tinybasic_LBB38_213:
        mov edi, r13d
        call core_cell
        movzx edi, byte[rax]
        jmp tinybasic_LBB38_188
tinybasic_LBB38_214:
        mov eax, ebx
        mov r15d, r14d
        sub eax, r14d
        mov r14d, dword[SrcEnd]
        lea r12d, [r14 + rax]
        cmp r12d, dword[SubStk]
        jge tinybasic_LBB38_226
        mov dword[SrcEnd], r12d
        test eax, eax
        jle tinybasic_LBB38_229
        lea eax, [rbx + r13]
        mov dword[rbp - 44], eax
tinybasic_LBB38_217:
        dec r14d
        cmp r12d, dword[rbp - 44]
        jle tinybasic_LBB38_230
        dec r12d
        mov edi, r14d
        call core_cell
        mov r15, r13
        mov r13b, byte[rax]
        mov edi, r12d
        call core_cell
        mov byte[rax], r13b
        mov r13, r15
        jmp tinybasic_LBB38_217
tinybasic_LBB38_219:
        mov dword[InLend], 48
tinybasic_LBB38_220:
        push 13
        pop rdi
        call Ouch
tinybasic_LBB38_221:
        mov edi, dword[InLend]
tinybasic_LBB38_222:
        cmp edi, 49
        jl tinybasic_LBB38_225
        dec edi
        call core_cell
        cmp byte[rax], 32
        mov edi, dword[InLend]
        jne tinybasic_LBB38_225
        dec edi
        mov dword[InLend], edi
        jmp tinybasic_LBB38_222
tinybasic_LBB38_225:
        lea eax, [rdi + 1]
        mov dword[InLend], eax
        call core_cell
        mov byte[rax], 13
        mov edi, dword[InLend]
        call core_cell
        mov byte[rax], 0
        mov dword[BP], 48
        jmp tinybasic_LBB38_103
tinybasic_LBB38_226:
        call TBerror
tinybasic_LBB38_227:
        lea r15, [DebugLog]
tinybasic_LBB38_228:
        lea r12, [tinybasic_L_str_28]
        jmp tinybasic_LBB38_103
tinybasic_LBB38_229:
        js tinybasic_LBB38_246
tinybasic_LBB38_230:
        test ebx, ebx
        jle tinybasic_LBB38_232
        mov r14d, r13d
        inc r14d
        mov esi, dword[Lino]
        mov edi, r13d
        call Poke2
        mov r13d, r14d
tinybasic_LBB38_232:
        lea r15, [DebugLog]
        lea r12, [tinybasic_L_str_28]
tinybasic_LBB38_233:
        inc r13d
        cmp ebx, 3
        jl tinybasic_LBB38_235
        mov edi, dword[BP]
        lea eax, [rdi + 1]
        mov dword[BP], eax
        call core_cell
        mov r14b, byte[rax]
        mov edi, r13d
        call core_cell
        mov byte[rax], r14b
        dec ebx
        jmp tinybasic_LBB38_233
tinybasic_LBB38_235:
        mov esi, dword[SrcEnd]
        push 36
        pop rdi
        call Poke2
        and dword[ILPC], 0
        and dword[Lino], 0
        xor eax, eax
        cmp dword[Debugging], eax
        jle tinybasic_LBB38_103
        xor edi, edi
        xor esi, esi
        jmp tinybasic_LBB38_119
tinybasic_LBB38_237:
        call ColdStart
        jmp tinybasic_LBB38_103
tinybasic_LBB38_238:
        mov edi, r13d
        mov esi, ebx
        call ShoMemDump
        add r13d, ebx
        mov edi, r13d
        jmp tinybasic_LBB38_188
tinybasic_LBB38_239:
        mov edi, dword[rbp - 44]
        and edi, 127
        call Ouch
        xor edi, edi
        jmp tinybasic_LBB38_188
tinybasic_LBB38_240:
        call Inch
        movsx edi, al
        jmp tinybasic_LBB38_188
tinybasic_LBB38_241:
        call ShowLog
        mov edi, dword[LogHere]
        call PushExInt
        jmp tinybasic_LBB38_227
tinybasic_LBB38_242:
        mov edi, r13d
        jmp tinybasic_LBB38_162
tinybasic_LBB38_243:
        movzx ebx, byte[rbp - 44]
        mov edi, r13d
        call core_cell
        mov byte[rax], bl
        mov edi, ebx
        call PushExInt
        shl ebx, 16
        lea eax, [rbx + r13]
        add eax, 16777216
        mov ecx, dword[LogHere]
        lea edx, [rcx + 1]
        mov dword[LogHere], edx
        and ecx, 4095
        mov dword[r15 + 4*rcx], eax
        push 40
        pop rdi
        call Peek2
        mov dword[Lino], eax
        push 42
        pop rdi
        call Peek2
        mov dword[ILPC], eax
        push 44
        pop rdi
        call Peek2
        mov dword[BP], eax
        push 46
        pop rdi
        call Peek2
        mov dword[SvPt], eax
        jmp tinybasic_LBB38_103
tinybasic_LBB38_244:
        mov edi, dword[Broken]
        jmp tinybasic_LBB38_188
tinybasic_LBB38_245:
        call WarmStart
        jmp tinybasic_LBB38_103
tinybasic_LBB38_246:
        lea r14d, [rbx + r13]
        add r15d, r13d
tinybasic_LBB38_247:
        cmp r14d, r12d
        jge tinybasic_LBB38_230
        mov edi, r15d
        call core_cell
        mov r12b, byte[rax]
        mov edi, r14d
        call core_cell
        mov byte[rax], r12b
        inc r14d
        mov r12d, dword[SrcEnd]
        inc r15d
        jmp tinybasic_LBB38_247
tinybasic_LBB38_249:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp TBerror
tinybasic_LBB38_250:
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
StartTinyBasic:
        push rbp
        mov rbp, rsp
        push r14
        push rbx
        mov rbx, rdi
        xor r14d, r14d
tinybasic_LBB39_1:
        cmp r14d, 65536
        je tinybasic_LBB39_3
        mov edi, r14d
        call core_cell
        mov byte[rax], 0
        inc r14d
        jmp tinybasic_LBB39_1
tinybasic_LBB39_3:
        mov edi, 128
        mov esi, 8191
        call Poke2
        mov word[Core+271], 6920
        xor ecx, ecx
        lea rax, [DeCaps]
tinybasic_LBB39_4:
        cmp rcx, 32
        je tinybasic_LBB39_5
        mov byte[rcx + rax], 0
        inc rcx
        jmp tinybasic_LBB39_4
tinybasic_LBB39_5:
        push 32
        pop rcx
tinybasic_LBB39_6:
        cmp rcx, 127
        je tinybasic_LBB39_7
        mov byte[rcx + rax], cl
        inc rcx
        jmp tinybasic_LBB39_6
tinybasic_LBB39_7:
        xor ecx, ecx
tinybasic_LBB39_8:
        cmp rcx, 26
        je tinybasic_LBB39_10
        lea edx, [rcx + 65]
        mov byte[rcx + rax + 97], dl
        inc rcx
        jmp tinybasic_LBB39_8
tinybasic_LBB39_10:
        mov word[DeCaps+9], 3360
        mov byte[DeCaps+13], 13
        mov byte[DeCaps+127], 0
        test rbx, rbx
        lea rdi, [tinybasic_L_str_99]
        cmovne rdi, rbx
        call ConvtIL
        call ColdStart
        call Interp
        mov rsi, qword[inFile]
        test rsi, rsi
        js tinybasic_LBB39_12
        push 6
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
tinybasic_LBB39_12:
        or qword[inFile], -1
        pop rbx
        pop r14
        pop rbp
        ret
tiny_main:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 104
        mov rbx, rdi
        xor r15d, r15d
        push 14
        pop rdi
        push 2
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        cmp rax, 1
        je tinybasic_LBB40_3
        xor ecx, ecx
        lea rdx, [tinybasic_L__const_tiny_main_prefix]
        lea rsi, [argument]
        push 31
        pop r15
tinybasic_LBB40_2:
        mov dil, byte[rcx + rdx]
        mov byte[rcx + rsi], dil
        inc rcx
        cmp rcx, 31
        jne tinybasic_LBB40_2
tinybasic_LBB40_3:
        lea r12, [argument]
tinybasic_LBB40_4:
        mov cl, byte[rbx]
        test cl, cl
        je tinybasic_LBB40_7
        cmp r15, 4094
        ja tinybasic_LBB40_7
        inc rbx
        mov byte[r15 + r12], cl
        inc r15
        jmp tinybasic_LBB40_4
tinybasic_LBB40_7:
        push 1
        pop rdx
        test cl, cl
        jne tinybasic_LBB40_38
        mov byte[r15 + r12], 0
        cmp rax, 1
        jne tinybasic_LBB40_9
        and qword[rbp - 48], 0
        and qword[rbp - 64], 0
        and qword[rbp - 56], 0
        mov qword[rbp - 72], r12
        mov al, byte[argument]
        cmp al, 47
        je tinybasic_LBB40_13
        add al, -48
        cmp al, 9
        ja tinybasic_LBB40_15
        cmp byte[argument+1], 58
        jne tinybasic_LBB40_15
tinybasic_LBB40_13:
        lea r14, [argument]
        push 8
        pop rdi
        lea rdx, [rbp - 144]
        mov rsi, r14
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        jne tinybasic_LBB40_15
        add r12, r15
        mov qword[rbp - 48], r14
        mov qword[rbp - 72], r12
tinybasic_LBB40_15:
        lea r15, [rbp - 72]
        lea r12, [tinybasic_L_str_86]
        lea rbx, [rbp - 48]
tinybasic_LBB40_16:
        mov rdi, r15
        call next_word
        test rax, rax
        je tinybasic_LBB40_24
        mov r14, rax
        mov rdi, rax
        mov rsi, r12
        call equal
        mov r13, rbx
        test eax, eax
        jne tinybasic_LBB40_21
        mov rdi, r14
        lea rsi, [tinybasic_L_str_87]
        call equal
        lea r13, [rbp - 64]
        test eax, eax
        jne tinybasic_LBB40_21
        mov rdi, r14
        lea rsi, [tinybasic_L_str_88]
        call equal
        lea r13, [rbp - 56]
        test eax, eax
        je tinybasic_LBB40_20
tinybasic_LBB40_21:
        mov rdi, r15
        call next_word
        mov qword[r13], rax
        test rax, rax
        je tinybasic_LBB40_22
        cmp byte[rax], 0
        jne tinybasic_LBB40_16
        jmp tinybasic_LBB40_22
tinybasic_LBB40_20:
        cmp byte[r14], 45
        sete al
        mov rcx, qword[rbp - 48]
        test rcx, rcx
        setne dl
        or dl, al
        cmovne r14, rcx
        mov qword[rbp - 48], r14
        je tinybasic_LBB40_16
tinybasic_LBB40_22:
        lea rdi, [tinybasic_L_str_94]
tinybasic_LBB40_37:
        call console_text
        push 1
        pop rdx
        jmp tinybasic_LBB40_38
tinybasic_LBB40_9:
        lea rdx, [tinybasic_L_str_85]
        lea rcx, [argument]
        push 10
        pop rdi
        push 26
        pop rsi
        xor r8d, r8d
        call native_call
        mov rdx, rax
        shr rdx, 63
tinybasic_LBB40_38:
        mov eax, edx
        add rsp, 104
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
tinybasic_LBB40_24:
        mov r12, qword[rbp - 56]
        test r12, r12
        je tinybasic_LBB40_32
        xor r15d, r15d
        push 4
        pop rdi
        mov rsi, r12
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [tinybasic_L_str_89]
        test rax, rax
        js tinybasic_LBB40_37
        mov r14, rax
        mov qword[rbp - 80], r12
        push 5
        pop r12
tinybasic_LBB40_27:
        mov ebx, r15d
        mov eax, r15d
        lea rcx, [il_listing]
        lea rdx, [rcx + rax]
        mov ecx, 65536
        sub rcx, rax
        mov rdi, r12
        mov rsi, r14
        xor r8d, r8d
        call native_call
        mov r13, rax
        test rax, rax
        mov r15d, 0
        cmovg r15, rax
        add r15d, ebx
        test rax, rax
        jle tinybasic_LBB40_29
        cmp r15d, 65536
        jb tinybasic_LBB40_27
tinybasic_LBB40_29:
        push 6
        pop rdi
        mov rsi, r14
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test r13, r13
        sets al
        cmp r15d, 65536
        sete cl
        or cl, al
        je tinybasic_LBB40_31
        lea rdi, [tinybasic_L_str_89]
        jmp tinybasic_LBB40_37
tinybasic_LBB40_31:
        mov eax, r15d
        lea rcx, [il_listing]
        mov byte[rax + rcx], 0
        test r15d, r15d
        lea rdi, [tinybasic_L_str_89]
        mov r12, qword[rbp - 80]
        je tinybasic_LBB40_37
tinybasic_LBB40_32:
        mov rax, qword[rbp - 48]
        test rax, rax
        lea rsi, [tinybasic_L_str_90]
        cmovne rsi, rax
        setne bl
        push 4
        pop rdi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        mov qword[inFile], rax
        test rax, rax
        sets al
        test bl, al
        je tinybasic_LBB40_34
        lea rdi, [tinybasic_L_str_91]
        jmp tinybasic_LBB40_37
tinybasic_LBB40_34:
        mov rbx, qword[rbp - 64]
        test rbx, rbx
        lea rdx, [tinybasic_L_str_92]
        cmovne rdx, rbx
        push 11
        pop rdi
        push 6
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        xor ecx, ecx
        test rax, rax
        sete cl
        mov dword[recording], ecx
        test rbx, rbx
        je tinybasic_LBB40_39
        test rax, rax
        je tinybasic_LBB40_39
        lea rdi, [tinybasic_L_str_93]
        jmp tinybasic_LBB40_37
tinybasic_LBB40_39:
        test r12, r12
        lea rdi, [il_listing]
        cmove rdi, r12
        call StartTinyBasic
        xor edi, edi
        call tiny_exit
next_word:
        push rbp
        mov rbp, rsp
        mov rdx, qword[rdi]
tinybasic_LBB41_1:
        movzx ecx, byte[rdx]
        cmp ecx, 9
        je tinybasic_LBB41_19
        cmp ecx, 32
        jne tinybasic_LBB41_3
tinybasic_LBB41_19:
        inc rdx
        jmp tinybasic_LBB41_1
tinybasic_LBB41_3:
        test ecx, ecx
        jne tinybasic_LBB41_4
        xor eax, eax
        jmp tinybasic_LBB41_18
tinybasic_LBB41_4:
        xor esi, esi
        cmp cl, 34
        sete sil
        lea rax, [rdx + rsi]
        add rdx, rsi
        inc rdx
        mov rsi, rax
tinybasic_LBB41_5:
        movzx r8d, byte[rdx - 1]
        test r8d, r8d
        je tinybasic_LBB41_15
        cmp cl, 34
        jne tinybasic_LBB41_12
        cmp r8d, 34
        je tinybasic_LBB41_8
        jmp tinybasic_LBB41_14
tinybasic_LBB41_12:
        cmp r8d, 9
        je tinybasic_LBB41_10
        cmp r8d, 32
        je tinybasic_LBB41_10
tinybasic_LBB41_14:
        inc rsi
        inc rdx
        jmp tinybasic_LBB41_5
tinybasic_LBB41_15:
        cmp cl, 34
        jne tinybasic_LBB41_11
tinybasic_LBB41_16:
        lea rdi, [tinybasic_L_str_100]
        call console_text
        push 1
        pop rdi
        call tiny_exit
tinybasic_LBB41_8:
        movzx ecx, byte[rdx]
        cmp rcx, 32
        ja tinybasic_LBB41_16
        mov rsi, 4294967809
        bt rsi, rcx
        jae tinybasic_LBB41_16
tinybasic_LBB41_10:
        mov byte[rdx - 1], 0
        mov rsi, rdx
tinybasic_LBB41_11:
        mov qword[rdi], rsi
tinybasic_LBB41_18:
        pop rbp
        ret
equal:
        push rbp
        mov rbp, rsp
        xor eax, eax
tinybasic_LBB42_1:
        mov cl, byte[rdi + rax]
        mov dl, byte[rsi + rax]
        test cl, cl
        je tinybasic_LBB42_4
        cmp cl, dl
        jne tinybasic_LBB42_4
        inc rax
        jmp tinybasic_LBB42_1
tinybasic_LBB42_4:
        xor eax, eax
        cmp cl, dl
        sete al
        pop rbp
        ret
flush_transcript:
        mov ecx, dword[transcript_count]
        test rcx, rcx
        je tinybasic_LBB43_5
        test byte[record_failed], 1
        jne tinybasic_LBB43_5
        push rbp
        mov rbp, rsp
        lea rdx, [transcript]
        push 11
        pop rdi
        push 7
        pop rsi
        xor r8d, r8d
        call native_call
        test rax, rax
        je tinybasic_LBB43_4
        mov byte[record_failed], 1
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [tinybasic_L_str_96]
        call console_text
tinybasic_LBB43_4:
        pop rbp
tinybasic_LBB43_5:
        and dword[transcript_count], 0
        ret
hex_digit:
        push rbp
        mov rbp, rsp
        lea eax, [rdi - 48]
        cmp al, 9
        ja tinybasic_LBB44_2
        movzx eax, dil
        add eax, -48
        jmp tinybasic_LBB44_5
tinybasic_LBB44_2:
        or dil, 32
        lea eax, [rdi - 97]
        cmp al, 5
        ja tinybasic_LBB44_3
        movzx eax, dil
        add eax, -87
        jmp tinybasic_LBB44_5
tinybasic_LBB44_3:
        push -1
        pop rax
tinybasic_LBB44_5:
        pop rbp
        ret
close_transcript:
        cmp dword[recording], 0
        je tinybasic_LBB45_5
        push rbp
        mov rbp, rsp
        call flush_transcript
        cmp byte[record_failed], 0
        jne tinybasic_LBB45_4
        push 11
        pop rdi
        push 8
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        test rax, rax
        je tinybasic_LBB45_4
        mov byte[record_failed], 1
        push 11
        pop rdi
        push 9
        pop rsi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call native_call
        lea rdi, [tinybasic_L_str_98]
        call console_text
tinybasic_LBB45_4:
        and dword[recording], 0
        pop rbp
tinybasic_LBB45_5:
        ret
tinybasic_L_str:
        db 8,32,8,0
tinybasic_L_str_1:
        db 13,0
tinybasic_L_str_2:
        db 32,91,83,116,107,32,0
tinybasic_L_str_3:
        db 32,0
tinybasic_L_str_4:
        db 93,0
tinybasic_L_str_5:
        db 32,91,69,120,112,32,0
tinybasic_L_str_6:
        db 46,0
tinybasic_L_str_7:
        db 32,32,91,86,97,114,115,0
tinybasic_L_str_8:
        db 61,0
tinybasic_L_str_9:
        db 58,32,0
tinybasic_L_str_10:
        db 32,32,32,0
tinybasic_L_str_11:
        db 32,32,0
tinybasic_L_str_12:
        db 69,114,114,32,0
tinybasic_L_str_13:
        db 32,32,73,76,43,0
tinybasic_L_str_14:
        db 35,0
tinybasic_L_str_15:
        db 33,0
tinybasic_L_str_16:
        db 42,42,42,32,65,99,116,105,118,105,116,121,32,76,111,103,32,64,32,0
tinybasic_L_str_17:
        db 32,42,42,42,0
tinybasic_L_str_18:
        db 42,42,42,42,42,0
tinybasic_L_str_19:
        db 84,105,110,121,32,66,97,115,105,99,32,101,114,114,111,114,32,35,0
tinybasic_L_str_20:
        db 32,45,32,0
tinybasic_L_str_21:
        db 32,97,116,32,108,105,110,101,32,0
tinybasic_L_str_22:
        db 32,91,66,80,61,0
tinybasic_L_str_23:
        db 44,32,84,66,64,0
tinybasic_L_str_24:
        db 44,32,73,76,64,0
tinybasic_L_str_25:
        db 32,91,35,0
tinybasic_L_str_26:
        db 73,110,118,97,108,105,100,32,111,114,32,111,118,101,114,115,105,122,101,100,32,105,110,116,101,114,109,101,100,105,97,116,101,32,108,97,110,103,117,97,103,101,32,108,105,115,116,105,110,103,46,10,0
tinybasic_L_str_27:
        db 42,42,42,32,85,115,101,114,32,66,114,101,97,107,32,42,42,42,0
tinybasic_L_str_28:
        db 91,73,76,61,0
tinybasic_L_str_29:
        db 42,42,42,32,87,97,116,99,104,101,100,32,0
tinybasic_L_str_30:
        db 32,61,32,0
tinybasic_L_str_31:
        db 32,42,42,42,32,0
tinybasic_L_str_32:
        db 91,73,76,43,0
tinybasic_L_str_33:
        db 91,42,42,32,87,97,116,99,104,32,0
tinybasic_L_str_34:
        db 66,114,101,97,107,32,100,117,114,105,110,103,32,101,120,101,99,117,116,105,111,110,0
tinybasic_L_str_35:
        db 77,101,109,111,114,121,32,111,118,101,114,102,108,111,119,59,32,108,105,110,101,32,110,111,116,32,105,110,115,101,114,116,101,100,0
tinybasic_L_str_36:
        db 76,105,110,101,32,110,117,109,98,101,114,32,48,32,110,111,116,32,97,108,108,111,119,101,100,0
tinybasic_L_str_37:
        db 82,85,78,32,119,105,116,104,32,110,111,32,112,114,111,103,114,97,109,32,105,110,32,109,101,109,111,114,121,0
tinybasic_L_str_38:
        db 76,69,84,32,105,115,32,109,105,115,115,105,110,103,32,97,32,118,97,114,105,97,98,108,101,32,110,97,109,101,0
tinybasic_L_str_39:
        db 76,69,84,32,105,115,32,109,105,115,115,105,110,103,32,97,110,32,61,0
tinybasic_L_str_40:
        db 73,109,112,114,111,112,101,114,32,115,121,110,116,97,120,32,105,110,32,76,69,84,0
tinybasic_L_str_41:
        db 76,69,84,32,105,115,32,110,111,116,32,102,111,108,108,111,119,101,100,32,98,121,32,69,78,68,0
tinybasic_L_str_42:
        db 73,109,112,114,111,112,101,114,32,115,121,110,116,97,120,32,105,110,32,71,79,84,79,0
tinybasic_L_str_43:
        db 78,111,32,108,105,110,101,32,116,111,32,71,79,32,84,79,0
tinybasic_L_str_44:
        db 77,105,115,115,112,101,108,108,101,100,32,71,79,84,79,0
tinybasic_L_str_45:
        db 77,105,115,115,112,101,108,108,101,100,32,71,79,83,85,66,0
tinybasic_L_str_46:
        db 71,79,83,85,66,32,115,117,98,114,111,117,116,105,110,101,32,100,111,101,115,32,110,111,116,32,101,120,105,115,116,0
tinybasic_L_str_47:
        db 80,82,73,78,84,32,110,111,116,32,102,111,108,108,111,119,101,100,32,98,121,32,69,78,68,0
tinybasic_L_str_48:
        db 77,105,115,115,105,110,103,32,99,108,111,115,101,32,113,117,111,116,101,32,105,110,32,80,82,73,78,84,32,115,116,114,105,110,103,0
tinybasic_L_str_49:
        db 67,111,108,111,110,32,105,110,32,80,82,73,78,84,32,105,115,32,110,111,116,32,97,116,32,101,110,100,32,111,102,32,115,116,97,116,101,109,101,110,116,0
tinybasic_L_str_50:
        db 73,70,32,110,111,116,32,102,111,108,108,111,119,101,100,32,98,121,32,69,78,68,0
tinybasic_L_str_51:
        db 73,78,80,85,84,32,115,121,110,116,97,120,32,98,97,100,32,45,32,101,120,112,101,99,116,115,32,118,97,114,105,97,98,108,101,32,110,97,109,101,0
tinybasic_L_str_52:
        db 73,78,80,85,84,32,115,121,110,116,97,120,32,98,97,100,32,45,32,101,120,112,101,99,116,115,32,99,111,109,109,97,0
tinybasic_L_str_53:
        db 73,78,80,85,84,32,110,111,116,32,102,111,108,108,111,119,101,100,32,98,121,32,69,78,68,0
tinybasic_L_str_54:
        db 82,69,84,85,82,78,32,115,121,110,116,97,120,32,98,97,100,0
tinybasic_L_str_55:
        db 82,69,84,85,82,78,32,104,97,115,32,110,111,32,109,97,116,99,104,105,110,103,32,71,79,83,85,66,0
tinybasic_L_str_56:
        db 71,79,83,85,66,32,110,111,116,32,102,111,108,108,111,119,101,100,32,98,121,32,69,78,68,0
tinybasic_L_str_57:
        db 69,78,68,32,115,121,110,116,97,120,32,98,97,100,0
tinybasic_L_str_58:
        db 67,97,110,39,116,32,76,73,83,84,32,108,105,110,101,32,110,117,109,98,101,114,32,48,0
tinybasic_L_str_59:
        db 76,73,83,84,32,115,121,110,116,97,120,32,101,114,114,111,114,32,45,32,101,120,112,101,99,116,115,32,99,111,109,109,97,0
tinybasic_L_str_60:
        db 82,69,77,32,110,111,116,32,102,111,108,108,111,119,101,100,32,98,121,32,69,78,68,0
tinybasic_L_str_61:
        db 77,105,115,115,105,110,103,32,115,116,97,116,101,109,101,110,116,32,116,121,112,101,32,107,101,121,119,111,114,100,0
tinybasic_L_str_62:
        db 77,105,115,115,112,101,108,108,101,100,32,115,116,97,116,101,109,101,110,116,32,116,121,112,101,32,107,101,121,119,111,114,100,0
tinybasic_L_str_63:
        db 77,101,109,111,114,121,32,111,118,101,114,102,108,111,119,58,32,116,111,111,32,109,97,110,121,32,71,79,83,85,66,39,115,32,46,46,46,0
tinybasic_L_str_64:
        db 77,101,109,111,114,121,32,111,118,101,114,102,108,111,119,58,32,46,46,46,32,111,114,32,101,120,112,114,101,115,115,105,111,110,32,116,111,111,32,99,111,109,112,108,101,120,0
tinybasic_L_str_65:
        db 68,105,118,105,100,101,32,98,121,32,48,0
tinybasic_L_str_66:
        db 77,101,109,111,114,121,32,111,118,101,114,102,108,111,119,0
tinybasic_L_str_67:
        db 69,120,112,114,101,115,115,105,111,110,32,116,111,111,32,99,111,109,112,108,101,120,32,46,46,46,0
tinybasic_L_str_68:
        db 69,120,112,114,101,115,115,105,111,110,32,116,111,111,32,99,111,109,112,108,101,120,32,46,46,46,32,117,115,105,110,103,32,82,78,68,32,46,46,46,0
tinybasic_L_str_69:
        db 69,120,112,114,101,115,115,105,111,110,32,116,111,111,32,99,111,109,112,108,101,120,32,46,46,46,32,105,110,32,100,105,114,101,99,116,32,101,118,97,108,117,97,116,105,111,110,0
tinybasic_L_str_70:
        db 69,120,112,114,101,115,115,105,111,110,32,116,111,111,32,99,111,109,112,108,101,120,32,46,46,46,32,115,105,109,112,108,105,102,121,32,116,104,101,32,101,120,112,114,101,115,115,105,111,110,0
tinybasic_L_str_71:
        db 82,78,68,32,40,48,41,32,110,111,116,32,97,108,108,111,119,101,100,0
tinybasic_L_str_72:
        db 69,120,112,114,101,115,115,105,111,110,32,116,111,111,32,99,111,109,112,108,101,120,32,46,46,46,32,102,111,114,32,82,78,68,0
tinybasic_L_str_73:
        db 85,83,82,32,101,120,112,101,99,116,115,32,34,40,34,32,98,101,102,111,114,101,32,97,114,103,117,109,101,110,116,115,0
tinybasic_L_str_74:
        db 85,83,82,32,101,120,112,101,99,116,115,32,34,41,34,32,97,102,116,101,114,32,97,114,103,117,109,101,110,116,115,0
tinybasic_L_str_75:
        db 69,120,112,114,101,115,115,105,111,110,32,116,111,111,32,99,111,109,112,108,101,120,32,46,46,46,32,102,111,114,32,85,83,82,0
tinybasic_L_str_76:
        db 69,120,112,114,101,115,115,105,111,110,32,116,111,111,32,99,111,109,112,108,101,120,0
tinybasic_L_str_77:
        db 83,121,110,116,97,120,32,101,114,114,111,114,32,105,110,32,101,120,112,114,101,115,115,105,111,110,32,45,32,101,120,112,101,99,116,115,32,118,97,108,117,101,0
tinybasic_L_str_78:
        db 83,121,110,116,97,120,32,101,114,114,111,114,32,45,32,101,120,112,101,99,116,115,32,34,41,34,0
tinybasic_L_str_79:
        db 77,101,109,111,114,121,32,111,118,101,114,102,108,111,119,32,40,105,110,32,85,83,82,41,0
tinybasic_L_str_80:
        db 69,120,112,114,101,115,115,105,111,110,32,116,111,111,32,99,111,109,112,108,101,120,32,40,105,110,32,85,83,82,41,0
tinybasic_L_str_81:
        db 77,101,109,111,114,121,32,111,118,101,114,102,108,111,119,32,40,105,110,32,102,117,110,99,116,105,111,110,32,101,118,97,108,117,97,116,105,111,110,41,0
tinybasic_L_str_82:
        db 83,121,110,116,97,120,32,101,114,114,111,114,32,45,32,101,120,112,101,99,116,115,32,34,40,34,32,102,111,114,32,102,117,110,99,116,105,111,110,32,97,114,103,117,109,101,110,116,115,0
tinybasic_L_str_83:
        db 73,70,32,115,121,110,116,97,120,32,101,114,114,111,114,32,45,32,101,120,112,101,99,116,115,32,114,101,108,97,116,105,111,110,32,111,112,101,114,97,116,111,114,0
tinybasic_L_str_84:
        db 85,110,107,110,111,119,110,32,101,114,114,111,114,44,32,105,110,116,101,114,112,114,101,116,101,114,32,105,115,32,109,97,108,102,117,110,99,116,105,111,110,105,110,103,0
        align 16
tinybasic_L__const_tiny_main_prefix:
        db 45,45,101,120,101,99,32,47,80,82,79,71,82,65,77,83,47,84,73,78,89,66,65,83,73,67,46,66,73,78,32,0
tinybasic_L_str_85:
        db 47,80,82,79,71,82,65,77,83,47,84,69,82,77,46,66,73,78,0
tinybasic_L_str_86:
        db 45,105,0
tinybasic_L_str_87:
        db 45,111,0
tinybasic_L_str_88:
        db 45,98,0
tinybasic_L_str_89:
        db 67,111,117,108,100,32,110,111,116,32,114,101,97,100,32,116,104,101,32,105,110,116,101,114,109,101,100,105,97,116,101,32,108,97,110,103,117,97,103,101,32,108,105,115,116,105,110,103,46,10,0
tinybasic_L_str_90:
        db 47,84,66,65,83,77,46,84,88,84,0
tinybasic_L_str_91:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,66,65,83,73,67,32,115,111,117,114,99,101,46,10,0
tinybasic_L_str_92:
        db 47,84,66,79,85,84,46,84,88,84,0
tinybasic_L_str_93:
        db 67,111,117,108,100,32,110,111,116,32,111,112,101,110,32,116,104,101,32,116,114,97,110,115,99,114,105,112,116,46,10,0
tinybasic_L_str_94:
        db 85,115,97,103,101,58,32,116,105,110,121,98,97,115,105,99,32,91,45,105,32,115,111,117,114,99,101,93,32,91,45,111,32,116,114,97,110,115,99,114,105,112,116,93,32,91,45,98,32,73,76,32,108,105,115,116,105,110,103,93,10,0
tinybasic_L_str_95:
        db 10,84,105,110,121,66,97,115,105,99,32,109,101,109,111,114,121,32,97,100,100,114,101,115,115,32,111,117,116,32,111,102,32,114,97,110,103,101,46,10,0
tinybasic_L_str_96:
        db 10,67,111,117,108,100,32,110,111,116,32,119,114,105,116,101,32,116,104,101,32,116,114,97,110,115,99,114,105,112,116,46,10,0
tinybasic_L_str_97:
        db 10,67,111,117,108,100,32,110,111,116,32,114,101,97,100,32,116,104,101,32,66,65,83,73,67,32,115,111,117,114,99,101,46,10,0
tinybasic_L_str_98:
        db 10,67,111,117,108,100,32,110,111,116,32,115,97,118,101,32,116,104,101,32,116,114,97,110,115,99,114,105,112,116,46,10,0
tinybasic_L_str_99:
        db 48,48,48,48,32,59,32,32,32,32,32,32,32,49,32,46,32,32,79,82,73,71,73,78,65,76,32,84,73,78,89,32,66,65,83,73,67,32,73,78,84,69,82,77,69,68,73,65,84,69,32,73,78,84,69,82,80,82,69,84,69,82,10,48,48,48,48,32,59,32,32,32,32,32,32,32,50,32,46,10,48,48,48,48,32,59,32,32,32,32,32,32,32,51,32,46,32,32,69,88,69,67,85,84,73,86,69,32,73,78,73,84,73,65,76,73,90,65,84,73,79,78,10,48,48,48,48,32,59,32,32,32,32,32,32,32,52,32,46,10,48,48,48,48,32,59,32,32,32,32,32,32,32,53,32,58,83,84,82,84,32,80,67,32,34,58,81,94,34,32,32,32,32,32,32,32,32,67,79,76,79,78,44,32,88,45,79,78,10,48,48,48,48,32,50,52,51,65,57,49,59,10,48,48,48,51,32,59,32,32,32,32,32,32,32,54,32,32,32,32,32,32,32,71,76,10,48,48,48,51,32,50,55,59,32,32,32,32,32,55,32,32,32,32,32,32,32,83,66,10,48,48,48,52,32,49,48,59,32,32,32,32,32,56,32,32,32,32,32,32,32,66,69,32,76,48,32,32,32,32,32,32,32,32,32,32,32,66,82,65,78,67,72,32,73,70,32,78,79,84,32,69,77,80,84,89,10,48,48,48,53,32,69,49,59,32,32,32,32,32,57,32,32,32,32,32,32,32,66,82,32,83,84,82,84,32,32,32,32,32,32,32,32,32,84,82,89,32,65,71,65,73,78,32,73,70,32,78,85,76,76,32,76,73,78,69,10,48,48,48,54,32,53,57,59,32,32,32,32,49,48,32,58,76,48,32,32,32,66,78,32,83,84,77,84,32,32,32,32,32,32,32,32,32,84,69,83,84,32,70,79,82,32,76,73,78,69,32,78,85,77,66,69,82,10,48,48,48,55,32,67,53,59,32,32,32,32,49,49,32,32,32,32,32,32,32,73,76,32,32,32,32,32,32,32,32,32,32,32,32,32,32,73,70,32,83,79,44,32,73,78,83,69,82,84,32,73,78,84,79,32,80,82,79,71,82,65,77,10,48,48,48,56,32,50,65,59,32,32,32,32,49,50,32,32,32,32,32,32,32,66,82,32,83,84,82,84,32,32,32,32,32,32,32,32,32,71,79,32,71,69,84,32,78,69,88,84,10,48,48,48,57,32,53,54,59,32,32,32,32,49,51,32,58,88,69,67,32,32,83,66,32,32,32,32,32,32,32,32,32,32,32,32,32,32,83,65,86,69,32,80,79,73,78,84,69,82,83,32,70,79,82,32,82,85,78,32,87,73,84,72,10,48,48,48,65,32,49,48,59,32,32,32,32,49,52,32,32,32,32,32,32,32,82,66,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,67,79,78,67,65,84,69,78,65,84,69,68,32,73,78,80,85,84,10,48,48,48,66,32,49,49,59,32,32,32,32,49,53,32,32,32,32,32,32,32,88,81,10,48,48,48,67,32,50,67,59,32,32,32,32,49,54,32,46,10,48,48,48,68,32,59,32,32,32,32,32,32,49,55,32,46,32,32,83,84,65,84,69,77,69,78,84,32,69,88,69,67,85,84,79,82,10,48,48,48,68,32,59,32,32,32,32,32,32,49,56,32,46,10,48,48,48,68,32,59,32,32,32,32,32,32,49,57,32,58,83,84,77,84,32,66,67,32,71,79,84,79,32,34,76,69,84,34,10,48,48,48,68,32,56,66,52,67,52,53,68,52,59,10,48,48,49,49,32,59,32,32,32,32,32,32,50,48,32,32,32,32,32,32,32,66,86,32,42,32,32,32,32,32,32,32,32,32,32,32,32,77,85,83,84,32,66,69,32,65,32,86,65,82,73,65,66,76,69,32,78,65,77,69,10,48,48,49,49,32,65,48,59,32,32,32,32,50,49,32,32,32,32,32,32,32,66,67,32,42,32,34,61,34,10,48,48,49,50,32,56,48,66,68,59,32,32,50,50,32,58,76,69,84,32,32,74,83,32,69,88,80,82,32,32,32,32,32,32,32,32,32,71,79,32,71,69,84,32,69,88,80,82,69,83,83,73,79,78,10,48,48,49,52,32,51,48,66,67,59,32,32,50,51,32,32,32,32,32,32,32,66,69,32,42,32,32,32,32,32,32,32,32,32,32,32,32,73,70,32,83,84,65,84,69,77,69,78,84,32,69,78,68,44,10,48,48,49,54,32,69,48,59,32,32,32,32,50,52,32,32,32,32,32,32,32,83,86,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,83,84,79,82,69,32,82,69,83,85,76,84,10,48,48,49,55,32,49,51,59,32,32,32,32,50,53,32,32,32,32,32,32,32,78,88,10,48,48,49,56,32,49,68,59,32,32,32,32,50,54,32,46,10,48,48,49,57,32,59,32,32,32,32,32,32,50,55,32,58,71,79,84,79,32,66,67,32,80,82,78,84,32,34,71,79,34,10,48,48,49,57,32,57,52,52,55,67,70,59,10,48,48,49,67,32,59,32,32,32,32,32,32,50,56,32,32,32,32,32,32,32,66,67,32,71,79,83,66,32,34,84,79,34,10,48,48,49,67,32,56,56,53,52,67,70,59,10,48,48,49,70,32,59,32,32,32,32,32,32,50,57,32,32,32,32,32,32,32,74,83,32,69,88,80,82,32,32,32,32,32,32,32,32,32,71,69,84,32,76,73,78,69,32,78,85,77,66,69,82,10,48,48,49,70,32,51,48,66,67,59,32,32,51,48,32,32,32,32,32,32,32,66,69,32,42,10,48,48,50,49,32,69,48,59,32,32,32,32,51,49,32,32,32,32,32,32,32,83,66,32,32,32,32,32,32,32,32,32,32,32,32,32,32,40,68,79,32,84,72,73,83,32,70,79,82,32,83,84,65,82,84,73,78,71,41,10,48,48,50,50,32,49,48,59,32,32,32,32,51,50,32,32,32,32,32,32,32,82,66,10,48,48,50,51,32,49,49,59,32,32,32,32,51,51,32,32,32,32,32,32,32,71,79,32,32,32,32,32,32,32,32,32,32,32,32,32,32,71,79,32,84,72,69,82,69,10,48,48,50,52,32,49,54,59,32,32,32,32,51,52,32,46,10,48,48,50,53,32,59,32,32,32,32,32,32,51,53,32,58,71,79,83,66,32,66,67,32,42,32,34,83,85,66,34,32,32,32,32,32,32,78,79,32,79,84,72,69,82,32,87,79,82,68,32,66,69,71,73,78,83,32,34,71,79,46,46,46,34,10,48,48,50,53,32,56,48,53,51,53,53,67,50,59,10,48,48,50,57,32,59,32,32,32,32,32,32,51,54,32,32,32,32,32,32,32,74,83,32,69,88,80,82,10,48,48,50,57,32,51,48,66,67,59,32,32,51,55,32,32,32,32,32,32,32,66,69,32,42,10,48,48,50,66,32,69,48,59,32,32,32,32,51,56,32,32,32,32,32,32,32,71,83,10,48,48,50,67,32,49,52,59,32,32,32,32,51,57,32,32,32,32,32,32,32,71,79,10,48,48,50,68,32,49,54,59,32,32,32,32,52,48,32,46,10,48,48,50,69,32,59,32,32,32,32,32,32,52,49,32,58,80,82,78,84,32,66,67,32,83,75,73,80,32,34,80,82,34,10,48,48,50,69,32,57,48,53,48,68,50,59,10,48,48,51,49,32,59,32,32,32,32,32,32,52,50,32,32,32,32,32,32,32,66,67,32,80,48,32,34,73,78,84,34,32,32,32,32,32,79,80,84,73,79,78,65,76,76,89,32,79,77,73,84,32,34,73,78,84,34,10,48,48,51,49,32,56,51,52,57,52,69,68,52,59,10,48,48,51,53,32,59,32,32,32,32,32,32,52,51,32,58,80,48,32,32,32,66,69,32,80,51,10,48,48,51,53,32,69,53,59,32,32,32,32,52,52,32,32,32,32,32,32,32,66,82,32,80,54,32,32,32,32,32,32,32,32,32,32,32,73,70,32,68,79,78,69,44,32,71,79,32,84,79,32,69,78,68,10,48,48,51,54,32,55,49,59,32,32,32,32,52,53,32,58,80,49,32,32,32,66,67,32,80,52,32,34,59,34,10,48,48,51,55,32,56,56,66,66,59,32,32,52,54,32,58,80,50,32,32,32,66,69,32,80,51,10,48,48,51,57,32,69,49,59,32,32,32,32,52,55,32,32,32,32,32,32,32,78,88,32,32,32,32,32,32,32,32,32,32,32,32,32,32,78,79,32,67,82,76,70,32,73,70,32,69,78,68,69,68,32,66,89,32,59,32,79,82,32,44,10,48,48,51,65,32,49,68,59,32,32,32,32,52,56,32,58,80,51,32,32,32,66,67,32,80,55,32,39,34,39,10,48,48,51,66,32,56,70,65,50,59,32,32,52,57,32,32,32,32,32,32,32,80,81,32,32,32,32,32,32,32,32,32,32,32,32,32,32,81,85,79,84,69,32,77,65,82,75,83,32,83,84,82,73,78,71,10,48,48,51,68,32,50,49,59,32,32,32,32,53,48,32,32,32,32,32,32,32,66,82,32,80,49,32,32,32,32,32,32,32,32,32,32,32,71,79,32,67,72,69,67,75,32,68,69,76,73,77,73,84,69,82,10,48,48,51,69,32,53,56,59,32,32,32,32,53,49,32,58,83,75,73,80,32,66,82,32,73,70,32,32,32,32,32,32,32,32,32,32,32,40,79,78,32,84,72,69,32,87,65,89,32,84,72,82,85,41,10,48,48,51,70,32,54,70,59,32,32,32,32,53,50,32,58,80,52,32,32,32,66,67,32,80,53,32,34,44,34,10,48,48,52,48,32,56,51,65,67,59,32,32,53,51,32,32,32,32,32,32,32,80,84,32,32,32,32,32,32,32,32,32,32,32,32,32,32,67,79,77,77,65,32,83,80,65,67,73,78,71,10,48,48,52,50,32,50,50,59,32,32,32,32,53,52,32,32,32,32,32,32,32,66,82,32,80,50,10,48,48,52,51,32,53,53,59,32,32,32,32,53,53,32,58,80,53,32,32,32,66,67,32,80,54,32,34,58,34,10,48,48,52,52,32,56,51,66,65,59,32,32,53,54,32,32,32,32,32,32,32,80,67,32,34,83,94,34,32,32,32,32,32,32,32,32,32,79,85,84,80,85,84,32,88,45,79,70,70,10,48,48,52,54,32,50,52,57,51,59,32,32,53,55,32,58,80,54,32,32,32,66,69,32,42,10,48,48,52,56,32,69,48,59,32,32,32,32,53,56,32,32,32,32,32,32,32,78,76,32,32,32,32,32,32,32,32,32,32,32,32,32,32,84,72,69,78,32,67,82,76,70,10,48,48,52,57,32,50,51,59,32,32,32,32,53,57,32,32,32,32,32,32,32,78,88,10,48,48,52,65,32,49,68,59,32,32,32,32,54,48,32,58,80,55,32,32,32,74,83,32,69,88,80,82,32,32,32,32,32,32,32,32,32,84,82,89,32,70,79,82,32,65,78,32,69,88,80,82,69,83,83,73,79,78,10,48,48,52,66,32,51,48,66,67,59,32,32,54,49,32,32,32,32,32,32,32,80,78,10,48,48,52,68,32,50,48,59,32,32,32,32,54,50,32,32,32,32,32,32,32,66,82,32,80,49,10,48,48,52,69,32,52,56,59,32,32,32,32,54,51,32,46,10,48,48,52,70,32,59,32,32,32,32,32,32,54,52,32,58,73,70,32,32,32,66,67,32,73,78,80,84,32,34,73,70,34,10,48,48,52,70,32,57,49,52,57,67,54,59,10,48,48,53,50,32,59,32,32,32,32,32,32,54,53,32,32,32,32,32,32,32,74,83,32,69,88,80,82,10,48,48,53,50,32,51,48,66,67,59,32,32,54,54,32,32,32,32,32,32,32,74,83,32,82,69,76,79,10,48,48,53,52,32,51,49,51,52,59,32,32,54,55,32,32,32,32,32,32,32,74,83,32,69,88,80,82,10,48,48,53,54,32,51,48,66,67,59,32,32,54,56,32,32,32,32,32,32,32,66,67,32,73,49,32,34,84,72,69,78,34,32,32,32,32,79,80,84,73,79,78,65,76,32,78,79,73,83,69,87,79,82,68,10,48,48,53,56,32,56,52,53,52,52,56,52,53,67,69,59,10,48,48,53,68,32,59,32,32,32,32,32,32,54,57,32,58,73,49,32,32,32,67,80,32,32,32,32,32,32,32,32,32,32,32,32,32,32,67,79,77,80,65,82,69,32,83,75,73,80,83,32,78,69,88,84,32,73,70,32,84,82,85,69,10,48,48,53,68,32,49,67,59,32,32,32,32,55,48,32,32,32,32,32,32,32,78,88,32,32,32,32,32,32,32,32,32,32,32,32,32,32,70,65,76,83,69,46,10,48,48,53,69,32,49,68,59,32,32,32,32,55,49,32,32,32,32,32,32,32,74,32,83,84,77,84,32,32,32,32,32,32,32,32,32,32,84,82,85,69,46,32,71,79,32,80,82,79,67,69,83,83,32,83,84,65,84,69,77,69,78,84,10,48,48,53,70,32,51,56,48,68,59,32,32,55,50,32,46,10,48,48,54,49,32,59,32,32,32,32,32,32,55,51,32,58,73,78,80,84,32,66,67,32,82,69,84,78,32,34,73,78,80,85,84,34,10,48,48,54,49,32,57,65,52,57,52,69,53,48,53,53,68,52,59,10,48,48,54,55,32,59,32,32,32,32,32,32,55,52,32,58,73,50,32,32,32,66,86,32,42,32,32,32,32,32,32,32,32,32,32,32,32,71,69,84,32,86,65,82,73,65,66,76,69,10,48,48,54,55,32,65,48,59,32,32,32,32,55,53,32,32,32,32,32,32,32,83,66,32,32,32,32,32,32,32,32,32,32,32,32,32,32,83,87,65,80,32,80,79,73,78,84,69,82,83,10,48,48,54,56,32,49,48,59,32,32,32,32,55,54,32,32,32,32,32,32,32,66,69,32,73,52,10,48,48,54,57,32,69,55,59,32,32,32,32,55,55,32,58,73,51,32,32,32,80,67,32,34,63,32,81,94,34,32,32,32,32,32,32,32,76,73,78,69,32,73,83,32,69,77,80,84,89,59,32,84,89,80,69,32,80,82,79,77,80,84,10,48,48,54,65,32,50,52,51,70,50,48,57,49,59,10,48,48,54,69,32,59,32,32,32,32,32,32,55,56,32,32,32,32,32,32,32,71,76,32,32,32,32,32,32,32,32,32,32,32,32,32,32,82,69,65,68,32,73,78,80,85,84,32,76,73,78,69,10,48,48,54,69,32,50,55,59,32,32,32,32,55,57,32,32,32,32,32,32,32,66,69,32,73,52,32,32,32,32,32,32,32,32,32,32,32,68,73,68,32,65,78,89,84,72,73,78,71,32,67,79,77,69,63,10,48,48,54,70,32,69,49,59,32,32,32,32,56,48,32,32,32,32,32,32,32,66,82,32,73,51,32,32,32,32,32,32,32,32,32,32,32,78,79,44,32,84,82,89,32,65,71,65,73,78,10,48,48,55,48,32,53,57,59,32,32,32,32,56,49,32,58,73,52,32,32,32,66,67,32,73,53,32,34,44,34,32,32,32,32,32,32,32,79,80,84,73,79,78,65,76,32,67,79,77,77,65,10,48,48,55,49,32,56,49,65,67,59,32,32,56,50,32,58,73,53,32,32,32,74,83,32,69,88,80,82,32,32,32,32,32,32,32,32,32,82,69,65,68,32,65,32,78,85,77,66,69,82,10,48,48,55,51,32,51,48,66,67,59,32,32,56,51,32,32,32,32,32,32,32,83,86,32,32,32,32,32,32,32,32,32,32,32,32,32,32,83,84,79,82,69,32,73,78,84,79,32,86,65,82,73,65,66,76,69,10,48,48,55,53,32,49,51,59,32,32,32,32,56,52,32,32,32,32,32,32,32,82,66,32,32,32,32,32,32,32,32,32,32,32,32,32,32,83,87,65,80,32,66,65,67,75,10,48,48,55,54,32,49,49,59,32,32,32,32,56,53,32,32,32,32,32,32,32,66,67,32,73,54,32,34,44,34,32,32,32,32,32,32,32,65,78,79,84,72,69,82,63,10,48,48,55,55,32,56,50,65,67,59,32,32,56,54,32,32,32,32,32,32,32,66,82,32,73,50,32,32,32,32,32,32,32,32,32,32,32,89,69,83,32,73,70,32,67,79,77,77,65,10,48,48,55,57,32,52,68,59,32,32,32,32,56,55,32,58,73,54,32,32,32,66,69,32,42,32,32,32,32,32,32,32,32,32,32,32,32,79,84,72,69,82,87,73,83,69,32,81,85,73,84,10,48,48,55,65,32,69,48,59,32,32,32,32,56,56,32,32,32,32,32,32,32,78,88,10,48,48,55,66,32,49,68,59,32,32,32,32,56,57,32,46,10,48,48,55,67,32,59,32,32,32,32,32,32,57,48,32,58,82,69,84,78,32,66,67,32,69,78,68,32,34,82,69,84,85,82,78,34,10,48,48,55,67,32,56,57,53,50,52,53,53,52,53,53,53,50,67,69,59,10,48,48,56,51,32,59,32,32,32,32,32,32,57,49,32,32,32,32,32,32,32,66,69,32,42,10,48,48,56,51,32,69,48,59,32,32,32,32,57,50,32,32,32,32,32,32,32,82,83,32,32,32,32,32,32,32,32,32,32,32,32,32,32,82,69,67,79,86,69,82,32,83,65,86,69,68,32,76,73,78,69,10,48,48,56,52,32,49,53,59,32,32,32,32,57,51,32,32,32,32,32,32,32,78,88,10,48,48,56,53,32,49,68,59,32,32,32,32,57,52,32,46,10,48,48,56,54,32,59,32,32,32,32,32,32,57,53,32,58,69,78,68,32,32,66,67,32,76,73,83,84,32,34,69,78,68,34,10,48,48,56,54,32,56,53,52,53,52,69,67,52,59,10,48,48,56,65,32,59,32,32,32,32,32,32,57,54,32,32,32,32,32,32,32,66,69,32,42,10,48,48,56,65,32,69,48,59,32,32,32,32,57,55,32,32,32,32,32,32,32,87,83,10,48,48,56,66,32,50,68,59,32,32,32,32,57,56,32,46,10,48,48,56,67,32,59,32,32,32,32,32,32,57,57,32,58,76,73,83,84,32,66,67,32,82,85,78,32,34,76,73,83,84,34,10,48,48,56,67,32,57,56,52,67,52,57,53,51,68,52,59,10,48,48,57,49,32,59,32,32,32,32,32,49,48,48,32,32,32,32,32,32,32,66,69,32,76,50,10,48,48,57,49,32,69,67,59,32,32,32,49,48,49,32,58,76,49,32,32,32,80,67,32,34,64,94,64,94,64,94,64,94,74,94,64,94,34,32,80,85,78,67,72,32,76,69,65,68,69,82,10,48,48,57,50,32,50,52,48,48,48,48,48,48,48,48,48,65,56,48,59,10,48,48,57,57,32,59,32,32,32,32,32,49,48,50,32,32,32,32,32,32,32,76,83,32,32,32,32,32,32,32,32,32,32,32,32,32,32,76,73,83,84,10,48,48,57,57,32,49,70,59,32,32,32,49,48,51,32,32,32,32,32,32,32,80,67,32,34,83,94,34,32,32,32,32,32,32,32,32,32,80,85,78,67,72,32,88,45,79,70,70,10,48,48,57,65,32,50,52,57,51,59,32,49,48,52,32,32,32,32,32,32,32,78,76,10,48,48,57,67,32,50,51,59,32,32,32,49,48,53,32,32,32,32,32,32,32,78,88,10,48,48,57,68,32,49,68,59,32,32,32,49,48,54,32,58,76,50,32,32,32,74,83,32,69,88,80,82,32,32,32,32,32,32,32,32,32,71,69,84,32,65,32,76,73,78,69,32,78,85,77,66,69,82,10,48,48,57,69,32,51,48,66,67,59,32,49,48,55,32,32,32,32,32,32,32,66,69,32,76,51,10,48,48,65,48,32,69,49,59,32,32,32,49,48,56,32,32,32,32,32,32,32,66,82,32,76,49,10,48,48,65,49,32,53,48,59,32,32,32,49,48,57,32,58,76,51,32,32,32,66,67,32,42,32,34,44,34,32,32,32,32,32,32,32,32,83,69,80,65,82,65,84,69,68,32,66,89,32,67,79,77,77,65,83,10,48,48,65,50,32,56,48,65,67,59,32,49,49,48,32,32,32,32,32,32,32,66,82,32,76,50,10,48,48,65,52,32,53,57,59,32,32,32,49,49,49,32,46,10,48,48,65,53,32,59,32,32,32,32,32,49,49,50,32,58,82,85,78,32,32,66,67,32,67,76,69,82,32,34,82,85,78,34,10,48,48,65,53,32,56,53,53,50,53,53,67,69,59,10,48,48,65,57,32,59,32,32,32,32,32,49,49,51,32,32,32,32,32,32,32,74,32,88,69,67,10,48,48,65,57,32,51,56,48,65,59,32,49,49,52,32,46,10,48,48,65,66,32,59,32,32,32,32,32,49,49,53,32,58,67,76,69,82,32,66,67,32,82,69,77,32,34,67,76,69,65,82,34,10,48,48,65,66,32,56,54,52,51,52,67,52,53,52,49,68,50,59,10,48,48,66,49,32,59,32,32,32,32,32,49,49,54,32,32,32,32,32,32,32,77,84,10,48,48,66,49,32,50,66,59,32,32,32,49,49,55,32,46,10,48,48,66,50,32,59,32,32,32,32,32,49,49,56,32,58,82,69,77,32,32,66,67,32,68,70,76,84,32,34,82,69,77,34,10,48,48,66,50,32,56,52,53,50,52,53,67,68,59,10,48,48,66,54,32,59,32,32,32,32,32,49,49,57,32,32,32,32,32,32,32,78,88,10,48,48,66,54,32,49,68,59,32,32,32,49,50,48,32,46,10,48,48,66,55,32,59,32,32,32,32,32,49,50,49,32,58,68,70,76,84,32,66,86,32,42,32,32,32,32,32,32,32,32,32,32,32,32,78,79,32,75,69,89,87,79,82,68,46,46,46,10,48,48,66,55,32,65,48,59,32,32,32,49,50,50,32,32,32,32,32,32,32,66,67,32,42,32,34,61,34,32,32,32,32,32,32,32,32,84,82,89,32,70,79,82,32,76,69,84,10,48,48,66,56,32,56,48,66,68,59,32,49,50,51,32,32,32,32,32,32,32,74,32,76,69,84,32,32,32,32,32,32,32,32,32,32,32,73,84,39,83,32,65,32,71,79,79,68,32,66,69,84,46,10,48,48,66,65,32,51,56,49,52,59,32,49,50,52,32,46,10,48,48,66,67,32,59,32,32,32,32,32,49,50,53,32,46,32,32,83,85,66,82,79,85,84,73,78,69,83,10,48,48,66,67,32,59,32,32,32,32,32,49,50,54,32,46,10,48,48,66,67,32,59,32,32,32,32,32,49,50,55,32,58,69,88,80,82,32,66,67,32,69,48,32,34,45,34,32,32,32,32,32,32,32,84,82,89,32,70,79,82,32,85,78,65,82,89,32,77,73,78,85,83,10,48,48,66,67,32,56,53,65,68,59,32,49,50,56,32,32,32,32,32,32,32,74,83,32,84,69,82,77,32,32,32,32,32,32,32,32,32,65,72,65,10,48,48,66,69,32,51,48,68,51,59,32,49,50,57,32,32,32,32,32,32,32,78,69,10,48,48,67,48,32,49,55,59,32,32,32,49,51,48,32,32,32,32,32,32,32,66,82,32,69,49,10,48,48,67,49,32,54,52,59,32,32,32,49,51,49,32,58,69,48,32,32,32,66,67,32,69,52,32,34,43,34,32,32,32,32,32,32,32,73,71,78,79,82,69,32,85,78,65,82,89,32,80,76,85,83,10,48,48,67,50,32,56,49,65,66,59,32,49,51,50,32,58,69,52,32,32,32,74,83,32,84,69,82,77,10,48,48,67,52,32,51,48,68,51,59,32,49,51,51,32,58,69,49,32,32,32,66,67,32,69,50,32,34,43,34,32,32,32,32,32,32,32,84,69,82,77,83,32,83,69,80,65,82,65,84,69,68,32,66,89,32,80,76,85,83,10,48,48,67,54,32,56,53,65,66,59,32,49,51,52,32,32,32,32,32,32,32,74,83,32,84,69,82,77,10,48,48,67,56,32,51,48,68,51,59,32,49,51,53,32,32,32,32,32,32,32,65,68,10,48,48,67,65,32,49,56,59,32,32,32,49,51,54,32,32,32,32,32,32,32,66,82,32,69,49,10,48,48,67,66,32,53,65,59,32,32,32,49,51,55,32,58,69,50,32,32,32,66,67,32,69,51,32,34,45,34,32,32,32,32,32,32,32,84,69,82,77,83,32,83,69,80,65,82,65,84,69,68,32,66,89,32,77,73,78,85,83,10,48,48,67,67,32,56,53,65,68,59,32,49,51,56,32,32,32,32,32,32,32,74,83,32,84,69,82,77,10,48,48,67,69,32,51,48,68,51,59,32,49,51,57,32,32,32,32,32,32,32,83,85,10,48,48,68,48,32,49,57,59,32,32,32,49,52,48,32,32,32,32,32,32,32,66,82,32,69,49,10,48,48,68,49,32,53,52,59,32,32,32,49,52,49,32,58,69,51,32,32,32,82,84,10,48,48,68,50,32,50,70,59,32,32,32,49,52,50,32,46,10,48,48,68,51,32,59,32,32,32,32,32,49,52,51,32,58,84,69,82,77,32,74,83,32,70,65,67,84,10,48,48,68,51,32,51,48,69,50,59,32,49,52,52,32,58,84,48,32,32,32,66,67,32,84,49,32,34,42,34,32,32,32,32,32,32,32,70,65,67,84,79,82,83,32,83,69,80,65,82,65,84,69,68,32,66,89,32,84,73,77,69,83,10,48,48,68,53,32,56,53,65,65,59,32,49,52,53,32,32,32,32,32,32,32,74,83,32,70,65,67,84,10,48,48,68,55,32,51,48,69,50,59,32,49,52,54,32,32,32,32,32,32,32,77,80,10,48,48,68,57,32,49,65,59,32,32,32,49,52,55,32,32,32,32,32,32,32,66,82,32,84,48,10,48,48,68,65,32,53,65,59,32,32,32,49,52,56,32,58,84,49,32,32,32,66,67,32,84,50,32,34,47,34,32,32,32,32,32,32,32,70,65,67,84,79,82,83,32,83,69,80,65,82,65,84,69,68,32,66,89,32,68,73,86,73,68,69,10,48,48,68,66,32,56,53,65,70,59,32,49,52,57,32,32,32,32,32,32,32,74,83,32,32,70,65,67,84,10,48,48,68,68,32,51,48,69,50,59,32,49,53,48,32,32,32,32,32,32,32,68,86,10,48,48,68,70,32,49,66,59,32,32,32,49,53,49,32,32,32,32,32,32,32,66,82,32,84,48,10,48,48,69,48,32,53,52,59,32,32,32,49,53,50,32,58,84,50,32,32,32,82,84,10,48,48,69,49,32,50,70,59,32,32,32,49,53,51,32,46,10,48,48,69,50,32,59,32,32,32,32,32,49,53,52,32,58,70,65,67,84,32,66,67,32,70,48,32,34,82,78,68,34,32,32,32,32,32,42,82,78,68,32,70,85,78,67,84,73,79,78,42,10,48,48,69,50,32,57,55,53,50,52,69,67,52,59,10,48,48,69,54,32,59,32,32,32,32,32,49,53,53,32,32,32,32,32,32,32,76,78,32,50,53,55,42,49,50,56,32,32,32,32,32,32,83,84,65,67,75,32,80,79,73,78,84,69,82,32,70,79,82,32,83,84,79,82,69,10,48,48,69,54,32,48,65,59,10,48,48,69,55,32,56,48,56,48,59,32,49,53,54,32,32,32,32,32,32,32,70,86,32,32,32,32,32,32,32,32,32,32,32,32,32,32,84,72,69,78,32,71,69,84,32,82,78,68,77,10,48,48,69,57,32,49,50,59,32,32,32,49,53,55,32,32,32,32,32,32,32,76,78,32,50,51,52,53,32,32,32,32,32,32,32,32,32,82,58,61,82,42,50,51,52,53,43,54,55,56,57,10,48,48,69,65,32,48,65,59,10,48,48,69,66,32,48,57,50,57,59,32,49,53,56,32,32,32,32,32,32,32,77,80,10,48,48,69,68,32,49,65,59,32,32,32,49,53,57,32,32,32,32,32,32,32,76,78,32,54,55,56,57,10,48,48,69,69,32,48,65,59,10,48,48,69,70,32,49,65,56,53,59,32,49,54,48,32,32,32,32,32,32,32,65,68,10,48,48,70,49,32,49,56,59,32,32,32,49,54,49,32,32,32,32,32,32,32,83,86,10,48,48,70,50,32,49,51,59,32,32,32,49,54,50,32,32,32,32,32,32,32,76,66,32,49,50,56,32,32,32,32,32,32,32,32,32,32,71,69,84,32,73,84,32,65,71,65,73,78,10,48,48,70,51,32,48,57,56,48,59,32,49,54,51,32,32,32,32,32,32,32,70,86,10,48,48,70,53,32,49,50,59,32,32,32,49,54,52,32,32,32,32,32,32,32,68,83,10,48,48,70,54,32,48,66,59,32,32,32,49,54,53,32,32,32,32,32,32,32,74,83,32,70,85,78,67,32,32,32,32,32,32,32,32,32,71,69,84,32,65,82,71,85,77,69,78,84,10,48,48,70,55,32,51,49,51,48,59,32,49,54,54,32,32,32,32,32,32,32,66,82,32,70,49,10,48,48,70,57,32,54,49,59,32,32,32,49,54,55,32,58,70,48,32,32,32,66,82,32,70,50,32,32,32,32,32,32,32,32,32,32,32,40,83,75,73,80,80,73,78,71,41,10,48,48,70,65,32,55,51,59,32,32,32,49,54,56,32,58,70,49,32,32,32,68,83,10,48,48,70,66,32,48,66,59,32,32,32,49,54,57,32,32,32,32,32,32,32,83,88,32,50,32,32,32,32,32,32,32,32,32,32,32,32,80,85,83,72,32,84,79,80,32,73,78,84,79,32,83,84,65,67,75,10,48,48,70,67,32,48,50,59,32,32,32,49,55,48,32,32,32,32,32,32,32,83,88,32,52,10,48,48,70,68,32,48,52,59,32,32,32,49,55,49,32,32,32,32,32,32,32,83,88,32,50,10,48,48,70,69,32,48,50,59,32,32,32,49,55,50,32,32,32,32,32,32,32,83,88,32,51,10,48,48,70,70,32,48,51,59,32,32,32,49,55,51,32,32,32,32,32,32,32,83,88,32,53,10,48,49,48,48,32,48,53,59,32,32,32,49,55,52,32,32,32,32,32,32,32,83,88,32,51,10,48,49,48,49,32,48,51,59,32,32,32,49,55,53,32,32,32,32,32,32,32,68,86,32,32,32,32,32,32,32,32,32,32,32,32,32,32,80,69,82,70,79,82,77,32,77,79,68,32,70,85,78,67,84,73,79,78,10,48,49,48,50,32,49,66,59,32,32,32,49,55,54,32,32,32,32,32,32,32,77,80,10,48,49,48,51,32,49,65,59,32,32,32,49,55,55,32,32,32,32,32,32,32,83,85,10,48,49,48,52,32,49,57,59,32,32,32,49,55,56,32,32,32,32,32,32,32,68,83,32,32,32,32,32,32,32,32,32,32,32,32,32,32,80,69,82,70,79,82,77,32,65,66,83,32,70,85,78,67,84,73,79,78,10,48,49,48,53,32,48,66,59,32,32,32,49,55,57,32,32,32,32,32,32,32,76,66,32,54,10,48,49,48,54,32,48,57,48,54,59,32,49,56,48,32,32,32,32,32,32,32,76,78,32,48,10,48,49,48,56,32,48,65,59,10,48,49,48,57,32,48,48,48,48,59,32,49,56,49,32,32,32,32,32,32,32,67,80,32,32,32,32,32,32,32,32,32,32,32,32,32,32,40,83,75,73,80,32,73,70,32,43,32,79,82,32,48,41,10,48,49,48,66,32,49,67,59,32,32,32,49,56,50,32,32,32,32,32,32,32,78,69,10,48,49,48,67,32,49,55,59,32,32,32,49,56,51,32,32,32,32,32,32,32,82,84,10,48,49,48,68,32,50,70,59,32,32,32,49,56,52,32,58,70,50,32,32,32,66,67,32,70,51,32,34,85,83,82,34,32,32,32,32,32,42,85,83,82,32,70,85,78,67,84,73,79,78,42,10,48,49,48,69,32,56,70,53,53,53,51,68,50,59,10,48,49,49,50,32,59,32,32,32,32,32,49,56,53,32,32,32,32,32,32,32,66,67,32,42,32,34,40,34,32,32,32,32,32,32,32,32,51,32,65,82,71,85,77,69,78,84,83,32,80,79,83,83,73,66,76,69,10,48,49,49,50,32,56,48,65,56,59,32,49,56,54,32,32,32,32,32,32,32,74,83,32,69,88,80,82,32,32,32,32,32,32,32,32,32,79,78,69,32,82,69,81,85,73,82,69,68,10,48,49,49,52,32,51,48,66,67,59,32,49,56,55,32,32,32,32,32,32,32,74,83,32,65,82,71,10,48,49,49,54,32,51,49,50,65,59,32,49,56,56,32,32,32,32,32,32,32,74,83,32,65,82,71,10,48,49,49,56,32,51,49,50,65,59,32,49,56,57,32,32,32,32,32,32,32,66,67,32,42,32,34,41,34,10,48,49,49,65,32,56,48,65,57,59,32,49,57,48,32,32,32,32,32,32,32,85,83,32,32,32,32,32,32,32,32,32,32,32,32,32,32,71,79,32,68,79,32,73,84,10,48,49,49,67,32,50,69,59,32,32,32,49,57,49,32,32,32,32,32,32,32,82,84,10,48,49,49,68,32,50,70,59,32,32,32,49,57,50,32,58,70,51,32,32,32,66,86,32,70,52,32,32,32,32,32,32,32,32,32,32,32,86,65,82,73,65,66,76,69,63,10,48,49,49,69,32,65,50,59,32,32,32,49,57,51,32,32,32,32,32,32,32,70,86,32,32,32,32,32,32,32,32,32,32,32,32,32,32,89,69,83,46,32,32,71,69,84,32,73,84,10,48,49,49,70,32,49,50,59,32,32,32,49,57,52,32,32,32,32,32,32,32,82,84,10,48,49,50,48,32,50,70,59,32,32,32,49,57,53,32,58,70,52,32,32,32,66,78,32,70,53,32,32,32,32,32,32,32,32,32,32,32,78,85,77,66,69,82,63,10,48,49,50,49,32,67,49,59,32,32,32,49,57,54,32,32,32,32,32,32,32,82,84,32,32,32,32,32,32,32,32,32,32,32,32,32,32,71,79,84,32,73,84,46,10,48,49,50,50,32,50,70,59,32,32,32,49,57,55,32,58,70,53,32,32,32,66,67,32,42,32,34,40,34,32,32,32,32,32,32,32,32,79,84,72,69,82,87,73,83,69,32,77,85,83,84,32,66,69,32,40,69,88,80,82,41,10,48,49,50,51,32,56,48,65,56,59,32,49,57,56,32,58,70,54,32,32,32,74,83,32,69,88,80,82,10,48,49,50,53,32,51,48,66,67,59,32,49,57,57,32,32,32,32,32,32,32,66,67,32,42,32,34,41,34,10,48,49,50,55,32,56,48,65,57,59,32,50,48,48,32,32,32,32,32,32,32,82,84,10,48,49,50,57,32,50,70,59,32,32,32,50,48,49,32,46,10,48,49,50,65,32,59,32,32,32,32,32,50,48,50,32,58,65,82,71,32,32,66,67,32,65,48,32,34,44,34,32,32,32,32,32,32,32,32,67,79,77,77,65,63,10,48,49,50,65,32,56,51,65,67,59,32,50,48,51,32,32,32,32,32,32,32,74,32,32,69,88,80,82,32,32,32,32,32,32,32,32,32,32,89,69,83,44,32,71,69,84,32,69,88,80,82,69,83,83,73,79,78,10,48,49,50,67,32,51,56,66,67,59,32,50,48,52,32,58,65,48,32,32,32,68,83,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,78,79,44,32,68,85,80,76,73,67,65,84,69,32,83,84,65,67,75,32,84,79,80,10,48,49,50,69,32,48,66,59,32,32,32,50,48,53,32,32,32,32,32,32,32,82,84,10,48,49,50,70,32,50,70,59,32,32,32,50,48,54,32,46,10,48,49,51,48,32,59,32,32,32,32,32,50,48,55,32,58,70,85,78,67,32,66,67,32,42,32,34,40,34,10,48,49,51,48,32,56,48,65,56,59,32,50,48,56,32,32,32,32,32,32,32,66,82,32,70,54,10,48,49,51,50,32,53,50,59,32,32,32,50,48,57,32,32,32,32,32,32,32,82,84,10,48,49,51,51,32,50,70,59,32,32,32,50,49,48,32,46,10,48,49,51,52,32,59,32,32,32,32,32,50,49,49,32,58,82,69,76,79,32,66,67,32,82,48,32,34,61,34,32,32,32,32,32,32,32,32,67,79,78,86,69,82,84,32,82,69,76,65,84,73,79,78,32,79,80,69,82,65,84,79,82,83,10,48,49,51,52,32,56,52,66,68,59,32,50,49,50,32,32,32,32,32,32,32,76,66,32,50,32,32,32,32,32,32,32,32,32,32,32,32,32,84,79,32,67,79,68,69,32,66,89,84,69,32,79,78,32,83,84,65,67,75,10,48,49,51,54,32,48,57,48,50,59,32,50,49,51,32,32,32,32,32,32,32,82,84,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,61,10,48,49,51,56,32,50,70,59,32,32,32,50,49,52,32,58,82,48,32,32,32,66,67,32,82,52,32,34,60,34,10,48,49,51,57,32,56,69,66,67,59,32,50,49,53,32,32,32,32,32,32,32,66,67,32,82,49,32,34,61,34,10,48,49,51,66,32,56,52,66,68,59,32,50,49,54,32,32,32,32,32,32,32,76,66,32,51,32,32,32,32,32,32,32,32,32,32,32,32,32,60,61,10,48,49,51,68,32,48,57,48,51,59,32,50,49,55,32,32,32,32,32,32,32,82,84,10,48,49,51,70,32,50,70,59,32,32,32,50,49,56,32,58,82,49,32,32,32,66,67,32,82,51,32,34,62,34,10,48,49,52,48,32,56,52,66,69,59,32,50,49,57,32,32,32,32,32,32,32,76,66,32,53,32,32,32,32,32,32,32,32,32,32,32,32,32,60,62,10,48,49,52,50,32,48,57,48,53,59,32,50,50,48,32,32,32,32,32,32,32,82,84,10,48,49,52,52,32,50,70,59,32,32,32,50,50,49,32,58,82,51,32,32,32,76,66,32,49,32,32,32,32,32,32,32,32,32,32,32,32,32,60,10,48,49,52,53,32,48,57,48,49,59,32,50,50,50,32,32,32,32,32,32,32,82,84,10,48,49,52,55,32,50,70,59,32,32,32,50,50,51,32,58,82,52,32,32,32,66,67,32,42,32,34,62,34,10,48,49,52,56,32,56,48,66,69,59,32,50,50,52,32,32,32,32,32,32,32,66,67,32,82,53,32,34,61,34,10,48,49,52,65,32,56,52,66,68,59,32,50,50,53,32,32,32,32,32,32,32,76,66,32,54,32,32,32,32,32,32,32,32,32,32,32,32,32,62,61,10,48,49,52,67,32,48,57,48,54,59,32,50,50,54,32,32,32,32,32,32,32,82,84,10,48,49,52,69,32,50,70,59,32,32,32,50,50,55,32,58,82,53,32,32,32,66,67,32,82,54,32,34,60,34,10,48,49,52,70,32,56,52,66,67,59,32,50,50,56,32,32,32,32,32,32,32,76,66,32,53,32,32,32,32,32,32,32,32,32,32,32,32,32,62,60,10,48,49,53,49,32,48,57,48,53,59,32,50,50,57,32,32,32,32,32,32,32,82,84,10,48,49,53,51,32,50,70,59,32,32,32,50,51,48,32,58,82,54,32,32,32,76,66,32,52,32,32,32,32,32,32,32,32,32,32,32,32,32,62,10,48,49,53,52,32,48,57,48,52,59,32,50,51,49,32,32,32,32,32,32,32,82,84,10,48,49,53,54,32,50,70,59,32,32,32,50,51,50,32,46,10,48,49,53,55,32,59,32,32,32,32,48,48,48,48,10,0
tinybasic_L_str_100:
        db 85,110,116,101,114,109,105,110,97,116,101,100,32,111,114,32,105,110,118,97,108,105,100,32,113,117,111,116,101,100,32,112,97,116,104,46,10,0
align 16
tinybasic_initial:
        align 8
        inFile = tinybasic_rw + ($ - tinybasic_initial)
        dq -1
tinybasic_initial_end:
align 8
tinybasic_constructors:
tinybasic_constructors_end:
virtual at 0x100600000
        align 4
LogHere:
        dd 0
        align 4
Watcher:
        dd 0
        align 4
Broken:
        dd 0
        align 1
Inch.previous:
        rb 1
        align 4
SubStk:
        dd 0
        align 4
UserEnd:
        dd 0
        align 4
ExpnTop:
        dd 0
        align 16
DebugLog:
        rb 16384
        align 4
Lino:
        dd 0
        align 4
ILPC:
        dd 0
        align 4
SvPt:
        dd 0
        align 4
BP:
        dd 0
        align 4
InLend:
        dd 0
        align 4
ILend:
        dd 0
        align 4
SrcEnd:
        dd 0
        align 4
Debugging:
        rb 4
        align 16
DeCaps:
        rb 128
        align 16
Core:
        rb 65536
        align 4
XQhere:
        dd 0
        align 4
Watchee:
        dd 0
        align 16
argument:
        rb 4096
        align 4
recording:
        rb 4
        align 16
il_listing:
        rb 65536
        align 4
record_failed:
        rb 1
        align 16
transcript:
        rb 512
        align 4
transcript_count:
        rb 4
        align 4
script_offset:
        rb 4
        align 4
script_count:
        rb 4
        align 16
script_buffer:
        rb 512
align 16
tinybasic_rw:
        rb tinybasic_initial_end - tinybasic_initial
end virtual
