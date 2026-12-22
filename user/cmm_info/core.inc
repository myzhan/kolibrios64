; Generated native x86-64 assembly.
cmm_entry:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        push -1
        pop r14
        push 13
        pop r13
        push 72
        pop r15
        push 1
        pop r12
cmm_LBB0_1:
        cmp byte[_ZZL16WaitEventTimeoutlE7started], 0
        je cmm_LBB0_2
        cmp byte[_ZL9cmm_dirty], 1
        jne cmm_LBB0_6
        call cmm_present
        mov byte[_ZL9cmm_dirty], 0
cmm_LBB0_6:
        mov esi, 2065
        push 15
        pop rdi
        mov rdx, r14
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB0_13
        mov rbx, rax
        test bl, 16
        jne cmm_LBB0_13
        bt ebx, 11
        jb cmm_LBB0_3
        test bl, 2
        je cmm_LBB0_11
        push 3
        pop rdi
        call cmm_read_input
cmm_LBB0_11:
        test bl, 1
        je cmm_LBB0_1
        push 2
        pop rdi
        call cmm_read_input
        mov rcx, 1095216660480
        and rax, rcx
        mov rcx, 4294967296
        cmp rax, rcx
        jne cmm_LBB0_1
        jmp cmm_LBB0_13
cmm_LBB0_2:
        mov byte[_ZZL16WaitEventTimeoutlE7started], 1
        mov rdi, r13
        mov rsi, r15
        mov rdx, r12
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
cmm_LBB0_3:
        call _Z11draw_windowv
        jmp cmm_LBB0_1
cmm_LBB0_13:
        call _ZL11ExitProcessv
_ZL11ExitProcessv:
        push rbp
        mov rbp, rsp
        xor edi, edi
        xor esi, esi
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
_Z11draw_windowv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        push rax
        lea rdx, [_ZL2sc]
        push 13
        pop rbx
        push 120
        pop rsi
        push 40
        pop rcx
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        call _Z11ReadVersionv
        push 9
        pop rsi
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov r14, rax
        mov r13d, 65535
        call cmm_workarea
        mov r15, rax
        and r15d, r13d
        add r15d, -94
        call cmm_workarea
        mov rbx, rax
        shr rax, 32
        sub r15d, eax
        jl cmm_LBB2_15
        mov ecx, dword[frame_w]
        mov edx, ecx
        xor edx, 150
        mov eax, dword[frame_h]
        mov esi, eax
        xor esi, 80
        or esi, edx
        setne dl
        mov r12d, dword[cmm_frame_pixels]
        cmp r12, 11999
        jbe cmm_LBB2_15
        mov byte[rbp - 41], dl
        and r14d, r13d
        add r14d, -165
        cmp ecx, 150
        jne cmm_LBB2_6
        cmp eax, 80
        jne cmm_LBB2_6
        cmp dword[_ZL8cmm_left], r14d
        jne cmm_LBB2_6
        cmp dword[_ZL7cmm_top], r15d
        je cmm_LBB2_8
cmm_LBB2_6:
        movzx eax, r14w
        mov ecx, r15d
        shl ecx, 16
        or ecx, eax
        push 13
        pop rdi
        push 31
        pop rsi
        mov edx, 5243030
        xor r8d, r8d
        call cmm_call
        test rax, rax
        js cmm_LBB2_15
        mov dword[_ZL8cmm_left], r14d
        mov dword[_ZL7cmm_top], r15d
        mov dword[frame_w], 150
        mov dword[frame_h], 80
cmm_LBB2_8:
        lea rdx, [cmm_L_str_2]
        push 13
        pop rdi
        push 35
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        push 80
        pop rcx
        xor edi, edi
        xor esi, esi
        mov edx, 150
        xor r8d, r8d
        call _ZL7DrawBariiiij
        cmp byte[rbp - 41], 0
        je cmm_LBB2_14
        mov rax, 343597383680
        add rax, rbx
        sar rax, 32
        imul rax, rax, 150
        shl r12, 2
        cmp rax, r12
        jg cmm_LBB2_15
        sar rbx, 32
        imul rcx, rbx, 150
        xor edx, edx
        test rax, rax
        cmovle rax, rdx
        lea rsi, [frame]
cmm_LBB2_11:
        cmp rax, rdx
        je cmm_LBB2_12
        cmp rdx, rcx
        setge byte[rdx + rsi]
        inc rdx
        jmp cmm_LBB2_11
cmm_LBB2_12:
        lea rdx, [frame]
        push 13
        pop rdi
        push 100
        pop rsi
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        jne cmm_LBB2_15
        push 80
        pop rcx
        xor edi, edi
        xor esi, esi
        mov edx, 150
        xor r8d, r8d
        call _ZL7DrawBariiiij
cmm_LBB2_14:
        push 80
        pop rcx
        xor edi, edi
        xor esi, esi
        mov edx, 150
        mov r8d, 4276565
        call _ZL7DrawBariiiij
        push 3
        pop rbx
        xor edi, edi
        xor esi, esi
        mov edx, 150
        mov ecx, ebx
        mov r8d, 5592575
        call _ZL7DrawBariiiij
        push 77
        pop rsi
        xor edi, edi
        mov edx, 150
        mov ecx, ebx
        mov r8d, 5592575
        call _ZL7DrawBariiiij
        push 74
        pop r14
        xor edi, edi
        mov esi, ebx
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 5592575
        call _ZL7DrawBariiiij
        mov edi, 147
        mov esi, ebx
        mov edx, ebx
        mov ecx, r14d
        mov r8d, 5592575
        call _ZL7DrawBariiiij
        lea rsi, [abi]
        push 20
        pop rdi
        call _ZL9WriteTextiiijm
        lea rsi, [version]
        push 45
        pop rdi
        add rsp, 8
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        jmp _ZL9WriteTextiiijm
cmm_LBB2_15:
        call _ZL11ExitProcessv
_Z11ReadVersionv:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r12
        push rbx
        sub rsp, 32
        push 13
        pop rbx
        push 103
        pop rsi
        mov rdi, rbx
        xor edx, edx
        xor ecx, ecx
        xor r8d, r8d
        call cmm_call
        mov qword[abi], rax
        lea rdx, [rbp - 64]
        push 16
        pop rcx
        mov esi, 173
        mov rdi, rbx
        xor r8d, r8d
        call cmm_call
        test rax, rax
        je cmm_LBB3_2
        lea rdi, [version]
        lea rdx, [cmm_L_str]
        push 12
        pop rsi
        push -1
        pop r8
        xor ecx, ecx
        jmp cmm_LBB3_3
cmm_LBB3_2:
        lea r14, [version]
        lea rdx, [cmm_L_str_1]
        push 12
        pop r15
        push -1
        pop rbx
        mov rdi, r14
        mov rsi, r15
        xor ecx, ecx
        mov r8, rbx
        call _ZL16cmm_string_write9CmmOutputmbm
        movzx edi, word[rbp - 58]
        call _ZL4itoai
        push 1
        pop r12
        mov rdi, r14
        mov rsi, r15
        mov rdx, rax
        mov ecx, r12d
        mov r8, rbx
        call _ZL16cmm_string_write9CmmOutputmbm
        lea rdx, [rbp - 33]
        mov byte[rdx], 46
        push 1
        pop r8
        mov rdi, r14
        mov rsi, r15
        mov ecx, r12d
        call _ZL16cmm_string_write9CmmOutputmbm
        movzx edi, byte[rbp - 59]
        call _ZL4itoai
        mov rdi, r14
        mov rsi, r15
        mov rdx, rax
        mov ecx, r12d
        mov r8, rbx
cmm_LBB3_3:
        call _ZL16cmm_string_write9CmmOutputmbm
        add rsp, 32
        pop rbx
        pop r12
        pop r14
        pop r15
        pop rbp
        ret
_ZL16cmm_string_write9CmmOutputmbm:
        test rdx, rdx
        setne al
        test rsi, rsi
        setne r9b
        and r9b, al
        cmp r9b, 1
        jne cmm_LBB4_20
        xor eax, eax
        test cl, cl
        je cmm_LBB4_2
cmm_LBB4_11:
        cmp rsi, rax
        je cmm_LBB4_20
        cmp byte[rdi + rax], 0
        je cmm_LBB4_2
        inc rax
        jmp cmm_LBB4_11
cmm_LBB4_2:
        push rbp
        mov rbp, rsp
        sub rsi, rax
        cmp rsi, r8
        cmovb r8, rsi
        xor ecx, ecx
cmm_LBB4_3:
        cmp r8, rcx
        je cmm_LBB4_6
        cmp byte[rdx + rcx], 0
        je cmm_LBB4_5
        inc rcx
        jmp cmm_LBB4_3
cmm_LBB4_5:
        mov r8, rcx
cmm_LBB4_6:
        cmp r8, rsi
        je cmm_LBB4_19
        add rax, rdi
        mov ecx, r8d
        cmp rax, rdx
        jbe cmm_LBB4_8
        mov rsi, rcx
cmm_LBB4_16:
        sub rsi, 1
        jb cmm_LBB4_18
        mov dil, byte[rdx + rcx - 1]
        mov byte[rax + rcx - 1], dil
        mov rcx, rsi
        jmp cmm_LBB4_16
cmm_LBB4_8:
        xor esi, esi
cmm_LBB4_9:
        cmp rcx, rsi
        je cmm_LBB4_18
        mov dil, byte[rdx + rsi]
        mov byte[rax + rsi], dil
        inc rsi
        jmp cmm_LBB4_9
cmm_LBB4_18:
        mov byte[r8 + rax], 0
cmm_LBB4_19:
        pop rbp
cmm_LBB4_20:
        ret
_ZL4itoai:
        push rbp
        mov rbp, rsp
        lea rcx, [_ZZL4itoaiE3buf+11]
        push 10
        pop rsi
cmm_LBB5_1:
        mov eax, edi
        xor edx, edx
        div esi
        or dl, 48
        mov byte[rcx - 1], dl
        dec rcx
        cmp edi, 9
        mov edi, eax
        ja cmm_LBB5_1
        mov rax, rcx
        pop rbp
        ret
_ZL7DrawBariiiij:
        push rbp
        mov rbp, rsp
        push rbx
        movsxd rax, edi
        mov edx, edx
        add rdx, rax
        movsxd rdi, esi
        mov ecx, ecx
        add rcx, rdi
        xor esi, esi
        test eax, eax
        cmovle eax, esi
        test edi, edi
        cmovg esi, edi
        mov edi, dword[frame_w]
        movsxd r9, dword[frame_h]
        cmp rcx, r9
        cmovge rcx, r9
        movsxd r9, edi
        cmp rdx, r9
        cmovge rdx, r9
        mov edi, esi
        imul edi, r9d
        mov r9d, r9d
        lea r10, [frame]
cmm_LBB6_1:
        mov r11, rax
        cmp rsi, rcx
        jge cmm_LBB6_5
        jmp cmm_LBB6_2
cmm_LBB6_4:
        lea ebx, [rdi + r11]
        mov dword[r10 + 4*rbx], r8d
        inc r11
cmm_LBB6_2:
        cmp r11, rdx
        jl cmm_LBB6_4
        inc rsi
        add rdi, r9
        jmp cmm_LBB6_1
cmm_LBB6_5:
        mov byte[_ZL9cmm_dirty], 1
        pop rbx
        pop rbp
        ret
_ZL9WriteTextiiijm:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 40
        mov qword[rbp - 56], rdi
        test rsi, rsi
        je cmm_LBB7_13
        mov rax, qword[rbp - 56]
        cmp eax, dword[frame_h]
        setge cl
        mov eax, dword[frame_w]
        cmp eax, 16
        setl dl
        or dl, cl
        je cmm_LBB7_2
cmm_LBB7_13:
        add rsp, 40
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
cmm_LBB7_2:
        push 15
        pop rcx
        mov dword[rbp - 44], ecx
        push 2
        pop r15
cmm_LBB7_3:
        movzx ecx, byte[rsi]
        test rcx, rcx
        je cmm_LBB7_13
        cmp dword[rbp - 44], eax
        jge cmm_LBB7_13
        lea rax, [rcx + 8*rcx]
        mov qword[rbp - 64], rax
        xor edx, edx
        mov qword[rbp - 72], rsi
cmm_LBB7_6:
        cmp rdx, 9
        je cmm_LBB7_14
        mov rax, qword[rbp - 64]
        add rax, rdx
        lea rcx, [cmm_font6]
        movzx r14d, byte[rcx + rax]
        mov rax, qword[rbp - 56]
        mov qword[rbp - 80], rdx
        lea r12d, [rax + 2*rdx]
        xor ebx, ebx
        mov r13d, dword[rbp - 44]
cmm_LBB7_8:
        cmp ebx, 6
        je cmm_LBB7_9
        bt r14d, ebx
        jae cmm_LBB7_12
        mov edi, r13d
        mov esi, r12d
        mov edx, r15d
        mov ecx, r15d
        mov r8d, 16777045
        call _ZL7DrawBariiiij
cmm_LBB7_12:
        inc ebx
        add r13d, 2
        jmp cmm_LBB7_8
cmm_LBB7_9:
        mov rdx, qword[rbp - 80]
        inc rdx
        mov rsi, qword[rbp - 72]
        jmp cmm_LBB7_6
cmm_LBB7_14:
        inc rsi
        add dword[rbp - 44], 12
        mov eax, dword[frame_w]
        jmp cmm_LBB7_3
cmm_L_str:
        db 117,110,107,110,111,119,110,0
cmm_L_str_1:
        db 118,0
cmm_L_str_2:
        db 1 dup 0
align 16
cmm_initial:
cmm_initial_end:
align 8
cmm_constructors:
cmm_constructors_end:
virtual at CMM_DATA
        align 8
abi:
        rb 9
version:
        rb 12
        align 4
_ZZL16WaitEventTimeoutlE7started:
        rb 1
        align 4
_ZL9cmm_dirty:
        rb 1
        align 1
_ZZL4itoaiE3buf:
        rb 12
        align 4
_ZL2sc:
        rb 40
        align 4
_ZL8cmm_left:
        rb 4
        align 4
_ZL7cmm_top:
        rb 4
align 16
cmm_rw:
        rb cmm_initial_end - cmm_initial
assert $ <= 0x1007ef000
end virtual
