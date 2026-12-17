; Generated native x86-64 assembly.
jpeg_get_small:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp ijg_raw_arena_alloc
ijg_raw_arena_alloc:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        push rax
        mov rbx, qword[rdi + 24]
        mov rcx, qword[rbx + 8]
        mov eax, 67108864
        sub rax, rcx
        cmp rsi, rax
        jbe ijg_raw_LBB1_1
ijg_raw_LBB1_6:
        mov dword[rbx + 104], 1
        xor eax, eax
        jmp ijg_raw_LBB1_7
ijg_raw_LBB1_1:
        add rsi, 15
        mov r14, rsi
        and r14, -16
        mov r15, qword[rbx + 16]
        cmp r14, r15
        jbe ijg_raw_LBB1_2
        mov r15d, 65536
        cmp rsi, r15
        cmovae r15, r14
        lea rsi, [r15 + 16]
        push 48
        pop rdi
        call process_call
        test rax, rax
        jle ijg_raw_LBB1_6
        mov rcx, qword[rbx + 88]
        mov qword[rax], rcx
        mov qword[rbx + 88], rax
        add rax, 16
        mov rcx, qword[rbx + 8]
        jmp ijg_raw_LBB1_5
ijg_raw_LBB1_2:
        mov rax, qword[rbx]
ijg_raw_LBB1_5:
        lea rdx, [rax + r14]
        mov qword[rbx], rdx
        sub r15, r14
        mov qword[rbx + 16], r15
        add rcx, r14
        mov qword[rbx + 8], rcx
ijg_raw_LBB1_7:
        add rsp, 8
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
jpeg_get_large:
        push rbp
        mov rbp, rsp
        pop rbp
        jmp ijg_raw_arena_alloc
jpeg_free_small:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
jpeg_free_large:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
jpeg_mem_init:
        push rbp
        mov rbp, rsp
        xor eax, eax
        pop rbp
        ret
jpeg_mem_term:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
jpeg_mem_available:
        push rbp
        mov rbp, rsp
        mov rcx, qword[rdi + 24]
        mov eax, 67108864
        sub rax, qword[rcx + 8]
        cmp rdx, rax
        cmovl rax, rdx
        pop rbp
        ret
jpeg_open_backing_store:
        push rbp
        mov rbp, rsp
        call ijg_raw_invalid
ijg_raw_invalid:
        push rbp
        mov rbp, rsp
        mov rdi, qword[rdi + 24]
        add rdi, 24
        call k64_jpeg_longjmp
strncpy:
        push rbp
        mov rbp, rsp
        mov rax, rdi
        xor ecx, ecx
ijg_raw_LBB10_1:
        cmp rdx, rcx
        je ijg_raw_LBB10_2
        mov dil, byte[rsi + rcx]
        test dil, dil
        je ijg_raw_LBB10_3
        mov byte[rax + rcx], dil
        inc rcx
        jmp ijg_raw_LBB10_1
ijg_raw_LBB10_2:
        mov rcx, rdx
        jmp ijg_raw_LBB10_3
ijg_raw_LBB10_4:
        mov byte[rax + rcx], 0
        inc rcx
ijg_raw_LBB10_3:
        cmp rcx, rdx
        jb ijg_raw_LBB10_4
        pop rbp
        ret
Check_Header:
        test rdi, rdi
        je ijg_raw_LBB11_1
        push rbp
        mov rbp, rsp
        and qword[rdi + 8], 0
        mov rcx, qword[rdi]
        push 1
        pop rax
        test rcx, rcx
        je ijg_raw_LBB11_7
        cmp dword[rdi + 20], 2
        jb ijg_raw_LBB11_7
        cmp byte[rcx], -1
        jne ijg_raw_LBB11_7
        xor eax, eax
        cmp byte[rcx + 1], -40
        setne al
ijg_raw_LBB11_7:
        mov dword[rdi + 16], eax
        pop rbp
        ret
ijg_raw_LBB11_1:
        push 1
        pop rax
        ret
START:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push rbx
        sub rsp, 120
        mov rbx, rdi
        call Check_Header
        test eax, eax
        je ijg_raw_LBB12_2
        push 1
        pop rax
ijg_raw_LBB12_9:
        add rsp, 120
        pop rbx
        pop r14
        pop r15
        pop rbp
        ret
ijg_raw_LBB12_2:
        xorps xmm0, xmm0
        lea r14, [rbp - 144]
        movaps dqword[r14 + 96], xmm0
        movaps dqword[r14 + 80], xmm0
        movaps dqword[r14 + 64], xmm0
        movaps dqword[r14 + 48], xmm0
        movaps dqword[r14 + 32], xmm0
        movaps dqword[r14 + 16], xmm0
        movaps dqword[r14], xmm0
        mov rdi, rbx
        mov rsi, r14
        call ijg_raw_decode_raw
        mov dword[rbx + 16], eax
        mov rsi, qword[r14 + 88]
        push 49
        pop r14
ijg_raw_LBB12_3:
        test rsi, rsi
        je ijg_raw_LBB12_5
        mov r15, qword[rsi]
        mov rdi, r14
        call process_call
        mov qword[rbp - 56], r15
        mov rsi, r15
        jmp ijg_raw_LBB12_3
ijg_raw_LBB12_5:
        mov eax, dword[rbx + 16]
        mov rsi, qword[rbp - 48]
        test eax, eax
        je ijg_raw_LBB12_6
        test rsi, rsi
        je ijg_raw_LBB12_9
        push 49
        pop rdi
        call process_call
        mov eax, dword[rbx + 16]
        jmp ijg_raw_LBB12_9
ijg_raw_LBB12_6:
        mov qword[rbx + 8], rsi
        xor eax, eax
        jmp ijg_raw_LBB12_9
ijg_raw_decode_raw:
        push rbp
        mov rbp, rsp
        push r15
        push r14
        push r13
        push r12
        push rbx
        sub rsp, 936
        mov r14, rsi
        mov rdx, rdi
        lea rsi, [rbp - 960]
        xor eax, eax
        mov ecx, 152
        mov rdi, rsi
        rep stosb
        lea rax, [ijg_raw_invalid]
        mov qword[rsi - 16], rax
        lea rax, [ijg_raw_diagnostic]
        mov qword[rsi - 8], rax
        lea rax, [ijg_raw_reset_error]
        mov qword[rsi + 16], rax
        mov rax, qword[rdx]
        mov qword[rbp - 144], rax
        mov eax, dword[rdx + 20]
        mov qword[rbp - 136], rax
        lea rax, [ijg_raw_input_noop]
        mov qword[rbp - 128], rax
        lea rcx, [ijg_raw_input_end]
        mov qword[rbp - 120], rcx
        lea rcx, [ijg_raw_input_skip]
        mov qword[rbp - 112], rcx
        lea rcx, [jpeg_resync_to_restart]
        mov qword[rbp - 104], rcx
        mov qword[rbp - 96], rax
        lea rdi, [r14 + 24]
        call k64_jpeg_setjmp
        test eax, eax
        je ijg_raw_LBB13_2
        cmp dword[r14 + 104], 1
        push 2
        pop rax
        sbb eax, 0
        jmp ijg_raw_LBB13_37
ijg_raw_LBB13_2:
        lea rbx, [rbp - 808]
        mov qword[rbx + 24], r14
        lea rax, [rbp - 976]
        mov qword[rbx], rax
        push 90
        pop rsi
        mov edx, 664
        mov rdi, rbx
        call jpeg_CreateDecompress
        lea rax, [rbp - 144]
        mov qword[rbx + 40], rax
        push 1
        pop r15
        mov rdi, rbx
        mov esi, r15d
        call jpeg_read_header
        cmp eax, 1
        jne ijg_raw_LBB13_36
        mov eax, dword[rbp - 760]
        mov ebx, eax
        mov ecx, dword[rbp - 752]
        xor eax, eax
        xor esi, esi
        mov dword[rbp - 44], ecx
        cmp ecx, 1
        sete cl
        setne dil
        test rbx, rbx
        je ijg_raw_LBB13_36
        mov edx, dword[rbp - 756]
        mov dword[rbp - 48], edx
        test edx, edx
        je ijg_raw_LBB13_36
        mov sil, dil
        lea esi, [2*rsi + 1]
        mov al, cl
        mov r13d, eax
        shl r13d, 10
        or r13d, 44
        imul rdx, rbx
        mov r12d, esi
        imul r12, rdx
        mov eax, 67108864
        sub eax, r13d
        cmp r12, rax
        ja ijg_raw_LBB13_36
        mov dword[rbp - 52], esi
        xor eax, eax
        mov edx, dword[rbp - 44]
        cmp edx, 4
        sete cl
        cmp edx, 1
        mov al, cl
        lea eax, [rax + rax + 2]
        cmove eax, edx
        lea rdi, [rbp - 808]
        mov dword[rdi + 64], eax
        call jpeg_start_decompress
        test eax, eax
        je ijg_raw_LBB13_36
        cmp dword[rbp - 672], ebx
        jne ijg_raw_LBB13_36
        mov eax, dword[rbp - 48]
        cmp dword[rbp - 668], eax
        jne ijg_raw_LBB13_36
        mov esi, ebx
        mov qword[rbp - 80], rbx
        cmp dword[rbp - 44], 1
        setne cl
        mov ebx, dword[rbp - 660]
        cmp ebx, 4
        sete al
        cmp ebx, dword[rbp - 52]
        je ijg_raw_LBB13_11
        mov edx, eax
        mov eax, r15d
        and dl, cl
        je ijg_raw_LBB13_37
ijg_raw_LBB13_11:
        mov eax, ebx
        mov dword[rbp - 68], esi
        imul eax, esi
        mov esi, eax
        lea rdi, [rbp - 808]
        call ijg_raw_arena_alloc
        mov qword[rbp - 64], rax
        push 2
        pop r15
        test rax, rax
        je ijg_raw_LBB13_36
        mov eax, r13d
        mov qword[rbp - 88], rax
        lea rsi, [r12 + rax]
        push 48
        pop rdi
        call process_call
        test rax, rax
        jle ijg_raw_LBB13_36
        mov qword[r14 + 96], rax
        mov r9d, dword[rbp - 52]
        mov edx, r9d
        lea edx, [8*rdx]
        and qword[rax + 36], 0
        mov esi, r13d
        add esi, -44
        xor r8d, r8d
        cmp dword[rbp - 44], 1
        mov dword[rax], 542589266
        mov edi, dword[rbp - 68]
        mov dword[rax + 4], edi
        mov edi, dword[rbp - 48]
        mov dword[rax + 8], edi
        mov dword[rax + 12], edx
        mov word[rax + 16], 8
        mov word[rax + 18], r9w
        push 44
        pop rdx
        mov r15d, 0
        cmovne edx, r8d
        mov dword[rax + 20], edx
        mov dword[rax + 24], esi
        mov dword[rax + 28], r13d
        mov dword[rax + 32], r12d
        je ijg_raw_LBB13_14
ijg_raw_LBB13_17:
        mov r13, rax
        add r13, qword[rbp - 88]
        mov r14w, 255
ijg_raw_LBB13_18:
        cmp r15d, dword[rbp - 48]
        je ijg_raw_LBB13_34
        lea rdi, [rbp - 808]
        lea rsi, [rbp - 64]
        push 1
        pop rdx
        call jpeg_read_scanlines
        cmp eax, 1
        jne ijg_raw_LBB13_20
        cmp dword[rbp - 44], 1
        je ijg_raw_LBB13_32
        xor r8d, r8d
        mov rsi, qword[rbp - 80]
        mov rdi, r13
        xor r13d, r13d
ijg_raw_LBB13_23:
        sub rsi, 1
        jb ijg_raw_LBB13_24
        mov rax, qword[rbp - 64]
        mov ecx, r8d
        cmp ebx, 4
        jne ijg_raw_LBB13_30
        cmp dword[rbp - 420], 0
        mov dl, byte[rax + rcx + 3]
        je ijg_raw_LBB13_28
        mov r9b, byte[rax + rcx]
        mov r10b, byte[rax + rcx + 1]
        mov r11b, byte[rax + rcx + 2]
        jmp ijg_raw_LBB13_29
ijg_raw_LBB13_30:
        movzx edx, byte[rax + rcx]
        shl edx, 16
        movzx r9d, byte[rax + rcx + 1]
        shl r9d, 8
        or r9d, edx
        movzx eax, byte[rax + rcx + 2]
        or eax, r9d
        jmp ijg_raw_LBB13_31
ijg_raw_LBB13_28:
        not dl
        mov r9b, byte[rax + rcx]
        mov r10b, byte[rax + rcx + 1]
        not r9b
        not r10b
        mov r11b, byte[rax + rcx + 2]
        not r11b
ijg_raw_LBB13_29:
        mov ecx, edx
        mov edx, r9d
        movzx r9d, r11b
        movzx r11d, r10b
        movzx eax, dl
        movzx r10d, cl
        imul eax, r10d
        add eax, 127
        mov edx, r13d
        div r14w
        mov r12d, eax
        shl r12d, 16
        imul r11d, r10d
        add r11d, 127
        mov eax, r11d
        mov edx, r13d
        div r14w
        movzx r11d, ax
        shl r11d, 8
        imul r9d, r10d
        add r9d, 127
        mov eax, r9d
        mov edx, r13d
        div r14w
        movzx eax, ax
        or eax, r12d
        or eax, r11d
ijg_raw_LBB13_31:
        mov edx, eax
        mov byte[rdi], al
        mov byte[rdi + 1], ah
        shr edx, 16
        mov byte[rdi + 2], dl
        add rdi, 3
        add r8d, ebx
        jmp ijg_raw_LBB13_23
ijg_raw_LBB13_32:
        mov rsi, qword[rbp - 64]
        mov rdi, r13
        mov r12, qword[rbp - 80]
        mov rdx, r12
        call memcpy
        add r13, r12
        jmp ijg_raw_LBB13_33
ijg_raw_LBB13_24:
        mov r13, rdi
ijg_raw_LBB13_33:
        inc r15d
        jmp ijg_raw_LBB13_18
ijg_raw_LBB13_34:
        lea rdi, [rbp - 808]
        call jpeg_finish_decompress
        push 1
        pop r15
        test eax, eax
        je ijg_raw_LBB13_36
        lea rdi, [rbp - 808]
        call jpeg_destroy_decompress
        xor r15d, r15d
        jmp ijg_raw_LBB13_36
ijg_raw_LBB13_14:
        lea rcx, [rax + 44]
        xor edx, edx
ijg_raw_LBB13_15:
        cmp rdx, 16843008
        je ijg_raw_LBB13_17
        mov dword[rcx], edx
        add rdx, 65793
        add rcx, 4
        jmp ijg_raw_LBB13_15
ijg_raw_LBB13_20:
        push 1
        pop r15
ijg_raw_LBB13_36:
        mov eax, r15d
ijg_raw_LBB13_37:
        add rsp, 936
        pop rbx
        pop r12
        pop r13
        pop r14
        pop r15
        pop rbp
        ret
ijg_raw_diagnostic:
        test esi, esi
        js ijg_raw_LBB14_2
        ret
ijg_raw_LBB14_2:
        push rbp
        mov rbp, rsp
        call ijg_raw_invalid
ijg_raw_reset_error:
        push rbp
        mov rbp, rsp
        mov rax, qword[rdi]
        and qword[rax + 128], 0
        and dword[rax + 40], 0
        pop rbp
        ret
ijg_raw_input_noop:
        push rbp
        mov rbp, rsp
        pop rbp
        ret
ijg_raw_input_end:
        push rbp
        mov rbp, rsp
        call ijg_raw_invalid
ijg_raw_input_skip:
        test rsi, rsi
        jle ijg_raw_LBB18_3
        mov rax, qword[rdi + 40]
        mov rcx, qword[rax + 8]
        sub rcx, rsi
        jb ijg_raw_LBB18_4
        mov qword[rax + 8], rcx
        add qword[rax], rsi
ijg_raw_LBB18_3:
        ret
ijg_raw_LBB18_4:
        push rbp
        mov rbp, rsp
        call ijg_raw_invalid
